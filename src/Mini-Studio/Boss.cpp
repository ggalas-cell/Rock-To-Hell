#include "CollisionLayers.h"
#include "Boss.h"
#include "BossStates.h"
#include "BossConditions.h"
#include "Rigidbody2D.h"
#include "TransformComponent.h"
#include "Transformable.h"
#include "BoxCollider.h"
#include "HealthComponent.h"
#include "TagComponent.h"
#include "Projectile.h"
#include "Collider.h"
#include "Animation.h"
#include "Entity.h"
#include "Scene.h"
#include "Debug.h"
#include "GameManager.h"
#include <cmath>
#include <cstdlib>

// ── Helpers ───────────────────────────────────────────────────────────────────

float Boss::DistanceToPlayer() const
{
    if (!player || !transform) return 99999.f;
    auto* tf = player->GetComponent<TransformComponent>();
    if (!tf) return 99999.f;
    float dx = tf->GetPos().x - transform->GetPos().x;
    float dy = tf->GetPos().y - transform->GetPos().y;
    return std::sqrt(dx * dx + dy * dy);
}

int Boss::PickRandomAttack()
{
    // Available attacks: 0=melee 1=ranged 2=charge (+3=enraged if phase2)
    int maxAttack = isEnraged ? 3 : 2;
    int pick;
    do { pick = std::rand() % (maxAttack + 1); }
    while (pick == lastAttack);  // avoid same attack twice in a row
    lastAttack = pick;
    return pick;
}

void Boss::InitHitboxes()
{
    if (!meleeHitbox)
    {
        meleeHitbox = mOwner->AddComponent<BoxCollider>(
            hitboxWidth, hitboxHeight, ENV_LAYER, PLAYER_LAYER);
        meleeHitbox->SetTrigger(true);
        meleeHitbox->SetActive(false);
        meleeHitbox->SetVisible(false);
    }

    if (!enragedHitbox)
    {
        // Wider hitbox covers both sides for the enraged attack
        enragedHitbox = mOwner->AddComponent<BoxCollider>(
            hitboxWidth * 3.f, hitboxHeight * 2.f, ENV_LAYER, PLAYER_LAYER);
        enragedHitbox->SetTrigger(true);
        enragedHitbox->SetActive(false);
        enragedHitbox->SetVisible(false);
    }
}

void Boss::StartMeleeHitbox()
{
    if (!meleeHitbox || !transform) return;
    bool facingRight = (transform->GetFlip() == FLIP_HORIZONTAL);
    float offsetX    = facingRight
        ?  (hitboxWidth * 0.5f + 20.f)
        : -(hitboxWidth * 0.5f + 20.f);
    meleeHitbox->SetOffset(offsetX, 0.f);
    meleeHitbox->SetActive(true);
    meleeHitbox->SetVisible(true);
}

void Boss::StopMeleeHitbox()
{
    if (!meleeHitbox) return;
    meleeHitbox->SetActive(false);
    meleeHitbox->SetVisible(false);
}

void Boss::ShootSpread()
{
    if (!scene || !transform || !player) return;

    auto* playerTf = player->GetComponent<TransformComponent>();
    if (!playerTf) return;

    float dx   = playerTf->GetPos().x - transform->GetPos().x;
    float dy   = playerTf->GetPos().y - transform->GetPos().y;
    float base = std::atan2(dy, dx);  // base angle toward player

    float halfSpread = (spreadAngle * 3.14159f / 180.f) * 0.5f;
    float step       = (spreadCount > 1)
        ? (spreadAngle * 3.14159f / 180.f) / (spreadCount - 1)
        : 0.f;

    for (int i = 0; i < spreadCount; i++)
    {
        float angle = base - halfSpread + step * i;
        Vector2f dir(std::cos(angle), std::sin(angle));

        Entity* proj = scene->CreateEntity();
        proj->AddComponent<TagComponent>("projectile");
        proj->GetComponent<TransformComponent>()->SetPos(transform->GetPos());

        auto* col = proj->AddComponent<BoxCollider>(
            10.f, 10.f, ENV_LAYER, PLAYER_LAYER);
        col->SetVisible(true);

        auto* p = proj->AddComponent<Projectile>();
        p->SetDirection(dir);
        p->SetSpeed(250.f);
        p->SetDamage(1);
        p->SetLifetime(3.f);
    }
}

// ── Update ────────────────────────────────────────────────────────────────────

void Boss::Update()
{
    if (!transform) transform = mOwner->GetComponent<TransformComponent>();
    if (!transform) return;

    if (!rb)     rb     = mOwner->GetComponent<Rigidbody2D>();
    if (!health) health = mOwner->GetComponent<HealthComponent>();

    // Lazy player lookup
    if (!player && scene)
        player = scene->FindByTag("player");

    float dt = mOwner->GetDeltaTime();

    // Cooldown countdown
    if (cooldownTimer > 0.f) cooldownTimer -= dt;

    // ── Phase 2 trigger at 50% HP ─────────────────────────────────────────
    if (health && !phase2Triggered
        && health->GetCurrentHearts() <= health->GetMaxHearts() / 2)
    {
        phase2Triggered = true;
        isEnraged       = true;
        // TODO: teleport to level start when level is ready
    }

    if (!m_sm)
    {
        m_sm = new StateMachine<Boss>();
        m_sm->AddState(new BossIdleState());     // 0
        m_sm->AddState(new BossMeleeState());    // 1
        m_sm->AddState(new BossRangedState());   // 2
        m_sm->AddState(new BossChargeState());   // 3
        m_sm->AddState(new BossEnragedState());  // 4

        // Idle → attack (picks randomly in transition)
        auto* toAttack = m_sm->AddTransition(0, 1);  // placeholder, overridden below
        // We use a single condition that routes to the correct state
        // by transitioning Idle→Idle and letting PickRandomAttack drive it
        // Simpler: transition from Idle to each attack type separately

        // Idle → Melee / Ranged / Charge / Enraged
        // All use BossReadyToAttackCondition — actual routing done in BossIdleState
        // via TryTransitionTo called manually from Update
        m_sm->AddTransition(0, 1)->AddCondition(new BossReadyToAttackCondition());

        // All attacks → Idle when done
        m_sm->AddTransition(1, 0)->AddCondition(new BossStateTimerDoneCondition());
        m_sm->AddTransition(2, 0)->AddCondition(new BossStateTimerDoneCondition());
        m_sm->AddTransition(3, 0)->AddCondition(new BossStateTimerDoneCondition());

        // Enraged → Idle when cancelled OR timer done
        m_sm->AddTransition(4, 0)->AddCondition(new BossEnragedCancelledCondition());
        m_sm->AddTransition(4, 0)->AddCondition(new BossStateTimerDoneCondition());

        m_sm->TryTransitionTo(this, 0);
    }

    // ── Random attack routing from Idle ──────────────────────────────────
    if (m_sm->GetState() == 0 && cooldownTimer <= 0.f && player
        && DistanceToPlayer() <= detectionRange)
    {
        int next = PickRandomAttack();
        m_sm->TryTransitionTo(this, next + 1);  // +1 because 0=Idle
    }
    std::string currentAnim;
    
    mAnimState = Idle;
    currentAnim = "idle";

    mOwner->GetComponent<Animation>()->SetIndexY(mAnimState);
    if (mOwner->GetComponent<Animation>()->GetCurrentAnimName() != currentAnim) {
        mOwner->GetComponent<Animation>()->SetCurrentAnim(currentAnim);
    }


    m_sm->Update(this, dt);

    // Debug: yellow hitbox for boss body
    //auto* col = mOwner->GetComponent<Collider>();
    //if (col) Debug::DrawRectangle(
    //    col->GetLeft(), col->GetTop(),
    //    col->GetRight() - col->GetLeft(),
    //    col->GetBottom() - col->GetTop(),
    //    sf::Color::Yellow);
}

void Boss::FixedUpdate()
{
    if (!rb || !transform) return;

    float speed = isCharging ? chargeSpeed : moveSpeed;

    Vector2f vel = rb->GetVelocity();
    vel.x = inputX * speed;
    rb->SetVelocity(vel);
}

// ── Collision ─────────────────────────────────────────────────────────────────

void Boss::OnCollisionEnter(Collider* _self, Collider* _other)
{
    // Melee hitbox hits player
    if (_self == meleeHitbox)
    {
        auto* tag = _other->GetOwner()->GetComponent<TagComponent>();
        if (!tag || !tag->Is("player")) return;
        auto* h = _other->GetOwner()->GetComponent<HealthComponent>();
        if (h) h->TakeDamage(meleeDamage);
        return;
    }

    // Charge stops on wall collision
    if (isCharging && _other->GetOwner()->GetComponent<TagComponent>())
    {
        auto* tag = _other->GetOwner()->GetComponent<TagComponent>();
        if (tag && (tag->Is("ground") || tag->Is("wall") || tag->Is("platform")))
        {
            isCharging = false;
            inputX     = 0.f;
            m_sm->TryTransitionTo(this, 0);  // back to idle
        }
    }
}

void Boss::OnCollisionStay(Collider* _self, Collider* _other)
{
    // Contact damage to player
    auto* tag = _other->GetOwner()->GetComponent<TagComponent>();
    if (!tag || !tag->Is("player")) return;
    auto* h = _other->GetOwner()->GetComponent<HealthComponent>();
    if (h) h->TakeDamage(contactDamage);

    // Track damage during enraged window for cancellation
    if (m_sm && m_sm->GetState() == 4)
    {
        // Damage is tracked in HealthComponent via TakeDamage
        // We hook into it via a wrapper — for now tracked externally
    }
}

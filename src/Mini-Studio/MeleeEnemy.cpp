#include "CollisionLayers.h"
#include "MeleeEnemy.h"
#include "MeleeEnemyStates.h"
#include "MeleeEnemyConditions.h"
#include "Rigidbody2D.h"
#include "TransformComponent.h"
#include "Transformable.h"
#include "BoxCollider.h"
#include "Animation.h"
#include "HealthComponent.h"
#include "TagComponent.h"
#include "Collider.h"
#include "Entity.h"
#include "Scene.h"
#include "Debug.h"
#include <cmath>

// ── Helpers ───────────────────────────────────────────────────────────────────

float MeleeEnemy::DistanceToPlayer() const
{
    if (!player || !transform) return 99999.f;
    TransformComponent* tf = player->GetComponent<TransformComponent>();
    if (!tf) return 99999.f;
    float dx = tf->GetPos().x - transform->GetPos().x;
    float dy = tf->GetPos().y - transform->GetPos().y;
    return std::sqrt(dx * dx + dy * dy);
}

void MeleeEnemy::InitHitbox()
{
    hitbox = mOwner->AddComponent<BoxCollider>(
        hitboxWidth, hitboxHeight,
        ENV_LAYER, PLAYER_LAYER   // TODO: ENEMY_LAYER when available
    );
    hitbox->SetTrigger(true);
    hitbox->SetActive(false);
    hitbox->SetVisible(false);
}

void MeleeEnemy::StartAttack()
{
    if (!hitbox) return;
    bool facingRight = (transform->GetFlip() == FLIP_HORIZONTAL);
    float offsetX    = facingRight
        ?  (hitboxWidth * 0.5f + 15.f)
        : -(hitboxWidth * 0.5f + 15.f);

    hitbox->SetOffset(offsetX, 0.f);
    hitbox->SetActive(true);
    hitbox->SetVisible(false);
}

void MeleeEnemy::StopAttack()
{
    if (!hitbox) return;
    hitbox->SetActive(false);
    hitbox->SetVisible(false);
}

// ── Update ────────────────────────────────────────────────────────────────────

void MeleeEnemy::Update()
{
    if (!transform) transform = mOwner->GetComponent<TransformComponent>();
    if (!transform) return;

    if (!rb) rb = mOwner->GetComponent<Rigidbody2D>();

    // Lazy player lookup
    if (!player && scene)
        player = scene->FindByTag("player");

    // Cooldown countdown
    if (cooldownTimer > 0.f)
        cooldownTimer -= mOwner->GetDeltaTime();

    if (!m_sm)
    {
        m_sm = new StateMachine<MeleeEnemy>();
        m_sm->AddState(new MeleePatrolState());   // 0
        m_sm->AddState(new MeleeChaseState());    // 1
        m_sm->AddState(new MeleeAttackState());   // 2

        // Patrol → Chase
        m_sm->AddTransition(0, 1)->AddCondition(new MeleePlayerInRangeCondition());
        // Chase → Patrol
        m_sm->AddTransition(1, 0)->AddCondition(new MeleePlayerOutOfRangeCondition());
        // Chase → Attack
        m_sm->AddTransition(1, 2)->AddCondition(new MeleePlayerInAttackRangeCondition());
        // Attack → Chase
        m_sm->AddTransition(2, 1)->AddCondition(new MeleeAttackDoneCondition());

        m_sm->TryTransitionTo(this, 0);
    }

    std::string currentAnim;
    if (mAnimState == Attack) {
        currentAnim = "attack";
    }else if (mAnimState == Walk) {
        currentAnim = "walk";
    }

    mOwner->GetComponent<Animation>()->SetIndexY(mAnimState);
    if (mOwner->GetComponent<Animation>()->GetCurrentAnimName() != currentAnim) {
        mOwner->GetComponent<Animation>()->SetCurrentAnim(currentAnim);
    }

    m_sm->Update(this, mOwner->GetDeltaTime());


}

void MeleeEnemy::FixedUpdate()
{
    if (!rb || !transform) return;
    float speed = (m_sm && m_sm->GetState() == 1) ? chaseSpeed : patrolSpeed;
    Vector2f vel = rb->GetVelocity();
    vel.x = inputX * speed;
    rb->SetVelocity(vel);
}

// ── Collision — attack hitbox deals damage to player ─────────────────────────

void MeleeEnemy::OnCollisionEnter(Collider* _self, Collider* _other)
{
    if (_self != hitbox) return;
    if (_other->GetOwner() == mOwner) return;

    auto* tag = _other->GetOwner()->GetComponent<TagComponent>();
    if (!tag || !tag->Is("player")) return;

    auto* health = _other->GetOwner()->GetComponent<HealthComponent>();
    if (health) health->TakeDamage(attackDamage);
}

void MeleeEnemy::OnCollisionStay(Collider* _self, Collider* _other)
{
    // No contact damage anymore — damage only comes from the attack hitbox
}

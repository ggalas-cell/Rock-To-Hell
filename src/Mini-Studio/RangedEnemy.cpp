#include "CollisionLayers.h"
#include "RangedEnemy.h"
#include "RangedEnemyStates.h"
#include "RangedEnemyConditions.h"
#include "Projectile.h"
#include "BoxCollider.h"
#include "HealthComponent.h"
#include "TagComponent.h"
#include "TransformComponent.h"
#include "Collider.h"
#include "Entity.h"
#include "Animation.h"
#include "Scene.h"
#include "GameManager.h"
#include "SpriteRenderer.h"
#include "Debug.h"

void RangedEnemy::Shoot(Vector2f direction)
{
    if (!scene) return;

    Entity* projectile = scene->CreateEntity();
    projectile->AddComponent<TagComponent>("projectile");
    TransformComponent *trans = projectile->GetComponent<TransformComponent>();
    trans->SetPos(transform->GetPos());
    trans->SetScale(0.15, 0.15);

    Flip enemyFlip = mOwner->GetComponent<TransformComponent>()->GetFlip();
    Flip flip = FLIP_NONE;
    if (enemyFlip == Flip::FLIP_NONE) {
        flip = FLIP_HORIZONTAL;
    }

    projectile->GetComponent<TransformComponent>()->SetFlip(flip);

    BoxCollider* col = projectile->AddComponent<BoxCollider>(
        30.f, 30.f, CollisionLayer::ENV_LAYER, CollisionLayer::PLAYER_LAYER);
    col;
    projectile->AddComponent<SpriteRenderer>()->Load("projectileSprite");


    Projectile* proj = projectile->AddComponent<Projectile>();
    proj->SetDirection(direction);
    proj->SetSpeed(projectileSpeed);
    proj->SetDamage(projectileDamage);
    proj->SetLifetime(3.f);
}

void RangedEnemy::Update()
{
    if (!transform) transform = mOwner->GetComponent<TransformComponent>();
    if (!transform) return;

    if (!player && scene)
        player = scene->FindByTag("player");
    if (!m_sm)
    {
        m_sm = new StateMachine<RangedEnemy>();
        m_sm->AddState(new RangedPatrolState());
        m_sm->AddState(new RangedShootState());
        m_sm->AddTransition(0, 1)->AddCondition(new RangedPlayerInSightCondition());
        m_sm->AddTransition(1, 0)->AddCondition(new RangedPlayerOutOfSightCondition());
        m_sm->TryTransitionTo(this, 0);
    }

    m_sm->Update(this, mOwner->GetDeltaTime());

    std::string currentAnim;
    if (mAnimState == Attack) {
        currentAnim = "attack";
    }
    else{
        mAnimState == Idle;
        currentAnim = "walk";
    }

    mOwner->GetComponent<Animation>()->SetIndexY(mAnimState);
    if (mOwner->GetComponent<Animation>()->GetCurrentAnimName() != currentAnim) {
        mOwner->GetComponent<Animation>()->SetCurrentAnim(currentAnim);
    }
    

}

void RangedEnemy::OnCollisionStay(Collider* _self, Collider* _other)
{
    TagComponent* tag = _other->GetOwner()->GetComponent<TagComponent>();
    if (!tag || !tag->Is("player")) return;
    //HealthComponent* health = _other->GetOwner()->GetComponent<HealthComponent>();
    //if (health) health->TakeDamage(1);
}

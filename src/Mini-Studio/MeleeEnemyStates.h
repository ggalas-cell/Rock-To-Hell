#pragma once
#include "StateBase.h"
#include "MeleeEnemy.h"
#include "TransformComponent.h"
#include "Transformable.h"
#include "Entity.h"

class MeleePatrolState : public StateBase<MeleeEnemy>
{
public:
    void Start(MeleeEnemy* e) override
    {
        if (!e->originSet && e->transform)
        {
            e->patrolOrigin = e->transform->GetPos().x;
            e->originSet    = true;
        }
    }
    void Update(MeleeEnemy* e, float dt) override
    {
        if (!e->transform) return;
        float dist = e->transform->GetPos().x - e->patrolOrigin;
        if (dist >=  e->patrolDistance) e->patrolDir = -1.f;
        if (dist <= -e->patrolDistance) e->patrolDir =  1.f;
        e->inputX = e->patrolDir;
        if (e->inputX < 0.f) e->transform->SetFlip(FLIP_NONE);
        if (e->inputX > 0.f) e->transform->SetFlip(FLIP_HORIZONTAL);
    }
    void End(MeleeEnemy* e) override {}
};

class MeleeChaseState : public StateBase<MeleeEnemy>
{
public:
    void Start(MeleeEnemy* e) override {
        e->mAnimState = MeleeEnemy::MeleeAnimState::Walk;

    }
    void Update(MeleeEnemy* e, float dt) override
    {
        if (!e->transform || !e->player) return;
        auto* tf = e->player->GetComponent<TransformComponent>();
        if (!tf) return;
        float dx = tf->GetPos().x - e->transform->GetPos().x;
        e->inputX = (dx > 0.f) ? 1.f : -1.f;
        if (e->inputX < 0.f) e->transform->SetFlip(FLIP_NONE);
        if (e->inputX > 0.f) e->transform->SetFlip(FLIP_HORIZONTAL);
    }
    void End(MeleeEnemy* e) override { e->inputX = 0.f; }
};

class MeleeAttackState : public StateBase<MeleeEnemy>
{
public:
    void Start(MeleeEnemy* e) override
    {
        e->mAnimState = MeleeEnemy::MeleeAnimState::Attack;
        e->inputX       = 0.f;  // stop moving during attack
        e->attackTimer  = e->telegraphDuration + e->attackDuration;
        e->cooldownTimer = e->attackCooldown;

        if (!e->hitbox) e->InitHitbox();
    }

    void Update(MeleeEnemy* e, float dt) override
    {
        if (!e->transform) return;

        e->attackTimer -= dt;

        if (e->attackTimer > e->attackDuration)
        {
            e->StopAttack();
            return;
        }

        if (e->attackTimer > 0.f)
            e->StartAttack();
        else
            e->StopAttack();
    }

    void End(MeleeEnemy* e) override
    {
        e->StopAttack();
        e->attackTimer = 0.f;
    }
};

#pragma once
#include "StateBase.h"
#include "RangedEnemy.h"
#include "TransformComponent.h"
#include "Transformable.h"
#include "Entity.h"
#include <cmath>

class RangedPatrolState : public StateBase<RangedEnemy>
{
public:
    void Start(RangedEnemy* e) override
    {
        if (!e->originSet && e->transform)
        {
            e->patrolOrigin = e->transform->GetPos().x;
            e->originSet    = true;
        }
    }
    void Update(RangedEnemy* e, float dt) override
    {
        if (!e->transform) return;
        float dist = e->transform->GetPos().x - e->patrolOrigin;
        if (dist >=  e->patrolDistance) e->patrolDir = -1.f;
        if (dist <= -e->patrolDistance) e->patrolDir =  1.f;
        e->inputX = e->patrolDir;
        if (e->inputX < 0.f) e->transform->SetFlip(FLIP_NONE);
        if (e->inputX > 0.f) e->transform->SetFlip(FLIP_HORIZONTAL);
    }
    void End(RangedEnemy* e) override { e->inputX = 0.f; }
};

class RangedShootState : public StateBase<RangedEnemy>
{
public:
    void Start(RangedEnemy* e) override { 
        e->inputX = 0.f; 
        e->mAnimState = RangedAnimState::Attack;
    }
    void Update(RangedEnemy* e, float dt) override
    {
        if (!e->transform || !e->player) return;
        TransformComponent* tf = e->player->GetComponent<TransformComponent>();
        if (!tf) return;
        float dx = tf->GetPos().x - e->transform->GetPos().x;
        float dy = tf->GetPos().y - e->transform->GetPos().y;
        float dist = std::sqrt(dx*dx + dy*dy);
        if (dx < 0.f) e->transform->SetFlip(FLIP_NONE);
        if (dx > 0.f) e->transform->SetFlip(FLIP_HORIZONTAL);
        e->cooldownTimer -= dt;
        if (e->cooldownTimer <= 0.f)
        {
            e->Shoot(Vector2f(dx / dist, dy / dist));
            e->cooldownTimer = e->shootCooldown;
        }
    }
    void End(RangedEnemy* e) override {}
};

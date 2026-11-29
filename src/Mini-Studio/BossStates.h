#pragma once
#include "StateBase.h"
#include "Boss.h"
#include "BoxCollider.h"
#include "TransformComponent.h"
#include "Transformable.h"
#include "Rigidbody2D.h"
#include "HealthComponent.h"
#include "Entity.h"
#include <cmath>

// State indices
// 0 = Idle
// 1 = Melee
// 2 = Ranged
// 3 = Charge
// 4 = Enraged

class BossIdleState : public StateBase<Boss>
{
public:
    void Start(Boss* e) override
    {
        e->inputX    = 0.f;
        e->stateTimer = 0.3f;  // brief pause between attacks
        e->StopMeleeHitbox();
    }
    void Update(Boss* e, float dt) override
    {
        e->stateTimer -= dt;

        if (!e->transform || !e->player) return;

        auto* tf = e->player->GetComponent<TransformComponent>();
        if (tf)
        {
            float dx = tf->GetPos().x - e->transform->GetPos().x;
            if (dx < 0.f) e->transform->SetFlip(FLIP_NONE);
            if (dx > 0.f) e->transform->SetFlip(FLIP_HORIZONTAL);
        }
    }
    void End(Boss* e) override {}
};

class BossMeleeState : public StateBase<Boss>
{
public:
    void Start(Boss* e) override
    {
        e->inputX     = 0.f;
        e->stateTimer = e->telegraphDuration + e->meleeDuration;
        e->cooldownTimer = e->meleeCooldown;
        if (!e->meleeHitbox) e->InitHitboxes();
    }
    void Update(Boss* e, float dt) override
    {
        e->stateTimer -= dt;
        if (e->stateTimer > e->meleeDuration)
            e->StopMeleeHitbox();
        else if (e->stateTimer > 0.f)
            e->StartMeleeHitbox();
        else
            e->StopMeleeHitbox();
    }
    void End(Boss* e) override { e->StopMeleeHitbox(); }
};

class BossRangedState : public StateBase<Boss>
{
public:
    void Start(Boss* e) override
    {
        e->inputX        = 0.f;
        e->stateTimer    = 0.6f;
        e->cooldownTimer = e->rangedCooldown;
    }
    void Update(Boss* e, float dt) override
    {
        e->stateTimer -= dt;
        if (e->stateTimer <= 0.f && e->stateTimer > -0.1f)
            e->ShootSpread();
    }
    void End(Boss* e) override { e->stateTimer = -1.f; }  // prevent re-fire
};

class BossChargeState : public StateBase<Boss>
{
public:
    void Start(Boss* e) override
    {
        e->stateTimer    = 1.5f;  // max charge duration
        e->cooldownTimer = e->chargeCooldown;
        e->isCharging    = true;

        // Set velocity toward player
        if (e->transform && e->player && e->rb)
        {
            auto* tf = e->player->GetComponent<TransformComponent>();
            if (tf)
            {
                float dx  = tf->GetPos().x - e->transform->GetPos().x;
                e->inputX = (dx > 0.f) ? 1.f : -1.f;
                if (e->inputX < 0.f) e->transform->SetFlip(FLIP_NONE);
                if (e->inputX > 0.f) e->transform->SetFlip(FLIP_HORIZONTAL);
            }
        }
    }
    void Update(Boss* e, float dt) override
    {
        e->stateTimer -= dt;
    }
    void End(Boss* e) override
    {
        e->isCharging = false;
        e->inputX     = 0.f;
        if (e->rb)
        {
            Vector2f vel = e->rb->GetVelocity();
            vel.x = 0.f;
            e->rb->SetVelocity(vel);
        }
    }
};

class BossEnragedState : public StateBase<Boss>
{
public:
    void Start(Boss* e) override
    {
        e->inputX               = 0.f;
        e->stateTimer           = e->enragedWindow;
        e->cooldownTimer        = e->enragedCooldown;
        e->enragedDamageTaken   = 0;

        if (!e->enragedHitbox) e->InitHitboxes();

        if (e->enragedHitbox)
        {
            e->enragedHitbox->SetActive(true);
            e->enragedHitbox->SetVisible(true);
        }
    }
    void Update(Boss* e, float dt) override
    {
        e->stateTimer -= dt;

        if (e->stateTimer <= 0.f)
        {
            if (e->player)
            {
                auto* health = e->player->GetComponent<HealthComponent>();
                if (health) health->TakeDamage(e->enragedDamage);
            }
            if (e->enragedHitbox)
            {
                e->enragedHitbox->SetActive(false);
                e->enragedHitbox->SetVisible(false);
            }
            e->stateTimer = -1.f; //done
        }
    }
    void End(Boss* e) override
    {
        e->enragedDamageTaken = 0;
        if (e->enragedHitbox)
        {
            e->enragedHitbox->SetActive(false);
            e->enragedHitbox->SetVisible(false);
        }
    }
};

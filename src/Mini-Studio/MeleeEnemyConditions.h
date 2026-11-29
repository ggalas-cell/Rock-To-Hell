#pragma once
#include "Condition.h"
#include "MeleeEnemy.h"
#include "TransformComponent.h"
#include "Entity.h"
#include <cmath>

class MeleePlayerInRangeCondition : public Condition<MeleeEnemy>
{
public:
    bool Test(MeleeEnemy* e) override
    {
        if (!e->player || !e->transform) return false;
        return e->DistanceToPlayer() <= e->detectionRange;
    }
};

class MeleePlayerOutOfRangeCondition : public Condition<MeleeEnemy>
{
public:
    bool Test(MeleeEnemy* e) override
    {
        if (!e->player || !e->transform) return true;
        return e->DistanceToPlayer() > e->detectionRange;
    }
};

class MeleePlayerInAttackRangeCondition : public Condition<MeleeEnemy>
{
public:
    bool Test(MeleeEnemy* e) override
    {
        if (!e->player || !e->transform) return false;
        return e->DistanceToPlayer() <= e->attackRange
            && e->cooldownTimer <= 0.f;
    }
};

class MeleeAttackDoneCondition : public Condition<MeleeEnemy>
{
public:
    bool Test(MeleeEnemy* e) override
    {
        return e->attackTimer <= 0.f;
    }
};

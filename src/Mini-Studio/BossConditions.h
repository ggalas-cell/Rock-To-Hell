#pragma once
#include "Condition.h"
#include "Boss.h"

class BossPlayerInRangeCondition : public Condition<Boss>
{
public:
    bool Test(Boss* e) override
    {
        return e->player && e->DistanceToPlayer() <= e->detectionRange;
    }
};

class BossStateTimerDoneCondition : public Condition<Boss>
{
public:
    bool Test(Boss* e) override { return e->stateTimer <= 0.f; }
};

class BossReadyToAttackCondition : public Condition<Boss>
{
public:
    bool Test(Boss* e) override
    {
        return e->cooldownTimer <= 0.f
            && e->player
            && e->DistanceToPlayer() <= e->detectionRange;
    }
};

class BossEnragedCancelledCondition : public Condition<Boss>
{
public:
    bool Test(Boss* e) override
    {
        return e->enragedDamageTaken >= e->enragedCancelThreshold;
    }
};

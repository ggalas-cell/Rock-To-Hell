#pragma once
#include "Condition.h"
#include "RangedEnemy.h"
#include "TransformComponent.h"
#include "Entity.h"
#include <cmath>
#include <iostream>

class RangedPlayerInSightCondition : public Condition<RangedEnemy>
{
public:
	bool Test(RangedEnemy* e) override
	{
		if (!e->player || !e->transform) return false;
		auto* tf = e->player->GetComponent<TransformComponent>();
		if (!tf) return false;
		float dx = tf->GetPos().x - e->transform->GetPos().x;
		float dy = tf->GetPos().y - e->transform->GetPos().y;
		float dist = std::sqrt(dx * dx + dy * dy);
		return dist <= e->detectionRange && std::abs(dy) <= e->lineOfSightY;
	}
};

class RangedPlayerOutOfSightCondition : public Condition<RangedEnemy>
{
public:
	bool Test(RangedEnemy* e) override
	{
		if (!e->player || !e->transform) return true;
		auto* tf = e->player->GetComponent<TransformComponent>();
		if (!tf) return true;
		float dx = tf->GetPos().x - e->transform->GetPos().x;
		float dy = tf->GetPos().y - e->transform->GetPos().y;
		return std::sqrt(dx * dx + dy * dy) > e->detectionRange
			|| std::abs(dy) > e->lineOfSightY;
	}
};

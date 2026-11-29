#pragma once
#include "Component.h"
#include "Updatable.h"
#include "Collidable.h"
#include "Player.h"

class InteractionComponent : public Component, public Updatable, public Collidable
{
private:
	Player* mPlayer = nullptr;

public:

	void Update() override;
	void OnCollisionEnter(Collider* _self, Collider* _other) override;
	void OnCollisionStay(Collider* _self, Collider* _other) override;
	void OnCollisionExit(Collider* _self, Collider* _other) override;
};


#include "Component.h"
#include "Updatable.h"
#include "Collidable.h"

class Collider;

class MouseComponent : public Component, public Updatable, public Collidable {

public:
	void Update() override;
	void OnCollisionEnter(Collider* _self, Collider* _other) override;
	void OnCollisionStay(Collider* _self, Collider* _other) override;
	void OnCollisionExit(Collider* _self, Collider* _other) override;
};
#pragma once
#include "CollisionLayers.h"
#include "Component.h"
#include "Updatable.h"
#include "FixedUpdatable.h"
#include "Collidable.h"
#include "StateMachine.h"
#include "Component.h"
#include "Vector2f.h"


class TransformComponent;
class Collider;
class Entity;
class Scene;
// TODO (engine dev): add ENEMY_LAYER to CollisionLayer

enum RangedAnimState {
    Attack,
    Death,
    Idle

};

class RangedEnemy : public Component, public Updatable, public Collidable
{
public:
    float detectionRange    = 350.f;
    float lineOfSightY      = 80.f;
    float shootCooldown     = 2.f;
    float projectileSpeed   = 300.f;
    int   projectileDamage  = 1;
    float patrolSpeed       = 50.f;
    float patrolDistance    = 80.f;

    float inputX            = 0.f;
    float patrolDir         = 1.f;
    float patrolOrigin      = 0.f;
    bool  originSet         = false;
    float cooldownTimer     = 0.f;
    RangedAnimState mAnimState;

    TransformComponent* transform   = nullptr;
    Entity*             player      = nullptr;  // set from GameScene::Create()
    Scene*              scene       = nullptr;  // needed only for Shoot() — CreateEntity

private:
    StateMachine<RangedEnemy>* m_sm = nullptr;

public:
    ~RangedEnemy() { delete m_sm; }

    friend class RangedShootState;

    void Update() override;


    //void FixedUpdate() override;
    void OnCollisionStay(Collider* _self, Collider* _other) override;
    void OnCollisionExit(Collider* _self, Collider* _other) override {}

    void Shoot(Vector2f direction);
};

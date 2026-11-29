#pragma once
#include "CollisionLayers.h"
#include "Component.h"
#include "Updatable.h"
#include "FixedUpdatable.h"
#include "Collidable.h"
#include "StateMachine.h"
#include "Vector2f.h"

class Rigidbody2D;
class TransformComponent;
class BoxCollider;
class Collider;
class Entity;
class Scene;



class MeleeEnemy : public Component, public Updatable, public FixedUpdatable, public Collidable
{
    enum MeleeAnimState {
        Walk,
        Death,
        Attack

    };

public:
    Rigidbody2D*        rb          = nullptr;
    TransformComponent* transform   = nullptr;
    Entity*             player      = nullptr;  // found lazily on first Update
    Scene*              scene       = nullptr;  // set from GameScene::Create()
    BoxCollider*        hitbox      = nullptr;  // attack hitbox, created once

    // --- Tuning ---
    float patrolSpeed       = 80.f;
    float chaseSpeed        = 160.f;
    float detectionRange    = 200.f;
    float attackRange       = 80.f;    // distance to trigger attack
    float patrolDistance    = 150.f;
    int   attackDamage      = 1;
    float telegraphDuration = 0.4f;    // pause before attack fires
    float attackDuration    = 0.2f;    // hitbox active duration
    float attackCooldown    = 1.2f;    // time between attacks
    float hitboxWidth       = 50.f;
    float hitboxHeight      = 40.f;

    // --- Shared state (written/read by states) ---
    float inputX            = 0.f;
    float patrolDir         = 1.f;
    float patrolOrigin      = 0.f;
    bool  originSet         = false;
    float attackTimer       = 0.f;     // counts telegraph + active
    float cooldownTimer     = 0.f;

    MeleeAnimState mAnimState;

private:
    StateMachine<MeleeEnemy>* m_sm = nullptr;

public:
    ~MeleeEnemy() { delete m_sm; }
    friend class MeleeChaseState;
    friend class MeleeAttackState;
    void Update()      override;
    void FixedUpdate() override;

    void OnCollisionEnter(Collider* _self, Collider* _other) override;
    void OnCollisionStay(Collider* _self, Collider* _other)  override;
    void OnCollisionExit(Collider* _self, Collider* _other)  override {}

    // Called by states
    void InitHitbox();
    void StartAttack();
    void StopAttack();
    float DistanceToPlayer() const;
};

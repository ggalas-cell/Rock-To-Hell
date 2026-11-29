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
class HealthComponent;
class Collider;
class Entity;
class Scene;

// ─────────────────────────────────────────────────────────────────────────────
//  Boss — multi-attack boss with phase transition at 50% HP
//
//  States:
//    Idle       — picks next attack randomly
//    Melee      — forward hitbox attack with telegraph (like MeleeEnemy)
//    Ranged     — 5-projectile spread shot toward player
//    Charge     — dashes toward player, stops on wall hit
//    Enraged    — only at <= 50% HP, powerful unavoidable attack
//                 cancellable by dealing threshold damage in time window
//
//  TODO: at 50% HP teleport to level start (when level is ready)
//  Knockback does NOT apply to boss
// ─────────────────────────────────────────────────────────────────────────────

class Boss : public Component, public Updatable, public FixedUpdatable, public Collidable
{
public:

    enum BossAnimState {
        Attack,
        Idle,

    };

    Rigidbody2D*        rb              = nullptr;
    TransformComponent* transform       = nullptr;
    HealthComponent*    health          = nullptr;
    Entity*             player          = nullptr;  // lazy lookup
    Scene*              scene           = nullptr;  // set from GameScene

    BoxCollider*        meleeHitbox     = nullptr;  // melee attack hitbox
    BoxCollider*        enragedHitbox   = nullptr;  // enraged attack hitbox (both sides)

    // --- Tuning ---
    float detectionRange    = 500.f;
    float meleeRange        = 90.f;
    float chargeSpeed       = 600.f;
    float moveSpeed         = 120.f;
    int   meleeDamage       = 1;
    int   contactDamage     = 1;
    int   enragedDamage     = 4;
    int   enragedCancelThreshold = 8;   // damage needed to cancel enraged attack
    float telegraphDuration = 0.5f;
    float meleeDuration     = 0.2f;
    float meleeCooldown     = 1.5f;
    float rangedCooldown    = 2.f;
    float chargeCooldown    = 2.5f;
    float enragedCooldown   = 6.f;
    float enragedWindow     = 2.f;      // seconds to cancel before it fires
    float hitboxWidth       = 60.f;
    float hitboxHeight      = 50.f;
    int   spreadCount       = 5;        // number of projectiles in spread
    float spreadAngle       = 45.f;     // total spread angle in degrees

    // --- Shared state (read/written by states) ---
    float inputX            = 0.f;
    float stateTimer        = 0.f;
    float cooldownTimer     = 0.f;
    bool  isCharging        = false;
    bool  isEnraged         = false;    // true when <= 50% HP
    bool  phase2Triggered   = false;    // tracks first phase2 entry
    int   enragedDamageTaken = 0;       // damage taken during enraged window

    BossAnimState mAnimState;

    // --- Attack selection ---
    int   lastAttack        = -1;       // avoid same attack twice in a row

    // For external access (e.g. GameScene enraged cancel hook)
    int GetCurrentState() const { return m_sm ? m_sm->GetState() : 0; }

public:
    ~Boss() { delete m_sm; }

    void Update()      override;
    void FixedUpdate() override;

    void OnCollisionEnter(Collider* _self, Collider* _other) override;
    void OnCollisionStay(Collider* _self, Collider* _other)  override;
    void OnCollisionExit(Collider* _self, Collider* _other)  override {}
    // Called by states
    void InitHitboxes();
    void StartMeleeHitbox();
    void StopMeleeHitbox();
    void ShootSpread();
    float DistanceToPlayer() const;
    int   PickRandomAttack();   // 0=melee 1=ranged 2=charge (3=enraged if phase2)

private:
    StateMachine<Boss>* m_sm = nullptr;
};

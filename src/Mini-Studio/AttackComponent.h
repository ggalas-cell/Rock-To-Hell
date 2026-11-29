#pragma once
#include "Component.h"
#include "Updatable.h"
#include "Collidable.h"
#include "CollisionLayers.h"

class BoxCollider;
class TransformComponent;
class PlayerController;
class SoulComponent;

class AttackComponent : public Component, public Updatable, public Collidable
{
public:
    enum class AttackType { None, Normal, DownAir };

private:
    TransformComponent* m_transform     = nullptr;
    PlayerController*   m_controller    = nullptr;
    SoulComponent*      m_soul          = nullptr;
    BoxCollider*        m_hitbox        = nullptr;

    int   m_damage          = 1;
    float m_hitboxWidth     = 50.f;
    float m_hitboxHeight    = 40.f;
    float m_attackDuration  = 0.15f;
    float m_cooldown        = 0.4f;

    AttackType m_currentAttack  = AttackType::None;
    bool  m_isAttacking         = false;
    float m_attackTimer         = 0.f;
    float m_cooldownTimer       = 0.f;
    bool  m_attackHeld          = false;

public:
    AttackComponent();
    void Update() override;

    void OnCollisionEnter(Collider* _self, Collider* _other) override;

    AttackType GetCurrentAttack() const { return m_currentAttack; }
    bool IsAttacking()            const { return m_isAttacking; }

    void SetDamage(int d)                { m_damage = d; }
    void SetAttackDuration(float d)      { m_attackDuration = d; }
    void SetCooldown(float c) { m_cooldown = c; }
    void SetHitboxSize(float w, float h) { m_hitboxWidth = w; m_hitboxHeight = h; }
    void SetDamageBoost(int boost) { m_damage += boost; }

private:
    void InitHitbox();
    void StartAttack(AttackType type);
    void StopAttack();
    bool IsInAir() const;
};

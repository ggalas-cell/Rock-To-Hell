#pragma once
#include "Component.h"
#include "Updatable.h"
#include "Collidable.h"
#include "CollisionLayers.h"

class BoxCollider;
class TransformComponent;
class PlayerController;
class SoulComponent;

class SpecialAttackComponent : public Component, public Updatable, public Collidable
{
public:
    enum class SpecialPhase { Idle, WindUp, Spin, Slam };

private:
    TransformComponent* m_transform     = nullptr;
    PlayerController*   m_controller    = nullptr;
    SoulComponent*      m_soul          = nullptr;

    BoxCollider*        m_hitboxFront   = nullptr;
    BoxCollider*        m_hitboxBack    = nullptr;
    BoxCollider*        m_hitboxSpin    = nullptr;

    int   m_damage          = 2;
    float m_hitboxWidth     = 50.f;
    float m_hitboxHeight    = 40.f;
    float m_windUpDuration  = 0.40f;
    float m_spinDuration    = 0.45f;
    float m_slamDuration    = 0.40f;

    SpecialPhase m_phase    = SpecialPhase::Idle;
    float        m_phaseTimer = 0.f;
    bool         m_specialHeld = false;

public:
    void Update() override;
    void OnCollisionEnter(Collider* _self, Collider* _other) override;

    bool         IsActive() const { return m_phase != SpecialPhase::Idle; }
    SpecialPhase GetPhase() const { return m_phase; }

    void SetDamage(int d)                { m_damage = d; }
    void SetHitboxSize(float w, float h) { m_hitboxWidth = w; m_hitboxHeight = h; }

private:
    void InitHitboxes();
    void StartSpecial();
    void CancelSpecial();
    void AdvancePhase();
    void DeactivateAll();
    float GetOffsetX() const;
};

#pragma once
#include "Component.h"
#include "Updatable.h"

class HealthComponent;
class PlayerController;

class SoulComponent : public Component, public Updatable
{
private:
    int   m_currentSoul = 100;
    int   m_maxSoul = 100; //:temp?
    int   m_soulPerHit = 25;   // 4 hits = full gauge //TEMP
    int   m_soulPerHitCap = 35;

    float m_healHoldTime = 1.5f;  // total seconds to channel a full heal
    float m_healTimer = 0.f;
    float m_soulDrainRate = 0.f;
    bool  m_isHealing = false;
    bool  m_healHeld = false;

    int   m_specialCost = 50;

    float m_useCooldown = 0.5f;
    float m_useCooldownTimer = 0.f;

public:
    void Update() override;

    void AddSoul(int amount);

    bool SpendSoul(int amount);
    int  GetSpecialCost()   const { return m_specialCost; }
    bool CanSpecial()       const { return m_currentSoul >= m_specialCost; }

    int   GetCurrentSoul()  const { return m_currentSoul; }
    int   GetMaxSoul()      const { return m_maxSoul; }
    int   GetSoulPerHit()   const { return m_soulPerHit; }
    float GetSoulRatio()    const { return (float)m_currentSoul / (float)m_maxSoul; }
    bool  IsHealing()       const { return m_isHealing; }
    bool  IsFull()          const { return m_currentSoul >= m_maxSoul; }

    void SetSoulPerHit(int amount) { m_soulPerHit = amount; }
    void SetSoulPerHitBoost(int b) { m_soulPerHit != m_soulPerHitCap ? (m_soulPerHit += b) : (m_soulPerHit = m_soulPerHitCap); }
    void SetHealHoldTime(float t) { m_healHoldTime = t; }
    void SetSpecialCost(int cost) { m_specialCost = cost; }

private:
    void TriggerHeal();
};
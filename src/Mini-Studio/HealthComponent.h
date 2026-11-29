#pragma once
#include "Component.h"
#include "Updatable.h"
#include <functional>


class HealthComponent : public Component, public Updatable
{
private:
    int   m_currentHearts;
    int   m_maxHearts;
    bool  m_isDead;
    bool  m_isInvincible;
    float m_invincibleTimer;
    float m_invincibleDuration;


    std::function<void()>    m_onDeath   = nullptr;
    std::function<void(int)> m_onHit     = nullptr;

public:
    HealthComponent(int startHearts, int maxHearts = -1, float invincibleDuration = 0.8f);

    void TakeDamage(int hearts = 1);
    void Kill();
    void AddHeart(int hearts = 1);
    void AddMaxHeart(int hearts = 1);
    void Heal();

    void SetOnDeath(std::function<void()> callback)    { m_onDeath = callback; }
    void SetOnHit(std::function<void(int)> callback)   { m_onHit = callback; }

    int   GetCurrentHearts() const { return m_currentHearts; }
    int   GetMaxHearts()     const { return m_maxHearts; }
    bool  IsDead()           const { return m_isDead; }
    bool  IsInvincible()     const { return m_isInvincible; }
    float GetHpRatio()       const { return (float)m_currentHearts / (float)m_maxHearts; }

    void Update() override;
};

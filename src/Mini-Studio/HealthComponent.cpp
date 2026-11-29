#include "HealthComponent.h"
#include "Entity.h"
#include "GameManager.h"
#include "SceneManager.h"

HealthComponent::HealthComponent(int startHearts, int maxHearts, float invincibleDuration)
    : m_currentHearts(startHearts)
    , m_maxHearts(maxHearts < 0 ? startHearts : maxHearts)
    , m_isDead(false)
    , m_isInvincible(false)
    , m_invincibleTimer(0.f)
    , m_invincibleDuration(invincibleDuration)
{}

void HealthComponent::TakeDamage(int hearts)
{
    if (m_isDead || m_isInvincible) return;

    m_currentHearts -= hearts;

    // Notify hit listener before checking death (boss uses this for enraged cancel)
    if (m_onHit) m_onHit(hearts);

    if (m_currentHearts <= 0) { m_currentHearts = 0; Kill(); return; }

    m_isInvincible    = true;
    m_invincibleTimer = m_invincibleDuration;
}

void HealthComponent::Kill()
{
    m_currentHearts = 0;
    m_isDead        = true;
    if (m_onDeath) m_onDeath();
    else           mOwner->Destroy();
}

void HealthComponent::AddHeart(int hearts)
{
    if (m_isDead) return;
    m_currentHearts += hearts;
    if (m_currentHearts > m_maxHearts) m_currentHearts = m_maxHearts;
}

void HealthComponent::Heal() {
    m_currentHearts = m_maxHearts;
}


void HealthComponent::AddMaxHeart(int hearts)
{
    if (m_isDead) return;
    m_maxHearts     += hearts;
    m_currentHearts += hearts;
}

void HealthComponent::Update()
{
    if (!m_isInvincible) return;
    m_invincibleTimer -= GameManager::Get()->GetDeltaTime();
    if (m_invincibleTimer <= 0.f) { m_invincibleTimer = 0.f; m_isInvincible = false; }
}

#include "SoulComponent.h"
#include "HealthComponent.h"
#include "PlayerController.h"
#include "InputManager.h"
#include "Entity.h"
#include "GameManager.h"
#include <SFML/Window/Keyboard.hpp>
#include <algorithm>

void SoulComponent::Update()
{
    float dt = GameManager::Get()->GetDeltaTime();
    InputManager* input = InputManager::Get();

    if (m_useCooldownTimer > 0.f)
    {
        m_useCooldownTimer -= dt;
        if (m_useCooldownTimer < 0.f) m_useCooldownTimer = 0.f;
        return;
    }

    // HOLD : E (keyboard) | Y/Triangle (controller)
    bool healHeldNow = input->IsKeyHeld(sf::Keyboard::E)
        || input->IsControllerHeld(3);

    if (healHeldNow)
    {
        if (!m_isHealing && IsFull())
        {
            m_isHealing = true;
            m_healTimer = 0.f;

            // Lock player movement
            auto* ctrl = mOwner->GetComponent<PlayerController>();
            if (ctrl) ctrl->SetMoveSpeed(0.f);
        }

        if (m_isHealing)
        {
            float drainPerSecond = (float)m_maxSoul / m_healHoldTime;
            int drainAmount = std::max(1, (int)(drainPerSecond * dt));
            m_currentSoul = std::max(0, m_currentSoul - drainAmount);

            m_healTimer += dt;

            if (m_healTimer >= m_healHoldTime)
                TriggerHeal();
        }
    }
    else
    {
        // Button released mean cancel heal
        if (m_isHealing)
        {
            m_isHealing = false;
            m_healTimer = 0.f;

            // Restore movement + soul already drained is NOT recovered
            auto* ctrl = mOwner->GetComponent<PlayerController>();
            if (ctrl) ctrl->SetMoveSpeed(220.f);
        }
    }
}

void SoulComponent::AddSoul(int amount)
{
    m_currentSoul += amount;
    if (m_currentSoul > m_maxSoul)
        m_currentSoul = m_maxSoul;
}

bool SoulComponent::SpendSoul(int amount)
{
    if (m_currentSoul < amount) return false;
    m_currentSoul -= amount;
    m_useCooldownTimer = m_useCooldown;
    return true;
}

void SoulComponent::TriggerHeal()
{
    auto* health = mOwner->GetComponent<HealthComponent>();
    if (health && !health->IsDead())
        health->AddHeart(1);

    m_currentSoul = 0;
    m_isHealing = false;
    m_healTimer = 0.f;
    m_useCooldownTimer = m_useCooldown;

    // Restore movement
    auto* ctrl = mOwner->GetComponent<PlayerController>();
    if (ctrl) ctrl->SetMoveSpeed(220.f);
}
#include "CollisionLayers.h"
#include "SpecialAttackComponent.h"
#include "InputManager.h"
#include "TransformComponent.h"
#include "Transformable.h"
#include "PlayerController.h"
#include "SoulComponent.h"
#include "BoxCollider.h"
#include "HealthComponent.h"
#include "KnockbackComponent.h"
#include "Animation.h"
#include "Entity.h"
#include "Player.h"
#include "GameManager.h"
#include <SFML/Window/Keyboard.hpp>
#include <cmath>

float SpecialAttackComponent::GetOffsetX() const
{
    bool facingRight = (m_transform->GetFlip() == FLIP_HORIZONTAL);
    return facingRight
        ?  (m_hitboxWidth * 0.5f + 14.f)
        : -(m_hitboxWidth * 0.5f + 14.f);
}

void SpecialAttackComponent::InitHitboxes()
{
    m_hitboxFront = mOwner->AddComponent<BoxCollider>(
        m_hitboxWidth, m_hitboxHeight, PLAYER_LAYER, ENV_LAYER | ENEMY_LAYER);
    m_hitboxFront->SetTrigger(true);
    m_hitboxFront->SetActive(false);
    m_hitboxFront->SetVisible(false);

    m_hitboxBack = mOwner->AddComponent<BoxCollider>(
        m_hitboxWidth, m_hitboxHeight, PLAYER_LAYER, ENV_LAYER | ENEMY_LAYER);
    m_hitboxBack->SetTrigger(true);
    m_hitboxBack->SetActive(false);
    m_hitboxBack->SetVisible(false);

    m_hitboxSpin = mOwner->AddComponent<BoxCollider>(
        m_hitboxWidth * 1.4f, m_hitboxHeight, PLAYER_LAYER, ENV_LAYER | ENEMY_LAYER);
    m_hitboxSpin->SetTrigger(true);
    m_hitboxSpin->SetActive(false);
    m_hitboxSpin->SetVisible(false);
}

void SpecialAttackComponent::DeactivateAll()
{
    if (m_hitboxFront) { m_hitboxFront->SetActive(false); m_hitboxFront->SetVisible(false); }
    if (m_hitboxBack)  { m_hitboxBack->SetActive(false);  m_hitboxBack->SetVisible(false); }
    if (m_hitboxSpin)  { m_hitboxSpin->SetActive(false);  m_hitboxSpin->SetVisible(false); }
}

void SpecialAttackComponent::StartSpecial()
{
    mOwner->GetComponent<Player>()->SetAnimeState(Player::PlayerAnimState::SpecialAttack);
    if (!m_soul->SpendSoul(m_soul->GetSpecialCost())) return;

    m_phase      = SpecialPhase::WindUp;
    m_phaseTimer = m_windUpDuration;
    DeactivateAll();

    auto* anim = mOwner->GetComponent<Animation>();
    if (anim) anim->SetCurrentAnim("special");
}

void SpecialAttackComponent::CancelSpecial()
{
    if (m_phase == SpecialPhase::WindUp)
    {
        m_phase = SpecialPhase::Idle;
        DeactivateAll();
    }
}

void SpecialAttackComponent::AdvancePhase()
{
    DeactivateAll();

    switch (m_phase)
    {
    case SpecialPhase::WindUp:
        m_phase      = SpecialPhase::Spin;
        m_phaseTimer = m_spinDuration;
        {
            float offsetFront =  GetOffsetX();
            float offsetBack  = -GetOffsetX();
            m_hitboxSpin->SetOffset(offsetFront, 0.f);
            m_hitboxSpin->SetActive(true);
            m_hitboxSpin->SetVisible(true);
            m_hitboxBack->SetOffset(offsetBack, 0.f);
            m_hitboxBack->SetActive(true);
            m_hitboxBack->SetVisible(true);
        }
        break;

    case SpecialPhase::Spin:
        m_phase      = SpecialPhase::Slam;
        m_phaseTimer = m_slamDuration;
        {
            float offsetX = GetOffsetX();
            m_hitboxFront->SetOffset(offsetX, 10.f);
            m_hitboxFront->SetActive(true);
            m_hitboxFront->SetVisible(true);
        }
        break;

    case SpecialPhase::Slam:
        m_phase = SpecialPhase::Idle;
        break;

    default:
        m_phase = SpecialPhase::Idle;
        break;
    }
}

void SpecialAttackComponent::Update()
{
    if (!m_transform)  m_transform  = mOwner->GetComponent<TransformComponent>();
    if (!m_controller) m_controller = mOwner->GetComponent<PlayerController>();
    if (!m_soul)       m_soul       = mOwner->GetComponent<SoulComponent>();
    if (!m_transform || !m_soul) return;

    if (!m_hitboxFront || !m_hitboxBack || !m_hitboxSpin) InitHitboxes();

    float dt = GameManager::Get()->GetDeltaTime();
    InputManager* input = InputManager::Get();

    if (m_phase == SpecialPhase::WindUp
        && m_controller && m_controller->IsDashing())
    {
        CancelSpecial();
        return;
    }

    if (m_phase != SpecialPhase::Idle)
    {
        m_phaseTimer -= dt;
        if (m_phaseTimer <= 0.f)
            AdvancePhase();
        return;
    }

    bool specialHeldNow = input->IsKeyHeld(sf::Keyboard::R)
                       || input->IsControllerHeld(4);
    bool specialPressed = specialHeldNow && !m_specialHeld;
    m_specialHeld = specialHeldNow;

    if (specialPressed && m_soul->CanSpecial())
        StartSpecial();
}

void SpecialAttackComponent::OnCollisionEnter(Collider* _self, Collider* _other)
{
    if (_self != m_hitboxFront
     && _self != m_hitboxBack
     && _self != m_hitboxSpin) return;
    if (_other->GetOwner() == mOwner) return;

    auto* health = _other->GetOwner()->GetComponent<HealthComponent>();
    if (!health) return;

    health->TakeDamage(m_damage);

    auto* kb = _other->GetOwner()->GetComponent<KnockbackComponent>();
    if (kb && m_transform)
        kb->ApplyKnockback(m_transform->GetPos(), 1.5f);
}

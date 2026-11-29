#include "AttackComponent.h"
#include "CollisionLayers.h"
#include "InputManager.h"
#include "TransformComponent.h"
#include "Transformable.h"
#include "PlayerController.h"
#include "SoulComponent.h"
#include "BoxCollider.h"
#include "HealthComponent.h"
#include "KnockbackComponent.h"
#include <Player.h>
#include "TagComponent.h"
#include "Entity.h"
#include "Rigidbody2D.h"
#include "GameManager.h"
#include <SFML/Window/Keyboard.hpp>
#include <SFML/Window/Joystick.hpp>
#include <cmath>

AttackComponent::AttackComponent() {
    m_damage = 1;
    m_hitboxWidth = 50.f;
    m_hitboxHeight = 40.f;
    m_attackDuration = 0.3f;
    m_cooldown = 0.4f;
}

bool AttackComponent::IsInAir() const
{
    if (m_controller) return !m_controller->IsGrounded();
    return false;
}

void AttackComponent::InitHitbox()
{
    m_hitbox = mOwner->AddComponent<BoxCollider>(
        m_hitboxWidth, m_hitboxHeight, ENV_LAYER, ENEMY_LAYER);
    m_hitbox->SetTrigger(true);
    m_hitbox->SetActive(false);
    m_hitbox->SetVisible(false);
}

void AttackComponent::StartAttack(AttackType type)
{
    m_isAttacking    = true;
    m_currentAttack  = type;
    m_attackTimer    = m_attackDuration;
    m_cooldownTimer  = m_cooldown;

    if (type == AttackType::DownAir)
    {
        m_hitbox->SetOffset(0.f, m_hitboxHeight * 0.5f + 20.f);
    }
    else
    {
        bool facingRight = (m_transform->GetFlip() == FLIP_NONE);
        float offsetX    = facingRight
            ?  (m_hitboxWidth * 0.5f + 14.f)
            : -(m_hitboxWidth * 0.5f + 14.f);
        m_hitbox->SetOffset(offsetX, 0.f);
    }

    m_hitbox->SetActive(true);
    m_hitbox->SetVisible(false);
}

void AttackComponent::StopAttack()
{
    m_isAttacking   = false;
    m_currentAttack = AttackType::None;
    m_hitbox->SetActive(false);
    m_hitbox->SetVisible(false);
}

void AttackComponent::Update()
{
    if (!m_transform)  m_transform  = mOwner->GetComponent<TransformComponent>();
    if (!m_controller) m_controller = mOwner->GetComponent<PlayerController>();
    if (!m_soul)       m_soul       = mOwner->GetComponent<SoulComponent>();
    if (!m_transform) return;

    if (!m_hitbox) InitHitbox();

    float dt = GameManager::Get()->GetDeltaTime();
    InputManager* input = InputManager::Get();

    if (m_cooldownTimer > 0.f)
    {
        m_cooldownTimer -= dt;
        if (m_cooldownTimer < 0.f) m_cooldownTimer = 0.f;
    }

    bool attackHeldNow = input->IsKeyHeld(sf::Keyboard::F)
                      || input->IsControllerHeld(2);
    bool attackPressed = attackHeldNow && !m_attackHeld;
    m_attackHeld = attackHeldNow;

    if (attackPressed && !m_isAttacking && m_cooldownTimer <= 0.f)
    {
        float stickY    = input->GetJoystickAxis(sf::Joystick::Y);
        bool  downInput = input->IsKeyHeld(sf::Keyboard::S)
                       || stickY > 0.5f;

        if (downInput && IsInAir())
            StartAttack(AttackType::DownAir);
        else
            StartAttack(AttackType::Normal);
    }

    if (m_isAttacking)
    {
        if (m_currentAttack == AttackType::Normal)
        {
            mOwner->GetComponent<Player>()->SetAnimeState(Player::PlayerAnimState::Attack);

            bool facingRight = (m_transform->GetFlip() == FLIP_NONE);
            float offsetX    = facingRight
                ?  (m_hitboxWidth * 0.5f + 14.f)
                : -(m_hitboxWidth * 0.5f + 14.f);
            m_hitbox->SetOffset(offsetX, 0.f);
        }

        m_attackTimer -= dt;
        if (m_attackTimer <= 0.f)
            StopAttack();
    }
}

void AttackComponent::OnCollisionEnter(Collider* _self, Collider* _other)
{
    if (_self != m_hitbox) return;
    if (_other->GetOwner() == mOwner) return;

    HealthComponent* health = _other->GetOwner()->GetComponent<HealthComponent>();
    if (!health) return;

    health->TakeDamage(m_damage);

    auto* kb = _other->GetOwner()->GetComponent<KnockbackComponent>();
    if (kb && m_transform)
        kb->ApplyKnockback(m_transform->GetPos());

    if (m_currentAttack == AttackType::DownAir && m_controller)
    {
        auto* rb = mOwner->GetComponent<Rigidbody2D>();
        if (rb)
        {
            Vector2f vel = rb->GetVelocity();
            vel.y = -520.f;
            rb->SetVelocity(vel);
        }
    }

    if (m_soul) m_soul->AddSoul(m_soul->GetSoulPerHit());
}

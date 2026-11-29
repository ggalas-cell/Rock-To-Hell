#include "PlayerController.h"
#include "InputManager.h"
#include "Rigidbody2D.h"
#include "TransformComponent.h"
#include "Transformable.h"
#include "Collider.h"
#include "Entity.h"
#include "GameManager.h"
#include <cmath>

void PlayerController::Update()
{
    if (!m_rb)        m_rb        = mOwner->GetComponent<Rigidbody2D>();
    if (!m_transform) m_transform = mOwner->GetComponent<TransformComponent>();
    if (!m_rb || !m_transform) return;

    InputManager* input = InputManager::Get();

    m_inputX = 0.f;
    if (input->IsKeyHeld(sf::Keyboard::Left) || input->IsKeyHeld(sf::Keyboard::Q))
        m_inputX = -1.f;
    if (input->IsKeyHeld(sf::Keyboard::Right) || input->IsKeyHeld(sf::Keyboard::D))
        m_inputX =  1.f;

    float stickX = input->GetJoystickAxis(sf::Joystick::X);
    if (std::abs(stickX) > 0.15f)
        m_inputX = stickX;

    if (m_inputX < 0.f) m_transform->SetFlip(FLIP_NONE);
    if (m_inputX > 0.f) m_transform->SetFlip(FLIP_HORIZONTAL);

    bool jumpHeldNow = input->IsKeyHeld(sf::Keyboard::Space)
                    || input->IsKeyHeld(sf::Keyboard::Z)
                    || input->IsControllerHeld(0);
    if ( jumpHeldNow && !m_jumpHeld) m_wantsJump        = true;
    if (!jumpHeldNow &&  m_jumpHeld) m_wantsJumpRelease = true;
    m_jumpHeld = jumpHeldNow;

    bool dashHeldNow = input->IsKeyHeld(sf::Keyboard::E)
                    || input->IsControllerHeld(2);
    if (dashHeldNow && !m_dashHeld) m_wantsDash = true;
    m_dashHeld = dashHeldNow;
}

void PlayerController::FixedUpdate()
{
    if (!m_rb || !m_transform) return;

    float fixedDt = GameManager::Get()->GetFixedDT();

    if (m_dashCooldownTimer > 0.f) m_dashCooldownTimer -= fixedDt;
    if (m_wallJumpTimer     > 0.f) m_wallJumpTimer     -= fixedDt;

    if (m_isGrounded || m_isOnWall)
    {
        m_canDoubleJump   = true;
        m_hasDoubleJumped = false;
        m_canTripleJump   = true;
        m_hasTripleJump   = false;
        if (m_dashCooldownTimer <= 0.f)
            m_canDash = true;
    }

    if (m_wantsDash && !m_isDashing && m_canDash)
    {
        m_isDashing         = true;
        m_dashTimer         = m_dashDuration;
        m_dashCooldownTimer = m_dashCooldown;
        m_canDash           = false;
        m_canDoubleDash     = true;

        m_canDoubleJump     = false;
        m_canTripleJump     = false;

        float dashDir = (m_inputX != 0.f)
            ? (m_inputX > 0.f ? 1.f : -1.f)
            : (m_transform->GetFlip() == FLIP_HORIZONTAL ? -1.f : 1.f);

        Vector2f dashVel = m_rb->GetVelocity();
        dashVel.x = dashDir * m_dashForce;
        dashVel.y = 0.f;
        m_rb->SetVelocity(dashVel);

        if (m_canDoubleDash && GotDashBoost(true))
        {
            dashDir = (m_inputX != 0.f)
                ? (m_inputX > 0.f ? 1.f : -1.f)
                : (m_transform->GetFlip() == FLIP_HORIZONTAL ? -1.f : 1.f);

            Vector2f dashVel = m_rb->GetVelocity();
            dashVel.x = dashDir * m_dashForce;
            dashVel.y = 0.f;
            m_rb->SetVelocity(dashVel);
            m_canDoubleDash     = false;
        }
    }

    m_wantsDash = false;

    if (m_isDashing)
    {
        m_dashTimer -= fixedDt;
        if (m_dashTimer <= 0.f) m_isDashing = false;
        m_wantsJump        = false;
        m_wantsJumpRelease = false;
        return;
    }

    Vector2f vel = m_rb->GetVelocity();
    if (m_wallJumpTimer <= 0.f)
        vel.x = m_inputX * m_moveSpeed;
    m_rb->SetVelocity(vel);

    if (!m_isGrounded && !m_isOnWall)
        m_coyoteFrames++;
    else
        m_coyoteFrames = 0;

    bool canJump = m_isGrounded || m_isOnWall || (m_coyoteFrames < COYOTE_MAX);

    if (m_wantsJump)
    {
        if (canJump)
        {
            Vector2f jumpVel = m_rb->GetVelocity();
            if (m_isOnWall && !m_isGrounded)
            {
                jumpVel.x       = -m_wallDir * m_wallJumpForceX;
                jumpVel.y       = -m_wallJumpForceY;
                m_wallJumpTimer = m_wallJumpDuration;
                m_isOnWall      = false;
            }
            else
            {
                jumpVel.y = -m_jumpForce;
            }
            m_rb->SetVelocity(jumpVel);
            m_isGrounded   = false;
            m_coyoteFrames = COYOTE_MAX;
        }
        else if (m_canDoubleJump && !m_hasDoubleJumped)
        {
            Vector2f jumpVel = m_rb->GetVelocity();
            jumpVel.y        = -m_jumpForce;
            m_rb->SetVelocity(jumpVel);
            m_hasDoubleJumped = true;
            m_canDoubleJump   = false;
        }
        else if (m_canTripleJump && !m_hasTripleJump && GotJumpBoost(true))
        {
            Vector2f jumpVel = m_rb->GetVelocity();
            jumpVel.y = -m_jumpForce;
            m_rb->SetVelocity(jumpVel);
            m_hasTripleJump = true;
            m_canTripleJump = false;
        }
        
        m_wantsJump = false;
    }

    if (m_wantsJumpRelease)
    {
        Vector2f v = m_rb->GetVelocity();
        if (v.y < 0.f) v.y *= 0.45f;
        m_rb->SetVelocity(v);
        m_wantsJumpRelease = false;
    }
}

void PlayerController::OnCollisionEnter(Collider* _self, Collider* _other)
{
    if (_self->IsTrigger()) return;
    CollisionSide side = _other->GetSide();
    if (side == CollisionSide::Top)   m_isGrounded = true;
    if (side == CollisionSide::Left || side == CollisionSide::Right)
    {
        m_isOnWall = true;
        m_wallDir  = (side == CollisionSide::Right) ? 1 : -1;
    }
}

void PlayerController::OnCollisionStay(Collider* _self, Collider* _other)
{
    if (_self->IsTrigger()) return;
    CollisionSide side = _other->GetSide();
    if (side == CollisionSide::Top)   m_isGrounded = true;
    if (side == CollisionSide::Left || side == CollisionSide::Right)
    {
        m_isOnWall = true;
        m_wallDir  = (side == CollisionSide::Right) ? 1 : -1;
    }
}

void PlayerController::OnCollisionExit(Collider* _self, Collider* _other)
{
    if (_self->IsTrigger()) return;
    CollisionSide side = _other->GetSide();
    if (side == CollisionSide::Top)                                      m_isGrounded = false;
    if (side == CollisionSide::Left || side == CollisionSide::Right)     m_isOnWall   = false;
}

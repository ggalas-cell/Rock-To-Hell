#pragma once
#include "Component.h"
#include "Updatable.h"
#include "FixedUpdatable.h"
#include "Collidable.h"
#include "Vector2f.h"

class Rigidbody2D;
class TransformComponent;
class Collider;


class PlayerController : public Component, public Updatable, public FixedUpdatable, public Collidable
{
private:
    Rigidbody2D*        m_rb        = nullptr;
    TransformComponent* m_transform = nullptr;

    // --- Tuning ---
    float m_moveSpeed       = 220.f;
    float m_jumpForce       = 520.f;
    float m_dashForce       = 900.f;
    float m_dashDuration    = 0.12f;
    float m_dashCooldown    = 0.5f;
    float m_wallJumpForceX  = 400.f;
    float m_wallJumpForceY  = 480.f;
    float m_wallJumpDuration = 0.2f;

    // --- Input intent ---
    float m_inputX          = 0.f;
    bool  m_wantsJump       = false;
    bool  m_wantsJumpRelease = false;
    bool  m_wantsDash       = false;
    bool  m_jumpHeld        = false;
    bool  m_dashHeld        = false;

    // --- State ---
    bool  m_isGrounded      = false;
    bool  m_isOnWall        = false;
    int   m_wallDir         = 0;
    bool  m_canDoubleJump   = false;
    bool  m_hasDoubleJumped = false;
    bool  m_canTripleJump   = false;
    bool  m_hasTripleJump   = false;
    bool  m_isDashing       = false;
    bool  m_canDash         = false;
    bool  m_canDoubleDash   = false;

    float m_dashTimer           = 0.f;
    float m_dashCooldownTimer   = 0.f;
    float m_wallJumpTimer       = 0.f;

    int   m_coyoteFrames    = 0;
    static constexpr int COYOTE_MAX = 6;

public:
    void Update()      override;
    void FixedUpdate() override;

    void OnCollisionEnter(Collider* _self, Collider* _other) override;
    void OnCollisionStay(Collider* _self, Collider* _other)  override;
    void OnCollisionExit(Collider* _self, Collider* _other)  override;

    bool  IsGrounded()  const { return m_isGrounded; }
    bool  IsOnWall()    const { return m_isOnWall; }
    bool  IsDashing()   const { return m_isDashing; }
    float GetInputX()   const { return m_inputX; }
    

    bool GotJumpBoost(bool b)     { return b; }
    bool GotDashBoost(bool b)     { return b; }
    void SetMoveSpeed(float s)    { m_moveSpeed = s; }
    void SetJumpForce(float f)    { m_jumpForce = f; }
    void SetDashForce(float f)    { m_dashForce = f; }
    void SetDashCooldown(float c) { m_dashCooldown = c; }
};

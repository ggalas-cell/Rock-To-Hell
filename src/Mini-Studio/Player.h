#pragma once
#include "Component.h"
#include "Updatable.h"
#include "FixedUpdatable.h"
#include "Collidable.h"
#include <SFML/Window.hpp>
#include "Vector2f.h"


class Player : public Component, public Updatable, public FixedUpdatable, public Collidable {

	enum PlayerAnimState {
		Heal,
		Idle,
		Walk,
		Run,
		DownAir,
		AirAttack,
		Attack,
		Jump,
		Fall,
		OnWall,
		WallJump,
		TakingDamage,
		DoubleJump,
		SpecialAttack,
		
		Count

	};

	enum Joytick {
		LeftX,
		LeftY,
		Trigger,
		RightX = 4,
		RightY,

	};

	PlayerAnimState mAnimState;
	float m_speed;
	Vector2f m_direction;
	sf::Keyboard::Key m_moveLeftKey;
	sf::Keyboard::Key m_moveRightKey;
	sf::Keyboard::Key m_moveJumpKey;
	sf::Keyboard::Key m_moveDashKey;
	sf::Keyboard::Key m_healKey;

	float mJoystickMoved;

	bool mMovingLeft;
	bool mMovingRight;
	bool mJumping;
	bool mCanDoubleJump;
	bool mDashing;
	bool mCanDash;
	bool mOnGround;
	bool mOnWall;
	bool mIsHeal;
	bool mJoystickMoving;
	float joystickValue;
	float mWallJumpDuration;
	float mWallJumpTimer;
	float mDashDuration;
	float mDashTimer;
	float mDashCooldownDuration;
	float mDashCooldownTimer;


	Vector2f m_lastSafePos;

	bool mControlActive;

public:
	Player();
	friend class AttackComponent;
	friend class SpecialAttackComponent;
	void Update() override;
	void FixedUpdate() override;
	PlayerAnimState GetAnimeState() { return mAnimState; }
	void SetAnimeState(PlayerAnimState newState) { mAnimState = newState; }
	void SetControlActive(bool b) { mControlActive = b; }
	bool IsControlActive() { return mControlActive; }
	void OnCollisionEnter(Collider* _self, Collider* _other)override;
	void OnCollisionStay(Collider* _self, Collider* _other)override;
	void OnCollisionExit(Collider* _self, Collider* _other)override;
};
#include "Player.h"
#include "Collider.h"
#include "Entity.h"
#include "Rigidbody2D.h"
#include "GameManager.h"
#include "InputManager.h"
#include "Animation.h"
#include "Music.h"
#include "SoulComponent.h"
#include <iostream>
#include "Sound.h"
#include <nlohmann/json.hpp>
#include "HealthComponent.h"	
#include "TagComponent.h"
#include "TransformComponent.h"
#include "BoxCollider.h"
#include "RotBoxCollider.h"
#include <fstream>
using json = nlohmann::json;

Player::Player() {

	m_speed = 0.6f;
	m_direction = { 0,0 };
	m_moveLeftKey = sf::Keyboard::Q;
	m_moveRightKey = sf::Keyboard::D;
	m_moveJumpKey = sf::Keyboard::Space;
	m_moveDashKey = sf::Keyboard::E;
	m_healKey = sf::Keyboard::H;


	mMovingLeft = false;
	mMovingRight = false;
	mJumping = false;
	mCanDoubleJump = false;
	mDashing = false;
	mCanDash = false;
	mOnGround = false;
	mOnWall = false;
	mJoystickMoving = false;
	joystickValue = 0.f;
	mWallJumpDuration = 0.25f;
	mWallJumpTimer = 0.f;
	mDashDuration = 0.2f;
	mDashTimer = 0.f;
	mDashCooldownDuration = 1.f;
	mDashCooldownTimer = 0.f;

	mControlActive = true;

}

void Player::Update() {
	InputManager* im = InputManager::Get();

	if (mControlActive)
	{
		SoulComponent* soul = mOwner->GetComponent<SoulComponent>();
		if (soul->GetCurrentSoul() >= soul->GetMaxSoul()) {
			mIsHeal = im->IsKeyHeld(m_healKey) || im->IsControllerHeld(1);
		}

		mMovingLeft = im->IsKeyHeld(m_moveLeftKey);

		mMovingRight = im->IsKeyHeld(m_moveRightKey);

		mJumping = im->IsKeyDown(m_moveJumpKey) || im->IsControllerDown(0);
		mJoystickMoved = im->GetJoystickAxis(sf::Joystick::Axis::X);

		mDashing = im->IsKeyDown(m_moveDashKey) || im->IsControllerDown(5);
	}
	else
	{
		mMovingLeft = false;
		mMovingRight = false;
		mJumping = false;
		mDashing = false;
	}




	mJoystickMoving = im->GetJoystickAxis(sf::Joystick::Axis::X);
	if (mJoystickMoving) joystickValue = im->GetJoystickAxis(sf::Joystick::Axis::X);
}

void Player::FixedUpdate()
{
	float deltatime = GameManager::Get()->GetFixedDT();
	InputManager* im = InputManager::Get();
	Rigidbody2D* rb = mOwner->GetComponent<Rigidbody2D>();
	std::string currentAnim;
	Vector2f velocity = rb->GetVelocity();

	if (mDashTimer <= 0.f)
	{
		if (mOnWall && !mOnGround && velocity.y >= 0.f)
			rb->AddForce({ 0,-1750 });

		if (mOnGround || mOnWall)
		{
			mCanDoubleJump = true;
			if (mDashCooldownTimer <= 0.f)
				mCanDash = true;
		}

		if (mWallJumpTimer > 0.f)
			mWallJumpTimer -= deltatime;

		if (mDashCooldownTimer > 0.f)
			mDashCooldownTimer -= deltatime;

		if (mMovingLeft && mOnGround && mWallJumpTimer <= 0.f)
			mMovingRight ? (velocity.x = 0) : (velocity.x = -m_speed * 500);

		else if (mJoystickMoved)
			velocity.x = m_speed * im->GetJoystickAxis(sf::Joystick::Axis::X) * 500;

		else if (mMovingRight && mOnGround && mWallJumpTimer <= 0.f)
			mMovingLeft ? (velocity.x = 0) : (velocity.x = m_speed * 500);

		else if (mMovingLeft && !mOnGround && !mOnWall && mWallJumpTimer <= 0.f)
			velocity.x = std::min(velocity.x, -m_speed * 200);

		else if (mMovingRight && !mOnGround && !mOnWall && mWallJumpTimer <= 0.f)
			velocity.x = std::max(velocity.x, +m_speed * 200);
		else
		{
			if (velocity.x > 0)
				velocity.x -= 0.7f;
			else if (velocity.x < 0)
				velocity.x += 0.7f;

			if (mOnGround)
				velocity.x = 0;
		}


		if (mJumping)
		{

			mJumping = false;
			if (mCanDoubleJump)
			{
				if (!mOnGround && !mOnWall)
				{
					mCanDoubleJump = false;
					mCanDash = false;
				}
				velocity.y = -800;
				if (mOnWall && !mOnGround)
				{

					velocity.x = m_direction.x;
					mWallJumpTimer = mWallJumpDuration;
				}
			}
		}

		if (mDashing && mCanDash)
		{
			mDashTimer = mDashDuration;
			mDashCooldownTimer = mDashCooldownDuration;
			mCanDash = false;
			mCanDoubleJump = false;
		}
	}
	else
	{
		if (velocity.x != 0)
		{
			velocity.y = 0;
			if (velocity.x > 0)
				velocity.x = 1000;
			if (velocity.x < 0)
				velocity.x = -1000;
		}


		mDashTimer -= GameManager::Get()->GetFixedDT();
		if (mDashTimer <= 0.f)
			velocity.x = 0;
	}


	if (mOnGround)
		m_lastSafePos = mOwner->GetComponent<TransformComponent>()->GetPos();

	rb->SetVelocity(velocity);






	if (velocity.x > 0.f)
		mOwner->GetComponent<TransformComponent>()->SetFlip(FLIP_NONE);
	else if (velocity.x < 0.f)
		mOwner->GetComponent<TransformComponent>()->SetFlip(FLIP_HORIZONTAL);

	if (GetAnimeState() == PlayerAnimState::Attack) {
		currentAnim = "attack";
		if (mOwner->GetComponent<Animation>()->IsFinish()) {
			SetAnimeState(PlayerAnimState::Idle);
		}
	} else if (GetAnimeState() == PlayerAnimState::SpecialAttack) {
		currentAnim = "specialAttack";
		if (mOwner->GetComponent<Animation>()->IsFinish()) {
			SetAnimeState(PlayerAnimState::Idle);
		}
	}
	else if (mIsHeal) {
		currentAnim = "heal";
		SetAnimeState(PlayerAnimState::Heal);
		if (mOwner->GetComponent<Animation>()->IsFinish()) {

			mOwner->GetComponent<HealthComponent>()->Heal();
			SoulComponent* soul = mOwner->GetComponent<SoulComponent>();
			soul->SpendSoul(soul->GetMaxSoul());
			mIsHeal = false;
			SetAnimeState(PlayerAnimState::Idle);

		}

	}
	else if ((mMovingLeft || mMovingRight || mJoystickMoved) && mOnGround)
	{
		currentAnim = "run";
		SetAnimeState(PlayerAnimState::Run);
	}
	else if (!mOnGround && mOnWall)
	{
		if (m_direction.x > 0.f)
			mOwner->GetComponent<TransformComponent>()->SetFlip(FLIP_NONE);
		else if (m_direction.x < 0.f)
			mOwner->GetComponent<TransformComponent>()->SetFlip(FLIP_HORIZONTAL);
		currentAnim = "onWall";
		SetAnimeState(PlayerAnimState::OnWall);
	}
	else if (!mOnGround && !mOnWall && velocity.y > 0.f)
	{
		currentAnim = "fall";
		SetAnimeState(PlayerAnimState::Fall);
	}
	else if (!mOnGround && !mOnWall && velocity.y < 0.f)
	{
		if (m_direction.x != 0)
		{
			currentAnim = "wallJump";
			SetAnimeState(PlayerAnimState::WallJump);
		}
		else
		{
			currentAnim = "jump";
			SetAnimeState(PlayerAnimState::Jump);
		}
	}
	else if (!mOnGround && mOnWall) {
		currentAnim = "onWall";
		mAnimState = PlayerAnimState::OnWall;
	}
	else
	{
		currentAnim = "idle";
		mAnimState = PlayerAnimState::Idle;
	}

	mOwner->GetComponent<Animation>()->SetIndexY(mAnimState);
	if (mOwner->GetComponent<Animation>()->GetCurrentAnimName() != currentAnim) {
		mOwner->GetComponent<Animation>()->SetCurrentAnim(currentAnim);
	}
}

void Player::OnCollisionEnter(Collider * _self, Collider * _other)
{
	if (_self->IsTrigger() == false)
	{
		Entity* o = _other->GetOwner();
		if (TagComponent* tc = o->GetComponent<TagComponent>())
		{
			if (tc->Is("Collisions"))
			{
				if (_other->GetSide() == CollisionSide::Top)
				{
					mOnGround = true;
				}
				else if (_other->GetSide() == CollisionSide::Left || _other->GetSide() == CollisionSide::Right)
				{
					if (mOnWall == false) mOwner->GetComponent<Rigidbody2D>()->SetVelocity(mOwner->GetComponent<Rigidbody2D>()->GetVelocity() / 2.f);
					mOnWall = true;
				}
			}
			if (o->GetComponent<TagComponent>()->Is("Kill_zone"))
			{
				mOwner->GetComponent<TransformComponent>()->SetPos(m_lastSafePos);
				mOwner->GetComponent<Rigidbody2D>()->SetVelocity({ 0.f,0.f });
				mOwner->GetComponent<HealthComponent>()->TakeDamage();
			}
		}
	}
}

void Player::OnCollisionStay(Collider * _self, Collider * _other)
{
	if (_self->IsTrigger() == false)
	{
		Entity* o = _other->GetOwner();
		if (TagComponent* tc = o->GetComponent<TagComponent>())
		{
			if (tc->Is("Collisions"))
			{
				if (_other->GetSide() == CollisionSide::Top)
				{
					mOnGround = true;
				}
				else if (_other->GetSide() == CollisionSide::Left || _other->GetSide() == CollisionSide::Right)
				{
					mOnWall = true;
					if (_other->GetSide() == CollisionSide::Left)
					{
						if (mOwner->GetComponent<Rigidbody2D>()->GetVelocity().x <= 0)
							m_direction.x = -500;
						else
							m_direction.x = 0;
					}
					else if (_other->GetSide() == CollisionSide::Right)
					{
						if (mOwner->GetComponent<Rigidbody2D>()->GetVelocity().x >= 0)
							m_direction.x = 500;
						else
							m_direction.x = 0;
					}
				}
			}
		}
	}
}

void Player::OnCollisionExit(Collider * _self, Collider * _other)
{
	if (_self->IsTrigger() == false)
	{
		Entity* o = _other->GetOwner();
		if (TagComponent* tc = o->GetComponent<TagComponent>())
		{
			if (tc->Is("Collisions"))
			{
				if (_other->GetSide() == CollisionSide::Top)
				{
					mOnGround = false;
				}
				else if (_other->GetSide() == CollisionSide::Left || _other->GetSide() == CollisionSide::Right || !mOnGround)
				{
					mOnWall = false;
				}
			}
		}
	}
}
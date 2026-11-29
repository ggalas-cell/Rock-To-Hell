#include "TestScene.h"
#include "Player.h"
#include "Rigidbody2D.h"
#include "BoxCollider.h"
#include "RotBoxCollider.h"
#include "TransformComponent.h"
#include "SpriteRenderer.h"
#include "Animation.h"
#include "TagComponent.h"
#include "Json.h"
#include "Music.h"
#include "Sound.h"
#include "Boss.h"
#include "AssetManager.h"
#include "AudioManager.h"
#include "Camera.h"
#include "LevelLoader.h"
#include "LevelRenderer.h"
#include "InteractionComponent.h"
#include "Vector2f.h"
#include "PlayerController.h"
#include "AttackComponent.h"
#include "SpecialAttackComponent.h"
#include "HudComponent.h"
#include "SceneManager.h"
#include "HealthComponent.h"
#include "KnockbackComponent.h"
#include "RangedEnemy.h"
#include "MeleeEnemy.h"
#include "CollisionLayers.h"
#include "SoulComponent.h"

#include <fstream>

void TestScene::OnEnter() {

	AssetManager::Get()->SetPath("../../assets/Images");
	AssetManager::Get()->LoadAssets();

	SoundManager::Get()->SetPath("../../assets/Audios/Sons");
	SoundManager::Get()->LoadSounds();

	LevelLoader::Load("../../assets/LevelEditor/Levels/TestLevel.tmx", "CollisionSpriteTemp");
}

void TestScene::OnUpdate()
{
	if (m_player->GetComponent<Camera>() == nullptr)
	{
		Vector2f levelSize = FindByTag("LevelMap")->GetComponent<LevelRenderer>()->GetLevelSize();
		m_player->AddComponent<Camera>(levelSize.x, levelSize.y);
	}

}

void TestScene::OnExit() {
	m_player->GetComponent<Music>()->Stop();
	delete m_player;
	m_player = nullptr;
}

void TestScene::Create(const std::string& entity, float _posX, float _posY, int _width, int _height, float _rot)
{
	if (entity == "Collisions")
	{
		Entity* collider = CreateEntity();
		TransformComponent* transform = collider->GetComponent<TransformComponent>();

		if (_rot != 0.f)
		{
			float rad = _rot * (3.14159265f / 180.f);
			float cosA = std::cos(rad);
			float sinA = std::sin(rad);

			float localCx = _width * 0.5f;
			float localCy = _height * 0.5f;

			float worldCx = _posX + localCx * cosA - localCy * sinA;
			float worldCy = _posY + localCx * sinA + localCy * cosA;

			transform->SetPos({ worldCx, worldCy });
			collider->AddComponent<RotBoxCollider>(_width, _height, ENV_LAYER, PLAYER_LAYER | ENEMY_LAYER , _rot);
		}
		else
		{
			transform->SetPos({ _posX + _width * 0.5f, _posY + _height * 0.5f });
			collider->AddComponent<BoxCollider>(_width, _height, ENV_LAYER, PLAYER_LAYER | ENEMY_LAYER);
		}
		collider->AddComponent<TagComponent>(entity);
	}
	else if (entity == "Kill_zone")
	{
		Entity* collider = CreateEntity();
		TransformComponent* transform = collider->GetComponent<TransformComponent>();
		transform->SetPos({ _posX + _width * 0.5f, _posY + _height * 0.5f });
		collider->AddComponent<BoxCollider>(_width, _height, ENV_LAYER, PLAYER_LAYER)->SetTrigger(true);
		collider->AddComponent<TagComponent>(entity);
	}
	else if (entity == "Player")
	{
		m_player = CreateEntity();

		Rigidbody2D* rb = m_player->AddComponent<Rigidbody2D>(1.f, true, 0.f);
		rb->SetGravity({ 0.f, 20.f });

		m_player->GetComponent<TransformComponent>()->SetScale(0.5f, 0.5f);

		BoxCollider* collider = m_player->AddComponent<BoxCollider>(75.f / 2.f, 110.f / 2.f, PLAYER_LAYER, PLAYER_LAYER | ENV_LAYER);
		//collider->SetVisible(true);
		m_player->GetComponent<TransformComponent>()->SetPos(_posX, _posY);

		SpriteRenderer* playerSprite = m_player->AddComponent<SpriteRenderer>();
		playerSprite->Load("playerSprites");
		playerSprite->SetOffset(0.f / 2.f, -25.f / 2.f);


		Music* music = m_player->AddComponent<Music>();
		music->Load("../../assets/Audios/Musiques/music-game.ogg", true);
		music->SetVolume(2);
		music->Play();

		m_player->AddComponent<Sound>();


		m_player->AddComponent<TagComponent>("player");

		m_player->AddComponent<Animation>()->LoadAnimInfos("../../assets/Json/player.json");

		m_player->AddComponent<Player>();
		//m_player->AddComponent<PlayerController>();
		m_player->AddComponent<AttackComponent>();
		m_player->AddComponent<SoulComponent>();
		m_player->AddComponent<SpecialAttackComponent>();
		m_player->AddComponent<HudComponent>();

		auto* hp = m_player->AddComponent<HealthComponent>(5, 6, 0.8f);
		
		hp->SetOnDeath([]() {SceneManager::Get()->ChangeScene("GameOverScene"); });


	}
	else if (entity == "Interactible")
	{
		Entity* interactible = CreateEntity();
		interactible->GetComponent<TransformComponent>()->SetPos(_posX, _posY);
		BoxCollider* bc = interactible->AddComponent<BoxCollider>(10.f, 30.f, ENV_LAYER, PLAYER_LAYER);
		bc->SetTrigger(true);
		bc->SetVisible(true);
		interactible->AddComponent<InteractionComponent>();
		interactible->AddComponent<TagComponent>(entity);
	}
	else if (entity == "RangedEnemy")
	{
		Entity* e = CreateEntity();
		e->AddComponent<TagComponent>("enemy");
		e->GetComponent<TransformComponent>()->SetPos(
			Vector2f((float)_posX, (float)_posY));
		e->GetComponent<TransformComponent>()->SetScale(0.25, 0.25);

		auto* rb = e->AddComponent<Rigidbody2D>(1.f, true, 0.f);
		rb->SetGravity(Vector2f(0.f, 20.f));

		e->AddComponent<BoxCollider>(30. * 1.55, 46.f * 1.75, ENEMY_LAYER, ENV_LAYER);
		e->AddComponent<HealthComponent>(2);
		//e->AddComponent<KnockbackComponent>();
		SpriteRenderer* r = e->AddComponent<SpriteRenderer>();
		r->SetOffset(0, -10);
		r->Load("rangedSprite");
		e->AddComponent<Animation>()->LoadAnimInfos("../../assets/Json/ranged.json");
		RangedEnemy* enemy = e->AddComponent<RangedEnemy>();
		enemy->scene = this;
	}
	else if (entity == "MeleeEnemy")
	{
		Entity* e = CreateEntity();
		e->AddComponent<TagComponent>("enemy");
		e->GetComponent<TransformComponent>()->SetPos(
			Vector2f((float)_posX, (float)_posY));
		e->GetComponent<TransformComponent>()->SetScale(0.25, 0.25);
		Rigidbody2D* rb = e->AddComponent<Rigidbody2D>(1.f, true, 0.f);
		rb->SetGravity(Vector2f(0.f, 20.f));

		e->AddComponent<BoxCollider>(30. * 1.25, 46.f * 1.5, ENEMY_LAYER, ENV_LAYER);
		e->AddComponent<HealthComponent>(2);
		//e->AddComponent<KnockbackComponent>();
		SpriteRenderer* r = e->AddComponent<SpriteRenderer>();
		r->SetOffset(0, -2);
		r->Load("meleeSprite");

		e->AddComponent<Animation>()->LoadAnimInfos("../../assets/Json/melee.json");
		MeleeEnemy* enemy = e->AddComponent<MeleeEnemy>();
		enemy->scene = this;
		}
	else if (entity == "Boss") {
		Entity* bossEntity = CreateEntity();
		bossEntity->AddComponent<TagComponent>("boss");
		bossEntity->GetComponent<TransformComponent>()->SetPos(
			Vector2f((float)_posX, (float)_posY));
		auto* bRb = bossEntity->AddComponent<Rigidbody2D>(5.f, true, 0.f);
		bRb->SetGravity(Vector2f(0.f, 20.f));
		bossEntity->AddComponent<BoxCollider>(75.f, 110.f, ENEMY_LAYER, ENV_LAYER);


		SpriteRenderer* r = bossEntity->AddComponent<SpriteRenderer>();
		r->SetOffset(0, -35);
		r->Load("bossSprite");

		bossEntity->AddComponent<Animation>()->LoadAnimInfos("../../assets/Json/boss.json");


		auto* bossHealth = bossEntity->AddComponent<HealthComponent>(20, 20, 0.f);
		bossHealth->SetOnDeath([]() { /* TODO: victory screen */ });

		auto* boss = bossEntity->AddComponent<Boss>();
		boss->scene = this;

		bossHealth->SetOnHit([boss](int damage) {
			if (boss->GetCurrentState() == 4)
				boss->enragedDamageTaken += damage;
			});
	}
}

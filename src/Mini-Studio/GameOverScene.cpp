#include "GameOverScene.h"
#include "SpriteRenderer.h"
#include "Animation.h"
#include "TransformComponent.h"
#include "GameManager.h"
#include "CollisionLayers.h"
#include "BoxCollider.h"
#include "TagComponent.h"
#include "CircleCollider.h"
#include "MouseComponent.h"
#include <iostream>

void GameOverScene::OnUpdate()
{
	if (deathAnim->GetComponent<Animation>()->IsFinish())
	{
		restartButton->GetComponent<SpriteRenderer>()->SetOpacity(255);
		menuButton->GetComponent<SpriteRenderer>()->SetOpacity(255);
		quitButton->GetComponent<SpriteRenderer>()->SetOpacity(255);
		mouse->GetComponent<SpriteRenderer>()->SetOpacity(255);
	}
}

void GameOverScene::OnEnter()
{
	{
		deathAnim = CreateEntity();
		TransformComponent* tc = deathAnim->GetComponent<TransformComponent>();
		tc->setPosition(GameManager::Get()->GetWindowWidth() / 2, GameManager::Get()->GetWindowHeight() / 2);
		tc->SetScale(2.1f, 2.1f);
		deathAnim->AddComponent<SpriteRenderer>()->Load("deathSprite");
		Animation* anim = deathAnim->AddComponent<Animation>();
		anim->LoadAnimInfos("../../assets/Json/death.json");
		anim->SetCurrentAnim("death");
	}

	{
		restartButton = CreateEntity();
		TransformComponent* tc = restartButton->GetComponent<TransformComponent>();
		tc->SetPos(361 / 2, 1000 / 2);
		tc->setScale(1.3f, 1.3f);
		restartButton->AddComponent<BoxCollider>(359, 142, ENV_LAYER, ENV_LAYER);
		restartButton->AddComponent<TagComponent>("RestartButton");
		SpriteRenderer* sr = restartButton->AddComponent<SpriteRenderer>();
		sr->Load("restart");
		sr->SetOpacity(0);
	}

	{
		menuButton = CreateEntity();
		TransformComponent* tc = menuButton->GetComponent<TransformComponent>();
		tc->SetPos(361 / 2, (1000 / 2) + 200);
		tc->setScale(1.3f, 1.3f);
		menuButton->AddComponent<BoxCollider>(365, 143, ENV_LAYER, ENV_LAYER);
		menuButton->AddComponent<TagComponent>("MenuButton");
		SpriteRenderer* sr = menuButton->AddComponent<SpriteRenderer>();
		sr->Load("menu");
		sr->SetOpacity(0);
	}

	{
		quitButton = CreateEntity();
		quitButton->GetComponent<TransformComponent>()->SetPos(361 / 2, (1000 / 2) + 400);
		quitButton->AddComponent<BoxCollider>(365, 143, ENV_LAYER, ENV_LAYER);
		quitButton->AddComponent<TagComponent>("QuitButton");
		SpriteRenderer* sr = quitButton->AddComponent<SpriteRenderer>();
		sr->Load("quit");
		sr->SetOpacity(0);
	}

	{
		mouse = CreateEntity();
		mouse->GetComponent<TransformComponent>()->SetScale(0.5f, 0.5f);
		mouse->AddComponent<CircleCollider>(10, ENV_LAYER, ENV_LAYER);
		SpriteRenderer* sr = mouse->AddComponent<SpriteRenderer>();
		sr->Load("cursor");
		sr->SetOffset(45, 45);
		mouse->AddComponent<MouseComponent>();
		sr->SetOpacity(0);
	}
}

void GameOverScene::OnExit()
{
}

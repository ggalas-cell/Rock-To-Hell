#include "MenuScene.h"
#include "Entity.h"
#include "SpriteRenderer.h"
#include "InputManager.h"
#include "TransformComponent.h"
#include "TagComponent.h"
#include "SceneManager.h"
#include "TestScene.h"
#include <iostream>
#include "BoxCollider.h"
#include "CircleCollider.h"
#include "MouseComponent.h"
#include "Music.h"
#include "CollisionLayers.h"

void MenuScene::OnEnter() {
	Entity* bg = CreateEntity();
	bg->AddComponent<BoxCollider>(1920, 1200, ENV_LAYER, ENV_LAYER);
	bg->GetComponent<TransformComponent>()->SetPos(1920 / 2, 1200 / 2);
	bg->AddComponent<SpriteRenderer>()->Load("background");

	mMusic = CreateEntity();
	mMusic->AddComponent<Music>()->Load("../../assets/Audios/Musiques/music-menu.ogg", true);
	mMusic->GetComponent<Music>()->SetVolume(50);
	mMusic->GetComponent<Music>()->Play();



	Entity* playButton = CreateEntity();
	playButton->GetComponent<TransformComponent>()->SetPos(361 / 2, 1200 / 2);
	playButton->AddComponent<BoxCollider>(359, 142, ENV_LAYER, ENV_LAYER);
	playButton->AddComponent<TagComponent>("PlayButton");
	playButton->AddComponent<SpriteRenderer>()->Load("play");

	Entity* QuitButton = CreateEntity();
	QuitButton->GetComponent<TransformComponent>()->SetPos(361 / 2, (1200 / 2) + 200);
	QuitButton->AddComponent<BoxCollider>(365, 143, ENV_LAYER, ENV_LAYER);
	QuitButton->AddComponent<TagComponent>("QuitButton");
	SpriteRenderer* sr = QuitButton->AddComponent<SpriteRenderer>();
	sr->Load("quit");
	sr->Resize(361, 136);

	Entity* mouse = CreateEntity();
	mouse->GetComponent<TransformComponent>()->SetScale(0.5f,0.5f);
	mouse->AddComponent<CircleCollider>(10, ENV_LAYER, ENV_LAYER);
	SpriteRenderer* sr2 = mouse->AddComponent<SpriteRenderer>();
	sr2->Load("cursor");
	sr2->SetOffset(45, 45);
	mouse->AddComponent<MouseComponent>();

}

void MenuScene::OnUpdate() {



	InputManager* im = InputManager::Get();
	if (im->IsKeyDown(sf::Keyboard::C)) {
		SceneManager::Get()->ChangeScene("GameOverScene");
	}

}

void MenuScene::OnExit() {
	if (mMusic != nullptr) {
		mMusic->GetComponent<Music>()->Stop();
	}
}
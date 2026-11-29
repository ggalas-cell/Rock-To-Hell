#include "MouseComponent.h"
#include "TransformComponent.h"
#include "Entity.h"
#include "InputManager.h"
#include "TagComponent.h"
#include "GameManager.h"
#include "SceneManager.h"
#include "SpriteRenderer.h"
#include "BoxCollider.h"
#include "Collider.h"
void MouseComponent::Update() {
	InputManager* im = InputManager::Get();
	mOwner->GetComponent<TransformComponent>()->SetPos(im->GetMousePos());
}

void MouseComponent::OnCollisionEnter(Collider* _self, Collider* _other) {
	Entity* other = _other->GetOwner();
	if (TagComponent* component = other->GetComponent<TagComponent>())
	{
		BoxCollider* collider = other->GetComponent<BoxCollider>();
		if (component->Is("PlayButton")) {
			SpriteRenderer* newSprite = other->GetComponent<SpriteRenderer>();
			newSprite->Load("onPlay");
			newSprite->Resize(collider->GetWidth(), collider->GetHeight());
		}
		else if (component->Is("QuitButton")) {
			SpriteRenderer* newSprite = other->GetComponent<SpriteRenderer>();
			newSprite->Load("onQuit");
			newSprite->Resize(collider->GetWidth(), collider->GetHeight());
		}
		else if (component->Is("MenuButton")) {
			SpriteRenderer* newSprite = other->GetComponent<SpriteRenderer>();
			newSprite->Load("onMenu");
			newSprite->Resize(collider->GetWidth(), collider->GetHeight());
		}
		else if (component->Is("RestartButton")) {
			SpriteRenderer* newSprite = other->GetComponent<SpriteRenderer>();
			newSprite->Load("onRestart");
			newSprite->Resize(collider->GetWidth(), collider->GetHeight());
		}
	}
}

void MouseComponent::OnCollisionExit(Collider* _self, Collider* _other) {
	Entity* other = _other->GetOwner();
	if (TagComponent* component = other->GetComponent<TagComponent>())
	{
		BoxCollider* collider = other->GetComponent<BoxCollider>();
		if (component->Is("PlayButton")) {
			SpriteRenderer* newSprite = other->GetComponent<SpriteRenderer>();
			newSprite->Load("play");
			newSprite->Resize(collider->GetWidth(), collider->GetHeight());
		}
		else if (component->Is("QuitButton")) {
			SpriteRenderer* newSprite = other->GetComponent<SpriteRenderer>();
			newSprite->Load("quit");
			newSprite->Resize(collider->GetWidth(), collider->GetHeight());
		}
		else if (component->Is("MenuButton")) {
			SpriteRenderer* newSprite = other->GetComponent<SpriteRenderer>();
			newSprite->Load("menu");
			newSprite->Resize(collider->GetWidth(), collider->GetHeight());
		}
		else if (component->Is("RestartButton")) {
			SpriteRenderer* newSprite = other->GetComponent<SpriteRenderer>();
			newSprite->Load("restart");
			newSprite->Resize(collider->GetWidth(), collider->GetHeight());
		}
	}
}

void MouseComponent::OnCollisionStay(Collider* _self, Collider* _other) {
	InputManager* im = InputManager::Get();
	if(im->IsMouseDown(sf::Mouse::Left)) {
		Entity* other = _other->GetOwner();
		if(TagComponent* component = other->GetComponent<TagComponent>())
		{ 
			if (component->Is("PlayButton")) {
				SceneManager::Get()->ChangeScene("TestScene");
			}
			else if (component->Is("QuitButton")) {
				GameManager::Get()->TerminateGame();
			}
			else if (component->Is("MenuButton")) {
				SceneManager::Get()->ChangeScene("MenuScene");
			}
			else if (component->Is("RestartButton")) {
				SceneManager::Get()->ChangeScene("TestScene");
			}
		}
		
	}
}
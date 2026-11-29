#include "InteractionComponent.h"
#include "Collider.h"
#include "Entity.h"
#include "TagComponent.h"
#include "Player.h"
#include "InputManager.h"

void InteractionComponent::Update()
{
	if (mPlayer != nullptr)
	{
		if (mPlayer->IsControlActive())
			mPlayer->SetControlActive(false);

		// generer deux upgrades random

		InputManager* im = InputManager::Get();
		if (im->IsMouseDown(sf::Mouse::Left))
		{
			// add upgrade 1 to player
			mPlayer->SetControlActive(true);
			mOwner->Destroy();
		}
		if (im->IsControllerDown(6))
		{
			// add upgrade 1 to player
			mPlayer->SetControlActive(true);
			mOwner->Destroy();
		}
		if (im->IsMouseDown(sf::Mouse::Right))
		{
			// add upgrade 2 to player
			mPlayer->SetControlActive(true);
			mOwner->Destroy();
		}
	}
}

void InteractionComponent::OnCollisionEnter(Collider* _self, Collider* _other)
{
	Entity* e = _other->GetOwner();
	if (TagComponent* component = e->GetComponent<TagComponent>())
		if (component->Is("Player"));
			mPlayer = e->GetComponent<Player>();
}

void InteractionComponent::OnCollisionStay(Collider* _self, Collider* _other)
{

}

void InteractionComponent::OnCollisionExit(Collider* _self, Collider* _other)
{

}
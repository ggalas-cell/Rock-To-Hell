#include "Projectile.h"
#include "TransformComponent.h"
#include "HealthComponent.h"
#include "TagComponent.h"
#include "Collider.h"
#include "Entity.h"
#include "Animation.h"
#include "GameManager.h"

void Projectile::FixedUpdate()
{
    float dt = GameManager::Get()->GetFixedDT();
    m_lifetimeTimer += dt;
    if (m_lifetimeTimer >= m_lifetime) { mOwner->Destroy(); return; }

    TransformComponent* tf = mOwner->GetComponent<TransformComponent>();
    if (tf)
    {
        Vector2f pos = tf->GetPos();
        pos.x += m_direction.x * m_speed * dt;
        pos.y += m_direction.y * m_speed * dt;
        tf->SetPos(pos);
    }
}

void Projectile::OnCollisionEnter(Collider* _self, Collider* _other)
{
    TagComponent* tag = _other->GetOwner()->GetComponent<TagComponent>();
    if (tag && tag->Is("enemy")) return;

    HealthComponent* health = _other->GetOwner()->GetComponent<HealthComponent>();
    if (health) health->TakeDamage(m_damage);

    mOwner->Destroy();
}

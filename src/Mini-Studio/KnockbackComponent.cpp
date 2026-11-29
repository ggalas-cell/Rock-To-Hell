#include "KnockbackComponent.h"
#include "Rigidbody2D.h"
#include "TransformComponent.h"
#include "Entity.h"
#include "GameManager.h"
#include <cmath>

void KnockbackComponent::ApplyKnockback(Vector2f sourcePos, float forceMult)
{
    if (!m_rb) m_rb = mOwner->GetComponent<Rigidbody2D>();
    if (!m_rb) return;

    auto* tf = mOwner->GetComponent<TransformComponent>();
    if (!tf) return;

    float dx = tf->GetPos().x - sourcePos.x;
    float dy = tf->GetPos().y - sourcePos.y;
    float len = std::sqrt(dx * dx + dy * dy);

    if (len < 0.001f) dx = 1.f, dy = 0.f, len = 1.f;

    Vector2f dir(dx / len, dy / len);

    Vector2f vel = m_rb->GetVelocity();
    vel.x = dir.x * m_force * forceMult;
    vel.y = -m_force * 0.3f * forceMult;
    m_rb->SetVelocity(vel);

    m_isKnockedBack  = true;
    m_knockbackTimer = m_duration;
}

void KnockbackComponent::Update()
{
    if (!m_isKnockedBack) return;

    m_knockbackTimer -= GameManager::Get()->GetDeltaTime();
    if (m_knockbackTimer <= 0.f)
    {
        m_knockbackTimer = 0.f;
        m_isKnockedBack  = false;
    }
}

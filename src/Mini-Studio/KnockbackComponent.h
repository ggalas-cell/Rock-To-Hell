#pragma once
#include "Component.h"
#include "Updatable.h"
#include "Vector2f.h"

class Rigidbody2D;

class KnockbackComponent : public Component, public Updatable
{
private:
    Rigidbody2D* m_rb           = nullptr;

    float m_force               = 400.f;   //knockback strength
    float m_duration            = 0.15f;   //knockback overrides movement

    bool  m_isKnockedBack       = false;
    float m_knockbackTimer      = 0.f;

public:
    void Update() override;

    void ApplyKnockback(Vector2f sourcePos, float forceMult = 1.f);

    bool IsKnockedBack() const { return m_isKnockedBack; }

    void SetForce(float f)    { m_force = f; }
    void SetDuration(float d) { m_duration = d; }
};

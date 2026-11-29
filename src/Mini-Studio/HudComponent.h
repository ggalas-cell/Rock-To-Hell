#pragma once
#include "Component.h"
#include "Updatable.h"
#include "Drawable.h"
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <array>

class HealthComponent;
class SoulComponent;

class HudComponent : public Component, public Updatable, public Drawable
{
private:
    HealthComponent* m_health   = nullptr;
    SoulComponent*   m_soul     = nullptr;

    std::array<sf::Texture, 7> m_hpTextures;
    sf::Sprite                 m_hpSprite;
    bool                       m_texturesLoaded = false;

    float m_hpX         = 20.f;
    float m_hpY         = 20.f;
    float m_hpScale     = 0.5f;

    float m_gaugeX      = 20.f;
    float m_gaugeY      = 100.f;
    float m_gaugeW      = 200.f;
    float m_gaugeH      = 14.f;

public:
    void Update() override;
    void Draw(sf::RenderWindow* _window) override;

private:
    void LoadTextures();
};

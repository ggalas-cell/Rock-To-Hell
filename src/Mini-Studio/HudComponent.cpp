#include "HudComponent.h"
#include "HealthComponent.h"
#include "SoulComponent.h"
#include "Entity.h"
#include "GameManager.h"
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/View.hpp>
#include <string>

void HudComponent::LoadTextures()
{
    m_hpTextures[0].loadFromFile("../../assets/Images/hp.png");
    for (int i = 1; i <= 6; i++)
        m_hpTextures[i].loadFromFile("../../assets/Images/hp" + std::to_string(i) + ".png");

    m_hpSprite.setTexture(m_hpTextures[0]);
    m_hpSprite.setScale(m_hpScale, m_hpScale);
    m_hpSprite.setPosition(m_hpX, m_hpY);
    m_texturesLoaded = true;
}

void HudComponent::Update()
{
    if (!m_health) m_health = mOwner->GetComponent<HealthComponent>();
    if (!m_soul)   m_soul   = mOwner->GetComponent<SoulComponent>();
    if (!m_texturesLoaded)  LoadTextures();
}

void HudComponent::Draw(sf::RenderWindow* _window)
{
    if (!_window || !m_texturesLoaded) return;

    sf::View screenView = _window->getDefaultView();
    sf::View gameView   = _window->getView();
    _window->setView(screenView);

    if (m_health)
    {
        int hearts = m_health->GetCurrentHearts();
        hearts     = std::max(0, std::min(hearts, 6));
        m_hpSprite.setTexture(m_hpTextures[hearts]);
        m_hpSprite.setScale(m_hpScale, m_hpScale);
        m_hpSprite.setPosition(m_hpX, m_hpY);
        _window->draw(m_hpSprite);
    }

    if (m_soul)
    {
        float ratio = m_soul->GetSoulRatio();

        sf::RectangleShape bg(sf::Vector2f(m_gaugeW, m_gaugeH));
        bg.setPosition(m_gaugeX, m_gaugeY);
        bg.setFillColor(sf::Color(40, 5, 5));
        bg.setOutlineColor(sf::Color(120, 0, 0));
        bg.setOutlineThickness(2.f);
        _window->draw(bg);

        if (ratio > 0.f)
        {
            sf::RectangleShape fill(sf::Vector2f(m_gaugeW * ratio, m_gaugeH));
            fill.setPosition(m_gaugeX, m_gaugeY);
            fill.setFillColor(m_soul->IsHealing()
                ? sf::Color(255, 80, 80)
                : sf::Color(200, 30, 30));
            _window->draw(fill);
        }

        sf::RectangleShape marker(sf::Vector2f(2.f, m_gaugeH));
        marker.setPosition(m_gaugeX + m_gaugeW * 0.5f, m_gaugeY);
        marker.setFillColor(sf::Color(255, 150, 150, 180));
        _window->draw(marker);
    }

    _window->setView(gameView);
}

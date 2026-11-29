#pragma once
#include "Scene.h"

class Entity;

class GameOverScene : public Scene
{
private:
	Entity* deathAnim;
	Entity* restartButton;
	Entity* menuButton;
	Entity* quitButton;
	Entity* mouse;

public:
	void OnUpdate() override;
	void OnEnter() override;
	void OnExit() override;

	void Create(const std::string& entity, float _posX, float _posY, int _width, int _height, float _rot) {};
};


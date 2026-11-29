#pragma once
#include "Scene.h";

class TestScene : public Scene {

	Entity* m_player;

public:
	void OnUpdate() override;
	void OnEnter() override;
	void OnExit() override;
	void Create(const std::string& entity, float _posX, float _posY, int _width, int _height, float _rot) override;
};
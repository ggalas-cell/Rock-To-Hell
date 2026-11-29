#include "Scene.h"



class MenuScene : public Scene {

private:
	Entity* mMusic;


public:

	void Create(const std::string& entity, float _posX, float _posY, int _width, int _height, float _rot) override {};

	void OnUpdate() override;
	void OnEnter() override;
	void OnExit() override;

};
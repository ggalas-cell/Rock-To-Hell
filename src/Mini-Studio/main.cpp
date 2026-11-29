#include <iostream>
#include "GameManager.h"
#include "InputManager.h"
#include "SceneManager.h"
#include "TestScene.h"
#include "MenuScene.h"
#include "GameOverScene.h"
#include <SFML/Window/Joystick.hpp>
using namespace std;
int main()
{
	//sf::err().rdbuf(NULL);

	std::cout << "Hello World" << std::endl;

	GameManager* game = GameManager::Get();
	SceneManager* sm = SceneManager::Get();

	game->Init("TEST", 1920, 1080, 60);
	
	sm->AddScene("MenuScene", new MenuScene);
	sm->AddScene("TestScene", new TestScene);
	sm->AddScene("GameOverScene", new GameOverScene);

	sm->SetStartScene("MenuScene");

	game->Run();


	//while (true) {

	//	sf::Event event;
	//	while (window->pollEvent(event)) {
	//		switch (event.type) {
	//		case sf::Event::JoystickConnected:
	//			std::cout << "joystick connected";
	//			break;
	//		case sf::Event::JoystickButtonPressed : 
	//			
	//			std::cout << "bouton presse : " << event.joystickButton.button << std::endl;
	//			break;
	//		case sf::Event::JoystickButtonReleased:

	//			//cout << "bouton relache" << endl;
	//			break;

	//		case sf::Event::JoystickMoved:
	//		
	//			
	//			//cout << event.joystickMove.axis << endl;
	//			//cout << event.joystickMove.position << endl;
	//			break;
	//		
	//		}


	//	}

	return 0;
}
#include "SFML/Graphics.hpp"
#include "SFML/Audio.hpp"
#include <iostream>
#include "Menus.h"
#include "Notes.h"
#include "Game.h"

using namespace sf;



void GameRunning(){//ф-ция перезагружает игру , если это необходимо
	if (StartGame()) { GameRunning(); }////если startGame() == true, то вызываем занова ф-цию isGameRunning, которая в свою очередь опять вызывает startGame() 
}

int main()
{
	StartMenu(window);

	GameRunning();
	return 666;
}
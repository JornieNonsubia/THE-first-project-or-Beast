#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>


using namespace sf;
Music Menu_Music;//создаем объект музыки
Music Game_Music;
Music Death_Music;
Music EndGame_Music;
SoundBuffer NoteBuffer;//создаём буфер для звука
Sound NoteSound(NoteBuffer);//создаем звук и загружаем в него звук из буфера


int StartMenu(RenderWindow& window) {
	Texture menuTexture1,  menuTexture3, aboutTexture, menuBackground;
	menuTexture1.loadFromFile("images/new_game.jpg");
	menuTexture3.loadFromFile("images/quit.jpg");
	menuBackground.loadFromFile("images/ZadMenu.png");

	View view;

	Sprite menu1(menuTexture1),  menu3(menuTexture3), about(aboutTexture), menuBg(menuBackground);
	menu1.setPosition(100, 110);
	menu1.setScale(0.3, 0.3);
	menu3.setPosition(100, 170);
	menu3.setScale(0.3, 0.3);
	menuBg.setPosition(0, 0);

	bool isMenu = 1;
	int menuNum = 0;
	view.setCenter(640,360);
	Menu_Music.openFromFile("music/Menu.ogg");//загружаем файл
	Menu_Music.setVolume(80);
	Menu_Music.play();//воспроизводим музыку
	
	while (isMenu)
	{
		view.setSize(1280, 720);
		menu1.setTextureRect((IntRect(34, 83, 400, 60)));
		
		menu3.setTextureRect((IntRect(45, 105, 400, 115)));
		menuNum = 0;
		
		
		sf::Event event;
		while (window.pollEvent(event))
		{
			if (event.type == sf::Event::Closed)
				window.close();
		}

		if (IntRect(90, 100, 150, 40).contains(Mouse::getPosition(window))) { menu1.setTextureRect((IntRect(560, 72, 450, 400)));  menuNum = 1; }
	
		if (IntRect(90, 160, 100, 40).contains(Mouse::getPosition(window))) { menu3.setTextureRect((IntRect(610, 105, 250, 400)));  menuNum = 3; }

		if (Mouse::isButtonPressed(Mouse::Left))
		{
			if (menuNum == 1){ Menu_Music.stop(); return 1; }//если нажали "Новая игра", то игра начинается заного
			
			if (menuNum == 3)  { window.close(); isMenu = false; return 3;} // Выходим из игры

		}
		window.setView(view);
		window.draw(menuBg);
		window.draw(menu1);
		window.draw(menu3);
		window.display();
	}
	
}

int GameMenu(RenderWindow& window) {

	Texture menuTexture1, menuTexture2, menuTexture3, aboutTexture, menuBackground;

	menuTexture1.loadFromFile("images/new_game.jpg");
	menuTexture2.loadFromFile("images/cont.png");
	menuTexture3.loadFromFile("images/quit.jpg");
	menuBackground.loadFromFile("images/ZadMenu.png");
	
	Sprite menu1(menuTexture1), menu2(menuTexture2), menu3(menuTexture3), about(aboutTexture), menuBg(menuBackground);
	
	menu1.setPosition(100, 110);
	menu1.setScale(0.3, 0.3);
	menu2.setPosition(100, 60);
	menu2.setScale(0.2, 0.2);
	menu3.setPosition(100, 170);
	menu3.setScale(0.3, 0.3);
	menuBg.setPosition(0, 0);


	bool isMenu = 1;


	int menuNum = 0;
	
	Menu_Music.play();//воспроизводим музыку

	while (isMenu)
	{

		menu1.setTextureRect((IntRect(34, 83, 400, 60)));
		menu2.setTextureRect((IntRect(50, 100, 700, 130)));
		menu3.setTextureRect((IntRect(45, 105, 400, 115)));

		menuNum = 0;

		window.clear(Color(0, 0, 0));

		sf::Event event;
		while (window.pollEvent(event))
		{
			if (event.type == sf::Event::Closed)
				window.close();
		}

		if (IntRect(110, 100, 153, 40).contains(Mouse::getPosition(window))) { menu1.setTextureRect((IntRect(560, 72, 450, 400))); menu1.setColor(Color::White); menuNum = 1; }
		if (IntRect(110, 50, 160, 40).contains(Mouse::getPosition(window)) ) { menu2.setTextureRect((IntRect(820, 100, 700, 130))); menu2.setColor(Color::White); menuNum = 2; }
		if (IntRect(110, 160, 100, 40).contains(Mouse::getPosition(window))) { menu3.setTextureRect((IntRect(610, 105, 250, 400))); menu3.setColor(Color::White); menuNum = 3; }

		while (window.pollEvent(event))
		{
			if (event.type == sf::Event::Closed)
				window.close();
			if(event.type == Event::KeyPressed)
			{
				if (event.key.code == Keyboard::Escape)
				{
					Menu_Music.stop();Game_Music.play(); isMenu=false;
				}	
			}
		}


		if (Mouse::isButtonPressed(Mouse::Left))
		{
			if (menuNum == 1){Menu_Music.stop(); return 1; }//если нажали "Новая игра", то игра начинается заного
			if (menuNum == 2) {Menu_Music.stop();Game_Music.play(); isMenu=false; return 2;} //выходим из меню и продолжаем играть
			if (menuNum == 3)  { window.close(); isMenu = false; return 3;} // Выходим из игры

		}

		window.draw(menuBg);
		window.draw(menu1);
		window.draw(menu2);
		window.draw(menu3);
		window.display();
		
	}
	
}

int DeathMenu(RenderWindow& window) {

	Texture menuTexture1, menuTexture3, aboutTexture, menuBackground;

	menuTexture1.loadFromFile("images/Death_new_game.jpg");
	
	menuTexture3.loadFromFile("images/Death_quit.jpg");
	menuBackground.loadFromFile("images/DeathMenu.png");
	
	Sprite menu1(menuTexture1),  menu3(menuTexture3), about(aboutTexture), menuBg(menuBackground);
	
	menu1.setPosition(100, 110);
	menu1.setScale(0.3, 0.3);
	
	menu3.setPosition(100, 170);
	menu3.setScale(0.3, 0.3);
	menuBg.setPosition(0, 0);


	bool isMenu = 1;


	int menuNum = 0;
	Death_Music.openFromFile("music/Death_Menu.ogg");//загружаем файл
	Death_Music.setVolume(80);
	Death_Music.play();//воспроизводим музыку
	

	while (isMenu)
	{

		menu1.setTextureRect((IntRect(34, 83, 400, 60)));
		
		menu3.setTextureRect((IntRect(45, 105, 400, 115)));

		menuNum = 0;

		

		sf::Event event;
		while (window.pollEvent(event))
		{
			if (event.type == sf::Event::Closed)
				window.close();
		}

		if (IntRect(110, 100, 153, 40).contains(Mouse::getPosition(window))) { menu1.setTextureRect((IntRect(560, 72, 450, 400))); menu1.setColor(Color::White); menuNum = 1; }
		
		if (IntRect(110, 160, 100, 40).contains(Mouse::getPosition(window))) { menu3.setTextureRect((IntRect(610, 105, 250, 400))); menu3.setColor(Color::White); menuNum = 3; }

		while (window.pollEvent(event))
		{
			if (event.type == sf::Event::Closed)
				window.close();
			if(event.type == Event::KeyPressed)
			{
				if (event.key.code == Keyboard::Escape)
				{
					Menu_Music.stop();Game_Music.play(); isMenu=false;
				}	
			}
		}


		if (Mouse::isButtonPressed(Mouse::Left))
		{
			if (menuNum == 1){Menu_Music.stop(); return 1; }//если нажали "Новая игра", то игра начинается заного
			
			if (menuNum == 3)  { window.close(); isMenu = false; return 3;} // Выходим из игры

		}

		window.draw(menuBg);
		window.draw(menu1);
		
		window.draw(menu3);
		window.display();
	}
	
}

void EndGameScreen(RenderWindow& window) {

	Texture menuBackground;

		
	menuBackground.loadFromFile("images/EndScreen.png");
	
	Sprite  menuBg(menuBackground);
	
	
	menuBg.setPosition(0, 0);


	bool isMenu = 1;


	int menuNum = 0;
	EndGame_Music.openFromFile("music/EndGame.ogg");//загружаем файл
	EndGame_Music.setVolume(80);
	EndGame_Music.play();//воспроизводим музыку
	

	while (isMenu)
	{
		sf::Event event;
	

		while (window.pollEvent(event))
		{
			if (event.type == sf::Event::Closed)
				window.close();
			if(event.type == Event::KeyPressed)
			{
				if (event.key.code == Keyboard::Escape)
				{
					window.close(); isMenu = false;
				}	
			}
		}

		window.draw(menuBg);
		window.display();
	}
	
}
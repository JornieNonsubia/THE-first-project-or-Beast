#include <SFML/Graphics.hpp>
#include <iostream>


using namespace sf;

View view;
RenderWindow window(sf::VideoMode(1280, 720), "Beast lost in Paradice");


bool StartGame()
{
	
	Event event;
	
	view.reset(sf::FloatRect(0, 0, 1280, 720));//размер "вида" камеры при создании объекта вида камеры. 

	Texture backzad;
	backzad.loadFromFile("images/zad.png");
	Sprite backzadsprite;
	backzadsprite.setTexture(backzad);
	backzadsprite.setPosition(0, 0);

	Texture Zad;
	Zad.loadFromFile("images/UpZad.png");
	Sprite FrontZadsprite;
	FrontZadsprite.setTexture(Zad);
	FrontZadsprite.setPosition(0, 0);




	Texture mob;
	mob.loadFromFile("images/Mob.png");
	Sprite mobSprite;
	mobSprite.setTexture(mob);
	mobSprite.setTextureRect(IntRect(192, 0, 96, 96));
	mobSprite.setPosition(5900, 200);
	mobSprite.setScale(6,6);

	Texture herotexture;
	herotexture.loadFromFile("images/hero.png");
	Sprite herosprite;
	herosprite.setTexture(herotexture);
	herosprite.setTextureRect(IntRect(192, 0, 96, 96));
	herosprite.setPosition(0, 400);
	herosprite.setScale(3,3);

	Texture herobreathingtexture;
	herobreathingtexture.loadFromFile("images/breathing.png");
	Sprite herobreathingsprite;
	herobreathingsprite.setTexture(herobreathingtexture);
	herobreathingsprite.setTextureRect(IntRect(192, 0, 96, 96));
	herobreathingsprite.setPosition(0, 400);
	herobreathingsprite.setScale(3,3);
	Font font;//шрифт 
	font.loadFromFile("Fonts/10264.ttf");//передаем нашему шрифту файл шрифта
	
	Text text("Нажмите F для взаимодействия", font, 24);//создаем объект текст. закидываем в объект текст строку, шрифт, размер шрифта(в пикселях);//сам объект текст (не строка)
	text.setColor(Color::Red);//покрасили текст в красный. если убрать эту строку, то по умолчанию он белый
	text.setStyle(sf::Text::Bold);//жирный. по умолчанию он "худой":))
	text.setPosition(350, 300);

	EndGame_Music.openFromFile("music/EndGame.ogg");
	EndGame_Music.setVolume(80);
	

	float CurrentFrame = 0, CurrentFrameBreathing = 0;//хранит текущий кадр движения и дыхания
	
	float HeroX = 0;
	
	int MenuChoice=0;
	
	int move = 2;

	float CurrentFrameMob = 0;//хранит текущий кадр движения и дыхания
	
	int Mobmove = 2, mobstart =2;
	
	float MobX = 5900;
	
	bool isSee = 1,isGame=1, IsHide=0;
	
	Text text2("Нажмите W чтобы спрятаться", font, 24);//создаем объект текст. закидываем в объект текст строку, шрифт, размер шрифта(в пикселях);//сам объект текст (не строка)
	text2.setColor(Color::Red);//покрасили текст в красный. если убрать эту строку, то по умолчанию он белый
	text2.setStyle(sf::Text::Bold);//жирный. по умолчанию он "худой":))
	text2.setPosition(HeroX, 300);
	
	Text text_End("Нажмите W чтобы покинуть уровень", font, 24);//создаем объект текст. закидываем в объект текст строку, шрифт, размер шрифта(в пикселях);//сам объект текст (не строка)
	text_End.setColor(Color::Red);//покрасили текст в красный. если убрать эту строку, то по умолчанию он белый
	text_End.setStyle(sf::Text::Bold);//жирный. по умолчанию он "худой":))
	text_End.setPosition(HeroX, 300);
	Clock clock;
	

	view.setCenter(0, 360);
	//250,360

	Game_Music.openFromFile("music/Game1.ogg");
	Game_Music.setVolume(40); 

		

	
	
	while (window.isOpen())
	{
		

		if(Game_Music.getStatus()==false)
		Game_Music.play();
		view.setSize(1280, 720);
		
		float time = clock.getElapsedTime().asMicroseconds();
		clock.restart();
		time = time / 1000;


		double herospeed = 0.14*time;
		double mobSpeed = 0.16*time;
		double mobSpeedSeen = 0.18*time;

		if(isGame)
		{
		while (window.pollEvent(event))
		{
			if (event.type == sf::Event::Closed)
				window.close();
			if(event.type == Event::KeyPressed)
			{
				if (event.key.code == Keyboard::Escape)
				{
					isGame = false;
					view.setCenter(600, 360);
					Game_Music.pause();
					window.setView(view);
					MenuChoice=GameMenu(window);
					if (MenuChoice == 1) return true;
					if (MenuChoice == 2) isGame = true;
					if (MenuChoice == 3) return false;
				}	
			
			}
		}
		
		////////////////////////////////////////ПЕРЕДВИЖЕНИЕ МОНСТРА//////////////////////////////////////////
		
		if(mobstart == 1)
		{
			if (HeroX - MobX <=550 &&!IsHide|| MobX - HeroX <= 550&&!IsHide)
			{
				isSee=true;
				
			}
			if (HeroX - MobX > 550 || MobX - HeroX > 550)
			{
				isSee=false;
				
			}
			if (isSee==true)
			{
				if (HeroX - MobX < 40 && MobX - HeroX < 40)
				{
					view.setCenter(640, 360);
					Game_Music.stop();
					window.setView(view);
					MenuChoice = DeathMenu(window);
					if (MenuChoice == 1) return true;
					if (MenuChoice == 3) return false;
				}
				if (HeroX < MobX)
				{
					CurrentFrameMob += 0.01*time; //служит для прохождения по "кадрам". переменная доходит до трех суммируя произведение времени и скорости. изменив 0.005 можно изменить скорость анимации
				if (CurrentFrameMob > 5) CurrentFrameMob -= 5; //проходимся по кадрам с первого по третий включительно. если пришли к третьему кадру - откидываемся назад.
					mobSprite.setTextureRect(IntRect(96 * int(CurrentFrameMob), 0, 96, 96)); //проходимся по координатам Х. получается 96,96*2,96*3 и опять 96
					if(CurrentFrameMob >3)
							{
					mobSprite.move(-0.18*time, 0);//происходит само движение персонажа влево
					MobX -= mobSpeedSeen;
					}
				}
				
				if (HeroX > MobX)
				{
					CurrentFrameMob += 0.01*time; //служит для прохождения по "кадрам". переменная доходит до трех суммируя произведение времени и скорости. изменив 0.005 можно изменить скорость анимации
				if (CurrentFrameMob > 5) CurrentFrameMob -= 5; //проходимся по кадрам с первого по третий включительно. если пришли к третьему кадру - откидываемся назад.
					mobSprite.setTextureRect(IntRect(96 * int(CurrentFrameMob)+64, 0, -96, 96)); //проходимся по координатам Х. получается 96,96*2,96*3 и опять 96
					if(CurrentFrameMob >3)
							{
					mobSprite.move(0.18*time, 0);//происходит само движение персонажа влево
					MobX += mobSpeedSeen;
				}
				}
				
			}
			if(isSee ==false)
			{
				std::cout << MobX <<' ';
				if(Mobmove == 2)
				{
					if(MobX >2000)
					{
						CurrentFrameMob += 0.005*time; //служит для прохождения по "кадрам". переменная доходит до трех суммируя произведение времени и скорости. изменив 0.005 можно изменить скорость анимации
						if (CurrentFrameMob > 5) CurrentFrameMob -= 5; //проходимся по кадрам с первого по третий включительно. если пришли к третьему кадру - откидываемся назад.
							mobSprite.setTextureRect(IntRect(96 * int(CurrentFrameMob), 0, 96, 96)); //проходимся по координатам Х. получается 96,96*2,96*3 и опять 96
							if(CurrentFrameMob >3)
							{
								mobSprite.move(-0.16*time, 0);//происходит само движение персонажа влево
								MobX -= mobSpeed;	
							}
						
						
					}
					if(MobX > 2000&& MobX < 2050)
						Mobmove = 1;
					
				}
				if(Mobmove == 1)
				{
					if(MobX <8000)
					{
						CurrentFrameMob += 0.005*time; //служит для прохождения по "кадрам". переменная доходит до трех суммируя произведение времени и скорости. изменив 0.005 можно изменить скорость анимации
							if (CurrentFrameMob > 5) CurrentFrameMob -= 5; //проходимся по кадрам с первого по третий включительно. если пришли к третьему кадру - откидываемся назад.
						mobSprite.setTextureRect(IntRect(96 * int(CurrentFrameMob)+64, 0, -96, 96)); //проходимся по координатам Х. получается 96,96*2,96*3 и опять 96
						if(CurrentFrameMob >3)
						{
						mobSprite.move(0.16*time, 0);//происходит само движение персонажа влево
						MobX += mobSpeed;
					}
						
				
						if(MobX < 8000&& MobX > 7950)
							Mobmove = 2;
					}
				}
			}
		}
		//////////////////////////////////////////////////////////////////////////////////////////////////////
		


		////////////////////////////////////////// ПРЯТКИ ////////////////////////////////////////////////////
		
		
		if((HeroX>=2440 && HeroX<=2560)||(HeroX>=4540 && HeroX<=4670)||(HeroX>=6500 && HeroX<=6660))		
		if ((Keyboard::isKeyPressed(Keyboard::W)) || (Keyboard::isKeyPressed(Keyboard::Up))) 
		{
			
			IsHide=true;
			isSee=false;
		}
		if(IsHide)
			if ((Keyboard::isKeyPressed(Keyboard::S)) || (Keyboard::isKeyPressed(Keyboard::Down))) 
		{
			
			IsHide=false;
			isSee =true;
		}
		//////////////////////////////////////////////////////////////////////////////////////////////////////



		///////////////////////////////////////ПЕРЕДВИЖЕНИЕ ПЕРСОНАЖА////////////////////////////////////////
		if (!IsHide)//Если не спрятались то можем двигаться
		{
		if ((Keyboard::isKeyPressed(Keyboard::Left)) || (Keyboard::isKeyPressed(Keyboard::A))) { //если нажата клавиша стрелка влево или англ буква А
			CurrentFrame += 0.005*time; //служит для прохождения по "кадрам". переменная доходит до трех суммируя произведение времени и скорости. изменив 0.005 можно изменить скорость анимации
			if (CurrentFrame > 6) CurrentFrame -= 6; //проходимся по кадрам с первого по третий включительно. если пришли к третьему кадру - откидываемся назад.
			herosprite.setTextureRect(IntRect(96 * int(CurrentFrame) + 96, 0, -96, 96)); //проходимся по координатам Х. получается 96,96*2,96*3 и опять 96
			herosprite.move(-0.14*time, 0);//происходит само движение персонажа влево
			HeroX -= herospeed;
			herobreathingsprite.move(-0.14*time, 0);
			move = 1;

			backzadsprite.move(-0.14*time, 0);
			CurrentFrameBreathing = 0;
			
		}


		else if ((Keyboard::isKeyPressed(Keyboard::Right)) || (Keyboard::isKeyPressed(Keyboard::D))) {
			CurrentFrame += 0.005*time; //служит для прохождения по "кадрам". переменная доходит до трех суммируя произведение времени и скорости. изменив 0.005 можно изменить скорость анимации
			if (CurrentFrame > 6) CurrentFrame -= 6; //проходимся по кадрам с первого по третий включительно. если пришли к третьему кадру - откидываемся назад.
			herosprite.setTextureRect(IntRect(96 * int(CurrentFrame), 0, 96, 96)); //проходимся по координатам Х. получается 96,96*2,96*3 и опять 96
			herosprite.move(0.14*time, 0);//происходит само движение персонажа вправо
			herobreathingsprite.move(0.14*time, 0);
			move = 2;
			HeroX += herospeed;

			backzadsprite.move(0.14*time, 0);
			CurrentFrameBreathing = 0;
		
		}
		
		else
		{
			if (move == 1)
			{
				CurrentFrameBreathing += 0.005*time;
				if (CurrentFrameBreathing > 6) CurrentFrameBreathing -= 6;
				herobreathingsprite.setTextureRect(IntRect(96 * int(CurrentFrameBreathing) + 96, 0, -96, 96));
				if ((Keyboard::isKeyPressed(Keyboard::Right)) || (Keyboard::isKeyPressed(Keyboard::D))) move = 0;
				else if ((Keyboard::isKeyPressed(Keyboard::Left)) || (Keyboard::isKeyPressed(Keyboard::A))) move = 0;
				CurrentFrame = 1;
			};

			if (move == 2)
			{
				CurrentFrameBreathing += 0.005*time;
				if (CurrentFrameBreathing > 6) CurrentFrameBreathing -= 6;
				herobreathingsprite.setTextureRect(IntRect(96 * int(CurrentFrameBreathing), 0, 96, 96));

				if ((Keyboard::isKeyPressed(Keyboard::Right)) || (Keyboard::isKeyPressed(Keyboard::D))) move = 0;
				else if ((Keyboard::isKeyPressed(Keyboard::Left)) || (Keyboard::isKeyPressed(Keyboard::A))) move = 0;
				CurrentFrame = 1;
			}

		}
		}
		//////////////////////////////////////////////////////////////////////////////////////////////////////



		/////////////////////////////////////////////// КАМЕРA ///////////////////////////////////////////////
		view.setCenter(HeroX+120, 360);
		if(HeroX <= -75)
		{
			herosprite.setPosition(-73, 400);
			herobreathingsprite.setPosition(-73, 400);
			HeroX = -73;
		}
		if (HeroX >= 8240)
		{
			
			view.setCenter(8360,360);
		}
		if (HeroX >= 8640)
		{
			herosprite.setPosition(8630, 400);
			herobreathingsprite.setPosition(8630, 400);
			HeroX = 8630;
		}
		if (HeroX <= 520)
		{
			backzadsprite.setPosition(0,0);
			view.setCenter(640,360);
		}
		//////////////////////////////////////////////////////////////////////////////////////////////////////



		window.setView(view);
		
		window.clear();
		window.draw(backzadsprite);



		window.draw(FrontZadsprite);
		


		if(HeroX >= 1300)
			mobstart =1;
		/////////////////////////////////// ЗАПИСКИ //////////////////////////////////////////////////////////
		if (HeroX >= 800 && HeroX <= 1000)
		{

			text.setPosition(HeroX - 50, 350);
			window.draw(text);
			if(Keyboard::isKeyPressed(Keyboard::F))
			{
				mobstart = 1;
				isGame=false;
				Note(window);
				
			}
			
		}	
		if (HeroX >= 3950 && HeroX <= 4100)
		{

			text.setPosition(HeroX - 50, 350);
			window.draw(text);
			if(Keyboard::isKeyPressed(Keyboard::F))
			{
				isGame=false;
				Note2(window);
				
			}
			
		}		
		if (HeroX >= 8100 && HeroX <= 8250)
		{

			text.setPosition(HeroX - 50, 350);
			window.draw(text);
			if(Keyboard::isKeyPressed(Keyboard::F))
			{
				isGame=false;
				Note3(window);
				
			}
			
		}		
		/////////////////////////////////////////////////////////////////////////////////////////////////////
		if((HeroX>=2440 && HeroX<=2560)||(HeroX>=4540 && HeroX<=4670)||(HeroX>=6500 && HeroX<=6660))	
		{
			text2.setPosition(HeroX - 50, 350);
			window.draw(text2);
		}
		
		
		
		if(!IsHide)
		{
		if ((Keyboard::isKeyPressed(Keyboard::Left)) || (Keyboard::isKeyPressed(Keyboard::A)) || ((Keyboard::isKeyPressed(Keyboard::Right)) || (Keyboard::isKeyPressed(Keyboard::D))))
			window.draw(herosprite);

		else
			window.draw(herobreathingsprite);
		}
		
		if(mobstart == 1)
			window.draw(mobSprite);

		if(HeroX >=8300 && HeroX<=8600)
		{
			text_End.setPosition(HeroX - 50, 350);
			window.draw(text_End);
			if ((Keyboard::isKeyPressed(Keyboard::W)))
			{
				isSee = false;
				IsHide = true;
				Game_Music.stop();
				
				EndGameScreen;
				
			}
		}
		


		window.display();
	}
	}
}
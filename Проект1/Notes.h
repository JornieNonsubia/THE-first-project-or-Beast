#include <SFML/Graphics.hpp>

using namespace sf;


void Note(RenderWindow& window)
{
	

	NoteBuffer.loadFromFile("music/Note.ogg");//загружаем в него звук
	NoteSound.setVolume(30);

	Texture Note1;
	Note1.loadFromFile("images/Note_1.jpg");
	Sprite Note1sprite;
	Note1sprite.setTexture(Note1);
	Note1sprite.setPosition(800,0);
	Note1sprite.setScale(0.6, 0.6);
	bool isNote = 1;
	
	
	NoteSound.play();
				
	while(isNote)
	{
	window.draw(Note1sprite);
	window.display();


	Event event;
	while (window.pollEvent(event))
		{
			if (event.type == sf::Event::Closed)
				window.close();
			if(event.type == Event::KeyPressed)
			{
				if (event.key.code == Keyboard::Escape)
				{
		isNote = false;
				}
			}
		}
	}
}

void Note2(RenderWindow& window)
{
	

	NoteBuffer.loadFromFile("music/Note.ogg");//загружаем в него звук
	NoteSound.setVolume(30);

	Texture Note1;
	Note1.loadFromFile("images/Note_2.jpg");
	Sprite Note1sprite;
	Note1sprite.setTexture(Note1);
	Note1sprite.setPosition(4000,0);
	Note1sprite.setScale(0.6, 0.6);
	bool isNote = 1;
	
	
	NoteSound.play();
				
	while(isNote)
	{
	window.draw(Note1sprite);
	window.display();


	Event event;
	while (window.pollEvent(event))
		{
			if (event.type == sf::Event::Closed)
				window.close();
			if(event.type == Event::KeyPressed)
			{
				if (event.key.code == Keyboard::Escape)
				{
		isNote = false; 
				}
			}
		}
	}
}

void Note3(RenderWindow& window)
{
	

	NoteBuffer.loadFromFile("music/Note.ogg");//загружаем в него звук
	NoteSound.setVolume(30);

	Texture Note1;
	Note1.loadFromFile("images/Note_3.jpg");
	Sprite Note1sprite;
	Note1sprite.setTexture(Note1);
	Note1sprite.setPosition(8000,0);
	Note1sprite.setScale(0.6, 0.6);
	bool isNote = 1;
	
	
	NoteSound.play();
				
	while(isNote)
	{
	window.draw(Note1sprite);
	window.display();


	Event event;
	while (window.pollEvent(event))
		{
			if (event.type == sf::Event::Closed)
				window.close();
			if(event.type == Event::KeyPressed)
			{
				if (event.key.code == Keyboard::Escape)
				{
		isNote = false;
				}
			}
		}
	}
}

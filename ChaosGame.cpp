// Include important C++ libraries here
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <sstream>
#include <vector>
#include <ctime>

//Make the code easier to type with "using namespace"
using namespace sf;
using namespace std;

int main()
{
	srand(time(0)); // ----------------------------Seed the random number generator with the current time

	// Create a video mode object
	VideoMode vm(1920, 1080);
	// Create and open a window for the game
	RenderWindow window(vm, "Chaos Game!!", Style::Default);

	vector<Vector2f> vertices;
	vector<Vector2f> points;



	//--------------------- i added this to display text on the screen
	Font font;
	font.loadFromFile("fonts/Minecraft.ttf");  // ------------------- Load the minecraft font from the fonts folder

	Text displayText;
	displayText.setFont(font);
	displayText.setCharacterSize(32);
	displayText.setFillColor(Color::White);
	displayText.setString("Click 3 times to create the vertices of a triangle, then click again to generate points inside the triangle.");
	displayText.setPosition(25, 25);




	while (window.isOpen())
	{
		/*
		****************************************
		Handle the players input
		****************************************
		*/
		Event event;
		while (window.pollEvent(event))
		{
			if (event.type == Event::Closed)
			{
				// Quit the game when the window is closed
				window.close();
			}
			if (event.type == sf::Event::MouseButtonPressed)
			{
				if (event.mouseButton.button == sf::Mouse::Left)
				{
					std::cout << "the left button was pressed" << std::endl;
					std::cout << "mouse x: " << event.mouseButton.x << std::endl;
					std::cout << "mouse y: " << event.mouseButton.y << std::endl;

					if (vertices.size() < 3)
					{
						vertices.push_back(Vector2f(event.mouseButton.x, event.mouseButton.y));
					}
					else if (points.size() == 0)
					{
						///fourth click
						///push back to points vector
						points.push_back(Vector2f(event.mouseButton.x, event.mouseButton.y));  // ------------------- 4th click becomes starting point for the algorithm
					}
				}
			}
		}

		if (Keyboard::isKeyPressed(Keyboard::Escape))
		{
			window.close();
		}

		/*
		****************************************
		Update
		****************************************
		*/
		if (points.size() > 0)
		{
			///generate more point(s)
			///select random vertex
			///calculate midpoint between random vertex and the last point in the vector
			///push back the newly generated coord.
			
			for (int i = 0; i < 100; i++)
			{
				int randomIndex = rand() % vertices.size();
				Vector2f randomVertex = vertices[randomIndex];
				Vector2f lastPoint = points.back();
				Vector2f newPoint((randomVertex.x + lastPoint.x) / 2, (randomVertex.y + lastPoint.y) / 2); // ------------------ Calculate the midpoint between the random vertex and the last point
				points.push_back(newPoint);
			}
		}

		
		window.clear();

		for (int i = 0; i < vertices.size(); i++)
		{
			RectangleShape rect(Vector2f(10, 10));
			rect.setPosition(Vector2f(vertices[i].x, vertices[i].y));
			rect.setFillColor(Color::Blue);
			window.draw(rect);
		}

		///Draw points ---- done
		for (int i = 10; i < points.size(); i++) // ------------------- Start from index 10 to skip the first 10 points are not drawn, because they may be inside a black triangle
		{
			Color pointColor = Color(rand() % 256, rand() % 256, rand() % 256); // ------------------- Random color for the points
			RectangleShape rect(Vector2f(2, 2));   //  ------------------- Create a small rectangle shape to represent the point, 2x2 is optimal
			rect.setPosition(Vector2f(points[i].x, points[i].y));
			rect.setFillColor(pointColor);
			window.draw(rect);
		}

		window.draw(displayText);  // ------------ Draw the display text on the window

		window.display();
	}
}
#include <SFML/Graphics.hpp>
#include <iostream>
#include "ComplexPlane.h"

using namespace sf;
using namespace std;

int main()
{
    int pixelWidth = VideoMode::getDesktopMode().width / 2;
    int pixelHeight = VideoMode::getDesktopMode().height / 2;

    RenderWindow window(
        VideoMode(pixelWidth, pixelHeight),
        "Mandelbrot Set",
        Style::Titlebar | Style::Close
    );

    ComplexPlane complexPlane(pixelWidth, pixelHeight);

    Font font;

    if (!font.loadFromFile("font.ttf"))
    {
        cerr << "Error loading font." << endl;
        return 1;
    }

    Text text;
    text.setFont(font);
    text.setCharacterSize(16);
    text.setFillColor(Color::White);
    text.setPosition(5, 5);

    window.setFramerateLimit(60);

    while (window.isOpen())
    {
        Event event;

        // Handle input
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
            {
                window.close();
            }

            if (event.type == Event::MouseButtonPressed)
            {
                Vector2i mousePixel(
                    event.mouseButton.x,
                    event.mouseButton.y
                );

                if (event.mouseButton.button == Mouse::Left)
                {
                    complexPlane.setCenter(mousePixel);
                    complexPlane.zoomIn();
                }

                if (event.mouseButton.button == Mouse::Right)
                {
                    complexPlane.setCenter(mousePixel);
                    complexPlane.zoomOut();
                }
            }

            if (event.type == Event::MouseMoved)
            {
                complexPlane.setMouseLocation(
                    {event.mouseMove.x, event.mouseMove.y}
                );
            }
        }

        if (Keyboard::isKeyPressed(Keyboard::Escape))
        {
            window.close();
        }

        if (!window.isOpen())
        {
            break;
        }

        // Update scene
        complexPlane.updateRender();
        complexPlane.loadText(text);

        // Draw scene
        window.clear();
        window.draw(complexPlane);
        window.draw(text);
        window.display();
    }

    return 0;
}

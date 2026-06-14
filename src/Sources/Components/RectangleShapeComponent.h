#ifndef RECTANGLESHAPECOMPONENT_H
#define RECTANGLESHAPECOMPONENT_H

#include <SFML/Graphics/Color.hpp>
#include <SFML/System/Vector2.hpp>

struct RectangleShapeComponent {
    sf::Vector2f Size;
    sf::Color Color;

    RectangleShapeComponent(const sf::Vector2f size, const sf::Color color)
        : Size(size), Color(color) {}
};

#endif // RECTANGLESHAPECOMPONENT_H

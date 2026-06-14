#ifndef CIRCLESHAPECOMPONENT_H
#define CIRCLESHAPECOMPONENT_H

#include <SFML/Graphics/Color.hpp>

struct CircleShapeComponent {
    float Radius;
    int PointsCount;
    sf::Color Color;

    CircleShapeComponent(const float radius, const int pointsCount, const sf::Color color)
        : Radius(radius), PointsCount(pointsCount), Color(color) {}
};

#endif // CIRCLESHAPECOMPONENT_H

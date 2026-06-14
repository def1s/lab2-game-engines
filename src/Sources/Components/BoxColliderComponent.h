#ifndef BOXCOLLIDERCOMPONENT_H
#define BOXCOLLIDERCOMPONENT_H

#include <SFML/System/Vector2.hpp>

struct BoxColliderComponent {
    sf::Vector2f Size;

    BoxColliderComponent(const sf::Vector2f size) : Size(size) {}
};

#endif // BOXCOLLIDERCOMPONENT_H

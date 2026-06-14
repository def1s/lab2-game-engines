#ifndef INPUTSYSTEM_H
#define INPUTSYSTEM_H

#include <SFML/Graphics.hpp>

#include "../../../EcsBase/Filter/Filter.h"
#include "../../../EcsBase/Filter/FilterBuilder.h"
#include "../../../EcsBase/Systems/ISystem.h"

#include "../../Components/MovementComponent.h"
#include "../../Components/PlayerComponent.h"
#include "../../Components/ShootEvent.h"

class InputSystem : public ISystem {
  private:
    bool _moveLeft = false;
    bool _moveRight = false;

    static bool IsLeft(sf::Keyboard::Scancode scancode);
    static bool IsRight(sf::Keyboard::Scancode scancode);
    static bool IsShoot(sf::Keyboard::Scancode scancode);
    void HandleKey(sf::Keyboard::Scancode scancode, bool pressed);

    sf::RenderWindow& _window; // так делать не надо точно

    ComponentStorage<MovementComponent>& _movementComponents;
    ComponentStorage<ShootEvent>& _shootEvents;

    Filter _players;

  public:
    InputSystem(World& world, sf::RenderWindow& window)
        : ISystem(world), _window(window),
          _movementComponents(world.GetStorage<MovementComponent>()),
          _shootEvents(world.GetStorage<ShootEvent>()),
          _players(FilterBuilder(world).With<PlayerComponent>().With<MovementComponent>().Build()) {
    }

    void OnInit() override;

    void OnUpdate() override;
};

#endif // INPUTSYSTEM_H

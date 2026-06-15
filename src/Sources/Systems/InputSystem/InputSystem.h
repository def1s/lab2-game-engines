#ifndef INPUTSYSTEM_H
#define INPUTSYSTEM_H

#include "../../../EcsBase/Filter/Filter.h"
#include "../../../EcsBase/Filter/FilterBuilder.h"
#include "../../../EcsBase/Systems/ISystem.h"
#include "../../../Services/Window/Window.h"

#include "../../Components/GameStateComponent.h"
#include "../../Components/MovementComponent.h"
#include "../../Components/PlayerComponent.h"
#include "../../Components/RestartEvent.h"
#include "../../Components/ShootEvent.h"

class InputSystem : public ISystem {
  private:
    bool _moveLeft = false;
    bool _moveRight = false;

    static bool IsLeft(sf::Keyboard::Scancode scancode);
    static bool IsRight(sf::Keyboard::Scancode scancode);
    static bool IsShoot(sf::Keyboard::Scancode scancode);
    void HandleKey(sf::Keyboard::Scancode scancode, bool pressed);

    Window& _window;

    ComponentStorage<MovementComponent>& _movementComponents;
    ComponentStorage<ShootEvent>& _shootEvents;
    ComponentStorage<RestartEvent>& _restartEvents;
    ComponentStorage<GameStateComponent>& _gameStatesStorage;

    Filter _players;
    Filter _gameStates;

    bool IsGameOver();

  public:
    InputSystem(World& world, Window& window)
        : ISystem(world), _window(window), _movementComponents(world.GetStorage<MovementComponent>()), _shootEvents(world.GetStorage<ShootEvent>()), _restartEvents(world.GetStorage<RestartEvent>()),
          _gameStatesStorage(world.GetStorage<GameStateComponent>()), _players(FilterBuilder(world).With<PlayerComponent>().With<MovementComponent>().Build()),
          _gameStates(FilterBuilder(world).With<GameStateComponent>().Build()) {}

    void OnInit() override;

    void OnUpdate() override;
};

#endif // INPUTSYSTEM_H

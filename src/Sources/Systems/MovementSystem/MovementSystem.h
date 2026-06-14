#ifndef MOVEMENTSYSTEM_H
#define MOVEMENTSYSTEM_H

#include "../../../EcsBase/Filter/Filter.h"
#include "../../../EcsBase/Filter/FilterBuilder.h"
#include "../../../EcsBase/Systems/ISystem.h"

#include <SFML/System/Clock.hpp>
#include <SFML/System/Time.hpp>

#include "../../Components/GameStateComponent.h"
#include "../../Components/MovementComponent.h"
#include "../../Components/PlayerComponent.h"
#include "../../Components/PositionComponent.h"

class MovementSystem final : public ISystem {
    static constexpr float MinPlayerX = 42.f;
    static constexpr float MaxPlayerX = 1280.f - 42.f;

    ComponentStorage<PositionComponent>& _positionComponents;
    ComponentStorage<MovementComponent>& _movementComponents;
    ComponentStorage<GameStateComponent>& _gameStatesStorage;
    ComponentStorage<PlayerComponent>& _playerComponents;

    Filter _gameStates;
    Filter _moveables;
    sf::Clock _clock;

  public:
    MovementSystem(World& world)
        : ISystem(world), _positionComponents(world.GetStorage<PositionComponent>()),
          _movementComponents(world.GetStorage<MovementComponent>()),
          _gameStatesStorage(world.GetStorage<GameStateComponent>()),
          _playerComponents(world.GetStorage<PlayerComponent>()),
          _gameStates(FilterBuilder(world).With<GameStateComponent>().Build()),
          _moveables(
              FilterBuilder(world).With<PositionComponent>().With<MovementComponent>().Build()) {}

    void OnInit() override;

    void OnUpdate() override;
};

#endif // MOVEMENTSYSTEM_H

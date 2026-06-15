#ifndef MOVEMENTSYSTEM_H
#define MOVEMENTSYSTEM_H

#include "../../../ConfigReader/ConfigReader.h"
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
    ComponentStorage<PositionComponent>& _positionComponents;
    ComponentStorage<MovementComponent>& _movementComponents;
    ComponentStorage<GameStateComponent>& _gameStatesStorage;
    ComponentStorage<PlayerComponent>& _playerComponents;

    Filter _gameStates;
    Filter _moveables;
    sf::Clock _clock;
    const Config& _config;

  public:
    MovementSystem(World& world, const Config& config)
        : ISystem(world), _positionComponents(world.GetStorage<PositionComponent>()), _movementComponents(world.GetStorage<MovementComponent>()),
          _gameStatesStorage(world.GetStorage<GameStateComponent>()), _playerComponents(world.GetStorage<PlayerComponent>()), _gameStates(FilterBuilder(world).With<GameStateComponent>().Build()),
          _moveables(FilterBuilder(world).With<PositionComponent>().With<MovementComponent>().Build()), _config(config) {}

    void OnInit() override;

    void OnUpdate() override;
};

#endif // MOVEMENTSYSTEM_H

#ifndef GAMEOVERSYSTEM_H
#define GAMEOVERSYSTEM_H

#include "../../../EcsBase/Filter/FilterBuilder.h"
#include "../../../EcsBase/Systems/ISystem.h"
#include "../../Components/GameOverEvent.h"
#include "../../Components/GameStateComponent.h"
#include "../../Components/PlayerComponent.h"

class GameOverSystem final : public ISystem {
    ComponentStorage<PlayerComponent>& _playersStorage;
    ComponentStorage<GameStateComponent>& _gameStatesStorage;
    Filter _players;
    Filter _gameStates;
    Filter _gameOverEvents;

  public:
    explicit GameOverSystem(World& world)
        : ISystem(world), _playersStorage(world.GetStorage<PlayerComponent>()), _gameStatesStorage(world.GetStorage<GameStateComponent>()),
          _players(FilterBuilder(world).With<PlayerComponent>().Build()), _gameStates(FilterBuilder(world).With<GameStateComponent>().Build()),
          _gameOverEvents(FilterBuilder(world).With<GameOverEvent>().Build()) {}

    void OnInit() override;
    void OnUpdate() override;
};

#endif // GAMEOVERSYSTEM_H

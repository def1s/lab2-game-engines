#ifndef SCORESYSTEM_H
#define SCORESYSTEM_H

#include "../../../EcsBase/Filter/FilterBuilder.h"
#include "../../../EcsBase/Systems/ISystem.h"
#include "../../Components/GameStateComponent.h"
#include "../../Components/PlayerComponent.h"
#include "../../Components/ScoreEvent.h"

class ScoreSystem final : public ISystem {
    ComponentStorage<PlayerComponent>& _playersStorage;
    ComponentStorage<GameStateComponent>& _gameStatesStorage;
    ComponentStorage<ScoreEvent>& _scoreEventsStorage;
    Filter _players;
    Filter _gameStates;
    Filter _scoreEvents;

  public:
    explicit ScoreSystem(World& world)
        : ISystem(world), _playersStorage(world.GetStorage<PlayerComponent>()), _gameStatesStorage(world.GetStorage<GameStateComponent>()), _scoreEventsStorage(world.GetStorage<ScoreEvent>()),
          _players(FilterBuilder(world).With<PlayerComponent>().Build()), _gameStates(FilterBuilder(world).With<GameStateComponent>().Build()),
          _scoreEvents(FilterBuilder(world).With<ScoreEvent>().Build()) {}

    void OnInit() override;
    void OnUpdate() override;
};

#endif // SCORESYSTEM_H

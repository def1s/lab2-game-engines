#ifndef RESTARTSYSTEM_H
#define RESTARTSYSTEM_H

#include "../../../EcsBase/Filter/FilterBuilder.h"
#include "../../../EcsBase/Systems/ISystem.h"
#include "../../../Services/GameFactory/GameFactory.h"
#include "../../Components/RestartEvent.h"

class RestartSystem final : public ISystem {
    GameFactory& _gameFactory;
    Filter _restartEvents;

  public:
    RestartSystem(World& world, GameFactory& gameFactory) : ISystem(world), _gameFactory(gameFactory), _restartEvents(FilterBuilder(world).With<RestartEvent>().Build()) {}

    void OnInit() override;
    void OnUpdate() override;
};

#endif // RESTARTSYSTEM_H

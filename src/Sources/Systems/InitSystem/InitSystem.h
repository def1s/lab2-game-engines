#ifndef INITSYSTEM_H
#define INITSYSTEM_H

#include "../../../EcsBase/Systems/IInitializer.h"
#include "../../../Services/GameFactory/GameFactory.h"

class InitSystem final : public IInitializer {
    GameFactory& _gameFactory;

  public:
    InitSystem(World& world, GameFactory& gameFactory) : IInitializer(world), _gameFactory(gameFactory) {}

    void OnInit() override;
};

#endif // INITSYSTEM_H

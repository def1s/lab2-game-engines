#ifndef SHOOTINGSYSTEM_H
#define SHOOTINGSYSTEM_H

#include "../../../EcsBase/Filter/Filter.h"
#include "../../../EcsBase/Filter/FilterBuilder.h"
#include "../../../EcsBase/Systems/ISystem.h"
#include "../../../Services/GameFactory/GameFactory.h"

#include "../../Components/BoxColliderComponent.h"
#include "../../Components/BulletComponent.h"
#include "../../Components/CollisionComponent.h"
#include "../../Components/GameStateComponent.h"
#include "../../Components/MovementComponent.h"
#include "../../Components/PlayerComponent.h"
#include "../../Components/PositionComponent.h"
#include "../../Components/RectangleShapeComponent.h"
#include "../../Components/ShootEvent.h"
#include "../../Components/ShooterComponent.h"

#include <SFML/System/Clock.hpp>
#include <SFML/System/Time.hpp>

class ShootingSystem final : public ISystem {
    ComponentStorage<PositionComponent>& _positions;
    ComponentStorage<ShooterComponent>& _shooters;
    ComponentStorage<GameStateComponent>& _gameStatesStorage;
    GameFactory& _gameFactory;

    Filter _players;
    Filter _shootEvents;
    Filter _gameStates;
    sf::Clock _clock;

  public:
    ShootingSystem(World& world, GameFactory& gameFactory)
        : ISystem(world), _positions(world.GetStorage<PositionComponent>()), _shooters(world.GetStorage<ShooterComponent>()), _gameStatesStorage(world.GetStorage<GameStateComponent>()),
          _gameFactory(gameFactory), _players(FilterBuilder(world).With<PlayerComponent>().With<PositionComponent>().With<ShooterComponent>().Build()),
          _shootEvents(FilterBuilder(world).With<ShootEvent>().Build()), _gameStates(FilterBuilder(world).With<GameStateComponent>().Build()) {}

    void OnInit() override;

    void OnUpdate() override;
};

#endif // SHOOTINGSYSTEM_H

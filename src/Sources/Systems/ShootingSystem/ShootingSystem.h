#ifndef SHOOTINGSYSTEM_H
#define SHOOTINGSYSTEM_H

#include "../../../EcsBase/Filter/Filter.h"
#include "../../../EcsBase/Filter/FilterBuilder.h"
#include "../../../EcsBase/Systems/ISystem.h"

#include "../../Components/BulletComponent.h"
#include "../../Components/BoxColliderComponent.h"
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
    ComponentStorage<MovementComponent>& _movements;
    ComponentStorage<ShooterComponent>& _shooters;
    ComponentStorage<BulletComponent>& _bullets;
    ComponentStorage<BoxColliderComponent>& _boxColliders;
    ComponentStorage<CollisionComponent>& _collisions;
    ComponentStorage<RectangleShapeComponent>& _rectangles;
    ComponentStorage<GameStateComponent>& _gameStatesStorage;

    Filter _players;
    Filter _shootEvents;
    Filter _gameStates;
    sf::Clock _clock;

    void SpawnBullet(const PositionComponent& shooterPosition);

  public:
    ShootingSystem(World& world)
        : ISystem(world), _positions(world.GetStorage<PositionComponent>()),
          _movements(world.GetStorage<MovementComponent>()),
          _shooters(world.GetStorage<ShooterComponent>()),
          _bullets(world.GetStorage<BulletComponent>()),
          _boxColliders(world.GetStorage<BoxColliderComponent>()),
          _collisions(world.GetStorage<CollisionComponent>()),
          _rectangles(world.GetStorage<RectangleShapeComponent>()),
          _gameStatesStorage(world.GetStorage<GameStateComponent>()),
          _players(FilterBuilder(world)
                  .With<PlayerComponent>()
                  .With<PositionComponent>()
                  .With<ShooterComponent>()
                  .Build()),
          _shootEvents(FilterBuilder(world).With<ShootEvent>().Build()),
          _gameStates(FilterBuilder(world).With<GameStateComponent>().Build()) {}

    void OnInit() override;

    void OnUpdate() override;
};

#endif // SHOOTINGSYSTEM_H

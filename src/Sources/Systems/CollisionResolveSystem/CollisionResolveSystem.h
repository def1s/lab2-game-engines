#ifndef COLLISIONRESOLVESYSTEM_H
#define COLLISIONRESOLVESYSTEM_H

#include "../../../EcsBase/Filter/Filter.h"
#include "../../../EcsBase/Filter/FilterBuilder.h"
#include "../../../EcsBase/Systems/ISystem.h"

#include "../../Components/AsteroidComponent.h"
#include "../../Components/BulletComponent.h"
#include "../../Components/CollisionComponent.h"
#include "../../Components/GameStateComponent.h"
#include "../../Components/PlayerComponent.h"

class CollisionResolveSystem final : public ISystem {
    ComponentStorage<AsteroidComponent>& _asteroids;
    ComponentStorage<CollisionComponent>& _collisions;
    ComponentStorage<GameStateComponent>& _gameStatesStorage;

    Filter _bullets;
    Filter _players;
    Filter _gameStates;

  public:
    CollisionResolveSystem(World& world)
        : ISystem(world), _asteroids(world.GetStorage<AsteroidComponent>()),
          _collisions(world.GetStorage<CollisionComponent>()),
          _gameStatesStorage(world.GetStorage<GameStateComponent>()),
          _bullets(FilterBuilder(world).With<BulletComponent>().With<CollisionComponent>().Build()),
          _players(FilterBuilder(world).With<PlayerComponent>().With<CollisionComponent>().Build()),
          _gameStates(FilterBuilder(world).With<GameStateComponent>().Build()) {}

    void OnInit() override;

    void OnUpdate() override;
};

#endif // COLLISIONRESOLVESYSTEM_H

#ifndef COLLISIONRESOLVESYSTEM_H
#define COLLISIONRESOLVESYSTEM_H

#include "../../../EcsBase/Filter/Filter.h"
#include "../../../EcsBase/Filter/FilterBuilder.h"
#include "../../../EcsBase/Systems/ISystem.h"

#include "../../Components/AsteroidComponent.h"
#include "../../Components/BulletComponent.h"
#include "../../Components/CollisionComponent.h"
#include "../../Components/DestroyEvent.h"
#include "../../Components/GameOverEvent.h"
#include "../../Components/GameStateComponent.h"
#include "../../Components/PlayerComponent.h"
#include "../../Components/ScoreEvent.h"

class CollisionResolveSystem final : public ISystem {
    ComponentStorage<AsteroidComponent>& _asteroids;
    ComponentStorage<CollisionComponent>& _collisions;
    ComponentStorage<GameStateComponent>& _gameStatesStorage;
    ComponentStorage<DestroyEvent>& _destroyEvents;
    ComponentStorage<ScoreEvent>& _scoreEvents;
    ComponentStorage<GameOverEvent>& _gameOverEvents;

    Filter _bullets;
    Filter _players;
    Filter _gameStates;

  public:
    CollisionResolveSystem(World& world)
        : ISystem(world), _asteroids(world.GetStorage<AsteroidComponent>()), _collisions(world.GetStorage<CollisionComponent>()), _gameStatesStorage(world.GetStorage<GameStateComponent>()),
          _destroyEvents(world.GetStorage<DestroyEvent>()), _scoreEvents(world.GetStorage<ScoreEvent>()), _gameOverEvents(world.GetStorage<GameOverEvent>()),
          _bullets(FilterBuilder(world).With<BulletComponent>().With<CollisionComponent>().Build()), _players(FilterBuilder(world).With<PlayerComponent>().With<CollisionComponent>().Build()),
          _gameStates(FilterBuilder(world).With<GameStateComponent>().Build()) {}

    void OnInit() override;

    void OnUpdate() override;
};

#endif // COLLISIONRESOLVESYSTEM_H

#ifndef COLLISIONDETECTIONSYSTEM_H
#define COLLISIONDETECTIONSYSTEM_H

#include "../../../EcsBase/Filter/Filter.h"
#include "../../../EcsBase/Filter/FilterBuilder.h"
#include "../../../EcsBase/Systems/ISystem.h"

#include "../../Components/BoxColliderComponent.h"
#include "../../Components/CircleColliderComponent.h"
#include "../../Components/CollisionComponent.h"
#include "../../Components/GameStateComponent.h"
#include "../../Components/PositionComponent.h"

class CollisionDetectionSystem final : public ISystem {
    ComponentStorage<PositionComponent>& _positions;
    ComponentStorage<BoxColliderComponent>& _boxColliders;
    ComponentStorage<CircleColliderComponent>& _circleColliders;
    ComponentStorage<CollisionComponent>& _collisions;
    ComponentStorage<GameStateComponent>& _gameStatesStorage;

    Filter _collidables;
    Filter _boxes;
    Filter _circles;
    Filter _gameStates;

    bool IsGameOver();
    bool IntersectsBoxCircle(int boxEntity, int circleEntity);

  public:
    CollisionDetectionSystem(World& world)
        : ISystem(world), _positions(world.GetStorage<PositionComponent>()),
          _boxColliders(world.GetStorage<BoxColliderComponent>()),
          _circleColliders(world.GetStorage<CircleColliderComponent>()),
          _collisions(world.GetStorage<CollisionComponent>()),
          _gameStatesStorage(world.GetStorage<GameStateComponent>()),
          _collidables(FilterBuilder(world).With<CollisionComponent>().Build()),
          _boxes(FilterBuilder(world)
                  .With<PositionComponent>()
                  .With<BoxColliderComponent>()
                  .With<CollisionComponent>()
                  .Build()),
          _circles(FilterBuilder(world)
                  .With<PositionComponent>()
                  .With<CircleColliderComponent>()
                  .With<CollisionComponent>()
                  .Build()),
          _gameStates(FilterBuilder(world).With<GameStateComponent>().Build()) {}

    void OnInit() override;

    void OnUpdate() override;
};

#endif // COLLISIONDETECTIONSYSTEM_H

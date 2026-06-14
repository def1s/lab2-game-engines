#ifndef ASTEROIDCLEANUPSYSTEM_H
#define ASTEROIDCLEANUPSYSTEM_H

#include "../../../EcsBase/Filter/Filter.h"
#include "../../../EcsBase/Filter/FilterBuilder.h"
#include "../../../EcsBase/Systems/ISystem.h"

#include "../../Components/AsteroidComponent.h"
#include "../../Components/PositionComponent.h"

class AsteroidCleanupSystem final : public ISystem {
    ComponentStorage<PositionComponent>& _positions;
    Filter _asteroids;

  public:
    AsteroidCleanupSystem(World& world)
        : ISystem(world), _positions(world.GetStorage<PositionComponent>()),
          _asteroids(
              FilterBuilder(world).With<AsteroidComponent>().With<PositionComponent>().Build()) {}

    void OnInit() override;

    void OnUpdate() override;
};

#endif // ASTEROIDCLEANUPSYSTEM_H

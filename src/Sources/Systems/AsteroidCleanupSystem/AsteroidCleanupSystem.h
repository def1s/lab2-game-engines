#ifndef ASTEROIDCLEANUPSYSTEM_H
#define ASTEROIDCLEANUPSYSTEM_H

#include "../../../ConfigReader/ConfigReader.h"
#include "../../../EcsBase/Filter/Filter.h"
#include "../../../EcsBase/Filter/FilterBuilder.h"
#include "../../../EcsBase/Systems/ISystem.h"

#include "../../Components/AsteroidComponent.h"
#include "../../Components/PositionComponent.h"

class AsteroidCleanupSystem final : public ISystem {
    ComponentStorage<PositionComponent>& _positions;
    Filter _asteroids;
    const Config& _config;

  public:
    AsteroidCleanupSystem(World& world, const Config& config)
        : ISystem(world), _positions(world.GetStorage<PositionComponent>()), _asteroids(FilterBuilder(world).With<AsteroidComponent>().With<PositionComponent>().Build()), _config(config) {}

    void OnInit() override;

    void OnUpdate() override;
};

#endif // ASTEROIDCLEANUPSYSTEM_H

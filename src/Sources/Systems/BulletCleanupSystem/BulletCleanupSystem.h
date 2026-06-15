#ifndef BULLETCLEANUPSYSTEM_H
#define BULLETCLEANUPSYSTEM_H

#include "../../../ConfigReader/ConfigReader.h"
#include "../../../EcsBase/Filter/Filter.h"
#include "../../../EcsBase/Filter/FilterBuilder.h"
#include "../../../EcsBase/Systems/ISystem.h"

#include "../../Components/BulletComponent.h"
#include "../../Components/PositionComponent.h"

class BulletCleanupSystem final : public ISystem {
    ComponentStorage<PositionComponent>& _positions;
    Filter _bullets;
    const Config& _config;

  public:
    BulletCleanupSystem(World& world, const Config& config)
        : ISystem(world), _positions(world.GetStorage<PositionComponent>()), _bullets(FilterBuilder(world).With<BulletComponent>().With<PositionComponent>().Build()), _config(config) {}

    void OnInit() override;

    void OnUpdate() override;
};

#endif // BULLETCLEANUPSYSTEM_H

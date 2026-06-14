#ifndef BULLETCLEANUPSYSTEM_H
#define BULLETCLEANUPSYSTEM_H

#include "../../../EcsBase/Filter/Filter.h"
#include "../../../EcsBase/Filter/FilterBuilder.h"
#include "../../../EcsBase/Systems/ISystem.h"

#include "../../Components/BulletComponent.h"
#include "../../Components/PositionComponent.h"

class BulletCleanupSystem final : public ISystem {
    static constexpr float TopBorder = -40.f;

    ComponentStorage<PositionComponent>& _positions;
    Filter _bullets;

public:
    BulletCleanupSystem(World& world)
        : ISystem(world),
          _positions(world.GetStorage<PositionComponent>()),
          _bullets(FilterBuilder(world).With<BulletComponent>().With<PositionComponent>().Build())
    {
    }

    void OnInit() override;

    void OnUpdate() override;
};

#endif // BULLETCLEANUPSYSTEM_H

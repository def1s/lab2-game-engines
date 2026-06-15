#ifndef DESTROYSYSTEM_H
#define DESTROYSYSTEM_H

#include "../../../EcsBase/Filter/FilterBuilder.h"
#include "../../../EcsBase/Systems/ISystem.h"
#include "../../Components/DestroyEvent.h"

class DestroySystem final : public ISystem {
    ComponentStorage<DestroyEvent>& _destroyEventsStorage;
    Filter _destroyEvents;

  public:
    explicit DestroySystem(World& world) : ISystem(world), _destroyEventsStorage(world.GetStorage<DestroyEvent>()), _destroyEvents(FilterBuilder(world).With<DestroyEvent>().Build()) {}

    void OnInit() override;
    void OnUpdate() override;
};

#endif // DESTROYSYSTEM_H

#ifndef UISYSTEM_H
#define UISYSTEM_H

#include "../../../ConfigReader/ConfigReader.h"
#include "../../../EcsBase/Systems/ISystem.h"
#include "../../Components/AsteroidSpawnEvent.h"
#include "../../Components/PositionComponent.h"

class UiSystem final : public ISystem {
    Config& _config;
    ComponentStorage<AsteroidSpawnEvent>& _spawnEvents;
    ComponentStorage<PositionComponent>& _positions;

  public:
    UiSystem(World& world, Config& config) : ISystem(world), _config(config), _spawnEvents(world.GetStorage<AsteroidSpawnEvent>()), _positions(world.GetStorage<PositionComponent>()) {}

    void OnInit() override;
    void OnUpdate() override;
};

#endif // UISYSTEM_H

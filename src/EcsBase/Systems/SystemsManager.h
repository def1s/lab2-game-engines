#ifndef SYSTEMSMANAGER_H
#define SYSTEMSMANAGER_H

#include <memory>
#include <vector>

#include "../World/World.h"
#include "ISystem.h"

class SystemsManager {
    // Инициализаторы, добавленные после последнего Initialize().
    // Они еще не получали OnInit().
    std::vector<std::shared_ptr<IInitializer>> _newInitializers;

    // Все уже инициализированные объекты. Храним shared_ptr, чтобы продлить им жизнь.
    std::vector<std::shared_ptr<IInitializer>> _initializers;

    // Подмножество инициализаторов, у которых есть OnUpdate().
    std::vector<std::shared_ptr<ISystem>> _systems;

    World& _world;

  public:
    SystemsManager(World& world);

    SystemsManager& AddInitializer(std::shared_ptr<IInitializer> initializer);
    SystemsManager& AddSystem(std::shared_ptr<ISystem> system);

    void Initialize();
    void Update();
};

#endif // SYSTEMSMANAGER_H

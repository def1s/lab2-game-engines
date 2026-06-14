#include "SystemsManager.h"

SystemsManager::SystemsManager(World& world) : _world(world) {}

SystemsManager& SystemsManager::AddInitializer(std::shared_ptr<IInitializer> initializer) {
    // Init-only объект попадет в очередь и получит OnInit() при ближайшем Initialize()/Update().
    _newInitializers.push_back(initializer);
    return *this;
}

SystemsManager& SystemsManager::AddSystem(std::shared_ptr<ISystem> system) {
    // Система тоже является IInitializer: сначала OnInit(), потом OnUpdate() каждый тик.
    _newInitializers.push_back(system);
    _systems.push_back(system);
    return *this;
}

void SystemsManager::Initialize() {
    // Инициализируем только новые объекты. Уже инициализированные не трогаем повторно.
    if (_newInitializers.empty())
        return;
    for (int i = 0; i < _newInitializers.size(); i++) {
        _newInitializers[i]->OnInit();
        _initializers.push_back(_newInitializers[i]);
    }
    _newInitializers.clear();
}

void SystemsManager::Update() {
    // Перед кадром гарантируем, что все добавленные системы прошли OnInit().
    Initialize();
    for (int i = 0; i < _systems.size(); i++) {
        _systems[i]->OnUpdate();
    }
}

#include "RestartSystem.h"

#include <vector>

void RestartSystem::OnInit() {}

void RestartSystem::OnUpdate() {
    bool restartRequested = false;
    for ([[maybe_unused]] const int event : _restartEvents) {
        restartRequested = true;
        break;
    }
    if (!restartRequested) {
        return;
    }

    std::vector<int> entities;
    for (const auto& entity : world.Entities()) {
        if (world.IsEntityAlive(entity.Id)) {
            entities.push_back(entity.Id);
        }
    }
    for (const int entity : entities) {
        world.RemoveEntity(entity);
    }

    _gameFactory.CreateGame();
}

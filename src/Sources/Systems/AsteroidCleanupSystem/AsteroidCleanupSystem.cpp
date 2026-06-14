#include "./AsteroidCleanupSystem.h"

#include <vector>

void AsteroidCleanupSystem::OnInit() {}

void AsteroidCleanupSystem::OnUpdate() {
    std::vector<int> asteroidsToRemove;

    for (const auto asteroid : _asteroids) {
        const auto& position = _positions.Get(asteroid);

        // TODO: это что такое? в глобальные переменные?
        if (position.Y > 780.f || position.X < -120.f || position.X > 1400.f) {
            asteroidsToRemove.push_back(asteroid);
        }
    }

    for (const int asteroid : asteroidsToRemove) {
        world.RemoveEntity(asteroid);
    }
}

#include "./AsteroidCleanupSystem.h"

#include <vector>

void AsteroidCleanupSystem::OnInit() {}

void AsteroidCleanupSystem::OnUpdate() {
    std::vector<int> asteroidsToRemove;

    for (const auto asteroid : _asteroids) {
        const auto& position = _positions.Get(asteroid);

        const float margin = _config.AsteroidSizeMax * 2.f;
        if (position.Y > _config.WindowHeight + margin || position.X < -margin || position.X > _config.WindowWidth + margin) {
            asteroidsToRemove.push_back(asteroid);
        }
    }

    for (const int asteroid : asteroidsToRemove) {
        world.RemoveEntity(asteroid);
    }
}

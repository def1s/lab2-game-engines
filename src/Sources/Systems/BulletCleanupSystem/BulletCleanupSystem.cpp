#include "./BulletCleanupSystem.h"

#include <vector>

void BulletCleanupSystem::OnInit() {}

void BulletCleanupSystem::OnUpdate() {
    std::vector<int> bulletsToRemove;

    for (const auto bullet : _bullets) {
        const auto& position = _positions.Get(bullet);
        if (position.Y < TopBorder) {
            bulletsToRemove.push_back(bullet);
        }
    }

    for (const int bullet : bulletsToRemove) {
        world.RemoveEntity(bullet);
    }
}

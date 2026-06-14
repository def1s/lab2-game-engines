#include "./CollisionResolveSystem.h"

#include <unordered_set>

void CollisionResolveSystem::OnInit() {}

void CollisionResolveSystem::OnUpdate() {
    GameStateComponent* gameState = nullptr;
    for (const auto stateEntity : _gameStates) {
        gameState = &_gameStatesStorage.Get(stateEntity);
        break;
    }

    if (gameState == nullptr || gameState->GameOver) {
        return;
    }

    std::unordered_set<int> entitiesToRemove;

    for (const auto bullet : _bullets) {
        const auto& collision = _collisions.Get(bullet);
        for (const int other : collision.CollidedEntities) {
            if (!_asteroids.Has(other)) {
                continue;
            }

            entitiesToRemove.insert(bullet);
            entitiesToRemove.insert(other);
            gameState->Score++;
            break;
        }
    }

    for (const auto player : _players) {
        const auto& collision = _collisions.Get(player);
        for (const int other : collision.CollidedEntities) {
            if (!_asteroids.Has(other)) {
                continue;
            }

            entitiesToRemove.insert(player);
            entitiesToRemove.insert(other);
            gameState->GameOver = true;
            break;
        }
    }

    for (const int entity : entitiesToRemove) {
        if (world.IsEntityAlive(entity)) {
            world.RemoveEntity(entity);
        }
    }
}

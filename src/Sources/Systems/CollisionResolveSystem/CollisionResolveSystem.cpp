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

    std::unordered_set<int> destroyedAsteroids;

    for (const auto bullet : _bullets) {
        const auto& collision = _collisions.Get(bullet);
        for (const int other : collision.CollidedEntities) {
            if (!_asteroids.Has(other)) {
                continue;
            }

            if (!destroyedAsteroids.insert(other).second) {
                continue;
            }

            const int bulletDestroyEvent = world.CreateEntity();
            _destroyEvents.Add(bulletDestroyEvent, DestroyEvent(bullet));
            const int asteroidDestroyEvent = world.CreateEntity();
            _destroyEvents.Add(asteroidDestroyEvent, DestroyEvent(other));
            const int scoreEvent = world.CreateEntity();
            _scoreEvents.Add(scoreEvent, ScoreEvent());
            break;
        }
    }

    for (const auto player : _players) {
        const auto& collision = _collisions.Get(player);
        for (const int other : collision.CollidedEntities) {
            if (!_asteroids.Has(other)) {
                continue;
            }
            if (destroyedAsteroids.contains(other)) {
                continue;
            }

            const int playerDestroyEvent = world.CreateEntity();
            _destroyEvents.Add(playerDestroyEvent, DestroyEvent(player));
            const int asteroidDestroyEvent = world.CreateEntity();
            _destroyEvents.Add(asteroidDestroyEvent, DestroyEvent(other));
            const int gameOverEvent = world.CreateEntity();
            _gameOverEvents.Add(gameOverEvent, GameOverEvent());
            break;
        }
    }
}

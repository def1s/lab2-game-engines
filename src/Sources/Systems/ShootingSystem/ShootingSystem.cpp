#include "./ShootingSystem.h"

#include <algorithm>

void ShootingSystem::OnInit() {}

void ShootingSystem::SpawnBullet(const PositionComponent& shooterPosition) {
    const int bullet = world.CreateEntity();

    _positions.Add(bullet, PositionComponent(shooterPosition.X, shooterPosition.Y - 48.f));
    _movements.Add(bullet, MovementComponent(650.f, sf::Vector2f(0.f, -1.f)));
    _rectangles.Add(bullet, RectangleShapeComponent(sf::Vector2f(8.f, 26.f), sf::Color::Red));
    _boxColliders.Add(bullet, BoxColliderComponent(sf::Vector2f(8.f, 26.f)));
    _collisions.Add(bullet, CollisionComponent());

    _bullets.Add(bullet, BulletComponent());
}

void ShootingSystem::OnUpdate() {
    for (const auto stateEntity : _gameStates) {
        if (_gameStatesStorage.Get(stateEntity).GameOver) {
            return;
        }
    }

    const float deltaTime = _clock.restart().asSeconds();

    for (const auto player : _players) {
        auto& shooter = _shooters.Get(player);
        shooter.TimeLeft = std::max(0.f, shooter.TimeLeft - deltaTime);
    }

    for (const auto event : _shootEvents) {
        for (const auto player : _players) {
            auto& shooter = _shooters.Get(player);
            if (shooter.TimeLeft > 0.f) {
                continue;
            }

            SpawnBullet(_positions.Get(player));
            shooter.TimeLeft = shooter.Cooldown;
        }

        world.RemoveEntity(event);
    }
}

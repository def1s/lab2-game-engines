#include "GameFactory.h"

#include <SFML/Graphics/Color.hpp>

GameFactory::GameFactory(World& world, const Config& config)
    : _world(world), _config(config), _positions(world.GetStorage<PositionComponent>()), _movements(world.GetStorage<MovementComponent>()), _players(world.GetStorage<PlayerComponent>()),
      _circleShapes(world.GetStorage<CircleShapeComponent>()), _rectangleShapes(world.GetStorage<RectangleShapeComponent>()), _shooters(world.GetStorage<ShooterComponent>()),
      _boxColliders(world.GetStorage<BoxColliderComponent>()), _circleColliders(world.GetStorage<CircleColliderComponent>()), _collisions(world.GetStorage<CollisionComponent>()),
      _gameStates(world.GetStorage<GameStateComponent>()), _bullets(world.GetStorage<BulletComponent>()), _asteroids(world.GetStorage<AsteroidComponent>()) {}

void GameFactory::CreateGame() {
    const int player = _world.CreateEntity();
    _positions.Add(player, PositionComponent(_config.WindowWidth / 2.f, _config.WindowHeight - _config.PlayerBottomOffset));
    _movements.Add(player, MovementComponent(_config.PlayerSpeed, {0.f, 0.f}));
    _players.Add(player, PlayerComponent());
    _circleShapes.Add(player, CircleShapeComponent(_config.PlayerRadius, 3, sf::Color(57, 158, 255)));
    _shooters.Add(player, ShooterComponent(_config.ShootCooldownMs / 1000.f));
    _boxColliders.Add(player, BoxColliderComponent({_config.PlayerColliderSize, _config.PlayerColliderSize}));
    _collisions.Add(player, CollisionComponent());

    const int gameState = _world.CreateEntity();
    _gameStates.Add(gameState, GameStateComponent());
}

int GameFactory::CreateBullet(const PositionComponent& shooterPosition) {
    const int bullet = _world.CreateEntity();
    _positions.Add(bullet, PositionComponent(shooterPosition.X, shooterPosition.Y - _config.PlayerRadius - _config.BulletHeight / 2.f));
    _movements.Add(bullet, MovementComponent(_config.BulletSpeed, {0.f, -1.f}));
    _rectangleShapes.Add(bullet, RectangleShapeComponent({_config.BulletWidth, _config.BulletHeight}, sf::Color::Red));
    _boxColliders.Add(bullet, BoxColliderComponent({_config.BulletWidth, _config.BulletHeight}));
    _collisions.Add(bullet, CollisionComponent());
    _bullets.Add(bullet, BulletComponent());
    return bullet;
}

int GameFactory::CreateAsteroid(const float radius, const float x, const float speed, const sf::Vector2f& direction, const int points) {
    const int asteroid = _world.CreateEntity();
    _positions.Add(asteroid, PositionComponent(x, -radius));
    _movements.Add(asteroid, MovementComponent(speed, direction));
    _circleShapes.Add(asteroid, CircleShapeComponent(radius, points, sf::Color(214, 109, 54)));
    _circleColliders.Add(asteroid, CircleColliderComponent(radius));
    _collisions.Add(asteroid, CollisionComponent());
    _asteroids.Add(asteroid, AsteroidComponent());
    return asteroid;
}

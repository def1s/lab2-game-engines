#include "./AsteroidSpawnSystem.h"

#include <SFML/Graphics/Color.hpp>

AsteroidSpawnSystem::AsteroidSpawnSystem(World& world)
    : ISystem(world), _positions(world.GetStorage<PositionComponent>()),
      _movements(world.GetStorage<MovementComponent>()),
      _shapes(world.GetStorage<CircleShapeComponent>()),
      _circleColliders(world.GetStorage<CircleColliderComponent>()),
      _collisions(world.GetStorage<CollisionComponent>()),
      _asteroids(world.GetStorage<AsteroidComponent>()),
      _gameStatesStorage(world.GetStorage<GameStateComponent>()),
      _gameStates(FilterBuilder(world).With<GameStateComponent>().Build()),
      _random(std::random_device{}()) {}

float AsteroidSpawnSystem::Random(const float min, const float max) {
    return std::uniform_real_distribution<float>(min, max)(_random);
}

void AsteroidSpawnSystem::ResetSpawnTimer() {
    _timeToNextSpawn = Random(0.6f, 1.2f);
}

void AsteroidSpawnSystem::SpawnAsteroid() {
    const float radius = Random(22.f, 55.f);
    const float x = Random(radius, 1280.f - radius);
    const float speed = Random(90.f, 190.f);
    const float horizontal = Random(-0.35f, 0.35f);
    const int points = static_cast<int>(Random(5.f, 10.f));

    const int asteroid = world.CreateEntity();
    _positions.Add(asteroid, PositionComponent(x, -radius));
    _movements.Add(asteroid, MovementComponent(speed, sf::Vector2f(horizontal, 1.f)));
    _shapes.Add(asteroid, CircleShapeComponent(radius, points, sf::Color(214, 109, 54)));
    _circleColliders.Add(asteroid, CircleColliderComponent(radius));
    _collisions.Add(asteroid, CollisionComponent());
    _asteroids.Add(asteroid, AsteroidComponent());
}

void AsteroidSpawnSystem::OnInit() {
    ResetSpawnTimer();
}

void AsteroidSpawnSystem::OnUpdate() {
    for (const auto stateEntity : _gameStates) {
        if (_gameStatesStorage.Get(stateEntity).GameOver) {
            return;
        }
    }

    _timeToNextSpawn -= _clock.restart().asSeconds();
    if (_timeToNextSpawn > 0.f) {
        return;
    }

    SpawnAsteroid();
    ResetSpawnTimer();
}

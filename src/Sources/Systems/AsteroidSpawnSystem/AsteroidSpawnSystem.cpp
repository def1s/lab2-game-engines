#include "./AsteroidSpawnSystem.h"

#include <SFML/Graphics/Color.hpp>

AsteroidSpawnSystem::AsteroidSpawnSystem(World& world, Config& config, GameFactory& gameFactory)
    : ISystem(world), _gameStatesStorage(world.GetStorage<GameStateComponent>()), _spawnEventsStorage(world.GetStorage<AsteroidSpawnEvent>()),
      _gameStates(FilterBuilder(world).With<GameStateComponent>().Build()), _spawnEvents(FilterBuilder(world).With<AsteroidSpawnEvent>().Build()), _random(std::random_device{}()), _config(config),
      _gameFactory(gameFactory) {}

float AsteroidSpawnSystem::Random(const float min, const float max) {
    return std::uniform_real_distribution<float>(min, max)(_random);
}

int AsteroidSpawnSystem::RandomInt(const int min, const int max) {
    return std::uniform_int_distribution<int>(min, max)(_random);
}

void AsteroidSpawnSystem::ResetSpawnTimer() {
    const float minMs = std::min(_config.AsteroidSpawnMinMs, _config.AsteroidSpawnMaxMs);
    const float maxMs = std::max(_config.AsteroidSpawnMinMs, _config.AsteroidSpawnMaxMs);
    _timeToNextSpawn = Random(minMs, maxMs) / 1000.f;
}

void AsteroidSpawnSystem::SpawnAsteroid() {
    const float radius = Random(_config.AsteroidSizeMin, _config.AsteroidSizeMax);
    const float x = Random(radius, _config.WindowWidth - radius);
    const float speed = Random(_config.AsteroidSpeedMin, _config.AsteroidSpeedMax);
    const sf::Vector2f direction(Random(_config.AsteroidDirectionXMin, _config.AsteroidDirectionXMax), Random(_config.AsteroidDirectionYMin, _config.AsteroidDirectionYMax));
    const int points = RandomInt(_config.AsteroidPointsMin, _config.AsteroidPointsMax);
    _gameFactory.CreateAsteroid(radius, x, speed, direction, points);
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

    std::vector<int> manualSpawnEvents;
    for (const int event : _spawnEvents) {
        manualSpawnEvents.push_back(event);
        SpawnAsteroid();
    }
    for (const int event : manualSpawnEvents) {
        world.RemoveEntity(event);
    }

    _timeToNextSpawn -= _clock.restart().asSeconds();
    if (_timeToNextSpawn > 0.f) {
        return;
    }

    SpawnAsteroid();
    ResetSpawnTimer();
}

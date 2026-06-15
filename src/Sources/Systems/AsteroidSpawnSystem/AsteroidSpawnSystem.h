#ifndef ASTEROIDSPAWNSYSTEM_H
#define ASTEROIDSPAWNSYSTEM_H

#include "../../../ConfigReader/ConfigReader.h"
#include "../../../EcsBase/Filter/Filter.h"
#include "../../../EcsBase/Filter/FilterBuilder.h"
#include "../../../EcsBase/Systems/ISystem.h"
#include "../../../Services/GameFactory/GameFactory.h"

#include "../../Components/AsteroidComponent.h"
#include "../../Components/AsteroidSpawnEvent.h"
#include "../../Components/CircleColliderComponent.h"
#include "../../Components/CircleShapeComponent.h"
#include "../../Components/CollisionComponent.h"
#include "../../Components/GameStateComponent.h"
#include "../../Components/MovementComponent.h"
#include "../../Components/PositionComponent.h"

#include <SFML/System/Clock.hpp>
#include <SFML/System/Time.hpp>

#include <random>

class AsteroidSpawnSystem final : public ISystem {
    ComponentStorage<GameStateComponent>& _gameStatesStorage;
    ComponentStorage<AsteroidSpawnEvent>& _spawnEventsStorage;

    Filter _gameStates;
    Filter _spawnEvents;
    sf::Clock _clock;
    float _timeToNextSpawn = 0.f;
    std::mt19937 _random;
    Config& _config;
    GameFactory& _gameFactory;

    float Random(float min, float max);
    int RandomInt(int min, int max);
    void ResetSpawnTimer();
    void SpawnAsteroid();

  public:
    AsteroidSpawnSystem(World& world, Config& config, GameFactory& gameFactory);

    void OnInit() override;

    void OnUpdate() override;
};

#endif // ASTEROIDSPAWNSYSTEM_H

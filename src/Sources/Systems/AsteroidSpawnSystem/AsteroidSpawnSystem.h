#ifndef ASTEROIDSPAWNSYSTEM_H
#define ASTEROIDSPAWNSYSTEM_H

#include "../../../EcsBase/Filter/Filter.h"
#include "../../../EcsBase/Filter/FilterBuilder.h"
#include "../../../EcsBase/Systems/ISystem.h"

#include "../../Components/AsteroidComponent.h"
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
    ComponentStorage<PositionComponent>& _positions;
    ComponentStorage<MovementComponent>& _movements;
    ComponentStorage<CircleShapeComponent>& _shapes;
    ComponentStorage<CircleColliderComponent>& _circleColliders;
    ComponentStorage<CollisionComponent>& _collisions;
    ComponentStorage<AsteroidComponent>& _asteroids;
    ComponentStorage<GameStateComponent>& _gameStatesStorage;

    Filter _gameStates;
    sf::Clock _clock;
    float _timeToNextSpawn = 0.f;
    std::mt19937 _random;

    float Random(float min, float max);
    void ResetSpawnTimer();
    void SpawnAsteroid();

  public:
    AsteroidSpawnSystem(World& world);

    void OnInit() override;

    void OnUpdate() override;
};

#endif // ASTEROIDSPAWNSYSTEM_H

#ifndef GAMEFACTORY_H
#define GAMEFACTORY_H

#include "../../ConfigReader/ConfigReader.h"
#include "../../EcsBase/World/World.h"
#include "../../Sources/Components/AsteroidComponent.h"
#include "../../Sources/Components/BoxColliderComponent.h"
#include "../../Sources/Components/BulletComponent.h"
#include "../../Sources/Components/CircleColliderComponent.h"
#include "../../Sources/Components/CircleShapeComponent.h"
#include "../../Sources/Components/CollisionComponent.h"
#include "../../Sources/Components/GameStateComponent.h"
#include "../../Sources/Components/MovementComponent.h"
#include "../../Sources/Components/PlayerComponent.h"
#include "../../Sources/Components/PositionComponent.h"
#include "../../Sources/Components/RectangleShapeComponent.h"
#include "../../Sources/Components/ShooterComponent.h"

class GameFactory {
    World& _world;
    const Config& _config;

    ComponentStorage<PositionComponent>& _positions;
    ComponentStorage<MovementComponent>& _movements;
    ComponentStorage<PlayerComponent>& _players;
    ComponentStorage<CircleShapeComponent>& _circleShapes;
    ComponentStorage<RectangleShapeComponent>& _rectangleShapes;
    ComponentStorage<ShooterComponent>& _shooters;
    ComponentStorage<BoxColliderComponent>& _boxColliders;
    ComponentStorage<CircleColliderComponent>& _circleColliders;
    ComponentStorage<CollisionComponent>& _collisions;
    ComponentStorage<GameStateComponent>& _gameStates;
    ComponentStorage<BulletComponent>& _bullets;
    ComponentStorage<AsteroidComponent>& _asteroids;

  public:
    GameFactory(World& world, const Config& config);

    void CreateGame();
    int CreateBullet(const PositionComponent& shooterPosition);
    int CreateAsteroid(float radius, float x, float speed, const sf::Vector2f& direction, int points);
};

#endif // GAMEFACTORY_H

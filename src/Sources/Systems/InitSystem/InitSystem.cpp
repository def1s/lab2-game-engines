#include "./InitSystem.h"

#include "../../Components/BoxColliderComponent.h"
#include "../../Components/CircleShapeComponent.h"
#include "../../Components/CollisionComponent.h"
#include "../../Components/GameStateComponent.h"
#include "../../Components/MovementComponent.h"
#include "../../Components/PlayerComponent.h"
#include "../../Components/PositionComponent.h"
#include "../../Components/ShooterComponent.h"

void InitSystem::OnInit() {
    const int player = world.CreateEntity();

    auto& positionsStorage = world.GetStorage<PositionComponent>();
    auto& movementsStorage = world.GetStorage<MovementComponent>();
    auto& playersStorage = world.GetStorage<PlayerComponent>();
    auto& shapesStorage = world.GetStorage<CircleShapeComponent>();
    auto& shootersStorage = world.GetStorage<ShooterComponent>();
    auto& boxCollidersStorage = world.GetStorage<BoxColliderComponent>();
    auto& collisionsStorage = world.GetStorage<CollisionComponent>();
    auto& gameStatesStorage = world.GetStorage<GameStateComponent>();

    positionsStorage.Add(player, PositionComponent(640.f, 630.f));
    movementsStorage.Add(player, MovementComponent(420.f, sf::Vector2f(0.f, 0.f)));
    playersStorage.Add(player, PlayerComponent());
    shapesStorage.Add(player, CircleShapeComponent(36.f, 3, sf::Color(57, 158, 255)));
    shootersStorage.Add(player, ShooterComponent(0.25f));
    boxCollidersStorage.Add(player, BoxColliderComponent(sf::Vector2f(64.f, 64.f)));
    collisionsStorage.Add(player, CollisionComponent());

    const int gameState = world.CreateEntity();
    gameStatesStorage.Add(gameState, GameStateComponent());
}

#include <SFML/Graphics.hpp>
#include <iostream>

#include "EcsBase/Systems/SystemsManager.h"
#include "EcsBase/World/World.h"

#include "Sources/Systems/AsteroidCleanupSystem/AsteroidCleanupSystem.h"
#include "Sources/Systems/AsteroidSpawnSystem/AsteroidSpawnSystem.h"
#include "Sources/Systems/BulletCleanupSystem/BulletCleanupSystem.h"
#include "Sources/Systems/CollisionDetectionSystem/CollisionDetectionSystem.h"
#include "Sources/Systems/CollisionResolveSystem/CollisionResolveSystem.h"
#include "Sources/Systems/InitSystem/InitSystem.h"
#include "Sources/Systems/InputSystem/InputSystem.h"
#include "Sources/Systems/MovementSystem/MovementSystem.h"
#include "Sources/Systems/RenderSystem/RenderSystem.h"
#include "Sources/Systems/ShootingSystem/ShootingSystem.h"

int main() {
    // Пример использования
    setlocale(LC_ALL, "");

    const int wWidth = 1280;
    const int wHeight = 720;
    sf::RenderWindow window(sf::VideoMode({wWidth, wHeight}), "Test");
    window.setFramerateLimit(60);

    World world;

    SystemsManager systems(world);

    systems.AddInitializer(std::make_shared<InitSystem>(world));

    systems.AddSystem(std::make_shared<InputSystem>(world, window));
    systems.AddSystem(std::make_shared<ShootingSystem>(world));
    systems.AddSystem(std::make_shared<AsteroidSpawnSystem>(world));
    systems.AddSystem(std::make_shared<MovementSystem>(world));
    systems.AddSystem(std::make_shared<BulletCleanupSystem>(world));
    systems.AddSystem(std::make_shared<AsteroidCleanupSystem>(world));
    systems.AddSystem(std::make_shared<CollisionDetectionSystem>(world));
    systems.AddSystem(std::make_shared<CollisionResolveSystem>(world));
    systems.AddSystem(std::make_shared<RenderSystem>(world, window));

    while (window.isOpen()) {
        systems.Update();
    }

    return 0;
}

#include <iostream>

#include "ConfigReader/ConfigReader.h"
#include "EcsBase/Systems/SystemsManager.h"
#include "EcsBase/World/World.h"
#include "Services/GameFactory/GameFactory.h"
#include "Services/Window/Window.h"

#include "Sources/Systems/AsteroidCleanupSystem/AsteroidCleanupSystem.h"
#include "Sources/Systems/AsteroidSpawnSystem/AsteroidSpawnSystem.h"
#include "Sources/Systems/BulletCleanupSystem/BulletCleanupSystem.h"
#include "Sources/Systems/CollisionDetectionSystem/CollisionDetectionSystem.h"
#include "Sources/Systems/CollisionResolveSystem/CollisionResolveSystem.h"
#include "Sources/Systems/DestroySystem/DestroySystem.h"
#include "Sources/Systems/GameOverSystem/GameOverSystem.h"
#include "Sources/Systems/InitSystem/InitSystem.h"
#include "Sources/Systems/InputSystem/InputSystem.h"
#include "Sources/Systems/MovementSystem/MovementSystem.h"
#include "Sources/Systems/RenderSystem/RenderSystem.h"
#include "Sources/Systems/RestartSystem/RestartSystem.h"
#include "Sources/Systems/ScoreSystem/ScoreSystem.h"
#include "Sources/Systems/ShootingSystem/ShootingSystem.h"
#include "Sources/Systems/UiSystem/UiSystem.h"

int main() {
    try {
        Config config = ConfigReader("config.json").ReadConfig();
        Window window(config);
        World world;
        GameFactory gameFactory(world, config);
        SystemsManager systems(world);

        systems.AddInitializer(std::make_shared<InitSystem>(world, gameFactory));

        systems.AddSystem(std::make_shared<InputSystem>(world, window));
        systems.AddSystem(std::make_shared<RestartSystem>(world, gameFactory));
        systems.AddSystem(std::make_shared<ShootingSystem>(world, gameFactory));
        systems.AddSystem(std::make_shared<AsteroidSpawnSystem>(world, config, gameFactory));
        systems.AddSystem(std::make_shared<MovementSystem>(world, config));
        systems.AddSystem(std::make_shared<BulletCleanupSystem>(world, config));
        systems.AddSystem(std::make_shared<AsteroidCleanupSystem>(world, config));
        systems.AddSystem(std::make_shared<CollisionDetectionSystem>(world));
        systems.AddSystem(std::make_shared<CollisionResolveSystem>(world));
        systems.AddSystem(std::make_shared<ScoreSystem>(world));
        systems.AddSystem(std::make_shared<GameOverSystem>(world));
        systems.AddSystem(std::make_shared<DestroySystem>(world));
        systems.AddSystem(std::make_shared<UiSystem>(world, config));
        systems.AddSystem(std::make_shared<RenderSystem>(world, window, config));

        while (window.IsOpen()) {
            window.BeginFrame();
            systems.Update();
        }

        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

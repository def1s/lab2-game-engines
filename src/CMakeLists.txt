set(TARGET_NAME main)
set(SOURCES main.cpp
        Sources/Systems/MovementSystem/MovementSystem.cpp
        Sources/Systems/MovementSystem/MovementSystem.h
        Sources/Systems/InitSystem/InitSystem.cpp
        Sources/Systems/InitSystem/InitSystem.h
        Sources/Components/PositionComponent.h
        Sources/Components/MovementComponent.h
        Sources/Components/PlayerComponent.h
        Sources/Components/CircleShapeComponent.h
        Sources/Components/ShootEvent.h
        Sources/Components/ShooterComponent.h
        Sources/Components/BulletComponent.h
        Sources/Components/RectangleShapeComponent.h
        Sources/Components/AsteroidComponent.h
        Sources/Components/BoxColliderComponent.h
        Sources/Components/CircleColliderComponent.h
        Sources/Components/CollisionComponent.h
        Sources/Components/GameStateComponent.h
        Sources/Systems/InputSystem/InputSystem.cpp
        Sources/Systems/InputSystem/InputSystem.h
        Sources/Components/MoveInputEvent.h
        Sources/Systems/ShootingSystem/ShootingSystem.cpp
        Sources/Systems/ShootingSystem/ShootingSystem.h
        Sources/Systems/AsteroidSpawnSystem/AsteroidSpawnSystem.cpp
        Sources/Systems/AsteroidSpawnSystem/AsteroidSpawnSystem.h
        Sources/Systems/BulletCleanupSystem/BulletCleanupSystem.cpp
        Sources/Systems/BulletCleanupSystem/BulletCleanupSystem.h
        Sources/Systems/AsteroidCleanupSystem/AsteroidCleanupSystem.cpp
        Sources/Systems/AsteroidCleanupSystem/AsteroidCleanupSystem.h
        Sources/Systems/CollisionDetectionSystem/CollisionDetectionSystem.cpp
        Sources/Systems/CollisionDetectionSystem/CollisionDetectionSystem.h
        Sources/Systems/CollisionResolveSystem/CollisionResolveSystem.cpp
        Sources/Systems/CollisionResolveSystem/CollisionResolveSystem.h
        Sources/Systems/RenderSystem/RenderSystem.cpp
        Sources/Systems/RenderSystem/RenderSystem.h
)

add_subdirectory(EcsBase)

add_executable(${TARGET_NAME}
        ${SOURCES})

#target_compile_options(${TARGET_NAME} PRIVATE -Wall -Wextra -Wpedantic -Werror)
target_compile_features(${TARGET_NAME} PRIVATE cxx_std_20)

target_link_libraries(${TARGET_NAME} PUBLIC ${ECS_LIB_NAME})
target_link_libraries(${TARGET_NAME} PUBLIC ImGui-SFML::ImGui-SFML)

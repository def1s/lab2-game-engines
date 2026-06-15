set(TARGET_NAME main)
set(SOURCES main.cpp
        ConfigReader/ConfigReader.cpp
        ConfigReader/ConfigReader.h
        Services/Window/Window.cpp
        Services/Window/Window.h
        Services/GameFactory/GameFactory.cpp
        Services/GameFactory/GameFactory.h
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
        Sources/Components/ScoreEvent.h
        Sources/Components/GameOverEvent.h
        Sources/Components/DestroyEvent.h
        Sources/Components/RestartEvent.h
        Sources/Components/AsteroidSpawnEvent.h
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
        Sources/Systems/ScoreSystem/ScoreSystem.cpp
        Sources/Systems/ScoreSystem/ScoreSystem.h
        Sources/Systems/GameOverSystem/GameOverSystem.cpp
        Sources/Systems/GameOverSystem/GameOverSystem.h
        Sources/Systems/DestroySystem/DestroySystem.cpp
        Sources/Systems/DestroySystem/DestroySystem.h
        Sources/Systems/RestartSystem/RestartSystem.cpp
        Sources/Systems/RestartSystem/RestartSystem.h
        Sources/Systems/UiSystem/UiSystem.cpp
        Sources/Systems/UiSystem/UiSystem.h
)

add_subdirectory(EcsBase)

add_executable(${TARGET_NAME}
        ${SOURCES})

#target_compile_options(${TARGET_NAME} PRIVATE -Wall -Wextra -Wpedantic -Werror)
target_compile_features(${TARGET_NAME} PRIVATE cxx_std_20)

target_link_libraries(${TARGET_NAME} PUBLIC ${ECS_LIB_NAME})
target_link_libraries(${TARGET_NAME} PUBLIC ImGui-SFML::ImGui-SFML)
target_link_libraries(${TARGET_NAME} PUBLIC nlohmann_json::nlohmann_json)

add_custom_command(TARGET ${TARGET_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${CMAKE_SOURCE_DIR}/config.json
        $<TARGET_FILE_DIR:${TARGET_NAME}>/config.json
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/fonts
        $<TARGET_FILE_DIR:${TARGET_NAME}>/fonts
)

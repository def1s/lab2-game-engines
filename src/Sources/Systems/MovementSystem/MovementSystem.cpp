#include "./MovementSystem.h"

#include <algorithm>

void MovementSystem::OnInit() {}

void MovementSystem::OnUpdate() {
    const float deltaTime = _clock.restart().asSeconds();

    for (const auto stateEntity : _gameStates) {
        if (_gameStatesStorage.Get(stateEntity).GameOver) {
            return;
        }
    }

    for (const auto ent : _moveables) {
        auto& position = _positionComponents.Get(ent);
        auto& movement = _movementComponents.Get(ent);

        position.X += movement.Speed * movement.Direction.x * deltaTime;
        position.Y += movement.Speed * movement.Direction.y * deltaTime;

        if (_playerComponents.Has(ent)) {
            position.X = std::clamp(position.X, _config.PlayerRadius, _config.WindowWidth - _config.PlayerRadius);
        }
    }
}

#include "./InputSystem.h"

#include <SFML/Window/Keyboard.hpp>

bool InputSystem::IsLeft(const sf::Keyboard::Scancode scancode) {
    return scancode == sf::Keyboard::Scan::A || scancode == sf::Keyboard::Scan::Left;
}

bool InputSystem::IsRight(const sf::Keyboard::Scancode scancode) {
    return scancode == sf::Keyboard::Scan::D || scancode == sf::Keyboard::Scan::Right;
}

bool InputSystem::IsShoot(const sf::Keyboard::Scancode scancode) {
    return scancode == sf::Keyboard::Scan::Space;
}

void InputSystem::HandleKey(const sf::Keyboard::Scancode scancode, const bool pressed) {
    if (IsLeft(scancode)) {
        _moveLeft = pressed;
    }
    if (IsRight(scancode)) {
        _moveRight = pressed;
    }
}

void InputSystem::OnInit() {}

bool InputSystem::IsGameOver() {
    for (const int entity : _gameStates) {
        return _gameStatesStorage.Get(entity).GameOver;
    }
    return false;
}

void InputSystem::OnUpdate() {
    while (const std::optional event = _window.PollEvent()) {
        _window.ProcessEvent(*event);

        if (event->is<sf::Event::Closed>()) {
            _window.Close();
        }

        if (const auto keyPressed = event->getIf<sf::Event::KeyPressed>()) {
            if (IsGameOver()) {
                _moveLeft = false;
                _moveRight = false;
                const int eventEntity = world.CreateEntity();
                _restartEvents.Add(eventEntity, RestartEvent());
                continue;
            }

            HandleKey(keyPressed->scancode, true);

            if (IsShoot(keyPressed->scancode)) {
                const int eventEntity = world.CreateEntity();
                _shootEvents.Add(eventEntity, ShootEvent());
            }
        }

        if (const auto keyReleased = event->getIf<sf::Event::KeyReleased>()) {
            HandleKey(keyReleased->scancode, false);
        }
    }

    float horizontalDirection = 0.f;
    if (_moveLeft) {
        horizontalDirection -= 1.f;
    }
    if (_moveRight) {
        horizontalDirection += 1.f;
    }

    for (const auto player : _players) {
        auto& movement = _movementComponents.Get(player);
        movement.Direction = sf::Vector2f(horizontalDirection, 0.f);
    }
}

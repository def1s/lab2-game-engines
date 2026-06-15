#include "./ShootingSystem.h"

#include <algorithm>
#include <vector>

void ShootingSystem::OnInit() {}

void ShootingSystem::OnUpdate() {
    for (const auto stateEntity : _gameStates) {
        if (_gameStatesStorage.Get(stateEntity).GameOver) {
            return;
        }
    }

    const float deltaTime = _clock.restart().asSeconds();

    for (const auto player : _players) {
        auto& shooter = _shooters.Get(player);
        shooter.TimeLeft = std::max(0.f, shooter.TimeLeft - deltaTime);
    }

    std::vector<int> events;
    for (const int event : _shootEvents) {
        events.push_back(event);
    }

    for (const int event : events) {
        for (const auto player : _players) {
            auto& shooter = _shooters.Get(player);
            if (shooter.TimeLeft > 0.f) {
                continue;
            }

            _gameFactory.CreateBullet(_positions.Get(player));
            shooter.TimeLeft = shooter.Cooldown;
        }

        world.RemoveEntity(event);
    }
}

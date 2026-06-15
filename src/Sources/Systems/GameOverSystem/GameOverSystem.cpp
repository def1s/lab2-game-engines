#include "GameOverSystem.h"

#include <vector>

void GameOverSystem::OnInit() {}

void GameOverSystem::OnUpdate() {
    std::vector<int> events;
    for (const int event : _gameOverEvents) {
        events.push_back(event);
    }
    if (events.empty()) {
        return;
    }

    int score = 0;
    for (const int player : _players) {
        score = _playersStorage.Get(player).Score;
        break;
    }
    for (const int state : _gameStates) {
        auto& gameState = _gameStatesStorage.Get(state);
        gameState.GameOver = true;
        gameState.FinalScore = score;
        break;
    }

    for (const int event : events) {
        world.RemoveEntity(event);
    }
}

#include "ScoreSystem.h"

#include <vector>

void ScoreSystem::OnInit() {}

void ScoreSystem::OnUpdate() {
    int scoreDelta = 0;
    std::vector<int> events;
    for (const int event : _scoreEvents) {
        scoreDelta += _scoreEventsStorage.Get(event).Amount;
        events.push_back(event);
    }

    if (scoreDelta != 0) {
        int currentScore = 0;
        for (const int player : _players) {
            auto& playerData = _playersStorage.Get(player);
            playerData.Score += scoreDelta;
            currentScore = playerData.Score;
            break;
        }
        for (const int state : _gameStates) {
            _gameStatesStorage.Get(state).FinalScore = currentScore;
            break;
        }
    }

    for (const int event : events) {
        world.RemoveEntity(event);
    }
}

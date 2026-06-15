//
// Created by Daniil Perekosov on 20.05.2026.
//

#include "RenderSystem.h"

#include "SFML/Graphics/CircleShape.hpp"
#include "SFML/Graphics/RectangleShape.hpp"
#include "SFML/Graphics/Text.hpp"

#include <string>

void RenderSystem::OnInit() {
    _fontLoaded = _font.openFromFile(_config.FontPath) || _font.openFromFile("../" + _config.FontPath) || _font.openFromFile("../../" + _config.FontPath) || _font.openFromFile("fonts/futura.ttf") ||
                  _font.openFromFile("../fonts/futura.ttf") || _font.openFromFile("../../fonts/futura.ttf");
}

int RenderSystem::CurrentScore() {
    for (const int player : _players) {
        return _playersStorage.Get(player).Score;
    }
    for (const int state : _gameStates) {
        return _gameStatesStorage.Get(state).FinalScore;
    }
    return 0;
}

void RenderSystem::DrawCenteredText(const std::string& value, const unsigned int size, const float y, const sf::Color& color) {
    sf::Text text(_font, value);
    text.setCharacterSize(size);
    text.setFillColor(color);
    const auto bounds = text.getLocalBounds();
    text.setOrigin(bounds.position + bounds.size / 2.f);
    text.setPosition({_window.Size().x / 2.f, y});
    _window.Draw(text);
}

void RenderSystem::OnUpdate() {
    if (!_window.IsOpen()) {
        return;
    }

    _window.Clear(sf::Color(10, 12, 18));

    GameStateComponent* gameState = nullptr;
    for (const auto stateEntity : _gameStates) {
        gameState = &_gameStatesStorage.Get(stateEntity);
        break;
    }

    if (gameState != nullptr && gameState->GameOver) {
        if (_fontLoaded) {
            DrawCenteredText("Game Over", 72, _window.Size().y / 2.f - 50.f, sf::Color::Red);
            DrawCenteredText("Score: " + std::to_string(gameState->FinalScore), 42, _window.Size().y / 2.f + 45.f, sf::Color::White);
            DrawCenteredText("Press any key to restart", 24, _window.Size().y / 2.f + 105.f, sf::Color(190, 190, 190));
        }

        _window.Display();
        return;
    }

    for (const auto entity : _circleRenderables) {
        const auto& position = _positionComponents.Get(entity);
        const auto& shapeData = _shapeComponents.Get(entity);

        sf::CircleShape shape(shapeData.Radius, shapeData.PointsCount);
        shape.setOrigin(shape.getGeometricCenter());
        shape.setPosition({position.X, position.Y});
        shape.setFillColor(shapeData.Color);
        shape.setOutlineColor(sf::Color(220, 242, 255));
        shape.setOutlineThickness(3.f);

        _window.Draw(shape);
    }

    for (const auto entity : _rectangleRenderables) {
        const auto& position = _positionComponents.Get(entity);
        const auto& shapeData = _rectangleComponents.Get(entity);

        sf::RectangleShape shape(shapeData.Size);
        shape.setOrigin(shapeData.Size / 2.f);
        shape.setPosition({position.X, position.Y});
        shape.setFillColor(shapeData.Color);

        _window.Draw(shape);
    }

    if (_fontLoaded && gameState != nullptr) {
        sf::Text score(_font, "Score: " + std::to_string(CurrentScore()));
        score.setCharacterSize(28);
        score.setFillColor(sf::Color::White);
        score.setPosition({20.f, 16.f});
        _window.Draw(score);
    }

    _window.Display();
}

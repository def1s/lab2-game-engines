//
// Created by Daniil Perekosov on 20.05.2026.
//

#include "RenderSystem.h"

#include "SFML/Graphics/CircleShape.hpp"
#include "SFML/Graphics/RectangleShape.hpp"
#include "SFML/Graphics/Text.hpp"

#include <string>

void RenderSystem::OnInit() {
    _fontLoaded = _font.openFromFile("fonts/futura.ttf") ||
                  _font.openFromFile("../fonts/futura.ttf") ||
                  _font.openFromFile("../../fonts/futura.ttf");
}

void RenderSystem::OnUpdate() {
    _window.clear(sf::Color(10, 12, 18));

    GameStateComponent* gameState = nullptr;
    for (const auto stateEntity : _gameStates) {
        gameState = &_gameStatesStorage.Get(stateEntity);
        break;
    }

    if (gameState != nullptr && gameState->GameOver) {
        if (_fontLoaded) {
            sf::Text title(_font, "Game Over");
            title.setCharacterSize(72);
            title.setFillColor(sf::Color::Red);
            title.setPosition({430.f, 280.f});
            _window.draw(title);

            sf::Text score(_font, "Score: " + std::to_string(gameState->Score));
            score.setCharacterSize(42);
            score.setFillColor(sf::Color::White);
            score.setPosition({520.f, 370.f});
            _window.draw(score);
        }

        _window.display();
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

        _window.draw(shape);
    }

    for (const auto entity : _rectangleRenderables) {
        const auto& position = _positionComponents.Get(entity);
        const auto& shapeData = _rectangleComponents.Get(entity);

        sf::RectangleShape shape(shapeData.Size);
        shape.setOrigin(shapeData.Size / 2.f);
        shape.setPosition({position.X, position.Y});
        shape.setFillColor(shapeData.Color);

        _window.draw(shape);
    }

    if (_fontLoaded && gameState != nullptr) {
        sf::Text score(_font, "Score: " + std::to_string(gameState->Score));
        score.setCharacterSize(28);
        score.setFillColor(sf::Color::White);
        score.setPosition({20.f, 16.f});
        _window.draw(score);
    }

    _window.display();
}

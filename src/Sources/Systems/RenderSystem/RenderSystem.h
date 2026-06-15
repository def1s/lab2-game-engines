//
// Created by Daniil Perekosov on 20.05.2026.
//

#ifndef ECS_DEMO_RENDERSYSTEM_H
#define ECS_DEMO_RENDERSYSTEM_H

#include "../../../ConfigReader/ConfigReader.h"
#include "../../../EcsBase/Components/ComponentStorage.hpp"
#include "../../../EcsBase/Filter/Filter.h"
#include "../../../EcsBase/Filter/FilterBuilder.h"
#include "../../../EcsBase/Systems/ISystem.h"
#include "../../../Services/Window/Window.h"

#include "../../Components/CircleShapeComponent.h"
#include "../../Components/GameStateComponent.h"
#include "../../Components/PlayerComponent.h"
#include "../../Components/PositionComponent.h"
#include "../../Components/RectangleShapeComponent.h"

#include "SFML/Graphics/Font.hpp"
class RenderSystem : public ISystem {
  private:
    Window& _window;
    const Config& _config;
    sf::Font _font;
    bool _fontLoaded = false;

    ComponentStorage<PositionComponent>& _positionComponents;
    ComponentStorage<CircleShapeComponent>& _shapeComponents;
    ComponentStorage<RectangleShapeComponent>& _rectangleComponents;
    ComponentStorage<GameStateComponent>& _gameStatesStorage;
    ComponentStorage<PlayerComponent>& _playersStorage;

    Filter _circleRenderables;
    Filter _rectangleRenderables;
    Filter _gameStates;
    Filter _players;

    int CurrentScore();
    void DrawCenteredText(const std::string& value, unsigned int size, float y, const sf::Color& color);

  public:
    RenderSystem(World& world, Window& window, const Config& config)
        : ISystem(world), _window(window), _config(config), _positionComponents(world.GetStorage<PositionComponent>()), _shapeComponents(world.GetStorage<CircleShapeComponent>()),
          _rectangleComponents(world.GetStorage<RectangleShapeComponent>()), _gameStatesStorage(world.GetStorage<GameStateComponent>()), _playersStorage(world.GetStorage<PlayerComponent>()),
          _circleRenderables(FilterBuilder(world).With<PositionComponent>().With<CircleShapeComponent>().Build()),
          _rectangleRenderables(FilterBuilder(world).With<PositionComponent>().With<RectangleShapeComponent>().Build()), _gameStates(FilterBuilder(world).With<GameStateComponent>().Build()),
          _players(FilterBuilder(world).With<PlayerComponent>().Build()) {}

    void OnInit() override;

    void OnUpdate() override;
};

#endif // ECS_DEMO_RENDERSYSTEM_H

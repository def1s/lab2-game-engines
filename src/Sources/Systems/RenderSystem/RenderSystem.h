//
// Created by Daniil Perekosov on 20.05.2026.
//

#ifndef ECS_DEMO_RENDERSYSTEM_H
#define ECS_DEMO_RENDERSYSTEM_H

#include "../../../EcsBase/Components/ComponentStorage.hpp"
#include "../../../EcsBase/Filter/Filter.h"
#include "../../../EcsBase/Filter/FilterBuilder.h"
#include "../../../EcsBase/Systems/ISystem.h"

#include "../../Components/CircleShapeComponent.h"
#include "../../Components/GameStateComponent.h"
#include "../../Components/PositionComponent.h"
#include "../../Components/RectangleShapeComponent.h"

#include "SFML/Graphics/Font.hpp"
#include "SFML/Graphics/RenderWindow.hpp"
#include "SFML/Window/Window.hpp"

class RenderSystem : public ISystem {
  private:
    sf::RenderWindow& _window;
    sf::Font _font;
    bool _fontLoaded = false;

    ComponentStorage<PositionComponent>& _positionComponents;
    ComponentStorage<CircleShapeComponent>& _shapeComponents;
    ComponentStorage<RectangleShapeComponent>& _rectangleComponents;
    ComponentStorage<GameStateComponent>& _gameStatesStorage;

    Filter _circleRenderables;
    Filter _rectangleRenderables;
    Filter _gameStates;

  public:
    RenderSystem(World& world, sf::RenderWindow& window)
        : ISystem(world), _window(window),
          _positionComponents(world.GetStorage<PositionComponent>()),
          _shapeComponents(world.GetStorage<CircleShapeComponent>()),
          _rectangleComponents(world.GetStorage<RectangleShapeComponent>()),
          _gameStatesStorage(world.GetStorage<GameStateComponent>()),
          _circleRenderables(
              FilterBuilder(world).With<PositionComponent>().With<CircleShapeComponent>().Build()),
          _rectangleRenderables(FilterBuilder(world)
                  .With<PositionComponent>()
                  .With<RectangleShapeComponent>()
                  .Build()),
          _gameStates(FilterBuilder(world).With<GameStateComponent>().Build()) {}

    void OnInit() override;

    void OnUpdate() override;
};

#endif // ECS_DEMO_RENDERSYSTEM_H

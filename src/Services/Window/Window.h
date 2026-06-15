#ifndef WINDOW_H
#define WINDOW_H

#include <SFML/Graphics.hpp>
#include <optional>

#include "imgui-SFML.h"

#include "../../ConfigReader/ConfigReader.h"

class Window {
    sf::RenderWindow _window;
    sf::Clock _frameClock;

  public:
    explicit Window(const Config& config);
    ~Window();

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    bool IsOpen() const;
    void Close();
    std::optional<sf::Event> PollEvent();
    void ProcessEvent(const sf::Event& event);
    void BeginFrame();
    void Clear(const sf::Color& color);
    void Draw(const sf::Drawable& drawable);
    void Display();
    sf::Vector2u Size() const;
};

#endif // WINDOW_H

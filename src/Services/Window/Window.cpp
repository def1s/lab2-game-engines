#include "Window.h"

#include <stdexcept>

Window::Window(const Config& config) : _window(sf::VideoMode({config.WindowWidth, config.WindowHeight}), config.WindowTitle) {
    _window.setFramerateLimit(config.FrameLimit);
    _window.setVerticalSyncEnabled(true);
    _window.setKeyRepeatEnabled(false);

    if (!ImGui::SFML::Init(_window)) {
        throw std::runtime_error("Failed to initialize ImGui-SFML");
    }
}

Window::~Window() {
    ImGui::SFML::Shutdown();
}

bool Window::IsOpen() const {
    return _window.isOpen();
}

void Window::Close() {
    _window.close();
}

std::optional<sf::Event> Window::PollEvent() {
    return _window.pollEvent();
}

void Window::ProcessEvent(const sf::Event& event) {
    ImGui::SFML::ProcessEvent(_window, event);
}

void Window::BeginFrame() {
    ImGui::SFML::Update(_window, _frameClock.restart());
}

void Window::Clear(const sf::Color& color) {
    _window.clear(color);
}

void Window::Draw(const sf::Drawable& drawable) {
    _window.draw(drawable);
}

void Window::Display() {
    ImGui::SFML::Render(_window);
    _window.display();
}

sf::Vector2u Window::Size() const {
    return _window.getSize();
}

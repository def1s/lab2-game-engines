#include "ConfigReader.h"

#include <fstream>
#include <nlohmann/json.hpp>
#include <stdexcept>
#include <utility>

ConfigReader::ConfigReader(std::string configPath) : _configPath(std::move(configPath)) {}

Config ConfigReader::ReadConfig() const {
    std::ifstream file(_configPath);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open config file: " + _configPath);
    }

    nlohmann::json json;
    file >> json;

    Config config;
    config.WindowWidth = json.value("windowWidth", config.WindowWidth);
    config.WindowHeight = json.value("windowHeight", config.WindowHeight);
    config.WindowTitle = json.value("windowTitle", config.WindowTitle);
    config.FrameLimit = json.value("frameLimit", config.FrameLimit);
    config.PlayerSpeed = json.value("playerSpeed", config.PlayerSpeed);
    config.PlayerRadius = json.value("playerRadius", config.PlayerRadius);
    config.PlayerColliderSize = json.value("playerColliderSize", config.PlayerColliderSize);
    config.PlayerBottomOffset = json.value("playerBottomOffset", config.PlayerBottomOffset);
    config.ShootCooldownMs = json.value("shootCooldownMs", config.ShootCooldownMs);
    config.BulletSpeed = json.value("bulletSpeed", config.BulletSpeed);
    config.BulletWidth = json.value("bulletWidth", config.BulletWidth);
    config.BulletHeight = json.value("bulletHeight", config.BulletHeight);
    config.AsteroidSpawnMinMs = json.value("asteroidSpawnMinMs", config.AsteroidSpawnMinMs);
    config.AsteroidSpawnMaxMs = json.value("asteroidSpawnMaxMs", config.AsteroidSpawnMaxMs);
    config.AsteroidSpeedMin = json.value("asteroidSpeedMin", config.AsteroidSpeedMin);
    config.AsteroidSpeedMax = json.value("asteroidSpeedMax", config.AsteroidSpeedMax);
    config.AsteroidSizeMin = json.value("asteroidSizeMin", config.AsteroidSizeMin);
    config.AsteroidSizeMax = json.value("asteroidSizeMax", config.AsteroidSizeMax);
    config.AsteroidDirectionXMin = json.value("asteroidDirectionXMin", config.AsteroidDirectionXMin);
    config.AsteroidDirectionXMax = json.value("asteroidDirectionXMax", config.AsteroidDirectionXMax);
    config.AsteroidDirectionYMin = json.value("asteroidDirectionYMin", config.AsteroidDirectionYMin);
    config.AsteroidDirectionYMax = json.value("asteroidDirectionYMax", config.AsteroidDirectionYMax);
    config.AsteroidPointsMin = json.value("asteroidPointsMin", config.AsteroidPointsMin);
    config.AsteroidPointsMax = json.value("asteroidPointsMax", config.AsteroidPointsMax);
    config.FontPath = json.value("fontPath", config.FontPath);

    return config;
}

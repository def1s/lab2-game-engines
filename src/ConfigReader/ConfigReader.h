#ifndef CONFIGREADER_H
#define CONFIGREADER_H

#include <string>

struct Config {
    unsigned int WindowWidth = 1280;
    unsigned int WindowHeight = 720;
    std::string WindowTitle = "ECS Asteroids";
    unsigned int FrameLimit = 60;

    float PlayerSpeed = 420.f;
    float PlayerRadius = 36.f;
    float PlayerColliderSize = 64.f;
    float PlayerBottomOffset = 90.f;

    float ShootCooldownMs = 250.f;
    float BulletSpeed = 650.f;
    float BulletWidth = 8.f;
    float BulletHeight = 26.f;

    float AsteroidSpawnMinMs = 600.f;
    float AsteroidSpawnMaxMs = 1200.f;
    float AsteroidSpeedMin = 90.f;
    float AsteroidSpeedMax = 190.f;
    float AsteroidSizeMin = 22.f;
    float AsteroidSizeMax = 55.f;
    float AsteroidDirectionXMin = -0.35f;
    float AsteroidDirectionXMax = 0.35f;
    float AsteroidDirectionYMin = 0.7f;
    float AsteroidDirectionYMax = 1.f;
    int AsteroidPointsMin = 5;
    int AsteroidPointsMax = 10;

    std::string FontPath = "fonts/futura.ttf";
};

class ConfigReader {
    std::string _configPath;

  public:
    explicit ConfigReader(std::string configPath);
    Config ReadConfig() const;
};

#endif // CONFIGREADER_H

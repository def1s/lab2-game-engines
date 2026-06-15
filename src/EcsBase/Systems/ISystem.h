#ifndef ISYSTEM_H
#define ISYSTEM_H

#include "IInitializer.h"

class ISystem : public IInitializer {
  public:
    ISystem(World& world) : IInitializer(world) {}

    ~ISystem() override = default;

    // Повторяющаяся логика системы. SystemsManager вызывает ее каждый кадр/тик
    // после того, как для новых систем уже был вызван OnInit().
    virtual void OnUpdate() = 0;
};

#endif // ISYSTEM_H

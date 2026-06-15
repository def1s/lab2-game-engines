#ifndef IINITIALIZER_H
#define IINITIALIZER_H

#include "../World/World.h"

class IInitializer {
  protected:
    // Системы получают один общий World и через него создают сущности,
    // берут хранилища компонентов и строят фильтры.
    World& world;

  public:
    IInitializer(World& world) : world(world) {}
    const World& GetWorld() const {
        return world;
    }

    virtual ~IInitializer() = default;

    // Одноразовая стадия подготовки: создать стартовые сущности,
    // закешировать данные, подписаться на внешние источники и т.п.
    virtual void OnInit() = 0;
};

#endif // IINITIALIZER_H

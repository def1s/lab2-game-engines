#ifndef COLLISIONCOMPONENT_H
#define COLLISIONCOMPONENT_H

#include <vector>

struct CollisionComponent {
    std::vector<int> CollidedEntities;

    void Add(const int entity) {
        CollidedEntities.push_back(entity);
    }

    void Clear() {
        CollidedEntities.clear();
    }
};

#endif // COLLISIONCOMPONENT_H

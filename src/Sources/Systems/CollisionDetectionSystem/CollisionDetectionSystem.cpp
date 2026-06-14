#include "./CollisionDetectionSystem.h"

#include <algorithm>
#include <cmath>

void CollisionDetectionSystem::OnInit() {}

bool CollisionDetectionSystem::IsGameOver() {
    for (const auto stateEntity : _gameStates) {
        if (_gameStatesStorage.Get(stateEntity).GameOver) {
            return true;
        }
    }
    return false;
}

bool CollisionDetectionSystem::IntersectsBoxCircle(const int boxEntity, const int circleEntity) {
    const auto& boxPosition = _positions.Get(boxEntity);
    const auto& box = _boxColliders.Get(boxEntity);

    const auto& circlePosition = _positions.Get(circleEntity);
    const auto& circle = _circleColliders.Get(circleEntity);

    const float halfWidth = box.Size.x / 2.f;
    const float halfHeight = box.Size.y / 2.f;

    const float closestX =
        std::clamp(circlePosition.X, boxPosition.X - halfWidth, boxPosition.X + halfWidth);
    const float closestY =
        std::clamp(circlePosition.Y, boxPosition.Y - halfHeight, boxPosition.Y + halfHeight);

    const float dx = circlePosition.X - closestX;
    const float dy = circlePosition.Y - closestY;

    return dx * dx + dy * dy <= circle.Radius * circle.Radius;
}

void CollisionDetectionSystem::OnUpdate() {
    for (const auto entity : _collidables) {
        _collisions.Get(entity).Clear();
    }

    if (IsGameOver()) {
        return;
    }

    for (const auto box : _boxes) {
        for (const auto circle : _circles) {
            if (!IntersectsBoxCircle(box, circle)) {
                continue;
            }

            _collisions.Get(box).Add(circle);
            _collisions.Get(circle).Add(box);
        }
    }
}

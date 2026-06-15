#include "./CollisionDetectionSystem.h"

#include <algorithm>
#include <cmath>
#include <vector>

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

    const float closestX = std::clamp(circlePosition.X, boxPosition.X - halfWidth, boxPosition.X + halfWidth);
    const float closestY = std::clamp(circlePosition.Y, boxPosition.Y - halfHeight, boxPosition.Y + halfHeight);

    const float dx = circlePosition.X - closestX;
    const float dy = circlePosition.Y - closestY;

    return dx * dx + dy * dy <= circle.Radius * circle.Radius;
}

bool CollisionDetectionSystem::IntersectsBoxes(const int firstEntity, const int secondEntity) {
    const auto& firstPosition = _positions.Get(firstEntity);
    const auto& first = _boxColliders.Get(firstEntity);
    const auto& secondPosition = _positions.Get(secondEntity);
    const auto& second = _boxColliders.Get(secondEntity);

    return std::abs(firstPosition.X - secondPosition.X) <= (first.Size.x + second.Size.x) / 2.f && std::abs(firstPosition.Y - secondPosition.Y) <= (first.Size.y + second.Size.y) / 2.f;
}

bool CollisionDetectionSystem::IntersectsCircles(const int firstEntity, const int secondEntity) {
    const auto& firstPosition = _positions.Get(firstEntity);
    const auto& first = _circleColliders.Get(firstEntity);
    const auto& secondPosition = _positions.Get(secondEntity);
    const auto& second = _circleColliders.Get(secondEntity);

    const float dx = firstPosition.X - secondPosition.X;
    const float dy = firstPosition.Y - secondPosition.Y;
    const float radii = first.Radius + second.Radius;
    return dx * dx + dy * dy <= radii * radii;
}

void CollisionDetectionSystem::AddCollision(const int firstEntity, const int secondEntity) {
    _collisions.Get(firstEntity).Add(secondEntity);
    _collisions.Get(secondEntity).Add(firstEntity);
}

void CollisionDetectionSystem::OnUpdate() {
    for (const auto entity : _collidables) {
        _collisions.Get(entity).Clear();
    }

    if (IsGameOver()) {
        return;
    }

    std::vector<int> boxes;
    std::vector<int> circles;
    for (const int box : _boxes) {
        boxes.push_back(box);
    }
    for (const int circle : _circles) {
        circles.push_back(circle);
    }

    for (size_t first = 0; first < boxes.size(); first++) {
        for (size_t second = first + 1; second < boxes.size(); second++) {
            if (IntersectsBoxes(boxes[first], boxes[second])) {
                AddCollision(boxes[first], boxes[second]);
            }
        }
    }

    for (const int box : boxes) {
        for (const int circle : circles) {
            if (!IntersectsBoxCircle(box, circle)) {
                continue;
            }

            AddCollision(box, circle);
        }
    }

    for (size_t first = 0; first < circles.size(); first++) {
        for (size_t second = first + 1; second < circles.size(); second++) {
            if (IntersectsCircles(circles[first], circles[second])) {
                AddCollision(circles[first], circles[second]);
            }
        }
    }
}

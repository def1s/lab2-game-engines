#include "DestroySystem.h"

#include <unordered_set>
#include <vector>

void DestroySystem::OnInit() {}

void DestroySystem::OnUpdate() {
    std::unordered_set<int> targets;
    std::vector<int> events;
    for (const int event : _destroyEvents) {
        targets.insert(_destroyEventsStorage.Get(event).Target);
        events.push_back(event);
    }

    for (const int target : targets) {
        if (world.IsEntityAlive(target)) {
            world.RemoveEntity(target);
        }
    }
    for (const int event : events) {
        if (world.IsEntityAlive(event)) {
            world.RemoveEntity(event);
        }
    }
}

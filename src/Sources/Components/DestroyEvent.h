#ifndef DESTROYEVENT_H
#define DESTROYEVENT_H

struct DestroyEvent {
    int Target;

    explicit DestroyEvent(const int target) : Target(target) {}
};

#endif // DESTROYEVENT_H

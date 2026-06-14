#ifndef SHOOTERCOMPONENT_H
#define SHOOTERCOMPONENT_H

struct ShooterComponent {
    float Cooldown;
    float TimeLeft;

    ShooterComponent(const float cooldown) : Cooldown(cooldown), TimeLeft(0.f) {}
};

#endif // SHOOTERCOMPONENT_H

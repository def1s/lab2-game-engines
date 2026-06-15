#ifndef SCOREEVENT_H
#define SCOREEVENT_H

struct ScoreEvent {
    int Amount;

    explicit ScoreEvent(const int amount = 1) : Amount(amount) {}
};

#endif // SCOREEVENT_H

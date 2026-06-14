#ifndef ENTITYID_H
#define ENTITYID_H

#include <iostream>
#include <vector>

class EntityId {
    // Список id хранилищ компонентов, которые сейчас есть на сущности.
    // Это не сами компоненты, а "маска" состава сущности для World.
    std::vector<int> _componentStorageIDs;

    // Поколение защищает от старых ссылок на сущность: id может быть переиспользован,
    // но новое поколение покажет, что это уже другая сущность.
    int _gen;

  public:
    // Позиция сущности во внутреннем массиве World. Пока сущность жива,
    // по этому числу хранилища компонентов быстро находят свои данные.
    const int Id;

    EntityId(const int id, const int gen);

    void AddComponent(int componentStorageId);
    int RemoveComponent(int componentStorageId);

    bool IsRemoved() const;
    const std::vector<int>& GetComponentStorageIDs() const;
    int GetGen() const;

    void Remove();
    void Recycle();

    bool Equals(const EntityId& other) const;

    bool operator==(const EntityId& other) const;
    bool operator!=(const EntityId& other) const;

    friend std::ostream& operator<<(std::ostream& os, const EntityId& eId);
};

static const EntityId InvalidEntity(-1, -1);

#endif // ENTITYID_H

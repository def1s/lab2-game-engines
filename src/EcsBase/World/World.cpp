#include "World.h"

void World::EntityComponentsChanged(const int e, const int storageId, const bool added)
{
    // ComponentStorage<T> вызывает этот метод после Add/Remove.
    // World поддерживает список компонентных хранилищ, связанных с сущностью.
    auto &entity = _entities[e];
    if (added)
    {
        entity.AddComponent(storageId);
    } else
    {
        const int newComponentsCount = entity.RemoveComponent(storageId);
        if (newComponentsCount == 0)
        {
            // В этой реализации сущность без компонентов автоматически считается удаленной.
            entity.Remove();
            _freeEntities.push_back(entity.Id);
        }
    }
}

World::World()
{
    // Сразу резервируем небольшую емкость, чтобы первые добавления не дергали аллокатор.
    _entities.reserve(DefaultEntitiesCapacity);
    _freeEntities.reserve(DefaultEntitiesCapacity);
}

int World::CreateEntity()
{
    // Сначала пытаемся переиспользовать старый свободный слот,
    // чтобы entityId оставались компактными и sparse-массивы не разрастались без причины.
    int entityId;
    if (!_freeEntities.empty())
    {
        entityId = _freeEntities.back();
        _freeEntities.pop_back();
        _entities[entityId].Recycle();
    } else
    {
        // Свободных слотов нет - создаем новый EntityId с первым поколением.
        entityId = _entities.size();
        _entities.emplace_back(entityId, 1);
    }
    return entityId;
}

void World::RemoveEntity(int ent)
{
    // Удаление сущности означает удаление всех ее компонентов из их хранилищ.
    auto &entity = _entities[ent];
    if (entity.IsRemoved())
        return;

    // Копируем список компонентов, потому что Remove() ниже будет менять entity.Components().
    const auto components = entity.GetComponentStorageIDs();
    if (!components.empty())
    {
        // Идем с конца, чтобы безопасно удалить все компоненты даже при fast-remove внутри EntityId.
        for (int i = static_cast<int>(components.size()) - 1; i >= 0; i--)
            _componentStorages[components[i]]->Remove(ent);
    } else
    {
        entity.Remove();
        _freeEntities.push_back(entity.Id);
    }
}

EntityId World::GetPackedEntity(const int e) const
{
    // "Упакованная" сущность - это id + поколение.
    // Ее можно сохранить снаружи и потом проверить через UnpackEntity().
    return _entities[e];
}

bool World::UnpackEntity(const EntityId &eId, int &e) const
{
    // Проверяем, что слот еще жив и поколение совпадает.
    // Если id уже переиспользовали, старый EntityId не пройдет эту проверку.
    e = eId.Id;
    return IsEntityAlive(e) && eId.GetGen() == _entities[e].GetGen();
}

bool World::IsEntityAlive(const int e) const
{
    // Защита от выхода за границы и от обращений к уже удаленным слотам.
    if (e < 0 || e >= _entities.size())
    {
        return false;
    }

    auto &entity = _entities[e];
    return !entity.IsRemoved() && e == entity.Id;
}

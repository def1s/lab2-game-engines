#ifndef WORLD_H
#define WORLD_H

#include <memory>
#include <typeinfo>
#include <unordered_map>
#include <vector>

#include "../Components/ComponentStorage.hpp"
#include "../Entity/EntityId.h"
#include "IWorldInternal.h"

class World final : public internal::IWorldInternal {
    const int DefaultEntitiesCapacity = 64;

    // Все слоты сущностей. int entityId - это индекс в этом массиве.
    std::vector<EntityId> _entities;

    // Список свободных слотов, которые можно переиспользовать при CreateEntity().
    std::vector<int> _freeEntities;

    // Два представления одних и тех же хранилищ:
    // hash map быстро ищет storage по типу компонента,
    // vector быстро ищет storage по его числовому id при удалении сущности.
    std::unordered_map<size_t, std::shared_ptr<BaseComponentStorage>> _componentStoragesHash;
    std::vector<std::shared_ptr<BaseComponentStorage>> _componentStorages;

    int _storagesCount = 0;

  public:
    World();

    int CreateEntity();
    void RemoveEntity(int e);

    EntityId GetPackedEntity(int e) const;
    bool UnpackEntity(const EntityId& eId, int& e) const;

    bool IsEntityAlive(int e) const override;
    void EntityComponentsChanged(int e, int storageId, bool added) override;

    const std::vector<EntityId>& Entities() const {
        return _entities;
    }

    const std::vector<std::shared_ptr<BaseComponentStorage>>& ComponentStorages() const {
        return _componentStorages;
    }

    // TODO: зачем это?
    template <typename T> std::shared_ptr<ComponentStorage<T>> GetRawStorage() {
        // Каждый тип компонента имеет свое ComponentStorage<T>.
        // Если storage уже создан, возвращаем его; если нет - создаем лениво.
        const auto typeHash = typeid(T).hash_code();
        const auto foundStorageIterator = _componentStoragesHash.find(typeHash);

        if (foundStorageIterator != _componentStoragesHash.end())
            return std::static_pointer_cast<ComponentStorage<T>>(foundStorageIterator->second);

        // Числовой id хранилища равен его позиции в _componentStorages.
        // EntityId хранит именно эти id, чтобы World мог удалить все компоненты сущности.
        int storagesCount = _componentStorages.size();
        auto storage = std::make_shared<ComponentStorage<T>>(*this, storagesCount);
        _componentStoragesHash.insert({typeHash, storage});

        if (storagesCount == _componentStorages.capacity()) {
            const int newSize = _storagesCount << 1;
            _componentStorages.reserve(newSize);
        }
        _componentStorages.push_back(storage);
        return storage;
    }

    template <typename T> ComponentStorage<T>& GetStorage() {
        // Публичный удобный доступ: большинство системам нужна ссылка,
        // а не shared_ptr на базовый интерфейс.
        return *GetRawStorage<T>();
    }
};

#endif // WORLD_H

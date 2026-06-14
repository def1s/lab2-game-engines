#ifndef FILTER_H
#define FILTER_H

#include <cstddef>
#include <iterator>
#include <memory>
#include <span>
#include <utility>
#include <vector>

#include "../Components/BaseComponentStorage.h"
#include "../World/World.h"

class Filter {
    World& _world;

    // Набор хранилищ, через которые сущность должна пройти проверку.
    std::vector<std::shared_ptr<BaseComponentStorage>> _componentStorages;

    // Индекс самого маленького storage в _componentStorages.
    // По нему выгоднее идти как по основному списку кандидатов.
    size_t _minStorageIndex = -1;

    size_t FindMinComponentStorage() const;

  public:
    Filter(World& world,
        const std::vector<std::shared_ptr<BaseComponentStorage>>& componentStorages);

    class Iterator {
        World& _world;

        // Сущности из самого маленького хранилища: это кандидаты на попадание в фильтр.
        const std::span<const int> _minStorageEntities;

        // Все storage из фильтра; по ним проверяем наличие остальных компонентов.
        const std::vector<std::shared_ptr<BaseComponentStorage>>& _storages;
        const size_t _minStorageIndex;

        // Текущая сущность-кандидат и ее индекс внутри _minStorageEntities.
        int _currentEntity;

        size_t _current;

        bool HasAllComponents() const;

        Iterator& Increment();

      public:
        using iterator_category = std::input_iterator_tag;
        using value_type = int;
        using difference_type = std::ptrdiff_t;

        Iterator(World& world,
            const std::vector<std::shared_ptr<BaseComponentStorage>>& storages,
            const std::span<const int>& minStorageEntities,
            const size_t minStorageIndex,
            const size_t current);

        value_type operator*() const;

        Iterator& operator++();

        bool operator!=(const Iterator& other) const;
    };

    Iterator begin();

    Iterator end();
};

#endif // FILTER_H

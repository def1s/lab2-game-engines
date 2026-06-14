#include "Filter.h"

#include <limits>

size_t Filter::FindMinComponentStorage() const {
    // Если нужен набор A+B+C, выгодно начинать перебор с самого редкого компонента.
    // Тогда меньше сущностей придется проверять на наличие остальных компонентов.
    size_t minStorageIndex = 0;
    int minCount = std::numeric_limits<int>::max();

    for (size_t i = 0; i < _componentStorages.size(); i++) {
        int count = _componentStorages[i]->Count();
        if (count < minCount) {
            minCount = count;
            minStorageIndex = i;
        }
    }

    return minStorageIndex;
}

bool Filter::Iterator::HasAllComponents() const {
    // Кандидат уже точно есть в minStorage, поэтому проверяем только остальные storage.
    for (size_t i = 0; i < _storages.size(); i++) {
        if (i == _minStorageIndex) {
            continue;
        }

        if (!_storages[i]->Has(_currentEntity)) {
            return false;
        }
    }

    return true;
}

Filter::Iterator& Filter::Iterator::Increment() {
    // Двигаемся по кандидатам, пока не найдем сущность со всеми компонентами
    // или не дойдем до конца списка.
    while (++_current < _minStorageEntities.size()) {
        _currentEntity = _minStorageEntities[_current];
        if (HasAllComponents()) {
            break;
        }
    }
    return *this;
}

Filter::Iterator::value_type Filter::Iterator::operator*() const {
    return _currentEntity;
}

Filter::Iterator& Filter::Iterator::operator++() {
    return Increment();
}

bool Filter::Iterator::operator!=(const Iterator& other) const {
    return _current != other._current;
}

Filter::Filter(World& world,
    const std::vector<std::shared_ptr<BaseComponentStorage>>& componentStorages)
    : _world(world), _componentStorages(componentStorages),
      _minStorageIndex(FindMinComponentStorage()) {}

Filter::Iterator::Iterator(World& world,
    const std::vector<std::shared_ptr<BaseComponentStorage>>& storages,
    const std::span<const int>& minStorageEntities,
    const size_t minStorageIndex,
    const size_t current)
    : _world(world), _minStorageEntities(minStorageEntities), _storages(storages),
      _minStorageIndex(minStorageIndex),
      _currentEntity(current < minStorageEntities.size() ? minStorageEntities[current] : -1),
      _current(current) {
    // begin() должен сразу указывать на первую подходящую сущность,
    // а не просто на первую сущность из самого маленького storage.
    if (_current < _minStorageEntities.size() && !HasAllComponents())
        Increment();
}

Filter::Iterator Filter::begin() {
    // Состав мира может измениться между кадрами, поэтому минимум пересчитывается
    // перед началом итерации.
    _minStorageIndex = FindMinComponentStorage();
    const auto& minStorageEntities = _componentStorages[_minStorageIndex]->Entities();
    const int current = 0;
    return Iterator(_world, _componentStorages, minStorageEntities, _minStorageIndex, current);
}

Filter::Iterator Filter::end() {
    // end() - это позиция сразу после последней сущности в минимальном storage.
    _minStorageIndex = FindMinComponentStorage();
    const auto& minStorageEntities = _componentStorages[_minStorageIndex]->Entities();
    const int current = minStorageEntities.size();
    return Iterator(_world, _componentStorages, minStorageEntities, _minStorageIndex, current);
}

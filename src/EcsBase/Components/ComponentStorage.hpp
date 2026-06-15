#ifndef COMPONENTSTORAGE_H
#define COMPONENTSTORAGE_H

#include <algorithm>
#include <stdexcept>
#include <typeinfo>
#include <utility>
#include <vector>

#include "../World/IWorldInternal.h"
#include "BaseComponentStorage.h"

template <typename T> class ComponentStorage final : public BaseComponentStorage {
    // Обратная ссылка нужна, чтобы сообщать World: у сущности появился
    // или исчез компонент этого типа.
    internal::IWorldInternal& _world;

    // Sparse set:
    // _data[denseIndex] хранит сам компонент,
    // _dense[denseIndex] хранит id сущности,
    // _sparse[entityId] хранит denseIndex или -1, если компонента нет.
    std::vector<T> _data;
    std::vector<int> _sparse;
    std::vector<int> _dense;

    // Количество реально занятых элементов. Сейчас оно совпадает с size(),
    // но отдельное поле делает намерение структуры данных явным.
    int _count = 0;

    // Id хранилища внутри World. Он попадает в EntityId::_components.
    int _id;

    void Resize(const int sparseSize, const int dataSize) {
        // sparse должен уметь индексироваться по entityId, поэтому расширяем
        // его до ближайшего блока и заполняем новые ячейки значением "нет компонента".
        int oldSparseSize = _sparse.size();

        if (oldSparseSize < sparseSize) {
            _sparse.resize(sparseSize);
            std::fill_n(_sparse.data() + oldSparseSize, sparseSize - oldSparseSize, -1);
        }

        if (_dense.capacity() < dataSize) {
            // Для dense/data важна вместимость: элементы будут добавляться push_back.
            _dense.reserve(dataSize);
            _data.reserve(dataSize);
        }
    }

  public:
    ComponentStorage(internal::IWorldInternal& w, const int id) : _world(w), _id(id) {}

    bool Has(const int entityId) const override {
        // Компонент есть, если id сущности попадает в sparse и там лежит валидный denseIndex.
        return entityId >= 0 && entityId < _sparse.size() && _sparse[entityId] >= 0;
    }

    T& Get(const int entityId) {
        // Сначала sparse переводит entityId в плотный индекс, затем data возвращает компонент.
        // Вызывающий код должен заранее знать, что компонент есть.
        return _data[_sparse[entityId]];
    }

    T& Add(const int entityId, const T& value) {
        // Готовим место: sparse растет по id сущности, dense/data - по числу компонентов.
        Resize((entityId / 64 + 1) * 64, _count >= _data.size() ? _data.size() + 64 : _data.size());

        // Добавляем компонент в конец плотных массивов и связываем entityId с этим индексом.
        _data.push_back(value);
        _dense.push_back(entityId);
        _sparse[entityId] = _count;
        _count++;

        // World обновит "маску" компонентов на EntityId.
        _world.EntityComponentsChanged(entityId, _id, true);
        return _data[_sparse[entityId]];
    }

    void Remove(const int entityId) override {
#if DEBUG
        if (!_world.IsEntityAlive(entityId))
            throw std::runtime_error("Try to remove from dead entity!");
#endif
        // Fast remove из dense/data: переносим последний компонент на место удаляемого.
        // Так не нужно сдвигать весь массив, но порядок компонентов не сохраняется.
        int arrayIndex = _sparse[entityId];
        int lastIndex = _count - 1;
        int lastEntityIid = _dense[lastIndex];

        // Если удаляем не последний элемент, lastEntityIid теперь указывает на arrayIndex.
        // Для случая "удаляем последний" эти присваивания тоже корректны.
        _data[arrayIndex] = std::move(_data[lastIndex]);
        _dense[arrayIndex] = lastEntityIid;
        _sparse[lastEntityIid] = arrayIndex;
        _sparse[entityId] = -1;

        _data.pop_back();
        _dense.pop_back();
        _count--;

        // World уберет id этого хранилища из списка компонентов сущности.
        _world.EntityComponentsChanged(entityId, _id, false);
    }

    // Все компоненты данного типа в плотном виде: удобно для перебора без дыр.
    std::span<const T> All() const {
        return std::span(_data.begin(), _count);
    }

    // Все сущности, на которых есть компонент T. Индексы совпадают с All():
    // Entities()[i] владеет компонентом All()[i].
    std::span<const int> Entities() const override {
        return std::span(_dense.begin(), _count);
    }

    int Count() const override {
        return _count;
    }

    int Id() const override {
        return _id;
    }

    const char* TypeName() const override {
        return typeid(T).name();
    }
};

#endif // COMPONENTSTORAGE_H

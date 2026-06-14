#include "EntityId.h"

EntityId::EntityId(const int id, const int gen) : _gen(gen), Id(id) {}

void EntityId::AddComponent(const int componentStorageId) {
    // Запоминаем id хранилища компонента, чтобы World знал,
    // откуда потом удалить данные при удалении сущности.
    _componentStorageIDs.push_back(componentStorageId);
}

int EntityId::RemoveComponent(const int componentStorageId) {
    for (int i = 0; i < _componentStorageIDs.size(); i++) {
        if (_componentStorageIDs[i] != componentStorageId) {
            continue;
        }

        // Порядок компонентов на сущности не важен, поэтому удаляем быстро:
        // заменяем найденный элемент последним и отрезаем хвост вектора.
        _componentStorageIDs[i] = _componentStorageIDs[_componentStorageIDs.size() - 1];
        _componentStorageIDs.pop_back();
        return _componentStorageIDs.size();
    }

    return _componentStorageIDs.size();
}

bool EntityId::IsRemoved() const {
    // Отрицательное поколение означает, что слот сущности свободен.
    return _gen < 0;
}

const std::vector<int>& EntityId::GetComponentStorageIDs() const {
    return _componentStorageIDs;
}

int EntityId::GetGen() const {
    return _gen;
}

void EntityId::Remove() {
    // Инвалидируем поколение и очищаем список компонентов.
    // Id остается прежним, потому что слот потом можно переиспользовать.
    _gen = -(_gen + 1);
    _componentStorageIDs.clear();
}

void EntityId::Recycle() {
    // Возвращаем слот в живое состояние. Поколение меняется относительно старой сущности,
    // поэтому сохраненный снаружи EntityId уже не пройдет проверку World::UnpackEntity.
    _gen *= -1;
}

bool EntityId::Equals(const EntityId& other) const {
    // Сущности равны только если совпадает и слот, и поколение.
    return Id == other.Id && _gen == other._gen;
}

bool EntityId::operator==(const EntityId& other) const {
    return this->Equals(other);
}

bool EntityId::operator!=(const EntityId& other) const {
    return !this->Equals(other);
}

std::ostream& operator<<(std::ostream& os, const EntityId& eId) {
    os << "EntityId(Id: " << eId.Id << ", Gen: " << eId.GetGen() << ")";
    return os;
}

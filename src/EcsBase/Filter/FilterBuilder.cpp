#include "FilterBuilder.h"

FilterBuilder::FilterBuilder(World& world)
    : _world(world)
{
    // Обычно фильтр состоит из нескольких компонентов, поэтому небольшой reserve
    // убирает лишние перевыделения памяти при цепочке With<A>().With<B>().
    _componentStorages.reserve(4);
}

Filter FilterBuilder::Build() const
{
    // Filter получает уже собранный список storage и дальше сам умеет итерироваться.
    return Filter(_world, _componentStorages);
}

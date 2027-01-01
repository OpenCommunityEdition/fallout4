#pragma once

inline void hknpCollisionDispatcher::registerCacheCreator(hknpCollisionDispatchType::Enum typeA, hknpCollisionDispatchType::Enum typeB, void (*func)(const hknpWorld &, const hknpBody &, const hknpBody &, hknpCollisionCacheWriter *)) {
    m_dispatchTable[typeA][typeB] = func;
    m_dispatchTable[typeB][typeA] = func;
}

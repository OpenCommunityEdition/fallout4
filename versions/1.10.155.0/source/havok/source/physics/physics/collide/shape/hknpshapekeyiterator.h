#pragma once
#include "havok/source/physics/physics/collide/shape/hknpshape.h"

template <int T>
class hknpShapeKeyIterator {
public:
    hknpShapeKeyIterator(const hknpShape & shape, const hknpShape::GetShapeKeysConfig & config);
    bool isValid() const;
    void next();
    const unsigned int & getShapeKey() const;
protected:
    const hknpShape & m_shape;
    hknpShape::GetShapeKeysConfig m_config;
    unsigned int m_keys[T];
    int m_numKeys;
    int m_index;
};

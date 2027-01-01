#pragma once
#include "havok/physics/physics/collide/shape/hknpshape.h"

template <int SIZE>
class hknpShapeKeyIterator {
public:
    hknpShapeKeyIterator(const hknpShape &shape, const hknpShape::GetShapeKeysConfig &config);
    bool isValid() const;
    void next();
    const unsigned int &getShapeKey() const;
protected:
    const hknpShape &m_shape;
    hknpShape::GetShapeKeysConfig m_config;
    unsigned int m_keys[SIZE];
    int m_numKeys;
    int m_index;
};

#include "havok/physics/physics/collide/shape/hknpshapekeyiterator.inl"

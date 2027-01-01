#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/shape/query/hkpshaperaycastcollectoroutput.h"

struct hkpShapeRayCastOutput : public hkpShapeRayCastCollectorOutput {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpShapeRayCastOutput);
    hkpShapeRayCastOutput();
    void changeLevel(int);
    void setKey(unsigned int);
    int getLevel() const;
    void reset();
private:
    void _reset();
public:
    unsigned int m_shapeKeys[8];
private:
    int m_shapeKeyIndex;
};

struct hkpShapeRayBundleCastOutput {
    void reset();
    hkpShapeRayCastOutput m_outputs[4];
};

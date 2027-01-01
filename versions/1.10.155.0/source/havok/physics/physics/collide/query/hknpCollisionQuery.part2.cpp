#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x1416582f0
// hknpCollisionQueryContext::initializeFromWorld   hknpcollisionquery.cpp:36
namespace f4m_141658300 {
// src: PC_PDB_2019 0x141658300 (declaration types; members are read and written at byte offsets)

class hknpShapeTagCodec;
class hknpCollisionQueryDispatcherBase;

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();

    uint8_t unk00[0x10];
};

// Holds read access to a world for its lifetime.
class hknpReadAccess141658300 {
public:
    hknpReadAccess141658300(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
    ~hknpReadAccess141658300() { m_check.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_check;
};

class hknpWorld {
public:
    hknpShapeTagCodec* getShapeTagCodec()
    {
        hknpReadAccess141658300 access(m_threadSafetyCheck);
        return m_shapeTagCodec;
    }

    uint8_t unk000[0x200];
    hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;  // 200
    uint8_t unk208[0x638 - 0x208];
    hknpShapeTagCodec* m_shapeTagCodec;  // 638
    uint8_t unk640[0x690 - 0x640];
    hknpThreadSafetyCheck m_threadSafetyCheck;  // 690
};

class hknpCollisionQueryContext {
public:
    void initializeFromWorld(hknpWorld* world);

    hknpCollisionQueryDispatcherBase* m_queryDispatcher;  // 00
    hknpShapeTagCodec* m_shapeTagCodec;                   // 08
};

void hknpCollisionQueryContext::initializeFromWorld(hknpWorld* world)
{
    m_shapeTagCodec = world->getShapeTagCodec();
    m_queryDispatcher = world->m_collisionQueryDispatcher;
}
}   // namespace f4m_141658300

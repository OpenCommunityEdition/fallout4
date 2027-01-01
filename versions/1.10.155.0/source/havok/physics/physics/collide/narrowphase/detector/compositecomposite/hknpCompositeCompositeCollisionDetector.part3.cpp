#include "f4_common.h"
#include <xmmintrin.h>
#include <windows.h>
#include <cstdint>
#include <new>

// @f4 0x14176c2a0
// hknpSetShapeKeyACdDetector::destructCollisionCache   hknpcompositecompositecollisiondetector.cpp:554
namespace f4m_14176c2b0 {
// Base implementation: the detector keeps no collision cache of its own.
// src: PC_PDB_2019 0x14176c2b0
extern "C" void hknpSetShapeKeyACdDetector_destructCollisionCache()
{
}
}   // namespace f4m_14176c2b0

// @f4 0x14176dfc0
// hknpShapeTagCodec::decode   hknpshapetagcodec.h:83
namespace f4m_14176dfd0 {
class hknpBody;
class hknpShape;
struct hknpQueryFilterData;
struct hknpShapeTagPathEntry {
    uint16_t m_shapeTag;
    const hknpShape* m_parentShape;
    uint32_t m_shapeKey;
    const hknpShape* m_shape;
};

// src: reasoned (vtable slots 0..4 are unknown stand-ins)
class hkReferencedObject {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
};

// src: PC_PDB_2019 0x14176dfd0
class hknpShapeTagCodec : public hkReferencedObject {
public:
    uint8_t m_type;
    virtual void decodeSingle(uint16_t tag, int queryType, const hknpBody* body, const hknpShape* rootShape, const hknpShape* parentShape, uint32_t shapeKey, const hknpShape* shape, hknpQueryFilterData* out) const;
    void decode(const hknpShapeTagPathEntry* shapeTagPath, int numShapeTagPathEntries, uint16_t finalTag, int queryType, const hknpBody* body, const hknpShape* rootShape, const hknpShape* parentShape, uint32_t shapeKey, const hknpShape* shape, hknpQueryFilterData* decodedDataOut) const;
};

void hknpShapeTagCodec::decode(const hknpShapeTagPathEntry* shapeTagPath, int numShapeTagPathEntries, uint16_t finalTag, int queryType, const hknpBody* body, const hknpShape* rootShape, const hknpShape* parentShape, uint32_t shapeKey, const hknpShape* shape, hknpQueryFilterData* decodedDataOut) const {
    for (int i = 0; i < numShapeTagPathEntries; i++) {
        decodeSingle(shapeTagPath[i].m_shapeTag, queryType, body, rootShape, shapeTagPath[i].m_parentShape, shapeTagPath[i].m_shapeKey, shapeTagPath[i].m_shape, decodedDataOut);
    }
    decodeSingle(finalTag, queryType, body, rootShape, parentShape, shapeKey, shape, decodedDataOut);
}
}   // namespace f4m_14176dfd0

// @f4 0x14176e0d0
// hknpShapeTagCodec::decodeImpl   hknpshapetagcodec.inl:15
namespace f4m_14176e0e0 {
class hknpBody;
class hknpShape;
struct hknpQueryFilterData;
struct hknpShapeTagPathEntry {
    uint16_t m_shapeTag;
    const hknpShape* m_parentShape;
    uint32_t m_shapeKey;
    const hknpShape* m_shape;
};

// src: reasoned (vtable slots 0..4 are unknown stand-ins)
class hkReferencedObject {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
};

// src: PC_PDB_2019 0x14176e0e0
class hknpShapeTagCodec : public hkReferencedObject {
public:
    uint8_t m_type;
    virtual void decodeSingle(uint16_t tag, int queryType, const hknpBody* body, const hknpShape* rootShape, const hknpShape* parentShape, uint32_t shapeKey, const hknpShape* shape, hknpQueryFilterData* out) const;
    void decodeImpl(const hknpShapeTagPathEntry* shapeTagPath, int numShapeTagPathEntries, uint16_t finalTag, int queryType, const hknpBody* body, const hknpShape* rootShape, const hknpShape* parentShape, uint32_t shapeKey, const hknpShape* shape, hknpQueryFilterData* decodedDataOut) const;
};

void hknpShapeTagCodec::decodeImpl(const hknpShapeTagPathEntry* shapeTagPath, int numShapeTagPathEntries, uint16_t finalTag, int queryType, const hknpBody* body, const hknpShape* rootShape, const hknpShape* parentShape, uint32_t shapeKey, const hknpShape* shape, hknpQueryFilterData* decodedDataOut) const {
    for (int i = 0; i < numShapeTagPathEntries; i++) {
        decodeSingle(shapeTagPath[i].m_shapeTag, queryType, body, rootShape, shapeTagPath[i].m_parentShape, shapeTagPath[i].m_shapeKey, shapeTagPath[i].m_shape, decodedDataOut);
    }
    decodeSingle(finalTag, queryType, body, rootShape, parentShape, shapeKey, shape, decodedDataOut);
}
}   // namespace f4m_14176e0e0

// @f4 0x14176e1e0
// hknpModifierManager::getCombinedBodyRootFlags   hknpmodifiermanager.inl:56
namespace f4m_14176e1f0 {
uint32_t * hknpModifierManager_getCombinedBodyRootFlags(int64_t argument1,uint32_t *argument2,int64_t argument3,int64_t *argument4, int64_t *argument5)
{
  *argument2 = *(uint32_t *)(argument3 + 0xc + (uint64_t)*(uint16_t *)(*argument5 + 0x70) * 0x50) |
             *(uint32_t *)(argument3 + 0xc + (uint64_t)*(uint16_t *)(*argument4 + 0x70) * 0x50) |
             *(uint32_t *)(*argument5 + 0x40) | *(uint32_t *)(*argument4 + 0x40) | *(uint32_t *)(argument1 + 0x5f0);
  return argument2;
}
}   // namespace f4m_14176e1f0

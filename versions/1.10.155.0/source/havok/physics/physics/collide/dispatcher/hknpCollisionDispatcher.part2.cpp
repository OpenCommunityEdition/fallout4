#include "f4_common.h"
#include "hkAabb16.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

// @f4 0x14176a140
// hknpCollisionDispatcher::dispatchBodyPairs   hknpcollisiondispatcher.cpp:108
namespace f4m_14176a150 {
class hknpThreadSafetyCheck {
public:
  struct Accessor {
    hknpThreadSafetyCheck &owner;
    Accessor(hknpThreadSafetyCheck &check) : owner(check) {
      owner.acquireReadAccess();
    }
    ~Accessor() { owner.releaseReadAccess(); }
  };
  void acquireReadAccess();
  void releaseReadAccess();
};
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, hknpBodyIdBaseDiscriminant> {
};
struct hknpBodyIdPair {
  hknpBodyId m_bodyA, m_bodyB;
};

class hknpShape {
public:
  char referenceState[16];
  unsigned short m_flags;
  unsigned char m_numShapeKeyBits;
  unsigned char m_dispatchType;
};

class hknpBody {
public:
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const hknpShape *m_shape;
  hkAabb16 m_aabb;
  hknpBodyId m_id, m_nextAttachedBodyId;
  unsigned m_motionId, m_broadPhaseId;
  unsigned short m_materialId;
  unsigned char m_qualityId, m_timAngle;
  unsigned short m_maxTimDistance, m_maxContactDistance;
  unsigned m_indexIntoActiveListOrDeactivatedIslandId;
  hkHalf m_radiusOfComCenteredBoundingSphere;
  unsigned char m_spuFlags, m_shapeSizeDiv16;
  hkPackedUnitVector<4> m_motionToBodyRotation;
  hkUlong m_userData;
};

class hknpMaterial {
public:
  const char *m_name;
  unsigned m_isExclusive, m_flags;
  unsigned char m_triggerType;
  char contactProperties[63];
};

class hknpMaterialLibrary {
public:
  char libraryState[40];
  hknpMaterial *m_entries;
};

class hknpWorld {
public:
  char worldBase[16];
  struct {
    void *m_world;
    void *m_motionManager;
    hkArray<hknpBody> m_bodies;
  } m_bodyManager;
  char managers[0x598];
  hknpMaterialLibrary *m_materialLibrary;
  char services[0xc0];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;
  __forceinline const hknpBody &getBody(hknpBodyId id) const {
    hknpThreadSafetyCheck::Accessor read(m_threadSafetyCheck);
    const hknpBody &body = m_bodyManager.m_bodies[static_cast<int>(id.value())];
    return body;
  }
  __forceinline const hknpMaterialLibrary *getMaterialLibrary() const {
    hknpThreadSafetyCheck::Accessor read(m_threadSafetyCheck);
    const hknpMaterialLibrary *lib = m_materialLibrary;
    return lib;
  }
};

class hkBlockStreamBase {
public:
  class Block;
  struct Stream {
    char state[8];
    int m_numTotalElements;
  };
  class Writer {
  public:
    Stream *m_blockStream;
    Block *m_currentBlock;
    int m_currentByteLocation, m_currentBlockNumElems;
  };
  class Range {
  public:
    Block *m_startBlock;
    unsigned short m_startByteLocation, m_startBlockNumElements;
    int m_numElements;
    Range() : m_numElements(0) {}
    __forceinline void setStartPoint(const Writer *__restrict it) {
      Block *block = it->m_currentBlock;
      unsigned short byteOffset =
          static_cast<unsigned short>(it->m_currentByteLocation);
      unsigned short blockCount =
          static_cast<unsigned short>(it->m_currentBlockNumElems);
      int numElements =
          -(it->m_blockStream->m_numTotalElements + it->m_currentBlockNumElems);
      m_startBlock = block;
      m_startByteLocation = byteOffset;
      m_startBlockNumElements = blockCount;
      m_numElements = numElements;
    }
    void setEndPoint(const Writer *__restrict it);
  };
  class Reader {
  public:
    Block *m_currentBlock;
    const hknpBodyIdPair *m_currentByteLocation;
    int m_numElementsToReadInOtherBlocks, m_numElementsToReadInThisBlock;
    void setToRange(const Range *);

  protected:
    const void *advanceToNewBlock();

  public:
    __forceinline const hknpBodyIdPair *advance() {
      if (--m_numElementsToReadInThisBlock > 0)
        return ++m_currentByteLocation;
      return static_cast<const hknpBodyIdPair *>(advanceToNewBlock());
    }
  };
};

class hknpCollisionCacheWriter : public hkBlockStreamBase::Writer {};

class hknpCollisionCacheRange : public hkBlockStreamBase::Range {};

class hknpTriggerCollisionCache {
public:
  static void construct(const hknpWorld &, const hknpBody &, const hknpBody &,
                        hknpCollisionCacheWriter *);
};

class hknpCollisionDispatcher {
  unsigned m_keyframeCacheCreationMask;
  typedef void (*CacheConstructor)(const hknpWorld &, const hknpBody &,
                                   const hknpBody &,
                                   hknpCollisionCacheWriter *);
  CacheConstructor m_dispatchTable[5][5];

public:
  void dispatchBodyPairs(const hknpWorld *__restrict,
                         const hkBlockStreamBase::Range &,
                         hknpCollisionCacheWriter *,
                         hkArray<hknpCollisionCacheRange> *) const;
};

// src: PC_PDB_2019 0x14176a150
void hknpCollisionDispatcher::dispatchBodyPairs(
    const hknpWorld *__restrict world,
    const hkBlockStreamBase::Range &newPairsRange,
    hknpCollisionCacheWriter *cacheWriter,
    hkArray<hknpCollisionCacheRange> *cacheRangesOut) const {
  const hknpMaterial *materials = world->getMaterialLibrary()->m_entries;
  hkBlockStreamBase::Reader newPairsReader;
  newPairsReader.setToRange(&newPairsRange);
  if (cacheRangesOut)
    cacheRangesOut->reserveExactly(cacheRangesOut->getSize() +
                                   newPairsRange.m_numElements);
  for (const hknpBodyIdPair *__restrict pair =
           newPairsReader.m_currentByteLocation;
       pair; pair = newPairsReader.advance()) {
    const hknpBody *a = &world->getBody(pair->m_bodyA);
    const hknpBody *b = &world->getBody(pair->m_bodyB);
    if (materials[a->m_materialId].m_triggerType == 1 ||
        materials[b->m_materialId].m_triggerType == 1) {
      if (!((a->m_flags | b->m_flags) & 16))
        continue;
      hknpCollisionCacheRange *range = 0;
      if (cacheRangesOut) {
        range = cacheRangesOut->expandByUnchecked(1);
        range->setStartPoint(cacheWriter);
      }
      if (pair->m_bodyA < pair->m_bodyB)
        hknpTriggerCollisionCache::construct(*world, *a, *b, cacheWriter);
      else
        hknpTriggerCollisionCache::construct(*world, *b, *a, cacheWriter);
      if (range)
        range->setEndPoint(cacheWriter);
    } else {
      if ((a->m_flags & 5) && (b->m_flags & 5) &&
          !((a->m_flags | b->m_flags) & m_keyframeCacheCreationMask))
        continue;
      const int typeA = a->m_shape->m_dispatchType;
      const int typeB = b->m_shape->m_dispatchType;

      if (typeB < typeA || (typeB == typeA && pair->m_bodyB < pair->m_bodyA)) {
        const hknpBody *tmp = a;
        a = b;
        b = tmp;
      }
      hknpCollisionCacheRange *range = 0;
      if (cacheRangesOut) {
        range = cacheRangesOut->expandByUnchecked(1);
        range->setStartPoint(cacheWriter);
      }
      m_dispatchTable[typeA][typeB](*world, *a, *b, cacheWriter);
      if (range)
        range->setEndPoint(cacheWriter);
    }
  }
}
}   // namespace f4m_14176a150

// @f4 0x14176a470
// `anonymous namespace'::unregisteredCacheCreator   hknpcollisiondispatcher.cpp:26
namespace f4m_14176a480 {
void hkErrStream_ctor(void* buffer, void* message, int size);
void hkOstream_op_shift_left(void* message, const char* text);
int hkError_messageError(uint32_t id, void* message, const char* file, int line);
void hkErrStream_dtor(void* message);

extern const char DAT_142dc4770[];
extern const char DAT_142dc4798[];

void unregisteredCacheCreator_f()
{
    uint8_t message[0x20];
    uint8_t buffer[0x200];

    hkErrStream_ctor(message, buffer, 0x200);
    hkOstream_op_shift_left(message, DAT_142dc4770);

    if (hkError_messageError(0x30ff763a, buffer, DAT_142dc4798, 0x1b))
        __debugbreak();

    hkErrStream_dtor(message);
}
}   // namespace f4m_14176a480

// @f4 0x14176a4e0
// `anonymous namespace'::nullCacheCreator   hknpcollisiondispatcher.cpp:34
namespace f4m_14176a4f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void nullCacheCreator_f()
{
}
}   // namespace f4m_14176a4f0

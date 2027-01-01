#pragma once
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaseiterators.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyquality.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterialid.h"
#include "havok/source/physics/physics/hknptypes.h"

class hkAabb;
class hkThreadLocalBlockStreamAllocator;
class hknpCollisionCacheStream;
class hknpCollisionCacheWriter;
class hknpModifierSharedData;
class hknpSimulationThreadContext;
struct hknpBodyIdPair;
struct hknpCdBodyBase;
struct hknpCollisionCache;
struct hknpCollisionShapeKeyArrayCache;
namespace hkBlockStreamBase { class Stream; }

class hknpCollisionCacheStream : public hkBlockStream<hknpCollisionCache> {
};

class hknpCollisionCacheReader : public hkBlockStream<hknpCollisionCache>::Reader {
};

class hknpCollisionCacheConsumer : public hkBlockStream<hknpCollisionCache>::Consumer {
};

class hknpCollisionCacheModifier : public hkBlockStream<hknpCollisionCache>::Modifier {
};

class hknpCollisionCacheWriter : public hkBlockStream<hknpCollisionCache>::Writer {
};

struct hknpJacobianConsumer : public hkBlockStreamBase::RandomAccessConsumer {
    hknpJacobianConsumer(hkThreadLocalBlockStreamAllocator *, hkBlockStreamBase::Stream *);
};

struct hknpCollisionCache {
    typedef hkFlags<hknpBodyQuality::FlagsEnum, unsigned short> Flags;
    int getSizeInBytes() const;
    void destruct(const hknpSimulationThreadContext &, const hknpModifierSharedData &, hknpCollisionCacheStream *, hknpCollisionCacheStream *, hknpCdBodyBase *, hknpCdBodyBase *, hknpCollisionCacheDestructReason::Enum);
    void destructAndKillJacobian(const hknpSimulationThreadContext &, hknpCollisionCacheStream *, hknpCollisionCacheStream *, hknpBodyId, hknpBodyId, hknpCollisionCacheDestructReason::Enum);
    void moveChildCachesWithoutConsuming(const hknpSimulationThreadContext &, hknpCollisionCacheWriter *);
    void setShapeKey(unsigned int);
    unsigned int getShapeKey() const;
    const hknpBodyIdPair & getBodyIdPair() const;
    void checkDeterminism() const;
protected:
    void init(hknpCollisionCacheType::Enum, int);
    const unsigned int * shapeKeyPtr() const;
    unsigned int * shapeKeyPtr();
    const hknpBodyIdPair * bodyIdPairPtr() const;
public:
    hknpBodyId m_bodyA;  // 0x0
    hknpBodyId m_bodyB;  // 0x4
    hkEnum<hknpCollisionCacheType::Enum, unsigned char> m_type;  // 0x8
    unsigned char m_sizeDiv16;  // 0x9
    union {
        struct {
            unsigned char m_edgeWeldingInfo;
            unsigned char m_propertiesStartOffset;
        } m_gsk;
        struct {
            unsigned char m_state;
        } m_trigger;
        unsigned short m_data16;
    } m_scratch;
    unsigned short m_linearTim;  // 0xc
    hkFlags<hknpBodyQuality::FlagsEnum, unsigned short> m_qualityFlagsOrTriggerFlags;  // 0xe
};

struct hknpCompositeCollisionCache : public hknpCollisionCache {
    struct NmpBuffer {
        unsigned char m_buffer[32];  // 0x0
    };
    void destructCollisionCacheImpl(const hknpSimulationThreadContext &, const hknpModifierSharedData &, hknpCollisionCacheStream *, hknpCollisionCacheStream *, hknpCdBodyBase *, hknpCdBodyBase *, hknpCollisionCacheDestructReason::Enum);
    void resetCollisionCacheImpl();
    hkAabb * getQueryAabbNmp();
    void resetNmpState();
    unsigned int m_numHits;  // 0x10
    unsigned char m_nmpTimeToLive;  // 0x14
    unsigned char m_contactCacheAngularTim;  // 0x15
    unsigned short m_contactCacheLinearTim;  // 0x16
    unsigned char m_levelOfDetail;  // 0x18
    unsigned char m_padding6[7];  // 0x19
    hknpCollisionCacheRange m_childCacheRange;  // 0x20
    hknpCompositeCollisionCache::NmpBuffer m_nmpBuffer;  // 0x30
};

struct hknpSetShapeKeyACollisionCache : public hknpCollisionCache {
    struct NmpBuffer {
        float m_buffer[8];  // 0x0
    };
    void init(unsigned int);
    void hknpCacheRange();
    void getLeafShapeKeysImpl(unsigned int *, unsigned int *) const;
    unsigned int m_numHitsShapeKeyA;  // 0x10
    unsigned char m_nmpTimeToLive;  // 0x14
    unsigned char m_padding7[1];  // 0x15
    hknpMaterialId m_materialIdA;  // 0x16
    unsigned short m_contactCacheLinearTim;  // 0x18
    unsigned char m_contactCacheAngularTim;  // 0x1a
    unsigned char m_padding8[1];  // 0x1b
    unsigned int m_collisionFilterInfo;  // 0x1c
    unsigned __int64 m_userData;  // 0x20
    unsigned char m_padding10[8];  // 0x28
    hkAabb m_expandedAABB;  // 0x30
};

struct hknpCollisionShapeKeyArrayCache : public hknpCollisionCache {
    static hknpCollisionShapeKeyArrayCache * construct(const unsigned int *, int, hknpCollisionCacheWriter *);
    static int calcCacheSizeInBytes(int);
protected:
    static int maxPossibleCapacity();
    void init(int);
    hknpCollisionShapeKeyArrayCache();
public:
    int m_capacity;  // 0x10
    int m_numKeys;  // 0x14
    unsigned int m_firstKey;  // 0x18
};

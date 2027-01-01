#pragma once
#include "havok/physics/physics/collide/query/hknpqueryaabbnmputil.h"
#include "havok/common/base/container/blockstream/hkblockstream.h"
#include "havok/common/base/container/blockstream/hkblockstreambaseiterators.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/physics/physics/dynamics/body/hknpbodyquality.h"
#include "havok/physics/physics/dynamics/material/hknpmaterialid.h"
#include "havok/physics/physics/hknptypes.h"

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
    hknpJacobianConsumer(hkThreadLocalBlockStreamAllocator *allocator, hkBlockStreamBase::Stream *stream);
};

struct hknpCollisionCache {
    typedef hkFlags<hknpBodyQuality::FlagsEnum, unsigned short> Flags;
    int getSizeInBytes() const { return m_sizeDiv16 << 4; }
    void destruct(const hknpSimulationThreadContext &tl, const hknpModifierSharedData &sharedData, hknpCollisionCacheStream *childCdCacheStreamPpu, hknpCollisionCacheStream *childCdCacheStreamSpu, hknpCdBodyBase *cdBodyA, hknpCdBodyBase *cdBodyB, hknpCollisionCacheDestructReason::Enum reason);
    void destructAndKillJacobian(const hknpSimulationThreadContext &, hknpCollisionCacheStream *, hknpCollisionCacheStream *, hknpBodyId, hknpBodyId, hknpCollisionCacheDestructReason::Enum);
    void moveChildCachesWithoutConsuming(const hknpSimulationThreadContext &tl, hknpCollisionCacheWriter *childCdCacheWriter);
    void setShapeKey(unsigned int key) { *shapeKeyPtr() = key; }
    unsigned int getShapeKey() const { return *shapeKeyPtr(); }
    const hknpBodyIdPair &getBodyIdPair() const { return *bodyIdPairPtr(); }
    void checkDeterminism() const;
protected:
    void init(hknpCollisionCacheType::Enum type, int sizeInBytes);
    // A cache below another one has the key of its shape in place of the bodies.
    const unsigned int *shapeKeyPtr() const { return reinterpret_cast<const unsigned int *>(&m_bodyA); }
    unsigned int *shapeKeyPtr() { return reinterpret_cast<unsigned int *>(&m_bodyA); }
    const hknpBodyIdPair *bodyIdPairPtr() const { return reinterpret_cast<const hknpBodyIdPair *>(&m_bodyA); }
public:
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    hkEnum<hknpCollisionCacheType::Enum, unsigned char> m_type;
    unsigned char m_sizeDiv16;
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
    unsigned short m_linearTim;
    hkFlags<hknpBodyQuality::FlagsEnum, unsigned short> m_qualityFlagsOrTriggerFlags;
};

struct hknpCompositeCollisionCache : public hknpCollisionCache {
    struct NmpBuffer {
        unsigned char m_buffer[32];
    };
    void destructCollisionCacheImpl(const hknpSimulationThreadContext &, const hknpModifierSharedData &, hknpCollisionCacheStream *, hknpCollisionCacheStream *, hknpCdBodyBase *, hknpCdBodyBase *, hknpCollisionCacheDestructReason::Enum);
    void resetCollisionCacheImpl();
    hkAabb *getQueryAabbNmp() { return reinterpret_cast<hkAabb *>(&m_nmpBuffer); }
    void resetNmpState() {
        hknpQueryAabbNmpUtil::clearNmp(getQueryAabbNmp());
        m_nmpTimeToLive = 0;
        m_numHits = 0;
    }
    unsigned int m_numHits;
    unsigned char m_nmpTimeToLive;
    unsigned char m_contactCacheAngularTim;
    unsigned short m_contactCacheLinearTim;
    unsigned char m_levelOfDetail;
    unsigned char m_padding6[7];
    hknpCollisionCacheRange m_childCacheRange;
    NmpBuffer m_nmpBuffer;
};

struct hknpSetShapeKeyACollisionCache : public hknpCollisionCache {
    struct NmpBuffer {
        float m_buffer[8];
    };
    void init(unsigned int shapeKey);
    void hknpCacheRange();
    void getLeafShapeKeysImpl(unsigned int *shapeKeyA, unsigned int *shapeKeyB) const { *shapeKeyA = getShapeKey(); }
    unsigned int m_numHitsShapeKeyA;
    unsigned char m_nmpTimeToLive;
    unsigned char m_padding7[1];
    hknpMaterialId m_materialIdA;
    unsigned short m_contactCacheLinearTim;
    unsigned char m_contactCacheAngularTim;
    unsigned char m_padding8[1];
    unsigned int m_collisionFilterInfo;
    unsigned __int64 m_userData;
    unsigned char m_padding10[8];
    hkAabb m_expandedAABB;
};

struct hknpCollisionShapeKeyArrayCache : public hknpCollisionCache {
    static hknpCollisionShapeKeyArrayCache *construct(const unsigned int *, int, hknpCollisionCacheWriter *);
    static int calcCacheSizeInBytes(int numKeys);
protected:
    static int maxPossibleCapacity() { return 502; }
    void init(int sizeInBytes);
    hknpCollisionShapeKeyArrayCache();
public:
    int m_capacity;
    int m_numKeys;
    unsigned int m_firstKey;
};

#include "havok/physics/physics/collide/narrowphase/detector/hknpcollisioncache.inl"

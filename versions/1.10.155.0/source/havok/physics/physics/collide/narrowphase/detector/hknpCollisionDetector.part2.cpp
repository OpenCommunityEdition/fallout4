#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x14176baa0
// hknpCompositeCollisionDetector::moveAndConsumeChildCachesZeroJacobianPointers   hknpcollisiondetector.cpp:26
namespace f4m_14176bab0 {
extern "C" {
void hkBlockStreamBase_Consumer_setToRange(void*, void*, void*, void*, const void*);
void* hkBlockStreamBase_Writer_allocateAndAccessNewBlock(void*);
const void* hkBlockStreamBase_Consumer_freeAndAdvanceToNewBlock(void*);
void hkBlockStreamBase_Range_setEndPoint(void*, const void*);
}

struct StreamObj {
    uint64_t pad0;
    int32_t numElements;
};

struct WriterObj {
    StreamObj* stream;
    char* curBlock;
    int32_t curByteLocation;
    int32_t curElementCount;
};

struct ConsumerObj {
    void* stream;
    const char* curElem;
    uint32_t pad10;
    int32_t numRemaining;
    uint8_t pad18[0x18];
};

struct RangeObj {
    char* startBlock;
    uint16_t startByte;
    uint16_t startElem;
    int32_t numElements;
};

struct TaskObj {
    uint8_t pad0[0x15];
    uint8_t flag15;
    uint16_t val16;
    uint8_t pad18[8];
    RangeObj range;
};

struct WorldObj {
    uint8_t pad0[0x278];
    void* blockAlloc;
};

struct ElemHeader {
    uint64_t f0;
    uint8_t type8;
    uint8_t sizeIn16;
    uint8_t padA[0xe];
    uint16_t f18;
    uint8_t f1a;
    uint8_t pad1b[0xd];
    uint64_t f28;
    uint16_t f30;
};

extern "C" void hknpCompositeCollisionDetector_moveAndConsumeChildCachesZeroJacobianPointers(void* self, WorldObj* world, TaskObj* task, void* inStream, void* outStream, WriterObj* writer) {
    ConsumerObj consumer;
    hkBlockStreamBase_Consumer_setToRange(&consumer, world->blockAlloc, inStream, outStream, &task->range);

    RangeObj* r = &task->range;
    StreamObj* st = writer->stream;
    uint16_t startByte = (uint16_t)writer->curByteLocation;
    uint16_t startElem = (uint16_t)writer->curElementCount;
    int32_t negCount = -(st->numElements + writer->curElementCount);
    char* startBlock = writer->curBlock;
    r->startBlock = startBlock;
    r->startByte = startByte;
    r->startElem = startElem;
    r->numElements = negCount;

    const ElemHeader* elem = (const ElemHeader*)consumer.curElem;
    while (elem) {
        int32_t byteSize = (int32_t)elem->sizeIn16 << 4;
        ElemHeader* dst;
        if (writer->curByteLocation + byteSize <= 0xfe0) {
            dst = (ElemHeader*)(writer->curBlock + 0x20 + writer->curByteLocation);
        } else {
            dst = (ElemHeader*)hkBlockStreamBase_Writer_allocateAndAccessNewBlock(writer);
        }

        int32_t count = elem->sizeIn16;
        const __m128* src16 = (const __m128*)elem;
        __m128* dst16 = (__m128*)dst;
        do {
            *dst16++ = *src16++;
        } while (--count > 0);

        if (dst->type8 == 1 && dst->sizeIn16 > 2) {
            dst->f28 = 0;
            dst->f30 = 0;
        } else if (dst->type8 == 2) {
            dst->f1a = 0;
            dst->f18 = 0;
        }

        writer->curByteLocation += (int32_t)elem->sizeIn16 << 4;
        writer->curElementCount++;
        int32_t rem = consumer.numRemaining - 1;
        const char* nextElem = consumer.curElem + ((int32_t)elem->sizeIn16 << 4);
        consumer.numRemaining = rem;
        if (rem > 0) {
            consumer.curElem = nextElem;
            elem = (const ElemHeader*)nextElem;
        } else {
            elem = (const ElemHeader*)hkBlockStreamBase_Consumer_freeAndAdvanceToNewBlock(&consumer);
        }
    }

    hkBlockStreamBase_Range_setEndPoint(r, writer);
    task->val16 = 0;
    task->flag15 = 0;
}
}   // namespace f4m_14176bab0

// @f4 0x14176bc30
// hknpCompositeCollisionDetector::destructAndKillJacobian   hknpcollisiondetector.cpp:70
namespace f4m_14176bc40 {
// Havok types (not in shared headers, flagged Q5)

struct hknpCollisionCacheDestructReason {
    enum Enum {};
};

struct hknpCollisionCache {
    unsigned int m_bodyA;
    unsigned int m_bodyB;
    unsigned char m_type;
    unsigned char m_sizeDiv16;
    unsigned char m_scratch;
    unsigned short m_linearTim;
    unsigned short m_qualityFlagsOrTriggerFlags;
};

struct hknpCollisionCacheStream {};

struct hknpCdBodyBase {
    void *m_body;
    void *m_quality;
    void *m_motion;
    void *m_rootShape;
    void *m_material;
    unsigned int m_shapeKey;
    char pad_2c[4];
};

struct hknpModifierManager {};

struct hknpSimulationThreadContext {
    char pad_0[0x30];
    hknpModifierManager *m_modifierManager;
};

struct hknpModifierSharedData {};

struct hknpCollisionDetector {
    virtual ~hknpCollisionDetector() {}
    virtual void destructCollisionCache() {}
    virtual void collideWithChildren() = 0;
    virtual void destructAndKillJacobian(
        const hknpSimulationThreadContext *tl,
        const hknpModifierSharedData *sharedData,
        hknpCollisionCache *cacheToDestruct,
        hknpCollisionCacheStream *childCdCacheStream,
        hknpCollisionCacheStream *childCdCacheStreamPpu,
        hknpCdBodyBase *cdBodyA,
        hknpCdBodyBase *cdBodyB,
        hknpCollisionCacheDestructReason::Enum reason) = 0;
};

struct hknpCompositeCollisionDetector : hknpCollisionDetector {
    virtual void destructAndKillJacobian(
        const hknpSimulationThreadContext *tl,
        const hknpModifierSharedData *sharedData,
        hknpCollisionCache *cacheToDestruct,
        hknpCollisionCacheStream *childCdCacheStream,
        hknpCollisionCacheStream *childCdCacheStreamPpu,
        hknpCdBodyBase *cdBodyA,
        hknpCdBodyBase *cdBodyB,
        hknpCollisionCacheDestructReason::Enum reason);
};

struct hkBlockStreamBase {
    struct Range {
        const void *m_start;
        const void *m_end;
        unsigned int m_numElements;
        unsigned int m_elementSize;
    };
    struct Reader {
        void *pad_0;
        const void *m_currentByteLocation;
        char pad_10[4];
        int m_numElementsToReadInThisBlock;
    };
};

extern "C" void hkBlockStreamBase_Reader_setToRange(hkBlockStreamBase::Reader *reader, const hkBlockStreamBase::Range *range);
extern "C" const void *hkBlockStreamBase_Reader_advanceToNewBlock(hkBlockStreamBase::Reader *reader);

void hknpCompositeCollisionDetector::destructAndKillJacobian(  // src: PC_PDB_2019 0x14176bc40
    const hknpSimulationThreadContext *tl,
    const hknpModifierSharedData *sharedData,
    hknpCollisionCache *cacheToDestruct,
    hknpCollisionCacheStream *childCdCacheStream,
    hknpCollisionCacheStream *childCdCacheStreamPpu,
    hknpCdBodyBase *cdBodyA,
    hknpCdBodyBase *cdBodyB,
    hknpCollisionCacheDestructReason::Enum reason)
{
    hkBlockStreamBase::Reader childReader;
    hkBlockStreamBase_Reader_setToRange(&childReader, (const hkBlockStreamBase::Range *)&cacheToDestruct[2]);
    const void *m_currentByteLocation = childReader.m_currentByteLocation;
    while (m_currentByteLocation != nullptr) {
        unsigned char type = ((const unsigned char *)m_currentByteLocation)[8];
        if (type == 1) {
            cdBodyB->m_shapeKey = *(const unsigned int *)m_currentByteLocation;
        }
        else if (type == 2) {
            cdBodyA->m_shapeKey = *(const unsigned int *)m_currentByteLocation;
        }
        hknpCollisionDetector *detector = ((hknpCollisionDetector **)((const char *)tl->m_modifierManager + 0x5a8))[type];
        detector->destructAndKillJacobian(tl, sharedData, (hknpCollisionCache *)m_currentByteLocation,
            childCdCacheStream, childCdCacheStreamPpu, cdBodyA, cdBodyB, reason);
        int stride = 16 * ((const unsigned char *)m_currentByteLocation)[9];
        if (--childReader.m_numElementsToReadInThisBlock > 0) {
            m_currentByteLocation = (const char *)childReader.m_currentByteLocation + stride;
            childReader.m_currentByteLocation = m_currentByteLocation;
        }
        else {
            m_currentByteLocation = hkBlockStreamBase_Reader_advanceToNewBlock(&childReader);
        }
    }
}
}   // namespace f4m_14176bc40

// @f4 0x14176bd70
// hknpCompositeCollisionDetector::moveChildCachesWithoutConsuming   hknpcollisiondetector.cpp:91
namespace f4m_14176bd80 {
struct hknpSimulationThreadContext;
struct hknpCollisionCache;

struct __declspec(align(16)) CacheLine
{
    float x, y, z, w;
};

class hkBlockStreamBase
{
public:
    class Writer;

    class Range
    {
    public:
        uint64_t m_data;
        uint16_t m_startBlock;
        uint16_t m_endBlock;
        uint32_t m_bytesInLastBlock;

    public:
        void setEndPoint(Writer const* __restrict writer);
    };

    class Reader
    {
    public:
        uint8_t pad0[0x18];
        void setToRange(const Range* range);

    protected:
        const void* advanceToNewBlock();
        friend class hknpCompositeCollisionDetector;
    };

    class Writer
    {
    public:
        uint8_t pad0[0x10];

    protected:
        void* allocateAndAccessNewBlock();
        friend class hknpCompositeCollisionDetector;
    };
};

struct hknpCollisionCacheRange : public hkBlockStreamBase::Range
{
};

struct hknpCollisionCacheWriter
{
    void* m_curBlock;           // +0x00
    uint64_t m_startOfRange;    // +0x08
    int32_t m_blockOffset;      // +0x10
    uint32_t m_numEntries;      // +0x14
    uint8_t pad18[0x18];
};

struct hknpCompositeCollisionCache
{
    uint8_t pad0[0x20];
    hknpCollisionCacheRange m_childCacheRange;
    uint8_t pad30[0x10];
};

class hknpCollisionDetector
{
public:
    virtual ~hknpCollisionDetector();
};

class hknpCompositeCollisionDetector : public hknpCollisionDetector
{
public:
    virtual void moveChildCachesWithoutConsuming(hknpSimulationThreadContext const& tl, hknpCompositeCollisionCache* compositeCdCache, hknpCollisionCacheWriter* childCdCacheWriter);
};

// src: PC_PDB_2019 0x14176bd80
void hknpCompositeCollisionDetector::moveChildCachesWithoutConsuming(hknpSimulationThreadContext const& tl, hknpCompositeCollisionCache* compositeCdCache, hknpCollisionCacheWriter* childCdCacheWriter)
{
    hkBlockStreamBase::Reader childReader;
    childReader.setToRange(&compositeCdCache->m_childCacheRange);

    hknpCollisionCacheRange* range = &compositeCdCache->m_childCacheRange;
    int32_t blockSize = *(int32_t*)((uint8_t*)childCdCacheWriter->m_curBlock + 8);
    uint16_t startBlock = *(uint16_t*)&childCdCacheWriter->m_blockOffset;
    uint16_t endBlock = *(uint16_t*)&childCdCacheWriter->m_numEntries;
    uint64_t writerData = childCdCacheWriter->m_startOfRange;
    const uint8_t* cursor = *(const uint8_t**)((uint8_t*)&childReader + 8);
    blockSize += childCdCacheWriter->m_numEntries;

    *(uint64_t*)range = writerData;
    *(uint16_t*)((uint8_t*)range + 8) = startBlock;
    *(uint16_t*)((uint8_t*)range + 0xa) = endBlock;
    *(uint32_t*)((uint8_t*)range + 0xc) = (uint32_t)-blockSize;

    if (cursor)
    {
        do
        {
            uint32_t cacheSize = (uint32_t)cursor[9] << 4;
            int64_t offset = childCdCacheWriter->m_blockOffset;
            const uint8_t* nextCache = cursor + 9;

            uint8_t* destination;
            if ((int32_t)(offset + (int64_t)cacheSize) <= 0xfe0)
            {
                uint8_t* rangeStart = (uint8_t*)childCdCacheWriter->m_startOfRange;
                destination = rangeStart + offset + 0x20;
            }
            else
            {
                destination = (uint8_t*)((hkBlockStreamBase::Writer*)childCdCacheWriter)->allocateAndAccessNewBlock();
            }

            int count = (int32_t)cacheSize >> 4;
            __m128* src = (__m128*)cursor;
            __m128* dst = (__m128*)destination;
            do
            {
                *dst++ = *src++;
            } while (--count > 0);
            cursor = (const uint8_t*)src;

            int32_t remaining = *(int32_t*)((uint8_t*)&childReader + 0x14) - 1;
            childCdCacheWriter->m_blockOffset += cacheSize;
            ++childCdCacheWriter->m_numEntries;
            uint32_t advance = nextCache[0] << 4;
            *(int32_t*)((uint8_t*)&childReader + 0x14) = remaining;

            if (remaining > 0)
            {
                const uint8_t* advanced = *(const uint8_t**)((uint8_t*)&childReader + 8) + (int64_t)(int32_t)advance;
                *(const uint8_t**)((uint8_t*)&childReader + 8) = advanced;
                cursor = advanced;
            }
            else
            {
                cursor = (const uint8_t*)childReader.advanceToNewBlock();
            }
        } while (cursor);
    }

    ((hkBlockStreamBase::Range*)range)->setEndPoint((const hkBlockStreamBase::Writer*)childCdCacheWriter);
}
}   // namespace f4m_14176bd80

// @f4 0x14176bea0
// hknpCompositeCollisionDetector::destructCollisionCache   hknpcollisiondetector.cpp:109
namespace f4m_14176beb0 {
// src: PC_PDB_2019 0x14176beb0

class hkThreadLocalBlockStreamAllocator;

namespace hkBlockStreamBase {
class Stream;
class Range;

struct Consumer {
    uint64_t unk00;
    const uint8_t* cur;
    uint32_t unk10;
    int32_t numLeft;
    uint8_t unk18[0x18];

    void setToRange(hkThreadLocalBlockStreamAllocator* alloc, Stream* s1, Stream* s2, const Range* range);

    const uint8_t* advance(int32_t stride) {
        int32_t rem = --numLeft;
        const uint8_t* next = cur + stride;
        if (rem > 0) {
            cur = next;
            return next;
        }
        return (const uint8_t*)freeAndAdvanceToNewBlock();
    }

protected:
    const void* freeAndAdvanceToNewBlock();
};
} // namespace hkBlockStreamBase

struct Out_176b {
    uint8_t unk00[0x28];
    uint32_t f28;
};

struct Handler_176b {
    virtual void v0();
    virtual void v1();
    virtual void v2(void* ctx, void* arg2, const void* p, uint64_t z1, uint64_t z2, Out_176b* o1, Out_176b* o2, int arg8);
};

struct Table30_176b {
    uint8_t unk00[0x5a8];
    Handler_176b* handlers[16];
};

struct Context_176b {
    uint8_t unk00[0x30];
    Table30_176b* f30;
    uint8_t unk38[0x240];
    hkThreadLocalBlockStreamAllocator* alloc;
};

void target_14176beb0(void* unused, Context_176b* ctx, void* arg2, uint8_t* arg3,
                      hkBlockStreamBase::Stream* s1, hkBlockStreamBase::Stream* s2,
                      Out_176b* o1, Out_176b* o2, int arg8) {
    hkBlockStreamBase::Consumer c;
    c.setToRange(ctx->alloc, s1, s2, (const hkBlockStreamBase::Range*)(arg3 + 0x20));
    const uint8_t* p = c.cur;
    while (p != 0) {
        uint8_t kind = p[8];
        if (kind == 1) {
            o2->f28 = *(const uint32_t*)p;
        } else if (kind == 2) {
            o1->f28 = *(const uint32_t*)p;
        }
        ctx->f30->handlers[kind]->v2(ctx, arg2, p, 0, 0, o1, o2, arg8);
        p = c.advance(p[9] << 4);
    }
}
}   // namespace f4m_14176beb0

// @f4 0x14176bff0
// hknpShapeKeyArrayCacheCdDetector::destructCollisionCache   hknpcollisiondetector.cpp:129
namespace f4m_14176c000 {
// Minimal declarations needed for the target's signature. Only the target is defined.
class hknpSimulationThreadContext;
class hknpModifierSharedData;
struct hknpCollisionCache;
class hknpCollisionCacheStream;
struct hknpCdBodyBase;
struct hknpCollisionCacheDestructReason {
	enum Enum {
		INVALID = -1,
		REMOVED,
		DESTROYED,
		SHAPE_CHANGED,
		NUM_TYPES
	};
};

class hknpShapeKeyArrayCacheCdDetector {
public:
	virtual void destructCollisionCache(hknpSimulationThreadContext const& tl,
		hknpModifierSharedData const& sharedData,
		hknpCollisionCache* cacheToDestruct,
		hknpCollisionCacheStream* childCdCacheStream,
		hknpCollisionCacheStream* childCdCacheStreamPpu,
		hknpCdBodyBase* __restrict cdBodyA,
		hknpCdBodyBase* __restrict cdBodyB,
		hknpCollisionCacheDestructReason::Enum reason);
};

// src: PC_PDB_2019 0x14176c000
void hknpShapeKeyArrayCacheCdDetector::destructCollisionCache(
	hknpSimulationThreadContext const& tl,
	hknpModifierSharedData const& sharedData,
	hknpCollisionCache* cacheToDestruct,
	hknpCollisionCacheStream* childCdCacheStream,
	hknpCollisionCacheStream* childCdCacheStreamPpu,
	hknpCdBodyBase* __restrict cdBodyA,
	hknpCdBodyBase* __restrict cdBodyB,
	hknpCollisionCacheDestructReason::Enum reason)
{
}
}   // namespace f4m_14176c000

// @f4 0x14176c000
// hknpCollisionCacheUtils::getLeafShapeKeys   hknpcollisioncacheutils.h:48
namespace f4m_14176c010 {
void hknpCollisionCacheUtils_getLeafShapeKeys(uint32_t *argument1,uint32_t *argument2,uint32_t *argument3)
{
  if (*(char *)(argument1 + 2) == '\x01') {
    *argument3 = *argument1;
    return;
  }
  if (*(char *)(argument1 + 2) == '\x02') {
    *argument2 = *argument1;
  }
  return;
}
}   // namespace f4m_14176c010

// @f4 0x14176c020
// hkBlockStream<hknpCollisionCache>::Consumer::Consumer
namespace f4m_14176c030 {
// src: PC_PDB_2019 0x14176c030  hknpCollisionCacheConsumer::hknpCollisionCacheConsumer()
struct hkBlockStream_Consumer_ctor
{
    hkBlockStream_Consumer_ctor();
};

hkBlockStream_Consumer_ctor::hkBlockStream_Consumer_ctor()
{
}
}   // namespace f4m_14176c030

// @f4 0x14176c040
// hknpCollisionCacheConsumer::hknpCollisionCacheConsumer
namespace f4m_14176c050 {
// src: PC_PDB_2019 0x14176c050  hknpCollisionCacheConsumer::hknpCollisionCacheConsumer()
struct hknpCollisionCacheConsumer_ctor
{
    hknpCollisionCacheConsumer_ctor();
};

hknpCollisionCacheConsumer_ctor::hknpCollisionCacheConsumer_ctor()
{
}
}   // namespace f4m_14176c050

// @f4 0x14176c050
// hkBlockStream<hknpCollisionCache>::Consumer::~Consumer
namespace f4m_14176c060 {
// src: PC_PDB_2019 0x14176c060
// Trivial destructor of the 48-byte collision cache consumer; the class name
// is bound to a different address, so this keeps the address name.
void hkBlockStream_Consumer_dtor()
{
}
}   // namespace f4m_14176c060

// @f4 0x14176c070
// hknpCollisionCacheConsumer::~hknpCollisionCacheConsumer
namespace f4m_14176c080 {
// src: PC_PDB_2019 (hknpCollisionCacheConsumer), 48 bytes
class hknpCollisionCacheConsumer {
public:
    ~hknpCollisionCacheConsumer();
};

// Nothing owned by the base consumer.
// src: PC_PDB_2019 0x14176c080
hknpCollisionCacheConsumer::~hknpCollisionCacheConsumer()
{
}
}   // namespace f4m_14176c080

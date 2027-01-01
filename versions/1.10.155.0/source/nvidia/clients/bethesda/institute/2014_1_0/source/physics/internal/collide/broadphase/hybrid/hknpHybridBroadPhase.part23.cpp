#include "f4_common.h"
#include <cstdint>
#include <Windows.h>
#include <intrin.h>

// @f4 0x14178afc0
// hknpHybridBroadPhase::markBodiesDirty   hknphybridbroadphase.cpp:586
namespace f4m_14178afd0 {
struct hknpBodyId
{
    uint32_t m_value;
};

struct DirtyBodyBits
{
    uint32_t* m_words;
    int m_wordCount;
    int m_capacityAndFlags;
    int m_bitCount;

    void set(int index)
    {
        uint32_t& word = m_words[index >> 5];
        word |= 1u << (index & 31);
    }
};

extern void hkBitFieldBase_setSizeAndFill(DirtyBodyBits*, int, int, int);

// src: PC_PDB_2019
class hknpHybridBroadPhase
{
public:
    virtual void markBodiesDirty(hknpBodyId* ids, int numIds);

private:
    unsigned char m_broadPhaseState[0x70];
    DirtyBodyBits m_dirtyBodies;
    uint32_t m_minDirtyBody;
    uint32_t m_maxDirtyBody;
};

void hknpHybridBroadPhase::markBodiesDirty(hknpBodyId* ids, int numIds)
{
    for (int64_t index = 0; index < numIds; ++index)
    {
        if (ids[index].m_value >= static_cast<uint32_t>(m_dirtyBodies.m_bitCount))
            hkBitFieldBase_setSizeAndFill(&m_dirtyBodies, 0, (ids[index].m_value + 32) & ~31u, 0);

        m_dirtyBodies.set(ids[index].m_value);
        m_minDirtyBody = m_minDirtyBody < ids[index].m_value ? m_minDirtyBody : ids[index].m_value;
        m_maxDirtyBody = m_maxDirtyBody > ids[index].m_value ? m_maxDirtyBody : ids[index].m_value;
    }
}
}   // namespace f4m_14178afd0

// @f4 0x1417999d0
// `anonymous namespace'::ClosestPointVisitor::~ClosestPointVisitor
namespace f4m_1417999e0 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

namespace {
class ClosestPointVisitor {
public:
    ~ClosestPointVisitor();

private:
    uint8_t pad00[0x230];
    hkReferencedObject* first;
    hkReferencedObject* second;
    int32_t flag;
};
}

// src: PC_PDB_2019 0x1417999e0
ClosestPointVisitor::~ClosestPointVisitor()
{
    if (flag == 0) {
        first->removeReference();
        second->removeReference();
    }
}
}   // namespace f4m_1417999e0

// @f4 0x141799a80
// `anonymous namespace'::PointQueryVisitor::~PointQueryVisitor
namespace f4m_141799a90 {
// src: PC_PDB_2019 0x141799a90

struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void v08();
    virtual void v10();
    virtual void deleteThis();

    union {
        volatile long m_memSizeAndRefCount;
        struct {
            uint16_t m_refCount;
            uint16_t m_memSize;
        };
    };

    void removeReference() {
        if (m_memSize != 0) {
            long before;
            long after;
            do {
                before = m_memSizeAndRefCount;
                after = (before & ~0xffff) | ((before - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, after, before) != before);
            if (static_cast<uint16_t>(after) == 0) {
                deleteThis();
            }
        }
    }
};

class PointQueryVisitor {
public:
    uint8_t pad00[0x200];
    hkReferencedObject* m_shapeA;
    hkReferencedObject* m_shapeB;
    uint32_t m_skipRelease;

    void PointQueryVisitor_dtor();
};

void PointQueryVisitor::PointQueryVisitor_dtor() {
    if (m_skipRelease == 0) {
        m_shapeA->removeReference();
        m_shapeB->removeReference();
    }
}
}   // namespace f4m_141799a90

// @f4 0x141799b30
// `anonymous namespace'::RayCastVisitor::~RayCastVisitor
namespace f4m_141799b40 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

class RayCastVisitor {
public:
    ~RayCastVisitor();

    uint8_t pad00[0x140];
    hkReferencedObject* first;
    hkReferencedObject* second;
    int32_t flag;
};

// src: PC_PDB_2019 0x141799b40
RayCastVisitor::~RayCastVisitor()
{
    if (flag == 0) {
        first->removeReference();
        second->removeReference();
    }
}
}   // namespace f4m_141799b40

// @f4 0x141799be0
// `anonymous namespace'::ShapeCastVisitor::~ShapeCastVisitor
namespace f4m_141799bf0 {
// src: PC_PDB_2019 0x141799bf0

typedef unsigned int hkUint32;

// Every Havok reference counted object keeps its memory size in the high half of one
// 32-bit word and its reference count in the low half.
class hkReferencedObject
{
public:
    hkReferencedObject() : m_memSizeAndRefCount(0xFFFF0001) {}
    virtual ~hkReferencedObject() {}

    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;

    void removeReference() const;

protected:
    virtual void deleteThisReferencedObject() const;

private:
    mutable hkUint32 m_memSizeAndRefCount;
};

__forceinline void hkReferencedObject::removeReference() const
{
    if (((m_memSizeAndRefCount >> 16) & 0xFFFF) == 0)
    {
        return;
    }

    hkUint32 oldValue;
    hkUint32 newValue;
    do
    {
        oldValue = m_memSizeAndRefCount;
        newValue = (oldValue & 0xFFFF0000) | (((oldValue & 0xFFFF) - 1) & 0xFFFF);
    } while ((hkUint32)_InterlockedCompareExchange((long*)&m_memSizeAndRefCount, (long)newValue, (long)oldValue) != oldValue);

    if ((newValue & 0xFFFF) == 0)
    {
        deleteThisReferencedObject();
    }
}

namespace
{
    class ShapeCastVisitor
    {
    public:
        ~ShapeCastVisitor();

    private:
        unsigned char m_unknown[0x230];     // 0x000
        hkReferencedObject* m_shapeA;       // 0x230
        hkReferencedObject* m_shapeB;       // 0x238
        unsigned int m_released;            // 0x240
    };
}

namespace
{
    ShapeCastVisitor::~ShapeCastVisitor()
    {
        if (m_released == 0)
        {
            m_shapeA->removeReference();
            m_shapeB->removeReference();
        }
    }
}
}   // namespace f4m_141799bf0

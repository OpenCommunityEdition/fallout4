#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>

// @f4 0x141761700
// hknpConstraintManager::Iterator::Iterator   hknpconstraintmanager.cpp:19
namespace f4m_141761710 {
typedef uint32_t hkUint32;

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    bool isValid() const { return m_value != INVALID_VALUE; }
    TYPE value() const { return m_value; }

    TYPE m_value;
};

struct hknpConstraintIdDiscriminant;
struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;
typedef hkHandle<hkUint32, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;

class hkBool
{
public:
    char m_bool;
};

class hknpWorld;

class hknpConstraint
{
public:
    hknpBodyId m_bodyIdA;
    hknpBodyId m_bodyIdB;
    void* m_data;
    hknpConstraintId m_id;
    hkUint32 m_flags;
    hkUint32 m_type;
    hkUint32 m_runtimeSize;
    void* m_runtime;
    void* m_immediateId;
    void* m_userData;
};

class hknpConstraintManager
{
public:
    class Iterator
    {
    public:
        Iterator(const hknpConstraintManager& manager);

        bool isValid() const { return m_constraints[m_index].m_bodyIdA.isValid(); }

        void next()
        {
            for (m_index++; m_index < m_numConstraints; m_index++)
            {
                if (isValid())
                    return;
            }
            m_index = 0x7fffffff;
        }

        const hknpConstraint* m_constraints;
        const hkUint32 m_numConstraints;
        hkUint32 m_index;
    };

    hknpWorld* m_world;
    hknpConstraint* m_constraintBuffer;
    hkUint32 m_capacity;
    hkBool m_constraintBufferIsUserOwned;
    hknpConstraintId m_firstDestroyedConstraintId;
    hknpConstraintId m_firstFreeConstraintId;
    hkUint32 m_numAllocatedConstraints;
    hkUint32 m_numDestroyedConstraints;
    hknpConstraintId m_peakConstraintId;
};

// Starts at the first constraint in use (or at the invalid index when there is none).
// src: PC_PDB_2019 0x141761710
hknpConstraintManager::Iterator::Iterator(const hknpConstraintManager& manager)
    : m_constraints(manager.m_constraintBuffer),
      m_numConstraints(manager.m_peakConstraintId.isValid() ? manager.m_peakConstraintId.value() + 1 : 0)
{
    m_index = 0x7fffffff;
    if (manager.m_numAllocatedConstraints > 0)
    {
        m_index = 0;
        if (!isValid())
            next();
    }
}
}   // namespace f4m_141761710

// @f4 0x141761780
// hknpConstraintManager::hknpConstraintManager   hknpconstraintmanager.cpp:42
namespace f4m_141761790 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    uint8_t pad14[0x4];
    __int64 m18; // +0x18
    void* m20; // +0x20
    int m28; // +0x28
};

void hknpConstraintManager_relocateConstraintBuffer(Object*, void*);

Object* hknpConstraintManager_ctor(Object* apArg1, void* apArg2)
{
    __int64 tmp;
    apArg1->m0 = apArg2;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    (&apArg1->m18)[0] = 0x7fffffff;
    apArg1->m20 = 0;
    (&apArg1->m28)[0] = 0x7fffffff;
    hknpConstraintManager_relocateConstraintBuffer(apArg1, &tmp);
    return apArg1;
}
}   // namespace f4m_141761790

// @f4 0x1417617d0
// hknpConstraintManager::~hknpConstraintManager   hknpconstraintmanager.cpp:52
namespace f4m_1417617e0 {
struct hknpWorld;
struct hknpConstraintIdDiscriminant;

typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;

struct hknpConstraint
{
    hknpConstraintId m_id;
    uint32_t m_pad04;
    uint64_t m_pad08;
    uint64_t m_pad10;
    uint64_t m_pad18;
    uint64_t m_pad20;
    uint64_t m_pad28;
    uint64_t m_pad30;
};

extern void hknpConstraint_scalar_deleting_destructor(hknpConstraint* constraint, unsigned int flags);

class hknpConstraintManager
{
public:
    struct Iterator
    {
        hknpConstraint* m_constraints;
        unsigned int m_capacity;
        hknpConstraintId m_currentId;

        Iterator(const hknpConstraintManager& mgr);
    };

    ~hknpConstraintManager();

    hknpWorld* m_world;
    hknpConstraint* m_constraintBuffer;
    unsigned int m_capacity;
    hkBool m_constraintBufferIsUserOwned;
    hknpConstraintId m_firstDestroyedConstraintId;
    hknpConstraintId m_firstFreeConstraintId;
    unsigned int m_numAllocatedConstraints;
    unsigned int m_numDestroyedConstraints;
    hknpConstraintId m_peakConstraintId;
};

// src: PC_PDB_2019 0x1417617e0
hknpConstraintManager::~hknpConstraintManager()
{
    Iterator it(*this);
    hknpConstraintId id = it.m_currentId;
    if (id.isValid())
    {
        hknpConstraint* constraints = it.m_constraints;
        unsigned int capacity = it.m_capacity;
        while (id.isValid())
        {
            hknpConstraint_scalar_deleting_destructor(&m_constraintBuffer[id.value()], 0);
            unsigned int next = id.value() + 1;
            id = hknpConstraintId(next);
            if (next < capacity)
            {
                unsigned int nextId;
                do
                {
                    if (constraints[id.value()].m_id.isValid())
                    {
                        goto next_iter;
                    }
                    nextId = id.value() + 1;
                    id = hknpConstraintId(nextId);
                } while (nextId < capacity);
            }
            id = hknpConstraintId::invalid();
        next_iter:;
        }
    }
    if (!m_constraintBufferIsUserOwned)
    {
        hknpConstraint* buffer = m_constraintBuffer;
        hkMemoryRouter::alignedFree(hkMemoryRouter::getInstance().heap(), buffer);
        m_constraintBuffer = 0;
        m_capacity = 0;
    }
}
}   // namespace f4m_1417617e0

// @f4 0x1417618a0
// hknpConstraintManager::relocateConstraintBuffer   hknpconstraintmanager.cpp:73
namespace f4m_1417618b0 {
class hknpWorld;
struct hknpConstraintIdDiscriminant;
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;
class hknpConstraintManager;

struct hknpBodyIdDiscriminant;
struct hknpBodyId : public hkHandle<unsigned int, 0x7fffffff, hknpBodyIdDiscriminant>
{
    typedef hkHandle<unsigned int, 0x7fffffff, hknpBodyIdDiscriminant> Base;
    hknpBodyId() {}
    explicit hknpBodyId(unsigned int id) : Base(id) {}
};

class hkpConstraintData;
struct hkpConstraintAtom;
struct hkpConstraintRuntime;
struct hknpImmediateConstraintIdDiscriminant;
typedef hkHandle<unsigned short, 65535, hknpImmediateConstraintIdDiscriminant> hknpImmediateConstraintId;

// Free slots mark m_bodyIdA invalid and chain through m_bodyIdB.
class hknpConstraint
{
public:
    enum FlagsEnum : int;
    enum ConstraintType : int;
    hknpBodyId m_bodyIdA;       // 00
    hknpBodyId m_bodyIdB;       // 04
    hkRefPtr<hkpConstraintData> m_data;                 // 08
    hknpConstraintId m_id;            // 10
    hknpImmediateConstraintId m_immediateId; // 14
    hkFlags<FlagsEnum, unsigned char> m_flags;        // 16
    hkEnum<ConstraintType, unsigned char> m_type;         // 17
    const hkpConstraintAtom* m_atoms;          // 18
    unsigned short m_sizeOfAtoms;       // 20
    unsigned short m_sizeOfSchemas;     // 22
    unsigned char m_numSolverResults;   // 24
    unsigned char m_numSolverElemTemps; // 25
    unsigned short m_runtimeSize;       // 26
    hkpConstraintRuntime* m_runtime;              // 28
    unsigned __int64 m_userData;  // 30
};

static_assert(sizeof(hknpConstraint) == 56, "PDB constraint layout");

template <class T0, class T1>
class hkSignal2
{
public:
    void fire(T0 p0, T1 p1);
    hkUlong m_slots;
};

class hknpWorld
{
public:
    char m_unk0000[0x548]; // src: reasoned (layout before the signal not known)
    hkSignal2<hknpWorld*, hknpConstraintManager*> m_constraintBufferRelocatedSignal; // src: reasoned
};


class hknpConstraintManager
{
public:
    enum { INVALID_ID = 0x7fffffff };

    // src: reasoned (iterates the allocated constraints)
    class Iterator
    {
    public:
        Iterator(const hknpConstraintManager& manager);
        Iterator(const Iterator& other) : m_buffer(other.m_buffer), m_capacity(other.m_capacity), m_id(other.m_id) {}
        bool isValid() const { return m_id.isValid(); }
        hknpConstraintId getConstraintId() const { return m_id; }
        hknpConstraintId advanceId()
        {
            hknpConstraintId nextId(m_id.value() + 1);
            m_id = nextId;
            return nextId;
        }

        void next()
        {
            for (hknpConstraintId nextId = advanceId(); nextId.value() < m_capacity.val(); nextId = advanceId())
            {
                if (m_buffer.val()[m_id.value()].m_bodyIdA.isValid())
                    return;
            }
            m_id = hknpConstraintId::invalid();
        }

        hkPadSpu<const hknpConstraint*> m_buffer; // 00
        hkPadSpu<unsigned int> m_capacity;        // 08
        hknpConstraintId m_id;          // 0C
    };

    Iterator getConstraintIterator() const { return Iterator(*this); } // src: reasoned

    int freeDestroyedConstraintIds();
    void rebuildFreeList();
    hkBool relocateConstraintBuffer(hknpConstraint* buffer, unsigned int capacity);

    hknpWorld* m_world;                          // 00
    hknpConstraint* m_constraintBuffer;          // 08
    unsigned int m_capacity;                     // 10
    hkBool m_constraintBufferIsUserOwned;        // 14
    hknpConstraintId m_firstDestroyedConstraintId;   // 18
    hknpConstraintId m_firstFreeConstraintId;        // 1C
    unsigned int m_numAllocatedConstraints;      // 20
    unsigned int m_numDestroyedConstraints;      // 24
    hknpConstraintId m_peakConstraintId;         // 28
};

// src: PC_PDB_2019 0x1417618b0
hkBool hknpConstraintManager::relocateConstraintBuffer(hknpConstraint* buffer, unsigned int capacity)
{
    freeDestroyedConstraintIds();
    const unsigned int oldCapacity = m_capacity;

    // Every allocated constraint id must fit into the new buffer.
    Iterator first(*this);
    for (Iterator it = first; it.isValid(); it.next())
    {
        if (it.getConstraintId().value() >= capacity)
            return false;
    }

    if (capacity < oldCapacity)
        rebuildFreeList();

    hknpConstraint* oldBuffer = m_constraintBuffer;
    hknpConstraint* const userBuffer = buffer;
    if (!buffer)
    {
        buffer = static_cast<hknpConstraint*>(
            hkMemoryRouter::alignedAlloc(hkMemoryRouter::getInstance().heap(), capacity * sizeof(hknpConstraint), 128));
    }

    if (oldBuffer)
    {
        const unsigned int numToCopy = oldCapacity < capacity ? oldCapacity : capacity;
        if (!m_constraintBufferIsUserOwned)
        {
            hkString::memCpy(buffer, oldBuffer, numToCopy * sizeof(hknpConstraint));
            hkMemoryRouter::alignedFree(hkMemoryRouter::getInstance().heap(), oldBuffer);
        }
        else if (buffer != oldBuffer)
        {
            hkString::memMove(buffer, oldBuffer, numToCopy * sizeof(hknpConstraint));
        }
    }

    m_constraintBuffer = buffer;
    m_capacity = capacity;
    m_constraintBufferIsUserOwned = userBuffer != 0;

    if (capacity > oldCapacity)
    {
        hkString::memSet(buffer + oldCapacity, 0, (capacity - oldCapacity) * sizeof(hknpConstraint));

        // Chain the new slots into a free list.
        for (unsigned int i = oldCapacity; i < capacity; i++)
        {
            m_constraintBuffer[i].m_bodyIdA = hknpBodyId(INVALID_ID);
            m_constraintBuffer[i].m_bodyIdB = hknpBodyId(i + 1);
        }
        m_constraintBuffer[capacity - 1].m_bodyIdB = hknpBodyId(INVALID_ID);

        // Append it to the existing free list.
        if (oldCapacity)
        {
            if (!m_firstFreeConstraintId.isValid())
            {
                m_firstFreeConstraintId = hknpConstraintId(oldCapacity);
            }
            else
            {
                hknpConstraint* last = &m_constraintBuffer[m_firstFreeConstraintId.value()];
                for (unsigned int next = last->m_bodyIdB.value(); next != INVALID_ID; next = last->m_bodyIdB.value())
                    last = &m_constraintBuffer[next];
                last->m_bodyIdB = hknpBodyId(oldCapacity);
            }
        }
    }
    else if (capacity < oldCapacity)
    {
        // Cut free list links that point past the new end.
        hknpConstraintId id(m_firstFreeConstraintId);
        if (id.value() >= capacity)
        {
            m_firstFreeConstraintId = hknpConstraintId::invalid();
        }
        else
        {
            while (id.value())
            {
                hknpConstraint* c = &m_constraintBuffer[id.value()];
                if (c->m_bodyIdB.value() >= capacity)
                    c->m_bodyIdB = hknpBodyId(INVALID_ID);
                id = hknpConstraintId(c->m_bodyIdB.value());
            }
        }

        m_peakConstraintId = hkMath::min2(m_peakConstraintId, hknpConstraintId(capacity - 1));
    }

    if (m_world)
        m_world->m_constraintBufferRelocatedSignal.fire(m_world, this);

    return true;
}
}   // namespace f4m_1417618b0

// @f4 0x141761c00
// hknpConstraintManager::freeDestroyedConstraintIds   hknpconstraintmanager.cpp:236
namespace f4m_141761c10 {
struct Node_141761c10 {
    uint32_t unk00;
    uint32_t next;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
};

struct List_141761c10 {
    uint32_t unk00;
    uint32_t unk04;
    Node_141761c10* nodes;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t head;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t count;
};

uint32_t hknpConstraintManager_freeDestroyedConstraintIds(List_141761c10* list)
{
    uint32_t result = list->count;
    uint32_t head = list->head;

    if (head != 0x7FFFFFFF) {
        Node_141761c10* nodes = list->nodes;
        Node_141761c10* node = &nodes[head];
        uint32_t next = node->next;
        while (next != 0x7FFFFFFF) {
            node = &nodes[next];
            next = node->next;
        }
        node->next = list->unk1c;
        (&list->unk1c)[0] = list->head;
        list->head = 0x7FFFFFFF;
        list->count = 0;
    }

    return result;
}
}   // namespace f4m_141761c10

// @f4 0x141761c70
// hknpConstraintManager::rebuildFreeList   hknpconstraintmanager.cpp:277
namespace f4m_141761c80 {
// src: PC_PDB_2019 0x141761c80
static const unsigned int INVALID_ID = 0x7fffffff;
struct hknpConstraint { unsigned int m_id; unsigned int m_nextFreeId; char m_pad[0x30]; };
struct hknpConstraintManager {
    void* m_world; hknpConstraint* m_constraintBuffer; unsigned int m_capacity;
    unsigned int m_constraintBufferIsUserOwned; unsigned int m_firstDestroyedConstraintId;
    unsigned int m_firstFreeConstraintId; unsigned int m_numAllocatedConstraints;
    unsigned int m_numDestroyedConstraints; unsigned int m_peakConstraintId; char m_pad[4];
    void rebuildFreeList();
};
struct Ctx { hknpConstraintManager* p; };
void hknpConstraintManager::rebuildFreeList()
{
    unsigned int lastFree = 0;
    m_firstFreeConstraintId = INVALID_ID;
    m_peakConstraintId = INVALID_ID;
    Ctx ctx = { this };
    hknpConstraintManager* self = ctx.p;
    for (unsigned int i = lastFree; i < self->m_capacity; ++i)
    {
        hknpConstraint& c = self->m_constraintBuffer[i];
        if (c.m_id != INVALID_ID) { self->m_peakConstraintId = i; }
        else {
            if (self->m_firstFreeConstraintId != INVALID_ID) { self->m_constraintBuffer[lastFree].m_nextFreeId = i; }
            else { self->m_firstFreeConstraintId = i; }
            lastFree = i;
        }
    }
    if (lastFree != 0) { self->m_constraintBuffer[lastFree].m_nextFreeId = INVALID_ID; }
}
}   // namespace f4m_141761c80

// @f4 0x141761cf0
// hknpConstraintManager::checkConsistency   hknpconstraintmanager.cpp:311
namespace f4m_141761d00 {
class hknpConstraintManager
{
public:
    void checkConsistency() const;
};

// src: PC_PDB_2019 0x141761d00
void hknpConstraintManager::checkConsistency() const
{
}
}   // namespace f4m_141761d00

// @f4 0x141761d00
// hkMath::min2<unsigned int,unsigned int>   hkssemathfuncs.inl:856
namespace f4m_141761d10 {
int hkMath_min2(int apArg1, int apArg2)
{
    return ((unsigned int)apArg1 < (unsigned int)apArg2 ? apArg1 : apArg2);
}
}   // namespace f4m_141761d10

// @f4 0x141761d10
// hkMath::min2<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant>,unsigned int>   hkssemathfuncs.inl:856
namespace f4m_141761d20 {
struct hknpConstraintIdDiscriminant {};

template <typename TYPE, unsigned int INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    TYPE m_value;

    hkHandle() : m_value(INVALID_VALUE) {}
    explicit hkHandle(TYPE value) : m_value(value) {}

    bool operator<(TYPE other) const { return m_value < other; }
};

namespace hkMath {

template <typename T, typename U>
T max2(T x, U y);

// src: PC_PDB_2019 0x141761d20
template <>
hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>
max2<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>, unsigned int>(
    hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> x,
    unsigned int y) {
    return (x < y) ? x : hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>(y);
}

} // namespace hkMath
}   // namespace f4m_141761d20

// @f4 0x141761d40
// hkMath::max2<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant>,unsigned int>   hkssemathfuncs.inl:823
namespace f4m_141761d50 {
struct Handle {
    uint32_t value;
    Handle(uint32_t v) : value(v) {}
};

Handle hkMath_max2(Handle x, uint32_t y)
{
    return x.value > y ? x : Handle(y);
}
}   // namespace f4m_141761d50

// @f4 0x141761d60
// hkAlignedAllocate<hknpConstraint>   hkmemoryrouter.h:304
namespace f4m_141761d70 {
extern DWORD hkMemoryRouter_s_memoryRouter;

void hkMemoryRouter_alignedAlloc(void* threadData, int offset, int index);

void hkAlignedAllocate_f(int index, int tableIndex)
{
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* threadData = *(void**)((char*)tls + 0x58);
    int offset = tableIndex * 0x38;
    return hkMemoryRouter_alignedAlloc(threadData, offset, index);
}
}   // namespace f4m_141761d70

// @f4 0x141761da0
// hkAlignedDeallocate<hknpConstraint>   hkmemoryrouter.h:312
namespace f4m_141761db0 {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkMemoryRouter_alignedFree(uint64_t, uint64_t);

void hkAlignedDeallocate_f(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  hkMemoryRouter_alignedFree((uint64_t)(*(uint64_t *)(value1 + 0x58)), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141761db0

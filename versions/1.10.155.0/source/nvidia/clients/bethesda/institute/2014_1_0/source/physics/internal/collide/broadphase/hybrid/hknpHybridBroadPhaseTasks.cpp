#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <type_traits>
#include "havok_base.h"
#include <cstdint>

// @f4 0x14191aa80
// hknpHybridBroadPhaseTaskContext::hknpHybridBroadPhaseTaskContext   hknphybridbroadphasetasks.cpp:217
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_14191aa90 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);

    // Takes a buffer for at least reqNumInOut elements and gives back how many fit.  src: modding community
    // (Havok headers)
    template <class T>
    HK_FORCE_INLINE T* _bufAlloc(int& reqNumInOut)
    {
        int n = reqNumInOut * (int)sizeof(T);
        T* p = static_cast<T*>(bufAlloc(n));
        reqNumInOut = n / (int)sizeof(T);
        return p;
    }
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    // src: PC_PDB_2019 (bound name)
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
// Havok's stack-like allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator : public hkMemoryAllocator {
protected:
    // src: PC_PDB_2019 (bound name)
    void* allocateFromNewSlab(int nbytes);
    // src: PC_PDB_2019 (bound name)
    void slowBlockFree(void* p, int nbytes);
public:

    // Takes the next block of the current slab when it fits.  src: modding community (Havok headers)
    HK_FORCE_INLINE void* fastBlockAlloc(int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        void* ret = m_cur;
        void* nextPtr = static_cast<char*>(ret) + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
    // Gives back the top block of the current slab by moving the top back.  src: modding community (Havok headers)
    HK_FORCE_INLINE void fastBlockFree(void* p, int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            slowBlockFree(p, numBytes);
        }
    }

    void* m_impl;               // +08
    int m_slabSize;             // +10
    void* m_cur;                // +18
    void* m_end;                // +20
    void* m_firstNonLifoEnd;    // +28
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkMemoryAllocator& heap() { return *m_heap; }
    hkLifoAllocator m_stack;    // +00
    // The temp and solver allocators before the heap.  src: reasoned
    unsigned char pad30[0x28];
    hkMemoryAllocator* m_heap;  // +58
};
// Stack blocks for n elements, in 128-byte steps.  src: modding community (Havok headers)
template <class T>
HK_FORCE_INLINE T* hkAllocateStack(int n)
{
    return static_cast<T*>(hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * (int)sizeof(T) + 127) & ~127));
}
template <class T>
HK_FORCE_INLINE void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}

// The root of Havok's classes with virtual functions.  src: modding community (Buffout 4 PDB)
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject : public hkBaseObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject() {}
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject() const;

    // A new object holds one reference and has no size of its own until the heap gives one.  src: reasoned
    HK_FORCE_INLINE hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
        }
    }

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void removeReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(T* e)
    {
        if (e)
            e->addReference();
        m_pntr = e;
    }
    HK_FORCE_INLINE hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.m_pntr;
        return *this;
    }
    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
    HK_FORCE_INLINE ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};


// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
// Type tags that choose plain copies or constructor calls.  src: modding community (Havok headers)
struct hkTypeIsPod {};
struct hkTypeIsClass {};
template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };
template <> struct hkIsPodType<char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<float> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<double> { typedef hkTypeIsPod type; };
template <class T> struct hkIsPodType<T*> { typedef hkTypeIsPod type; };

// A typed integer id with a reserved invalid value.  src: modding community (Havok headers)
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    HK_FORCE_INLINE bool isValid() const { return m_value != INVALID_VALUE; }
    TYPE m_value;
};
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkIsPodType<hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> > { typedef hkTypeIsPod type; };

struct hknpConstraintIdDiscriminant;
struct hknpBodyIdDiscriminant;
// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;
// src: modding community (Havok headers)
struct hknpBodyId : public hkHandle<unsigned int, 0x7fffffff, hknpBodyIdDiscriminant> {
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
// The storage of Havok's dynamic array.  src: modding community (Havok headers)
template <class T>
class hkArrayBase {
public:
    HK_FORCE_INLINE hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    HK_FORCE_INLINE hkArrayBase(T* buffer, int size, int capacityAndFlags) : m_data(buffer), m_size(size), m_capacityAndFlags(capacityAndFlags) {}
    // Adds n copies of the given elements, growing through the allocator.  src: PC_PDB_2019 (bound name)
    void _append(hkMemoryAllocator& alloc, const T* a, int numElems);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    HK_FORCE_INLINE hkArray() {}
    // An array over a buffer it does not own.  src: modding community (Havok headers)
    HK_FORCE_INLINE hkArray(T* buffer, int size, int capacity)
        : hkArrayBase<T>(buffer, size, capacity | DONT_DEALLOCATE_FLAG) {}
    // An array of n elements.  src: modding community (Havok headers)
    HK_FORCE_INLINE explicit hkArray(int n)
    {
        int cap = n;
        this->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
        this->m_data = n ? Allocator::get().template _bufAlloc<T>(cap) : 0;
        this->m_size = n;
        this->m_capacityAndFlags = cap ? cap : DONT_DEALLOCATE_FLAG;
        construct(this->m_data, n, typename hkIsPodType<T>::type());
    }
    // An array of n copies of fill.  src: modding community (Havok headers)
    HK_FORCE_INLINE hkArray(int n, const T& fill)
    {
        int cap = n;
        this->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
        this->m_data = n ? Allocator::get().template _bufAlloc<T>(cap) : 0;
        this->m_size = n;
        this->m_capacityAndFlags = cap ? cap : DONT_DEALLOCATE_FLAG;
        constructWithCopy(this->m_data, n, fill, typename hkIsPodType<T>::type());
    }
    // Default-constructs n elements.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void construct(T* p, int n, hkTypeIsPod) {}
    static HK_FORCE_INLINE void construct(T* p, int n, hkTypeIsClass)
    {
        for (int i = 0; i < n; ++i)
            new (p + i) T;
    }
    // Grows the storage when needed, at least doubling it.  src: modding community (Havok headers)
    HK_FORCE_INLINE void setSize(int n)
    {
        const int cap = getCapacity();
        if (cap < n) {
            const int cap2 = 2 * cap;
            const int newSize = n < cap2 ? cap2 : n;
            hkArrayUtil::_reserve(Allocator::get(), this, newSize, sizeof(T));
        }
        this->m_size = n;
    }
    // Grows to n elements, filling the new ones with fill.  src: modding community (Havok headers)
    HK_FORCE_INLINE void setSize(int n, const T& fill)
    {
        const int oldSize = this->m_size;
        const int cap = getCapacity();
        if (cap < n) {
            const int cap2 = 2 * cap;
            const int newSize = n < cap2 ? cap2 : n;
            hkArrayUtil::_reserve(Allocator::get(), this, newSize, sizeof(T));
        }
        this->m_size = n;
        for (int i = oldSize; i < n; i++)
            this->m_data[i] = fill;
    }
    // Adds n elements at the end.  src: modding community (Havok headers)
    HK_FORCE_INLINE void append(const T* a, int numElems) { this->_append(Allocator::get(), a, numElems); }
    // A copy of another array.  src: modding community (Havok headers)
    HK_FORCE_INLINE hkArray(const hkArray& a) { this->_append(Allocator::get(), a.m_data, a.m_size); }
    // Adds an element at the end.  src: modding community (Havok headers)
    HK_FORCE_INLINE void pushBack(const T& t)
    {
        if (this->m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        this->m_data[this->m_size] = t;
        this->m_size++;
    }
    HK_FORCE_INLINE ~hkArray() { clearAndDeallocate(); }
    HK_FORCE_INLINE int getCapacity() const { return this->m_capacityAndFlags & CAPACITY_MASK; }
    // Destroys the elements, last first.  src: modding community (Havok headers)
    HK_FORCE_INLINE void clear()
    {
        destruct(this->m_data, this->m_size);
        this->m_size = 0;
    }
    // Destroys n elements, last first.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void destruct(T* p, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    HK_FORCE_INLINE void clearAndDeallocate()
    {
        clear();
        if ((this->m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, getCapacity() * (int)sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    HK_FORCE_INLINE int getSize() const { return this->m_size; }
    HK_FORCE_INLINE T* begin() { return this->m_data; }
    HK_FORCE_INLINE const T& operator[](int i) const { return this->m_data[i]; }
    HK_FORCE_INLINE T& operator[](int i) { return this->m_data[i]; }
    // Adds an element without growing.  src: modding community (Havok headers)
    HK_FORCE_INLINE void pushBackUnchecked(const T& t)
    {
        constructWithCopy(this->m_data + this->m_size, 1, t, typename hkIsPodType<T>::type());
        this->m_size++;
    }
    // Copies t into n places.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void constructWithCopy(T* p, int n, const T& t, hkTypeIsPod)
    {
        for (int i = 0; i < n; ++i)
            p[i] = t;
    }
    static HK_FORCE_INLINE void constructWithCopy(T* p, int n, const T& t, hkTypeIsClass)
    {
        for (int i = 0; i < n; ++i)
            new (p + i) T(t);
    }

};


// Havok's string pointer (the low bit marks an owned copy).  src: modding community (Buffout 4 PDB)
class hkStringPtr {
public:
    // src: PC_PDB_2019 (bound name)
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    __m128 m_quad;
};

// A counted reference to any Havok object.  src: modding community (Buffout 4 PDB)
class hkRefVariant : public hkRefPtr<hkReferencedObject> {
};

// An enum kept in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    HK_FORCE_INLINE hkEnum() {}
    HK_FORCE_INLINE hkEnum(ENUM e) : m_storage(static_cast<STORAGE>(e)) {}
    STORAGE m_storage;
};

// Havok's one-byte bool.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    HK_FORCE_INLINE hkBool& operator=(bool e) { m_bool = static_cast<char>(e); return *this; }
    HK_FORCE_INLINE operator bool() const { return m_bool != 0; }
    char m_bool;
};
class hkStringBuf;
// A piece of work a thread can run.  src: modding community (Buffout 4 PDB)
class hkTask : public hkReferencedObject {
public:
    // Objects of this class come from the thread's heap.  src: modding community (Havok headers)
    HK_FORCE_INLINE void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }
    // src: PC_PDB_2019 (bound name)
    virtual void process() = 0;
    // src: PC_PDB_2019 (bound name)
    virtual void getName(hkStringBuf& nameOut, hkStringBuf* detailOut) const;
};
class hknpHybridBroadPhaseTaskContext;
// A pair of body ids.  src: PC_PDB_2019 (type name); fields src: reasoned
struct hknpBodyIdPair {
    unsigned int m_bodyA;
    unsigned int m_bodyB;
};
// An array whose first elements live inside the object, on a 16-byte boundary.  src: modding community (Havok
// headers)
template <typename T, int N>
class hkInplaceArrayAligned16 : public hkArray<T> {
public:
    HK_FORCE_INLINE hkInplaceArrayAligned16(int size = 0) : hkArray<T>(m_storage, size, N) {}
    int m_padding;
    __declspec(align(16)) T m_storage[N];
};
// Updates the broad phase for the bodies that moved.  src: PC_PDB_2019 (class name); fields src: reasoned
class hknpHBPUpdateDirtyBodiesTask : public hkTask {
public:
    HK_FORCE_INLINE hknpHBPUpdateDirtyBodiesTask(hknpHybridBroadPhaseTaskContext* context) : m_context(context) {}
    // src: PC_PDB_2019 (bound name)
    virtual void process();
    hknpHybridBroadPhaseTaskContext* m_context;    // +10
    unsigned char pad18[0x8];
};
// Rebuilds one tree of the broad phase.  src: PC_PDB_2019 (class name); fields src: reasoned
class hknpHBPUpdateTreeTask : public hkTask {
public:
    HK_FORCE_INLINE hknpHBPUpdateTreeTask(hknpHybridBroadPhaseTaskContext* context, int treeIndex) : m_context(context), m_treeIndex(treeIndex) {}
    // src: PC_PDB_2019 (bound name)
    virtual void process();
    hknpHybridBroadPhaseTaskContext* m_context;    // +10
    int m_treeIndex;                               // +18
    unsigned char pad1c[0x4];
};
// Finds the overlapping pairs between two trees.  src: PC_PDB_2019 (class name); fields src: reasoned
class hknpHBPTreeVsTreeTask : public hkTask {
public:
    HK_FORCE_INLINE hknpHBPTreeVsTreeTask(hknpHybridBroadPhaseTaskContext* context, int taskIndex) : m_context(context), m_taskIndex(taskIndex) {}
    // src: PC_PDB_2019 (bound name)
    virtual ~hknpHBPTreeVsTreeTask();
    // src: PC_PDB_2019 (bound name)
    virtual void process();
    hknpHybridBroadPhaseTaskContext* m_context;    // +10
    int m_taskIndex;                               // +18
    unsigned char pad1c[0x24];
    hkInplaceArrayAligned16<hknpBodyIdPair, 24> m_newPairs;    // +40
};
// Finishes the broad phase update.  src: PC_PDB_2019 (class name); fields src: reasoned
class hknpHBPFinishUpdateTask : public hkTask {
public:
    HK_FORCE_INLINE hknpHBPFinishUpdateTask(hknpHybridBroadPhaseTaskContext* context) : m_context(context) {}
    // src: PC_PDB_2019 (bound name)
    virtual void process();
    hknpHybridBroadPhaseTaskContext* m_context;    // +10
    unsigned char pad18[0x8];
};
class hknpSimulationContext;
class hknpHybridBroadPhase;
class hknpBody;
struct hkAabb16;
class hknpBodyManager;
template <class T> class hkBlockStream;
// What the broad phase tasks share.  src: PC_PDB_2019 0x14191aa90 (class, fields)
class hknpHybridBroadPhaseTaskContext {
public:
    // src: PC_PDB_2019 (bound name)
    hknpHybridBroadPhaseTaskContext();
    hknpSimulationContext* m_simulationContext;              // +00
    hknpHybridBroadPhase* m_broadPhase;                      // +08
    hknpBody* m_bodies;                                      // +10
    const hkAabb16* m_previousAabbs;                         // +18
    hknpBodyManager* m_bodyManager;                          // +20
    hknpHBPUpdateDirtyBodiesTask* m_updateDirtyBodiesTask;   // +28
    hknpHBPUpdateTreeTask* m_updateTreeTaskPool[8];          // +30
    hknpHBPTreeVsTreeTask* m_treeVsTreeTaskPool[16];         // +70
    hknpHBPFinishUpdateTask* m_finishUpdateTask;             // +F0
    hkBlockStream<hknpBodyIdPair>* m_newPairsStream;         // +F8
};

// Makes the tasks once, so each step can reuse them.  src: PC_PDB_2019 0x14191aa90
hknpHybridBroadPhaseTaskContext::hknpHybridBroadPhaseTaskContext()
{
    m_updateDirtyBodiesTask = new hknpHBPUpdateDirtyBodiesTask(this);
    m_finishUpdateTask = new hknpHBPFinishUpdateTask(this);
    for (int i = 0; i < 8; i++) {
        m_updateTreeTaskPool[i] = new hknpHBPUpdateTreeTask(this, i);
    }
    for (int i = 0; i < 16; i++) {
        m_treeVsTreeTaskPool[i] = new hknpHBPTreeVsTreeTask(this, i);
    }
}
}   // namespace f4m_14191aa90
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x14191ac00
// hknpHybridBroadPhaseTaskContext::~hknpHybridBroadPhaseTaskContext   hknphybridbroadphasetasks.cpp:232
namespace f4m_14191ac10 {
typedef void (*Callback2V)(uint64_t, uint64_t);

void hknpHybridBroadPhaseTaskContext_dtor(int64_t argument1)
{
  uint64_t *value1;
  int64_t *value2;
  int64_t value3;

  value1 = *(uint64_t **)(argument1 + 0x28);
  if (value1 != (uint64_t *)0x0) {
    ((Callback2V)(*(uint64_t *)*value1))((uint64_t)(value1), (uint64_t)(1));
  }
  value1 = *(uint64_t **)(argument1 + 0xf0);
  if (value1 != (uint64_t *)0x0) {
    ((Callback2V)(*(uint64_t *)*value1))((uint64_t)(value1), (uint64_t)(1));
  }
  value2 = (int64_t *)(argument1 + 0x30);
  value3 = 8;
  do {
    value1 = (uint64_t *)*value2;
    if (value1 != (uint64_t *)0x0) {
      ((Callback2V)(*(uint64_t *)*value1))((uint64_t)(value1), (uint64_t)(1));
    }
    value2 = value2 + 1;
    value3 = value3 + -1;
  } while (value3 != 0);
  value2 = (int64_t *)(argument1 + 0x70);
  value3 = 0x10;
  do {
    value1 = (uint64_t *)*value2;
    if (value1 != (uint64_t *)0x0) {
      ((Callback2V)(*(uint64_t *)*value1))((uint64_t)(value1), (uint64_t)(1));
    }
    value2 = value2 + 1;
    value3 = value3 + -1;
  } while (value3 != 0);
  return;
}
}   // namespace f4m_14191ac10

// @f4 0x14191b530
// hknpHBPUpdateDirtyBodiesTask::process   hknphybridbroadphasetasks.cpp:44
namespace f4m_14191b540 {
struct Object2;
struct Object;
struct Object3;
struct Object4;

struct Object2
{
    const char* m0;
    int m8;
    uint8_t padc[0x4];
    unsigned char m10;
};

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8;
    uint8_t pad10[0x8];
    void* m18;
};

struct Object3
{
    uint8_t pad0[0x10];
    Object4* m10;
};

struct Object4
{
    uint8_t pad0[0x8];
    void* m8;
    void* m10;
    uint8_t pad18[0x8];
    void* m20;
};

extern int hkMonitorStream_m_instance;
extern int hkThreadNumber_f;
extern unsigned char DAT_142c630d0[];
extern unsigned char DAT_142dbb6f0[];
extern unsigned char DAT_142dbb680[];
extern unsigned char DAT_142dc5270[];
extern void* imp_TlsGetValue[];
void* hknpBodyManager_prefetchActiveBodies(void*);
void* hknpHybridBroadPhase_updateDirtyBodies(void*, void*);

void hknpHBPUpdateDirtyBodiesTask_process(Object3* apArg1)
{
    Object* result = ((Object * (*)(int))imp_TlsGetValue[0])(hkThreadNumber_f);
    Object* result2 = ((Object * (*)(int))imp_TlsGetValue[0])(hkMonitorStream_m_instance);
    if ((int)result > 0)
    {
        if ((void*)result2->m8 < (void*)result2->m18)
        {
            Object2* value3 = result2->m8;
            result2->m8->m0 = (const char*)DAT_142dbb6f0;
            value3->m8 = (int)__rdtsc();
            result2->m8 = (Object2*)&value3->m10;
        }
        if ((void*)result2->m8 < (void*)result2->m18)
        {
            Object2* value4 = result2->m8;
            result2->m8->m0 = (const char*)DAT_142dbb680;
            value4->m8 = (int)__rdtsc();
            result2->m8 = (Object2*)&value4->m10;
        }
    }
    if ((void*)result2->m8 < (void*)result2->m18)
    {
        Object2* value5 = result2->m8;
        result2->m8->m0 = (const char*)DAT_142dc5270;
        value5->m8 = (int)__rdtsc();
        result2->m8 = (Object2*)&value5->m10;
    }
    hknpBodyManager_prefetchActiveBodies(apArg1->m10->m20);
    hknpHybridBroadPhase_updateDirtyBodies(apArg1->m10->m8, apArg1->m10->m10);
    Object2* cur = result2->m8;
    void* end = result2->m18;
    if ((void*)cur < end)
    {
        Object2* value8 = cur;
        result2->m8->m0 = (const char*)DAT_142c630d0;
        value8->m8 = (int)__rdtsc();
        result2->m8 = (Object2*)&value8->m10;
    }
    if ((int)result > 0)
    {
        if ((void*)result2->m8 < end)
        {
            Object2* value11 = result2->m8;
            result2->m8->m0 = (const char*)DAT_142c630d0;
            value11->m8 = (int)__rdtsc();
            result2->m8 = (Object2*)&value11->m10;
        }
        if ((void*)result2->m8 < (void*)result2->m18)
        {
            Object2* value12 = result2->m8;
            result2->m8->m0 = (const char*)DAT_142c630d0;
            value12->m8 = (int)__rdtsc();
            result2->m8 = (Object2*)&value12->m10;
        }
    }
}
}   // namespace f4m_14191b540

// @f4 0x14191b690
// hknpHBPUpdateTreeTask::process   hknphybridbroadphasetasks.cpp:80
namespace f4m_14191b6a0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8;
    uint8_t pad10[0x8];
    void* m18;
};

struct Object2
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    unsigned char m10;
};

extern int hkMonitorStream_m_instance;
extern int hkThreadNumber_f;
extern unsigned char DAT_142c630d0[];
extern unsigned char DAT_142dbb6f0[];
extern unsigned char DAT_142dbb680[];
extern unsigned char DAT_142dc5270[];
extern void* (*imp_TlsGetValue)(int);
void hknpHybridBroadPhase_updateVolatileTree(void*, void*, int64_t);
void hknpHybridBroadPhase_updateNonVolatileTree(void*, void*, int64_t, int);

void hknpHBPUpdateTreeTask_process(void* apArg1)
{
    void* tls1 = imp_TlsGetValue(hkThreadNumber_f);
    Object* result2 = (Object*)imp_TlsGetValue(hkMonitorStream_m_instance);
    int hasThread = (int)(intptr_t)tls1;
    Object2* cur;
    if (hasThread > 0)
    {
        cur = result2->m8;
        if (cur < (Object2*)result2->m18)
        {
            cur->m0 = DAT_142dbb6f0;
            cur->m8 = (int)__rdtsc();
            result2->m8 = (Object2*)((uint8_t*)cur + 0x10);
        }
        cur = result2->m8;
        if (cur < (Object2*)result2->m18)
        {
            cur->m0 = DAT_142dbb680;
            cur->m8 = (int)__rdtsc();
            result2->m8 = (Object2*)((uint8_t*)cur + 0x10);
        }
    }
    cur = result2->m8;
    if (cur < (Object2*)result2->m18)
    {
        cur->m0 = DAT_142dc5270;
        cur->m8 = (int)__rdtsc();
        result2->m8 = (Object2*)((uint8_t*)cur + 0x10);
    }
    void* tree = *(void**)((uint8_t*)apArg1 + 0x10);
    int32_t index = *(int*)((uint8_t*)apArg1 + 0x18);
    uint8_t* table = *(uint8_t**)((uint8_t*)tree + 8);
    void* body = *(void**)(table + index * 8 + 0x10);
    if (*(int*)((uint8_t*)body + 0x28) > 0)
    {
        if (*(uint8_t*)(table + index + 0x50) != 0)
        {
            hknpHybridBroadPhase_updateVolatileTree(table, *(void**)((uint8_t*)tree + 0x10), index);
        }
        else
        {
            if (*(uint8_t*)(table + index + 0x58) != 0)
            {
                hknpHybridBroadPhase_updateNonVolatileTree(table, *(void**)((uint8_t*)tree + 0x10), index, 0);
            }
        }
    }
    cur = result2->m8;
    void* limit = result2->m18;
    if (cur < (Object2*)limit)
    {
        cur->m0 = DAT_142c630d0;
        cur->m8 = (int)__rdtsc();
        result2->m8 = (Object2*)((uint8_t*)cur + 0x10);
    }
    if (hasThread > 0)
    {
        cur = result2->m8;
        if (cur < (Object2*)limit)
        {
            cur->m0 = DAT_142c630d0;
            cur->m8 = (int)__rdtsc();
            result2->m8 = (Object2*)((uint8_t*)cur + 0x10);
        }
        cur = result2->m8;
        if (cur < (Object2*)result2->m18)
        {
            cur->m0 = DAT_142c630d0;
            cur->m8 = (int)__rdtsc();
            result2->m8 = (Object2*)((uint8_t*)cur + 0x10);
        }
    }
}
}   // namespace f4m_14191b6a0

// @f4 0x14191b810
// hknpHBPTreeVsTreeTask::process   hknphybridbroadphasetasks.cpp:133
namespace f4m_14191b820 {
extern const char DAT_142c630d0[];  // src: STRING "Et"

struct hkMonitorStream  // src: PDB 1.10.155
{
    struct TimerCommand  // src: reasoned from the timer record
    {
        void setTime() { m_time0 = (unsigned int)__rdtsc(); }

        const char* m_commandAndMonitor;  // 0x00
        unsigned int m_time0;             // 0x08
        unsigned int m_time1;             // 0x0c
    };

    char* getEnd() { return m_end; }
    char* getCapacityMinus16() { return m_capacityMinus16; }
    bool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
    void setEnd(char* ptr) { m_end = ptr; }

    char* m_start;            // 0x00
    char* m_end;              // 0x08
    char* m_capacity;         // 0x10
    char* m_capacityMinus16;  // 0x18
};

// The thread number and the monitor stream of the calling thread.
extern hkThreadLocalData<int> hkThreadNumber_f;                  // hkThreadNumber            // src: PDB 1.10.155
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream_m_instance;     // hkMonitorStream instance  // src: PDB 1.10.155

class hkThreadLocalBlockStreamAllocator;  // src: PDB 1.10.155
struct hkAabb16;                           // src: PDB 1.10.155
class hknpCollisionFilter;                // src: PDB 1.10.155

struct hknpBodyIdPair  // src: PDB 1.10.155
{
    unsigned int m_bodyA;  // 0x00
    unsigned int m_bodyB;  // 0x04
};

struct hkBlockStreamBase  // src: PDB 1.10.155
{
    class Stream
    {
    public:
        void* m_allocator;  // 0x00

        void initBlockStream(hkThreadLocalBlockStreamAllocator* tlAllocator, bool zeroNewBlocks);
    };

    struct Writer
    {
        Writer() { m_blockStream = 0; }

        void setToEndOfStream(hkThreadLocalBlockStreamAllocator* allocator, hkBlockStreamBase::Stream* blockStreamPpu);
        void finalize();

        hkBlockStreamBase::Stream* m_blockStream;         // 0x00
        void* m_currentBlock;                             // 0x08
        int m_currentByteLocation;                        // 0x10
        int m_currentBlockNumElems;                       // 0x14
        hkThreadLocalBlockStreamAllocator* m_tlAllocator;  // 0x18
        hkBool m_finalized;                               // 0x20
        int m_accessSize;                                 // 0x24
    };
};

// src: PC_PDB_2019 0x141919fa0
template <typename T>
class hkBlockStream : public hkBlockStreamBase::Stream
{
public:
    class Writer : public hkBlockStreamBase::Writer
    {
    };
};

struct hknpModifierManager  // src: PDB 1.10.155
{
    std::aligned_storage<0x5e8, 8>::type m_modifierDispatchState;
    const hknpCollisionFilter* m_collisionFilter;
};

struct hknpWorld  // src: PDB 1.10.155
{
    std::aligned_storage<0x150, 16>::type m_worldState;
    hknpModifierManager* m_modifierManager;
};

class hknpSimulationThreadContext  // src: PDB 1.10.155
{
public:
    hknpWorld* m_world;
    std::aligned_storage<0x268, 8>::type m_simulationState;
    hkThreadLocalBlockStreamAllocator* m_tempAllocator;
    std::aligned_storage<0x168, 8>::type m_threadState;
};

struct hknpSimulationContext  // src: PDB 1.10.155
{
    void* m_taskGraph;                                 // 0x000
    int m_numCpuThreads;                               // 0x008
    int m_numSpuThreads;                               // 0x00c
    hknpSimulationThreadContext m_threadContexts[12];  // 0x010
};

struct hknpHybridBroadPhaseTaskContext  // src: PDB 1.10.155
{
    hknpSimulationContext* m_simulationContext;  // 0x00
    struct hknpHybridBroadPhase* m_broadPhase;   // 0x08
    void* m_bodies;                              // 0x10
    const hkAabb16* m_previousAabbs;             // 0x18
};

// src: PC_PDB_2019 0x141919fa0
template <typename TKey, typename TValue, typename TAabb>
class hknpHybridAabbTree
{
public:
    std::aligned_storage<0x20, 8>::type m_nodeManager;
    unsigned int m_rootNodeIdx;
    int m_numLeaves;
    int m_numObjects;

    static void queryTreeCollision(const hknpSimulationThreadContext& threadContext,
        const hknpCollisionFilter* filter,
        const hknpHybridAabbTree* treeA,
        const hknpHybridAabbTree* treeB,
        hkBlockStream<hknpBodyIdPair>::Writer* pairWriter,
        const hkAabb16* previousAabbs);
};

typedef hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> hknpHybridAabbTreeUI;

class hknpBroadPhaseConfig;  // src: RTTI

struct hknpHybridBroadPhase  // src: PDB 1.10.155
{
    virtual ~hknpHybridBroadPhase();

    const hknpBroadPhaseConfig* m_config;
    hknpHybridAabbTreeUI* m_trees[8];      // 0x10
    hkBool m_isTreeVolatile[8];            // 0x50
    hkBool m_isTreeDirty[8];               // 0x58
    int m_numLayers;                       // 0x60
    hkArray<int, hkContainerHeapAllocator> m_collideTreePairs;  // 0x68
};

class hkTask : public hkReferencedObject  // src: RTTI
{
public:
    virtual void process() = 0;
};

class hknpHBPTreeVsTreeTask : public hkTask  // src: RTTI
{
public:
    virtual void process();  // src: PC_PDB_2019 0x14191b820

private:
    const hknpHybridBroadPhaseTaskContext* m_context;  // 0x10
    const int m_treePairIndex;                               // 0x18
    hkBlockStream<hknpBodyIdPair> m_bodyPairsStream;   // 0x20
};

void hknpHBPTreeVsTreeTask::process()  // src: PC_PDB_2019 0x14191b820
{
    const int threadNum = hkThreadNumber_f.getData();
    hkMonitorStream& mStream = *hkMonitorStream_m_instance.getData();

    if (threadNum > 0)
    {
        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h =
                reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
            h->m_commandAndMonitor = "TtPhysics";
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h =
                reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
            h->m_commandAndMonitor = "TtCollide";
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
    if (mStream.memoryAvailable())
    {
        hkMonitorStream::TimerCommand* h =
            reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
        h->m_commandAndMonitor = "TtBroadPhase";
        h->setTime();
        mStream.setEnd(reinterpret_cast<char*>(h + 1));
    }

    const hknpHybridBroadPhaseTaskContext* context = m_context;
    hknpHybridBroadPhase* bp = context->m_broadPhase;
    const hknpHybridAabbTreeUI* treeA = bp->m_trees[bp->m_collideTreePairs[2 * m_treePairIndex]];
    const hknpHybridAabbTreeUI* treeB = bp->m_trees[bp->m_collideTreePairs[2 * m_treePairIndex + 1]];
    hknpSimulationThreadContext* threadContext = &context->m_simulationContext->m_threadContexts[threadNum];

    m_bodyPairsStream.initBlockStream(threadContext->m_tempAllocator, false);

    if (treeA->m_numObjects > 0 && treeB->m_numObjects > 0)
    {
        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h =
                reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
            h->m_commandAndMonitor = "TtTreeVsTree";
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }

        hkBlockStream<hknpBodyIdPair>::Writer pairWriter;
        pairWriter.setToEndOfStream(threadContext->m_tempAllocator, &m_bodyPairsStream);
        hknpHybridAabbTreeUI::queryTreeCollision(*threadContext,
            threadContext->m_world->m_modifierManager->m_collisionFilter,
            treeA, treeB, &pairWriter, m_context->m_previousAabbs);
        pairWriter.finalize();

        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h =
                reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
            h->m_commandAndMonitor = DAT_142c630d0;
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
    char* const end = mStream.getEnd();
    const char* const capacityMinus16 = mStream.getCapacityMinus16();
    if (end < capacityMinus16)
    {
        hkMonitorStream::TimerCommand* h =
            reinterpret_cast<hkMonitorStream::TimerCommand*>(end);
        h->m_commandAndMonitor = DAT_142c630d0;
        h->setTime();
        mStream.setEnd(reinterpret_cast<char*>(h + 1));
    }
    if (threadNum > 0)
    {
        if (mStream.getEnd() < capacityMinus16)
        {
            hkMonitorStream::TimerCommand* h =
                reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
            h->m_commandAndMonitor = DAT_142c630d0;
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h =
                reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
            h->m_commandAndMonitor = DAT_142c630d0;
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
}
}   // namespace f4m_14191b820

// @f4 0x14191ba60
// hknpHBPFinishUpdateTask::process   hknphybridbroadphasetasks.cpp:189
namespace f4m_14191ba70 {
extern unsigned long hkThreadNumber_f;
extern unsigned long hkMonitorStream_m_instance;
extern const char DAT_142c630d0[];

struct TimerRecord {
  const char *name;
  unsigned ticks;
};
struct Monitor {
  void *start;
  char *end;
  void *capacity;
  char *limit;
  void timer(const char *name) { timerAt(name, end, limit); }
  void timerAt(const char *name, char *cursor, char *cap) {
    TimerRecord *command = reinterpret_cast<TimerRecord *>(cursor);
    if (cursor < cap) {
      command->name = name;
      command->ticks = static_cast<unsigned>(__rdtsc());
      end = reinterpret_cast<char *>(command + 1);
    }
  }
};

class hkThreadLocalBlockStreamAllocator;
struct Stream;
extern void hkBlockStreamBase_Stream_append(Stream *, hkThreadLocalBlockStreamAllocator *,
                          Stream *);
extern void hkBlockStreamBase_Stream_clear(Stream *, hkThreadLocalBlockStreamAllocator *);
class hknpBodyManager;
extern void hknpBodyManager_updatePreviousAabbsOfActiveBodies(hknpBodyManager *);
struct Stream {
  char state[64];
};
struct PairTask {
  char taskHeader[32];
  Stream pairs;
};
struct Thread {
  char simulation[0x270];
  hkThreadLocalBlockStreamAllocator *allocator;
  char commands[0x168];
};
struct BroadPhase {
  char trees[0x70];
  int numPairIndices;
};
struct Setup {
  struct SimulationContext {
    char taskGraph[16];
    Thread workers[12];
  };
  SimulationContext *contexts;
  BroadPhase *phase;
  char taskData[0x10];
  hknpBodyManager *manager;
  char updateTasks[0x48];
  PairTask *pairTasks[17];
  Stream *output;
};
struct MergeTask {
  char taskData[16];
  Setup *setup;
};
void hknpHBPFinishUpdateTask_process(MergeTask *task) {
  int id =
      static_cast<int>(reinterpret_cast<hkLong>(TlsGetValue(hkThreadNumber_f)));
  Monitor *monitor = static_cast<Monitor *>(TlsGetValue(hkMonitorStream_m_instance));
  if (id > 0) {
    monitor->timer("TtPhysics");
    monitor->timer("TtCollide");
  }
  monitor->timer("TtBroadPhase");
  Thread &thread = task->setup->contexts->workers[id];
  int count = task->setup->phase->numPairIndices / 2;
  for (int i = 0; i < count; ++i) {
    PairTask *pair = task->setup->pairTasks[i];
    hkBlockStreamBase_Stream_append(task->setup->output, thread.allocator, &pair->pairs);
    hkBlockStreamBase_Stream_clear(&pair->pairs, thread.allocator);
  }
  monitor->timer("TtUpdatePreviousAabbs");
  hknpBodyManager_updatePreviousAabbsOfActiveBodies(task->setup->manager);
  char *cursor = monitor->end;
  char *cap = monitor->limit;
  monitor->timerAt(DAT_142c630d0, cursor, cap);
  monitor->timerAt(DAT_142c630d0, monitor->end, cap);
  if (id > 0) {
    monitor->timerAt(DAT_142c630d0, monitor->end, cap);
    monitor->timer(DAT_142c630d0);
  }
}
}   // namespace f4m_14191ba70

// @f4 0x14191bcf0
// hkAlgorithm::quickSort<`anonymous namespace'::TreePairState,hkAlgorithm::less<`anonymous namespace'::TreePairState> >   hksort.inl:143
namespace f4m_14191bd00 {
// The one-byte ordering predicate the range sort is given.
struct BSSortLess
{
    unsigned char m_value;   // 0x00
};

// The recursive worker of the range sort (a template instantiation).
void hkAlgorithm_quickSortRecursive(void* apData, int start, int end, BSSortLess less);

// src: PC_PDB_2019 0x14191bd00
void hkAlgorithm_quickSort(void* apData, int count, BSSortLess less)
{
    if (count > 1)
        hkAlgorithm_quickSortRecursive(apData, 0, count - 1, less);
}
}   // namespace f4m_14191bd00

// @f4 0x14191bd30
// hkAlgorithm::quickSort<`anonymous namespace'::TreeState,hkAlgorithm::less<`anonymous namespace'::TreeState> >   hksort.inl:143
namespace f4m_14191bd40 {
// The one-byte ordering predicate the range sort is given.
struct BSSortLess
{
    unsigned char m_value;   // 0x00
};

// The recursive worker of the range sort (a template instantiation).
void hkAlgorithm_quickSortRecursive_2(void* apData, int start, int end, BSSortLess less);

// src: PC_PDB_2019 0x14191bd40
void hkAlgorithm_quickSort_2(void* apData, int count, BSSortLess less)
{
    if (count > 1)
        hkAlgorithm_quickSortRecursive_2(apData, 0, count - 1, less);
}
}   // namespace f4m_14191bd40

// @f4 0x14191bd50
// hkAlgorithm::quickSortRecursive<`anonymous namespace'::TreePairState,hkAlgorithm::less<`anonymous namespace'::TreePairState> >   hksort.inl:92
namespace f4m_14191bd60 {
// src: PC_PDB_2019 0x14191bd60
namespace {
struct TreePairState {
    int first;
    int second;
    int third;
    int key;
};
}
namespace hkAlgorithm {
template <typename T> class less {};
template <typename T, typename L> void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

template <> void quickSortRecursive<TreePairState, less<TreePairState> >(TreePairState* pArr, int d, int h, less<TreePairState> cmpLess)
{
    int i, j;
    __declspec(align(16)) TreePairState str;
begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];
    do {
        while (pArr[j].key > str.key) { j++; }
        while (str.key > pArr[i].key) { i--; }
        if (i >= j) {
            if (i != j) {
                __declspec(align(16)) TreePairState zal;
                TreePairState& pi = pArr[i];
                TreePairState& pj = pArr[j];
                zal = pi; pi = pj; pj = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);
    if (d < i) {
        quickSortRecursive(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}
}
}   // namespace f4m_14191bd60

// @f4 0x14191be90
// hkAlgorithm::quickSortRecursive<`anonymous namespace'::TreeState,hkAlgorithm::less<`anonymous namespace'::TreeState> >   hksort.inl:92
namespace f4m_14191bea0 {
// src: PC_PDB_2019 0x14191bea0
// hkAlgorithm::quickSortRecursive<TreeState, hkAlgorithm::less<TreeState> >
// (Havok/Physics/Internal/Collide/BroadPhase/Hybrid/hknpHybridBroadPhaseTasks.cpp): Havok's in-place quicksort.

namespace
{
    // src: PC_PDB_2019 (TreeState, reduced: an id and the priority it is sorted by, highest first)
    struct TreeState
    {
        bool operator<(const TreeState& arOther) const { return m_priority > arOther.m_priority; }

        int m_id;           // 00
        int m_priority;     // 04
    };
}

namespace hkAlgorithm
{
    // src: Havok (hkAlgorithm::less)
    template <typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) const { return a < b; }
    };

    // src: Havok (hkAlgorithm::swap)
    template <typename T>
    inline void swap(T& x, T& y)
    {
        T t(x);
        x = y;
        y = t;
    }
}

// hkAlgorithm::quickSortRecursive<TreeState, hkAlgorithm::less<TreeState> > (Havok's algorithm), defined under its
// placeholder name: the instance's anonymous-namespace element type cannot be named from here.
void hkAlgorithm_quickSortRecursive_2(TreeState* pArr, int d, int h, hkAlgorithm::less<TreeState> cmpLess)
{
    int i, j;
    TreeState str;

loop:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];
    do
    {
        while (cmpLess(pArr[j], str))
            j++;
        while (cmpLess(str, pArr[i]))
            i--;

        if (i >= j)
        {
            if (i != j)
                hkAlgorithm::swap(pArr[i], pArr[j]);
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i)
        hkAlgorithm_quickSortRecursive_2(pArr, d, i, cmpLess);
    if (j < h)
    {
        d = j;
        goto loop;
    }
}
}   // namespace f4m_14191bea0

// @f4 0x14191c160
// hkArray<hkTask *,hkContainerTempAllocator>::~hkArray<hkTask *,hkContainerTempAllocator>   hkarray.inl:533
namespace f4m_14191c170 {
// src: PC_PDB_2019 0x140060630 (twin 0x14191c170)

struct hkMemoryAllocator_14191c170 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_14191c170 {
    uint64_t f;
};

template <typename T>
struct hkArray_14191c170 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14191c170*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14191c170<Elem_14191c170>;
}   // namespace f4m_14191c170

// @f4 0x14191c1c0
// hkArray<hkTaskGraph::Dependency,hkContainerTempAllocator>::~hkArray<hkTaskGraph::Dependency,hkContainerTempAllocator>   hkarray.inl:533
namespace f4m_14191c1d0 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerTempAllocator_s_alloc;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void hkArray_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &hkContainerTempAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_14191c1d0

// @f4 0x14191c220
// hkArray<`anonymous namespace'::TreePairState,hkContainerTempAllocator>::~hkArray<`anonymous namespace'::TreePairState,hkContainerTempAllocator>   hkarray.inl:533
namespace f4m_14191c230 {
// src: PC_PDB_2019 0x140060630 (twin 0x14191c230)

struct hkMemoryAllocator_14191c230 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_14191c230 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_14191c230 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14191c230*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14191c230<Elem_14191c230>;
}   // namespace f4m_14191c230

// @f4 0x14191c280
// hkArray<`anonymous namespace'::TreeState,hkContainerTempAllocator>::~hkArray<`anonymous namespace'::TreeState,hkContainerTempAllocator>   hkarray.inl:533
namespace f4m_14191c290 {
// src: PC_PDB_2019 0x140060630 (twin 0x14191c290)

struct hkMemoryAllocator_14191c290 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_14191c290 {
    uint64_t f;
};

template <typename T>
struct hkArray_14191c290 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14191c290*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14191c290<Elem_14191c290>;
}   // namespace f4m_14191c290

// @f4 0x14191c310
// hkInplaceArray<hkTask *,26,hkContainerTempAllocator>::~hkInplaceArray<hkTask *,26,hkContainerTempAllocator>   hkarray.h:389
namespace f4m_14191c320 {
// src: PC_PDB_2019 0x140060630 (twin 0x14191c320)

struct hkMemoryAllocator_14191c320 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_14191c320 {
    uint64_t f;
};

template <typename T>
struct hkArray_14191c320 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14191c320*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14191c320<Elem_14191c320>;
}   // namespace f4m_14191c320

// @f4 0x14191c370
// hkInplaceArray<hkTaskGraph::Dependency,56,hkContainerTempAllocator>::~hkInplaceArray<hkTaskGraph::Dependency,56,hkContainerTempAllocator>   hkarray.h:389
namespace f4m_14191c380 {
// src: PC_PDB_2019 0x140060630 (twin 0x14191c380)

struct hkMemoryAllocator_14191c380 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_14191c380 {
    uint32_t f;
};

template <typename T>
struct hkArray_14191c380 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14191c380*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14191c380<Elem_14191c380>;
}   // namespace f4m_14191c380

// @f4 0x14191c3e0
// hknpHBPTreeVsTreeTask::~hknpHBPTreeVsTreeTask
namespace f4m_14191c3f0 {
class Allocator_14191c3f0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
extern const void* const DAT_142c4a7c0[];

struct Object_14191c3f0 {
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* data;
    uint32_t unk48;
    int32_t count;
};

void hknpHBPTreeVsTreeTask_dtor(Object_14191c3f0* buffer)
{
    int32_t count = buffer->count;
    buffer->unk48 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        Allocator_14191c3f0* allocator = reinterpret_cast<Allocator_14191c3f0*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    buffer->vtable = DAT_142c4a7c0;
}
}   // namespace f4m_14191c3f0

// @f4 0x14191c4c0
// hknpHBPFinishUpdateTask::`scalar deleting destructor'
namespace f4m_14191c4d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_14191c4d0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x20 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14191c4d0

// @f4 0x14191c5c0
// hknpHBPUpdateDirtyBodiesTask::`scalar deleting destructor'
namespace f4m_14191c5d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_14191c5d0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x20 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14191c5d0

// @f4 0x14191c620
// hknpHBPUpdateTreeTask::`scalar deleting destructor'
namespace f4m_14191c630 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_14191c630(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x20 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14191c630

// @f4 0x14191c680
// hkArrayBase<hkTask *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14191c690 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_14191c690

// @f4 0x14191c6e0
// hkArrayBase<`anonymous namespace'::TreePairState>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14191c6f0 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x14191c6f0)

struct hkMemoryAllocator_14191c6f0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_14191c6f0 {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase_14191c6f0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_14191c6f0& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_14191c6f0<Elem_14191c6f0>;
}   // namespace f4m_14191c6f0

// @f4 0x14191c740
// hkArrayBase<`anonymous namespace'::TreeState>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14191c750 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate_2(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_14191c750

// @f4 0x14191c7a0
// hkArrayBase<`anonymous namespace'::TreePairState>::_reserve   hkarray.inl:76
namespace f4m_14191c7b0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_14191c7b0 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x14191c7b0
template <>
hkResult hkArrayBase<Elem_14191c7b0>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_14191c7b0)));
    }
    return hkResult(0);
}
}   // namespace f4m_14191c7b0

// @f4 0x14191c7f0
// hkArrayBase<`anonymous namespace'::TreeState>::_reserve   hkarray.inl:76
namespace f4m_14191c800 {
enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult {
    hkResult() {}
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator;

class hkArrayUtil {
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};

template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3fffffff
    };

    hkResult _reserve(hkMemoryAllocator& alloc, int n) {
        int capacity = m_capacityAndFlags & CAPACITY_MASK;
        if (capacity < n) {
            int cap2 = 2 * capacity;
            return hkArrayUtil::_reserve(alloc, this, n < cap2 ? cap2 : n, int(sizeof(T)));
        }
        return HK_SUCCESS;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace {
struct TreeState {
    uint8_t pad[8];
};
}

// src: PC_PDB_2019 0x14191c800
template hkResult hkArrayBase<TreeState>::_reserve(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_14191c800

// @f4 0x14191c890
// hkArray<hkTask *,hkContainerTempAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14191c8a0 {
// src: PC_PDB_2019 0x140060630 (twin 0x14191c8a0)

struct hkMemoryAllocator_14191c8a0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_14191c8a0 {
    uint64_t f;
};

template <typename T>
struct hkArray_14191c8a0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14191c8a0*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14191c8a0<Elem_14191c8a0>;
}   // namespace f4m_14191c8a0

// @f4 0x14191c8f0
// hkArray<hkTaskGraph::Dependency,hkContainerTempAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14191c900 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

struct hkContainerTempAllocator {
    static hkMemoryAllocator& get(const void*) {
        return hkContainerTempAllocator_s_alloc;
    }
};

class hkTaskGraph {
public:
    struct Dependency {
        uint32_t data;
    };
};

template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int>(DONT_DEALLOCATE_FLAG);
    }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    void clearAndDeallocate();
};

// src: PC_PDB_2019 0x14191c900
template <>
void hkArray<hkTaskGraph::Dependency, hkContainerTempAllocator>::clearAndDeallocate() {
    this->_clearAndDeallocate(hkContainerTempAllocator::get(this));
}
}   // namespace f4m_14191c900

// @f4 0x14191c950
// hkArray<`anonymous namespace'::TreePairState,hkContainerTempAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14191c960 {
// src: PC_PDB_2019 0x140060630 (twin 0x14191c960)

struct hkMemoryAllocator_14191c960 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_14191c960 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_14191c960 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14191c960*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14191c960<Elem_14191c960>;
}   // namespace f4m_14191c960

// @f4 0x14191c9b0
// hkArray<`anonymous namespace'::TreeState,hkContainerTempAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14191c9c0 {
// src: PC_PDB_2019 0x140060630 (twin 0x14191c9c0)

struct hkMemoryAllocator_14191c9c0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_14191c9c0 {
    uint64_t f;
};

template <typename T>
struct hkArray_14191c9c0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14191c9c0*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14191c9c0<Elem_14191c9c0>;
}   // namespace f4m_14191c9c0

// @f4 0x14191ca80
// hknpHBPFinishUpdateTask::getName   hknphybridbroadphasetasks.cpp:179
namespace f4m_14191ca90 {
void hkStringBuf_op_assign(void*, const char*);

void hknpHBPFinishUpdateTask_getName(void* apArg1, void* apArg2)
{
    hkStringBuf_op_assign(apArg2, "Broad phase: Export new pairs");
}
}   // namespace f4m_14191ca90

// @f4 0x14191ca90
// hknpHBPTreeVsTreeTask::getName   hknphybridbroadphasetasks.cpp:116
namespace f4m_14191caa0 {
extern void hkStringBuf_printf(uint64_t, uint64_t, uint64_t, uint64_t);

void hknpHBPTreeVsTreeTask_getName(int64_t argument1,uint64_t argument2)
{
  int64_t value1;
  int64_t value2;

  value2 = (int64_t)(*(int *)(argument1 + 0x18) * 2);
  value1 = *(int64_t *)(*(int64_t *)(*(int64_t *)(argument1 + 0x10) + 8) + 0x68);
  hkStringBuf_printf((uint64_t)(argument2), (uint64_t)("Broad phase: Collide layers %i vs %i"), (uint64_t)(*(uint32_t *)(value1 + value2 * 4)), (uint64_t)(*(uint32_t *)(value1 + 4 + value2 * 4)));
  return;
}
}   // namespace f4m_14191caa0

// @f4 0x14191cac0
// hknpHBPUpdateDirtyBodiesTask::getName   hknphybridbroadphasetasks.cpp:34
namespace f4m_14191cad0 {
void hkStringBuf_op_assign(void*, const char*);

void hknpHBPUpdateDirtyBodiesTask_getName(void* apArg1, void* apArg2)
{
    hkStringBuf_op_assign(apArg2, "Broad phase: Update dirty bodies");
}
}   // namespace f4m_14191cad0

// @f4 0x14191cad0
// hknpHBPUpdateTreeTask::getName   hknphybridbroadphasetasks.cpp:69
namespace f4m_14191cae0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

void hkStringBuf_printf(void*, const char*, int);

void hknpHBPUpdateTreeTask_getName(Object* apArg1, void* apArg2)
{
    hkStringBuf_printf(apArg2, "Broad phase: Update layer %i", apArg1->m18);
}
}   // namespace f4m_14191cae0

// @f4 0x14191caf0
// hkArrayBase<`anonymous namespace'::TreePairState>::getSize   hkarray.inl:41
namespace f4m_14191cb00 {
// src: PC_PDB_2019 0x14191cb00  int hkArrayBase<`anonymous namespace'::TreeState>::hkArrayBase_getSize() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int hkArrayBase_getSize() const;
};

int hkArrayBase::hkArrayBase_getSize() const
{
    return size;
}
}   // namespace f4m_14191cb00

// @f4 0x14191cb00
// hkArrayBase<`anonymous namespace'::TreeState>::getSize   hkarray.inl:41
namespace f4m_14191cb10 {
// src: PC_PDB_2019 0x14191cb10  int hkArrayBase<`anonymous namespace'::TreeState>::hkArrayBase_getSize_2() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int hkArrayBase_getSize_2() const;
};

int hkArrayBase::hkArrayBase_getSize_2() const
{
    return size;
}
}   // namespace f4m_14191cb10

// @f4 0x14191cb10
// hkArray<`anonymous namespace'::TreePairState,hkContainerTempAllocator>::reserve   hkarray.h:346
namespace f4m_14191cb20 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerTempAllocator_s_alloc;
struct Alloc_14191cb20 {
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};
struct Elem_14191cb20 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x14191cb20
template <>
hkResult hkArray<Elem_14191cb20, Alloc_14191cb20>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_14191cb20::get(), this, newCap, static_cast<int>(sizeof(Elem_14191cb20)));
    }
    return hkResult(0);
}
}   // namespace f4m_14191cb20

// @f4 0x14191cb70
// hkArray<`anonymous namespace'::TreeState,hkContainerTempAllocator>::reserve   hkarray.h:346
namespace f4m_14191cb80 {
struct HashSlot_141917320;
struct HashTable_141917320;

struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

extern void* hkContainerTempAllocator_s_alloc;
void hkArrayUtil_reserve(HashSlot_141917320*,void*,HashTable_141917320*,int,int);

HashSlot* hkArray_reserve(HashTable* table, HashSlot* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141917320*)slot, &hkContainerTempAllocator_s_alloc, (HashTable_141917320*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_14191cb80

#include "f4_common.h"
#include <cstdint>

// @f4 0x141de7a70
// finishLoadedObjecthkIntRealPair   hksetreflection.cpp:68
namespace f4m_141de7a80 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkIntRealPair_f() {
}
}   // namespace f4m_141de7a80

// @f4 0x141de7a80
// cleanupLoadedObjecthkIntRealPair   hksetreflection.cpp:74
namespace f4m_141de7a90 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkIntRealPair_f() {
}
}   // namespace f4m_141de7a90

// @f4 0x141de7a90
// finishLoadedObjecthkSetIntFloatPair   hksetreflection.cpp:118
namespace f4m_141de7aa0 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkSetIntFloatPair_f() {
}
}   // namespace f4m_141de7aa0

// @f4 0x141de7aa0
// cleanupLoadedObjecthkSetIntFloatPair   hksetreflection.cpp:124
namespace f4m_141de7ab0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de7ab0)

struct hkMemoryAllocator_141de7ab0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141de7ab0 {
    uint64_t f;
};

template <typename T>
struct hkArray_141de7ab0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141de7ab0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141de7ab0<Elem_141de7ab0>;
}   // namespace f4m_141de7ab0

// @f4 0x141de7b10
// finishLoadedObjecthkSetUint32   hksetreflection.cpp:168
namespace f4m_141de7b20 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkSetUint32_f() {
}
}   // namespace f4m_141de7b20

// @f4 0x141de7b20
// cleanupLoadedObjecthkSetUint32   hksetreflection.cpp:174
namespace f4m_141de7b30 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkSetUint32 {
    uint32_t* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    void clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int32_t>(sizeof(uint32_t)));
        }
        m_data = nullptr;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000);
    }

    ~hkSetUint32() {
        clearAndDeallocate(hkContainerHeapAllocator_s_alloc);
    }
};

// src: PC_PDB_2019 0x141de7b30
void cleanupLoadedObjecthkSetUint32(void* p) {
    static_cast<hkSetUint32*>(p)->~hkSetUint32();
}
}   // namespace f4m_141de7b30

// @f4 0x141de7b90
// finishLoadedObjecthkSetUint64   hksetreflection.cpp:218
namespace f4m_141de7ba0 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkSetUint64_f() {
}
}   // namespace f4m_141de7ba0

// @f4 0x141de7ba0
// cleanupLoadedObjecthkSetUint64   hksetreflection.cpp:224
namespace f4m_141de7bb0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de7bb0)

struct hkMemoryAllocator_141de7bb0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141de7bb0 {
    uint64_t f;
};

template <typename T>
struct hkArray_141de7bb0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141de7bb0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141de7bb0<Elem_141de7bb0>;
}   // namespace f4m_141de7bb0

// @f4 0x141de7c10
// finishLoadedObjecthkSethkIntRealPairhkContainerHeapAllocatorhkMapOperationshkIntRealPair   hksetreflection.cpp:271
namespace f4m_141de7c20 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkSethkIntRealPairhkContainerHeapAllocatorhkMapOperationshkIntRealPair_f() {
}
}   // namespace f4m_141de7c20

// @f4 0x141de7c20
// cleanupLoadedObjecthkSethkIntRealPairhkContainerHeapAllocatorhkMapOperationshkIntRealPair   hksetreflection.cpp:277
namespace f4m_141de7c30 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de7c30)

struct hkMemoryAllocator_141de7c30 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141de7c30 {
    uint64_t f;
};

template <typename T>
struct hkArray_141de7c30 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141de7c30*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141de7c30<Elem_141de7c30>;
}   // namespace f4m_141de7c30

// @f4 0x141de7c90
// finishLoadedObjecthkSetunsignedinthkContainerHeapAllocatorhkMapOperationsunsignedint   hksetreflection.cpp:324
namespace f4m_141de7ca0 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkSetunsignedinthkContainerHeapAllocatorhkMapOperationsunsignedint_f() {
}
}   // namespace f4m_141de7ca0

// @f4 0x141de7ca0
// cleanupLoadedObjecthkSetunsignedinthkContainerHeapAllocatorhkMapOperationsunsignedint   hksetreflection.cpp:330
namespace f4m_141de7cb0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de7cb0)

struct hkMemoryAllocator_141de7cb0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141de7cb0 {
    uint32_t f;
};

template <typename T>
struct hkArray_141de7cb0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141de7cb0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141de7cb0<Elem_141de7cb0>;
}   // namespace f4m_141de7cb0

// @f4 0x141de7d10
// finishLoadedObjecthkSetunsignedlonglonghkContainerHeapAllocatorhkMapOperationsunsignedlonglong   hksetreflection.cpp:377
namespace f4m_141de7d20 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkSetunsignedlonglonghkContainerHeapAllocatorhkMapOperationsunsignedlong() {
}
}   // namespace f4m_141de7d20

// @f4 0x141de7d20
// cleanupLoadedObjecthkSetunsignedlonglonghkContainerHeapAllocatorhkMapOperationsunsignedlonglong   hksetreflection.cpp:383
namespace f4m_141de7d30 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de7d30)

struct hkMemoryAllocator_141de7d30 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141de7d30 {
    uint64_t f;
};

template <typename T>
struct hkArray_141de7d30 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141de7d30*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141de7d30<Elem_141de7d30>;
}   // namespace f4m_141de7d30

// @f4 0x141de7e40
// hkArray<hkIntRealPair,hkContainerHeapAllocator>::~hkArray<hkIntRealPair,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141de7e50 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de7e50)

struct hkMemoryAllocator_141de7e50 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141de7e50 {
    uint64_t f;
};

template <typename T>
struct hkArray_141de7e50 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141de7e50*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141de7e50<Elem_141de7e50>;
}   // namespace f4m_141de7e50

// @f4 0x141de7eb0
// hkSet<unsigned int,hkContainerHeapAllocator,hkMapOperations<unsigned int> >::~hkSet<unsigned int,hkContainerHeapAllocator,hkMapOperations<unsigned int> >
namespace f4m_141de7ec0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de7ec0)

struct hkMemoryAllocator_141de7ec0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141de7ec0 {
    uint32_t f;
};

template <typename T>
struct hkArray_141de7ec0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141de7ec0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141de7ec0<Elem_141de7ec0>;
}   // namespace f4m_141de7ec0

// @f4 0x141de7f10
// hkSet<hkIntRealPair,hkContainerHeapAllocator,hkMapOperations<hkIntRealPair> >::~hkSet<hkIntRealPair,hkContainerHeapAllocator,hkMapOperations<hkIntRealPair> >
namespace f4m_141de7f20 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de7f20)

struct hkMemoryAllocator_141de7f20 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141de7f20 {
    uint64_t f;
};

template <typename T>
struct hkArray_141de7f20 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141de7f20*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141de7f20<Elem_141de7f20>;
}   // namespace f4m_141de7f20

// @f4 0x141de7f70
// hkSet<unsigned __int64,hkContainerHeapAllocator,hkMapOperations<unsigned __int64> >::~hkSet<unsigned __int64,hkContainerHeapAllocator,hkMapOperations<unsigned __int64> >
namespace f4m_141de7f80 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de7f80)

struct hkMemoryAllocator_141de7f80 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141de7f80 {
    uint64_t f;
};

template <typename T>
struct hkArray_141de7f80 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141de7f80*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141de7f80<Elem_141de7f80>;
}   // namespace f4m_141de7f80

// @f4 0x141de7fd0
// hkSetIntFloatPair::~hkSetIntFloatPair
namespace f4m_141de7fe0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
struct hkIntFloatPair { int m_key; float m_value; };
class hkSetIntFloatPair {
public:
    ~hkSetIntFloatPair();
    hkArray<hkIntFloatPair, hkContainerHeapAllocator> m_elem;   // 00
    int m_numElems;                                              // 10
};

// src: PC_PDB_2019 0x141de7fe0
hkSetIntFloatPair::~hkSetIntFloatPair() {
}
}   // namespace f4m_141de7fe0

// @f4 0x141de8030
// hkSetUint32::~hkSetUint32
namespace f4m_141de8040 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de8040)

struct hkMemoryAllocator_141de8040 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141de8040 {
    uint32_t f;
};

template <typename T>
struct hkArray_141de8040 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141de8040*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141de8040<Elem_141de8040>;
}   // namespace f4m_141de8040

// @f4 0x141de8090
// hkSetUint64::~hkSetUint64
namespace f4m_141de80a0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de80a0)

struct hkMemoryAllocator_141de80a0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141de80a0 {
    uint64_t f;
};

template <typename T>
struct hkArray_141de80a0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141de80a0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141de80a0<Elem_141de80a0>;
}   // namespace f4m_141de80a0

// @f4 0x141de8160
// hkSet<unsigned int,hkContainerHeapAllocator,hkMapOperations<unsigned int> >::operator delete   hkset.h:20
namespace f4m_141de8170 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkSet_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141de8170

// @f4 0x141de81a0
// hkSet<hkIntRealPair,hkContainerHeapAllocator,hkMapOperations<hkIntRealPair> >::operator delete   hkset.h:20
namespace f4m_141de81b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkSet_op_delete_2(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141de81b0

// @f4 0x141de81e0
// hkSet<unsigned __int64,hkContainerHeapAllocator,hkMapOperations<unsigned __int64> >::operator delete   hkset.h:20
namespace f4m_141de81f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkSet_op_delete_3(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141de81f0

// @f4 0x141de8220
// hkSetIntFloatPair::operator delete   hkset.h:163
namespace f4m_141de8230 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkSetIntFloatPair_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141de8230

// @f4 0x141de8260
// hkSetUint32::operator delete   hkset.h:123
namespace f4m_141de8270 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkSetUint32_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141de8270

// @f4 0x141de82a0
// hkSetUint64::operator delete   hkset.h:132
namespace f4m_141de82b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkSetUint64_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141de82b0

// @f4 0x141de82e0
// hkSet<unsigned int,hkContainerHeapAllocator,hkMapOperations<unsigned int> >::`scalar deleting destructor'
namespace f4m_141de82f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target_141de82f0(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(4)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141de82f0

// @f4 0x141de8360
// hkSet<hkIntRealPair,hkContainerHeapAllocator,hkMapOperations<hkIntRealPair> >::`scalar deleting destructor'
namespace f4m_141de8370 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target_141de8370(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(8)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141de8370

// @f4 0x141de83e0
// hkSet<unsigned __int64,hkContainerHeapAllocator,hkMapOperations<unsigned __int64> >::`scalar deleting destructor'
namespace f4m_141de83f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target_141de83f0(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(8)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141de83f0

// @f4 0x141de8460
// hkSetIntFloatPair::`scalar deleting destructor'
namespace f4m_141de8470 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
    virtual void* bufRealloc(void* pold, int oldNumBytes, int& reqNumBytesInOut);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};


extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* m_heap;   // 58
};

template <typename T, typename Allocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkIntRealPair {
    int m_key;
    float m_value;
};
template <typename T>
struct hkMapOperations {
};

template <typename T, typename Allocator, typename Ops>
class hkSet {
public:
    hkArray<T, Allocator> m_elem;   // 00
    int m_numElems;                 // 10
};

class hkSetIntFloatPair : public hkSet<hkIntRealPair, hkContainerHeapAllocator, hkMapOperations<hkIntRealPair> > {
public:
    static void operator delete(void* p, size_t nbytes) { hkMemoryRouter::getInstance().heap().blockFree(p, static_cast<int>(nbytes)); }
    void* hkSetIntFloatPair_scalar_deleting_destructor(unsigned int auiFlags);   // hkSetIntFloatPair::`scalar deleting destructor'
};

// hkSetIntFloatPair's scalar deleting destructor.
void* hkSetIntFloatPair::hkSetIntFloatPair_scalar_deleting_destructor(unsigned int auiFlags) {
    this->~hkSetIntFloatPair();
    if (auiFlags & 1)
        hkSetIntFloatPair::operator delete(this, sizeof(hkSetIntFloatPair));
    return this;
}
}   // namespace f4m_141de8470

// @f4 0x141de84e0
// hkSetUint32::`scalar deleting destructor'
namespace f4m_141de84f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target_141de84f0(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(4)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141de84f0

// @f4 0x141de8560
// hkSetUint64::`scalar deleting destructor'
namespace f4m_141de8570 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target_141de8570(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(8)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141de8570

// @f4 0x141de85e0
// hkArrayBase<hkIntRealPair>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141de85f0 {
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
}   // namespace f4m_141de85f0

// @f4 0x141de8650
// hkArray<hkIntRealPair,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141de8660 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de8660)

struct hkMemoryAllocator_141de8660 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141de8660 {
    uint64_t f;
};

template <typename T>
struct hkArray_141de8660 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141de8660*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141de8660<Elem_141de8660>;
}   // namespace f4m_141de8660

// @f4 0x142b00000
// `dynamic initializer for 'hkIntRealPairClass''   hksetreflection.cpp:58
namespace f4m_142b00010 {
extern const char hkIntRealPairClass_Members[];
extern unsigned char hkIntRealPairClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, int);

void init_hkIntRealPairClass()
{
    hkClass_ctor(hkIntRealPairClass_f, "hkIntRealPair", 0, 8, 0, 0, 0, 0, hkIntRealPairClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b00010

// @f4 0x142b00060
// `dynamic initializer for 'hkSetIntFloatPairClass''   hksetreflection.cpp:108
namespace f4m_142b00070 {
// Havok 2014.1.0 SDK: hkClass::hkClass, Common/Base/Reflection/hkClass.h (constructor parameter list).
void hkClass_ctor(void* classObject, const char* className, const void* parentClass, int objectSizeInBytes,
                   const void* implementedInterfaces, int numImplementedInterfaces, const void* declaredEnums,
                   int numDeclaredEnums, const void* declaredMembers, int numDeclaredMembers, const void* defaults,
                   const void* attributes, uint32_t flags, uint32_t version);

extern char hkSetIntFloatPairClass_f;
extern char hkSethkIntRealPairhkContainerHeapAllocatorhkMapOperationshkIntRealPairClass_f;

void init_hkSetIntFloatPairClass() {
    hkClass_ctor(&hkSetIntFloatPairClass_f, "hkSetIntFloatPair", &hkSethkIntRealPairhkContainerHeapAllocatorhkMapOperationshkIntRealPairClass_f, 0x18, nullptr, 0, nullptr, 0, nullptr, 0,
                  nullptr, nullptr, 0, 0);
}
}   // namespace f4m_142b00070

// @f4 0x142b000c0
// `dynamic initializer for 'hkSetUint32Class''   hksetreflection.cpp:158
namespace f4m_142b000d0 {
extern unsigned char hkSetUint32Class_f[];
extern unsigned char hkSetunsignedinthkContainerHeapAllocatorhkMapOperationsunsignedintClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkSetUint32Class()
{
    hkClass_ctor(hkSetUint32Class_f, "hkSetUint32", hkSetunsignedinthkContainerHeapAllocatorhkMapOperationsunsignedintClass_f, 24, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b000d0

// @f4 0x142b00120
// `dynamic initializer for 'hkSetUint64Class''   hksetreflection.cpp:208
namespace f4m_142b00130 {
extern unsigned char hkSetUint64Class_f[];
extern unsigned char hkSetunsignedlonglonghkContainerHeapAllocatorhkMapOperationsunsignedlonglongClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkSetUint64Class()
{
    hkClass_ctor(hkSetUint64Class_f, "hkSetUint64", hkSetunsignedlonglonghkContainerHeapAllocatorhkMapOperationsunsignedlonglongClass_f, 24, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b00130

// @f4 0x142b00180
// `dynamic initializer for 'hkSethkIntRealPairhkContainerHeapAllocatorhkMapOperationshkIntRealPairClass''   hksetreflection.cpp:265
namespace f4m_142b00190 {
extern unsigned char hkSet_Members[];
extern unsigned char hkSethkIntRealPairhkContainerHeapAllocatorhkMapOperationshkIntRealPairClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkSethkIntRealPairhkContainerHeapAllocatorhkMapOperationshkIntRealPairClass()
{
    hkClass_ctor(hkSethkIntRealPairhkContainerHeapAllocatorhkMapOperationshkIntRealPairClass_f, "hkSethkIntRealPairhkContainerHeapAllocatorhkMapOperationshkIntRealPair", 0, 24, 0, 0, 0, 0, hkSet_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b00190

// @f4 0x142b001e0
// `dynamic initializer for 'hkSetunsignedinthkContainerHeapAllocatorhkMapOperationsunsignedintClass''   hksetreflection.cpp:318
namespace f4m_142b001f0 {
extern unsigned char hkSet_Members_2[];
extern unsigned char hkSetunsignedinthkContainerHeapAllocatorhkMapOperationsunsignedintClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkSetunsignedinthkContainerHeapAllocatorhkMapOperationsunsignedintClass()
{
    hkClass_ctor(hkSetunsignedinthkContainerHeapAllocatorhkMapOperationsunsignedintClass_f, "hkSetunsignedinthkContainerHeapAllocatorhkMapOperationsunsignedint", 0, 24, 0, 0, 0, 0, hkSet_Members_2, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b001f0

// @f4 0x142b00240
// `dynamic initializer for 'hkSetunsignedlonglonghkContainerHeapAllocatorhkMapOperationsunsignedlonglongClass''   hksetreflection.cpp:371
namespace f4m_142b00250 {
extern unsigned char hkSet_Members_3[];
extern unsigned char hkSetunsignedlonglonghkContainerHeapAllocatorhkMapOperationsunsignedlonglongClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkSetunsignedlonglonghkContainerHeapAllocatorhkMapOperationsunsignedlonglongClass()
{
    hkClass_ctor(hkSetunsignedlonglonghkContainerHeapAllocatorhkMapOperationsunsignedlonglongClass_f, "hkSetunsignedlonglonghkContainerHeapAllocatorhkMapOperationsunsignedlonglong", 0, 24, 0, 0, 0, 0, hkSet_Members_3, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b00250

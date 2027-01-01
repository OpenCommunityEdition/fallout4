#include "f4_common.h"
#include <cstdint>
#include <new>

// @f4 0x1419c1220
// hkbnpRagdollRigidBodyController::hkbnpRagdollRigidBodyController   hkbnpragdollrigidbodycontroller.cpp:35
namespace f4m_1419c1230 {
typedef uint64_t code_t(...);
typedef void * __restrict LPVOID;

extern int hkMemoryRouter_s_memoryRouter;
extern int64_t PTR_FUN_142de9d30;
extern uint64_t PTR_FUN_142de9d60;
extern uint64_t PTR_PTR_14382a4d0;
extern "C" __declspec(dllimport) uint64_t TlsGetValue(...);
void hkArrayUtil_reserve(uint64_t, uint64_t, uint64_t, int, uint32_t) throw();
int64_t hkbnpRagdollInterface_getPhysicsInterface(int64_t a1);
void hknpRagdollKeyFrameHierarchyUtility_initialize(int64_t * __restrict a1, uint64_t) throw();
uint64_t *
hknpRagdollKeyFrameHierarchyController_ctor(uint64_t * __restrict a1,uint64_t a2,uint64_t a3,uint8_t a4);

uint64_t * hkbnpRagdollRigidBodyController_ctor(uint64_t *a1,int64_t a2)
{
  uint64_t l2;
  uint32_t i4;
  uint64_t u3;
  int i1;
  int i5;
  int64_t l7;
  uint64_t *pu9;
  uint32_t u6;
  LPVOID pv8;
  uint8_t h8 [8];
  
  *a1 = (uint64_t)(&PTR_FUN_142de9d30);
  *(uint32_t *)(1 + a1) = 0xffff0001;
  l2 = *(int64_t *)(0x18 + a2);
  l7 = hkbnpRagdollInterface_getPhysicsInterface(a2);
  u3 = *(uint64_t *)(0x18 + l7);
  pv8 = (LPVOID)(TlsGetValue(hkMemoryRouter_s_memoryRouter));
  pu9 = (uint64_t *) (**(code_t **)(**(int64_t **)(0x58 + (int64_t)pv8) + 8)) (*(uint64_t **)(0x58 + (int64_t)pv8),0xe0u);
  if (!((uint64_t *)0x0 == pu9)) {
    hknpRagdollKeyFrameHierarchyController_ctor(pu9,l2,u3,0);
    *pu9 = (uint64_t)(&PTR_FUN_142de9d60);
  } else {
    pu9 = (uint64_t *)0x0;
  }
  a1[2] = (int64_t)(pu9);
  i1 = *(int *)(*(int64_t *)(l2 + 0x40) + 0x30);
  u6 = *(uint32_t *)(0xcc + (int64_t)pu9) & 0x3fffffff;
  if ((int)u6 < i1) {
    i5 = u6 * 2;
    i4 = i1;
    if (i1 < i5) {
      i4 = i5;
    }
    hkArrayUtil_reserve((uint64_t)(h8),(uint64_t)(&PTR_PTR_14382a4d0),(int64_t)(0x18 + pu9),i4,0x40);
  }
  *(int32_t *)(pu9 + 25) = i1;
  auto t1 = *(2 + a1);
  *(uint64_t *)(0xb8 + (t1)) = *(pu9 + 0x18);
  hknpRagdollKeyFrameHierarchyUtility_initialize((int64_t *)(0x50 + a1[2]),pu9[0x18]);
  return a1;
}
}   // namespace f4m_1419c1230

// @f4 0x1419c1330
// hkbnpRagdollRigidBodyController::~hkbnpRagdollRigidBodyController   hkbnpragdollrigidbodycontroller.cpp:69
namespace f4m_1419c1340 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0(int);
};

extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142de9d30[];

void* hkbnpRagdollRigidBodyController_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142de9d30;
    if (apArg1->m10 != 0)
    {
        apArg1->m10->vf0(1);
    }
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_1419c1340

// @f4 0x1419c17c0
// `anonymous namespace'::RagdollKeyFrameHierarchyController::RagdollKeyFrameHierarchyController   hkbnpragdollrigidbodycontroller.cpp:30
namespace f4m_1419c17d0 {
struct Object;

struct Object
{
	void** pVtable;
};

extern void* DAT_142de9d60[];
void hknpRagdollKeyFrameHierarchyController_ctor(Object*, unsigned __int64, unsigned __int64, unsigned int);

Object* RagdollKeyFrameHierarchyController_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	hknpRagdollKeyFrameHierarchyController_ctor(apThis, auiArg1, auiArg2, 0);
	apThis->pVtable = DAT_142de9d60;
	return apThis;
}
}   // namespace f4m_1419c17d0

// @f4 0x1419c1b20
// `anonymous namespace'::RagdollKeyFrameHierarchyController::`scalar deleting destructor'
namespace f4m_1419c1b30 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;

// Per-thread block allocator interface.
class BlockAllocator
{
public:
    virtual ~BlockAllocator();
    virtual void* Allocate(uint32_t size);
    virtual void Free(void* memory, uint32_t size);
};

// Per-thread state; the allocator is at 0x58.
struct ThreadState
{
    uint8_t unknown00[0x58];
    BlockAllocator* allocator;  // 0x58
};

// keyframe hierarchy controller whose allocation size is recorded at 0x0a (0xffff means the default 0xe0 bytes).
struct KeyFrameController
{
    void* vtable;
    uint16_t unknown08;
    uint16_t allocSize;  // 0x0a

    KeyFrameController* RagdollKeyFrameHierarchyController_scalar_deleting_destructor(uint32_t flags);
};

void hknpRagdollKeyFrameHierarchyController_dtor(KeyFrameController* controller);

// Deleting destructor: destroys the controller and returns it to the thread's allocator.
KeyFrameController* KeyFrameController::RagdollKeyFrameHierarchyController_scalar_deleting_destructor(uint32_t flags)
{
    hknpRagdollKeyFrameHierarchyController_dtor(this);
    if (flags & 1)
    {
        uint32_t size = allocSize == 0xFFFF ? 0xe0 : allocSize;
        ThreadState* state = static_cast<ThreadState*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        state->allocator->Free(this, size);
    }
    return this;
}
}   // namespace f4m_1419c1b30

// @f4 0x1419c1cf0
// hkArrayBase<hknpRagdollKeyFrameHierarchyUtility::ControlData>::_expandBy   hkarray.inl:351
namespace f4m_1419c1d00 {
class hkMemoryAllocator;

// src: reasoned name
struct hkResult
{
    hkResult() {}

    int m_enum; // src: reasoned name
};

class hkArrayUtil
{
public:
    // src: PC_PDB_2019 0x1414d7140
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};

// src: reasoned name
template <class T>
class hkArrayBase
{
public:
    // src: reasoned name
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: reasoned name
    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        if (getCapacity() < n)
        {
            int cap2 = 2 * getCapacity();
            int newSize = n < cap2 ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    T* _expandBy(hkMemoryAllocator& alloc, int n);

    T* m_data;              // src: reasoned name
    int m_size;             // src: reasoned name
    int m_capacityAndFlags; // src: reasoned name
};

class hknpRagdollKeyFrameHierarchyUtility
{
public:
    // src: reasoned name
    struct ControlData
    {
        ControlData()
            : m_hierarchyGain(0.17f),
              m_velocityDamping(0.0f),
              m_accelerationGain(1.0f),
              m_velocityGain(0.6f),
              m_positionGain(0.05f),
              m_positionMaxLinearVelocity(1.4f),
              m_positionMaxAngularVelocity(1.8f),
              m_snapGain(0.1f),
              m_snapMaxLinearVelocity(0.3f),
              m_snapMaxAngularVelocity(0.3f),
              m_snapMaxLinearDistance(0.03f),
              m_snapMaxAngularDistance(0.1f)
        {
        }

        float m_hierarchyGain;              // src: reasoned name
        float m_velocityDamping;            // src: reasoned name
        float m_accelerationGain;           // src: reasoned name
        float m_velocityGain;               // src: reasoned name
        float m_positionGain;               // src: reasoned name
        float m_positionMaxLinearVelocity;  // src: reasoned name
        float m_positionMaxAngularVelocity; // src: reasoned name
        float m_snapGain;                   // src: reasoned name
        float m_snapMaxLinearVelocity;      // src: reasoned name
        float m_snapMaxAngularVelocity;     // src: reasoned name
        float m_snapMaxLinearDistance;      // src: reasoned name
        float m_snapMaxAngularDistance;     // src: reasoned name
    };
};
// src: PC_PDB_2019 0x1419c1d00
template <class T>
T* hkArrayBase<T>::_expandBy(hkMemoryAllocator& alloc, int n)
{
    int oldSize = m_size;
    _reserve(alloc, oldSize + n);
    T* p = m_data + m_size;
    for (int i = 0; i < n; i++)
    {
        new (p + i) T;
    }
    m_size += n;
    return m_data + oldSize;
}
template hknpRagdollKeyFrameHierarchyUtility::ControlData* hkArrayBase<hknpRagdollKeyFrameHierarchyUtility::ControlData>::_expandBy(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_1419c1d00

// @f4 0x1419c2040
// hkArray<hknpRagdollKeyFrameHierarchyUtility::ControlData,hkContainerHeapAllocator>::expandBy   hkarray.h:352
namespace f4m_1419c2050 {
class hkPlacementNewArg;
inline void* operator new(size_t, hkPlacementNewArg* p) throw() { return p; }
inline void operator delete(void*, hkPlacementNewArg*) throw() {}

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template<typename T>
    T* _bufAlloc(int& reqNumInOut)
    {
        const int SIZE_ELEM = sizeof(T);
        int n = reqNumInOut * SIZE_ELEM;
        void* p = bufAlloc(n);
        reqNumInOut = n / SIZE_ELEM;
        return static_cast<T*>(p);
    }
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator hkContainerHeapAllocator_s_alloc;
};

struct hkContainerTempAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerTempAllocator_s_alloc; }

    // hkContainerTempAllocator::s_alloc
    static Allocator hkContainerTempAllocator_s_alloc;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elemSize);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);
};

class hknpRagdollKeyFrameHierarchyUtility
{
public:
    struct ControlData
    {
        ControlData()
            : m_hierarchyGain(0.17f), m_velocityDamping(0.0f), m_accelerationGain(1.0f), m_velocityGain(0.6f), m_positionGain(0.05f),
              m_positionMaxLinearVelocity(1.4f), m_positionMaxAngularVelocity(1.8f), m_snapGain(0.1f), m_snapMaxLinearVelocity(0.3f),
              m_snapMaxAngularVelocity(0.3f), m_snapMaxLinearDistance(0.03f), m_snapMaxAngularDistance(0.1f)
        {
        }

        float m_hierarchyGain;
        float m_velocityDamping;
        float m_accelerationGain;
        float m_velocityGain;
        float m_positionGain;
        float m_positionMaxLinearVelocity;
        float m_positionMaxAngularVelocity;
        float m_snapGain;
        float m_snapMaxLinearVelocity;
        float m_snapMaxAngularVelocity;
        float m_snapMaxLinearDistance;
        float m_snapMaxAngularDistance;
    };
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

    // (Havok declares these HK_FORCE_INLINE.)
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }

    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
            new (reinterpret_cast<hkPlacementNewArg*>(t + i)) T;
    }

    __forceinline hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            const int cap2 = 2 * capacity;
            const int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
        return HK_SUCCESS;
    }

    __forceinline void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        destruct(m_data + n, m_size - n);
        construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkArray() {}

    __forceinline hkArray(const hkArray& a) : hkArrayBase<T>()
    {
        int n = a.getSize();
        const int size = n;
        T* p = n ? Allocator::get(this).template _bufAlloc<T>(n) : 0;
        this->m_data = p;
        this->m_size = size;
        this->m_capacityAndFlags = n ? n : int(hkArrayBase<T>::DONT_DEALLOCATE_FLAG);
        hkArrayBase<T>::copy(p, a.m_data, size);
    }

    __forceinline ~hkArray() { releaseMemory(); }

    __forceinline void releaseMemory()
    {
        this->m_size = 0;
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get(this).bufFree(this->m_data, this->getCapacity() * int(sizeof(T)));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    // Appends n default-constructed elements; returns the first of them.
    // src: PC_PDB_2019 0x1419c2050
    T* expandBy(int n)
    {
        const int oldsize = this->m_size;
        this->_reserve(Allocator::get(this), oldsize + n);
        hkArrayBase<T>::construct(this->m_data + this->m_size, n);
        this->m_size += n;
        return this->m_data + oldsize;
    }
};

template hknpRagdollKeyFrameHierarchyUtility::ControlData* hkArray<hknpRagdollKeyFrameHierarchyUtility::ControlData, hkContainerHeapAllocator>::expandBy(int n);
}   // namespace f4m_1419c2050

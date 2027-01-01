#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141fa0210
// hkaFootstepAnalysisInfo::hkaFootstepAnalysisInfo   hkafootstepanalysisinfo.cpp:62
namespace f4m_141fa0220 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ea9ef8[];

Object* hkaFootstepAnalysisInfo_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142ea9ef8;
    return apArg1;
}
}   // namespace f4m_141fa0220

// @f4 0x141fa0760
// hkaFootstepAnalysisInfoContainer::~hkaFootstepAnalysisInfoContainer   hkafootstepanalysisinfo.cpp:18
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_141fa0770 {
#define HK_FORCE_INLINE __forceinline

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes) throw();
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// src: Havok (hkBaseObject)
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

// src: Havok (hkReferencedObject, reduced: 16-bit reference count in the low half of the word at +8, memory size
// and flags in the high half; a size of 0 marks an object that is never freed)
class hkReferencedObject : public hkBaseObject
{
public:
    virtual ~hkReferencedObject() {}
    virtual void Unk01();
    virtual void Unk02();
    virtual void deleteThisReferencedObject() const throw();   // slot 3

    void removeReference() const
    {
        if (m_memSizeAndFlags != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_countAndSize;
                newValue = ((oldValue - 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable volatile long m_countAndSize;   // 08
        struct
        {
            short m_referenceCount;             // 08
            unsigned short m_memSizeAndFlags;   // 0a
        };
    };
};

// src: Havok (hkRefPtr<T>)
template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// src: Havok (hkArrayUtil)
struct hkArrayUtil
{
    template <class T>
    static HK_FORCE_INLINE void destruct(T* t, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
};

// src: Havok (hkArray<T, Allocator>)
template <class T, class Allocator>
class hkArray
{
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };

    HK_FORCE_INLINE ~hkArray()
    {
        clearAndDeallocate();
    }

    HK_FORCE_INLINE void clearAndDeallocate()
    {
        hkArrayUtil::destruct<T>(m_data, m_size);
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            Allocator().get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;                  // 00
    int m_size;                 // 08
    int m_capacityAndFlags;     // 0c
};

class hkaFootstepAnalysisInfo : public hkReferencedObject
{
};

// src: PC_PDB_2019 (hkaFootstepAnalysisInfoContainer)
class hkaFootstepAnalysisInfoContainer : public hkReferencedObject
{
public:
    virtual ~hkaFootstepAnalysisInfoContainer() throw();

    hkArray<hkRefPtr<hkaFootstepAnalysisInfo>, hkContainerHeapAllocator> m_previewInfo;   // 10
};

// src: PC_PDB_2019 0x141fa0770
hkaFootstepAnalysisInfoContainer::~hkaFootstepAnalysisInfoContainer() throw()
{
}
}   // namespace f4m_141fa0770
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141fa0aa0
// hkArray<float,hkContainerHeapAllocator>::hkArray<float,hkContainerHeapAllocator>   hkarray.inl:552
namespace f4m_141fa0ab0 {
class hkPlacementNewArg;
inline void* operator new(size_t, hkPlacementNewArg* p) throw() { return p; }
inline void operator delete(void*, hkPlacementNewArg*) throw() {}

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

    // (Havok declares these HK_FORCE_INLINE.)
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
            new (reinterpret_cast<hkPlacementNewArg*>(t + i)) T;
    }

    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            new (reinterpret_cast<hkPlacementNewArg*>(t + i)) T(tcopy);
    }

    static __forceinline void constructWithCopyPod(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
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

    // Array of n copies of t.
    // src: PC_PDB_2019 0x141fa0ab0
    hkArray(int n, const T& t)
    {
        const int size = n;
        T* p = n ? Allocator::get(this).template _bufAlloc<T>(n) : 0;
        this->m_data = p;
        this->m_size = size;
        this->m_capacityAndFlags = n ? n : int(hkArrayBase<T>::DONT_DEALLOCATE_FLAG);
        hkArrayBase<T>::constructWithCopyPod(p, size, t);
    }
};

template hkArray<float, hkContainerHeapAllocator>::hkArray(int n, const float& t);
}   // namespace f4m_141fa0ab0

// @f4 0x141fa0d20
// hkaFootstepAnalysisInfo::`scalar deleting destructor'
namespace f4m_141fa0d30 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkaFootstepAnalysisInfo_dtor(void* self);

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

hkObj* target_141fa0d30(hkObj* self, uint32_t flags) {
    hkaFootstepAnalysisInfo_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xd0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141fa0d30

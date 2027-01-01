#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x141a61120
// hkaAnimation::samplePartialTracks   hkaanimation.cpp:125
namespace f4m_141a61130 {
// Havok hkLocalBuffer (Common/Base/Container/LocalArray/hkLocalBuffer.h): a stack (LIFO) allocated scratch buffer.
template <typename T>
class hkLocalBuffer
{
public:
    inline hkLocalBuffer(int capacity) : m_capacity(capacity)
    {
        m_p = hkAllocateStack<T>(capacity, "hkLocalBuffer");
    }
    inline ~hkLocalBuffer()
    {
        hkDeallocateStack<T>(m_p, m_capacity);
    }

    inline T& operator[](int i) { return m_p[i]; }
    inline T* begin() { return m_p; }

protected:
    T* m_p;
    int m_capacity;
};

class hkaAnimatedReferenceFrame;
class hkaAnnotationTrack;

class hkaAnimation : public hkReferencedObject
{
public:
    virtual void sampleTracks(hkReal time, hkQsTransformf* transformTracksOut, hkReal* floatTracksOut) const = 0;
    virtual void samplePartialTracks(hkReal time, hkUint32 maxNumTransformTracks, hkQsTransformf* transformTracksOut, hkUint32 maxNumFloatTracks, hkReal* floatTracksOut) const;

    int m_type;                                     // 0x10
    hkReal m_duration;                              // 0x14
    int m_numberOfTransformTracks;                  // 0x18
    int m_numberOfFloatTracks;                      // 0x1c
    hkRefPtr<const hkaAnimatedReferenceFrame> m_extractedMotion;    // 0x20
    hkArray<hkaAnnotationTrack> m_annotationTracks; // 0x28
};

// src: PC_PDB_2019 0x141a61130
void hkaAnimation::samplePartialTracks(hkReal time, hkUint32 maxNumTransformTracks, hkQsTransformf* transformTracksOut, hkUint32 maxNumFloatTracks, hkReal* floatTracksOut) const
{
    hkLocalBuffer<hkQsTransformf> allTransforms(m_numberOfTransformTracks);
    hkLocalBuffer<hkReal> allFloats(m_numberOfFloatTracks);

    sampleTracks(time, allTransforms.begin(), allFloats.begin());

    hkString::memCpy16(transformTracksOut, allTransforms.begin(), maxNumTransformTracks * (sizeof(hkQsTransformf) / 16));
    hkString::memCpy4(floatTracksOut, allFloats.begin(), maxNumFloatTracks);
}
}   // namespace f4m_141a61130

// @f4 0x141a61670
// hkaAnimation::hkaAnimation   hkaanimation.cpp:14
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_141a61680 {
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
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    // The stack, temp and solver allocators before the heap.  src: reasoned
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject() const;

    hkReferencedObject(const hkReferencedObject&) : m_memSizeAndRefCount(0xffff0001) {}

    // Havok objects come from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }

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
    // Drops one reference.  src: reasoned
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
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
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

class hkbVariableBindingSet : public hkReferencedObject {
};
// An object whose properties can be bound to behavior variables.  src: modding community (Buffout 4 PDB)
class hkbBindable : public hkReferencedObject {
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;  // +10
    uint8_t m_cachedBindables[0x10];                       // +18
    bool m_areBindablesCached;                             // +28
    bool m_hasEnableChanges;                               // +29
};
// A node of a behavior graph.  src: modding community (Buffout 4 PDB)
class hkbNode : public hkbBindable {
protected:
    // src: PC_PDB_2019 (bound name)
    hkbNode(const hkbNode& other);
public:
    uint64_t m_userData;    // +30
    const char* m_name;     // +38
    uint8_t pad40[0x10];
};
// A node that changes the pose or the character.  src: modding community (Buffout 4 PDB)
class hkbModifier : public hkbNode {
protected:
    hkbModifier(const hkbModifier& other) : hkbNode(other), m_enable(other.m_enable) {}
public:
    bool m_enable;          // +50
};
// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    HK_FORCE_INLINE hkVector4f() {}
    HK_FORCE_INLINE hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    HK_FORCE_INLINE void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};
// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    // Assigns the overlapping elements and copy-constructs the rest.  src: reasoned
    HK_FORCE_INLINE hkArray& operator=(const hkArray& a)
    {
        const int n = a.m_size;
        const int oldSize = m_size;
        const int numAssigned = n > oldSize ? oldSize : n;
        if (getCapacity() < n) {
            int capacity = 2 * getCapacity();
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n < capacity ? capacity : n, sizeof(T));
        }
        destruct(m_data + n, oldSize - n);
        copy(m_data, a.m_data, numAssigned);
        copyConstruct(m_data + numAssigned, a.m_data + numAssigned, n - numAssigned);
        m_size = n;
        return *this;
    }
    static HK_FORCE_INLINE void destruct(T* p, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    static HK_FORCE_INLINE void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }
    static HK_FORCE_INLINE void copyConstruct(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            new (dst + i) T(src[i]);
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
// Havok's one-byte boolean.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    HK_FORCE_INLINE operator bool() const { return m_bool != 0; }
    char m_bool;
};
// The annotations of one track of an animation.  src: PC_PDB_2019 (class name)
class hkaAnnotationTrack {
public:
    // src: PC_PDB_2019 (bound name)
    hkaAnnotationTrack(const hkaAnnotationTrack& other);
    // src: PC_PDB_2019 (bound name)
    ~hkaAnnotationTrack();
    // src: PC_PDB_2019 (bound name)
    hkaAnnotationTrack& operator=(const hkaAnnotationTrack& other);
    uint8_t pad00[0x18];
};
class hkaAnimatedReferenceFrame : public hkReferencedObject {
};
// Havok's enum stored in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    STORAGE m_storage;
};

// The base of Havok animations.  src: PC_PDB_2019 (class name, field names and types of 0x141a61680)
class hkaAnimation : public hkReferencedObject {
public:
    enum AnimationType {
        HK_UNKNOWN_ANIMATION = 0,
        HK_INTERLEAVED_ANIMATION,
        HK_MIRRORED_ANIMATION,
        HK_SPLINE_COMPRESSED_ANIMATION,
        HK_QUANTIZED_COMPRESSED_ANIMATION,
        HK_PREDICTIVE_COMPRESSED_ANIMATION,
        HK_REFERENCE_POSE_ANIMATION
    };

    // src: PC_PDB_2019 0x141a61680
    hkaAnimation(const hkaAnimation& that);

    hkEnum<AnimationType, int> m_type;                                         // +10
    float m_duration;                                                          // +14
    int m_numberOfTransformTracks;                                             // +18
    int m_numberOfFloatTracks;                                                 // +1C
    hkRefPtr<const hkaAnimatedReferenceFrame> m_extractedMotion;               // +20
    hkArray<hkaAnnotationTrack, hkContainerHeapAllocator> m_annotationTracks;  // +28
};

// src: PC_PDB_2019 0x141a61680
hkaAnimation::hkaAnimation(const hkaAnimation& that) : hkReferencedObject(that)
{
    m_type = that.m_type;
    m_duration = that.m_duration;
    m_numberOfTransformTracks = that.m_numberOfTransformTracks;
    m_numberOfFloatTracks = that.m_numberOfFloatTracks;
    m_extractedMotion = that.m_extractedMotion;
    m_annotationTracks = that.m_annotationTracks;
}
}   // namespace f4m_141a61680
#pragma pop_macro("HK_FORCE_INLINE")

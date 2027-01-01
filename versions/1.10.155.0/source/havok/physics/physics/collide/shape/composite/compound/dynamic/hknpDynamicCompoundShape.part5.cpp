#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include <xmmintrin.h>
#include <cstdint>
#include <emmintrin.h>
#include "havok_base.h"

// @f4 0x14165ccd0
// hknpDynamicCompoundShape::operator delete   hknpdynamiccompoundshape.h:28
namespace f4m_14165cce0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hknpDynamicCompoundShape_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_14165cce0

// @f4 0x14165cdc0
// hknpShapeInstance::operator=
namespace f4m_14165cdd0 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline void operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
        {
            rp.m_pntr->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }

    T* m_pntr;
};


class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

class hkMatrix3f
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f
{
};

class hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f  m_translation;
};

class hknpShape : public hkReferencedObject
{
};

struct hknpShapeInstance
{
    hknpShapeInstance& operator=(const hknpShapeInstance& __that);

    hkTransformf              m_transform;
    hkVector4f                m_scale;
    hkRefPtr<const hknpShape> m_shape;
    unsigned short            m_shapeTag;
    unsigned short            m_destructionTag;
    unsigned char             m_padding[30];
};

// The member-wise copy assignment (implicit in Havok's source).
// src: PC_PDB_2019 0x14165cdd0
hknpShapeInstance& hknpShapeInstance::operator=(const hknpShapeInstance& __that)
{
    m_transform = __that.m_transform;
    m_scale = __that.m_scale;
    m_shape = __that.m_shape;
    m_shapeTag = __that.m_shapeTag;
    m_destructionTag = __that.m_destructionTag;
    for (int i = 0; i < 30; ++i)
    {
        m_padding[i] = __that.m_padding[i];
    }
    return *this;
}
}   // namespace f4m_14165cdd0

// @f4 0x14165cfe0
// hknpDynamicCompoundShape::getType   hknpdynamiccompoundshape.h:98
namespace f4m_14165cff0 {
// Virtual slot 1 of CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>:
// a constant accessor returning 8.
int hknpDynamicCompoundShape_getType()
{
    return 8;
}
}   // namespace f4m_14165cff0

// @f4 0x14165cff0
// hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>::invalid   hkhandle.h:78
namespace f4m_14165d000 {
struct Object;

struct Object
{
    unsigned short m0; // +0x0
};


Object* hkHandle_invalid(Object* apArg1)
{
    apArg1->m0 = 0x7fff;
    return apArg1;
}
}   // namespace f4m_14165d000

// @f4 0x14165d000
// hkFreeListArray<hknpShapeInstance,hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>,8,hknpShapeInstance>::isFull   hkfreelistarray.inl:192
namespace f4m_14165d010 {
struct hknpShapeInstanceIdDiscriminant;

// A handle into a free-list array: an index with a discriminant that tells handles of different
// arrays apart.
template <class T, T Value, class D>
struct hkHandle;

struct hknpShapeInstance;

// A free list of shape instances; the index of the first free entry is -1 when none is left.
template <class T, class Handle, int N, class T2>
class hkFreeListArray
{
public:
    unsigned int isFull() const;

private:
    uint8_t Storage[0x10];          // the element storage; not touched here
    int     m_firstFree;            // 0x10
};

template <class T, class Handle, int N, class T2>
unsigned int hkFreeListArray<T, Handle, N, T2>::isFull() const
{
    return m_firstFree == -1;
}

template class hkFreeListArray<hknpShapeInstance,
                               hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>,
                               8,
                               hknpShapeInstance>;

// src: PC_PDB_2019 0x14165d010
}   // namespace f4m_14165d010

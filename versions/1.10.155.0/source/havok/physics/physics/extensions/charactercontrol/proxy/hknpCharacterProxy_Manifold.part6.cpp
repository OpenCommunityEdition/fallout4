#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141a8aff0
// hknpCharacterProxyInternals::createConstraintsFromManifold   hknpcharacterproxy_manifold.cpp:269
namespace f4m_141a8b000 {
struct Object;
struct Object2;
struct StackObj60;

struct Object
{
    uint8_t pad0[0x10];
    void* m10;
    int m18;
    uint8_t pad1c[0xb4];
    unsigned char md0;
    uint8_t padd1[0x1b];
    int mec;
    uint8_t padf0[0x30];
    float m120;
};

struct Object2
{
    void* m0;
    int m8;
    int mc;
};

struct StackObj60
{
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserve(void*, void*, void*, int, int);
void hknpCharacterProxyInternals_createSurfaceConstraint(Object*, void*, float, void*);
void hknpCharacterProxyInternals_addMaxSlopePlane(void*, float, void*, int, Object2*);

void hknpCharacterProxyInternals_createConstraintsFromManifold(Object* apArg1, float apArg2, Object2* apArg3)
{
    StackObj60 tmp;
    int value = apArg1->m18;
    int count = 0;
    __int64 offset = 0;
    (&apArg3->m8)[0] = value;
    (&apArg3->m8)[0] = value;
    if (value > 0)
    {
        __int64 r14v = 0;
        do
        {
            hknpCharacterProxyInternals_createSurfaceConstraint(apArg1, (uint8_t*)apArg1->m10 + r14v, apArg2, (uint8_t*)apArg3->m0 + r14v);
            hknpCharacterProxyInternals_addMaxSlopePlane(&tmp, apArg1->m120, &apArg1->md0, count, apArg3);
            count = count + 1;
            r14v = r14v + 0x40;
        } while (count < value);
        offset = r14v;
    }
    if (((int)((apArg3->mc & 0x3fffffff) - apArg3->m8)) < apArg1->mec && ((int)(apArg3->mc & 0x3fffffff)) < ((int)(apArg1->mec + apArg3->m8)))
    {
        hkArrayUtil_reserve(&tmp, hkContainerHeapAllocator_s_alloc, apArg3, (((int)(apArg1->mec + apArg3->m8)) < ((int)((apArg3->mc & 0x3fffffff) + (apArg3->mc & 0x3fffffff))) ? (apArg3->mc & 0x3fffffff) + (apArg3->mc & 0x3fffffff) : apArg1->mec + apArg3->m8), 0x40);
    }
}
}   // namespace f4m_141a8b000

// @f4 0x141a8b3c0
// hknpCharacterProxyInternals::addMaxSlopePlane   hknpcharacterproxy_manifold.cpp:386
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141a8b3d0 {
// src: Havok reciprocal square root constants
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatHalf
#undef hkSse_floatThree

// src: Havok surface constraint layout and member roles
struct hkSurfaceConstraintInfo
{
    hkVector4f m_plane;
    hkVector4f m_velocity;
    float m_staticFriction;
    float m_dynamicFriction;
    float m_extraUpStaticFriction;
    float m_extraDownStaticFriction;
    int m_priority;
};

class hknpCharacterProxyInternals
{
public:
    static hkBool addMaxSlopePlane(float maxSlopeCos, const hkVector4f& up, int index,
                                  hkArray<hkSurfaceConstraintInfo, hkContainerHeapAllocator>& constraints);
};

// src: PC_PDB_2019 0x141a8b3d0
hkBool hknpCharacterProxyInternals::addMaxSlopePlane(
    float maxSlopeCos, const hkVector4f& up, int index,
    hkArray<hkSurfaceConstraintInfo, hkContainerHeapAllocator>& constraints)
{
    const hkSimdFloat32 slopeCos = constraints[index].m_plane.dot<3>(up);
    const hkSimdFloat32 maxCos = hkSimdFloat32::fromFloat(maxSlopeCos);
    const hkSimdFloat32 minCos = hkSimdFloat32::fromFloat(0.01f);
    const hkVector4fComparison belowMax = slopeCos.less(maxCos);
    const hkVector4fComparison aboveMin = slopeCos.greater(minCos);
    hkVector4fComparison needsSlopePlane;
    needsSlopePlane.setAnd(aboveMin, belowMax);
    if (needsSlopePlane.anyIsSet())
    {
        hkSurfaceConstraintInfo& slopeConstraint = constraints.expandOne();
        slopeConstraint = constraints[index];
        slopeConstraint.m_plane.subMul(up, slopeCos);
        slopeConstraint.m_plane.normalize<3>();
        return true;
    }

    return false;
}
}   // namespace f4m_141a8b3d0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141a8bbf0
// hkArrayBase<hknpCharacterProxy::Contact>::_setSize   hkarray.inl:310
namespace f4m_141a8bc00 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141a8bc00 {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141a8bc00
template <>
void hkArrayBase<Elem_141a8bc00>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141a8bc00)));
    }
    m_size = n;
}
}   // namespace f4m_141a8bc00

// @f4 0x141a8bd50
// hkArray<hknpCharacterProxy::Contact,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_141a8bd60 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141a8bd60 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_141a8bd60 {
    uint8_t unk00[64];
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
    void setSize(int n);
};

// src: PC_PDB_2019 0x141a8bd60
template <>
void hkArray<Elem_141a8bd60, Alloc_141a8bd60>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141a8bd60::get(), this, newCap, static_cast<int>(sizeof(Elem_141a8bd60)));
    }
    m_size = n;
}
}   // namespace f4m_141a8bd60

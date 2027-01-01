#include "f4_common.h"
#include <cmath>
#include <math.h>

// @f4 0x141bc87d0
// NiGeometry::UpdateWorldBound   nigeometry.cpp:132
namespace f4m_141bc87e0 {
// src: PC_PDB_2019 0x141bc87e0
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    bool operator==(const NiPoint3& p) const
    {
        return x == p.x && y == p.y && z == p.z;
    }
    float x, y, z;
};
extern "C" const NiPoint3 NiPoint3_ZERO;

class NiTransform { float data[16]; };
class NiBound
{
public:
    NiBound() : center(NiPoint3_ZERO), iRadius(0) {}
    void Update(const NiBound&, const NiTransform&);
    bool operator==(const NiBound& rhs) const
    {
        return center == rhs.center && fRadius == rhs.fRadius;
    }

    NiPoint3 center;
    union { float fRadius; int iRadius; };
};

class NiSkinInstance
{
public:
    void UpdateModelBound(NiBound&);
};

class NiGeometryData
{
public:
    unsigned char prefix[0x20];
    NiBound modelBound;
};
template<class T> class NiPointer
{
public:
    T* ptr;
};
template<class T, class Owner> class NiTFlags
{
public:
    T bits;
    bool Get(unsigned int bit) const { return ((bits >> bit) & 1) != 0; }
    void Set(unsigned int bit, bool value)
    {
        T mask = T(1) << bit;
        if (value)
            bits |= mask;
        else
            bits &= ~mask;
    }
};
class NiAVObject
{
public:
    virtual void UpdateWorldBound();
    unsigned char beforeWorld[0x68];
    NiTransform world;
    NiBound worldBound;
    unsigned char beforeFlags[0x48];
    NiTFlags<unsigned __int64, NiAVObject> flags;
    unsigned char remaining[0x10];
};
class NiProperty;
class NiGeometry : public NiAVObject
{
public:
    virtual void UpdateWorldBound();
    NiPointer<NiProperty> spProperties[2];
    NiPointer<NiGeometryData> m_spModelData;
    NiPointer<NiSkinInstance> m_spSkinInstance;
    void* pRendererData;
    unsigned char trailingStorage[8];
};
static_assert(sizeof(NiGeometry) == 0x150, "NiGeometry layout");

void NiGeometry::UpdateWorldBound()
{
    NiBound oldBound(worldBound);
    if (flags.Get(13) && oldBound.fRadius != 0.0f)
        return;

    if (m_spSkinInstance.ptr)
    {
        NiBound kskinBound;
        m_spSkinInstance.ptr->UpdateModelBound(kskinBound);
        worldBound.Update(kskinBound, world);
    }
    else
    {
        worldBound.Update(m_spModelData.ptr->modelBound, world);
    }

    if (flags.Get(30))
        flags.Set(30, oldBound == worldBound);
}
}   // namespace f4m_141bc87e0

// @f4 0x142aefa70
// `dynamic initializer for 'ISQRT_ADDITIVE_CONSTANT''   niquaternion.inl:220
namespace f4m_142aefa80 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float ISQRT_ADDITIVE_CONSTANT_f;

void init_ISQRT_ADDITIVE_CONSTANT()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_f = result;
}
}   // namespace f4m_142aefa80

// @f4 0x142aefa90
// `dynamic initializer for 'ISQRT_FACTOR''   niquaternion.inl:222
namespace f4m_142aefaa0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float ISQRT_FACTOR_f;

void init_ISQRT_FACTOR()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_f = result;
}
}   // namespace f4m_142aefaa0

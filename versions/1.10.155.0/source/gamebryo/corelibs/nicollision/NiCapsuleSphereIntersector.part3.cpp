#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x141bfe8d0
// NiCapsuleSphereIntersector::NiCapsuleSphereIntersector   nicapsulesphereintersector.cpp:29
namespace f4m_141bfe8e0 {
// Stand-in for the intersector base; its constructor is NiIntersector_ctor.
class NiIntersector_FUN_141bfbc10
{
public:
    NiIntersector_FUN_141bfbc10(float time0, float time1, float time2, uint32_t flags);
    virtual ~NiIntersector_FUN_141bfbc10();

    char pad08[0x40 - 0x8];
};

struct Capsule_141bfe8e0
{
    char pad00[0x3c];
    float radius;               // 0x3C
};

struct Sphere_141bfe8e0
{
    char pad00[0x14];
    float radius;               // 0x14
};

// src: RTTI (vtable ??_7NiCapsuleSphereIntersector@@6B@)
class NiCapsuleSphereIntersector : public NiIntersector_FUN_141bfbc10
{
public:
    NiCapsuleSphereIntersector(Capsule_141bfe8e0* capsuleShape, Sphere_141bfe8e0* sphereShape, float time0, float time1, float time2, uint32_t flags);
    virtual ~NiCapsuleSphereIntersector();

    Capsule_141bfe8e0* capsule;   // 0x40
    Sphere_141bfe8e0* sphere;     // 0x48
    float inverseRadiusSquared;   // 0x50
    float contactTime;            // 0x54
};

NiCapsuleSphereIntersector::NiCapsuleSphereIntersector(Capsule_141bfe8e0* capsuleShape, Sphere_141bfe8e0* sphereShape, float time0, float time1, float time2, uint32_t flags)
    : NiIntersector_FUN_141bfbc10(time0, time1, time2, flags), capsule(capsuleShape), sphere(sphereShape)
{
    float radius = capsule->radius + sphere->radius;
    inverseRadiusSquared = 1.0f / (radius * radius);
    contactTime = 3.402823466e+38F;
}
}   // namespace f4m_141bfe8e0

// @f4 0x141bfe960
// NiCapsuleSphereIntersector::Pseudodistance   nicapsulesphereintersector.cpp:38
namespace f4m_141bfe970 {
// Source: FNV nicapsulesphereintersector.cpp, x64 layouts verified.
struct NiPoint3
{
    float x, y, z;

    NiPoint3(const NiPoint3& a):x(a.x),y(a.y),z(a.z){}
    NiPoint3()
    {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ)
    {}
    NiPoint3 operator+(const NiPoint3& kPt) const
    {
        return NiPoint3(x + kPt.x, y + kPt.y, z + kPt.z);
    }
    NiPoint3 operator*(float fScalar) const
    {
        return NiPoint3(x * fScalar, y * fScalar, z * fScalar);
    }
    NiPoint3& operator+=(const NiPoint3& kPt)
    {
        x += kPt.x;
        y += kPt.y;
        z += kPt.z;
        return *this;
    }
};

struct OriginDirectionPair
{
    NiPoint3 m_kStartPoint;
    NiPoint3 m_kLightVector;
};

struct S_00eaea50_Capsule
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int field20;
    OriginDirectionPair m_kOriginDirectionPair;
};

struct S_00eaea50_Sphere
{
    void* unk00;
    NiPoint3 m_kCenter;
};

float __cdecl NiSqrDistance_Compute(const NiPoint3& kPt, const OriginDirectionPair& kSeg, float& fParam);

struct S_00eaea50
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    void* field38;
    S_00eaea50_Capsule* m_pkCapsule;
    S_00eaea50_Sphere* m_pkSphere;
    float m_fValue;
    float m_fParam;

    float NiCapsuleSphereIntersector_Pseudodistance(const NiPoint3& kV0, const NiPoint3& kV1, float fTime);
};

// @fnv 0x00eaea50
float S_00eaea50::NiCapsuleSphereIntersector_Pseudodistance(const NiPoint3& kV0, const NiPoint3& kV1, float fTime)
{
    OriginDirectionPair kSeg = m_pkCapsule->m_kOriginDirectionPair;
    kSeg.m_kStartPoint += kV0 * fTime;
    NiPoint3 kSphereCenter(kV1);
    kSphereCenter.x*=fTime;kSphereCenter.y*=fTime;kSphereCenter.z*=fTime;
    kSphereCenter += m_pkSphere->m_kCenter;
    float fDist = NiSqrDistance_Compute(kSphereCenter, kSeg, m_fParam) * m_fValue - 1.0f;
    return fDist;
}
}   // namespace f4m_141bfe970

// @f4 0x141bfec90
// NiCapsuleSphereIntersector::`scalar deleting destructor'
namespace f4m_141bfeca0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NiCapsuleSphereIntersector;

void NiIntersector_dtor(NiCapsuleSphereIntersector* object);  // NiCapsuleSphereIntersector's destructor

// src: RTTI (slot 0 of NiCapsuleSphereIntersector's vtable, .?AVNiCapsuleSphereIntersector@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiCapsuleSphereIntersector* object, unsigned int flags)
{
    NiIntersector_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141bfeca0

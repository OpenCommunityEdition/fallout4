#include "f4_common.h"
#include <xmmintrin.h>
#include "BSTArray.h"

// @f4 0x141bf0760
// NiSphereBV::CreateFromStream   nispherebv.cpp:414
namespace f4m_141bf0770 {
// src: PC_PDB_2019 0x141bf0770
// NiSphereBV::CreateFromStream: stream factory for sphere bounding volumes; builds a unit sphere at the origin and
// lets it load itself from the stream.

extern char DAT_1438cc980[];          // MemoryManager singleton storage (cbuffer)
extern unsigned int DAT_1438cce00;    // its init state (uiinitFence)

// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

class NiStream;

// src: PC_PDB_2019 (Gamebryo NiPoint3)
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}
    NiPoint3& operator=(const NiPoint3& kPt)
    {
        x = kPt.x;
        y = kPt.y;
        z = kPt.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

extern const NiPoint3 NiPoint3_ZERO;  // NiPoint3::ZERO

// src: PC_PDB_2019 (Gamebryo NiSphere)
class NiSphere {
public:
    NiSphere() : m_kCenter(NiPoint3_ZERO), m_fRadius(0.0f) {}

    NiPoint3 m_kCenter;
    float m_fRadius;
};

// src: PC_PDB_2019
class NiBoundingVolume {
public:
    static void* operator new(unsigned __int64 uiSize)
    {
        return MemoryManager::GetSingleton().Allocate(uiSize, 0, false);
    }
    static void operator delete(void*) {}

    virtual void LoadBinary(NiStream& kStream);
};

// src: PC_PDB_2019
class NiSphereBV : public NiBoundingVolume {
public:
    NiSphereBV()
    {
        m_kSphere.m_kCenter = NiPoint3_ZERO;
        m_kSphere.m_fRadius = 1.0f;
    }

    virtual void LoadBinary(NiStream& kStream);

    static NiBoundingVolume* CreateFromStream(NiStream& kStream);

    NiSphere m_kSphere;
};

NiBoundingVolume* NiSphereBV::CreateFromStream(NiStream& kStream)
{
    NiSphereBV* pkSphereBV = new NiSphereBV;
    pkSphereBV->LoadBinary(kStream);
    return pkSphereBV;
}
}   // namespace f4m_141bf0770

// @f4 0x141bf0920
// NiSphereBV::ConvertLozengeToSphereBoundingVolume   nispherebv.cpp:398
namespace f4m_141bf0930 {
class MemoryManager;
class NiBoundingVolume;
class NiPoint3;
class NiSphereBV;
class NiStream;
class MemoryManager {
    friend class NiSphereBV;
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};
class NiPoint3 {
public:
    void LoadBinary(NiStream &);
};
class NiSphereBV {
public:
    static NiBoundingVolume * ConvertLozengeToSphereBoundingVolume(NiStream & kStream);
};

extern uint8_t DAT_142e1c0a8;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

struct SphereBV {
    void *vt;
    float c[3];
    float r;
};

// src: PC_PDB_2019 0x141bf0930
NiBoundingVolume * NiSphereBV::ConvertLozengeToSphereBoundingVolume(NiStream & kStream)
{
    uint8_t * a1 = (uint8_t *)&kStream;
    int64_t *v1;
    int64_t v2;
    SphereBV *v3;
    float home_8;
    uint64_t home_10;
    uint64_t home_18;
    float m_s38[3];
    uint8_t s28[16];
    uint8_t s18[16];

    ((NiPoint3 *)((uint8_t *)m_s38))->LoadBinary(*(NiStream *)(a1));
    ((NiPoint3 *)(s28))->LoadBinary(*(NiStream *)(a1));
    ((NiPoint3 *)(s18))->LoadBinary(*(NiStream *)(a1));
    v1 = *(int64_t **)(a1 + 0x398);
    v2 = (int64_t)((*(int64_t (**)(int64_t *, uint8_t *, uint64_t))(*v1 + 0x28))(v1,(uint8_t *)(&home_10),4));
    v1[1] = v1[1] + v2;
    v1 = *(int64_t **)(a1 + 0x398);
    v2 = (int64_t)((*(int64_t (**)(int64_t *, uint8_t *, uint64_t))(*v1 + 0x28))(v1,(uint8_t *)(&home_18),4));
    v1[1] = v1[1] + v2;
    v1 = *(int64_t **)(a1 + 0x398);
    v2 = (int64_t)((*(int64_t (**)(int64_t *, uint32_t *, uint64_t))(*v1 + 0x28))(v1,(uint32_t *)(&home_8),4));
    v1[1] = v1[1] + v2;
    if (DAT_1438cce00 != 2) {
        MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    v3 = (SphereBV *)((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x18, 0, false)));
    if (v3) {
        float r = home_8;
        v3->vt = &DAT_142e1c0a8;
        v3->c[0] = NiPoint3_ZERO;
        v3->c[1] = DAT_145c08da4;
        v3->c[2] = DAT_145c08da8;
        v3->r = 0;
        v3->c[0] = m_s38[0];
        v3->c[1] = m_s38[1];
        v3->c[2] = m_s38[2];
        v3->r = r;
        return (NiBoundingVolume *)(v3);
    }
    return (NiBoundingVolume *)(0);
}
}   // namespace f4m_141bf0930

// @f4 0x141bf0a70
// NiSphereBV::UpdateWorldData   nispherebv.cpp:64
namespace f4m_141bf0a80 {
// src: PC_PDB_2019 0x141bf0a80 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts; NiPoint3A and NiTransform::operator* as brief
//      023's proven forms have them)


// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (members, constructors, assignment)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (base, constructors, the conversion to __m128, operator*, operator+); a point held in one SSE
// register, 16-byte aligned, as its size and the game's aligned copies show
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(float fX, float fY, float fZ) : NiPoint3(fX, fY, fZ) {}
    NiPoint3A(const NiPoint3& arRhs) : NiPoint3(arRhs) {}
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(&x, aRhs); }

    operator __m128() const { return _mm_load_ps(&x); }

    NiPoint3A operator*(float fScalar) const { return NiPoint3A(_mm_mul_ps(*this, _mm_set1_ps(fScalar))); }
    NiPoint3A operator+(const NiPoint3A& pt) const { return NiPoint3A(_mm_add_ps(pt, *this)); }
};

// src: PDB 1.10.155 (members)
class NiPoint4
{
public:
    float m_pt[4];
};

// src: PDB 1.10.155 (member, operator*); column i is entry i
class NiMatrix3
{
public:
    NiPoint3A operator*(const NiPoint3& pt) const
    {
        return NiPoint3A(m_pEntry[0].m_pt[0] * pt.x + m_pEntry[1].m_pt[0] * pt.y + m_pEntry[2].m_pt[0] * pt.z,
                         m_pEntry[0].m_pt[1] * pt.x + m_pEntry[1].m_pt[1] * pt.y + m_pEntry[2].m_pt[1] * pt.z,
                         m_pEntry[0].m_pt[2] * pt.x + m_pEntry[1].m_pt[2] * pt.y + m_pEntry[2].m_pt[2] * pt.z);
    }

    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155 (members, operator*)
class NiTransform
{
public:
    NiPoint3A operator*(const NiPoint3& pt) const { return m_Rotate * pt * m_fScale + NiPoint3A(m_Translate); }

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiStream;

// src: PDB 1.10.155 (members)
class NiSphere
{
public:
    NiPoint3 m_kCenter;  // 00
    float m_fRadius;     // 0C
};

// src: PDB 1.10.155 (virtual slots 0-5)
class NiBoundingVolume
{
public:
    virtual void LoadBinary(NiStream& arStream);
    virtual void SaveBinary(NiStream& arStream);
    virtual ~NiBoundingVolume();
    virtual int Type() const;
    virtual unsigned int WhichObjectIntersect() const;
    virtual void UpdateWorldData(const NiBoundingVolume& kModelABV, const NiTransform& kWorld);
};

// src: PDB 1.10.155 (member, UpdateWorldData)
class NiSphereBV : public NiBoundingVolume
{
public:
    virtual void UpdateWorldData(const NiBoundingVolume& kModelABV, const NiTransform& kWorld);

    NiSphere m_kSphere;  // 08
};

// The world sphere of a model sphere: its centre taken through the world transform, its radius scaled.
void NiSphereBV::UpdateWorldData(const NiBoundingVolume& kModelABV, const NiTransform& kWorld)
{
    const NiSphereBV& modelSphere = static_cast<const NiSphereBV&>(kModelABV);
    m_kSphere.m_kCenter = kWorld * modelSphere.m_kSphere.m_kCenter;
    m_kSphere.m_fRadius = modelSphere.m_kSphere.m_fRadius * kWorld.m_fScale;
}
}   // namespace f4m_141bf0a80

// @f4 0x141bf0b90
// NiSphereBV::Clone   nispherebv.cpp:386
namespace f4m_141bf0ba0 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)

// src: modding community (NiPoint3)
struct SpherePoint3 {
    float x;
    float y;
    float z;

    SpherePoint3(const SpherePoint3& other) : x(other.x), y(other.y), z(other.z) {}
};

extern SpherePoint3 NiPoint3_ZERO;  // NiPoint3::ZERO

// src: modding community (Gamebryo NiSphere: center and radius)
struct SphereShape {
    SpherePoint3 center;  // 00
    float radius;         // 0C

    SphereShape() : center(NiPoint3_ZERO), radius(0.0f) {}
};

// src: RTTI (.?AVNiSphereBV@@); its sphere at +8 (modding community: Gamebryo NiSphereBV)
class NiSphereBV {
public:
    // src: modding community (NiMemObject::operator new: the engine heap, null when it fails)
    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }

    NiSphereBV() {}
    virtual ~NiSphereBV();

    SphereShape sphere;  // 08
};

// src: modding community (NiBoundingVolume::Clone, slot 7, here NiSphereBV's) and RTTI. A new sphere volume on the
// engine heap with this volume's sphere.
NiSphereBV* Clone(const NiSphereBV* volume)
{
    NiSphereBV* clone = new NiSphereBV;
    if (clone) {
        clone->sphere.center = volume->sphere.center;
        clone->sphere.radius = volume->sphere.radius;
    }
    return clone;
}
}   // namespace f4m_141bf0ba0

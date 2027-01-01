#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x141cbee30
// BSOcclusionShape::CreateClone   bsocclusionshape.cpp:50
namespace f4m_141cbee40 {
class BSOcclusionShape;

int BSOcclusionShape_CreateClone(const BSOcclusionShape*)
{
    return 0;
}
}   // namespace f4m_141cbee40

// @f4 0x141cbee40
// BSOcclusionShape::CopyMembers   bsocclusionshape.cpp:60
namespace f4m_141cbee50 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    int m10;
    int m14;
    int m18;
    uint8_t pad1c[0x4];
    int m20;
    float m24;
    float m28;
    float m2c;
    int m30;
    float m34;
    float m38;
    float m3c;
    int m40;
    float m44;
    float m48;
    float m4c;
    int m50;
};

struct Object2
{
    uint8_t pad0[0x10];
    int m10;
    int m14;
    int m18;
    uint8_t pad1c[0x4];
    int m20;
    float m24;
    float m28;
    float m2c;
    int m30;
    float m34;
    float m38;
    float m3c;
    int m40;
    float m44;
    float m48;
    float m4c;
    int m50;
    unsigned char m54;
};

void BSOcclusionShape_CopyMembers(Object* apArg1, Object2* apArg2)
{
    apArg2->m10 = apArg1->m10;
    apArg2->m14 = apArg1->m14;
    apArg2->m18 = apArg1->m18;
    (&apArg2->m54)[0] = 1;
    float z2 = apArg1->m2c;
    float y2 = apArg1->m28;
    float x2 = apArg1->m24;
    apArg2->m20 = apArg1->m20;
    apArg2->m24 = x2;
    apArg2->m28 = y2;
    apArg2->m2c = z2;
    float value8 = apArg1->m34;
    float value7 = apArg1->m38;
    float value6 = apArg1->m3c;
    apArg2->m30 = apArg1->m30;
    apArg2->m34 = value8;
    apArg2->m38 = value7;
    apArg2->m3c = value6;
    float value12 = apArg1->m44;
    float value11 = apArg1->m48;
    float value10 = apArg1->m4c;
    apArg2->m40 = apArg1->m40;
    apArg2->m44 = value12;
    apArg2->m48 = value11;
    apArg2->m4c = value10;
    (&apArg2->m54)[0] = 1;
    apArg2->m50 = apArg1->m50;
}
}   // namespace f4m_141cbee50

// @f4 0x141cbeee0
// BSOcclusionShape::BSOcclusionShape   bsocclusionshape.cpp:31
namespace f4m_141cbeef0 {
class NiObject {
public:
    virtual ~NiObject();
    uint64_t refCount;
protected:
    NiObject();
};
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A(const NiPoint3& p) { x=p.x; y=p.y; z=p.z; }
};
class NiPoint4 {
public:
    void Set(float a,float b,float c,float d) { x=a; y=b; z=c; w=d; }
    float x,y,z,w;
};
class NiMatrix3 {
public:
    NiMatrix3(const NiMatrix3& matrix) {
        for(unsigned int i=0;i<3;++i) {
            const NiPoint4& row=matrix.m_pEntry[i];
            m_pEntry[i].Set(row.x,row.y,row.z,row.w);
        }
    }
    NiPoint4 m_pEntry[3];
};
extern const NiPoint3 NiPoint3_ZERO;
extern const NiMatrix3 NiMatrix3_IDENTITY;
class BSOcclusionShape : public NiObject {
public:
    BSOcclusionShape();
    virtual ~BSOcclusionShape();
    NiPoint3A kCenter;
    NiMatrix3 kRotation;
    int kCullResult;
    bool bDirtyVertices;
};
// src: PC_PDB_2019 0x141cbeef0
BSOcclusionShape::BSOcclusionShape()
    : kCenter(NiPoint3_ZERO),kRotation(NiMatrix3_IDENTITY),kCullResult(0),bDirtyVertices(true) {}
}   // namespace f4m_141cbeef0

// @f4 0x141cbfaf0
// BSOcclusionShape::SetAdjustedViewPlanes   bsocclusionshape.cpp:517
namespace f4m_141cbfb00 {
extern unsigned char BSOcclusionShape_kAdjustedViewPlanes[];
void NiFrustumPlanes_CopyToViewOffset(void*, void*, void*);

void BSOcclusionShape_SetAdjustedViewPlanes(void* apArg1, void* apArg2)
{
    NiFrustumPlanes_CopyToViewOffset(apArg1, BSOcclusionShape_kAdjustedViewPlanes, apArg2);
}
}   // namespace f4m_141cbfb00

// @f4 0x141cbfb00
// BSOcclusionShape::`scalar deleting destructor'
namespace f4m_141cbfb10 {
extern "C" void* DAT_142c4cc38;
extern "C" volatile long NiRefObject_ms_uiObjects;
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" void* BSOcclusionShape_scalar_deleting_destructor(void* self, uint8_t flags)
{
    *(void**)self = &DAT_142c4cc38;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, true);
    }
    return self;
}
}   // namespace f4m_141cbfb10

// @f4 0x141cbfb60
// NiFrustumPlanes::CopyToViewOffset   nifrustumplanes.inl:122
namespace f4m_141cbfb70 {
// src: PC_PDB_2019 0x141cbfb70

struct NiPlane {
    NiPoint3 m_kNormal;
    float m_fConstant;
    NiPlane& operator=(const NiPlane& o) {
        m_kNormal.x = o.m_kNormal.x;
        m_kNormal.y = o.m_kNormal.y;
        m_kNormal.z = o.m_kNormal.z;
        m_fConstant = o.m_fConstant;
        return *this;
    }
};

class NiFrustumPlanes {
public:
    NiPlane m_akPlanes[6];          // 0x00..0x5f
    unsigned int m_uiActivePlanes;  // 0x60
    unsigned int f64;               // 0x64
    unsigned int f68;               // 0x68
    unsigned int f6c;               // 0x6c

    void CopyToViewOffset(NiFrustumPlanes& dst, const NiPoint3& offset) const;
};

void NiFrustumPlanes::CopyToViewOffset(NiFrustumPlanes& dst, const NiPoint3& offset) const {
    dst = *this;
    if (m_uiActivePlanes & 1) {
        dst.m_akPlanes[0].m_fConstant = m_akPlanes[0].m_fConstant -
            (offset.x * m_akPlanes[0].m_kNormal.x + offset.y * m_akPlanes[0].m_kNormal.y + offset.z * m_akPlanes[0].m_kNormal.z);
    }
    if (m_uiActivePlanes & 2) {
        dst.m_akPlanes[1].m_fConstant = m_akPlanes[1].m_fConstant -
            (m_akPlanes[1].m_kNormal.x * offset.x + m_akPlanes[1].m_kNormal.y * offset.y + m_akPlanes[1].m_kNormal.z * offset.z);
    }
    dst.m_akPlanes[2].m_fConstant = 0.0f;
    dst.m_akPlanes[3].m_fConstant = 0.0f;
    dst.m_akPlanes[4].m_fConstant = 0.0f;
    dst.m_akPlanes[5].m_fConstant = 0.0f;
}
}   // namespace f4m_141cbfb70

// @f4 0x141cbfc90
// BSOcclusionShape::GetRTTI   bsocclusionshape.h:50
namespace f4m_141cbfca0 {
struct NiRTTI;
extern const NiRTTI BSOcclusionShape_ms_RTTI;

class BSOcclusionShape {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSOcclusionShape::GetRTTI() const
{
    return &BSOcclusionShape_ms_RTTI;
}
}   // namespace f4m_141cbfca0

// @f4 0x141cbfca0
// BSOcclusionShape::SetCullResult   bsocclusionshape.h:79
namespace f4m_141cbfcb0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
};
void BSOcclusionShape_SetCullResult(UnknownRecord* record, int value)
{
    record->unk50 = value;
}
}   // namespace f4m_141cbfcb0

// @f4 0x142af47e0
// `dynamic initializer for 'BSOcclusionShape::kAdjustedViewPlanes''   bsocclusionshape.cpp:25
namespace f4m_142af47f0 {
struct Plane
{
    float normalX;
    float normalY;
    float normalZ;
    float distance;
};

enum { FrustumPlaneCount = 6 };

extern Plane BSOcclusionShape_kAdjustedViewPlanes[FrustumPlaneCount];
extern uint32_t DAT_146098c80;
extern uint32_t DAT_146098c84;
Plane* NiPlane_ctor(Plane* plane);

void init_kAdjustedViewPlanes()
{
    Plane* plane = BSOcclusionShape_kAdjustedViewPlanes;
    for (int32_t remaining = FrustumPlaneCount - 1; remaining >= 0; --remaining)
    {
        NiPlane_ctor(plane);
        ++plane;
    }

    const uint32_t allPlanes = (1u << FrustumPlaneCount) - 1;
    DAT_146098c80 = allPlanes;
    DAT_146098c84 = allPlanes;
}
}   // namespace f4m_142af47f0

// @f4 0x142af4830
// `dynamic initializer for 'BSOcclusionShape::ms_RTTI''   bsocclusionshape.cpp:23
namespace f4m_142af4840 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSOcclusionShape_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSOcclusionShape type by name.  src: STRING "BSOcclusionShape"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSOcclusionShape_ms_RTTI, "BSOcclusionShape", &NiObject_ms_RTTI);
}
}   // namespace f4m_142af4840

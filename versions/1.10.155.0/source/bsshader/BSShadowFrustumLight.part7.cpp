#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"

// @f4 0x1428d9590
// BSShadowFrustumLight::Accumulate   bsshadowfrustumlight.cpp:276
namespace f4m_1428d95a0 {
class NiAVObject;

// src: reasoned. The culling accumulator's renderer; vtable slot 45 registers one object.
class ShadowAccumulator {
public:
    virtual ~ShadowAccumulator();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void RegisterObject(NiAVObject* object);
};

// src: reasoned layout. The camera/accumulator pair the light renders through (accumulator at +0x48).
struct ShadowCullingProcess {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    ShadowAccumulator* accumulator;  // 48
};

// src: reasoned layout. One geometry entry of the light's list (32 bytes).
struct ShadowGeometryEntry {
    void* unk00;
    void* unk08;
    NiAVObject* object;  // 10
    uint8_t flags;       // 18
    uint8_t unk19;
    uint16_t unk1A;
    uint32_t unk1C;
};

// src: reasoned layout. The list of geometry the light casts shadows for.
struct ShadowGeometryList {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    ShadowGeometryEntry* entries;  // 168
    void* unk170;
    uint32_t entryCount;           // 178
};

// src: RTTI (.?AVBSShadowFrustumLight@@); fields from this function
class BSShadowFrustumLight {
public:
    virtual ~BSShadowFrustumLight();

    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    ShadowCullingProcess* culling;  // 198
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    void* unk1E0;
    void* unk1E8;
    void* unk1F0;
    void* unk1F8;
    void* unk200;
    ShadowGeometryList* geometry;   // 208
};

void BSShadowLight_AccumulateShadowMap(BSShadowFrustumLight* light, ShadowCullingProcess* culling, void* argument);  // the base light's pass

// src: RTTI (slot 9 of BSShadowFrustumLight's vtable) and a reasoned name. With a geometry list, hands every entry not
// flagged as skipped to the accumulator; without one, runs the base light's pass.
void AccumulateShadowGeometry(BSShadowFrustumLight* light, void* argument)
{
    ShadowGeometryList* geometry = light->geometry;
    if (geometry) {
        ShadowAccumulator* accumulator = light->culling->accumulator;
        ShadowGeometryEntry* it = geometry->entryCount == 0 ? 0 : geometry->entries;
        ShadowGeometryEntry* end = geometry->entryCount == 0 ? 0 : geometry->entries + geometry->entryCount;
        for (; it != end; ++it) {
            if (!(it->flags & 1)) {
                accumulator->RegisterObject(it->object);
            }
        }
    } else {
        BSShadowLight_AccumulateShadowMap(light, light->culling, argument);
    }
}
}   // namespace f4m_1428d95a0

// @f4 0x1428d9690
// BSShadowFrustumLight::SetLight   bsshadowfrustumlight.cpp:324
namespace f4m_1428d96a0 {
// src: symbol map
class NiPoint4
{
public:
    void Set(float fx, float fy, float fz, float fw)
    {
        x = fx;
        y = fy;
        z = fz;
        w = fw;
    }
    NiPoint4& operator=(const NiPoint4& p)  // src: PC_PDB_2019 0x140042b20
    {
        Set(p.x, p.y, p.z, p.w);
        return *this;
    }
    float x, y, z, w;
};

// src: symbol map
class NiMatrix3
{
public:
    NiMatrix3& operator=(const NiMatrix3& m)  // src: PC_PDB_2019 0x140042ab0
    {
        for (int i = 0; i < 3; i++)
            entry[i] = m.entry[i];
        return *this;
    }
    NiPoint4 entry[3];
};

// src: symbol map
class NiFrustum
{
public:
    float m_fLeft;
    float m_fRight;
    float m_fTop;
    float m_fBottom;
    float m_fNear;
    float m_fFar;
    float m_fOrtho;
};

// src: PC_PDB_2019 0x141ba3be0
class NiUpdateData
{
public:
    NiUpdateData() : fTime(0.0f), pCamera(0), pOwner(0), uiFlags(0) {}
    float fTime;
    void* pCamera;
    void* pOwner;
    unsigned int uiFlags;
};

// src: PC_PDB_2019 0x141ba3be0
class NiAVObject
{
public:
    void Update(NiUpdateData& kData);  // src: PC_PDB_2019 0x141ba3be0
    char pad00[0x30];
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    char pad6c[0x120 - 0x6c];
};

// src: RTTI
class NiLight : public NiAVObject
{
public:
    char pad120[0x138 - 0x120];
    float m_fRadius;
};

// src: PC_PDB_2019 0x141bac520
class NiCamera : public NiAVObject
{
public:
    void SetViewFrustum(const NiFrustum& kFrustum);  // src: PC_PDB_2019 0x141bac520
    char pad120[0x40];
    NiFrustum m_kViewFrustum;
};

struct ShadowMapData_1428d96a0
{
    char pad00[0x40];
    NiCamera* pCamera;
};

// src: PC_PDB_2019 0x14285bc60
class BSLight
{
public:
    virtual ~BSLight();  // src: PC_PDB_2019 0x14285aac0
    virtual void Func1();
    virtual void SetLight(NiLight* apLight);  // src: PC_PDB_2019 0x14285bc60
    char pad08[0xb8 - 0x08];
    NiAVObject* spLight;
};

// src: RTTI
class BSShadowLight : public BSLight
{
public:
    char padc0[0x198 - 0xc0];
    ShadowMapData_1428d96a0* pShadowMapData;
    char pad1a0[0x200 - 0x1a0];
};

// src: RTTI
class BSShadowFrustumLight : public BSShadowLight
{
public:
    virtual void SetLight(NiLight* apLight);
    float fNearClip;
    float fFarClip;
    void* pFocusObject;
};

// src: PC_PDB_2019 0x1428d96a0
void BSShadowFrustumLight::SetLight(NiLight* apLight)
{
    BSLight::SetLight(apLight);
    NiCamera* pCamera = pShadowMapData->pCamera;
    NiFrustum kfrustum = pCamera->m_kViewFrustum;
    kfrustum.m_fFar = apLight->m_fRadius;
    kfrustum.m_fNear = fNearClip;
    pCamera->SetViewFrustum(kfrustum);
    pCamera->m_Translate = spLight->m_Translate;
    pCamera->m_Rotate = spLight->m_Rotate;
    NiUpdateData kupdata;
    pCamera->Update(kupdata);
}
}   // namespace f4m_1428d96a0

// @f4 0x1428da4f0
// <lambda_3c24d8d76bf66b3fad4dba04ccbbde84>::operator()   bsshadowfrustumlight.cpp:284
namespace f4m_1428da500 {
class Target_1428da500 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Handle(void* value);  // slot 45
};
struct Item_1428da500 {
    char pad00[0x10];
    void* value;     // 10
    uint32_t flags;  // 18
};

// Hands the item's value to slot 45 of the target unless bit 0 of its flags is set; answers true.
bool lambda_3c24d8d7_op_call(Target_1428da500*** holder, Item_1428da500* item)
{
    if (!(item->flags & 1)) {
        (**holder)->Handle(item->value);
    }
    return true;
}
}   // namespace f4m_1428da500

// @f4 0x1428da610
// BSFadeNode::ForEachGeomArrayItem<<lambda_3c24d8d76bf66b3fad4dba04ccbbde84> >   bsfadenode.h:327
namespace f4m_1428da620 {
struct Handler_1428da620
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void Handle(void* key);
};

struct Entry_1428da620
{
    char pad00[0x10];
    void* key;                      // 0x10
    uint8_t flags;                  // 0x18
    char pad19[7];
};

struct Owner_1428da620
{
    char pad00[0x168];
    Entry_1428da620* data;          // 0x168
    char pad170[8];
    uint32_t size;                  // 0x178

    Entry_1428da620* begin() { return size == 0 ? 0 : data; }
    Entry_1428da620* end() { return size == 0 ? 0 : data + size; }

    void BSFadeNode_ForEachGeomArrayItem(Handler_1428da620*** target);
};

void Owner_1428da620::BSFadeNode_ForEachGeomArrayItem(Handler_1428da620*** target)
{
    Entry_1428da620* it = begin();
    Entry_1428da620* last = end();
    for (; it != last; ++it)
    {
        if (!(it->flags & 1))
            (**target)->Handle(it->key);
    }
}
}   // namespace f4m_1428da620

// @f4 0x1428da690
// BSShadowFrustumLight::`scalar deleting destructor'
namespace f4m_1428da6a0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

struct BSShadowFrustumLight
{
    void BSShadowFrustumLight_dtor();
    BSShadowFrustumLight* BSShadowFrustumLight_scalar_deleting_destructor(uint32_t deletionFlags);
};

BSShadowFrustumLight* BSShadowFrustumLight::BSShadowFrustumLight_scalar_deleting_destructor(uint32_t deletionFlags)
{
    BSShadowFrustumLight_dtor();
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, true);
    }
    return this;
}
}   // namespace f4m_1428da6a0

// @f4 0x1428da700
// BSLight::SetShapeCenterAndScale   bslight.h:465
namespace f4m_1428da710 {
// Store six floats into the record's value block. src: reasoned name

struct Set1428da710 {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38, u40, u48;
    uint64_t u50, u58, u60, u68, u70, u78, u80, u88, u90, u98;  // up to 0xa0
    float value[6];                                              // 0xa0
};

void BSLight_SetShapeCenterAndScale(Set1428da710* self, float a, float b, float c,
                   float d, float e, float f)
{
    self->value[0] = a;
    self->value[1] = b;
    self->value[2] = c;
    self->value[3] = d;
    self->value[4] = e;
    self->value[5] = f;
}
}   // namespace f4m_1428da710

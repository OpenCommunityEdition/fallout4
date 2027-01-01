#include "f4_common.h"
#include "BSFixedString.h"
#include <string.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142884600
// BSEffectShaderMaterial::BSEffectShaderMaterial   bseffectshadermaterial.cpp:60
namespace f4m_142884610 {
extern "C" {
extern unsigned char DAT_143099658[];
extern uint32_t NiColorA_WHITE;
extern uint32_t DAT_143848ca4;
extern uint32_t DAT_143848ca8;
extern uint32_t DAT_143848cac;
void BSShaderMaterial_ctor(void*);
void* BSFixedString_ctor(void*);
}

class NiTexture
{
public:
    void IncRefCount()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

private:
    void* m_vtable;
    volatile long m_uiRefCount;
};

extern "C" {
extern NiTexture* DAT_146542000;
extern NiTexture* DAT_146541ff8;
extern NiTexture* DAT_146541fb0;
}

static inline void AssignTexture(NiTexture*& field, NiTexture* const& value)
{
    field = value;
    NiTexture* texture = value;
    if (texture)
        texture->IncRefCount();
    field = texture;
}

struct NiColorA
{
    uint32_t r;
    uint32_t g;
    uint32_t b;
    uint32_t a;
};

struct BSEffectShaderMaterial
{
    void* vtable;
    uint8_t pad08[0x30];
    NiColorA kFalloffData;
    NiColorA kBaseColor;
    NiTexture* spBaseTexture;
    NiTexture* spGrayscaleTexture;
    NiTexture* spEnvMap;
    NiTexture* spEnvMapMask;
    NiTexture* spNormalMap;
    float fSoftFalloffDepth;
    float fBaseColorScale;
    BSFixedString strTextureFilename;
    BSFixedString strGrayscaleTextureFilename;
    BSFixedString strEnvmapFilename;
    BSFixedString strEnvmapMaskFilename;
    BSFixedString strNormalFilename;
    float fEnvmapScale;
    uint8_t ucTextureClampMode;
    uint8_t ucLightingInfluence;
    uint8_t ucEnvmapMinLOD;
    uint8_t padB7;
};

static_assert(sizeof(BSEffectShaderMaterial) == 184, "layout");

extern "C" BSEffectShaderMaterial* BSEffectShaderMaterial_ctor(BSEffectShaderMaterial* apArg1)
{
    BSShaderMaterial_ctor(apArg1);
    apArg1->vtable = DAT_143099658;
    *(uint64_t*)&apArg1->kFalloffData = 0;
    *((uint64_t*)&apArg1->kFalloffData + 1) = 0;
    apArg1->kBaseColor.r = NiColorA_WHITE;
    apArg1->kBaseColor.g = DAT_143848ca4;
    apArg1->kBaseColor.b = DAT_143848ca8;
    apArg1->kBaseColor.a = DAT_143848cac;
    AssignTexture(apArg1->spBaseTexture, DAT_146542000);
    AssignTexture(apArg1->spGrayscaleTexture, DAT_146541ff8);
    AssignTexture(apArg1->spEnvMap, DAT_146542000);
    AssignTexture(apArg1->spEnvMapMask, DAT_146541fb0);
    AssignTexture(apArg1->spNormalMap, DAT_146541ff8);
    apArg1->fSoftFalloffDepth = 100.0f;
    apArg1->fBaseColorScale = 1.0f;
    BSFixedString_ctor(&apArg1->strTextureFilename);
    BSFixedString_ctor(&apArg1->strGrayscaleTextureFilename);
    BSFixedString_ctor(&apArg1->strEnvmapFilename);
    BSFixedString_ctor(&apArg1->strEnvmapMaskFilename);
    BSFixedString_ctor(&apArg1->strNormalFilename);
    apArg1->fEnvmapScale = 1.0f;
    apArg1->ucTextureClampMode = (uint8_t)3;
    apArg1->ucLightingInfluence = (uint8_t)0xff;
    apArg1->ucEnvmapMinLOD = (uint8_t)0;
    return apArg1;
}
}   // namespace f4m_142884610

// @f4 0x142884760
// BSEffectShaderMaterial::~BSEffectShaderMaterial   bseffectshadermaterial.cpp:67
namespace f4m_142884770 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x50];
    Object2* m58; // +0x58
    Object3* m60; // +0x60
    Object4* m68; // +0x68
    Object6* m70; // +0x70
    Object5* m78; // +0x78
    uint8_t pad80[0x8];
    unsigned char m88; // +0x88
    uint8_t pad89[0x7];
    unsigned char m90; // +0x90
    uint8_t pad91[0x7];
    unsigned char m98; // +0x98
    uint8_t pad99[0x7];
    unsigned char ma0; // +0xa0
    uint8_t pada1[0x7];
    unsigned char ma8; // +0xa8
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern unsigned char DAT_143099658[];
void* BSFixedString_dtor(void*);
void BSShaderMaterial_dtor(void*);

void BSEffectShaderMaterial_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_143099658;
    if (apArg1->m58 != 0)
    {
        Object2* value = apArg1->m58;
        apArg1->m58 = 0;
        long count0 = _InterlockedDecrement((long*)&value->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    if (apArg1->m60 != 0)
    {
        Object3* value3 = apArg1->m60;
        apArg1->m60 = 0;
        if (_InterlockedDecrement((long*)&value3->m8) == 0)
        {
            value3->vf1();
        }
    }
    if (apArg1->m68 != 0)
    {
        Object4* value5 = apArg1->m68;
        apArg1->m68 = 0;
        if (_InterlockedDecrement((long*)&value5->m8) == 0)
        {
            value5->vf1();
        }
    }
    if (apArg1->m78 != 0)
    {
        Object5* value7 = apArg1->m78;
        apArg1->m78 = 0;
        if (_InterlockedDecrement((long*)&value7->m8) == 0)
        {
            value7->vf1();
        }
    }
    BSFixedString_dtor(&apArg1->ma8);
    BSFixedString_dtor(&apArg1->ma0);
    BSFixedString_dtor(&apArg1->m98);
    BSFixedString_dtor(&apArg1->m90);
    BSFixedString_dtor(&apArg1->m88);
    if (apArg1->m78 != 0)
    {
        Object5* value14 = apArg1->m78;
        if (_InterlockedDecrement((long*)&apArg1->m78->m8) == 0)
        {
            value14->vf1();
        }
    }
    if (apArg1->m70 != 0)
    {
        Object6* value16 = apArg1->m70;
        if (_InterlockedDecrement((long*)&apArg1->m70->m8) == 0)
        {
            value16->vf1();
        }
    }
    if (apArg1->m68 != 0)
    {
        Object4* value18 = apArg1->m68;
        if (_InterlockedDecrement((long*)&apArg1->m68->m8) == 0)
        {
            value18->vf1();
        }
    }
    if (apArg1->m60 != 0)
    {
        Object3* value20 = apArg1->m60;
        if (_InterlockedDecrement((long*)&apArg1->m60->m8) == 0)
        {
            value20->vf1();
        }
    }
    if (apArg1->m58 != 0)
    {
        Object2* value22 = apArg1->m58;
        if (_InterlockedDecrement((long*)&apArg1->m58->m8) == 0)
        {
            value22->vf1();
        }
    }
    BSShaderMaterial_dtor(apArg1);
}
}   // namespace f4m_142884770

// @f4 0x1428848b0
// BSEffectShaderMaterial::Create   bseffectshadermaterial.cpp:79
namespace f4m_1428848c0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSEffectShaderMaterial_ctor(void*);

void BSEffectShaderMaterial_Create()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_Allocate(DAT_1438cc980, 184, 0, 0);
    if (result != 0) {
        BSEffectShaderMaterial_ctor(result);
    }
}
}   // namespace f4m_1428848c0

// @f4 0x142884910
// BSEffectShaderMaterial::CopyMembers   bseffectshadermaterial.cpp:98
namespace f4m_142884920 {
// src: PC_PDB_2019 0x142884920 (declaration types; members are read and written at byte offsets)

uint8_t* BSFixedString_op_assign(uint8_t*, uint8_t*);
void BSShaderMaterial_CopyMembers(uint8_t*, uint8_t*);

void BSEffectShaderMaterial_CopyMembers(uint8_t* self, uint8_t* a1)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t t0;
    uint64_t t1;
    int32_t r2;
    uint64_t t3;
    uint64_t t4;
    int32_t r5;
    uint64_t t6;
    uint64_t t7;
    int32_t r8;
    uint64_t t9;
    uint64_t t10;
    int32_t r11;
    uint64_t t12;
    uint64_t t13;
    int32_t r14;
    BSShaderMaterial_CopyMembers(self, a1);
    t0 = *(uint64_t*)(self + 0x58);
    t1 = *(uint64_t*)(a1 + 0x58);
    if ((t0 != t1)) {
        if ((t1 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
            v0 = t1;
        } else {
            v0 = (uint64_t)0;
        }
        *(uint64_t*)(self + 0x58) = v0;
        if ((t0 != (uint64_t)0)) {
            r2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t0 + 0x8));
            if ((r2 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0) + 0x8))();
            }
        }
    }
    t3 = *(uint64_t*)(self + 0x60);
    t4 = *(uint64_t*)(a1 + 0x60);
    if ((t3 != t4)) {
        if ((t4 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t4 + 0x8));
            v1 = t4;
        } else {
            v1 = (uint64_t)0;
        }
        *(uint64_t*)(self + 0x60) = v1;
        if ((t3 != (uint64_t)0)) {
            r5 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t3 + 0x8));
            if ((r5 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t3) + 0x8))();
            }
        }
    }
    t6 = *(uint64_t*)(self + 0x68);
    t7 = *(uint64_t*)(a1 + 0x68);
    if ((t6 != t7)) {
        if ((t7 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t7 + 0x8));
            v2 = t7;
        } else {
            v2 = (uint64_t)0;
        }
        *(uint64_t*)(self + 0x68) = v2;
        if ((t6 != (uint64_t)0)) {
            r8 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t6 + 0x8));
            if ((r8 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t6) + 0x8))();
            }
        }
    }
    t9 = *(uint64_t*)(self + 0x70);
    t10 = *(uint64_t*)(a1 + 0x70);
    if ((t9 != t10)) {
        if ((t10 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t10 + 0x8));
            v3 = t10;
        } else {
            v3 = (uint64_t)0;
        }
        *(uint64_t*)(self + 0x70) = v3;
        if ((t9 != (uint64_t)0)) {
            r11 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t9 + 0x8));
            if ((r11 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t9) + 0x8))();
            }
        }
    }
    t12 = *(uint64_t*)(self + 0x78);
    t13 = *(uint64_t*)(a1 + 0x78);
    if ((t12 != t13)) {
        if ((t13 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t13 + 0x8));
            v4 = t13;
        } else {
            v4 = (uint64_t)0;
        }
        *(uint64_t*)(self + 0x78) = v4;
        if ((t12 != (uint64_t)0)) {
            r14 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t12 + 0x8));
            if ((r14 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t12) + 0x8))();
            }
        }
    }
    *(uint32_t*)(self + 0x38) = *(uint32_t*)(a1 + 0x38);
    *(uint32_t*)(self + 0x3c) = *(uint32_t*)(a1 + 0x3c);
    *(uint32_t*)(self + 0x40) = *(uint32_t*)(a1 + 0x40);
    *(uint32_t*)(self + 0x44) = *(uint32_t*)(a1 + 0x44);
    *(uint32_t*)(self + 0x80) = *(uint32_t*)(a1 + 0x80);
    *(uint32_t*)(self + 0x48) = *(uint32_t*)(a1 + 0x48);
    *(uint32_t*)(self + 0x4c) = *(uint32_t*)(a1 + 0x4c);
    *(uint32_t*)(self + 0x50) = *(uint32_t*)(a1 + 0x50);
    *(uint32_t*)(self + 0x54) = *(uint32_t*)(a1 + 0x54);
    *(uint32_t*)(self + 0x84) = *(uint32_t*)(a1 + 0x84);
    BSFixedString_op_assign((self + 0x88), (a1 + 0x88));
    BSFixedString_op_assign((self + 0x90), (a1 + 0x90));
    BSFixedString_op_assign((self + 0x98), (a1 + 0x98));
    BSFixedString_op_assign((self + 0xa8), (a1 + 0xa8));
    BSFixedString_op_assign((self + 0xa0), (a1 + 0xa0));
    *(uint8_t*)(self + 0xb4) = (uint8_t)*(uint8_t*)(a1 + 0xb4);
    *(uint8_t*)(self + 0xb5) = (uint8_t)*(uint8_t*)(a1 + 0xb5);
    *(uint8_t*)(self + 0xb6) = (uint8_t)*(uint8_t*)(a1 + 0xb6);
    *(uint32_t*)(self + 0xb0) = *(uint32_t*)(a1 + 0xb0);
}
}   // namespace f4m_142884920

// @f4 0x142884b00
// BSEffectShaderMaterial::ComputeCRC32   bseffectshadermaterial.cpp:162
namespace f4m_142884b10 {
struct Object;

struct Object
{
    uint8_t pad0[0x38];
    float m38;
    float m3c;
    float m40;
    float m44;
    float m48;
    float m4c;
    float m50;
    float m54;
    uint8_t pad58[0x28];
    float m80;
    float m84;
    unsigned char m88;
    uint8_t pad89[0x7];
    unsigned char m90;
    uint8_t pad91[0x7];
    unsigned char m98;
    uint8_t pad99[0x7];
    unsigned char ma0;
    uint8_t pada1[0x7];
    unsigned char ma8;
    uint8_t pada9[0x7];
    float mb0;
    unsigned char mb4;
    unsigned char mb5;
    unsigned char mb6;
};

struct StackObj20
{
    float m0;
    float m4;
    float m8;
    float mc;
    float m10;
    float m14;
    float m18;
    float m1c;
    float m20;
    float m24;
    float m28;
    unsigned char m2c;
    unsigned char m2d;
    unsigned char m2e;
    unsigned char m2f;
};

void BSCRC32_GenerateCRC(void*, const char*, int, int);
void BSCRC32_GenerateCRC_2(void*, void*, int, int);
const char* BSFixedString_QString(void*);
uint32_t BSShaderMaterial_ComputeCRC32(void*);

uint32_t BSEffectShaderMaterial_ComputeCRC32(Object* apArg1, uint32_t apArg2, bool apArg3)
{
    uint32_t crc;
    StackObj20 data;
    crc = BSShaderMaterial_ComputeCRC32(apArg1);
    const char* text = BSFixedString_QString(&apArg1->m88);
    BSCRC32_GenerateCRC(&crc, text, 2, crc);
    text = BSFixedString_QString(&apArg1->m90);
    BSCRC32_GenerateCRC(&crc, text, 2, crc);
    text = BSFixedString_QString(&apArg1->m98);
    BSCRC32_GenerateCRC(&crc, text, 2, crc);
    text = BSFixedString_QString(&apArg1->ma8);
    BSCRC32_GenerateCRC(&crc, text, 2, crc);
    text = BSFixedString_QString(&apArg1->ma0);
    BSCRC32_GenerateCRC(&crc, text, 2, crc);
    uint8_t b4 = apArg1->mb4;
    float f3c = apArg1->m3c;
    data.m0 = apArg1->m38;
    float f40 = apArg1->m40;
    data.m4 = f3c;
    data.m2c = b4;
    uint8_t b5 = apArg1->mb5;
    float f44 = apArg1->m44;
    data.m8 = f40;
    float f80 = apArg1->m80;
    data.m2d = b5;
    uint8_t b6 = apArg1->mb6;
    data.m10 = f80;
    float f48 = apArg1->m48;
    data.mc = f44;
    data.m2f = 0;
    data.m2e = b6;
    float f4c = apArg1->m4c;
    data.m14 = f48;
    float f50 = apArg1->m50;
    data.m18 = f4c;
    float f54 = apArg1->m54;
    data.m1c = f50;
    float f84 = apArg1->m84;
    data.m20 = f54;
    float fb0 = apArg1->mb0;
    data.m24 = f84;
    data.m28 = fb0;
    uint32_t result;
    BSCRC32_GenerateCRC_2(&result, &data, 0x30, crc);
    return result;
}
}   // namespace f4m_142884b10

// @f4 0x142884c90
// BSEffectShaderMaterial::GetDefault   bseffectshadermaterial.cpp:88
namespace f4m_142884ca0 {
extern void* BSEffectShaderMaterial_pEffectDefault;

void* BSEffectShaderMaterial_GetDefault()
{
    return BSEffectShaderMaterial_pEffectDefault;
}
}   // namespace f4m_142884ca0

// @f4 0x142884ca0
// BSEffectShaderMaterial::GetType   bseffectshadermaterial.cpp:128
namespace f4m_142884cb0 {
class BSEffectShaderMaterial;

unsigned int BSEffectShaderMaterial_GetType(const BSEffectShaderMaterial*)
{
    return 1u;
}
}   // namespace f4m_142884cb0

// @f4 0x142884fc0
// BSEffectShaderMaterial::CreateDefault   bseffectshadermaterial.cpp:27
namespace f4m_142884fd0 {
extern void* BSEffectShaderMaterial_pEffectDefault;
extern void* DAT_1459d96a0;
struct Description_142884fd0 {
    char data[0xb8];
};
void BSEffectShaderMaterial_ctor(Description_142884fd0* description);
void BSEffectShaderMaterial_dtor(Description_142884fd0* description);
void* BSMaterialManager_RegisterMaterial(void* factory, Description_142884fd0* description, void* a, void* b);

// Creates the object at 0x146732ca0 once, from a description built by BSEffectShaderMaterial_ctor.
void BSEffectShaderMaterial_CreateDefault()
{
    if (!BSEffectShaderMaterial_pEffectDefault) {
        Description_142884fd0 description;
        BSEffectShaderMaterial_ctor(&description);
        BSEffectShaderMaterial_pEffectDefault = BSMaterialManager_RegisterMaterial(DAT_1459d96a0, &description, 0, 0);
        BSEffectShaderMaterial_dtor(&description);
    }
}
}   // namespace f4m_142884fd0

// @f4 0x142885020
// BSEffectShaderMaterial::DestroyDefault   bseffectshadermaterial.cpp:40
namespace f4m_142885030 {
extern void* DAT_1459d96a0;
extern void* BSEffectShaderMaterial_pEffectDefault;
void BSMaterialManager_UnregisterMaterial(void*, void*);

void BSEffectShaderMaterial_DestroyDefault()
{
    BSMaterialManager_UnregisterMaterial(DAT_1459d96a0, BSEffectShaderMaterial_pEffectDefault);
    BSEffectShaderMaterial_pEffectDefault = 0;
}
}   // namespace f4m_142885030

// @f4 0x1428851f0
// <lambda_96a68235b23f43fc68d3b86b40146b43>::<lambda_96a68235b23f43fc68d3b86b40146b43>   bsqueuedresourcecollection.h:216
namespace f4m_142885200 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_96a68235_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_142885200

// @f4 0x142885200
// <lambda_96a68235b23f43fc68d3b86b40146b43>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_142885210 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_96a68235_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_142885210

// @f4 0x142885290
// <lambda_d86eeb18aebc126531e0075355b8b5e0>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1428852a0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_d86eeb18_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1428852a0

// @f4 0x1428852b0
// <lambda_d86eeb18aebc126531e0075355b8b5e0>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1428852c0 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_d86eeb18(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_1428852c0

// @f4 0x1428852e0
// BSCRC32::CRC<`BSEffectShaderMaterial::ComputeCRC32'::`2'::Databuffer>   bscrc32.h:107
namespace f4m_1428852f0 {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

struct Object;
void BSCRC32_GenerateCRC_2(Handle* handle, Object* object, int kind, uint32_t value);

// The kind-48 handle for the object and value.
uint32_t BSCRC32_CRC(Object* object, uint32_t value)
{
    Handle handle;
    BSCRC32_GenerateCRC_2(&handle, object, 48, value);
    return handle.value;
}
}   // namespace f4m_1428852f0

// @f4 0x142885310
// BSCRC32::CRC<`BSEffectShaderMaterial::ComputeCRC32'::`2'::Databuffer,BSIntToType<48> >   bscrc32.h:71
namespace f4m_142885320 {
void BSCRC32_GenerateCRC_2(uint32_t* result, const void* data, uint32_t size, uint32_t seed);  // checksum of a block of bytes

// Returns the checksum of the 0x30-byte object, continuing from seed.
uint32_t BSCRC32_CRC_2(const void* object, uint32_t seed, void* unused)
{
    uint32_t result;
    BSCRC32_GenerateCRC_2(&result, object, 0x30, seed);
    return result;
}
}   // namespace f4m_142885320

// @f4 0x142885340
// BSEffectShaderMaterial::`scalar deleting destructor'
namespace f4m_142885350 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSEffectShaderMaterial_dtor(void*, int);

void* BSEffectShaderMaterial_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSEffectShaderMaterial_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142885350

// @f4 0x142b4e220
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142b4e230 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142b4e230

// @f4 0x142c0adf0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142c0ae00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142c0ae00

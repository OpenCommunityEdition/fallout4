#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include "NiObject.h"
#include "NiPoint3.h"

// @f4 0x141cd7c50
// BSMergeInstancedTriShape::CopyMembers   bsmergeinstancedtrishape.cpp:65
namespace f4m_141cd7c60 {
uint64_t BSTriShape_CopyMembers();
uint64_t BSGraphics_Renderer_IncRef(uint64_t, uint64_t);
uint64_t BSGraphics_Renderer_IncRef_2(uint64_t, uint64_t);

extern unsigned char BSGraphics_gRenderer[];

uint64_t BSMergeInstancedTriShape_CopyMembers(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = BSTriShape_CopyMembers();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x170);
    if (value2 == 0) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x178);
        if (value3 == 0) {
            return callResult1;
        }
        const uint64_t callResult2 = BSGraphics_Renderer_IncRef(reinterpret_cast<uintptr_t>(BSGraphics_gRenderer), value3);
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x178);
        *reinterpret_cast<uint64_t*>(arg2 + 0x178) = value5;
        return value5;
    }
    const uint64_t callResult2 = BSGraphics_Renderer_IncRef_2(reinterpret_cast<uintptr_t>(BSGraphics_gRenderer), value2);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x170);
    *reinterpret_cast<uint64_t*>(arg2 + 0x170) = value4;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x178);
    if (value6 == 0) {
        return value4;
    }
    BSGraphics_Renderer_IncRef(reinterpret_cast<uintptr_t>(BSGraphics_gRenderer), value6);
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1 + 0x178);
    *reinterpret_cast<uint64_t*>(arg2 + 0x178) = value8;
    return value8;
}
}   // namespace f4m_141cd7c60

// @f4 0x141cd7cd0
// BSMergeInstancedTriShape::LoadBinary   bsmergeinstancedtrishape.cpp:86
namespace f4m_141cd7ce0 {
class BSMergeInstancedTriShape;

void BSMergeInstancedTriShape_LoadBinary(BSMergeInstancedTriShape*)
{
}
}   // namespace f4m_141cd7ce0

// @f4 0x141cd7ce0
// BSMergeInstancedTriShape::LinkObject   bsmergeinstancedtrishape.cpp:92
namespace f4m_141cd7cf0 {
void BSTriShape_LinkObject();

void BSMergeInstancedTriShape_LinkObject(void)
{
    BSTriShape_LinkObject();
    return;
}
}   // namespace f4m_141cd7cf0

// @f4 0x141cd7cf0
// BSMergeInstancedTriShape::RegisterStreamables   bsmergeinstancedtrishape.cpp:97
namespace f4m_141cd7d00 {
void BSTriShape_RegisterStreamables();

void BSMergeInstancedTriShape_RegisterStreamables(void)
{
    BSTriShape_RegisterStreamables();
    return;
}
}   // namespace f4m_141cd7d00

// @f4 0x141cd7d00
// BSMergeInstancedTriShape::SaveBinary   bsmergeinstancedtrishape.cpp:102
namespace f4m_141cd7d10 {
class BSMergeInstancedTriShape;

void BSMergeInstancedTriShape_SaveBinary(BSMergeInstancedTriShape*)
{
}
}   // namespace f4m_141cd7d10

// @f4 0x141cd7d10
// BSMergeInstancedTriShape::IsEqual   bsmergeinstancedtrishape.cpp:108
namespace f4m_141cd7d20 {
class BSMergeInstancedTriShape;

bool BSMergeInstancedTriShape_IsEqual(const BSMergeInstancedTriShape*)
{
    return false;
}
}   // namespace f4m_141cd7d20

// @f4 0x141cd7df0
// BSMergeInstancedTriShape::BSMergeInstancedTriShape   bsmergeinstancedtrishape.cpp:33
namespace f4m_141cd7e00 {
struct Object
{
	void** pVtable;
	char pad08[0x168];
	unsigned __int64 u170;
	unsigned __int64 u178;
};
extern void* DAT_142e31c58[];
void BSTriShape_ctor(Object* apThis);

Object* BSMergeInstancedTriShape_ctor(Object* apThis)
{
	BSTriShape_ctor(apThis);
	apThis->pVtable = DAT_142e31c58;
	apThis->u170 = 0;
	apThis->u178 = 0;
	return apThis;
}
}   // namespace f4m_141cd7e00

// @f4 0x141cd7e30
// BSMergeInstancedTriShape::BSMergeInstancedTriShape   bsmergeinstancedtrishape.cpp:40
namespace f4m_141cd7e40 {
extern char DAT_142e31c58;
extern float NiPoint3_UNIT_ALL;
extern float DAT_1438487d4;
extern float DAT_1438487d8;
extern char DAT_1436d8ca8;
extern char DAT_1436d8cac;
extern uint32_t NiObjectNET_ms_eCopyType;
extern uint8_t NiObjectNET_ms_cAppendCharacter;

struct ShapeObject_141cd7e40
{
    void* vtable;                  
    uint8_t unk08[0x168];          
    void* unk170;                  
    void* unk178;                  
};

struct Local1_141cd7e40
{
    uint32_t unk00;                
    uint32_t unk04;                
    uint32_t unk08;                
    uint32_t unk0c;                
    void* unk10;                   
    uint64_t unk18;                
    void* unk20;                   
    uint64_t unk28;                
};

struct Local2_141cd7e40
{
    uint32_t unk00;                
    uint32_t unk04;                
    uint32_t unk08;                
    uint32_t unk0c;                
    void* unk10;                   
    uint64_t unk18;                
    void* unk20;                   
    uint32_t unk28;                
    uint8_t unk2c;                 
    float unk30;                   
    float unk34;                   
    float unk38;                   
};

struct StackData_141cd7e40
{
    void* scratch;                 
    Local1_141cd7e40 local1;       
    Local2_141cd7e40 local2;       
};

extern "C" void BSTriShape_ctor(ShapeObject_141cd7e40* shape, void* record);
extern "C" void BSTriShape_CopyMembers(void* record, ShapeObject_141cd7e40* shape, void* scratch);
extern "C" void BSTScatterTableBase_dtor(Local2_141cd7e40* data);
extern "C" void BSTScatterTableBase_dtor_2(Local1_141cd7e40* data);

ShapeObject_141cd7e40* BSMergeInstancedTriShape_ctor_2(ShapeObject_141cd7e40* shape, void* record)
{
    BSTriShape_ctor(shape, record);
    shape->vtable = &DAT_142e31c58;
    shape->unk170 = 0;
    shape->unk178 = 0;

    StackData_141cd7e40 data;
    data.local1.unk04 = 0;
    data.local1.unk08 = 0;
    data.local1.unk0c = 0;
    data.local2.unk30 = NiPoint3_UNIT_ALL;
    data.local2.unk34 = DAT_1438487d4;
    data.local2.unk38 = DAT_1438487d8;
    data.local1.unk10 = &DAT_1436d8ca8;
    data.local1.unk20 = 0;
    data.local2.unk10 = &DAT_1436d8cac;
    data.local2.unk04 = 0;
    data.local2.unk08 = 0;
    data.local2.unk28 = NiObjectNET_ms_eCopyType;
    data.local2.unk0c = 0;
    data.local2.unk20 = 0;
    data.local2.unk2c = NiObjectNET_ms_cAppendCharacter;

    BSTriShape_CopyMembers(record, shape, &data.scratch);
    BSTScatterTableBase_dtor(&data.local2);
    BSTScatterTableBase_dtor_2(&data.local1);
    return shape;
}
}   // namespace f4m_141cd7e40

// @f4 0x141cd7f30
// BSMergeInstancedTriShape::~BSMergeInstancedTriShape   bsmergeinstancedtrishape.cpp:46
namespace f4m_141cd7f40 {
// The object owning the two heap blocks.  src: reasoned name
struct Object {
    void*    vtable;     // +0x000
    uint8_t  pad008[0x168];
    void*    field170;   // +0x170
    void*    field178;   // +0x178
};

// The vtable restored by the destructor.  src: reasoned name
extern "C" char DAT_142e31c58[];

// The two block allocators.  src: reasoned name
extern "C" char BSGraphics_gRenderer[];
extern "C" char BSGraphics_gRenderer[];

extern "C" void BSGraphics_Renderer_DecRef(void* allocator, void* block);
extern "C" void BSGraphics_Renderer_DecRef_2(void* allocator, void* block);
extern "C" void BSTriShape_dtor(Object* self);

// Releases the two blocks and runs the base destructor.  src: reasoned name
void BSMergeInstancedTriShape_dtor(Object* self)
{
    self->vtable = DAT_142e31c58;

    if (self->field170 != NULL)
    {
        BSGraphics_Renderer_DecRef(BSGraphics_gRenderer, self->field170);
        self->field170 = NULL;
    }

    if (self->field178 != NULL)
    {
        BSGraphics_Renderer_DecRef_2(BSGraphics_gRenderer, self->field178);
        self->field178 = NULL;
    }

    BSTriShape_dtor(self);
}
}   // namespace f4m_141cd7f40

// @f4 0x141cd7fa0
// BSMergeInstancedTriShape::GetStartIndex   bsmergeinstancedtrishape.cpp:203
namespace f4m_141cd7fb0 {
struct Counter {
    int32_t BSMergeInstancedTriShape_GetStartIndex(uint32_t flags) const;

    uint8_t unk000[0x1a0];
    int32_t counts[32];
};

// Returns three times the sum of the first counts when bit 7 is set.
int32_t Counter::BSMergeInstancedTriShape_GetStartIndex(uint32_t flags) const {
    int32_t total = 0;
    if ((flags & 0x80) > 0) {
        uint32_t count = flags & ~0x80u;
        for (uint32_t i = 0; i < count; ++i) {
            total += counts[i];
        }
    }
    return total * 3;
}
}   // namespace f4m_141cd7fb0

// @f4 0x141cd8030
// BSMergeInstancedTriShape::GetNumPrimitivesAtLodMode   bsmergeinstancedtrishape.cpp:228
namespace f4m_141cd8040 {
class BSTriShape
{
public:
    uint64_t unk00[46];
};

class BSMergeInstancedTriShape : public BSTriShape
{
public:
    unsigned int GetNumPrimitivesAtLodMode(unsigned int auiLODMode) const;

    void* pShapeDataBuffer;
    void* pLookupTableBuffer;
    uint32_t pVertexShaderConstants[8];
    unsigned int NumberOfPrimitivesInLodLevelA[3];
};

// src: PC_PDB_2019 0x141cd8040
unsigned int BSMergeInstancedTriShape::GetNumPrimitivesAtLodMode(unsigned int auiLODMode) const
{
    unsigned int uiTotal = 0;
    if ((auiLODMode & 0x80) > 0)
    {
        uiTotal = NumberOfPrimitivesInLodLevelA[auiLODMode & ~0x80u];
    }
    else
    {
        for (unsigned int i = 0; i < auiLODMode; ++i)
        {
            uiTotal += NumberOfPrimitivesInLodLevelA[i];
        }
    }
    return uiTotal;
}
}   // namespace f4m_141cd8040

// @f4 0x141cd80c0
// BSMergeInstancedTriShape::SetupVertexShaderConstants   bsmergeinstancedtrishape.cpp:114
namespace f4m_141cd80d0 {
struct Settings_141cd80d0 {
    uint8_t unk000[0x180];
    uint32_t unk180;
    uint32_t unk184;
    uint32_t unk188;
    uint32_t unk18c;
    uint32_t unk190;
    uint32_t unk194;
    uint64_t unk198;
};

void BSMergeInstancedTriShape_SetupVertexShaderConstants(Settings_141cd80d0* self, uint64_t mask, uint32_t value)
{
    uint64_t zero = 0;
    if (mask & 0x200800000000000ULL)
        self->unk180 = (uint32_t)(mask >> 14) & 0x3c;
    else
        self->unk180 = (uint32_t)zero;
    if (mask & 0x401000000000000ULL)
        self->unk184 = (uint32_t)(mask >> 18) & 0x3c;
    else
        self->unk184 = (uint32_t)zero;
    if (mask & 0x80200000000000ULL)
        self->unk188 = (uint32_t)(mask >> 6) & 0x3c;
    else
        self->unk188 = (uint32_t)zero;
    if (mask & 0x802000000000000ULL)
        self->unk18c = (uint32_t)(mask >> 22) & 0x3c;
    else
        self->unk18c = (uint32_t)zero;
    self->unk190 = (uint32_t)(mask << 2) & 0x3c;
    self->unk194 = value;
    self->unk198 = zero;
}
}   // namespace f4m_141cd80d0

// @f4 0x141cd8190
// BSMergeInstancedTriShape::SetupShapeDataBuffer   bsmergeinstancedtrishape.cpp:163
namespace f4m_141cd81a0 {
uint64_t BSGraphics_Renderer_CreateStructuredBuffer(uint64_t, uint32_t, uint64_t, uint32_t, uint8_t, uint64_t, uint8_t, uint8_t);

extern unsigned char BSGraphics_gRenderer[];

uint64_t BSMergeInstancedTriShape_SetupShapeDataBuffer(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t callResult1 = BSGraphics_Renderer_CreateStructuredBuffer(reinterpret_cast<uintptr_t>(BSGraphics_gRenderer), static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x50), arg3, 0, 0, arg2, 0, 0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x170) = callResult1;
    return callResult1;
}
}   // namespace f4m_141cd81a0

// @f4 0x141cd81e0
// BSMergeInstancedTriShape::SetupShapeIdLookupTable   bsmergeinstancedtrishape.cpp:172
namespace f4m_141cd81f0 {
struct Object;

struct Object
{
	char pad00[0x178];
	unsigned __int64 u178;
};

extern char BSGraphics_gRenderer[];
unsigned __int64 BSGraphics_Renderer_CreateByteBuffer(void*, unsigned int, unsigned __int64);

void BSMergeInstancedTriShape_SetupShapeIdLookupTable(Object* apThis, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	unsigned __int64 r0 = BSGraphics_Renderer_CreateByteBuffer(BSGraphics_gRenderer, (unsigned int)auiArg2, auiArg1);
	unsigned __int64 v0 = r0;
	apThis->u178 = v0;
}
}   // namespace f4m_141cd81f0

// @f4 0x141cd8210
// BSMergeInstancedTriShape::OnVisible   bsmergeinstancedtrishape.cpp:184
namespace f4m_141cd8220 {
extern __declspec(thread) int etMemContextS;

struct Settings {
    uint8_t pad0[0x11d];
    uint8_t mode;
    uint8_t value;
};

struct Inner {
    uint8_t pad0[0x48];
    Settings* settings;
};

int BSMergeInstancedTriShape_GetNumPrimitivesAtLodMode(void* data, uint32_t value) throw();
void BSGeometry_OnVisible(void* data, void* value) throw();

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = etMemContextS; etMemContextS = value; }
    ~ContextGuard() { etMemContextS = saved; }
};

class Data {
public:
    uint8_t pad0[0x138];
    Inner* inner;
    void BSMergeInstancedTriShape_OnVisible(void* arg);
};

void Data::BSMergeInstancedTriShape_OnVisible(void* arg)
{
    ContextGuard guard(0x3f);
    Settings* s = inner->settings;
    uint32_t value = s->value;
    bool other = s->mode != 2;
    bool first = BSMergeInstancedTriShape_GetNumPrimitivesAtLodMode(this, value) != 0;
    if (other) {
        other = BSMergeInstancedTriShape_GetNumPrimitivesAtLodMode(this, value | 0x80) != 0;
    }
    if (first || other) {
        BSGeometry_OnVisible(this, arg);
    }
}
}   // namespace f4m_141cd8220

// @f4 0x141cd82e0
// BSMergeInstancedTriShape::GetRenderable   bsmergeinstancedtrishape.cpp:263
namespace f4m_141cd82f0 {
class BSMergeInstancedTriShape
{
public:
    unsigned int GetNumPrimitivesAtLodMode(unsigned int auiLODMode) const;
    bool GetRenderable(unsigned int auiLODMode, unsigned int auiFadeLOD, bool abMeshLODFade);
};

// src: PC_PDB_2019 0x141cd82f0
bool BSMergeInstancedTriShape::GetRenderable(unsigned int auiLODMode, unsigned int auiFadeLOD, bool abMeshLODFade)
{
    bool lodRenderable = GetNumPrimitivesAtLodMode(auiLODMode) != 0;
    bool fadeRenderable = abMeshLODFade;
    if (abMeshLODFade)
        fadeRenderable = GetNumPrimitivesAtLodMode(auiFadeLOD) != 0;
    return lodRenderable || fadeRenderable;
}
}   // namespace f4m_141cd82f0

// @f4 0x141cd8360
// BSMergeInstancedTriShape::`scalar deleting destructor'
namespace f4m_141cd8370 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void BSMergeInstancedTriShape_dtor(void*, int);

void* BSMergeInstancedTriShape_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSMergeInstancedTriShape_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141cd8370

// @f4 0x141cd83c0
// BSMergeInstancedTriShape::GetRTTI   bsmergeinstancedtrishape.h:65
namespace f4m_141cd83d0 {
class NiRTTI;
class BSMergeInstancedTriShape;
extern const NiRTTI BSMergeInstancedTriShape_ms_RTTI;

// src: RTTI identifies the receiver of BSMergeInstancedTriShape_GetRTTI_f. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSMergeInstancedTriShape_GetRTTI(const BSMergeInstancedTriShape*)
{
    return &BSMergeInstancedTriShape_ms_RTTI;
}
}   // namespace f4m_141cd83d0

// @f4 0x141cd83d0
// BSMergeInstancedTriShape::GetRenderableTris   bsmergeinstancedtrishape.h:89
namespace f4m_141cd83e0 {
void BSMergeInstancedTriShape_GetNumPrimitivesAtLodMode();

void BSMergeInstancedTriShape_GetRenderableTris(void)
{
    BSMergeInstancedTriShape_GetNumPrimitivesAtLodMode();
    return;
}
}   // namespace f4m_141cd83e0

// @f4 0x141cd83e0
// BSMergeInstancedTriShape::IsBSMergeInstancedTriShape   bsmergeinstancedtrishape.h:73
namespace f4m_141cd83f0 {
class BSMergeInstancedTriShape;

BSMergeInstancedTriShape* BSMergeInstancedTriShape_IsBSMergeInstancedTriShape(BSMergeInstancedTriShape* self)
{
    return self;
}
}   // namespace f4m_141cd83f0

// @f4 0x141cd83f0
// BSFadeNode::IsMeshLODFading   bsfadenode.h:302
namespace f4m_141cd8400 {
bool BSFadeNode_IsMeshLODFading(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x11d) != 0x2u;
}
}   // namespace f4m_141cd8400

// @f4 0x141cd8400
// BSFadeNode::QCurrentMeshLODFadingLevel   bsfadenode.h:301
namespace f4m_141cd8410 {
// Reasoned: the flag byte at 0x11e with bit 7 forced on.
struct FUN_141cd8410_Object
{
    uint32_t BSFadeNode_QCurrentMeshLODFadingLevel() const;

    uint8_t unk000[0x11e];
    uint8_t flags; // 0x11e
};

uint32_t FUN_141cd8410_Object::BSFadeNode_QCurrentMeshLODFadingLevel() const
{
    return flags | 0x80;
}
}   // namespace f4m_141cd8410

// @f4 0x141cd8410
// BSFadeNode::QCurrentMeshLODLevel   bsfadenode.h:299
namespace f4m_141cd8420 {
// movzx eax, byte ptr [rcx + 0x11e]. // src: reasoned name

unsigned char BSFadeNode_QCurrentMeshLODLevel(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x11e);
}
}   // namespace f4m_141cd8420

// @f4 0x142af4dc0
// `dynamic initializer for 'BSMergeInstancedTriShape::ms_RTTI''   bsmergeinstancedtrishape.cpp:61
namespace f4m_142af4dd0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSMergeInstancedTriShape_ms_RTTI;
extern TypeInfo BSTriShape_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSMergeInstancedTriShape type by name.  src: STRING "BSMergeInstancedTriShape"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSMergeInstancedTriShape_ms_RTTI, "BSMergeInstancedTriShape", &BSTriShape_ms_RTTI);
}
}   // namespace f4m_142af4dd0

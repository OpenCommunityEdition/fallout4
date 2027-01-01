#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x142825570
// BSGrassShaderProperty::CopyMembers   bsgrassshaderproperty.cpp:166
namespace f4m_142825580 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0xf0];
	unsigned int uf0;
	unsigned int uf4;
};

struct Arg1
{
	char pad00[0xf0];
	unsigned int uf0;
	unsigned int uf4;
};

void BSLightingShaderProperty_CopyMembers();

void BSGrassShaderProperty_CopyMembers(Object* apThis, Arg1* apArg1)
{
	BSLightingShaderProperty_CopyMembers();
	apArg1->uf0 = apThis->uf0;
	unsigned int v0 = apThis->uf4;
	apArg1->uf4 = v0;
}
}   // namespace f4m_142825580

// @f4 0x1428255b0
// BSGrassShaderProperty::LoadBinary   bsgrassshaderproperty.cpp:56
namespace f4m_1428255c0 {
void BSLightingShaderProperty_LoadBinary();

void BSGrassShaderProperty_LoadBinary(void)
{
    BSLightingShaderProperty_LoadBinary();
    return;
}
}   // namespace f4m_1428255c0

// @f4 0x1428255c0
// BSGrassShaderProperty::LinkObject   bsgrassshaderproperty.cpp:65
namespace f4m_1428255d0 {
void BSShaderProperty_LinkObject();

void BSGrassShaderProperty_LinkObject(void)
{
    BSShaderProperty_LinkObject();
    return;
}
}   // namespace f4m_1428255d0

// @f4 0x1428255d0
// BSGrassShaderProperty::RegisterStreamables   bsgrassshaderproperty.cpp:77
namespace f4m_1428255e0 {
void BSShaderProperty_RegisterStreamables();

void BSGrassShaderProperty_RegisterStreamables(void)
{
    BSShaderProperty_RegisterStreamables();
    return;
}
}   // namespace f4m_1428255e0

// @f4 0x1428255e0
// BSGrassShaderProperty::SaveBinary   bsgrassshaderproperty.cpp:86
namespace f4m_1428255f0 {
void BSShaderProperty_SaveBinary();

void BSGrassShaderProperty_SaveBinary(void)
{
    BSShaderProperty_SaveBinary();
    return;
}
}   // namespace f4m_1428255f0

// @f4 0x1428255f0
// BSGrassShaderProperty::IsEqual   bsgrassshaderproperty.cpp:96
namespace f4m_142825600 {
bool BSGrassShaderProperty_IsEqual(const void* left, const void* right)
{
    return left == right;
}
}   // namespace f4m_142825600

// @f4 0x142825600
// BSGrassShaderProperty::CreateObject   bsgrassshaderproperty.cpp:23
namespace f4m_142825610 {
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* BSGrassShaderProperty_ctor(void* obj);
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);

struct AutoTag_142825610 {
    uint32_t prev;

    AutoTag_142825610(uint32_t v)
    {
        prev = etMemContextS;
        etMemContextS = v;
    }

    ~AutoTag_142825610()
    {
        etMemContextS = prev;
    }
};

static inline void* GetMemMgr_142825610()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Allocates and constructs a 0x138-byte object under TLS tag 0x3b.
// src: reasoned name
void* AllocWithTag_142825610()
{
    AutoTag_142825610 guard(0x3b);
    void* obj = MemoryManager_Allocate(GetMemMgr_142825610(), 0x138, 0, false);
    if (obj) {
        return BSGrassShaderProperty_ctor(obj);
    }
    return 0;
}
}   // namespace f4m_142825610

// @f4 0x142825690
// BSGrassShaderProperty::PostLinkObject   bsgrassshaderproperty.cpp:102
namespace f4m_1428256a0 {
// src: PC_PDB_2019 0x1428256a0
class NiStream;

class NiObjectNET
{
public:
    virtual void PostLinkObject(NiStream& kStream);
};

class BSLightingShaderProperty : public NiObjectNET
{
};

class BSGrassShaderProperty : public BSLightingShaderProperty
{
public:
    virtual void PostLinkObject(NiStream& kStream) override;
};

// src: PC_PDB_2019 0x1428256a0
void BSGrassShaderProperty::PostLinkObject(NiStream& kStream)
{
    NiObjectNET::PostLinkObject(kStream);
}
}   // namespace f4m_1428256a0

// @f4 0x142825810
// BSGrassShaderProperty::QShader   bsgrassshaderproperty.cpp:133
namespace f4m_142825820 {
int BSGrassShaderProperty_QShader(void* self) { return 4; }
}   // namespace f4m_142825820

// @f4 0x142825820
// BSGrassShaderProperty::SetFadeParameters   bsgrassshaderproperty.cpp:176
namespace f4m_142825830 {
// Globals holding the two stored float intervals.
extern "C" {
extern float BSGrassShaderProperty_fGrassFadeParameters;
extern float DAT_146722d84;
extern float DAT_146722d88;
extern float DAT_146722d8c;
}

// BSGrassShaderProperty_SetFadeParameters: stores two float intervals (start, size) to globals.
// src: reasoned name from the store pattern and float bounds layout
void BSGrassShaderProperty_SetFadeParameters(float a, float b, float c, float d)
{
    BSGrassShaderProperty_fGrassFadeParameters = a;
    DAT_146722d84 = b - a;
    DAT_146722d8c = d - c;
    DAT_146722d88 = c;
}
}   // namespace f4m_142825830

// @f4 0x142825850
// CreateNS_BSGrassShaderProperty::Create   bsgrassshaderproperty.cpp:23
namespace f4m_142825860 {
void BSGrassShaderProperty_CreateObject();

void CreateNS_BSGrassShaderProperty_Create(void)
{
    BSGrassShaderProperty_CreateObject();
    return;
}
}   // namespace f4m_142825860

// @f4 0x142825860
// <lambda_62f22f16a6fe6dd897e0fe7b51e1475e>::<lambda_62f22f16a6fe6dd897e0fe7b51e1475e>   bsqueuedresourcecollection.h:216
namespace f4m_142825870 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_62f22f16_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_142825870

// @f4 0x142825870
// <lambda_62f22f16a6fe6dd897e0fe7b51e1475e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_142825880 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_62f22f16_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_142825880

// @f4 0x142825900
// <lambda_009c4fe1aeabf98338164aac1f15f0df>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_142825910 {
extern void* DAT_1458d0800;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool lambda_009c4fe1_op_call(void* context, void* const& item)
{
    BSResource_EntryDB_Force(DAT_1458d0800, item);
    return true;
}
}   // namespace f4m_142825910

// @f4 0x142825920
// <lambda_009c4fe1aeabf98338164aac1f15f0df>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_142825930 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_009c4fe1(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_142825930

// @f4 0x142825950
// BSGrassShaderProperty::`scalar deleting destructor'
namespace f4m_142825960 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSGrassShaderProperty_dtor(void*, int);

void* BSGrassShaderProperty_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSGrassShaderProperty_dtor(apArg1, apArg2);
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
}   // namespace f4m_142825960

// @f4 0x1428259b0
// BSGrassShaderProperty::GetRTTI   bsgrassshaderproperty.h:37
namespace f4m_1428259c0 {
struct NiRTTI;
extern const NiRTTI BSGrassShaderProperty_ms_RTTI;

class BSGrassShaderProperty {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSGrassShaderProperty::GetRTTI() const
{
    return &BSGrassShaderProperty_ms_RTTI;
}
}   // namespace f4m_1428259c0

// @f4 0x1428259c0
// BSGrassShaderProperty::QClampMode   bsgrassshaderproperty.h:74
namespace f4m_1428259d0 {
struct Obj {
    char m_pad_0x0[0xf0];
    int m_value;
};

int BSGrassShaderProperty_QClampMode(Obj* self) { return self->m_value; }
}   // namespace f4m_1428259d0

// @f4 0x1428259d0
// BSGrassShaderProperty::SetClampMode   bsgrassshaderproperty.h:78
namespace f4m_1428259e0 {
// BSGrassShaderProperty: stand-in for the grass shader property whose 32-bit
// flag at offset 0xf0 this setter writes.  src: RTTI (class key), virtual slot 65.
class BSGrassShaderProperty {
public:
    void BSGrassShaderProperty_SetClampMode(uint32_t value);

    uint64_t unk000;        // 0x000
    uint64_t unk008;        // 0x008
    uint64_t unk010;        // 0x010
    uint64_t unk018;        // 0x018
    uint64_t unk020;        // 0x020
    uint64_t unk028;        // 0x028
    uint64_t unk030;        // 0x030
    uint64_t unk038;        // 0x038
    uint64_t unk040;        // 0x040
    uint64_t unk048;        // 0x048
    uint64_t unk050;        // 0x050
    uint64_t unk058;        // 0x058
    uint64_t unk060;        // 0x060
    uint64_t unk068;        // 0x068
    uint64_t unk070;        // 0x070
    uint64_t unk078;        // 0x078
    uint64_t unk080;        // 0x080
    uint64_t unk088;        // 0x088
    uint64_t unk090;        // 0x090
    uint64_t unk098;        // 0x098
    uint64_t unk0A0;        // 0x0a0
    uint64_t unk0A8;        // 0x0a8
    uint64_t unk0B0;        // 0x0b0
    uint64_t unk0B8;        // 0x0b8
    uint64_t unk0C0;        // 0x0c0
    uint64_t unk0C8;        // 0x0c8
    uint64_t unk0D0;        // 0x0d0
    uint64_t unk0D8;        // 0x0d8
    uint64_t unk0E0;        // 0x0e0
    uint64_t unk0E8;        // 0x0e8
    uint32_t unk0F0;        // 0x0f0
};

void BSGrassShaderProperty::BSGrassShaderProperty_SetClampMode(uint32_t value)
{
    unk0F0 = value;
}
}   // namespace f4m_1428259e0

// @f4 0x1428259e0
// BSGrassShaderProperty::SetupGeometry   bsgrassshaderproperty.h:52
namespace f4m_1428259f0 {
// Always true (a trivial override).
bool BSGrassShaderProperty_SetupGeometry()
{
    return true;
}
}   // namespace f4m_1428259f0

// @f4 0x142b4b850
// `dynamic initializer for 'BSGrassShaderProperty::ms_RTTI''   bsgrassshaderproperty.cpp:107
namespace f4m_142b4b860 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSGrassShaderProperty_ms_RTTI;
extern TypeInfo BSShaderProperty_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSGrassShaderProperty type by name.  src: STRING "BSGrassShaderProperty"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSGrassShaderProperty_ms_RTTI, "BSGrassShaderProperty", &BSShaderProperty_ms_RTTI);
}
}   // namespace f4m_142b4b860

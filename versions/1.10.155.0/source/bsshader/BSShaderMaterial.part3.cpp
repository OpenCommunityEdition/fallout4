#include "f4_common.h"
#include <xutility>
#include "MemoryManager.h"
#include <vector>
#include "BSTArray.h"
#include <new>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x14283ad80
// BSShaderMaterial::ComputeCRC32   bsshadermaterial.cpp:127
namespace f4m_14283ad90 {
class Object;
struct Localm28;

#pragma pack(push, 1)
class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual unsigned int V6();
	char pad08[0x4];
	unsigned __int64 uc;
	char pad14[0x8];
	unsigned __int64 u1c;
};
#pragma pack(pop)

struct Localm28
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
};

void BSCRC32_GenerateCRC(void*, unsigned int, unsigned int);
void BSCRC32_GenerateCRC_2(void*, void*, unsigned int, unsigned int);

unsigned int BSShaderMaterial_ComputeCRC32(Object* apThis, unsigned int auiArg1)
{
	Localm28 kLocalm28;
	kLocalm28.u10 = auiArg1;
	kLocalm28.u14 = 0;
	kLocalm28.u0 = apThis->uc;
	kLocalm28.u8 = apThis->u1c;
	unsigned int r0 = apThis->V6();
	unsigned int uiHash;
	BSCRC32_GenerateCRC(&uiHash, r0, 0);
	unsigned int uiResult;
	BSCRC32_GenerateCRC_2(&uiResult, &kLocalm28, 0x18, uiHash);
	return uiResult;
}
}   // namespace f4m_14283ad90

// @f4 0x14283adf0
// BSShaderMaterial::CreateDefault   bsshadermaterial.cpp:30
namespace f4m_14283ae00 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    unsigned int m2c; // +0x2c
    int m30; // +0x30
};

extern unsigned char DAT_143097a68[];
extern void* DAT_1459d96a0;
extern void* BSShaderMaterial_pDefault;
void* BSMaterialManager_RegisterMaterial(void*, void*, int, int);

void BSShaderMaterial_CreateDefault()
{
    StackObj20 tmp;
    if (BSShaderMaterial_pDefault == 0)
    {
        tmp.m8 = 0;
        tmp.m30 = 0;
        tmp.m10 = 0;
        tmp.m0 = DAT_143097a68;
        tmp.m18 = 0;
        tmp.m2c = 0xffffffff;
        tmp.m1c = 0x3f800000;
        tmp.m24 = 0x3f800000;
        tmp.m20 = 0x3f800000;
        tmp.m28 = 0x3f800000;
        BSShaderMaterial_pDefault = BSMaterialManager_RegisterMaterial(DAT_1459d96a0, &tmp, 0, 0);
    }
}
}   // namespace f4m_14283ae00

// @f4 0x14283aeb0
// BSCRC32::CRC<`BSShaderMaterial::ComputeCRC32'::`2'::Databuffer>   bscrc32.h:107
namespace f4m_14283aec0 {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

struct Object;
void BSCRC32_GenerateCRC_2(Handle* handle, Object* object, int kind, uint32_t value);

// The kind-24 handle for the object and value.
uint32_t BSCRC32_CRC(Object* object, uint32_t value)
{
    Handle handle;
    BSCRC32_GenerateCRC_2(&handle, object, 24, value);
    return handle.value;
}
}   // namespace f4m_14283aec0

// @f4 0x14283aee0
// BSCRC32::CRC<`BSShaderMaterial::ComputeCRC32'::`2'::Databuffer,BSIntToType<24> >   bscrc32.h:71
namespace f4m_14283aef0 {
void BSCRC32_GenerateCRC_2(uint32_t* result, const void* data, uint32_t size, uint32_t seed);  // checksum of a block of bytes

// Returns the checksum of the 0x18-byte object, continuing from seed.
uint32_t BSCRC32_CRC_2(const void* object, uint32_t seed, void* unused)
{
    uint32_t result;
    BSCRC32_GenerateCRC_2(&result, object, 0x18, seed);
    return result;
}
}   // namespace f4m_14283aef0

// @f4 0x142b4be40
// `dynamic initializer for 'BSShaderMaterialExtraData::ms_RTTI''   bsshadermaterial.cpp:21
namespace f4m_142b4be50 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSShaderMaterialExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSShaderMaterialExtraData type by name.  src: STRING "BSShaderMaterialExtraData"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSShaderMaterialExtraData_ms_RTTI, "BSShaderMaterialExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace f4m_142b4be50

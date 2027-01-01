#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"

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

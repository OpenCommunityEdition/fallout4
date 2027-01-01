#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "NiExtraData.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <string.h>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x141cff700
// BSNonUniformScaleExtraData::CreateObject   bsnonuniformscaleextradata.cpp:108
namespace f4m_141cff710 {
struct MemoryManager;
struct FixedString;
struct ScaleExtraData;

struct Scale3
{
    float x;
    float y;
    float z;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142e34b08[];
extern const FixedString BSNonUniformScaleExtraData_TagS;
extern const Scale3 NiPoint3_UNIT_ALL;
extern FixedString DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void NiExtraData_ctor(ScaleExtraData* extra);
void NiExtraData_SetName(ScaleExtraData* extra, const FixedString& name);
void BSFixedString_ctor(FixedString* string, const char* text);
int atexit_f(void (*cleanup)());
void QEmptyString_2_destroy_empty();

struct ScaleExtraData
{
    const void* dispatch;
    uint32_t references;
    void* name;
    Scale3 scale;

    ScaleExtraData* Initialize()
    {
        NiExtraData_ctor(this);
        dispatch = DAT_142e34b08;
        scale.x = NiPoint3_UNIT_ALL.x;
        scale.y = NiPoint3_UNIT_ALL.y;
        scale.z = NiPoint3_UNIT_ALL.z;
        NiExtraData_SetName(this, BSNonUniformScaleExtraData_TagS);
        return this;
    }
};

ScaleExtraData* BSNonUniformScaleExtraData_CreateObject()
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    ScaleExtraData* storage = static_cast<ScaleExtraData*>(
        MemoryManager_Allocate(&DAT_1438cc980, sizeof(ScaleExtraData), 0, false));
    ScaleExtraData* extra = storage ? storage->Initialize() : 0;

    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    NiExtraData_SetName(extra, DAT_1458d4170);
    return extra;
}
}   // namespace f4m_141cff710

// @f4 0x142af59f0
// `dynamic initializer for 'BSNonUniformScaleExtraData::TagS''   bsnonuniformscaleextradata.cpp:27
namespace f4m_142af5a00 {
class BSFixedString;

extern BSFixedString BSNonUniformScaleExtraData_TagS;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_TagS();

// src: The initializer's string literal supplies the name.
void InitializeBSNUScaleFixedString()
{
    BSFixedString_ctor(&BSNonUniformScaleExtraData_TagS, "BSNUScale");
    atexit_f(destroy_TagS);
}
}   // namespace f4m_142af5a00

// @f4 0x142af5a20
// `dynamic initializer for 'BSNonUniformScaleExtraData::ms_RTTI''   bsnonuniformscaleextradata.cpp:24
namespace f4m_142af5a30 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSNonUniformScaleExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSNonUniformScaleExtraData type by name.  src: STRING "BSNonUniformScaleExtraData"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSNonUniformScaleExtraData_ms_RTTI, "BSNonUniformScaleExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace f4m_142af5a30

// @f4 0x142bfec40
// `dynamic atexit destructor for 'BSNonUniformScaleExtraData::TagS''
namespace f4m_142bfec50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSNonUniformScaleExtraData_TagS;
void BSFixedString_dtor(void *object);

void destroy_TagS() { BSFixedString_dtor(&BSNonUniformScaleExtraData_TagS); }
}   // namespace f4m_142bfec50

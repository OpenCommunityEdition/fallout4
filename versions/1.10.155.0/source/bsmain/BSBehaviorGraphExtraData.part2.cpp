#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include "Setting.h"

// @f4 0x141ccb670
// BSBehaviorGraphExtraData::CreateObject   bsbehaviorgraphextradata.cpp:111
namespace f4m_141ccb680 {
struct MemoryManager;
struct BehaviorGraph;
struct FixedString
{
    const char* entry;
};

struct BehaviorGraphExtraData
{
    const void* dispatch;
    uint32_t references;
    FixedString name;
    FixedString graphName;
    BehaviorGraph* graph;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142e30f98[];
extern uint32_t DAT_1458d4178;
extern FixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];

void QEmptyString_2_destroy_empty();
int atexit_f(void (*cleanup)());
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);
void NiExtraData_ctor(BehaviorGraphExtraData* data);
void NiExtraData_SetName(BehaviorGraphExtraData* data, const FixedString& name);
void BSFixedString_ctor(FixedString* name);
void BSFixedString_ctor_2(FixedString* name, const char* text);

inline BehaviorGraphExtraData* InitializeGraphData(BehaviorGraphExtraData* data)
{
    NiExtraData_ctor(data);
    data->dispatch = DAT_142e30f98;
    BSFixedString_ctor(&data->graphName);
    return data;
}

BehaviorGraphExtraData* BSBehaviorGraphExtraData_CreateObject()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    BehaviorGraphExtraData* memory = static_cast<BehaviorGraphExtraData*>(
        MemoryManager_Allocate(&DAT_1438cc980, sizeof(BehaviorGraphExtraData), 0, false));
    BehaviorGraphExtraData* data = memory ? InitializeGraphData(memory) : 0;

    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    NiExtraData_SetName(data, DAT_1458d4170);
    return data;
}
}   // namespace f4m_141ccb680

// @f4 0x142af4c00
// `dynamic initializer for 'BSBehaviorGraphExtraData::TagS''   bsbehaviorgraphextradata.cpp:27
namespace f4m_142af4c10 {
class BSFixedString;

extern BSFixedString BSBehaviorGraphExtraData_TagS;
extern BSFixedString* BSFixedString_ctor_2(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_TagS();

// src: The initializer's string literal supplies the name.
void InitializeBGEDFixedString()
{
    BSFixedString_ctor_2(&BSBehaviorGraphExtraData_TagS, "BGED");
    atexit_f(destroy_TagS);
}
}   // namespace f4m_142af4c10

// @f4 0x142af4c30
// `dynamic initializer for 'BSBehaviorGraphExtraData::ms_RTTI''   bsbehaviorgraphextradata.cpp:24
namespace f4m_142af4c40 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSBehaviorGraphExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSBehaviorGraphExtraData type by name.  src: STRING "BSBehaviorGraphExtraData"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSBehaviorGraphExtraData_ms_RTTI, "BSBehaviorGraphExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace f4m_142af4c40

// @f4 0x142bfe690
// `dynamic atexit destructor for 'BSBehaviorGraphExtraData::TagS''
namespace f4m_142bfe6a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSBehaviorGraphExtraData_TagS;
void BSFixedString_dtor(void *object);

void destroy_TagS() { BSFixedString_dtor(&BSBehaviorGraphExtraData_TagS); }
}   // namespace f4m_142bfe6a0

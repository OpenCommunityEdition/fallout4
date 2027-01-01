#include "f4_common.h"
#include <cstring>
#include "NiTransform.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x141cadd70
// BSXFlags::CreateObject   bsxflags.cpp:135
namespace f4m_141cadd80 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    int m18; // +0x18
};

extern int DAT_1438cce00;
extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_142e2eb88[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1458d4170[];
extern unsigned char BSXFlags_TagS[];
Object* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_ctor(void*, void*);
void* NiExtraData_ctor(Object*);
void* NiExtraData_SetName(Object*, void*);
void* atexit_f(void (*)());
void QEmptyString_2_destroy_empty();

Object* BSXFlags_CreateObject()
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Object* result2 = (Object*)(MemoryManager_Allocate(DAT_1438cc980, 0 + 0x20, 0, 0));
    Object* value6;
    if (result2 != 0)
    {
        NiExtraData_ctor(result2);
        result2->m0 = DAT_142e2eb88;
        result2->m18 = 0;
        NiExtraData_SetName(result2, BSXFlags_TagS);
        value6 = result2;
    }
    else
    {
        value6 = 0;
    }
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        BSFixedString_ctor(DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    NiExtraData_SetName(value6, DAT_1458d4170);
    return value6;
}
}   // namespace f4m_141cadd80

// @f4 0x142af4650
// `dynamic initializer for 'BSXFlags::TagS''   bsxflags.cpp:29
namespace f4m_142af4660 {
class BSFixedString;

extern BSFixedString BSXFlags_TagS;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_TagS();

// src: The initializer's string literal supplies the name.
void InitializeBSXFixedString()
{
    BSFixedString_ctor(&BSXFlags_TagS, "BSX");
    atexit_f(destroy_TagS);
}
}   // namespace f4m_142af4660

// @f4 0x142af4680
// `dynamic initializer for 'BSXFlags::ms_RTTI''   bsxflags.cpp:24
namespace f4m_142af4690 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSXFlags_ms_RTTI;
extern TypeInfo NiIntegerExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSXFlags type by name.  src: STRING "BSXFlags"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSXFlags_ms_RTTI, "BSXFlags", &NiIntegerExtraData_ms_RTTI);
}
}   // namespace f4m_142af4690

// @f4 0x142bfe4d0
// `dynamic atexit destructor for 'BSXFlags::TagS''
namespace f4m_142bfe4e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSXFlags_TagS;
void BSFixedString_dtor(void *object);

void destroy_TagS() { BSFixedString_dtor(&BSXFlags_TagS); }
}   // namespace f4m_142bfe4e0

#include "f4_common.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include <string.h>
#include "Setting.h"
#include <stdlib.h>
#include "BSTArray.h"

// @f4 0x141cfcd70
// BSWArray::CreateObject   bswarray.cpp:113
namespace f4m_141cfcd80 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    int m18; // +0x18
    uint8_t pad1c[0x4];
    void* m20; // +0x20
};

extern int DAT_1438cce00;
extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_142e341f8[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1458d4170[];
extern unsigned char BSWArray_TagS[];
Object* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_ctor(void*, void*);
void* NiExtraData_ctor(Object*);
void* NiExtraData_SetName(Object*, void*);
void* atexit_f(void (*)());
void QEmptyString_2_destroy_empty();

Object* BSWArray_CreateObject()
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Object* result2 = (Object*)(MemoryManager_Allocate(DAT_1438cc980, 0 + 0x28, 0, 0));
    Object* value6;
    if (result2 != 0)
    {
        NiExtraData_ctor(result2);
        result2->m0 = DAT_142e341f8;
        result2->m20 = 0;
        result2->m18 = 0;
        NiExtraData_SetName(result2, BSWArray_TagS);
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
}   // namespace f4m_141cfcd80

// @f4 0x141cfcf00
// BSWArray::Find   bswarray.cpp:150
namespace f4m_141cfcf10 {
// twin propagate: copied from matched 0x141cc6d00 (byte-identical normalised body), references renamed positionally

// src: PC_PDB_2019 0x141cfcf10 (BSWArray* BSWArray::Find(NiObjectNET* apObject))
struct RTTIEntry
{
    void*      data;
    RTTIEntry* next;
};

struct NiObjectNET;
struct NiFixedName;

extern RTTIEntry BSWArray_ms_RTTI;
extern NiFixedName BSWArray_TagS;

struct ListOwner
{
    virtual void*      Unknown0();
    virtual void*      Unknown1() throw();
    virtual RTTIEntry* GetList();
};

ListOwner* NiObjectNET_GetExtraData(NiObjectNET* object, NiFixedName* name) throw();

inline bool HasEntry(ListOwner* owner)
{
    RTTIEntry* entry = owner->GetList();
    if (entry != nullptr)
    {
        do
        {
            if (entry == &BSWArray_ms_RTTI)
                return true;
            entry = entry->next;
        } while (entry);
    }
    return false;
}

inline ListOwner* DynamicCast(ListOwner* owner)
{
    if (!owner)
        return 0;
    return HasEntry(owner) ? owner : 0;
}

ListOwner* BSWArray_Find(NiObjectNET* object)
{
    ListOwner* result = 0;

    if (object)
        result = DynamicCast(NiObjectNET_GetExtraData(object, &BSWArray_TagS));

    return result;
}
}   // namespace f4m_141cfcf10

// @f4 0x142af5900
// `dynamic initializer for 'BSWArray::TagS''   bswarray.cpp:29
namespace f4m_142af5910 {
class BSFixedString;

extern BSFixedString BSWArray_TagS;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_TagS();

// src: The initializer's string literal supplies the name.
void InitializeBSWFixedString()
{
    BSFixedString_ctor(&BSWArray_TagS, "BSW");
    atexit_f(destroy_TagS);
}
}   // namespace f4m_142af5910

// @f4 0x142af5930
// `dynamic initializer for 'BSWArray::ms_RTTI''   bswarray.cpp:24
namespace f4m_142af5940 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSWArray_ms_RTTI;
extern TypeInfo NiIntegersExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSWArray type by name.  src: STRING "BSWArray"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSWArray_ms_RTTI, "BSWArray", &NiIntegersExtraData_ms_RTTI);
}
}   // namespace f4m_142af5940

// @f4 0x142bfec30
// `dynamic atexit destructor for 'BSWArray::TagS''
namespace f4m_142bfec40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSWArray_TagS;
void BSFixedString_dtor(void *object);

void destroy_TagS() { BSFixedString_dtor(&BSWArray_TagS); }
}   // namespace f4m_142bfec40

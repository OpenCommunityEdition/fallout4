#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include "Setting.h"

// @f4 0x141cd7870
// BSBound::CreateObject   bsbound.cpp:127
namespace f4m_141cd7880 {
extern int DAT_1438cce00;
extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1458d4170[];
void* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_ctor(void*, void*);
void* NiExtraData_SetName(void*, void*);
void* BSBound_ctor(void*);
void* atexit_f(void (*)());
void QEmptyString_2_destroy_empty();

void* BSBound_CreateObject()
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result2 = MemoryManager_Allocate(DAT_1438cc980, 0 + 0x30, 0, 0);
    void* value5;
    if (result2 != 0)
    {
        void* result3 = BSBound_ctor(result2);
        value5 = result3;
    }
    else
    {
        value5 = 0;
    }
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        BSFixedString_ctor(DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    NiExtraData_SetName(value5, DAT_1458d4170);
    return value5;
}
}   // namespace f4m_141cd7880

// @f4 0x141cd7910
// BSBound::Find   bsbound.cpp:163
namespace f4m_141cd7920 {
// twin propagate: copied from matched 0x141cc6d00 (byte-identical normalised body), references renamed positionally

// src: PC_PDB_2019 0x141cd7920 (BSBound* BSBound::Find(const NiObjectNET*))
struct RTTIEntry
{
    void*      data;
    RTTIEntry* next;
};

struct NiObjectNET;
struct NiFixedName;

extern RTTIEntry BSBound_ms_RTTI;
extern NiFixedName BSBound_TagS;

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
            if (entry == &BSBound_ms_RTTI)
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

ListOwner* BSBound_Find(NiObjectNET* object)
{
    ListOwner* result = 0;

    if (object)
        result = DynamicCast(NiObjectNET_GetExtraData(object, &BSBound_TagS));

    return result;
}
}   // namespace f4m_141cd7920

// @f4 0x142af4d70
// `dynamic initializer for 'BSBound::TagS''   bsbound.cpp:29
namespace f4m_142af4d80 {
class BSFixedString;

extern BSFixedString BSBound_TagS;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_TagS();

// src: The initializer's string literal supplies the name.
void InitializeBBXFixedString()
{
    BSFixedString_ctor(&BSBound_TagS, "BBX");
    atexit_f(destroy_TagS);
}
}   // namespace f4m_142af4d80

// @f4 0x142af4da0
// `dynamic initializer for 'BSBound::ms_RTTI''   bsbound.cpp:24
namespace f4m_142af4db0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSBound_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSBound type by name.  src: STRING "BSBound"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSBound_ms_RTTI, "BSBound", &NiExtraData_ms_RTTI);
}
}   // namespace f4m_142af4db0

// @f4 0x142bfe720
// `dynamic atexit destructor for 'BSBound::TagS''
namespace f4m_142bfe730 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSBound_TagS;
void BSFixedString_dtor(void *object);

void destroy_TagS() { BSFixedString_dtor(&BSBound_TagS); }
}   // namespace f4m_142bfe730

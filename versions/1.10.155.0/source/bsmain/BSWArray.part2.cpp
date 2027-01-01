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

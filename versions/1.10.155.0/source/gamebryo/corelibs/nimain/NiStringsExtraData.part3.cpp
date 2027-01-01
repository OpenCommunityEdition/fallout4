#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <emmintrin.h>
#include <new>
#include <string.h>
#include <cstdint>
#include <cstring>
#include <intrin.h>

// @f4 0x141bd4e50
// NiStringsExtraData::IsEqual   nistringsextradata.cpp:200
namespace f4m_141bd4e60 {
struct Data { unsigned long long unk00,unk08,unk10;unsigned m_uiSize;unsigned unk1c;char** m_ppcValue;bool NiStringsExtraData_IsEqual(Data*);};
bool Data::NiStringsExtraData_IsEqual(Data* pkObject)

{

    if (!pkObject)

        return false;



    Data* pkExtra = pkObject;



    if (m_uiSize != pkExtra->m_uiSize)

        return false;



    if ((m_ppcValue && !pkExtra->m_ppcValue) || (!m_ppcValue && pkExtra->m_ppcValue))

        return false;



    if (m_ppcValue)

    {

        for (unsigned int i = 0; i < m_uiSize; i++)

        {

            if ((m_ppcValue[i] && !pkExtra->m_ppcValue[i]) || (!m_ppcValue[i] && pkExtra->m_ppcValue[i]))

            {

                return false;

            }



            if (m_ppcValue[i] && strcmp(m_ppcValue[i], pkExtra->m_ppcValue[i]) != 0)

                return false;

        }

    }



    return true;

}
}   // namespace f4m_141bd4e60

// @f4 0x141bd4f30
// NiStringsExtraData::CreateObject   nistringsextradata.cpp:153
namespace f4m_141bd4f40 {
// The per-thread allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t etMemContextS;

// The engine's heap.  src: reasoned name
struct MemoryManager {
    char unknown000[1];
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned) throw();

// The extra-data base part; its constructor is the shared one.  src: RTTI NiExtraData
struct ExtraDataBase {
    void** vtable;
    char unknown008[0x10];
};

void NiExtraData_ctor(ExtraDataBase* base) throw();

// src: RTTI NiStringsExtraData
extern void* DAT_142e1aa38[];

// A count and an array of values.  src: RTTI NiStringsExtraData
struct NiStringsExtraData : ExtraDataBase {
    NiStringsExtraData()
    {
        NiExtraData_ctor(this);
        vtable = DAT_142e1aa38;
        values = 0;
        count = 0;
    }

    uint32_t count;
    void* values;
};

// Sets the thread's allocation context for a scope.  src: reasoned name
struct ContextScope {
    uint32_t saved;
    explicit ContextScope(uint32_t id) : saved(etMemContextS) { etMemContextS = id; }
    ~ContextScope() { etMemContextS = saved; }
};

// Creates a NiStringsExtraData with the thread context set to 0x3c.
NiStringsExtraData* NiStringsExtraData_CreateObject()
{
    ContextScope scope(0x3c);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(NiStringsExtraData), 0, false);
    if (memory)
        return new (memory) NiStringsExtraData();
    return nullptr;
}
}   // namespace f4m_141bd4f40

// @f4 0x141bd5050
// NiStringsExtraData::SetArray   nistringsextradata.cpp:32
namespace f4m_141bd5060 {
// src: PC_PDB_2019 0x141bd5060

extern void* NiMalloc(size_t stSizeInBytes);
extern void NiFree(void* pvMem);

class NiExtraData {
public:
    virtual ~NiExtraData();
    uint32_t m_uiRefCount;
    uint32_t unk0C;
    const char* m_kName;
};

class NiStringsExtraData : public NiExtraData {
public:
    uint32_t m_uiSize;
    char** m_ppcValue;

    void SetArray(uint32_t uiSize, const char** ppcValue);
};

void NiStringsExtraData::SetArray(uint32_t uiSize, const char** ppcValue) {
    for (uint32_t i = 0; i < m_uiSize; ++i) {
        NiFree(m_ppcValue[i]);
    }
    NiFree(m_ppcValue);

    if (ppcValue && uiSize) {
        m_uiSize = uiSize;
        m_ppcValue = (char**)NiMalloc(sizeof(char*) * uiSize);
        for (uint32_t i = 0; i < uiSize; ++i) {
            if (ppcValue[i]) {
                size_t len = strlen(ppcValue[i]) + 1;
                m_ppcValue[i] = (char*)NiMalloc(len);
                strcpy_s(m_ppcValue[i], len, ppcValue[i]);
            } else {
                m_ppcValue[i] = 0;
            }
        }
    } else {
        m_uiSize = 0;
        m_ppcValue = 0;
    }
}
}   // namespace f4m_141bd5060

// @f4 0x142af0120
// `dynamic initializer for 'NiStringsExtraData::ms_RTTI''   nistringsextradata.cpp:19
namespace f4m_142af0130 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiStringsExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiStringsExtraData type by name.  src: STRING "NiStringsExtraData"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiStringsExtraData_ms_RTTI, "NiStringsExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace f4m_142af0130

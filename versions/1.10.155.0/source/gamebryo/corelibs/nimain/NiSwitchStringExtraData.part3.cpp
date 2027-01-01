#include "f4_common.h"
#include <cstdint>
#include <cstring>
#include <string.h>
#include <new>
#include <intrin.h>

// @f4 0x141bd5800
// NiSwitchStringExtraData::CreateObject   niswitchstringextradata.cpp:133
namespace f4m_141bd5810 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned) throw();
void  MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

extern __declspec(thread) uint32_t etMemContextS; // the calling thread's current memory context

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }

    uint32_t previous;
};

class NiSwitchStringExtraData;

void NiExtraData_ctor(NiSwitchStringExtraData* data) throw(); // base class constructor (NiExtraData)

// src: RTTI
class NiSwitchStringExtraData
{
public:
    // The base class constructor has no name to call it by yet, so this constructor only installs the vtable and members.
    NiSwitchStringExtraData()
    {
        strings = NULL;
        count = 0;
        index = -1;
    }
    virtual void unk00();

    uint8_t  unk08[0x10];
    uint32_t count;   // 0x18
    uint32_t unk1C;
    void*    strings; // 0x20
    int32_t  index;   // 0x28
    uint32_t unk2C;
};

// Creates an empty switch string extra data in memory context 0x3C.
NiSwitchStringExtraData* NiSwitchStringExtraData_CreateObject()
{
    MemoryContextScope scope(0x3C);
    NiSwitchStringExtraData* data =
        static_cast<NiSwitchStringExtraData*>(MemoryManager_Allocate(&MemoryManager::GetSingleton(), sizeof(NiSwitchStringExtraData), 0, false));
    if (data)
    {
        NiExtraData_ctor(data);
        data->NiSwitchStringExtraData::NiSwitchStringExtraData();
        return data;
    }
    return NULL;
}
}   // namespace f4m_141bd5810

// @f4 0x141bd5940
// NiSwitchStringExtraData::SetValue   niswitchstringextradata.cpp:33
namespace f4m_141bd5950 {
// src: PC_PDB_2019 0x141bd5950

void* NiMalloc(size_t stSizeInBytes);
void NiFree(void* pvMem);

class NiSwitchStringExtraData {
public:
    uint64_t f00[3];      // +0x00..+0x17
    unsigned int m_uiSize; // +0x18
    uint32_t pad1C;        // +0x1C
    char** m_ppcData;      // +0x20
    int m_iIndex;          // +0x28

    void SetValue(unsigned int uiSize, const char** ppcData, int iIndex);
};

// src: PC_PDB_2019 0x141bd5950
void NiSwitchStringExtraData::SetValue(unsigned int uiSize, const char** ppcData, int iIndex)
{
    for (unsigned int i = 0; i < m_uiSize; ++i) {
        NiFree(m_ppcData[i]);
    }
    NiFree(m_ppcData);

    if (ppcData && uiSize) {
        m_uiSize = uiSize;
        if (iIndex > -1 && iIndex < static_cast<int>(uiSize)) {
            m_iIndex = iIndex;
        } else {
            m_iIndex = -1;
        }
        m_ppcData = static_cast<char**>(NiMalloc(sizeof(char*) * uiSize));
        for (unsigned int i = 0; i < uiSize; ++i) {
            if (ppcData[i]) {
                size_t stLen = strlen(ppcData[i]) + 1;
                m_ppcData[i] = static_cast<char*>(NiMalloc(stLen));
                strcpy_s(m_ppcData[i], stLen, ppcData[i]);
            } else {
                m_ppcData[i] = 0;
            }
        }
    } else {
        m_uiSize = 0;
        m_ppcData = 0;
        m_iIndex = -1;
    }
}
}   // namespace f4m_141bd5950

// @f4 0x142af0140
// `dynamic initializer for 'NiSwitchStringExtraData::ms_RTTI''   niswitchstringextradata.cpp:19
namespace f4m_142af0150 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiSwitchStringExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiSwitchStringExtraData type by name.  src: STRING "NiSwitchStringExtraData"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiSwitchStringExtraData_ms_RTTI, "NiSwitchStringExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace f4m_142af0150

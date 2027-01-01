#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1419d1010
// hkProcessFactory::getProcessName   hkprocessfactory.cpp:59
namespace f4m_1419d1020 {
struct Element_1419d1020
{
    uint64_t value;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
};

struct Container_1419d1020
{
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
    Element_1419d1020* elements;        
    uint64_t unk20;                     
    CRITICAL_SECTION* criticalSection;  
};

uint64_t hkProcessFactory_getProcessName(Container_1419d1020* container, int index)
{
    EnterCriticalSection(container->criticalSection);
    uint64_t result = container->elements[index].value & ~1ULL;
    LeaveCriticalSection(container->criticalSection);
    return result;
}
}   // namespace f4m_1419d1020

// @f4 0x1419d1060
// hkProcessFactory::getProcessId   hkprocessfactory.cpp:67
namespace f4m_1419d1070 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* criticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* criticalSection);

int hkString_strCmp(const char* a, const char* b);

struct ProcessIdPair_1419d1070
{
    uint64_t name;
    uint64_t field08;
    uint64_t field10;
};

class hkReferencedObject_1419d1070
{
public:
    uint64_t field00;
    uint64_t field08;
};

class hkProcessFactory
{
public:
    int getProcessId(char const* name);

    hkReferencedObject_1419d1070 base;
    int m_freeTag;
    int pad14;
    ProcessIdPair_1419d1070* m_name2creationFunctionData;
    int m_name2creationFunctionCount;
    int pad24;
    void* m_criticalSection;
};

// src: PC_PDB_2019 0x1419d1070
int hkProcessFactory::getProcessId(char const* name)
{
    EnterCriticalSection(m_criticalSection);
    int index = 0;
    if (m_name2creationFunctionCount > 0)
    {
        uint64_t offset = 0;
        do
        {
            uint64_t storedName = *(uint64_t*)((uint8_t*)m_name2creationFunctionData + offset) & 0xfffffffffffffffeULL;
            int result;
            if (storedName != 0)
            {
                if (name == 0)
                {
                    result = -1;
                }
                else
                {
                    result = hkString_strCmp((const char*)storedName, name);
                }
            }
            else
            {
                result = name == 0 ? 0 : -1;
            }
            if (result == 0)
            {
                LeaveCriticalSection(m_criticalSection);
                return index;
            }
            ++index;
            offset += 0x18;
        } while (index < m_name2creationFunctionCount);
    }
    LeaveCriticalSection(m_criticalSection);
    return -1;
}
}   // namespace f4m_1419d1070

// @f4 0x1419d11f0
// hkProcessFactorycreate   hkprocessfactory.cpp:105
namespace f4m_1419d1200 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkProcessFactory_ctor(uint64_t);

void hkProcessFactorycreate_f(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x30));
  if (value1 == 0) {
    return;
  }
  hkProcessFactory_ctor((uint64_t)(value1));
  return;
}
}   // namespace f4m_1419d1200

// @f4 0x142ae68a0
// `dynamic initializer for 'hkSingletonRegisterhkProcessFactory''   hkprocessfactory.cpp:105
namespace f4m_142ae68b0 {
extern "C" {
    extern void* hkSingletonInitList_f;
    extern void* DAT_14383ae90;
    extern float hkSingletonRegisterhkProcessFactory_f;
}

void init_hkSingletonRegisterhkProcessFactory() {
    void* temp = hkSingletonInitList_f;
    DAT_14383ae90 = temp;
    hkSingletonInitList_f = (void*)&hkSingletonRegisterhkProcessFactory_f;
}
}   // namespace f4m_142ae68b0

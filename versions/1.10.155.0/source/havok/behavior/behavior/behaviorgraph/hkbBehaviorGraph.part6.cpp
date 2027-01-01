#include "f4_common.h"
#include <Windows.h>
#include <windows.h>
#include <cstdint>
#include <intrin.h>

// @f4 0x1417448f0
// hkDisableError::hkDisableError   hkerror.h:81
namespace f4m_141744900 {
struct Manager_141744900 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28(unsigned int id, int flag);
    virtual uint8_t* unk30(unsigned int* out, unsigned int id);
};

extern Manager_141744900* hkSingleton_s_instance;

struct Result_141744900 {
    unsigned int id;      
    uint8_t flag;         
};

Result_141744900* hkDisableError_ctor(Result_141744900* result, unsigned int id)
{
    Manager_141744900* manager = hkSingleton_s_instance;
    result->id = id;

    unsigned int out;
    uint8_t* value = manager->unk30(&out, id);
    result->flag = *value;

    manager->unk28(id, 0);
    return result;
}
}   // namespace f4m_141744900

// @f4 0x1417449b0
// hkbNodeInternalStateInfo::hkbNodeInternalStateInfo   hkbbehaviorgraphinternalstate.h:27
namespace f4m_1417449c0 {
extern uint8_t DAT_142dc3030[];
extern void hkStringPtr_ctor(uint64_t);

uint64_t * hkbNodeInternalStateInfo_ctor(uint64_t *argument1)
{
  *(uint32_t *)(argument1 + 1) = 0xffff0001;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142dc3030);
  argument1[2] = 0;
  hkStringPtr_ctor((uint64_t)(argument1 + 3));
  argument1[4] = 0;
  return argument1;
}
}   // namespace f4m_1417449c0

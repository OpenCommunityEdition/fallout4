#include "f4_common.h"
#include <windows.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141997230
// hkDefaultError::setEnabled   hkdefaulterror.cpp:29
namespace f4m_141997240 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_insert(void*, void*, __int64, int);
void hkMapBase_remove(void*, void*, __int64);

void hkDefaultError_setEnabled(Object* apArg1, int apArg2, unsigned char apArg3)
{
    __int64 tmp;
    if (apArg3 != 0)
    {
        hkMapBase_remove(&apArg1->m10, &tmp, (__int64)apArg2);
        return;
    }
    hkMapBase_insert(&apArg1->m10, hkContainerHeapAllocator_s_alloc, (__int64)apArg2, 1);
}
}   // namespace f4m_141997240

// @f4 0x141997270
// hkDefaultError::isEnabled   hkdefaulterror.cpp:41
namespace f4m_141997280 {
struct hkBool {
    unsigned char value;
};

extern "C" int hkMapBase_getWithDefault(void* map, __int64 key, int flags);

// src: PC_PDB_2019 0x141997280
class hkDefaultError {
public:
    virtual hkBool isEnabled(int id);

private:
    void* unk08;
    void* m_disabledAssertIds;
};

hkBool hkDefaultError::isEnabled(int id)
{
    hkBool result;
    result.value = hkMapBase_getWithDefault(&m_disabledAssertIds, id, 0) == 0;
    return result;
}
}   // namespace f4m_141997280

// @f4 0x141997420
// hkDefaultError::sectionEnd   hkdefaulterror.cpp:167
namespace f4m_141997430 {
// src: PC_PDB_2019 0x141997430  virtual void hkDefaultError::sectionEnd()
struct hkDefaultError_sectionEnd
{
    uint8_t pad0[0x28];   // 0x00
    int value;                // 0x28
    void dec();
};

void hkDefaultError_sectionEnd::dec()
{
    --value;
}
}   // namespace f4m_141997430

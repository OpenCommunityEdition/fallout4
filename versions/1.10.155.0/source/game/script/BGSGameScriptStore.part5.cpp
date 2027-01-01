#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include <memory>

// @f4 0x1413583e0
// GameScript::Store::GetIsEOS   bgsgamescriptstore.cpp:313
namespace f4m_1413583f0 {
struct Info_1413583f0
{
    uint8_t  unk00[8];
    uint32_t count; // 0x08
};

struct Object_1413583f0
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual bool IsLoaded(); // slot 9
    virtual bool IsReady();  // slot 10

    bool GameScript_Store_GetIsEOS();

    uint8_t         pad08[0x18];
    uint64_t        count; // 0x20
    Info_1413583f0* info;  // 0x28
};

bool Object_1413583f0::GameScript_Store_GetIsEOS()
{
    return !IsLoaded() || !IsReady() || count == info->count;
}
}   // namespace f4m_1413583f0

// @f4 0x141358430
// GameScript::Store::GetSize   bgsgamescriptstore.cpp:320
namespace f4m_141358440 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t GameScript_Store_GetSize(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(arg0))[9](arg0);
    if (result2 != 0) {
        char* value3 = *reinterpret_cast<char**>(arg0);
        uint8_t result4 = (*reinterpret_cast<uint8_t (***)(char*)>(arg0))[10](arg0);
        if (result4 != 0) {
            char* value5 = *reinterpret_cast<char**>((arg0 + 0x28));
            uint32_t value6 = *reinterpret_cast<uint32_t*>((value5 + 0x8));
            return value6;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_141358440

// @f4 0x141358470
// GameScript::Store::GetPosition   bgsgamescriptstore.cpp:330
namespace f4m_141358480 {
class DispatchInterface141358480_c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface141358480_19 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t GameScript_Store_GetPosition(uint64_t arg1)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141358480_c*>(arg1)->Invoke();
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t callResult2 = reinterpret_cast<DispatchInterface141358480_19*>(arg1)->Invoke();
        if (!(static_cast<uint8_t>(callResult2) == 0)) {
            const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
            return value5;
        }
        return (callResult2 | 0xffffffffffffffffULL);
    }
    return (callResult1 | 0xffffffffffffffffULL);
}
}   // namespace f4m_141358480

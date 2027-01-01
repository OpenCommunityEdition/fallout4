#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418a4d70
// IBehaviorGraphSymbolSwapSingleton::GetExternalEventID   ibehaviorgraphsymbolswapsingleton.cpp:27
namespace f4m_1418a4d80 {
struct Object_1418a4d80;

struct Manager_1418a4d80
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual uint32_t Adjust(Object_1418a4d80* source, Object_1418a4d80* target, uint32_t value); // slot 4
};

struct Modifier_1418a4d80
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual uint32_t Adjust(uint32_t value); // slot 4
};

extern Manager_1418a4d80* IBehaviorGraphSymbolSwapSingleton_pInstance;

struct Object_1418a4d80
{
    uint32_t IBehaviorGraphSymbolSwapSingleton_GetExternalEventID(Object_1418a4d80* target, uint32_t value);

    uint8_t             unk000[0x30];
    void*               unk030;   // 0x30
    uint8_t             unk038[0xB8];
    Modifier_1418a4d80* modifier; // 0xF0
    uint8_t             unk0F8[0xB2];
    bool                managed;  // 0x1AA
};

// Adjusts the value through the manager when both objects take part, otherwise through the target's modifier.
uint32_t Object_1418a4d80::IBehaviorGraphSymbolSwapSingleton_GetExternalEventID(Object_1418a4d80* target, uint32_t value)
{
    Manager_1418a4d80* manager = IBehaviorGraphSymbolSwapSingleton_pInstance;
    if (manager && managed && this != target && target->unk030)
    {
        return manager->Adjust(this, target, value);
    }
    Modifier_1418a4d80* modifier = target->modifier;
    if (!modifier)
    {
        return value;
    }
    return modifier->Adjust(value);
}
}   // namespace f4m_1418a4d80

// @f4 0x1418a4dd0
// IBehaviorGraphSymbolSwapSingleton::~IBehaviorGraphSymbolSwapSingleton   ibehaviorgraphsymbolswapsingleton.cpp:17
namespace f4m_1418a4de0 {
// src: RTTI
class IBehaviorGraphSymbolSwapSingleton
{
public:
    IBehaviorGraphSymbolSwapSingleton() {}
    virtual ~IBehaviorGraphSymbolSwapSingleton();

    void IBehaviorGraphSymbolSwapSingleton_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void IBehaviorGraphSymbolSwapSingleton::IBehaviorGraphSymbolSwapSingleton_dtor()
{
    this->IBehaviorGraphSymbolSwapSingleton::IBehaviorGraphSymbolSwapSingleton();
}
}   // namespace f4m_1418a4de0

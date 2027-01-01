#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x140c78bd0
// <lambda_4f2f54977202e1cc7843a585824ee7a4>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c78be0 {
struct TargetObject;
// Registry of objects by id (contents opaque here).
struct ObjectRegistry
{
    uint8_t data[8];
};

void BSResource_Streamer_RescheduleEntry(ObjectRegistry* registry, TargetObject* object, uint32_t id);

// Global manager that owns the registry.
struct RegistryManager
{
    uint8_t pad000[0x200];
    ObjectRegistry registry;  // 0x200
};

extern RegistryManager* DAT_1458cd0a0;

// Visitor that passes each visited object to the manager's registry with a fixed id.
struct RegisterVisitor
{
    uint32_t id;

    bool lambda_4f2f5497_op_call(TargetObject** object);
};

// Hands the object (if any) to the registry and keeps visiting.
bool RegisterVisitor::lambda_4f2f5497_op_call(TargetObject** object)
{
    if (*object)
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->registry, *object, id);
    return false;
}
}   // namespace f4m_140c78be0

// @f4 0x140c78d80
// <lambda_7e0e31dc11dd4122682f5ff5ea03d4a1>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c78d90 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c78d90 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c78d90 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c78d90* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140c78d90* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_7e0e31dc_op_call(void* context, Entry140c78d90** item)
{
    EntryManager140c78d90* manager = DAT_1458cd0a0;
    Entry140c78d90* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c78d90

// @f4 0x142a97660
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a97670 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a97670

// @f4 0x142a97740
// `anonymous namespace'::`dynamic initializer for 'openRegistrar''   openeffect.cpp:44
namespace f4m_142a97750 {
extern unsigned char DAT_145a6ab90[];

void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());
void OpenEffect_Instantiate();
void CheckOpenEffectTarget_f();

void init_openRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a6ab90, 16, OpenEffect_Instantiate, 0, CheckOpenEffectTarget_f);
}
}   // namespace f4m_142a97750

// @f4 0x142bd5af0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd5b00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bd5b00

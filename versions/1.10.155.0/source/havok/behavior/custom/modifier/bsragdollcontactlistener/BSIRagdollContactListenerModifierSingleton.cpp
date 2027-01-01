#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x141739920
// BSIRagdollContactListenerModifierSingleton::ModifyListenerAttachment   bsiragdollcontactlistenermodifiersingleton.cpp:31
namespace f4m_141739930 {
class Listener_145b06918 {
public:
    virtual void Slot00();
    virtual void Slot01(void* a, void* b, bool flag);
    virtual bool Slot02(unsigned int a, unsigned int b);
};

extern Listener_145b06918* BSIRagdollContactListenerModifierSingleton_pInstanceS;

// src: reasoned; forwards to slot 1 of the global listener when there is one. Name unknown.
void BSIRagdollContactListenerModifierSingleton_ModifyListenerAttachment(void* a, void* b, bool flag)
{
    Listener_145b06918* listener = BSIRagdollContactListenerModifierSingleton_pInstanceS;
    if (listener) {
        listener->Slot01(a, b, flag);
    }
}
}   // namespace f4m_141739930

// @f4 0x141739950
// BSIRagdollContactListenerModifierSingleton::ShouldBodiesCollide   bsiragdollcontactlistenermodifiersingleton.cpp:41
namespace f4m_141739960 {
struct Interface
{
    virtual void unknown000();
    virtual void unknown008();
    virtual bool unknown010(uint32_t first, uint32_t second);
};

extern Interface* BSIRagdollContactListenerModifierSingleton_pInstanceS;

bool BSIRagdollContactListenerModifierSingleton_ShouldBodiesCollide(uint32_t first, uint32_t second)
{
    Interface* object = BSIRagdollContactListenerModifierSingleton_pInstanceS;
    return object == NULL || object->unknown010(first, second);
}
}   // namespace f4m_141739960

// @f4 0x141739990
// BSIRagdollContactListenerModifierSingleton::BSIRagdollContactListenerModifierSingleton   bsiragdollcontactlistenermodifiersingleton.cpp:23
namespace f4m_1417399a0 {
struct DispatchObject1417399a0 { const void* dispatch; };
extern const char DAT_142dc2c90[];

DispatchObject1417399a0* BSIRagdollContactListenerModifierSingleton_ctor(DispatchObject1417399a0* self)
{
    self->dispatch = DAT_142dc2c90;
    return self;
}
}   // namespace f4m_1417399a0

// @f4 0x1417399b0
// BSIRagdollContactListenerModifierSingleton::~BSIRagdollContactListenerModifierSingleton   bsiragdollcontactlistenermodifiersingleton.cpp:26
namespace f4m_1417399c0 {
struct C1417399c0 {
    char* vptr;               // 0x00
};

// src: reasoned - constructor/destructor step that installs a vtable
extern "C" char DAT_142dc2c90;

void BSIRagdollContactListenerModifierSingleton_dtor(C1417399c0* self)
{
    self->vptr = &DAT_142dc2c90;
}
}   // namespace f4m_1417399c0

// @f4 0x1417399c0
// BSIRagdollContactListenerModifierSingleton::`scalar deleting destructor'
namespace f4m_1417399d0 {
void BSIRagdollContactListenerModifierSingleton_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* BSIRagdollContactListenerModifierSingleton_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSIRagdollContactListenerModifierSingleton_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1417399d0

#include "f4_common.h"
#include "BSFixedString.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include <windows.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x141baaed0
// NiProperty::CopyMembers   niproperty.cpp:36
namespace f4m_141baaee0 {
void NiObjectNET_CopyMembers();

void NiProperty_CopyMembers(void)
{
    NiObjectNET_CopyMembers();
    return;
}
}   // namespace f4m_141baaee0

// @f4 0x141baaf30
// NiProperty::Update   niproperty.cpp:24
namespace f4m_141baaf40 {
struct Node_141baaf40 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Node_141baaf40* next;
};

struct List_141baaf40 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Node_141baaf40* head;
};

extern "C" void NiProperty_Update(List_141baaf40* self, void* arg)
{
    Node_141baaf40* node = self->head;
    if (node != nullptr) {
        do {
            void** vtable = *reinterpret_cast<void***>(node);
            typedef void (*Func)(Node_141baaf40*, void*);
            Func func = reinterpret_cast<Func>(vtable[0x150 / 8]);
            func(node, arg);
            node = node->next;
        } while (node != nullptr);
    }
}
}   // namespace f4m_141baaf40

// @f4 0x142aeef90
// `dynamic initializer for 'NiProperty::ms_RTTI''   niproperty.cpp:20
namespace f4m_142aeefa0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiProperty_ms_RTTI;
extern TypeInfo NiObjectNET_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiProperty type by name.  src: STRING "NiProperty"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiProperty_ms_RTTI, "NiProperty", &NiObjectNET_ms_RTTI);
}
}   // namespace f4m_142aeefa0

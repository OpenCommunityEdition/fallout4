#include "f4_common.h"
#include "NiObject.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <new>

// @f4 0x141c678b0
// NiPSysUpdateCtlr::SetTarget   nipsysupdatectlr.cpp:77
namespace f4m_141c678c0 {
// The first two virtuals of a graph node's vtable.  src: reasoned name
struct NodeVtbl {
    void (__fastcall* destroy)(void* self, uint32_t flag);  // 0x00
    void (__fastcall* release)(void* self);                 // 0x08
};

// A reference-counted graph node, linked into a parent/child chain.
// src: reasoned name
struct Node {
    NodeVtbl* vtbl;            // 0x00
    volatile long refCount;    // 0x08
    unsigned char unknown00c[0x0c];
    Node* parent;              // 0x18
    unsigned char unknown020[0x18];
    Node* owner;               // 0x38
    Node* child;               // 0x40
};

// Sets the node's parent, keeping the reference counts straight.
// src: traced callee
extern "C" void NiTimeController_SetTarget(Node* self, Node* parent);
// Replaces a node's owned reference.  src: traced callee
extern "C" void NiObjectNET_SetControllers(Node* self, Node* child);

// Re-parents the node and re-links it as the last child of the new root.
// src: reasoned name
void NiPSysUpdateCtlr_SetTarget(Node* self, Node* parent)
{
    NiTimeController_SetTarget(self, parent);

    Node* node = self->owner;
    if (node == NULL)
        return;
    node = node->parent;
    Node* next = node->child;
    while (next != NULL) {
        node = next;
        next = next->child;
    }
    if (node == self)
        return;

    Node* previous = node->child;
    if (previous != self) {
        _InterlockedIncrement(&self->refCount);
        node->child = self;
        if (previous != NULL) {
            long count = _InterlockedDecrement(&previous->refCount);
            if (count == 0)
                previous->vtbl->release(previous);
        }
    }

    NiObjectNET_SetControllers(self->owner, self->child);
    Node* oldChild = self->child;
    if (oldChild != NULL) {
        self->child = NULL;
        if (_InterlockedDecrement(&oldChild->refCount) == 0)
            oldChild->vtbl->release(oldChild);
    }
}
}   // namespace f4m_141c678c0

// @f4 0x142af2cd0
// `dynamic initializer for 'NiPSysUpdateCtlr::ms_RTTI''   nipsysupdatectlr.cpp:21
namespace f4m_142af2ce0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysUpdateCtlr_ms_RTTI;
extern TypeInfo NiTimeController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysUpdateCtlr type by name.  src: STRING "NiPSysUpdateCtlr"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysUpdateCtlr_ms_RTTI, "NiPSysUpdateCtlr", &NiTimeController_ms_RTTI);
}
}   // namespace f4m_142af2ce0

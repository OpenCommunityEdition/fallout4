#include "f4_common.h"
#include "NiObject.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <new>

// @f4 0x141c67610
// NiPSysUpdateCtlr::LoadBinary   nipsysupdatectlr.cpp:124
namespace f4m_141c67620 {
void NiTimeController_LoadBinary();

void NiPSysUpdateCtlr_LoadBinary(void)
{
    NiTimeController_LoadBinary();
    return;
}
}   // namespace f4m_141c67620

// @f4 0x141c67620
// NiPSysUpdateCtlr::LinkObject   nipsysupdatectlr.cpp:129
namespace f4m_141c67630 {
void NiTimeController_LinkObject();

void NiPSysUpdateCtlr_LinkObject(void)
{
    NiTimeController_LinkObject();
    return;
}
}   // namespace f4m_141c67630

// @f4 0x141c67630
// NiPSysUpdateCtlr::RegisterStreamables   nipsysupdatectlr.cpp:134
namespace f4m_141c67640 {
void NiTimeController_RegisterStreamables();

void NiPSysUpdateCtlr_RegisterStreamables(void)
{
    NiTimeController_RegisterStreamables();
    return;
}
}   // namespace f4m_141c67640

// @f4 0x141c67640
// NiPSysUpdateCtlr::SaveBinary   nipsysupdatectlr.cpp:139
namespace f4m_141c67650 {
void NiTimeController_SaveBinary();

void NiPSysUpdateCtlr_SaveBinary(void)
{
    NiTimeController_SaveBinary();
    return;
}
}   // namespace f4m_141c67650

// @f4 0x141c67650
// NiPSysUpdateCtlr::IsEqual   nipsysupdatectlr.cpp:144
namespace f4m_141c67660 {
void NiTimeController_IsEqual();

void NiPSysUpdateCtlr_IsEqual(void)
{
    NiTimeController_IsEqual();
    return;
}
}   // namespace f4m_141c67660

// @f4 0x141c67710
// NiPSysUpdateCtlr::NiPSysUpdateCtlr   nipsysupdatectlr.cpp:25
namespace f4m_141c67720 {
#pragma pack(push, 4)
class __declspec(novtable) NiTimeController {
public:
    __forceinline NiTimeController() {
        NiTimeController_ctor();
    }
    virtual ~NiTimeController();

    void NiTimeController_ctor();

    uint8_t unk08[0x14];
};

class NiPSysUpdateCtlr : public NiTimeController {
public:
    NiPSysUpdateCtlr();
    virtual ~NiPSysUpdateCtlr();

    uint32_t count;
    uint32_t flags;
};
#pragma pack(pop)

NiPSysUpdateCtlr::NiPSysUpdateCtlr() : count(0), flags(0) {
}
}   // namespace f4m_141c67720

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

// @f4 0x141c67950
// NiPSysUpdateCtlr::TargetIsRequiredType   nipsysupdatectlr.cpp:101
namespace f4m_141c67960 {
struct Node;

struct Child
{
    virtual void unknown000();
    virtual void unknown008();
    virtual Node* unknown010();
};

struct Object
{
    uint8_t unknown000[0x38];
    Child* unknown038;
};

struct Node
{
    uint8_t unknown000[0x08];
    Node* unknown008;
};

extern Node NiParticleSystem_ms_RTTI;

bool NiPSysUpdateCtlr_TargetIsRequiredType(Object* object)
{
    Child* child = object->unknown038;
    if (child == nullptr)
        return false;
    Node* node = child->unknown010();
    if (node == nullptr)
        return false;
    do
    {
        if (node == &NiParticleSystem_ms_RTTI)
            return true;
        node = node->unknown008;
    } while (node != nullptr);
    return false;
}
}   // namespace f4m_141c67960

// @f4 0x141c679a0
// CreateNS_NiPSysUpdateCtlr::Create   nipsysupdatectlr.cpp:121
namespace f4m_141c679b0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysUpdateCtlr_CreateObject();

void CreateNS_NiPSysUpdateCtlr_Create(void)
{
    NiPSysUpdateCtlr_CreateObject();
    return;
}
}   // namespace f4m_141c679b0

// @f4 0x141c679c0
// NiPSysUpdateCtlr::`scalar deleting destructor'
namespace f4m_141c679d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiTimeController_dtor(void*, int);

void* NiPSysUpdateCtlr_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NiTimeController_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141c679d0

// @f4 0x141c67a20
// NiPSysUpdateCtlr::GetRTTI   nipsysupdatectlr.h:26
namespace f4m_141c67a30 {
struct NiRTTI;
extern const NiRTTI NiPSysUpdateCtlr_ms_RTTI;

class NiPSysUpdateCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysUpdateCtlr::GetRTTI() const
{
    return &NiPSysUpdateCtlr_ms_RTTI;
}
}   // namespace f4m_141c67a30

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

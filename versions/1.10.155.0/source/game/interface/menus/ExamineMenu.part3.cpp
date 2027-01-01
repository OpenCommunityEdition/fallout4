#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "TESForm.h"
#include <string.h>
#include "BSTArray_inst.h"
#include <new>
#include "TESObjectREFR.h"
#include <cstdint>
#include <BSTArray.h>
#include <cstddef>
#include "BSScrapArray.h"
#include "BSExtraData.h"
#include "BSSpinLock.h"
#include <float.h>
#include "MemoryManager.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140b30ab0
// WorkbenchMenuBase::HandleEvent   workbenchmenubase.h:104
namespace f4m_140b30ac0 {
void IMenu_HandleEvent();

void WorkbenchMenuBase_HandleEvent(void)
{
    IMenu_HandleEvent();
    return;
}
}   // namespace f4m_140b30ac0

// @f4 0x140b30ac0
// WorkbenchMenuBase::HandleEvent   workbenchmenubase.h:103
namespace f4m_140b30ad0 {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void target();
};
struct Obj {
    char m_pad_0[0x100];
    Base m_base;
};

void WorkbenchMenuBase_HandleEvent_2(Obj* self) { self->m_base.target(); }
}   // namespace f4m_140b30ad0

// @f4 0x140b31430
// PipboyManager::RequestItemInspection   pipboymanager.h:101
namespace f4m_140b31440 {
struct RefHandle
{
    uint32_t handle;

    RefHandle& InventoryInterface_Handle_op_assign(const RefHandle& other);
};

void InventoryInterface_Handle_dtor(RefHandle* handle);

struct HandleHolder
{
    uint8_t unk000[0x1bc];
    RefHandle target;
    uint32_t value;

    void PipboyManager_RequestItemInspection(RefHandle& newTarget, uint32_t newValue);
};

// Takes over the passed handle as the target together with its value, then releases the passed handle.
void HandleHolder::PipboyManager_RequestItemInspection(RefHandle& newTarget, uint32_t newValue)
{
    target.InventoryInterface_Handle_op_assign(newTarget);
    value = newValue;
    InventoryInterface_Handle_dtor(&newTarget);
}
}   // namespace f4m_140b31440

// @f4 0x140b321d0
// Scaleform::GFx::Value::VisitElements   gfx_player.h:1082
namespace f4m_140b321e0 {
void Value_ObjectInterface_VisitElements(char*, char*, void*, uint32_t, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void GFx_Value_VisitElements(char* p0, void* p1)
{
    char* v1 = *reinterpret_cast<char**>((p0 + 0x10));
    char* v2 = *reinterpret_cast<char**>(p0);
    Value_ObjectInterface_VisitElements(v2, v1, p1, 0, 0xFFFFFFFF);
}
}   // namespace f4m_140b321e0

// @f4 0x140b32200
// Scaleform::GFx::Value::VisitElements   gfx_player.h:1078
namespace f4m_140b32210 {
void Value_ObjectInterface_VisitElements(char*, char*, void*, uint32_t, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void GFx_Value_VisitElements_2(char* p0, void* p1, uint32_t p2, uint32_t p3)
{
    char* v1 = *reinterpret_cast<char**>((p0 + 0x10));
    char* v2 = *reinterpret_cast<char**>(p0);
    Value_ObjectInterface_VisitElements(v2, v1, p1, p2, p3);
}
}   // namespace f4m_140b32210

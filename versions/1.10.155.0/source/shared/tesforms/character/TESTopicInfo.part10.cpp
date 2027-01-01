#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>
#include "BSFixedString.h"
#include <new>
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "BSScrapArray.h"
#include <cstdint>
#include <stddef.h>
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x14061f300
// TESTopicInfo::TESTopicInfo   testopicinfo.cpp:576
namespace f4m_14061f310 {
struct Member38
{
	char data[0x10];
};

struct Object
{
	void** pVtable;
	char pad08[0x30];
	Member38 k38;
	unsigned __int64 u48;
};
void TESForm_ctor(Object* apThis);
extern void* DAT_142cbdc98[];
void TESCondition_ctor(void* apThis);
void TESTopicInfo_InitializeData(Object* apThis);

Object* TESTopicInfo_ctor(Object* apThis)
{
	TESForm_ctor(apThis);
	apThis->pVtable = DAT_142cbdc98;
	TESCondition_ctor(&apThis->k38);
	apThis->u48 = 0;
	TESTopicInfo_InitializeData(apThis);
	return apThis;
}
}   // namespace f4m_14061f310

// @f4 0x140620b80
// TESTopicInfo::RemoveInfoFromTopic   testopicinfo.cpp:683
namespace f4m_140620b90 {
extern "C" void TESTopic_RemoveTopicInfo(void* rcx, void* rdx);

extern "C" void TESTopicInfo_RemoveInfoFromTopic(void* rcx, void* rdx)
{
    if (rdx != nullptr)
    {
        TESTopic_RemoveTopicInfo(rdx, rcx);
    }
}
}   // namespace f4m_140620b90

// @f4 0x140620d60
// TESTopicInfo::GetFormDetailedString   testopicinfo.cpp:1100
namespace f4m_140620d70 {
// src: RTTI .?AVTESTopicInfo@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class TESTopicInfo {
public:
    virtual void TESTopicInfo_GetFormDetailedString();  // vtable slot 26
};

// Does nothing in this class.
void TESTopicInfo::TESTopicInfo_GetFormDetailedString()
{
}
}   // namespace f4m_140620d70

// @f4 0x140620da0
// TESTopicInfo::SetInfoIndex   testopicinfo.cpp:2009
namespace f4m_140620db0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint16_t unk40;
};

void TESTopicInfo_SetInfoIndex(UnkObject* self, uint16_t value) {
    self->unk40 = value;
}
}   // namespace f4m_140620db0

// @f4 0x1406213b0
// TESTopicInfo::SetHasPlayerHeardAlready   testopicinfo.cpp:1955
namespace f4m_1406213c0 {
struct Cls_1406213c0 {
    void* vtable;
    uint8_t unk08[0x3C];
    uint16_t flags44;
};

extern "C" void TESTopicInfo_SetHasPlayerHeardAlready(Cls_1406213c0* self, bool enable)
{
    void** vt = *reinterpret_cast<void***>(self);
    if (enable) {
        reinterpret_cast<void(__fastcall*)(Cls_1406213c0*, uint32_t)>(vt[0x68 / 8])(self, 0x40000000U);
        self->flags44 |= 0x4000U;
    } else {
        reinterpret_cast<void(__fastcall*)(Cls_1406213c0*, uint32_t)>(vt[0x70 / 8])(self, 0x40000000U);
        self->flags44 &= 0xBFFFU;
    }
}
}   // namespace f4m_1406213c0

// @f4 0x140623650
// TESTopicInfo::ResetSaidOnceFlags   testopicinfo.cpp:1998
namespace f4m_140623660 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14(unsigned int);
	char pad08[0x3b];
	unsigned char u43;
};



void TESTopicInfo_ResetSaidOnceFlags(Object* apThis)
{
	apThis->u43 = 0;
	apThis->V14(0x80000000);
}
}   // namespace f4m_140623660

// @f4 0x140629bb0
// TESTopicInfo::`scalar deleting destructor'
namespace f4m_140629bc0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESTopicInfo_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESTopicInfo_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESTopicInfo_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140629bc0

// @f4 0x14062b3d0
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::TopicResultCallBack>::GetCallbackType   tesobjectrefr_events.h:104
namespace f4m_14062b3e0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* REFREventCallbacks_ConcreteEventCallbackFactory_GetCallbackType(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14062b3e0

// @f4 0x14062b820
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::TopicResultCallBack>::GetNext   tesobjectrefr_events.h:108
namespace f4m_14062b830 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* unk58;
};

void* REFREventCallbacks_ConcreteEventCallbackFactory_GetNext(UnkObject* self) {
    return self->unk58;
}
}   // namespace f4m_14062b830

// @f4 0x14062ed50
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::TopicResultCallBack>::SetNext   tesobjectrefr_events.h:115
namespace f4m_14062ed60 {
// Replaces the handler stored at +0x58, handing the previous one to the new handler first.

struct Handler58_14062ed60
{
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void TakeOver(Handler58_14062ed60* a_previous);
};

struct Owner58_14062ed60
{
	void*      field00;
	void*      field08;
	void*      field10;
	void*      field18;
	void*      field20;
	void*      field28;
	void*      field30;
	void*      field38;
	void*      field40;
	void*      field48;
	void*      field50;
	Handler58_14062ed60* current;
};

void REFREventCallbacks_ConcreteEventCallbackFactory_SetNext(Owner58_14062ed60* a_this, Handler58_14062ed60* a_new)
{
	if (a_this->current) {
		a_new->TakeOver(a_this->current);
	}
	a_this->current = a_new;
}
}   // namespace f4m_14062ed60

#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142326210
// Scaleform::Render::FilterState::FilterState   render_states.cpp:108
namespace f4m_142326220 {
extern "C" void* Render_FilterState_InterfaceImpl;
extern "C" void Render_FilterSet_Freeze(void* self);

struct FUN_142326220_Struct {
    void* vtable;
    void* unk08;
};

extern "C" FUN_142326220_Struct* Render_FilterState_ctor(FUN_142326220_Struct* self, void* arg)
{
    self->vtable = &Render_FilterState_InterfaceImpl;
    self->unk08 = arg;
    void** vtbl = reinterpret_cast<void**>(Render_FilterState_InterfaceImpl);
    typedef void (*VFunc)(void*, void*, void*);
    VFunc func = reinterpret_cast<VFunc>(vtbl[1]);
    func(&Render_FilterState_InterfaceImpl, arg, nullptr);
    Render_FilterSet_Freeze(arg);
    return self;
}
}   // namespace f4m_142326220

// @f4 0x142326260
// Scaleform::Render::MaskNodeState::Interface::Interface   render_states.h:122
namespace f4m_142326270 {
struct Object;

struct Object
{
	char* p0;
};

extern char DAT_142eeaf68[];
void StateData_Interface_ctor(Object*, unsigned int);

Object* MaskNodeState_Interface_ctor(Object* apThis)
{
	StateData_Interface_ctor(apThis, 4);
	apThis->p0 = DAT_142eeaf68;
	return apThis;
}
}   // namespace f4m_142326270

// @f4 0x142326290
// Scaleform::Render::OrigScale9ParentState::Interface::Interface   render_states.h:204
namespace f4m_1423262a0 {
struct Object;

struct Object
{
	char* p0;
};

extern char DAT_142eeaf80[];
void StateData_Interface_ctor(Object*, unsigned int);

Object* OrigScale9ParentState_Interface_ctor(Object* apThis)
{
	StateData_Interface_ctor(apThis, 8);
	apThis->p0 = DAT_142eeaf80;
	return apThis;
}
}   // namespace f4m_1423262a0

// @f4 0x1423262c0
// Scaleform::Render::StateData::Interface_RefCountImpl::Interface_RefCountImpl   render_statebag.h:114
namespace f4m_1423262d0 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void StateData_Interface_ctor(ConstructedObject* object);

extern const char DAT_142eeaf50;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* StateData_Interface_RefCountImpl_ctor(ConstructedObject* object)
{
    StateData_Interface_ctor(object);
    object->vtable = &DAT_142eeaf50;
    return object;
}
}   // namespace f4m_1423262d0

// @f4 0x1423262f0
// Scaleform::Render::StateData::Interface_Value::Interface_Value   render_statebag.h:103
namespace f4m_142326300 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142eeaf38[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* StateData_Interface_Value_ctor();
};
// Base class constructor.
void StateData_Interface_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::StateData_Interface_Value_ctor()
{
    StateData_Interface_ctor(this);
    vftable = DAT_142eeaf38;
    return this;
}
}   // namespace f4m_142326300

// @f4 0x142326320
// Scaleform::Render::State::State   render_statebag.h:206
namespace f4m_142326330 {
struct FUN_142326330_Struct {
    void* unk00;
    void* unk08;
};

extern "C" FUN_142326330_Struct* Render_State_ctor(FUN_142326330_Struct* self, void* a2, void* a3)
{
    void* r10 = a3;
    void* r9 = a2;
    self->unk00 = a2;
    self->unk08 = a3;
    if (a2 != nullptr) {
        void** vtable = *reinterpret_cast<void***>(a2);
        typedef void (*VFunc)(void*, void*, void*);
        VFunc func = reinterpret_cast<VFunc>(vtable[1]);
        func(r9, r10, nullptr);
    }
    return self;
}
}   // namespace f4m_142326330

// @f4 0x1423263c0
// Scaleform::Render::MaskNodeState::Interface::`scalar deleting destructor'
namespace f4m_1423263d0 {
extern void* DAT_142ec9510[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** MaskNodeState_Interface_scalar_deleting_destructor(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142ec9510;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_1423263d0

// @f4 0x1423263f0
// Scaleform::Render::OrigScale9ParentState::Interface::`scalar deleting destructor'
namespace f4m_142326400 {
extern void* DAT_142ec9510[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** OrigScale9ParentState_Interface_scalar_deleting_destructor(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142ec9510;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_142326400

// @f4 0x142326420
// Scaleform::Render::StateData::Interface_RefCountImpl::`scalar deleting destructor'
namespace f4m_142326430 {
extern void* DAT_142ec9510[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** StateData_Interface_RefCountImpl_scalar_deleting_destructor(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142ec9510;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_142326430

// @f4 0x142326450
// Scaleform::Render::StateData::Interface_Value::`scalar deleting destructor'
namespace f4m_142326460 {
extern void* DAT_142ec9510[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** StateData_Interface_Value_scalar_deleting_destructor(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142ec9510;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_142326460

// @f4 0x142326480
// Scaleform::Render::MaskNodeState::Interface::AddRef   render_states.cpp:87
namespace f4m_142326490 {
void MaskNodeState_Interface_AddRef(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (!(static_cast<uint32_t>(arg3) == 1)) {
        *reinterpret_cast<uint64_t*>(arg2 + 0x8) = (*reinterpret_cast<const uint64_t*>(arg2 + 0x8) + 1);
    }
}
}   // namespace f4m_142326490

// @f4 0x142326490
// Scaleform::Render::OrigScale9ParentState::Interface::AddRef   render_states.cpp:71
namespace f4m_1423264a0 {
void OrigScale9ParentState_Interface_AddRef(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (!(static_cast<uint32_t>(arg3) == 1)) {
        *reinterpret_cast<uint64_t*>(arg2 + 0x8) = (*reinterpret_cast<const uint64_t*>(arg2 + 0x8) + 1);
    }
}
}   // namespace f4m_1423264a0

// @f4 0x1423264a0
// Scaleform::Render::StateData::Interface_RefCountImpl::AddRef   render_statebag.h:117
namespace f4m_1423264b0 {
extern void Scaleform_RefCountImpl_AddRef(void* value);

void StateData_Interface_RefCountImpl_AddRef(void*, void* value)
{
    Scaleform_RefCountImpl_AddRef(value);
}
}   // namespace f4m_1423264b0

// @f4 0x1423264b0
// Scaleform::Render::StateData::Interface_Value::AddRef   render_statebag.h:105
namespace f4m_1423264c0 {
// Does nothing (an empty override or callback).
void StateData_Interface_Value_AddRef()
{
}
}   // namespace f4m_1423264c0

// @f4 0x1423264c0
// Scaleform::Render::FilterState::GetFilter   render_states.cpp:123
namespace f4m_1423264d0 {
class PinnedArrayAllocator;
void Render_FilterSet_GetFilter(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void Render_FilterState_GetFilter();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::Render_FilterState_GetFilter()
{
    Render_FilterSet_GetFilter(allocator);
}
}   // namespace f4m_1423264d0

// @f4 0x1423264d0
// Scaleform::Render::FilterState::GetFilterCount   render_states.cpp:118
namespace f4m_1423264e0 {
uint32_t Render_FilterSet_GetFilterCount(void* object);

// Reasoned: Render_FilterSet_GetFilterCount of the object at 0x08, widened.
struct FUN_1423264e0_Owner
{
    uint64_t Render_FilterState_GetFilterCount() const;

    uint64_t unk00;
    void*    object; // 0x08
};

uint64_t FUN_1423264e0_Owner::Render_FilterState_GetFilterCount() const
{
    return Render_FilterSet_GetFilterCount(object);
}
}   // namespace f4m_1423264e0

// @f4 0x1423264f0
// Scaleform::Render::FilterState::GetFilters   render_states.cpp:113
namespace f4m_142326500 {
// Stand-in for the object whose pointer field at offset 8 this accessor returns.
struct Unk142326500 {
    void* unk00;
    void* unk08;
};

// Returns the pointer stored at offset 8 of the object.
void* Render_FilterState_GetFilters(Unk142326500* obj) {
    return obj->unk08;
}
}   // namespace f4m_142326500

// @f4 0x142326500
// Scaleform::Render::StateData::InitDefaultStates_ForceLink   render_states.cpp:27
namespace f4m_142326510 {
// Does nothing (an empty override or callback).
void Render_StateData_InitDefaultStates_ForceLink()
{
}
}   // namespace f4m_142326510

// @f4 0x142326510
// Scaleform::Render::BlendState::IsTargetAllocationNeededForBlendMode   render_states.cpp:36
namespace f4m_142326520 {
// True for the values 2, 7, 13 and 14.  src: reasoned name
// What the values stand for is not known yet.
bool IsInValueSet2_7_13_14(unsigned int value)
{
    switch (value) {
    case 2:
    case 7:
    case 13:
    case 14:
        return true;
    default:
        return false;
    }
}
}   // namespace f4m_142326520

// @f4 0x142326530
// Scaleform::Render::MaskNodeState::Interface::Release   render_states.cpp:92
namespace f4m_142326540 {
struct Object
{
    uint8_t unknown000[8];
    uint64_t refCount;
};

void ContextImpl_Entry_destroyHelper(Object* object);

void MaskNodeState_Interface_Release(void* owner, Object* object, uint32_t flag)
{
    if (flag != 1)
    {
        if (--object->refCount == 0)
            ContextImpl_Entry_destroyHelper(object);
    }
}
}   // namespace f4m_142326540

// @f4 0x142326550
// Scaleform::Render::OrigScale9ParentState::Interface::Release   render_states.cpp:76
namespace f4m_142326560 {
void ContextImpl_Entry_destroyHelper(void *object);

void OrigScale9ParentState_Interface_Release(void *, void *object, int flag) {
  if (flag == 1) {
    return;
  }
  uint64_t *count =
      reinterpret_cast<uint64_t *>(static_cast<char *>(object) + 8);
  --*count;
  if (*count == 0) {
    ContextImpl_Entry_destroyHelper(object);
  }
}
}   // namespace f4m_142326560

// @f4 0x142326570
// Scaleform::Render::StateData::Interface_RefCountImpl::Release   render_statebag.h:121
namespace f4m_142326580 {
void Scaleform_RefCountImpl_Release(void* object); // releases a reference

// Reasoned: releases the object unless the mode is 2 (the owner is not used).
struct FUN_142326580_Owner
{
    void StateData_Interface_RefCountImpl_Release(void* object, int32_t mode);
};

void FUN_142326580_Owner::StateData_Interface_RefCountImpl_Release(void* object, int32_t mode)
{
    if (mode != 2)
        Scaleform_RefCountImpl_Release(object);
}
}   // namespace f4m_142326580

// @f4 0x142326580
// Scaleform::Render::StateData::Interface_Value::Release   render_statebag.h:106
namespace f4m_142326590 {
// Does nothing (an empty override or callback).
void StateData_Interface_Value_Release()
{
}
}   // namespace f4m_142326590

// @f4 0x142b24660
// `dynamic initializer for 'Scaleform::Render::BlendState::InterfaceImpl''   render_states.cpp:33
namespace f4m_142b24670 {
extern unsigned char DAT_142eeaf38[];
extern void* Render_BlendState_InterfaceImpl;
void StateData_Interface_ctor(void*, int);
void atexit_f(void (*)());
void destroy_InterfaceImpl();

void init_InterfaceImpl()
{
    StateData_Interface_ctor(&Render_BlendState_InterfaceImpl, 1);
    Render_BlendState_InterfaceImpl = DAT_142eeaf38;
    atexit_f(destroy_InterfaceImpl);
}
}   // namespace f4m_142b24670

// @f4 0x142b246a0
// `dynamic initializer for 'Scaleform::Render::FilterState::InterfaceImpl''   render_states.cpp:102
namespace f4m_142b246b0 {
extern unsigned char DAT_142eeaf50[];
extern void* Render_FilterState_InterfaceImpl;
void StateData_Interface_ctor(void*, int);
void atexit_f(void (*)());
void destroy_InterfaceImpl_2();

void init_InterfaceImpl_2()
{
    StateData_Interface_ctor(&Render_FilterState_InterfaceImpl, 3);
    Render_FilterState_InterfaceImpl = DAT_142eeaf50;
    atexit_f(destroy_InterfaceImpl_2);
}
}   // namespace f4m_142b246b0

// @f4 0x142b246e0
// `dynamic initializer for 'Scaleform::Render::Internal_MaskOwnerState::InterfaceImpl''   render_states.cpp:98
namespace f4m_142b246f0 {
extern unsigned char DAT_142eeaf38[];
extern void* Render_Internal_MaskOwnerState_InterfaceImpl;
void StateData_Interface_ctor(void*, int);
void atexit_f(void (*)());
void destroy_InterfaceImpl_3();

void init_InterfaceImpl_3()
{
    StateData_Interface_ctor(&Render_Internal_MaskOwnerState_InterfaceImpl, 9);
    Render_Internal_MaskOwnerState_InterfaceImpl = DAT_142eeaf38;
    atexit_f(destroy_InterfaceImpl_3);
}
}   // namespace f4m_142b246f0

// @f4 0x142b24720
// `dynamic initializer for 'Scaleform::Render::MaskNodeState::InterfaceImpl''   render_states.cpp:84
namespace f4m_142b24730 {
extern unsigned char DAT_142eeaf68[];
extern void* Render_MaskNodeState_InterfaceImpl;
void StateData_Interface_ctor(void*, int);
void atexit_f(void (*)());
void destroy_InterfaceImpl_4();

void init_InterfaceImpl_4()
{
    StateData_Interface_ctor(&Render_MaskNodeState_InterfaceImpl, 4);
    Render_MaskNodeState_InterfaceImpl = DAT_142eeaf68;
    atexit_f(destroy_InterfaceImpl_4);
}
}   // namespace f4m_142b24730

// @f4 0x142b24760
// `dynamic initializer for 'Scaleform::Render::OrigNodeBoundsState::InterfaceImpl''   render_states.cpp:105
namespace f4m_142b24770 {
extern unsigned char DAT_142eeaf50[];
extern void* Render_OrigNodeBoundsState_InterfaceImpl;
void StateData_Interface_ctor(void*, int);
void atexit_f(void (*)());
void destroy_InterfaceImpl_5();

void init_InterfaceImpl_5()
{
    StateData_Interface_ctor(&Render_OrigNodeBoundsState_InterfaceImpl, 0xa);
    Render_OrigNodeBoundsState_InterfaceImpl = DAT_142eeaf50;
    atexit_f(destroy_InterfaceImpl_5);
}
}   // namespace f4m_142b24770

// @f4 0x142b247a0
// `dynamic initializer for 'Scaleform::Render::OrigScale9ParentState::InterfaceImpl''   render_states.cpp:81
namespace f4m_142b247b0 {
extern unsigned char DAT_142eeaf80[];
extern void* Render_OrigScale9ParentState_InterfaceImpl;
void StateData_Interface_ctor(void*, int);
void atexit_f(void (*)());
void destroy_InterfaceImpl_6();

void init_InterfaceImpl_6()
{
    StateData_Interface_ctor(&Render_OrigScale9ParentState_InterfaceImpl, 8);
    Render_OrigScale9ParentState_InterfaceImpl = DAT_142eeaf80;
    atexit_f(destroy_InterfaceImpl_6);
}
}   // namespace f4m_142b247b0

// @f4 0x142b247e0
// `dynamic initializer for 'Scaleform::Render::ProjectionMatrix3DState::InterfaceImpl''   render_states.cpp:64
namespace f4m_142b247f0 {
extern unsigned char DAT_142eeaf50[];
extern void* Render_ProjectionMatrix3DState_InterfaceImpl;
void StateData_Interface_ctor(void*, int);
void atexit_f(void (*)());
void destroy_InterfaceImpl_7();

void init_InterfaceImpl_7()
{
    StateData_Interface_ctor(&Render_ProjectionMatrix3DState_InterfaceImpl, 6);
    Render_ProjectionMatrix3DState_InterfaceImpl = DAT_142eeaf50;
    atexit_f(destroy_InterfaceImpl_7);
}
}   // namespace f4m_142b247f0

// @f4 0x142b24820
// `dynamic initializer for 'Scaleform::Render::Scale9State::InterfaceImpl''   render_states.cpp:58
namespace f4m_142b24830 {
extern unsigned char DAT_142eeaf50[];
extern void* Render_Scale9State_InterfaceImpl;
void StateData_Interface_ctor(void*, int);
void atexit_f(void (*)());
void destroy_InterfaceImpl_8();

void init_InterfaceImpl_8()
{
    StateData_Interface_ctor(&Render_Scale9State_InterfaceImpl, 2);
    Render_Scale9State_InterfaceImpl = DAT_142eeaf50;
    atexit_f(destroy_InterfaceImpl_8);
}
}   // namespace f4m_142b24830

// @f4 0x142b24860
// `dynamic initializer for 'Scaleform::Render::UserDataState::InterfaceImpl''   render_states.cpp:67
namespace f4m_142b24870 {
extern unsigned char DAT_142eeaf50[];
extern void* Render_UserDataState_InterfaceImpl;
void StateData_Interface_ctor(void*, int);
void atexit_f(void (*)());
void destroy_InterfaceImpl_9();

void init_InterfaceImpl_9()
{
    StateData_Interface_ctor(&Render_UserDataState_InterfaceImpl, 7);
    Render_UserDataState_InterfaceImpl = DAT_142eeaf50;
    atexit_f(destroy_InterfaceImpl_9);
}
}   // namespace f4m_142b24870

// @f4 0x142b248a0
// `dynamic initializer for 'Scaleform::Render::ViewMatrix3DState::InterfaceImpl''   render_states.cpp:61
namespace f4m_142b248b0 {
extern unsigned char DAT_142eeaf50[];
extern void* Render_ViewMatrix3DState_InterfaceImpl;
void StateData_Interface_ctor(void*, int);
void atexit_f(void (*)());
void destroy_InterfaceImpl_10();

void init_InterfaceImpl_10()
{
    StateData_Interface_ctor(&Render_ViewMatrix3DState_InterfaceImpl, 5);
    Render_ViewMatrix3DState_InterfaceImpl = DAT_142eeaf50;
    atexit_f(destroy_InterfaceImpl_10);
}
}   // namespace f4m_142b248b0

// @f4 0x142b248e0
// Scaleform::Render::`dynamic initializer for 'StateNone_InterfaceImpl''   render_states.cpp:24
namespace f4m_142b248f0 {
extern unsigned char DAT_142eeaf38[];
extern void* Scaleform_Render_StateNone_InterfaceImpl;
void StateData_Interface_ctor(void*, int);
void atexit_f(void (*)());
void Scaleform_Render_destroy_StateNone_InterfaceImpl();

void Scaleform_Render_init_StateNone_InterfaceImpl()
{
    StateData_Interface_ctor(&Scaleform_Render_StateNone_InterfaceImpl, 0);
    Scaleform_Render_StateNone_InterfaceImpl = DAT_142eeaf38;
    atexit_f(Scaleform_Render_destroy_StateNone_InterfaceImpl);
}
}   // namespace f4m_142b248f0

// @f4 0x142c01840
// `dynamic atexit destructor for 'Scaleform::Render::BlendState::InterfaceImpl''
namespace f4m_142c01850 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ec9510;
extern void* Render_BlendState_InterfaceImpl;

void destroy_InterfaceImpl()
{
    Render_BlendState_InterfaceImpl = &DAT_142ec9510;
}
}   // namespace f4m_142c01850

// @f4 0x142c01850
// `dynamic atexit destructor for 'Scaleform::Render::FilterState::InterfaceImpl''
namespace f4m_142c01860 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ec9510;
extern void* Render_FilterState_InterfaceImpl;

void destroy_InterfaceImpl_2()
{
    Render_FilterState_InterfaceImpl = &DAT_142ec9510;
}
}   // namespace f4m_142c01860

// @f4 0x142c01860
// `dynamic atexit destructor for 'Scaleform::Render::Internal_MaskOwnerState::InterfaceImpl''
namespace f4m_142c01870 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ec9510;
extern void* Render_Internal_MaskOwnerState_InterfaceImpl;

void destroy_InterfaceImpl_3()
{
    Render_Internal_MaskOwnerState_InterfaceImpl = &DAT_142ec9510;
}
}   // namespace f4m_142c01870

// @f4 0x142c01870
// `dynamic atexit destructor for 'Scaleform::Render::MaskNodeState::InterfaceImpl''
namespace f4m_142c01880 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ec9510;
extern void* Render_MaskNodeState_InterfaceImpl;

void destroy_InterfaceImpl_4()
{
    Render_MaskNodeState_InterfaceImpl = &DAT_142ec9510;
}
}   // namespace f4m_142c01880

// @f4 0x142c01880
// `dynamic atexit destructor for 'Scaleform::Render::OrigNodeBoundsState::InterfaceImpl''
namespace f4m_142c01890 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ec9510;
extern void* Render_OrigNodeBoundsState_InterfaceImpl;

void destroy_InterfaceImpl_5()
{
    Render_OrigNodeBoundsState_InterfaceImpl = &DAT_142ec9510;
}
}   // namespace f4m_142c01890

// @f4 0x142c01890
// `dynamic atexit destructor for 'Scaleform::Render::OrigScale9ParentState::InterfaceImpl''
namespace f4m_142c018a0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ec9510;
extern void* Render_OrigScale9ParentState_InterfaceImpl;

void destroy_InterfaceImpl_6()
{
    Render_OrigScale9ParentState_InterfaceImpl = &DAT_142ec9510;
}
}   // namespace f4m_142c018a0

// @f4 0x142c018a0
// `dynamic atexit destructor for 'Scaleform::Render::ProjectionMatrix3DState::InterfaceImpl''
namespace f4m_142c018b0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ec9510;
extern void* Render_ProjectionMatrix3DState_InterfaceImpl;

void destroy_InterfaceImpl_7()
{
    Render_ProjectionMatrix3DState_InterfaceImpl = &DAT_142ec9510;
}
}   // namespace f4m_142c018b0

// @f4 0x142c018b0
// `dynamic atexit destructor for 'Scaleform::Render::Scale9State::InterfaceImpl''
namespace f4m_142c018c0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ec9510;
extern void* Render_Scale9State_InterfaceImpl;

void destroy_InterfaceImpl_8()
{
    Render_Scale9State_InterfaceImpl = &DAT_142ec9510;
}
}   // namespace f4m_142c018c0

// @f4 0x142c018c0
// `dynamic atexit destructor for 'Scaleform::Render::UserDataState::InterfaceImpl''
namespace f4m_142c018d0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ec9510;
extern void* Render_UserDataState_InterfaceImpl;

void destroy_InterfaceImpl_9()
{
    Render_UserDataState_InterfaceImpl = &DAT_142ec9510;
}
}   // namespace f4m_142c018d0

// @f4 0x142c018d0
// `dynamic atexit destructor for 'Scaleform::Render::ViewMatrix3DState::InterfaceImpl''
namespace f4m_142c018e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ec9510;
extern void* Render_ViewMatrix3DState_InterfaceImpl;

void destroy_InterfaceImpl_10()
{
    Render_ViewMatrix3DState_InterfaceImpl = &DAT_142ec9510;
}
}   // namespace f4m_142c018e0

// @f4 0x142c018e0
// Scaleform::Render::`dynamic atexit destructor for 'StateNone_InterfaceImpl''
namespace f4m_142c018f0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ec9510;
extern void* Scaleform_Render_StateNone_InterfaceImpl;

void Scaleform_Render_destroy_StateNone_InterfaceImpl()
{
    Scaleform_Render_StateNone_InterfaceImpl = &DAT_142ec9510;
}
}   // namespace f4m_142c018f0

#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x140c783c0
// NonActorMagicTarget::GetTargetStatsObject   nonactormagictarget.cpp:38
namespace f4m_140c783d0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* NonActorMagicTarget_GetTargetStatsObject(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_140c783d0

// @f4 0x140c783d0
// NonActorMagicTarget::SetTargetStatsObject   nonactormagictarget.cpp:43
namespace f4m_140c783e0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void NonActorMagicTarget_SetTargetStatsObject(UnkObject* self, void* value) {
    self->unk30 = value;
}
}   // namespace f4m_140c783e0

// @f4 0x140c783e0
// NonActorMagicTarget::AddTarget   nonactormagictarget.cpp:48
namespace f4m_140c783f0 {
uint8_t MagicTarget_AddTarget(void*);
void MagicTarget_UpdateTarget(void*, float);

uint32_t NonActorMagicTarget_AddTarget(void* object)
{
    uint8_t result = MagicTarget_AddTarget(object);
    if (result != 0) {
        MagicTarget_UpdateTarget(object, 1.0f);
    }
    return result;
}
}   // namespace f4m_140c783f0

// @f4 0x140c78420
// NonActorMagicTarget::CanAddActiveEffect   nonactormagictarget.cpp:66
namespace f4m_140c78430 {
class NonActorMagicTarget;

bool NonActorMagicTarget_CanAddActiveEffect(const NonActorMagicTarget*)
{
    return true;
}
}   // namespace f4m_140c78430

// @f4 0x140c78430
// NonActorMagicTarget::GetActiveEffectList   nonactormagictarget.cpp:58
namespace f4m_140c78440 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* NonActorMagicTarget_GetActiveEffectList(UnkObject* self) {
    return &self->unk20;
}
}   // namespace f4m_140c78440

// @f4 0x140c784d0
// <lambda_7a0c5f31ee24a4e51898ac2c6035fbcf>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c784e0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_7a0c5f31_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c784e0

// @f4 0x140c78630
// <lambda_191cc6a1158386c36e0432df1a0a85a8>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c78640 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_191cc6a1_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c78640

// @f4 0x140c78650
// <lambda_191cc6a1158386c36e0432df1a0a85a8>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c78660 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_191cc6a1(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c78660

// @f4 0x140c786f0
// NonActorMagicTarget::~NonActorMagicTarget
namespace f4m_140c78700 {
struct Object;

struct Member18_Object
{
	char data[0x20];
};

struct Member38_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18_Object k18;
	Member38_Object k38;
};

extern void* DAT_142c4bdf0[];
void ActiveEffectList_Revert(void*, unsigned int);
void BSTArray_dtor(void*);
void MagicTarget_dtor(void*);

void NonActorMagicTarget_dtor(Object* apThis)
{
	ActiveEffectList_Revert(&apThis->k38, 0);
	BSTArray_dtor(&apThis->k38);
	MagicTarget_dtor(&apThis->k18);
	apThis->pVtable = DAT_142c4bdf0;
}
}   // namespace f4m_140c78700

// @f4 0x140c78740
// NonActorMagicTarget::`scalar deleting destructor'
namespace f4m_140c78750 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)
void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// Stand-in for the member at 0x18; its destructor is MagicTarget_dtor.
class MemberA_FUN_140c6b230
{
public:
    ~MemberA_FUN_140c6b230() throw();
    char data[0x20];
};

// Stand-in for the member at 0x38; its destructor is BSTArray_dtor.
class MemberB_FUN_140c72320
{
public:
    ~MemberB_FUN_140c72320() throw();
    char data[0x20];
};

void ActiveEffectList_Revert(void* member, int flag) throw();

struct Holder_140c78750
{
    ~Holder_140c78750() throw() { ActiveEffectList_Revert(this, 0); }
    MemberB_FUN_140c72320 inner;
};

// src: RTTI (vtable ??_7BSExtraData@@6B@)
class BSExtraData
{
public:
    virtual ~BSExtraData() throw() {}

    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
    }

    char pad08[0x10];
};

// src: RTTI (class name, virtual slot 0: deleting destructor)
class NonActorMagicTarget : public BSExtraData
{
public:

    void* NonActorMagicTarget_scalar_deleting_destructor(uint32_t flags);

    MemberA_FUN_140c6b230 a;    // 0x18
    Holder_140c78750 b;    // 0x38
};

void* NonActorMagicTarget::NonActorMagicTarget_scalar_deleting_destructor(uint32_t flags)
{
    this->NonActorMagicTarget::~NonActorMagicTarget();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_140c78750

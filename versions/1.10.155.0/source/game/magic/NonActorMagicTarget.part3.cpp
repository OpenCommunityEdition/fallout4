#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>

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

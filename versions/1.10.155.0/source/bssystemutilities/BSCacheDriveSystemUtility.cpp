#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <string>
#include <sstream>
#include <stdlib.h>

// @f4 0x14292d310
// BSCacheDriveSystemUtility::~BSCacheDriveSystemUtility   bscachedrivesystemutility.cpp:27
namespace f4m_14292d320 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_1430a21b8[];
}

void BSCacheDriveSystemUtility_dtor(void* self)
{
    *(void**)self = DAT_1430a21b8;
}
}   // namespace f4m_14292d320

// @f4 0x14292d330
// BSCacheDriveSystemUtility::Initialize   bscachedrivesystemutility.cpp:35
namespace f4m_14292d340 {
class TaskState {
public:
    virtual void onFirst() = 0;
    virtual void onActivate() = 0;
    virtual void onDeactivate() = 0;

    int unk08;
    int unk0c;
    int unk10;
    volatile int unk14;
    bool unk18;
    bool unk19;
};

void BSCacheDriveSystemUtility_Initialize(TaskState* self, bool enable) {
    if (self->unk18)
        return;
    if (self->unk14 != 0 && (self->unk14 != 2 || enable != 1 || self->unk19))
        return;
    self->onDeactivate();
    self->unk19 = enable;
    self->unk14 = 1;
    self->unk18 = true;
    self->onActivate();
}
}   // namespace f4m_14292d340

// @f4 0x14292d390
// BSCacheDriveSystemUtility::Destroy   bscachedrivesystemutility.cpp:66
namespace f4m_14292d3a0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
};


void BSCacheDriveSystemUtility_Destroy(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s2();
    return;
}
}   // namespace f4m_14292d3a0

// @f4 0x14292d3a0
// BSCacheDriveSystemUtility::QPartitionPrefix   bscachedrivesystemutility.cpp:60
namespace f4m_14292d3b0 {
void *BSCacheDriveSystemUtility_QPartitionPrefix(const void *object, uint32_t index) {
  const char *bytes = static_cast<const char *>(object);
  void *const *entries = *reinterpret_cast<void *const *const *>(bytes + 8);
  if (entries && index < *reinterpret_cast<const uint32_t *>(bytes + 0x10)) {
    return entries[index];
  }
  return nullptr;
}
}   // namespace f4m_14292d3b0

// @f4 0x14292d3c0
// BSCacheDriveSystemUtility::BSCacheDriveSystemUtility   bscachedrivesystemutility.cpp:20
namespace f4m_14292d3d0 {
struct Object
{
	void** pVtable;
	volatile unsigned __int64 u8;
	volatile unsigned int u10;
	volatile unsigned int u14;
	volatile unsigned short u18;
};
extern void* DAT_1430a21b8[];

Object* BSCacheDriveSystemUtility_ctor(Object* apThis)
{
	apThis->pVtable = DAT_1430a21b8;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u14 = 0;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_14292d3d0

// @f4 0x14292d3e0
// BSCacheDriveSystemUtility::`scalar deleting destructor'
namespace f4m_14292d3f0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSCacheDriveSystemUtility, vtable slot 0 is its scalar deleting destructor)
class BSCacheDriveSystemUtility
{
public:
	virtual ~BSCacheDriveSystemUtility() {}

	void* BSCacheDriveSystemUtility_scalar_deleting_destructor(unsigned int flags);
};

void* BSCacheDriveSystemUtility::BSCacheDriveSystemUtility_scalar_deleting_destructor(unsigned int flags)
{
	this->BSCacheDriveSystemUtility::~BSCacheDriveSystemUtility();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14292d3f0

// @f4 0x14292d430
// BSCacheDriveSystemUtility::DoDestroy   bscachedrivesystemutility.h:62
namespace f4m_14292d440 {
class BSCacheDriveSystemUtility;

void BSCacheDriveSystemUtility_DoDestroy(BSCacheDriveSystemUtility*)
{
}
}   // namespace f4m_14292d440

// @f4 0x14292d440
// BSCacheDriveSystemUtility::DoFlush   bscachedrivesystemutility.h:63
namespace f4m_14292d450 {
class BSCacheDriveSystemUtility;

void BSCacheDriveSystemUtility_DoFlush(BSCacheDriveSystemUtility*)
{
}
}   // namespace f4m_14292d450

// @f4 0x14292d450
// BSCacheDriveSystemUtility::DoInitialize   bscachedrivesystemutility.h:61
namespace f4m_14292d460 {
class BSCacheDriveSystemUtility;

void BSCacheDriveSystemUtility_DoInitialize(BSCacheDriveSystemUtility*)
{
}
}   // namespace f4m_14292d460

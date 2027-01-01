#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include "TESForm.h"
#include <string.h>
#include <new>
#include <memory>
#include <utility>
#include "BSFixedString.h"
#include "Setting.h"
#include "MemoryManager.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include <cstdint>

// @f4 0x1413009f0
// BSTEventSink<BGSRadiationDamageEvent>::`scalar deleting destructor'
namespace f4m_141300a00 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSRadiationDamageEvent;

// src: RTTI (BSTEventSink<BGSRadiationDamageEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTEventSink<BGSRadiationDamageEvent>::BSTEventSink_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141300a00

// @f4 0x141300a40
// BSTEventSink<TESMagicEffectApplyEvent>::`scalar deleting destructor'
namespace f4m_141300a50 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESMagicEffectApplyEvent;

// src: RTTI (BSTEventSink<TESMagicEffectApplyEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_2(unsigned int flags);
};

template <>
void* BSTEventSink<TESMagicEffectApplyEvent>::BSTEventSink_scalar_deleting_destructor_2(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141300a50

// @f4 0x1413033f0
// GameScript::`anonymous namespace'::MagicEffectApplyFilter::QCaster   bgsgamescriptcombateventhandler.cpp:627
namespace f4m_141303400 {
// Returns the pointer the given holder starts with.
void* GameScript_MagicEffectApplyFilter_QCaster(void* const* holder)
{
    return *holder;
}
}   // namespace f4m_141303400

// @f4 0x141303400
// GameScript::`anonymous namespace'::HitFilter::QCause   bgsgamescriptcombateventhandler.cpp:279
namespace f4m_141303410 {
// The object whose first pointer this returns (src: reasoned name).
struct UnkObject_141303410
{
    void* unk00;
};

void* GameScript_HitFilter_QCause(UnkObject_141303410* object)
{
    return object->unk00;
}
}   // namespace f4m_141303410

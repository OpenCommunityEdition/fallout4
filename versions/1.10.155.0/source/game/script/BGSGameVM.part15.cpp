#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <emmintrin.h>
#include <stdint.h>
#include "TESObjectREFR.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <functional>
#include <new>
#include "BSIntrusiveRefCounted.h"
#include <memory>
#include <ctype.h>
#include "BSTArray.h"
#include "TESForm.h"
#include <string.h>
#include <cstdint>
#include <windows.h>
#include <cstdlib>
#include <stddef.h>

// @f4 0x14137fcc0
// BSTEventSink<TESFormDeleteEvent>::`scalar deleting destructor'
namespace f4m_14137fcd0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESFormDeleteEvent;

// src: RTTI (BSTEventSink<TESFormDeleteEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTEventSink<TESFormDeleteEvent>::BSTEventSink_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14137fcd0

// @f4 0x14137fd10
// BSTEventSink<TESFormIDRemapEvent>::`scalar deleting destructor'
namespace f4m_14137fd20 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESFormIDRemapEvent;

// src: RTTI (BSTEventSink<TESFormIDRemapEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_2(unsigned int flags);
};

template <>
void* BSTEventSink<TESFormIDRemapEvent>::BSTEventSink_scalar_deleting_destructor_2(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14137fd20

// @f4 0x14137fd60
// BSTEventSink<TESInitScriptEvent>::`scalar deleting destructor'
namespace f4m_14137fd70 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESInitScriptEvent;

// src: RTTI (BSTEventSink<TESInitScriptEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_3(unsigned int flags);
};

template <>
void* BSTEventSink<TESInitScriptEvent>::BSTEventSink_scalar_deleting_destructor_3(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14137fd70

// @f4 0x14137fdb0
// BSTEventSink<TESResolveNPCTemplatesEvent>::`scalar deleting destructor'
namespace f4m_14137fdc0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESResolveNPCTemplatesEvent;

// src: RTTI (BSTEventSink<TESResolveNPCTemplatesEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_4(unsigned int flags);
};

template <>
void* BSTEventSink<TESResolveNPCTemplatesEvent>::BSTEventSink_scalar_deleting_destructor_4(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14137fdc0

// @f4 0x14137fe00
// BSTEventSink<TESUniqueIDChangeEvent>::`scalar deleting destructor'
namespace f4m_14137fe10 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESUniqueIDChangeEvent;

// src: RTTI (BSTEventSink<TESUniqueIDChangeEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_5(unsigned int flags);
};

template <>
void* BSTEventSink<TESUniqueIDChangeEvent>::BSTEventSink_scalar_deleting_destructor_5(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14137fe10

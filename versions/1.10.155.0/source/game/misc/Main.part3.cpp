#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <string.h>
#include <time.h>
#include <windows.h>
#include "Setting.h"
#include <stdlib.h>
#include "NiRefObject.h"
#include "BSSimpleList.h"
#include <stdint.h>
#include "BSFixedString.h"
#include <atomic>
#include "BSScrapArray.h"
#include <cstdint>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140d49130
// BSTEventSink<TESSleepStartEvent>::`scalar deleting destructor'
namespace f4m_140d49140 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESSleepStartEvent;

// src: RTTI (BSTEventSink<TESSleepStartEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_4(unsigned int flags);
};

template <>
void* BSTEventSink<TESSleepStartEvent>::BSTEventSink_scalar_deleting_destructor_4(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d49140

// @f4 0x140d49180
// BSTEventSink<TESSleepStopEvent>::`scalar deleting destructor'
namespace f4m_140d49190 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESSleepStopEvent;

// src: RTTI (BSTEventSink<TESSleepStopEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_5(unsigned int flags);
};

template <>
void* BSTEventSink<TESSleepStopEvent>::BSTEventSink_scalar_deleting_destructor_5(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d49190

// @f4 0x140d491d0
// BSTEventSink<TESWaitStartEvent>::`scalar deleting destructor'
namespace f4m_140d491e0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESWaitStartEvent;

// src: RTTI (BSTEventSink<TESWaitStartEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_6(unsigned int flags);
};

template <>
void* BSTEventSink<TESWaitStartEvent>::BSTEventSink_scalar_deleting_destructor_6(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d491e0

// @f4 0x140d49220
// BSTEventSink<TESWaitStopEvent>::`scalar deleting destructor'
namespace f4m_140d49230 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESWaitStopEvent;

// src: RTTI (BSTEventSink<TESWaitStopEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_7(unsigned int flags);
};

template <>
void* BSTEventSink<TESWaitStopEvent>::BSTEventSink_scalar_deleting_destructor_7(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d49230

// @f4 0x140d4dfe0
// BSTSingletonSDM<VATS,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4dff0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458e2a30;
extern SingletonSource DAT_145ab3b10;
Singleton* VATS_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_65()
{
    if (!DAT_1458e2a30)
        DAT_1458e2a30 = VATS_ctor(&DAT_145ab3b10);
}
}   // namespace f4m_140d4dff0

// @f4 0x140d4ec70
// BSTSingletonSDMBase<BSTSDMTraits<VATS,BSTSingletonSDMOpStaticBuffer<VATS> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4ec80 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458e2a30;
extern SingletonSource DAT_145ab3b10;
Singleton* VATS_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_66()
{
    if (!DAT_1458e2a30)
        DAT_1458e2a30 = VATS_ctor(&DAT_145ab3b10);
}
}   // namespace f4m_140d4ec80

// @f4 0x140d4fae0
// BSTSingletonSDM<VATS,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4faf0 {
// VATS: the singleton object (destroyed through its virtual destructor).
class VATS {
public:
    virtual ~VATS();
};

extern VATS* g_1458e2a30;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<VATS,BSTSingletonSDMOpStaticBuffer>
struct VATSSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void VATSSDM::KillSDM()
{
    if (g_1458e2a30) {
        g_1458e2a30->~VATS();
        g_1458e2a30 = nullptr;
    }
}
}   // namespace f4m_140d4faf0

// @f4 0x140d50840
// BSTSingletonSDMBase<BSTSDMTraits<VATS,BSTSingletonSDMOpStaticBuffer<VATS> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50850 {
// VATS: the singleton object (destroyed through its virtual destructor).
class VATS {
public:
    virtual ~VATS();
};

extern VATS* g_1458e2a30;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<VATS,BSTSingletonSDMOpStaticBuffer<VATS>>>
struct VATSSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void VATSSDMBase::KillSDM()
{
    if (g_1458e2a30) {
        g_1458e2a30->~VATS();
        g_1458e2a30 = nullptr;
    }
}
}   // namespace f4m_140d50850

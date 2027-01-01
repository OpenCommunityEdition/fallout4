#include "f4_common.h"
#include <intrin.h>
#include <functional>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include "TESForm.h"
#include "BSScrapArray.h"
#include <utility>
#include "Setting.h"
#include <string.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <cstdint>
#include <atomic>
#include "hkPlanarPrelude.h"

// @f4 0x141467ff0
// BSTEventSink<BGSLocationLoadedEvent>::`scalar deleting destructor'
namespace f4m_141468000 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSLocationLoadedEvent;

// src: RTTI (BSTEventSink<BGSLocationLoadedEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTEventSink<BGSLocationLoadedEvent>::BSTEventSink_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141468000

// @f4 0x141468040
// BSTEventSink<BGSOnPlayerCompanionDismiss>::`scalar deleting destructor'
namespace f4m_141468050 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSOnPlayerCompanionDismiss;

// src: RTTI (BSTEventSink<BGSOnPlayerCompanionDismiss>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_2(unsigned int flags);
};

template <>
void* BSTEventSink<BGSOnPlayerCompanionDismiss>::BSTEventSink_scalar_deleting_destructor_2(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141468050

// @f4 0x141468090
// BSTEventSink<BGSOnPlayerCreateRobotEvent>::`scalar deleting destructor'
namespace f4m_1414680a0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSOnPlayerCreateRobotEvent;

// src: RTTI (BSTEventSink<BGSOnPlayerCreateRobotEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_3(unsigned int flags);
};

template <>
void* BSTEventSink<BGSOnPlayerCreateRobotEvent>::BSTEventSink_scalar_deleting_destructor_3(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1414680a0

// @f4 0x1414680e0
// BSTEventSink<BGSOnPlayerEnterVertibirdEvent>::`scalar deleting destructor'
namespace f4m_1414680f0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSOnPlayerEnterVertibirdEvent;

// src: RTTI (BSTEventSink<BGSOnPlayerEnterVertibirdEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_4(unsigned int flags);
};

template <>
void* BSTEventSink<BGSOnPlayerEnterVertibirdEvent>::BSTEventSink_scalar_deleting_destructor_4(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1414680f0

// @f4 0x141468130
// BSTEventSink<BGSOnPlayerFallLongDistances>::`scalar deleting destructor'
namespace f4m_141468140 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSOnPlayerFallLongDistances;

// src: RTTI (BSTEventSink<BGSOnPlayerFallLongDistances>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_5(unsigned int flags);
};

template <>
void* BSTEventSink<BGSOnPlayerFallLongDistances>::BSTEventSink_scalar_deleting_destructor_5(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141468140

// @f4 0x141468180
// BSTEventSink<BGSOnPlayerFireWeaponEvent>::`scalar deleting destructor'
namespace f4m_141468190 {
class MemoryManager;
struct BGSOnPlayerFireWeaponEvent;

template <class Event>
struct BSTEventSink {
    const void* const* dispatch;
};

typedef BSTEventSink<BGSOnPlayerFireWeaponEvent> PlayerFireEventSink;

extern const void* const DAT_142db3fe8[];
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: RTTI (the player fire event sink) and the optional storage release in its deleting destructor.
PlayerFireEventSink* DestroyPlayerFireEventSink(PlayerFireEventSink* sink, uint32_t flags)
{
    sink->dispatch = DAT_142db3fe8;
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, sink, false);
    }
    return sink;
}
}   // namespace f4m_141468190

// @f4 0x1414681d0
// BSTEventSink<BGSOnPlayerHealTeammateEvent>::`scalar deleting destructor'
namespace f4m_1414681e0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSOnPlayerHealTeammateEvent;

// src: RTTI (BSTEventSink<BGSOnPlayerHealTeammateEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_6(unsigned int flags);
};

template <>
void* BSTEventSink<BGSOnPlayerHealTeammateEvent>::BSTEventSink_scalar_deleting_destructor_6(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1414681e0

// @f4 0x141468220
// BSTEventSink<BGSOnPlayerModArmorWeaponEvent>::`scalar deleting destructor'
namespace f4m_141468230 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSOnPlayerModArmorWeaponEvent;

// src: RTTI (BSTEventSink<BGSOnPlayerModArmorWeaponEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_7(unsigned int flags);
};

template <>
void* BSTEventSink<BGSOnPlayerModArmorWeaponEvent>::BSTEventSink_scalar_deleting_destructor_7(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141468230

// @f4 0x141468270
// BSTEventSink<BGSOnPlayerModRobotEvent>::`scalar deleting destructor'
namespace f4m_141468280 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return &DAT_1438cc980;
}

struct BGSOnPlayerModRobotEvent;
template <class Event> class BSTEventSource;

// src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Deleting destructor of the robot-mod event sink: destroys it and frees it when asked to.
BSTEventSink<BGSOnPlayerModRobotEvent>* BSTEventSink_scalar_deleting_destructor_8(BSTEventSink<BGSOnPlayerModRobotEvent>* sink, uint32_t flags)
{
    sink->BSTEventSink<BGSOnPlayerModRobotEvent>::~BSTEventSink();
    if (flags & 1)
        MemoryManager_Deallocate(GetMemoryManager(), sink, false);
    return sink;
}
}   // namespace f4m_141468280

// @f4 0x1414682c0
// BSTEventSink<BGSOnPlayerSwimmingEvent>::`scalar deleting destructor'
namespace f4m_1414682d0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSOnPlayerSwimmingEvent;

// src: RTTI (BSTEventSink<BGSOnPlayerSwimmingEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_9(unsigned int flags);
};

template <>
void* BSTEventSink<BGSOnPlayerSwimmingEvent>::BSTEventSink_scalar_deleting_destructor_9(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1414682d0

// @f4 0x141468310
// BSTEventSink<BGSOnPlayerUseWorkBenchEvent>::`scalar deleting destructor'
namespace f4m_141468320 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSOnPlayerUseWorkBenchEvent;

// src: RTTI (BSTEventSink<BGSOnPlayerUseWorkBenchEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_10(unsigned int flags);
};

template <>
void* BSTEventSink<BGSOnPlayerUseWorkBenchEvent>::BSTEventSink_scalar_deleting_destructor_10(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141468320

// @f4 0x141468360
// BSTEventSink<BGSOnSpeechChallengeAvailable>::`scalar deleting destructor'
namespace f4m_141468370 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSOnSpeechChallengeAvailable;

// src: RTTI (BSTEventSink<BGSOnSpeechChallengeAvailable>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_11(unsigned int flags);
};

template <>
void* BSTEventSink<BGSOnSpeechChallengeAvailable>::BSTEventSink_scalar_deleting_destructor_11(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141468370

// @f4 0x141468590
// BSTEventSink<TESActivateEvent>::`scalar deleting destructor'
namespace f4m_1414685a0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESActivateEvent;

// src: RTTI (BSTEventSink<TESActivateEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_15(unsigned int flags);
};

template <>
void* BSTEventSink<TESActivateEvent>::BSTEventSink_scalar_deleting_destructor_15(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1414685a0

// @f4 0x1414685e0
// BSTEventSink<TESActiveEffectApplyRemoveEvent>::`scalar deleting destructor'
namespace f4m_1414685f0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESActiveEffectApplyRemoveEvent;

// src: RTTI (BSTEventSink<TESActiveEffectApplyRemoveEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_16(unsigned int flags);
};

template <>
void* BSTEventSink<TESActiveEffectApplyRemoveEvent>::BSTEventSink_scalar_deleting_destructor_16(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1414685f0

// @f4 0x141468630
// BSTEventSink<TESActorLocationChangeEvent>::`scalar deleting destructor'
namespace f4m_141468640 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESActorLocationChangeEvent;

// src: RTTI (BSTEventSink<TESActorLocationChangeEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_17(unsigned int flags);
};

template <>
void* BSTEventSink<TESActorLocationChangeEvent>::BSTEventSink_scalar_deleting_destructor_17(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141468640

// @f4 0x141468680
// BSTEventSink<TESBookReadEvent>::`scalar deleting destructor'
namespace f4m_141468690 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct TESBookReadEvent;

template<class Event>
struct BSTEventSink
{
    virtual ~BSTEventSink() {}
    virtual uint32_t ReceiveEvent(const Event& event, void* source);
};

struct BookReadSink : BSTEventSink<TESBookReadEvent>
{
    BookReadSink* BSTEventSink_scalar_deleting_destructor_18(uint32_t flags);
};

BookReadSink* BookReadSink::BSTEventSink_scalar_deleting_destructor_18(uint32_t flags)
{
    this->BSTEventSink<TESBookReadEvent>::~BSTEventSink();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }

    return this;
}
}   // namespace f4m_141468690

// @f4 0x1414686d0
// BSTEventSink<TESCellAttachDetachEvent>::`scalar deleting destructor'
namespace f4m_1414686e0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESCellAttachDetachEvent;

// src: RTTI (BSTEventSink<TESCellAttachDetachEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_19(unsigned int flags);
};

template <>
void* BSTEventSink<TESCellAttachDetachEvent>::BSTEventSink_scalar_deleting_destructor_19(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1414686e0

// @f4 0x141468720
// BSTEventSink<TESCellFullyLoadedEvent>::`scalar deleting destructor'
namespace f4m_141468730 {
// vftable of BSTEventSink<TESCellFullyLoadedEvent>.  src: RTTI
extern const void* const DAT_142db4138[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for BSTEventSink<TESCellFullyLoadedEvent>.
struct EventSink141468730 {
    const void* const* vftable;

    EventSink141468730* BSTEventSink_scalar_deleting_destructor_20(uint32_t flags);
};

// src: RTTI - BSTEventSink<TESCellFullyLoadedEvent>, virtual function slot 0: scalar deleting destructor.
EventSink141468730* EventSink141468730::BSTEventSink_scalar_deleting_destructor_20(uint32_t flags)
{
    vftable = DAT_142db4138;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141468730

// @f4 0x141468770
// BSTEventSink<TESCombatEvent>::`scalar deleting destructor'
namespace f4m_141468780 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESCombatEvent;

// src: RTTI (BSTEventSink<TESCombatEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_21(unsigned int flags);
};

template <>
void* BSTEventSink<TESCombatEvent>::BSTEventSink_scalar_deleting_destructor_21(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141468780

// @f4 0x1414687c0
// BSTEventSink<TESCommandModeCompleteCommandEvent>::`scalar deleting destructor'
namespace f4m_1414687d0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESCommandModeCompleteCommandEvent;

// src: RTTI (BSTEventSink<TESCommandModeCompleteCommandEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_22(unsigned int flags);
};

template <>
void* BSTEventSink<TESCommandModeCompleteCommandEvent>::BSTEventSink_scalar_deleting_destructor_22(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1414687d0

// @f4 0x141468810
// BSTEventSink<TESCommandModeGiveCommandEvent>::`scalar deleting destructor'
namespace f4m_141468820 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESCommandModeGiveCommandEvent;

// src: RTTI (BSTEventSink<TESCommandModeGiveCommandEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_23(unsigned int flags);
};

template <>
void* BSTEventSink<TESCommandModeGiveCommandEvent>::BSTEventSink_scalar_deleting_destructor_23(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141468820

// @f4 0x141468860
// BSTEventSink<TESConsciousnessEvent>::`scalar deleting destructor'
namespace f4m_141468870 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* DAT_142db4240[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct ConsciousnessEventSink
{
    const void** vtable;

    ConsciousnessEventSink* BSTEventSink_scalar_deleting_destructor_24(uint8_t deleteFlags);
};

ConsciousnessEventSink* ConsciousnessEventSink::BSTEventSink_scalar_deleting_destructor_24(uint8_t deleteFlags)
{
    vtable = DAT_142db4240;
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141468870

// @f4 0x1414688b0
// BSTEventSink<TESDeferredKillEvent>::`scalar deleting destructor'
namespace f4m_1414688c0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESDeferredKillEvent;

// src: RTTI (BSTEventSink<TESDeferredKillEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_25(unsigned int flags);
};

template <>
void* BSTEventSink<TESDeferredKillEvent>::BSTEventSink_scalar_deleting_destructor_25(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1414688c0

// @f4 0x141468900
// BSTEventSink<TESEnterBleedoutEvent>::`scalar deleting destructor'
namespace f4m_141468910 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESEnterBleedoutEvent;

// src: RTTI (BSTEventSink<TESEnterBleedoutEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_26(unsigned int flags);
};

template <>
void* BSTEventSink<TESEnterBleedoutEvent>::BSTEventSink_scalar_deleting_destructor_26(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141468910

// @f4 0x141468950
// BSTEventSink<TESEnterSneakingEvent>::`scalar deleting destructor'
namespace f4m_141468960 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESEnterSneakingEvent;

// src: RTTI (BSTEventSink<TESEnterSneakingEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_27(unsigned int flags);
};

template <>
void* BSTEventSink<TESEnterSneakingEvent>::BSTEventSink_scalar_deleting_destructor_27(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141468960

// @f4 0x1414689a0
// BSTEventSink<TESEscortWaitStartEvent>::`scalar deleting destructor'
namespace f4m_1414689b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESEscortWaitStartEvent;

// src: RTTI (BSTEventSink<TESEscortWaitStartEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_28(unsigned int flags);
};

template <>
void* BSTEventSink<TESEscortWaitStartEvent>::BSTEventSink_scalar_deleting_destructor_28(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1414689b0

// @f4 0x1414689f0
// BSTEventSink<TESEscortWaitStopEvent>::`scalar deleting destructor'
namespace f4m_141468a00 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESEscortWaitStopEvent;

// src: RTTI (BSTEventSink<TESEscortWaitStopEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_29(unsigned int flags);
};

template <>
void* BSTEventSink<TESEscortWaitStopEvent>::BSTEventSink_scalar_deleting_destructor_29(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141468a00

// @f4 0x141468a40
// BSTEventSink<TESExitFurnitureEvent>::`scalar deleting destructor'
namespace f4m_141468a50 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESExitFurnitureEvent;

// src: RTTI (BSTEventSink<TESExitFurnitureEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_30(unsigned int flags);
};

template <>
void* BSTEventSink<TESExitFurnitureEvent>::BSTEventSink_scalar_deleting_destructor_30(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141468a50

// @f4 0x141468a90
// BSTEventSink<TESGrabReleaseEvent>::`scalar deleting destructor'
namespace f4m_141468aa0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

struct TESGrabReleaseEvent;

template <class Event>
class BSTEventSource;

// Receiver of one event type.  src: RTTI
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// A sink for grab/release events.
class GrabReleaseSink : public BSTEventSink<TESGrabReleaseEvent>
{
public:
    int ProcessEvent(const TESGrabReleaseEvent& event, BSTEventSource<TESGrabReleaseEvent>* source);

    GrabReleaseSink* BSTEventSink_scalar_deleting_destructor_31(uint32_t flags);
};

// Deleting destructor: tears down to the sink interface and frees the object when asked to.
GrabReleaseSink* GrabReleaseSink::BSTEventSink_scalar_deleting_destructor_31(uint32_t flags)
{
    this->BSTEventSink<TESGrabReleaseEvent>::~BSTEventSink();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_141468aa0

// @f4 0x141468ae0
// BSTEventSink<TESLimbCrippleEvent>::`scalar deleting destructor'
namespace f4m_141468af0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESLimbCrippleEvent;

// src: RTTI (BSTEventSink<TESLimbCrippleEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_32(unsigned int flags);
};

template <>
void* BSTEventSink<TESLimbCrippleEvent>::BSTEventSink_scalar_deleting_destructor_32(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141468af0

// @f4 0x141468b30
// BSTEventSink<TESLockChangedEvent>::`scalar deleting destructor'
namespace f4m_141468b40 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESLockChangedEvent;

// src: RTTI (BSTEventSink<TESLockChangedEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_33(unsigned int flags);
};

template <>
void* BSTEventSink<TESLockChangedEvent>::BSTEventSink_scalar_deleting_destructor_33(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141468b40

// @f4 0x141468b80
// BSTEventSink<TESObjectLoadedEvent>::`scalar deleting destructor'
namespace f4m_141468b90 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESObjectLoadedEvent;

// src: RTTI (BSTEventSink<TESObjectLoadedEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_34(unsigned int flags);
};

template <>
void* BSTEventSink<TESObjectLoadedEvent>::BSTEventSink_scalar_deleting_destructor_34(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141468b90

// @f4 0x141468bd0
// BSTEventSink<TESObjectREFRTranslationEvent>::`scalar deleting destructor'
namespace f4m_141468be0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESObjectREFRTranslationEvent;

// src: RTTI (BSTEventSink<TESObjectREFRTranslationEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_35(unsigned int flags);
};

template <>
void* BSTEventSink<TESObjectREFRTranslationEvent>::BSTEventSink_scalar_deleting_destructor_35(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141468be0

// @f4 0x141468c20
// BSTEventSink<TESOnPCDialogueTargetEvent>::`scalar deleting destructor'
namespace f4m_141468c30 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESOnPCDialogueTargetEvent;

// src: RTTI (BSTEventSink<TESOnPCDialogueTargetEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_36(unsigned int flags);
};

template <>
void* BSTEventSink<TESOnPCDialogueTargetEvent>::BSTEventSink_scalar_deleting_destructor_36(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141468c30

// @f4 0x141468c70
// BSTEventSink<TESPickpocketFailedEvent>::`scalar deleting destructor'
namespace f4m_141468c80 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESPickpocketFailedEvent;

// src: RTTI (BSTEventSink<TESPickpocketFailedEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_37(unsigned int flags);
};

template <>
void* BSTEventSink<TESPickpocketFailedEvent>::BSTEventSink_scalar_deleting_destructor_37(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141468c80

// @f4 0x141468cc0
// BSTEventSink<TESQuestInitEvent>::`scalar deleting destructor'
namespace f4m_141468cd0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESQuestInitEvent;

// src: RTTI (BSTEventSink<TESQuestInitEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_38(unsigned int flags);
};

template <>
void* BSTEventSink<TESQuestInitEvent>::BSTEventSink_scalar_deleting_destructor_38(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141468cd0

// @f4 0x141468d10
// BSTEventSink<TESResetEvent>::`scalar deleting destructor'
namespace f4m_141468d20 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESResetEvent;

// src: RTTI (BSTEventSink<TESResetEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_39(unsigned int flags);
};

template <>
void* BSTEventSink<TESResetEvent>::BSTEventSink_scalar_deleting_destructor_39(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141468d20

// @f4 0x141468d60
// BSTEventSink<TESSellEvent>::`scalar deleting destructor'
namespace f4m_141468d70 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESSellEvent;

// src: RTTI (BSTEventSink<TESSellEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_40(unsigned int flags);
};

template <>
void* BSTEventSink<TESSellEvent>::BSTEventSink_scalar_deleting_destructor_40(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141468d70

// @f4 0x141468db0
// BSTEventSink<TESSwitchRaceCompleteEvent>::`scalar deleting destructor'
namespace f4m_141468dc0 {
struct MemoryManager;
struct TESSwitchRaceCompleteEvent;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, int32_t alignment);

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual void ProcessEvent(const Event& event) = 0;

    BSTEventSink* BSTEventSink_scalar_deleting_destructor_41(uint32_t flags);
};

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
}

// Scalar deleting destructor: destroys the sink and frees it when bit 0 of the flags is set.
template <class Event>
BSTEventSink<Event>* BSTEventSink<Event>::BSTEventSink_scalar_deleting_destructor_41(uint32_t flags)
{
    this->BSTEventSink<Event>::~BSTEventSink();
    if (flags & 1)
    {
        FreeMemory(this);
    }
    return this;
}

template class BSTEventSink<TESSwitchRaceCompleteEvent>;
}   // namespace f4m_141468dc0

// @f4 0x141468e00
// BSTEventSink<TESTrapHitEvent>::`scalar deleting destructor'
namespace f4m_141468e10 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESTrapHitEvent;

// src: RTTI (BSTEventSink<TESTrapHitEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_42(unsigned int flags);
};

template <>
void* BSTEventSink<TESTrapHitEvent>::BSTEventSink_scalar_deleting_destructor_42(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141468e10

// @f4 0x141468e50
// BSTEventSink<WorkshopNPCTransferEvent>::`scalar deleting destructor'
namespace f4m_141468e60 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void MemoryManager_Deallocate(MemoryManager*, void*, bool);

struct WorkshopNPCTransferEvent;

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    BSTEventSink* BSTEventSink_scalar_deleting_destructor_43(uint32_t deletionFlags);
};

template <>
BSTEventSink<WorkshopNPCTransferEvent>*
BSTEventSink<WorkshopNPCTransferEvent>::BSTEventSink_scalar_deleting_destructor_43(uint32_t deletionFlags)
{
    this->BSTEventSink::~BSTEventSink();
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141468e60

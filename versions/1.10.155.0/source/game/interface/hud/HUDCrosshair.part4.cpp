#include "f4_common.h"
#include "BSTEventSink.h"
#include "Scaleform_GFx_Value.h"
#include "BSTArray_inst.h"
#include <memory>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <new>
#include "BSTArray.h"
#include <intrin.h>
#include <atomic>
#include "NiPoint3.h"

// @f4 0x140a23960
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a23970 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void BSResource_Streamer_RescheduleEntry(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3917b636_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a23970

// @f4 0x140a239b0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a239c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140a239c0

// @f4 0x140a23c70
// HUDCrosshair::UpdateDisplayObject   hudcrosshair.cpp:136
namespace f4m_140a23c80 {
class FixedString_FUN_141b427e0 {
public:
    ~FixedString_FUN_141b427e0() throw();
    const char* characters;
};

struct HUDCrosshair {
    char base[0x600];
    FixedString_FUN_141b427e0 name;
    char reserved[0x24];
    bool state;
};

extern bool DAT_143782760;

extern void HUDComponentBase_SetWidgetDisplayEnabled(HUDCrosshair*, bool) throw();
extern void BSFixedStringCS_ctor(FixedString_FUN_141b427e0*, const FixedString_FUN_141b427e0*) throw();
extern void HUDCrosshair_UpdateCrosshairColor(HUDCrosshair*) throw();
extern void HUDCrosshair_UpdateCrosshairAlpha(HUDCrosshair*) throw();
extern void HUDComponentBase_UpdateDisplayObject(HUDCrosshair*) throw();
extern void HUDCrosshair_UpdateReticleState(HUDCrosshair*) throw();
extern void HUDCrosshair_UpdateSpreadReticleRadius(HUDCrosshair*) throw();

void HUDCrosshair_UpdateDisplayObject(HUDCrosshair* crosshair)
{
    if (crosshair->state != DAT_143782760) {
        crosshair->state = DAT_143782760;
        HUDComponentBase_SetWidgetDisplayEnabled(crosshair, DAT_143782760);
    }

    FixedString_FUN_141b427e0 name;
    BSFixedStringCS_ctor(&name, &crosshair->name);
    HUDCrosshair_UpdateCrosshairColor(crosshair);
    HUDCrosshair_UpdateCrosshairAlpha(crosshair);
    HUDComponentBase_UpdateDisplayObject(crosshair);
    HUDCrosshair_UpdateReticleState(crosshair);
    HUDCrosshair_UpdateSpreadReticleRadius(crosshair);
}
}   // namespace f4m_140a23c80

// @f4 0x140a23e30
// HUDCrosshair::UpdateReticleState   hudcrosshair.cpp:158
namespace f4m_140a23e40 {
class BSFixedStringCS
{
public:
    BSFixedStringCS() throw();
    BSFixedStringCS(const BSFixedStringCS&) throw();
    BSFixedStringCS(const char*) throw();
    ~BSFixedStringCS() throw();
    BSFixedStringCS& operator=(const BSFixedStringCS&) throw();
    const char* QString() const throw();

    void* data;
};

inline void* operator new(size_t, void* p) throw() { return p; }

class BSGFxObject
{
public:
    void SetMemberString(const char*, const char*);

private:
    void* value;
};

class HUDCrosshair;

class PlayerCamera
{
private:
    bool QCameraEquals(unsigned int) const;
    friend class HUDCrosshair;
};

class Actor
{
public:
    bool IsOnMount() const;
};

namespace nsFlashCrosshair
{
    const BSFixedStringCS& QCSNone();
    const BSFixedStringCS& QCSStandard();
    const BSFixedStringCS& QCSActivate();
    const BSFixedStringCS& QCSCommand();
    const BSFixedStringCS& QCSDot();
}

enum CrosshairMode
{
    kCrosshairModeNone = 0,
    kCrosshairModeDot1 = 1,
    kCrosshairModeDot2 = 2,
    kCrosshairModeDot3 = 3,
    kCrosshairMode4 = 4,
    kCrosshairMode5 = 5,
    kCrosshairMode6 = 6,
    kCrosshairModeCommand = 7,
    kCrosshairModeActivate = 8
};

template <class T>
class BSTOptional
{
public:
    BSTOptional() {}
    bool has_value() const { return _active; }
    T& value() { return _value; }
    const T& value() const { return _value; }
    BSTOptional& operator=(const BSTOptional& a_rhs)
    {
        _active = false;
        if (a_rhs._active)
        {
            _value = a_rhs._value;
            _active = true;
        }
        return *this;
    }

private:
    union
    {
        T _value;
        unsigned char _buffer[sizeof(T)];
    };
    bool _active;
};

class PlayerCrosshairModeEvent
{
public:
    typedef CrosshairMode value_type;

    BSTOptional<CrosshairMode> optionalValue;
};

template <class T>
class BSTValueEventSink : public BSTEventSink<T>
{
public:
    class BSTEventValueData
    {
    public:
        BSTOptional<typename T::value_type> optionalValue;
        bool eventReceived;
    };

    BSTEventValueData eventDataStruct;
    BSSpinLock dataLock;
};

class HUDCrosshair
{
    class FXCrosshairBase
    {
    public:
        void* vptr;
        BSGFxObject movie;
        unsigned char pad[0x4c0];
    };

private:
    void UpdateReticleState() throw();

    unsigned char pad000[0xf8];
    FXCrosshairBase CrosshairBase_mc;
    BSTValueEventSink<PlayerCrosshairModeEvent> CrosshairModeEvent;
    unsigned char pad5e8[0x18];
public:
    BSFixedStringCS CurrentReticleState;
};

extern PlayerCamera* DAT_1458ceb28;
extern Actor* pPlayer;
extern BSFixedStringCS requestedStateStr_f;
extern unsigned int DAT_145a60ce8;
extern "C" void QCSrequestedState_2_destroy_requestedStateStr();
extern "C" int atexit(void (*)(void));

// src: PC_PDB_2019 0x140a23e40
void HUDCrosshair::UpdateReticleState() throw()
{
    BSFixedStringCS requestedState(CurrentReticleState);
    bool currentCrosshairMode = DAT_1458ceb28->QCameraEquals(0);

    BSTValueEventSink<PlayerCrosshairModeEvent>::BSTEventValueData crosshairModeData;
    {
        BSAutoLock<BSSpinLock> autoLock(CrosshairModeEvent.dataLock);
        crosshairModeData = CrosshairModeEvent.eventDataStruct;
    }

    if (crosshairModeData.optionalValue.has_value())
    {
        bool hasState = true;
        switch (crosshairModeData.optionalValue.value())
        {
        case kCrosshairModeNone:
            hasState = false;
            break;
        case kCrosshairModeDot1:
        case kCrosshairModeDot2:
        case kCrosshairModeDot3:
            requestedState = nsFlashCrosshair::QCSDot();
            break;
        case kCrosshairMode4:
            if (!currentCrosshairMode && pPlayer->IsOnMount())
                requestedState = nsFlashCrosshair::QCSNone();
            else
                requestedState = nsFlashCrosshair::QCSStandard();
            break;
        case kCrosshairMode5:
            if (currentCrosshairMode)
                requestedState = nsFlashCrosshair::QCSNone();
            else
                requestedState = nsFlashCrosshair::QCSDot();
            break;
        case kCrosshairMode6:
            requestedState = nsFlashCrosshair::QCSNone();
            break;
        case kCrosshairModeCommand:
            requestedState = nsFlashCrosshair::QCSCommand();
            break;
        case kCrosshairModeActivate:
            requestedState = nsFlashCrosshair::QCSActivate();
            break;
        }
    }

    if (CurrentReticleState.data != requestedState.data)
    {
        CurrentReticleState = requestedState;
        const char* currentState = CurrentReticleState.QString();
        if ((DAT_145a60ce8 & 1) == 0)
        {
            DAT_145a60ce8 |= 1;
            new (&requestedStateStr_f) BSFixedStringCS("requestedState");
            atexit(&QCSrequestedState_2_destroy_requestedStateStr);
        }
        CrosshairBase_mc.movie.SetMemberString(requestedStateStr_f.QString(), currentState);
    }
}
}   // namespace f4m_140a23e40

// @f4 0x140a24320
// nsFlashCrosshair::QCSrequestedState   hudcrosshair.cpp:40
namespace f4m_140a24330 {
extern int DAT_145a60ce8;
extern unsigned char requestedStateStr_f[];
void BSFixedStringCS_ctor_2(void*, const char*);
void atexit_f(void (*)());
void QCSrequestedState_2_destroy_requestedStateStr_2();

void* nsFlashCrosshair_QCSrequestedState()
{
    if ((DAT_145a60ce8 & 1) == 0)
    {
        DAT_145a60ce8 = DAT_145a60ce8 | 1;
        BSFixedStringCS_ctor_2(requestedStateStr_f, "requestedState");
        atexit_f(QCSrequestedState_2_destroy_requestedStateStr_2);
    }
    return requestedStateStr_f;
}
}   // namespace f4m_140a24330

// @f4 0x140a24380
// nsFlashCrosshair::QCSNone   hudcrosshair.cpp:41
namespace f4m_140a24390 {
extern int DAT_145a60cf8;
extern unsigned char NoneStr_f[];
void BSFixedStringCS_ctor_2(void*, const char*);
void atexit_f(void (*)());
void QCSNone_2_destroy_NoneStr();

void* nsFlashCrosshair_QCSNone()
{
    if ((DAT_145a60cf8 & 1) == 0)
    {
        DAT_145a60cf8 = DAT_145a60cf8 | 1;
        BSFixedStringCS_ctor_2(NoneStr_f, "None");
        atexit_f(QCSNone_2_destroy_NoneStr);
    }
    return NoneStr_f;
}
}   // namespace f4m_140a24390

// @f4 0x140a243e0
// nsFlashCrosshair::QCSStandard   hudcrosshair.cpp:42
namespace f4m_140a243f0 {
extern int DAT_145a60d08;
extern unsigned char StandardStr_f[];
void BSFixedStringCS_ctor_2(void*, const char*);
void atexit_f(void (*)());
void QCSStandard_2_destroy_StandardStr();

void* nsFlashCrosshair_QCSStandard()
{
    if ((DAT_145a60d08 & 1) == 0)
    {
        DAT_145a60d08 = DAT_145a60d08 | 1;
        BSFixedStringCS_ctor_2(StandardStr_f, "Standard");
        atexit_f(QCSStandard_2_destroy_StandardStr);
    }
    return StandardStr_f;
}
}   // namespace f4m_140a243f0

// @f4 0x140a24440
// nsFlashCrosshair::QCSActivate   hudcrosshair.cpp:43
namespace f4m_140a24450 {
extern int DAT_145a60d18;
extern unsigned char ActivateStr_f[];
void BSFixedStringCS_ctor_2(void*, const char*);
void atexit_f(void (*)());
void QCSActivate_2_destroy_ActivateStr();

void* nsFlashCrosshair_QCSActivate()
{
    if ((DAT_145a60d18 & 1) == 0)
    {
        DAT_145a60d18 = DAT_145a60d18 | 1;
        BSFixedStringCS_ctor_2(ActivateStr_f, "Activate");
        atexit_f(QCSActivate_2_destroy_ActivateStr);
    }
    return ActivateStr_f;
}
}   // namespace f4m_140a24450

// @f4 0x140a244a0
// nsFlashCrosshair::QCSCommand   hudcrosshair.cpp:44
namespace f4m_140a244b0 {
extern int DAT_145a60d28;
extern unsigned char CommandStr_f[];
void BSFixedStringCS_ctor_2(void*, const char*);
void atexit_f(void (*)());
void QCSCommand_2_destroy_CommandStr();

void* nsFlashCrosshair_QCSCommand()
{
    if ((DAT_145a60d28 & 1) == 0)
    {
        DAT_145a60d28 = DAT_145a60d28 | 1;
        BSFixedStringCS_ctor_2(CommandStr_f, "Command");
        atexit_f(QCSCommand_2_destroy_CommandStr);
    }
    return CommandStr_f;
}
}   // namespace f4m_140a244b0

// @f4 0x140a24500
// nsFlashCrosshair::QCSDot   hudcrosshair.cpp:45
namespace f4m_140a24510 {
extern int DAT_145a60d38;
extern unsigned char DotStr_f[];
void BSFixedStringCS_ctor_2(void*, const char*);
void atexit_f(void (*)());
void QCSDot_2_destroy_DotStr();

void* nsFlashCrosshair_QCSDot()
{
    if ((DAT_145a60d38 & 1) == 0)
    {
        DAT_145a60d38 = DAT_145a60d38 | 1;
        BSFixedStringCS_ctor_2(DotStr_f, "Dot");
        atexit_f(QCSDot_2_destroy_DotStr);
    }
    return DotStr_f;
}
}   // namespace f4m_140a24510

// @f4 0x140a24570
// <lambda_bc6ba47515d919703e810ac3fabccc5b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a24580 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void BSResource_Streamer_RescheduleEntry_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_bc6ba475_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a24580

// @f4 0x140a245f0
// <lambda_28bd3819a34c743a7dda35801bd24f38>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a24600 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void BSResource_Streamer_RescheduleEntry_3(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_28bd3819_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a24600

// @f4 0x140a24680
// <lambda_9e33373014e3de66afb2ce965e476f13>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a24690 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_9e333730_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140a24690

// @f4 0x140a246d0
// <lambda_9e33373014e3de66afb2ce965e476f13>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a246e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_9e333730(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140a246e0

// @f4 0x140a24750
// <lambda_2e04eea07da100eec8d91596276bc6b1>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a24760 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_2e04eea0_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a24760

// @f4 0x140a24770
// <lambda_2e04eea07da100eec8d91596276bc6b1>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a24780 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_2e04eea0(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a24780

// @f4 0x140a25920
// HUDCrosshair::FXCrosshairBase::FXCrosshairTicks::~FXCrosshairTicks
namespace f4m_140a25930 {
// src: reasoned name. The object being torn down, seen as the members its destructor visits.
struct MemberChain_140a25930 {
    char unk0[0xb0];  // 0
    char partb0[8];    // b0
    char unkb8[0xa8];  // b8
    char part160[8];    // 160
    char unk168[0xa8];  // 168
    char part210[8];    // 210
    char unk218[0xa8];  // 218
    char part2c0[8];    // 2c0
};

void BSGFxShaderFXTarget_dtor(void* part);  // destroys one member
void BSGFxShaderFXTarget_dtor(MemberChain_140a25930* object);  // the rest of the teardown (base part)

// src: reasoned name (a destructor body, written out as a free function). Destroys the members in reverse order
// of declaration, then runs the base part's teardown.
void FXCrosshairBase_FXCrosshairTicks_dtor(MemberChain_140a25930* object)
{
    BSGFxShaderFXTarget_dtor(object->part2c0);
    BSGFxShaderFXTarget_dtor(object->part210);
    BSGFxShaderFXTarget_dtor(object->part160);
    BSGFxShaderFXTarget_dtor(object->partb0);
    BSGFxShaderFXTarget_dtor(object);
}
}   // namespace f4m_140a25930

// @f4 0x140a25cb0
// HUDCrosshair::FXCrosshairBase::`scalar deleting destructor'
namespace f4m_140a25cc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void HUDCrosshair_FXCrosshairBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDCrosshair_FXCrosshairBase_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HUDCrosshair_FXCrosshairBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140a25cc0

// @f4 0x140a25d10
// HUDCrosshair::FXCrosshairBase::FXCrosshairTicks::`scalar deleting destructor'
namespace f4m_140a25d20 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Memberb0
{
	char data[0xb0];
};

struct Member160
{
	char data[0xb0];
};

struct Member210
{
	char data[0xb0];
};

struct Member2c0
{
	char data[0x8];
};

struct Object
{
	char pad00[0xb0];
	Memberb0 kb0;
	Member160 k160;
	Member210 k210;
	Member2c0 k2c0;
};
void BSGFxShaderFXTarget_dtor(void* apThis);

Object* FXCrosshairBase_FXCrosshairTicks_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	BSGFxShaderFXTarget_dtor(&apThis->k2c0);
	BSGFxShaderFXTarget_dtor(&apThis->k210);
	BSGFxShaderFXTarget_dtor(&apThis->k160);
	BSGFxShaderFXTarget_dtor(&apThis->kb0);
	BSGFxShaderFXTarget_dtor(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140a25d20

// @f4 0x140a25da0
// HUDCrosshair::`scalar deleting destructor'
namespace f4m_140a25db0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void HUDCrosshair_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDCrosshair_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HUDCrosshair_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140a25db0

// @f4 0x140a25fa0
// BSTValueEventSink<HUDRolloverIsCrime>::CopyEventData   bstvalueevent.h:238
namespace f4m_140a25fb0 {
// BSSpinLock::Lock  // src: PDB 1.10.155
extern void BSSpinLock_Lock(BSSpinLock* apLock, const char* apId);

struct BSTOptionalBool {
    char value;
    bool hasValue;
};

struct BSTEventValueData {
    BSTOptionalBool OptionalValue;
    bool EventReceived;
};

// BSTValueEventSink_140a25fb0<PlayerWeaponReloadEvent>  // src: PDB 1.10.155
struct BSTValueEventSink_140a25fb0 {
    void* vftable;
    BSTEventValueData EventDataStruct;
    BSSpinLock DataLock;

    BSTEventValueData* CopyEventData(BSTEventValueData* result, int eActionFlag);
};

BSTEventValueData* BSTValueEventSink_140a25fb0::CopyEventData(BSTEventValueData* result, int eActionFlag)
{
    BSSpinLock* p_DataLock = &DataLock;
    BSSpinLock_Lock(p_DataLock, nullptr);
    result->OptionalValue.hasValue = false;
    if (EventDataStruct.OptionalValue.hasValue)
    {
        result->OptionalValue.value = EventDataStruct.OptionalValue.value;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        result->OptionalValue.hasValue = true;
    }
    result->EventReceived = EventDataStruct.EventReceived;
    if (0 != (eActionFlag & 1))
        EventDataStruct.EventReceived = false;
    if (0 != (eActionFlag & 2) && EventDataStruct.OptionalValue.hasValue)
        EventDataStruct.OptionalValue.hasValue = false;
    if (p_DataLock != nullptr)
    {
        long lockCount = (long)p_DataLock->lockCount;
        long last = lockCount - 1;
        if (last == 0)
        {
            p_DataLock->owningThread = (unsigned)last;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&p_DataLock->lockCount, last, lockCount);
        }
        else
        {
            _InterlockedDecrement((long*)&p_DataLock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_140a25fb0

// @f4 0x142a79610
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a79620 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a79620

// @f4 0x142a79640
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a79650 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a79650

// @f4 0x142a79650
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a79660 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a79660()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a79660

// @f4 0x142a796a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a796b0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a796b0

// @f4 0x142a796b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a796c0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a796c0

// @f4 0x142a796c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a796d0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_3;

void init_MaxKeyValue_3()
{
    atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a796d0

// @f4 0x142a79710
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a79720 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a79720

// @f4 0x142a79720
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a79730 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a79730

// @f4 0x142a797b0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a797c0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a797c0

// @f4 0x142a797d0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a797e0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a797e0

// @f4 0x142a797f0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a79800 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a79800

// @f4 0x142a79810
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a79820 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a60cd4;
extern float DAT_145a60cd8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a60cd4 = fBS2HkScaleSC_f;
	DAT_145a60cd8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a79820

// @f4 0x142a79840
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a79850 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a60cc4;
extern float DAT_145a60cc8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a60cc4 = fHk2BSScaleSC;
	DAT_145a60cc8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a79850

// @f4 0x142bc8660
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc8670 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bc8670() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bc8670

// @f4 0x142bc86c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc86d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc86d0

// @f4 0x142bc86d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc86e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bc86e0

// @f4 0x142bc86e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc86f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bc86f0

// @f4 0x142bc86f0
// `nsFlashCrosshair::QCSActivate'::`2'::`dynamic atexit destructor for 'ActivateStr''
namespace f4m_142bc8700 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActivateStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSActivate_2_destroy_ActivateStr() { BSFixedStringCS_dtor(&ActivateStr_f); }
}   // namespace f4m_142bc8700

// @f4 0x142bc8700
// `nsFlashCrosshair::QCSCommand'::`2'::`dynamic atexit destructor for 'CommandStr''
namespace f4m_142bc8710 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CommandStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSCommand_2_destroy_CommandStr() { BSFixedStringCS_dtor(&CommandStr_f); }
}   // namespace f4m_142bc8710

// @f4 0x142bc8710
// `nsFlashCrosshair::QCSDot'::`2'::`dynamic atexit destructor for 'DotStr''
namespace f4m_142bc8720 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DotStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSDot_2_destroy_DotStr() { BSFixedStringCS_dtor(&DotStr_f); }
}   // namespace f4m_142bc8720

// @f4 0x142bc8720
// `nsFlashCrosshair::QCSNone'::`2'::`dynamic atexit destructor for 'NoneStr''
namespace f4m_142bc8730 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char NoneStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSNone_2_destroy_NoneStr() { BSFixedStringCS_dtor(&NoneStr_f); }
}   // namespace f4m_142bc8730

// @f4 0x142bc8730
// `nsFlashCrosshair::QCSStandard'::`2'::`dynamic atexit destructor for 'StandardStr''
namespace f4m_142bc8740 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StandardStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSStandard_2_destroy_StandardStr() { BSFixedStringCS_dtor(&StandardStr_f); }
}   // namespace f4m_142bc8740

// @f4 0x142bc8780
// `nsFlashCrosshair::QCSrequestedState'::`2'::`dynamic atexit destructor for 'requestedStateStr''
namespace f4m_142bc8790 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char requestedStateStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSrequestedState_2_destroy_requestedStateStr_2() { BSFixedStringCS_dtor(&requestedStateStr_f); }
}   // namespace f4m_142bc8790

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

// @f4 0x140a247a0
// BSTArray<BSGFxShaderFXTarget *,BSTArrayHeapAllocator>::Add<HUDCrosshair::FXCrosshairBase *>   bstarray.inl:629
namespace f4m_140a247b0 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140a247b0

// @f4 0x140a24800
// BSTArray<BSGFxShaderFXTarget *,BSTArrayHeapAllocator>::Add<HUDCrosshair::FXCrosshairBase::FXCrosshairTicks *>   bstarray.inl:629
namespace f4m_140a24810 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray_140a24810 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_2(PointerArray_140a24810* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140a24810

// @f4 0x140a24940
// Find<BSTEventSink<HUDRolloverIsCrime> *,ArrayEqualFunctor<BSTEventSink<HUDRolloverIsCrime> *,BSTEventSink<HUDRolloverIsCrime> *>,BSTArrayHeapAllocator,BSTEventSink<HUDRolloverIsCrime> *>   bstarrayalg.h:197
namespace f4m_140a24950 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_f(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a24950

// @f4 0x140a24990
// Find<BSTEventSink<HUDRolloverIsCrime> *,BSTArrayHeapAllocator,BSTEventSink<HUDRolloverIsCrime> *>   bstarrayalg.h:220
namespace f4m_140a249a0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_2(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a249a0

// @f4 0x140a249e0
// Find<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime> > *,BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime> > *>,BS   bstarrayalg.h:197
namespace f4m_140a249f0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_3(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a249f0

// @f4 0x140a24a30
// Find<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime> > *>   bstarrayalg.h:220
namespace f4m_140a24a40 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_4(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a24a40

// @f4 0x140a24a80
// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDRolloverIsCrime>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a24a90 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60d50;   // the static object
extern LazyResult* DAT_145a60d40;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM(LazyArgument* argument)
{
    if (!DAT_145a60d40) {
        DAT_145a60d40 = BSTGlobalEvent_EventSource_ctor(&DAT_145a60d50, argument);
    }
}
}   // namespace f4m_140a24a90

// @f4 0x140a24ab0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime> >,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a24ac0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_2(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60dc0;   // the static object
extern LazyResult* DAT_145a60d48;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_2(LazyArgument* argument)
{
    if (!DAT_145a60d48) {
        DAT_145a60d48 = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a60dc0, argument);
    }
}
}   // namespace f4m_140a24ac0

// @f4 0x140a24ae0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDRolloverIsCrime>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDRolloverIsCrime> > > >::InitSDM<BSTGlobalEvent::KillSDMEve   bstsingleton.h:111
namespace f4m_140a24af0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60d50;   // the static object
extern LazyResult* DAT_145a60d40;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM(LazyArgument* argument)
{
    if (!DAT_145a60d40) {
        DAT_145a60d40 = BSTGlobalEvent_EventSource_ctor(&DAT_145a60d50, argument);
    }
}
}   // namespace f4m_140a24af0

// @f4 0x140a24b10
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrim   bstsingleton.h:111
namespace f4m_140a24b20 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_2(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60dc0;   // the static object
extern LazyResult* DAT_145a60d48;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_2(LazyArgument* argument)
{
    if (!DAT_145a60d48) {
        DAT_145a60d48 = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a60dc0, argument);
    }
}
}   // namespace f4m_140a24b20

// @f4 0x140a24b40
// IsInArray<BSTEventSink<HUDRolloverIsCrime> *,ArrayEqualFunctor<BSTEventSink<HUDRolloverIsCrime> *,BSTEventSink<HUDRolloverIsCrime> *>,BSTArrayHeapAllocator,BSTEventSink<HUDRolloverIsCrime> *>   bstarrayalg.h:305
namespace f4m_140a24b50 {
struct EventSink;

struct EventSinkArray
{
    EventSink** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    bool IsInArray_f(EventSink* const& sink) const;
};

bool EventSinkArray::IsInArray_f(EventSink* const& sink) const
{
    const uint32_t size = count;
    int32_t found = -1;
    uint32_t index = 0;
    if (size)
    {
        size_t byteOffset = 0;
        do
        {
            if (found != -1)
            {
                break;
            }
            if (*reinterpret_cast<EventSink* const*>(
                    reinterpret_cast<const char*>(entries) + byteOffset) == sink)
            {
                found = index;
            }
            ++index;
            byteOffset += sizeof(EventSink*);
        } while (index < size);
    }
    return found != -1;
}
}   // namespace f4m_140a24b50

// @f4 0x140a24ba0
// IsInArray<BSTEventSink<HUDRolloverIsCrime> *,BSTArrayHeapAllocator,BSTEventSink<HUDRolloverIsCrime> *>   bstarrayalg.h:310
namespace f4m_140a24bb0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_2(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a24bb0

// @f4 0x140a24c00
// IsInArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime> > *,BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime> >    bstarrayalg.h:305
namespace f4m_140a24c10 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_3(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a24c10

// @f4 0x140a24c60
// IsInArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime> > *>   bstarrayalg.h:310
namespace f4m_140a24c70 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_4(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a24c70

// @f4 0x140a24cc0
// BSTGlobalEvent::Notify<BSTValueRequestEvent<HUDRolloverIsCrime> >   bstglobalevent.h:86
namespace f4m_140a24cd0 {
struct Manager140a24cd0 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a24cd0 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a24cd0* DAT_145a60d48;
extern Source140a24cd0* DAT_1458cec18;
extern char DAT_145a60dc0[];
Manager140a24cd0* BSTGlobalEvent_EventSource_ctor_2(void* storage, void* source);
void BSTEventSource_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify(void* item)
{
    Manager140a24cd0* manager = DAT_145a60d48;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_2(DAT_145a60dc0, DAT_1458cec18->data);
        DAT_145a60d48 = manager;
    }
    BSTEventSource_Notify(manager->items, item);
}
}   // namespace f4m_140a24cd0

// @f4 0x140a24d10
// BSTGlobalEvent::RegisterSink<HUDRolloverIsCrime>   bstglobalevent.h:58
namespace f4m_140a24d20 {
struct Manager140a24d20 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a24d20 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a24d20* DAT_145a60d40;
extern Source140a24d20* DAT_1458cec18;
extern char DAT_145a60d50[];
Manager140a24d20* BSTGlobalEvent_EventSource_ctor(void* storage, void* source);
void BSTEventSource_RegisterSink(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_RegisterSink(void* item)
{
    Manager140a24d20* manager = DAT_145a60d40;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor(DAT_145a60d50, DAT_1458cec18->data);
        DAT_145a60d40 = manager;
    }
    BSTEventSource_RegisterSink(manager->items, item);
}
}   // namespace f4m_140a24d20

// @f4 0x140a24d80
// BSTArray<BSTEventSink<HUDRolloverIsCrime> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<HUDRolloverIsCrime> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a24d90 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a24d90

// @f4 0x140a24da0
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime> > *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime> > *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a24db0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a24db0

// @f4 0x140a24df0
// BSTEventSource<HUDRolloverIsCrime>::BSTEventSource<HUDRolloverIsCrime>   bstevent.h:126
namespace f4m_140a24e00 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140a24e00 {
public:
    BSTEventSource_140a24e00();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
BSTEventSource_140a24e00::BSTEventSource_140a24e00() : notifying(false)
{
}
}   // namespace f4m_140a24e00

// @f4 0x140a24e60
// BSTEventSource<BSTValueRequestEvent<HUDRolloverIsCrime> >::BSTEventSource<BSTValueRequestEvent<HUDRolloverIsCrime> >   bstevent.h:126
namespace f4m_140a24e70 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140a24e70 {
public:
    BSTEventSource_140a24e70();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
BSTEventSource_140a24e70::BSTEventSource_140a24e70() : notifying(false)
{
}
}   // namespace f4m_140a24e70

// @f4 0x140a24fb0
// BSTValueEventSink<HUDRolloverIsCrime>::BSTValueEventSink<HUDRolloverIsCrime>   bstvalueevent.h:192
namespace f4m_140a24fc0 {
// vtable of BSTValueEventSink<HUDRolloverIsCrime> (src: RTTI)
extern const void* const DAT_142d150e0[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot140a24fc0 {
    const void* const* vtable;
    SinkVtableSlot140a24fc0() : vtable(DAT_142d150e0) {}
};

// A false-initialised flag byte.  src: reasoned
struct SinkFlag140a24fc0 {
    bool value;
    SinkFlag140a24fc0() : value(false) {}
};

// Spin lock of the sink: two words zeroed by its constructor.  src: shared BSSpinLock layout
struct SinkLock140a24fc0 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SinkLock140a24fc0() : owningThread(0), lockCount(0) {}
};

// BSTValueEventSink<HUDRolloverIsCrime>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_HUDRolloverIsCrime {
public: // members
    BSTValueEventSink_HUDRolloverIsCrime();

    SinkVtableSlot140a24fc0 vtable;
    uint8_t value[1];
    SinkFlag140a24fc0 hasValue;
    SinkFlag140a24fc0 pending;
    uint8_t pad0b[1];
    SinkLock140a24fc0 lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* DAT_145a60d40;
extern char* DAT_145a60d48;
extern uint8_t DAT_145a60d50[];
extern uint8_t DAT_145a60dc0[];
extern char* DAT_1458cec18;
char* BSTGlobalEvent_EventSource_ctor(void* storage, void* heap);
char* BSTGlobalEvent_EventSource_ctor_2(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void BSTEventSource_RegisterSink(void* source, BSTValueEventSink_HUDRolloverIsCrime* sink);
void BSTEventSource_Notify(void* source, BSTValueEventSink_HUDRolloverIsCrime** sink);

// src: RTTI: constructor of BSTValueEventSink<HUDRolloverIsCrime> (registers with the value event source)
BSTValueEventSink_HUDRolloverIsCrime::BSTValueEventSink_HUDRolloverIsCrime()
{
    char* source = DAT_145a60d40;
    if (!source) {
        source = BSTGlobalEvent_EventSource_ctor(DAT_145a60d50, DAT_1458cec18 + 0x10);
        DAT_145a60d40 = source;
    }
    BSTEventSource_RegisterSink(source + 0x10, this);
    BSTValueEventSink_HUDRolloverIsCrime* self = this;
    char* requests = DAT_145a60d48;
    if (!requests) {
        requests = BSTGlobalEvent_EventSource_ctor_2(DAT_145a60dc0, DAT_1458cec18 + 0x10);
        DAT_145a60d48 = requests;
    }
    BSTEventSource_Notify(requests + 0x10, &self);
}
}   // namespace f4m_140a24fc0

// @f4 0x140a255a0
// BSTArray<BSTEventSink<HUDRolloverIsCrime> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<HUDRolloverIsCrime> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a255b0 {
struct BSTEventSinkHUDRolloverIsCrime;  // BSTEventSink<HUDRolloverIsCrime>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HUDRolloverIsCrime>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDRolloverIsCrimePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHUDRolloverIsCrimePtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a255b0

// @f4 0x140a255e0
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime> > *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime> > *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a255f0 {
struct BSTEventSinkBSTValueRequestEventHUDRolloverIsCrime;  // BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDRolloverIsCrimePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventHUDRolloverIsCrimePtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a255f0

// @f4 0x140a25650
// BSTEventSource<HUDRolloverIsCrime>::~BSTEventSource<HUDRolloverIsCrime>
namespace f4m_140a25660 {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a25660

// @f4 0x140a256f0
// BSTEventSource<BSTValueRequestEvent<HUDRolloverIsCrime> >::~BSTEventSource<BSTValueRequestEvent<HUDRolloverIsCrime> >
namespace f4m_140a25700 {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_dtor_2();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_dtor_2()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a25700

// @f4 0x140a257f0
// BSTValueEventSink<HUDRolloverIsCrime>::~BSTValueEventSink<HUDRolloverIsCrime>   bstvalueevent.h:201
namespace f4m_140a25800 {
// BSTValueEventSink<HUDRolloverIsCrime>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_HUDRolloverIsCrime {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<HUDRolloverIsCrime> and of its base BSTEventSink<HUDRolloverIsCrime> (src: RTTI)
extern const void* const DAT_142d150e0[];
extern const void* const DAT_142d150c8[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a60d40;
// BSTEventSource<HUDRolloverIsCrime>::UnregisterSink
void BSTEventSource_UnregisterSink(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<HUDRolloverIsCrime> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_HUDRolloverIsCrime(BSTValueEventSink_HUDRolloverIsCrime* sink)
{
    sink->vtable = DAT_142d150e0;
    if (DAT_145a60d40) {
        BSTEventSource_UnregisterSink(DAT_145a60d40 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d150c8;
}
}   // namespace f4m_140a25800

// @f4 0x140a25840
// BSTGlobalEvent::EventSource<HUDRolloverIsCrime>::~EventSource<HUDRolloverIsCrime>
namespace f4m_140a25850 {
// The dispatch-table pointer of the KillSDMEvent event sink.
extern void* DAT_142c4b900;
// The global handler pointer cleared during construction.
extern void* DAT_145a60d40;

// The member initializer; lives in another unit.
void BSTEventSource_dtor(void* member);

// An event sink with a dispatch-table slot, a base pointer, and a member object.
struct TheType {
    void* field00;           // +0x00 (the dispatch-table pointer slot)
    void* field08;           // +0x08
    void* field10;           // +0x10

    void BSTGlobalEvent_EventSource_dtor();
};

// Constructs the event sink: initializes the member at +0x10, sets the dispatch table,
// and clears the global handler pointer. Returns the sink.
void TheType::BSTGlobalEvent_EventSource_dtor() {
    BSTEventSource_dtor(&field10);
    field00 = &DAT_142c4b900;
    DAT_145a60d40 = 0;
}
}   // namespace f4m_140a25850

// @f4 0x140a25870
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime> >::~EventSource<BSTValueRequestEvent<HUDRolloverIsCrime> >
namespace f4m_140a25880 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a60d48;

struct EventSource140a25880 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor_2();
};
// BSTEventSource destructor.
void BSTEventSource_dtor_2(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a25880::BSTGlobalEvent_EventSource_dtor_2()
{
    BSTEventSource_dtor_2(source);
    vftable = DAT_142c4b900;
    DAT_145a60d48 = NULL;
}
}   // namespace f4m_140a25880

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

// @f4 0x140a25af0
// BSTEventSink<HUDRolloverIsCrime>::`scalar deleting destructor'
namespace f4m_140a25b00 {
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

struct HUDRolloverIsCrime;

template <class Event>
class BSTEventSource;

// Receiver of events of one type.
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Sink for crime-rollover HUD events.
class CrimeRolloverSink : public BSTEventSink<HUDRolloverIsCrime>
{
public:
    virtual int ProcessEvent(const HUDRolloverIsCrime& event, BSTEventSource<HUDRolloverIsCrime>* source);

    CrimeRolloverSink* BSTEventSink_scalar_deleting_destructor(uint32_t flags);
};

// Deleting destructor: destroys the sink and frees it when asked to.
CrimeRolloverSink* CrimeRolloverSink::BSTEventSink_scalar_deleting_destructor(uint32_t flags)
{
    this->CrimeRolloverSink::~CrimeRolloverSink();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_140a25b00

// @f4 0x140a25b40
// BSTValueEventSink<HUDRolloverIsCrime>::`scalar deleting destructor'
namespace f4m_140a25b50 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (HUDRolloverIsCrime): the event; its value is one byte.
struct HUDRolloverIsCrime {
    uint8_t value;
};

extern BSTValueEventSourceSingleton<HUDRolloverIsCrime>* DAT_145a60d40;  // the event's value source

void BSTEventSource_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<HUDRolloverIsCrime>::~BSTValueEventSink()
{
    if (DAT_145a60d40) {
        BSTEventSource_UnregisterSink(DAT_145a60d40->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<HUDRolloverIsCrime>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<HUDRolloverIsCrime>* BSTValueEventSink_scalar_deleting_destructor(BSTValueEventSink<HUDRolloverIsCrime>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<HUDRolloverIsCrime>::~BSTValueEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace f4m_140a25b50

// @f4 0x140a25bd0
// BSTGlobalEvent::EventSource<HUDRolloverIsCrime>::`scalar deleting destructor'
namespace f4m_140a25be0 {
extern void* DAT_145a60d40;
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern char DAT_142c4b900;

void BSTEventSource_dtor(void* registration);
void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

struct EventSinkObject {
    void* vtable;
    uint64_t field_08;
    uint64_t registration;
};

// Deleting destructor: tears down the registration, clears the global
// instance pointer and frees the object when bit 0 of flags is set.
void* BSTGlobalEvent_EventSource_scalar_deleting_destructor(EventSinkObject* object, uint32_t flags)
{
    BSTEventSource_dtor(&object->registration);
    object->vtable = &DAT_142c4b900;
    DAT_145a60d40 = 0;
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140a25be0

// @f4 0x140a25c40
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime> >::`scalar deleting destructor'
namespace f4m_140a25c50 {
extern void* DAT_145a60d48;
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern char DAT_142c4b900;

void BSTEventSource_dtor_2(void* registration);
void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

struct EventSinkObject {
    void* vtable;
    uint64_t field_08;
    uint64_t registration;
};

// Deleting destructor: tears down the registration, clears the global
// instance pointer and frees the object when bit 0 of flags is set.
void* BSTGlobalEvent_EventSource_scalar_deleting_destructor_2(EventSinkObject* object, uint32_t flags)
{
    BSTEventSource_dtor_2(&object->registration);
    object->vtable = &DAT_142c4b900;
    DAT_145a60d48 = 0;
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140a25c50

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

// @f4 0x140a25e00
// BSTArray<BSTEventSink<HUDRolloverIsCrime> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a25e10 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_3(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a25e10

// @f4 0x140a25e60
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime> > *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a25e70 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_4(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a25e70

// @f4 0x140a25ec0
// BSTArray<BSTEventSink<HUDRolloverIsCrime> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a25ed0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a25ed0

// @f4 0x140a25f00
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime> > *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a25f10 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_2(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a25f10

// @f4 0x140a25f40
// BSTArray<BSTEventSink<HUDRolloverIsCrime> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a25f50 {
struct BSTEventSinkHUDRolloverIsCrime;  // BSTEventSink<HUDRolloverIsCrime>

// BSTArray<BSTEventSink<HUDRolloverIsCrime>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDRolloverIsCrimePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDRolloverIsCrimePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a25f50

// @f4 0x140a25f70
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime> > *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a25f80 {
struct BSTEventSinkBSTValueRequestEventHUDRolloverIsCrime;  // BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDRolloverIsCrimePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventHUDRolloverIsCrimePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a25f80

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

// @f4 0x140a26040
// BSTValueEventSink<PlayerCrosshairModeEvent>::CopyEventData   bstvalueevent.h:218
namespace f4m_140a26050 {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    BSTOptional(const BSTOptional& other) : hasValue(false)
    {
        if (other.hasValue) {
            new (&value) T(other.value);
            hasValue = true;
        }
    }

    T value;
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class PlayerCrosshairModeEvent;

// The value type an event carries.  src: reasoned (4 bytes, from the copy)
template <class Event>
struct BSTValueEventValue;
template <>
struct BSTValueEventValue<PlayerCrosshairModeEvent> {
    typedef uint32_t Type;
};

// Receives a value event and keeps the latest value.  src: RTTI
template <class Event>
class BSTValueEventSink {
public:
    // The latest value and whether an event came in since it was last read.  src: modding community (Buffout 4 PDB)
    struct BSTEventValueData {
        BSTOptional<typename BSTValueEventValue<Event>::Type> optionalValue;
        bool eventReceived;
    };

    virtual ~BSTValueEventSink();

    BSTEventValueData CopyEventData();

    BSTEventValueData eventData;
    BSSpinLock dataLock;
};

// A copy of the event data, taken under the lock.  src: modding community (Buffout 4 PDB)
template <>
BSTValueEventSink<PlayerCrosshairModeEvent>::BSTEventValueData BSTValueEventSink<PlayerCrosshairModeEvent>::CopyEventData()
{
    BSAutoLock locker(dataLock);
    return eventData;
}
}   // namespace f4m_140a26050

// @f4 0x140a26110
// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDRolloverIsCrime>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a26120 {
// BSTGlobalEvent::EventSource<HUDRolloverIsCrime>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDRolloverIsCrime {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDRolloverIsCrime();
};

extern BSTGlobalEvent_EventSourceHUDRolloverIsCrime* g_145a60d40;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDRolloverIsCrime>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceHUDRolloverIsCrimeSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDRolloverIsCrimeSingleton::KillSDM()
{
    if (g_145a60d40) {
        g_145a60d40->~BSTGlobalEvent_EventSourceHUDRolloverIsCrime();
        g_145a60d40 = nullptr;
    }
}
}   // namespace f4m_140a26120

// @f4 0x140a26140
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime> >,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a26150 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverIsCrime {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverIsCrime();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverIsCrime* g_145a60d48;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverIsCrimeSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverIsCrimeSingleton::KillSDM()
{
    if (g_145a60d48) {
        g_145a60d48->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverIsCrime();
        g_145a60d48 = nullptr;
    }
}
}   // namespace f4m_140a26150

// @f4 0x140a26170
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDRolloverIsCrime>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDRolloverIsCrime> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140a26180 {
// BSTGlobalEvent::EventSource<HUDRolloverIsCrime>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDRolloverIsCrime {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDRolloverIsCrime();
};

extern BSTGlobalEvent_EventSourceHUDRolloverIsCrime* g_145a60d40;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDRolloverIsCrime>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDRolloverIsCrime>>>>
struct BSTGlobalEvent_EventSourceHUDRolloverIsCrimeSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDRolloverIsCrimeSDMBase::KillSDM()
{
    if (g_145a60d40) {
        g_145a60d40->~BSTGlobalEvent_EventSourceHUDRolloverIsCrime();
        g_145a60d40 = nullptr;
    }
}
}   // namespace f4m_140a26180

// @f4 0x140a261a0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrim   bstsingleton.h:128
namespace f4m_140a261b0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverIsCrime {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverIsCrime();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverIsCrime* g_145a60d48;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverIsCrimeSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverIsCrimeSDMBase::KillSDM()
{
    if (g_145a60d48) {
        g_145a60d48->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverIsCrime();
        g_145a60d48 = nullptr;
    }
}
}   // namespace f4m_140a261b0

// @f4 0x140a261d0
// BSTArray<BSTEventSink<HUDRolloverIsCrime> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a261e0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_140a261e0

// @f4 0x140a26200
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime> > *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a26210 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems_2(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_140a26210

// @f4 0x140a26230
// BSTEventSource<BSTValueRequestEvent<HUDRolloverIsCrime> >::Notify   bstevent.h:207
namespace f4m_140a26240 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a26240Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140a26240Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140a26240;
class Unknown140a26240;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a26240 {
public:
    virtual ~UnknownSink140a26240();
    virtual int ProcessEvent(const UnknownEvent140a26240* event, Unknown140a26240* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a26240 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a26240*> sinks;
    BSTArray<UnknownSink140a26240*> pendingRegisters;
    BSTArray<UnknownSink140a26240*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140a26240* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a26240::BSTEventSource_Notify(const UnknownEvent140a26240* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140a26240

// @f4 0x140a26530
// BSTValueEventSink<HUDRolloverIsCrime>::OnEventReceived   bstvalueevent.h:294
namespace f4m_140a26540 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An optional event value: the value and whether there is one.
template <class Event>
struct OptionalEventValue {
    // Takes the other value, or becomes empty when the other is empty (an optional-style assignment).
    OptionalEventValue& operator=(const OptionalEventValue& other)
    {
        if (&other != this) {
            if (other.present) {
                if (present) {
                    value = other.value;
                } else {
                    value = other.value;
                    present = true;
                }
            } else if (present) {
                present = false;
            }
        }
        return *this;
    }

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: RTTI (HUDRolloverIsCrime): the event; its value is one byte.
struct HUDRolloverIsCrime {
    uint8_t value;
};

// src: reasoned name (BSTValueEventSink<HUDRolloverIsCrime>, called from its ProcessEvent at 0x140a265e0). Stores the value
// sent and marks it changed, under the sink's lock.
void BSTValueEventSink_OnEventReceived(ValueEventSinkFields<HUDRolloverIsCrime>* sink, const OptionalEventValue<HUDRolloverIsCrime>* value)
{
    BSAutoSpinLock locker(&sink->lock);
    sink->value = *value;
    sink->changed = true;
}
}   // namespace f4m_140a26540

// @f4 0x140a265d0
// BSTValueEventSink<HUDRolloverIsCrime>::ProcessEvent   bstvalueevent.h:210
namespace f4m_140a265e0 {
void BSTValueEventSink_OnEventReceived();

int BSTValueEventSink_ProcessEvent()
{
    BSTValueEventSink_OnEventReceived();
    return 0;
}
}   // namespace f4m_140a265e0

// @f4 0x140a265e0
// BSTGlobalEvent::EventSource<HUDRolloverIsCrime>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a265f0 {
// Object owned through a global pointer; slot 0 destroys it.
class OwnedObject
{
public:
    virtual void Destroy(bool freeMemory);
};

extern OwnedObject* DAT_145a60d40;

struct EventSourceData;

void BSTEventSource_UnregisterSink_2(EventSourceData* data, void* source);

// Global event source (BSTGlobalEvent::EventSource<HUDRolloverIsCrime>).  src: RTTI (vtable owner)
class GlobalEventSource
{
public:
    virtual void Slot00();
    virtual uint32_t BSTGlobalEvent_EventSource_ProcessEvent(void* unused, EventSourceData* data);
};

// Hands itself to the data handler, then destroys the global instance; always returns 0.
uint32_t GlobalEventSource::BSTGlobalEvent_EventSource_ProcessEvent(void* unused, EventSourceData* data)
{
    BSTEventSource_UnregisterSink_2(data, this);
    if (DAT_145a60d40) {
        DAT_145a60d40->Destroy(false);
        DAT_145a60d40 = 0;
    }
    return 0;
}
}   // namespace f4m_140a265f0

// @f4 0x140a26620
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime> >::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a26630 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
struct HUDRolloverIsCrime;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_2(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime > >* g_145a60d48;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime > >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_2(this);
    if (g_145a60d48) {
        g_145a60d48->~EventSource();
        g_145a60d48 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a26630

// @f4 0x140a26730
// BSTEventSource<HUDRolloverIsCrime>::RegisterSink   bstevent.h:131
namespace f4m_140a26740 {
// A list of pointers held in the engine's growable array.
struct EntryList
{
    BSTArrayHeapAllocator storage;   // 00
    BSTArrayBase base;               // 10
};

// Keeps pointers in three lists behind a spin lock: the active list, the
// alternate list used while the flag is set, and the list of pending entries.
struct EntryQueue
{
    BSSpinLock lock;         // 00
    EntryList current;       // 08
    EntryList alternate;     // 20
    EntryList pending;       // 38
    uint8_t useAlternate;    // 50
};

// Waits for the lock and takes it.
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount);

void BSTEventSource_RegisterSink(EntryQueue* queue, void* item)
{
    if (!item)
        return;

    BSSpinLock_Lock(&queue->lock, 0);
    if (queue->useAlternate > 0)
    {
        EntryList* list = &queue->alternate;
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < list->base.size && index == (uint32_t)-1; ++i)
        {
            if (static_cast<void* const*>(list->storage.data)[i] == item)
                index = i;
        }
        if (index == (uint32_t)-1)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&list->storage);
            index = list->base.AddUninitialized(allocator, list->storage.capacity, sizeof(void*));
            if (index != (uint32_t)-1)
            {
                void** slot = static_cast<void**>(list->storage.data) + index;
                if (slot)
                    *slot = item;
            }
        }
    }
    else
    {
        EntryList* list = &queue->current;
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < list->base.size && index == (uint32_t)-1; ++i)
        {
            if (static_cast<void* const*>(list->storage.data)[i] == item)
                index = i;
        }
        if (index == (uint32_t)-1)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&list->storage);
            index = list->base.AddUninitialized(allocator, list->storage.capacity, sizeof(void*));
            if (index != (uint32_t)-1)
            {
                void** slot = static_cast<void**>(list->storage.data) + index;
                if (slot)
                    *slot = item;
            }
        }
    }

    EntryList& pending = queue->pending;
    uint32_t pendingCount = pending.base.size;
    uint32_t pendingIndex = (uint32_t)-1;
    for (uint32_t i = 0; i < pendingCount && pendingIndex == (uint32_t)-1; ++i)
    {
        if (static_cast<void* const*>(pending.storage.data)[i] == item)
            pendingIndex = i;
    }
    if (pendingIndex != (uint32_t)-1)
    {
        uint32_t tail = pending.base.size - pendingIndex - 1;
        uint32_t count = tail < 1 ? tail : 1;
        pending.base.MoveItems(pending.storage.data, pendingIndex,
            pending.base.size - count, count, sizeof(void*));
        --pending.base.size;
    }

    uint32_t lockCount = queue->lock.lockCount;
    if (lockCount - 1 == 0)
    {
        queue->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&queue->lock.lockCount, 0, lockCount);
    }
    else
    {
        _InterlockedDecrement((long*)&queue->lock.lockCount);
    }
}
}   // namespace f4m_140a26740

// @f4 0x140a268e0
// BSTArray<BSTEventSink<HUDRolloverIsCrime> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a268f0 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a268f0

// @f4 0x140a26940
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime> > *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a26950 {
void BSTArray_RemoveFast_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a26950

// @f4 0x140a269a0
// BSTEventSource<HUDRolloverIsCrime>::UnregisterSink   bstevent.h:166
namespace f4m_140a269b0 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void BSTEventSource_UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a269b0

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

// @f4 0x142a796d0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a796e0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a796e0

// @f4 0x142a796f0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a79700 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a79700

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

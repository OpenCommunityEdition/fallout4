#include "f4_common.h"
#include "Actor.h"
#include "BSSpinLock.h"
#include <cstdint>
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "Setting.h"

// @f4 0x140c20a10
// PipboyManager::RefreshPipboyRenderSurface   pipboymanager.cpp:1182
namespace f4m_140c20a20 {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* QString() const;

private:
    const char* data;
};

class NiAVObject;
class TESObjectREFR {
public:
    NiAVObject* Get3D() const { return vtable->get3D(this); }

private:
    struct VTable {
        void* precedingMethods[0x460 / sizeof(void*)];
        NiAVObject* (*get3D)(const TESObjectREFR*);
    };
    const VTable* vtable;
    unsigned char referenceState[0x108];
};

class MagicTarget {
public:
    bool IsInvisible() const { return (ucFlags >> 1) & 1; }

private:
    unsigned char dispelState[0x10];
    unsigned char ucFlags;
};

class PlayerCharacter : public TESObjectREFR, public MagicTarget {};
extern PlayerCharacter* pPlayer;

struct UpdatePipboyGeometry {
    bool& invisible;
    bool& hasStealthScreen;
};

extern "C" int BSVisit_TraverseScenegraphGeometries(NiAVObject* object, const UpdatePipboyGeometry& update);
extern const BSFixedString standardScreenGeomName;
extern const BSFixedString stealthScreenGeomName;
extern const BSFixedString strPipboyIMod;

namespace InterfaceStrings {
const BSFixedString& QPipboyMenu();
}

namespace Interface3D {
enum ScreenMode {
    kRenderOnGeometry = 1
};

class Renderer {
public:
    static Renderer* GetByName(const BSFixedString& name);
    void Offscreen_SetDisplayMode(ScreenMode mode, const char* surface, const char* mask);
};
}

class ImageSpaceModifierInstanceForm {
public:
    static ImageSpaceModifierInstanceForm* Trigger(const BSFixedString& name);
    static void Stop(const BSFixedString& name);
};

class PipboyManager {
public:
    void RefreshPipboyRenderSurface();
};

// src: PC_PDB_2019 0x140c20a20
void PipboyManager::RefreshPipboyRenderSurface() {
    bool invisible = pPlayer->IsInvisible();
    bool hasStealthScreen = false;
    const UpdatePipboyGeometry update = {invisible, hasStealthScreen};
    BSVisit_TraverseScenegraphGeometries(pPlayer->Get3D(), update);

    const BSFixedString screen(invisible && hasStealthScreen ? stealthScreenGeomName : standardScreenGeomName);
    const char* surface = screen.QString();
    Interface3D::Renderer* renderer = Interface3D::Renderer::GetByName(InterfaceStrings::QPipboyMenu());
    renderer->Offscreen_SetDisplayMode(Interface3D::kRenderOnGeometry, surface, nullptr);

    if (invisible)
        ImageSpaceModifierInstanceForm::Stop(strPipboyIMod);
    else
        ImageSpaceModifierInstanceForm::Trigger(strPipboyIMod);
}
}   // namespace f4m_140c20a20

// @f4 0x140c20e70
// PipboyManager::ClosedownPipboy   pipboymanager.cpp:614
namespace f4m_140c20e80 {
extern "C" __declspec(thread) uint32_t etMemContextS;

struct TLSAutoTag {
    uint32_t prev;
    inline TLSAutoTag(uint32_t tag) {
        prev = etMemContextS;
        etMemContextS = tag;
    }
    inline ~TLSAutoTag() {
        etMemContextS = prev;
    }
};

extern "C" {
    bool __fastcall BSTValueEventSource_SetValueIfDifferent(void* src, const bool& val);
    void __fastcall PlayerCamera_StopPipboyMode(void* cam);
    void __fastcall PipboyManager_DisablePipboyShader(void* self);
    void __fastcall PipboyManager_StopAnimationGraphListening(void* self);
    uint16_t __fastcall BSAudioUtil_ClampFadeTimeSeconds(float sec);
    bool __fastcall BSSoundHandle_FadeOutAndRelease(void* sound, uint16_t ms);
    bool __fastcall AIProcess_SetWeaponBonesCulled(void* proc, const Actor& actor, bool cull, int type);
    bool __fastcall PowerArmor_QActorInPowerArmor(const Actor& actor);
    void __fastcall UIUtils_PlayPipboySound(const char* name);

    extern void* DAT_1458ceb28;
    extern float DAT_143784820;
    extern Actor* pPlayer;
}

class PipboyManager_140c20e80 {
public:
    void ClosedownPipboy();

    uint8_t unk0[0x1c];
    uint32_t m_1c;
    uint8_t unk1[0x1a8];
    uint8_t m_1c8[8];
    uint8_t m_1d0;
    uint8_t unk2[3];
    BSSpinLock m_1d4;
};

// src: PC_PDB_2019 0x140c20e80
void PipboyManager_140c20e80::ClosedownPipboy() {
    TLSAutoTag tag(0x42);
    uint8_t active;
    {
        BSAutoLock<BSSpinLock> guard(m_1d4);
        active = m_1d0;
    }
    if (active) {
        bool val = false;
        BSTValueEventSource_SetValueIfDifferent(m_1c8, val);
        PlayerCamera_StopPipboyMode(DAT_1458ceb28);
        PipboyManager_DisablePipboyShader(this);
        PipboyManager_StopAnimationGraphListening(this);
        uint16_t ms = BSAudioUtil_ClampFadeTimeSeconds(DAT_143784820);
        BSSoundHandle_FadeOutAndRelease(&m_1c, ms);
        Actor* player = pPlayer;
        if (player->pCurrentProcess) {
            AIProcess_SetWeaponBonesCulled(player->pCurrentProcess, *player, false, 0);
        }
        if (PowerArmor_QActorInPowerArmor(*pPlayer)) {
            UIUtils_PlayPipboySound("UIPipBoyAccessPowerArmorDown");
        }
    }
}
}   // namespace f4m_140c20e80

// @f4 0x140c220b0
// BSAnimationGraphManager::ForEachAnimationGraph<`anonymous namespace'::PipboyListeningFunctor>   bsanimationgraphmanager.h:157
namespace f4m_140c220c0 {

// The thread's current memory context (allocations are filed under it).
extern __declspec(thread) uint32_t etMemContextS;

// Files the thread's allocations under one memory context for the life of the object.  src: reasoned name
struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) { previous = etMemContextS; etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = previous; }

    uint32_t previous;
};

// src: RTTI (class key and template parameter)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* QBuffer() { return (capacity & 0x80000000) ? localBuffer : heapBuffer; }

    uint32_t capacity;   // bit 31: the local buffer is in use
    union {
        void* heapBuffer;
        char localBuffer[N];
    };
};

struct BSAnimationGraphEvent;

template <class Event>
class BSTEventSink;

// src: PC_PDB_2019 (RegisterSink 0x1404338f0, UnregisterSink 0x140433d30)
template <class Event>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<Event>* sink);
    void UnregisterSink(BSTEventSink<Event>* sink);
};

// An animation graph whose event source sits at 0x68.  src: reasoned name
struct AnimationGraph_140c220c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    BSTEventSource<BSAnimationGraphEvent> animationGraphEventSource;  // 68  src: reasoned name
};

// A request to add or remove one animation event sink on every graph.  src: reasoned name
struct GraphSinkRequest_140c220c0
{
    BSTEventSink<BSAnimationGraphEvent>* sink;  // 00
    bool registerSink;                          // 08
    bool skip;                                  // 09
};

// The owner of the graphs: a list of graphs guarded by a spin lock.  src: reasoned name
struct GraphManager_140c220c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    BSTSmallArrayHeapAllocator<8> graphsAllocator;  // 40
    BSTArrayBase graphs;                            // 50
    uint32_t unk54;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    BSSpinLock graphsLock;                          // C8
};

void BSAnimationGraphManager_ForEachAnimationGraph(GraphManager_140c220c0* manager, GraphSinkRequest_140c220c0* request)
{
    ScopedMemoryContext context(0x73);
    BSAutoLock<BSSpinLock> guard(manager->graphsLock);

    for (uint32_t i = 0; i < manager->graphs.size; ++i) {
        AnimationGraph_140c220c0* graph = static_cast<AnimationGraph_140c220c0**>(manager->graphsAllocator.QBuffer())[i];
        if (graph && !request->skip) {
            if (request->registerSink) {
                graph->animationGraphEventSource.RegisterSink(request->sink);
            } else {
                graph->animationGraphEventSource.UnregisterSink(request->sink);
            }
        }
        request->skip = false;
    }
}
}   // namespace f4m_140c220c0

// @f4 0x140c22900
// BSTValueEventSource<IsPipboyActiveEvent>::ClearValue   bstvalueevent.h:392
namespace f4m_140c22910 {
// Under the object's spin lock, clears the pending flag and runs the update helper.

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct Owner_140b30820_140c22910 {
    uint64_t unk00;
    uint8_t unk08;
    bool pending;
    uint16_t unk0A;
    BSSpinLock lock;
};

void BSTValueEventSource_BroadcastEvent(Owner_140b30820_140c22910* self);

struct Locker_140b30820_140c22910 {
    Locker_140b30820_140c22910(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~Locker_140b30820_140c22910()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

void BSTValueEventSource_ClearValue(Owner_140b30820_140c22910* self)
{
    Locker_140b30820_140c22910 locker(&self->lock);
    if (self->pending) {
        self->pending = false;
    }
    BSTValueEventSource_BroadcastEvent(self);
}
}   // namespace f4m_140c22910

// @f4 0x140c22d30
// BSTValueEventSource<IsPipboyActiveEvent>::ProcessEvent   bstvalueevent.h:437
namespace f4m_140c22d40 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct ValueEvent_140b30f10_140c22d40 {
    uint8_t value;
    bool valid;

    ValueEvent_140b30f10_140c22d40() : valid(false) {}
    explicit ValueEvent_140b30f10_140c22d40(uint8_t a_value) : value(a_value), valid(true) {}
};

struct ValueSink_140b30f10_140c22d40 {
    virtual ~ValueSink_140b30f10_140c22d40();
    virtual int ProcessEvent(const ValueEvent_140b30f10_140c22d40& event, void* source);
};

struct ValueSource_140b30f10_140c22d40 {
    uint64_t unk00;
    uint8_t value;
    bool hasValue;
    BSSpinLock lock;
};

struct LockScope_140b30f10_140c22d40 {
    BSSpinLock* lock;
    explicit LockScope_140b30f10_140c22d40(BSSpinLock* a_lock) : lock(a_lock) { BSSpinLock_Lock(lock, 0); }
    ~LockScope_140b30f10_140c22d40()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, (long)next, (long)count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

// Sends the source's current value (or an empty event when it has none) to one sink under the source's lock.
int BSTValueEventSource_ProcessEvent(ValueSource_140b30f10_140c22d40* self, ValueSink_140b30f10_140c22d40** sink)
{
    LockScope_140b30f10_140c22d40 guard(&self->lock);
    ValueSink_140b30f10_140c22d40* target = *sink;
    if (self->hasValue) {
        target->ProcessEvent(ValueEvent_140b30f10_140c22d40(self->value), 0);
    } else {
        target->ProcessEvent(ValueEvent_140b30f10_140c22d40(), 0);
    }
    return 0;
}
}   // namespace f4m_140c22d40

// @f4 0x140c23030
// BSTValueEventSource<IsPipboyActiveEvent>::SetValueIfDifferent   bstvalueevent.h:353
namespace f4m_140c23040 {
struct LockedValue
{
    char field_0[8];
    uint8_t value;
    uint8_t hasValue;
    char field_a[2];
    BSSpinLock lock;
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t flags);
void BSTValueEventSource_BroadcastEvent(LockedValue* object);

struct SpinLockGuard
{
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* target) : lock(target)
    {
        BSSpinLock_Lock(lock, 0);
    }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

inline bool Matches(const LockedValue* object, uint8_t hasValue, uint8_t newValue)
{
    return hasValue != 0 && object->value == newValue ? 1 : 0;
}

// Sets a cached byte under its lock; returns whether the value changed.
bool BSTValueEventSource_SetValueIfDifferent(LockedValue* object, const uint8_t* newValue)
{
    SpinLockGuard guard(&object->lock);
    uint8_t hadValue = object->hasValue;
    bool changed = !Matches(object, hadValue, *newValue);
    if (changed) {
        object->value = *newValue;
        if (!hadValue)
            object->hasValue = 1;
        BSTValueEventSource_BroadcastEvent(object);
    }
    return changed;
}
}   // namespace f4m_140c23040

// @f4 0x142a8fe40
// `dynamic initializer for 'bPipboyDisableFX''   pipboymanager.cpp:75
namespace f4m_142a8fe50 {
// src: PC_PDB_2019 0x142a8fe50: bPipboyDisableFX. One definition, two functions: its dynamic initializer 0x142a8fe50 and its atexit
// destructor 0x142bd2c20.
SettingT<INISettingCollection> bPipboyDisableFX("bPipboyDisableFX:Pipboy", false);
}   // namespace f4m_142a8fe50

// @f4 0x142a903d0
// `dynamic initializer for 'fPipboyFlickerFrequency''   pipboymanager.cpp:87
namespace f4m_142a903e0 {
// src: PC_PDB_2019 0x142a903e0: fPipboyFlickerFrequency. One definition, two functions: its dynamic initializer 0x142a903e0 and its atexit
// destructor 0x142bd2f20.
SettingT<INISettingCollection> fPipboyFlickerFrequency("fPipboyFlickerFrequency:Pipboy", 22.0f);
}   // namespace f4m_142a903e0

// @f4 0x142a90670
// `dynamic initializer for 'fPipboyPulseIntensity''   pipboymanager.cpp:85
namespace f4m_142a90680 {
// src: PC_PDB_2019 0x142a90680: fPipboyPulseIntensity. One definition, two functions: its dynamic initializer 0x142a90680 and its atexit
// destructor 0x142bd30a0.
SettingT<INISettingCollection> fPipboyPulseIntensity("fPipboyPulseIntensity:Pipboy", 0.5f);
}   // namespace f4m_142a90680

// @f4 0x142a90b40
// `dynamic initializer for 'fPipboySmallBurstFadeRate''   pipboymanager.cpp:84
namespace f4m_142a90b50 {
// src: PC_PDB_2019 0x142a90b50: fPipboySmallBurstFadeRate. One definition, two functions: its dynamic initializer 0x142a90b50 and its atexit
// destructor 0x142bd3360.
SettingT<INISettingCollection> fPipboySmallBurstFadeRate("fPipboySmallBurstFadeRate:Pipboy", 2.0f);
}   // namespace f4m_142a90b50

// @f4 0x142a91100
// `dynamic initializer for 'uPipboyConstraintHeight''   pipboymanager.cpp:110
namespace f4m_142a91110 {
// src: PC_PDB_2019 0x142a91110: uPipboyConstraintHeight. One definition, two functions: its dynamic initializer 0x142a91110 and its atexit
// destructor 0x142bd3630.
SettingT<INISettingCollection> uPipboyConstraintHeight("uPipboyConstraintHeight:Pipboy", 510u);
}   // namespace f4m_142a91110

// @f4 0x142a91160
// `dynamic initializer for 'uPipboyConstraintHeight_PowerArmor''   pipboymanager.cpp:115
namespace f4m_142a91170 {
// src: PC_PDB_2019 0x142a91170: uPipboyConstraintHeight_PowerArmor. One definition, two functions: its dynamic initializer 0x142a91170 and its atexit
// destructor 0x142bd3670.
SettingT<INISettingCollection> uPipboyConstraintHeight_PowerArmor("uPipboyConstraintHeight_PowerArmor:Pipboy", 380u);
}   // namespace f4m_142a91170

// @f4 0x142a911c0
// `dynamic initializer for 'uPipboyConstraintTLX''   pipboymanager.cpp:107
namespace f4m_142a911d0 {
// src: PC_PDB_2019 0x142a911d0: uPipboyConstraintTLX. One definition, two functions: its dynamic initializer 0x142a911d0 and its atexit
// destructor 0x142bd36b0.
SettingT<INISettingCollection> uPipboyConstraintTLX("uPipboyConstraintTLX:Pipboy", 75u);
}   // namespace f4m_142a911d0

// @f4 0x142a91220
// `dynamic initializer for 'uPipboyConstraintTLX_PowerArmor''   pipboymanager.cpp:112
namespace f4m_142a91230 {
// src: PC_PDB_2019 0x142a91230: uPipboyConstraintTLX_PowerArmor. One definition, two functions: its dynamic initializer 0x142a91230 and its atexit
// destructor 0x142bd36f0.
SettingT<INISettingCollection> uPipboyConstraintTLX_PowerArmor("uPipboyConstraintTLX_PowerArmor:Pipboy", 160u);
}   // namespace f4m_142a91230

// @f4 0x142a91280
// `dynamic initializer for 'uPipboyConstraintTLY''   pipboymanager.cpp:108
namespace f4m_142a91290 {
// src: PC_PDB_2019 0x142a91290: uPipboyConstraintTLY. One definition, two functions: its dynamic initializer 0x142a91290 and its atexit
// destructor 0x142bd3730.
SettingT<INISettingCollection> uPipboyConstraintTLY("uPipboyConstraintTLY:Pipboy", 95u);
}   // namespace f4m_142a91290

// @f4 0x142a912e0
// `dynamic initializer for 'uPipboyConstraintTLY_PowerArmor''   pipboymanager.cpp:113
namespace f4m_142a912f0 {
// src: PC_PDB_2019 0x142a912f0: uPipboyConstraintTLY_PowerArmor. One definition, two functions: its dynamic initializer 0x142a912f0 and its atexit
// destructor 0x142bd3770.
SettingT<INISettingCollection> uPipboyConstraintTLY_PowerArmor("uPipboyConstraintTLY_PowerArmor:Pipboy", 160u);
}   // namespace f4m_142a912f0

// @f4 0x142a91340
// `dynamic initializer for 'uPipboyConstraintWidth''   pipboymanager.cpp:109
namespace f4m_142a91350 {
// src: PC_PDB_2019 0x142a91350: uPipboyConstraintWidth. One definition, two functions: its dynamic initializer 0x142a91350 and its atexit
// destructor 0x142bd37b0.
SettingT<INISettingCollection> uPipboyConstraintWidth("uPipboyConstraintWidth:Pipboy", 725u);
}   // namespace f4m_142a91350

// @f4 0x142a913a0
// `dynamic initializer for 'uPipboyConstraintWidth_PowerArmor''   pipboymanager.cpp:114
namespace f4m_142a913b0 {
// src: PC_PDB_2019 0x142a913b0: uPipboyConstraintWidth_PowerArmor. One definition, two functions: its dynamic initializer 0x142a913b0 and its atexit
// destructor 0x142bd37f0.
SettingT<INISettingCollection> uPipboyConstraintWidth_PowerArmor("uPipboyConstraintWidth_PowerArmor:Pipboy", 555u);
}   // namespace f4m_142a913b0

// @f4 0x142bd2c10
// `dynamic atexit destructor for 'bPipboyDisableFX''
namespace f4m_142bd2c20 {
// src: PC_PDB_2019 0x142a8fe50: bPipboyDisableFX. One definition, two functions: its dynamic initializer 0x142a8fe50 and its atexit
// destructor 0x142bd2c20.
SettingT<INISettingCollection> bPipboyDisableFX("bPipboyDisableFX:Pipboy", false);
}   // namespace f4m_142bd2c20

// @f4 0x142bd2c50
// `dynamic atexit destructor for 'fPipboy3DItemPAScale''
namespace f4m_142bd2c60 {
// src: PC_PDB_2019 0x142a8ff10: fPipboy3DItemPAScale. One definition, two functions: its dynamic initializer 0x142a8ff10 and its atexit
// destructor 0x142bd2c60.
SettingT<INISettingCollection> fPipboy3DItemPAScale("fPipboy3DItemScreenScale:Interface", 0.5f);
}   // namespace f4m_142bd2c60

// @f4 0x142bd2c90
// `dynamic atexit destructor for 'fPipboy3DItemPAScreenPosX''
namespace f4m_142bd2ca0 {
// src: PC_PDB_2019 0x142a8ff80: fPipboy3DItemPAScreenPosX. One definition, two functions: its dynamic initializer 0x142a8ff80 and its atexit
// destructor 0x142bd2ca0.
SettingT<INISettingCollection> fPipboy3DItemPAScreenPosX("fPipboy3DItemScreenPosX:Interface", 0.7f);
}   // namespace f4m_142bd2ca0

// @f4 0x142bd2cd0
// `dynamic atexit destructor for 'fPipboy3DItemPAScreenPosY''
namespace f4m_142bd2ce0 {
// src: PC_PDB_2019 0x142a8fff0: fPipboy3DItemPAScreenPosY. One definition, two functions: its dynamic initializer 0x142a8fff0 and its atexit
// destructor 0x142bd2ce0.
SettingT<INISettingCollection> fPipboy3DItemPAScreenPosY("fPipboy3DItemScreenPosY:Interface", 0.4f);
}   // namespace f4m_142bd2ce0

// @f4 0x142bd2d10
// `dynamic atexit destructor for 'fPipboy3DItemScale''
namespace f4m_142bd2d20 {
// src: PC_PDB_2019 0x142a90060: fPipboy3DItemScale. One definition, two functions: its dynamic initializer 0x142a90060 and its atexit
// destructor 0x142bd2d20.
SettingT<INISettingCollection> fPipboy3DItemScale("fPipboy3DItemScreenScale:Interface", 0.6f);
}   // namespace f4m_142bd2d20

// @f4 0x142bd2d50
// `dynamic atexit destructor for 'fPipboy3DItemScreenPosX''
namespace f4m_142bd2d60 {
// src: PC_PDB_2019 0x142a900d0: fPipboy3DItemScreenPosX. One definition, two functions: its dynamic initializer 0x142a900d0 and its atexit
// destructor 0x142bd2d60.
SettingT<INISettingCollection> fPipboy3DItemScreenPosX("fPipboy3DItemScreenPosX:Interface", 0.72f);
}   // namespace f4m_142bd2d60

// @f4 0x142bd2d90
// `dynamic atexit destructor for 'fPipboy3DItemScreenPosY''
namespace f4m_142bd2da0 {
// src: PC_PDB_2019 0x142a90140: fPipboy3DItemScreenPosY. One definition, two functions: its dynamic initializer 0x142a90140 and its atexit
// destructor 0x142bd2da0.
SettingT<INISettingCollection> fPipboy3DItemScreenPosY("fPipboy3DItemScreenPosY:Interface", 0.35f);
}   // namespace f4m_142bd2da0

// @f4 0x142bd2dd0
// `dynamic atexit destructor for 'fPipboyFlickerBrightness''
namespace f4m_142bd2de0 {
// src: PC_PDB_2019 0x142a901b0: fPipboyFlickerBrightness. One definition, two functions: its dynamic initializer 0x142a901b0 and its atexit
// destructor 0x142bd2de0.
SettingT<INISettingCollection> fPipboyFlickerBrightness("fPipboyFlickerBrightness:Pipboy", -0.1f);
}   // namespace f4m_142bd2de0

// @f4 0x142bd2e10
// `dynamic atexit destructor for 'fPipboyFlickerDelayMax''
namespace f4m_142bd2e20 {
// src: PC_PDB_2019 0x142a90220: fPipboyFlickerDelayMax. One definition, two functions: its dynamic initializer 0x142a90220 and its atexit
// destructor 0x142bd2e20.
SettingT<INISettingCollection> fPipboyFlickerDelayMax("fPipboyFlickerDelayMax:Pipboy", 25.0f);
}   // namespace f4m_142bd2e20

// @f4 0x142bd2e50
// `dynamic atexit destructor for 'fPipboyFlickerDelayMin''
namespace f4m_142bd2e60 {
// src: PC_PDB_2019 0x142a90290: fPipboyFlickerDelayMin. One definition, two functions: its dynamic initializer 0x142a90290 and its atexit
// destructor 0x142bd2e60.
SettingT<INISettingCollection> fPipboyFlickerDelayMin("fPipboyFlickerDelayMin:Pipboy", 15.0f);
}   // namespace f4m_142bd2e60

// @f4 0x142bd2e90
// `dynamic atexit destructor for 'fPipboyFlickerDurationMax''
namespace f4m_142bd2ea0 {
// src: PC_PDB_2019 0x142a90300: fPipboyFlickerDurationMax. One definition, two functions: its dynamic initializer 0x142a90300 and its atexit
// destructor 0x142bd2ea0.
SettingT<INISettingCollection> fPipboyFlickerDurationMax("fPipboyFlickerDurationMax:Pipboy", 0.6f);
}   // namespace f4m_142bd2ea0

// @f4 0x142bd2ed0
// `dynamic atexit destructor for 'fPipboyFlickerDurationMin''
namespace f4m_142bd2ee0 {
// src: PC_PDB_2019 0x142a90370: fPipboyFlickerDurationMin. One definition, two functions: its dynamic initializer 0x142a90370 and its atexit
// destructor 0x142bd2ee0.
SettingT<INISettingCollection> fPipboyFlickerDurationMin("fPipboyFlickerDurationMin:Pipboy", 0.1f);
}   // namespace f4m_142bd2ee0

// @f4 0x142bd2f10
// `dynamic atexit destructor for 'fPipboyFlickerFrequency''
namespace f4m_142bd2f20 {
// src: PC_PDB_2019 0x142a903e0: fPipboyFlickerFrequency. One definition, two functions: its dynamic initializer 0x142a903e0 and its atexit
// destructor 0x142bd2f20.
SettingT<INISettingCollection> fPipboyFlickerFrequency("fPipboyFlickerFrequency:Pipboy", 22.0f);
}   // namespace f4m_142bd2f20

// @f4 0x142bd2f50
// `dynamic atexit destructor for 'fPipboyLargeBurstFadeRate''
namespace f4m_142bd2f60 {
// src: PC_PDB_2019 0x142a90450: fPipboyLargeBurstFadeRate. One definition, two functions: its dynamic initializer 0x142a90450 and its atexit
// destructor 0x142bd2f60.
SettingT<INISettingCollection> fPipboyLargeBurstFadeRate("fPipboyLargeBurstFadeRate:Pipboy", 4.0f);
}   // namespace f4m_142bd2f60

// @f4 0x142bd2f90
// `dynamic atexit destructor for 'fPipboyLargeBurstIntensity''
namespace f4m_142bd2fa0 {
// src: PC_PDB_2019 0x142a904c0: fPipboyLargeBurstIntensity. One definition, two functions: its dynamic initializer 0x142a904c0 and its atexit
// destructor 0x142bd2fa0.
SettingT<INISettingCollection> fPipboyLargeBurstIntensity("fPipboyLargeBurstIntensity:Pipboy", 1.0f);
}   // namespace f4m_142bd2fa0

// @f4 0x142bd2fd0
// `dynamic atexit destructor for 'fPipboyLoopFadeTimeSeconds''
namespace f4m_142bd2fe0 {
// src: PC_PDB_2019 0x142a90530: fPipboyLoopFadeTimeSeconds. One definition, two functions: its dynamic initializer 0x142a90530 and its atexit
// destructor 0x142bd2fe0.
SettingT<INISettingCollection> fPipboyLoopFadeTimeSeconds("fPipboyLoopFadeTimeSeconds:Pipboy", 0.5f);
}   // namespace f4m_142bd2fe0

// @f4 0x142bd3010
// `dynamic atexit destructor for 'fPipboyMouseAdjust''
namespace f4m_142bd3020 {
// src: PC_PDB_2019 0x142a905a0: fPipboyMouseAdjust. One definition, two functions: its dynamic initializer 0x142a905a0 and its atexit
// destructor 0x142bd3020.
SettingT<INISettingCollection> fPipboyMouseAdjust("fPipboyMouseAdjust:Pipboy", 0.1f);
}   // namespace f4m_142bd3020

// @f4 0x142bd3050
// `dynamic atexit destructor for 'fPipboyMouseRotateSpeed''
namespace f4m_142bd3060 {
// src: PC_PDB_2019 0x142a90610: fPipboyMouseRotateSpeed. One definition, two functions: its dynamic initializer 0x142a90610 and its atexit
// destructor 0x142bd3060.
SettingT<INISettingCollection> fPipboyMouseRotateSpeed("fPipboyMouseRotateSpeed:Pipboy", 0.000125f);
}   // namespace f4m_142bd3060

// @f4 0x142bd3090
// `dynamic atexit destructor for 'fPipboyPulseIntensity''
namespace f4m_142bd30a0 {
// src: PC_PDB_2019 0x142a90680: fPipboyPulseIntensity. One definition, two functions: its dynamic initializer 0x142a90680 and its atexit
// destructor 0x142bd30a0.
SettingT<INISettingCollection> fPipboyPulseIntensity("fPipboyPulseIntensity:Pipboy", 0.5f);
}   // namespace f4m_142bd30a0

// @f4 0x142bd30d0
// `dynamic atexit destructor for 'fPipboyPulseRate''
namespace f4m_142bd30e0 {
// src: PC_PDB_2019 0x142a906f0: fPipboyPulseRate. One definition, two functions: its dynamic initializer 0x142a906f0 and its atexit
// destructor 0x142bd30e0.
SettingT<INISettingCollection> fPipboyPulseRate("fPipboyPulseRate:Pipboy", 0.5f);
}   // namespace f4m_142bd30e0

// @f4 0x142bd3110
// `dynamic atexit destructor for 'fPipboyRotateFollowSpeed''
namespace f4m_142bd3120 {
// src: PC_PDB_2019 0x142a90760: fPipboyRotateFollowSpeed. One definition, two functions: its dynamic initializer 0x142a90760 and its atexit
// destructor 0x142bd3120.
SettingT<INISettingCollection> fPipboyRotateFollowSpeed("fPipboyRotateFollowSpeed:Pipboy", 1.1f);
}   // namespace f4m_142bd3120

// @f4 0x142bd3150
// `dynamic atexit destructor for 'fPipboyRotateSpeed''
namespace f4m_142bd3160 {
// src: PC_PDB_2019 0x142a907d0: fPipboyRotateSpeed. One definition, two functions: its dynamic initializer 0x142a907d0 and its atexit
// destructor 0x142bd3160.
SettingT<INISettingCollection> fPipboyRotateSpeed("fPipboyRotateSpeed:Pipboy", 0.5f);
}   // namespace f4m_142bd3160

// @f4 0x142bd3190
// `dynamic atexit destructor for 'fPipboyScanlineFrequency''
namespace f4m_142bd31a0 {
// src: PC_PDB_2019 0x142a90840: fPipboyScanlineFrequency. One definition, two functions: its dynamic initializer 0x142a90840 and its atexit
// destructor 0x142bd31a0.
SettingT<INISettingCollection> fPipboyScanlineFrequency("fScanlineFrequency:Pipboy", 200.0f);
}   // namespace f4m_142bd31a0

// @f4 0x142bd31d0
// `dynamic atexit destructor for 'fPipboyScreenDiffuseIntensity''
namespace f4m_142bd31e0 {
// src: PC_PDB_2019 0x142a908b0: fPipboyScreenDiffuseIntensity. One definition, two functions: its dynamic initializer 0x142a908b0 and its atexit
// destructor 0x142bd31e0.
SettingT<INISettingCollection> fPipboyScreenDiffuseIntensity("fPipboyScreenDiffuseIntensity:Display", 0.15f);
}   // namespace f4m_142bd31e0

// @f4 0x142bd3210
// `dynamic atexit destructor for 'fPipboyScreenDiffuseIntensityPA''
namespace f4m_142bd3220 {
// src: PC_PDB_2019 0x142a90920: fPipboyScreenDiffuseIntensityPA. One definition, two functions: its dynamic initializer 0x142a90920 and its atexit
// destructor 0x142bd3220.
SettingT<INISettingCollection> fPipboyScreenDiffuseIntensityPA("fPipboyScreenDiffuseIntensityPA:Display", 1.0f);
}   // namespace f4m_142bd3220

// @f4 0x142bd3250
// `dynamic atexit destructor for 'fPipboyScreenEmitIntensity''
namespace f4m_142bd3260 {
// src: PC_PDB_2019 0x142a90990: fPipboyScreenEmitIntensity. One definition, two functions: its dynamic initializer 0x142a90990 and its atexit
// destructor 0x142bd3260.
SettingT<INISettingCollection> fPipboyScreenEmitIntensity("fPipboyScreenEmitIntensity:Display", 1.25f);
}   // namespace f4m_142bd3260

// @f4 0x142bd3290
// `dynamic atexit destructor for 'fPipboyScreenEmitIntensityPA''
namespace f4m_142bd32a0 {
// src: PC_PDB_2019 0x142a90a00: fPipboyScreenEmitIntensityPA. One definition, two functions: its dynamic initializer 0x142a90a00 and its atexit
// destructor 0x142bd32a0.
SettingT<INISettingCollection> fPipboyScreenEmitIntensityPA("fPipboyScreenEmitIntensityPA:Display", 3.0f);
}   // namespace f4m_142bd32a0

// @f4 0x142bd32d0
// `dynamic atexit destructor for 'fPipboyShudderDuration''
namespace f4m_142bd32e0 {
// src: PC_PDB_2019 0x142a90a70: fPipboyShudderDuration. One definition, two functions: its dynamic initializer 0x142a90a70 and its atexit
// destructor 0x142bd32e0.
SettingT<INISettingCollection> fPipboyShudderDuration("fPipboyShudderDuration:Pipboy", 16.0f);
}   // namespace f4m_142bd32e0

// @f4 0x142bd3310
// `dynamic atexit destructor for 'fPipboyShudderIntensity''
namespace f4m_142bd3320 {
// src: PC_PDB_2019 0x142a90ae0: fPipboyShudderIntensity. One definition, two functions: its dynamic initializer 0x142a90ae0 and its atexit
// destructor 0x142bd3320.
SettingT<INISettingCollection> fPipboyShudderIntensity("fPipboyShudderIntensity:Pipboy", 0.2f);
}   // namespace f4m_142bd3320

// @f4 0x142bd3350
// `dynamic atexit destructor for 'fPipboySmallBurstFadeRate''
namespace f4m_142bd3360 {
// src: PC_PDB_2019 0x142a90b50: fPipboySmallBurstFadeRate. One definition, two functions: its dynamic initializer 0x142a90b50 and its atexit
// destructor 0x142bd3360.
SettingT<INISettingCollection> fPipboySmallBurstFadeRate("fPipboySmallBurstFadeRate:Pipboy", 2.0f);
}   // namespace f4m_142bd3360

// @f4 0x142bd3390
// `dynamic atexit destructor for 'fPipboySmallBurstIntensity''
namespace f4m_142bd33a0 {
// src: PC_PDB_2019 0x142a90bc0: fPipboySmallBurstIntensity. One definition, two functions: its dynamic initializer 0x142a90bc0 and its atexit
// destructor 0x142bd33a0.
SettingT<INISettingCollection> fPipboySmallBurstIntensity("fPipboySmallBurstIntensity:Pipboy", 0.25f);
}   // namespace f4m_142bd33a0

// @f4 0x142bd33d0
// `dynamic atexit destructor for 'fPipboyVerticalHoldCount''
namespace f4m_142bd33e0 {
// src: PC_PDB_2019 0x142a90c30: fPipboyVerticalHoldCount. One definition, two functions: its dynamic initializer 0x142a90c30 and its atexit
// destructor 0x142bd33e0.
SettingT<INISettingCollection> fPipboyVerticalHoldCount("fPipboyVerticalHoldCount:Pipboy", 3.0f);
}   // namespace f4m_142bd33e0

// @f4 0x142bd3410
// `dynamic atexit destructor for 'fPipboyVerticalHoldRate''
namespace f4m_142bd3420 {
// src: PC_PDB_2019 0x142a90ca0: fPipboyVerticalHoldRate. One definition, two functions: its dynamic initializer 0x142a90ca0 and its atexit
// destructor 0x142bd3420.
SettingT<INISettingCollection> fPipboyVerticalHoldRate("fPipboyVerticalHoldRate:Pipboy", 8.0f);
}   // namespace f4m_142bd3420

// @f4 0x142bd3450
// `dynamic atexit destructor for 'fPipboyVerticalScanDelayMax''
namespace f4m_142bd3460 {
// src: PC_PDB_2019 0x142a90d10: fPipboyVerticalScanDelayMax. One definition, two functions: its dynamic initializer 0x142a90d10 and its atexit
// destructor 0x142bd3460.
SettingT<INISettingCollection> fPipboyVerticalScanDelayMax("fPipboyVerticalScanDelayMax:Pipboy", 10.0f);
}   // namespace f4m_142bd3460

// @f4 0x142bd3490
// `dynamic atexit destructor for 'fPipboyVerticalScanDelayMin''
namespace f4m_142bd34a0 {
// src: PC_PDB_2019 0x142a90d80: fPipboyVerticalScanDelayMin. One definition, two functions: its dynamic initializer 0x142a90d80 and its atexit
// destructor 0x142bd34a0.
SettingT<INISettingCollection> fPipboyVerticalScanDelayMin("fPipboyVerticalScanDelayMin:Pipboy", 3.0f);
}   // namespace f4m_142bd34a0

// @f4 0x142bd34d0
// `dynamic atexit destructor for 'fPipboyVerticalScanRate''
namespace f4m_142bd34e0 {
// src: PC_PDB_2019 0x142a90df0: fPipboyVerticalScanRate. One definition, two functions: its dynamic initializer 0x142a90df0 and its atexit
// destructor 0x142bd34e0.
SettingT<INISettingCollection> fPipboyVerticalScanRate("fPipboyVerticalScanRate:Pipboy", 0.5f);
}   // namespace f4m_142bd34e0

// @f4 0x142bd3620
// `dynamic atexit destructor for 'uPipboyConstraintHeight''
namespace f4m_142bd3630 {
// src: PC_PDB_2019 0x142a91110: uPipboyConstraintHeight. One definition, two functions: its dynamic initializer 0x142a91110 and its atexit
// destructor 0x142bd3630.
SettingT<INISettingCollection> uPipboyConstraintHeight("uPipboyConstraintHeight:Pipboy", 510u);
}   // namespace f4m_142bd3630

// @f4 0x142bd3660
// `dynamic atexit destructor for 'uPipboyConstraintHeight_PowerArmor''
namespace f4m_142bd3670 {
// src: PC_PDB_2019 0x142a91170: uPipboyConstraintHeight_PowerArmor. One definition, two functions: its dynamic initializer 0x142a91170 and its atexit
// destructor 0x142bd3670.
SettingT<INISettingCollection> uPipboyConstraintHeight_PowerArmor("uPipboyConstraintHeight_PowerArmor:Pipboy", 380u);
}   // namespace f4m_142bd3670

// @f4 0x142bd36a0
// `dynamic atexit destructor for 'uPipboyConstraintTLX''
namespace f4m_142bd36b0 {
// src: PC_PDB_2019 0x142a911d0: uPipboyConstraintTLX. One definition, two functions: its dynamic initializer 0x142a911d0 and its atexit
// destructor 0x142bd36b0.
SettingT<INISettingCollection> uPipboyConstraintTLX("uPipboyConstraintTLX:Pipboy", 75u);
}   // namespace f4m_142bd36b0

// @f4 0x142bd36e0
// `dynamic atexit destructor for 'uPipboyConstraintTLX_PowerArmor''
namespace f4m_142bd36f0 {
// src: PC_PDB_2019 0x142a91230: uPipboyConstraintTLX_PowerArmor. One definition, two functions: its dynamic initializer 0x142a91230 and its atexit
// destructor 0x142bd36f0.
SettingT<INISettingCollection> uPipboyConstraintTLX_PowerArmor("uPipboyConstraintTLX_PowerArmor:Pipboy", 160u);
}   // namespace f4m_142bd36f0

// @f4 0x142bd3720
// `dynamic atexit destructor for 'uPipboyConstraintTLY''
namespace f4m_142bd3730 {
// src: PC_PDB_2019 0x142a91290: uPipboyConstraintTLY. One definition, two functions: its dynamic initializer 0x142a91290 and its atexit
// destructor 0x142bd3730.
SettingT<INISettingCollection> uPipboyConstraintTLY("uPipboyConstraintTLY:Pipboy", 95u);
}   // namespace f4m_142bd3730

// @f4 0x142bd3760
// `dynamic atexit destructor for 'uPipboyConstraintTLY_PowerArmor''
namespace f4m_142bd3770 {
// src: PC_PDB_2019 0x142a912f0: uPipboyConstraintTLY_PowerArmor. One definition, two functions: its dynamic initializer 0x142a912f0 and its atexit
// destructor 0x142bd3770.
SettingT<INISettingCollection> uPipboyConstraintTLY_PowerArmor("uPipboyConstraintTLY_PowerArmor:Pipboy", 160u);
}   // namespace f4m_142bd3770

// @f4 0x142bd37a0
// `dynamic atexit destructor for 'uPipboyConstraintWidth''
namespace f4m_142bd37b0 {
// src: PC_PDB_2019 0x142a91350: uPipboyConstraintWidth. One definition, two functions: its dynamic initializer 0x142a91350 and its atexit
// destructor 0x142bd37b0.
SettingT<INISettingCollection> uPipboyConstraintWidth("uPipboyConstraintWidth:Pipboy", 725u);
}   // namespace f4m_142bd37b0

// @f4 0x142bd37e0
// `dynamic atexit destructor for 'uPipboyConstraintWidth_PowerArmor''
namespace f4m_142bd37f0 {
// src: PC_PDB_2019 0x142a913b0: uPipboyConstraintWidth_PowerArmor. One definition, two functions: its dynamic initializer 0x142a913b0 and its atexit
// destructor 0x142bd37f0.
SettingT<INISettingCollection> uPipboyConstraintWidth_PowerArmor("uPipboyConstraintWidth_PowerArmor:Pipboy", 555u);
}   // namespace f4m_142bd37f0

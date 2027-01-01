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

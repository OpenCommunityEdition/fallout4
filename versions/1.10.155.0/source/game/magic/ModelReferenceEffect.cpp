#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include <utility>
#include <stddef.h>
#include "BSHandleRefObject.h"
#include "Actor.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include "BSPointerHandle.h"
#include "IAnimationGraphManagerHolder.h"

// @f4 0x140c747e0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c747f0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c747f0

// @f4 0x140c74830
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c74840 {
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
}   // namespace f4m_140c74840

// @f4 0x140c74880
// ModelReferenceEffect::ModelReferenceEffect   modelreferenceeffect.cpp:74
namespace f4m_140c74890 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x40];
    void* m48; // +0x48
    uint8_t pad50[0x10];
    void* m60; // +0x60
    void* m68; // +0x68
    void* m70; // +0x70
    void* m78; // +0x78
    int m80; // +0x80
    uint8_t pad84[0x4];
    void* m88; // +0x88
    void* m90; // +0x90
    void* m98; // +0x98
    int ma0; // +0xa0
    uint8_t pada4[0x4];
    unsigned char ma8; // +0xa8
    uint8_t pada9[0x7];
    void* mb0; // +0xb0
    void* mb8; // +0xb8
    void* mc0; // +0xc0
    void* mc8; // +0xc8
    int md0; // +0xd0
};

extern unsigned char DAT_142d2d638[];
extern unsigned char DAT_142d306f8[];
extern unsigned char DAT_142d30928[];
extern unsigned char DAT_142d30a08[];
void SimpleAnimationGraphManagerHolder_ctor(void*);
void ReferenceEffect_ctor(void*);
void BSFixedString_ctor(void*);

void* ModelReferenceEffect_ctor(Object* apArg1)
{
    ReferenceEffect_ctor(apArg1);
    SimpleAnimationGraphManagerHolder_ctor(&apArg1->m48);
    apArg1->m0 = DAT_142d306f8;
    apArg1->m48 = DAT_142d30928;
    apArg1->m60 = DAT_142d30a08;
    (&apArg1->m70)[0] = 0;
    (&apArg1->m78)[0] = 0;
    apArg1->m80 = 0;
    apArg1->m88 = 0;
    apArg1->m90 = 0;
    apArg1->m98 = 0;
    apArg1->ma0 = 0;
    apArg1->m68 = DAT_142d2d638;
    BSFixedString_ctor(&apArg1->ma8);
    apArg1->mb0 = 0;
    apArg1->mb8 = 0;
    apArg1->mc0 = 0;
    apArg1->mc8 = 0;
    apArg1->md0 = 0;
    return apArg1;
}
}   // namespace f4m_140c74890

// @f4 0x140c74940
// ModelReferenceEffect::ModelReferenceEffect   modelreferenceeffect.cpp:84
namespace f4m_140c74950 {
// addr: 0x140c74950
// src: PC_PDB_2019 0x140c74950
// src: public symbol ModelReferenceEffect::ModelReferenceEffect(arController)

class BGSArtObject_140c74950;

void ReferenceEffect_ctor_2(void* self, void* arController);   // ReferenceEffect::ReferenceEffect
void SimpleAnimationGraphManagerHolder_ctor(void* self);                       // SimpleAnimationGraphManagerHolder::SimpleAnimationGraphManagerHolder
void BSFixedString_ctor(void* self);                       // BSFixedString::BSFixedString
extern void* DAT_142d306f8[];   // ModelReferenceEffect vftable (ReferenceEffect)
extern void* DAT_142d30928[];   // ModelReferenceEffect vftable (SimpleAnimationGraphManagerHolder)
extern void* DAT_142d30a08[];   // ModelReferenceEffect vftable (BSTEventSink<BSAnimationGraphEvent>)
extern void* DAT_142d2d638[];   // RefAttachTechniqueInput vftable

class ReferenceEffectController_140c74950
{
public:
    virtual ~ReferenceEffectController_140c74950();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual BGSArtObject_140c74950* GetArtObject();
};

struct BSFixedString_140c74950
{
    BSFixedString_140c74950() { BSFixedString_ctor(this); }

    const char* data;
};

template <class T>
struct NiPointer_140c74950
{
    NiPointer_140c74950() : object(0) {}

    T* object;
};

struct AttachTechniqueInput_140c74950
{
    AttachTechniqueInput_140c74950() : techniqueFlags(0) {}

    void** vftable;
    NiPointer_140c74950<void> spAttachRoot;    // 08
    NiPointer_140c74950<void> spLightTarget;   // 10
    uint32_t techniqueFlags;                   // 18
};

struct RefAttachTechniqueData_140c74950 : AttachTechniqueInput_140c74950
{
    RefAttachTechniqueData_140c74950() : pActor(0), pTarget(0), pAttachFX(0), attachFlags(0)
    {
        vftable = DAT_142d2d638;
    }

    void* pActor;            // 20
    void* pTarget;           // 28
    void* pAttachFX;         // 30
    uint32_t attachFlags;    // 38
};

struct RefAttachTechniqueInput_140c74950 : RefAttachTechniqueData_140c74950
{
    BSFixedString_140c74950 attachName;    // 40
};

struct BGSLoadGameSubBuffer_140c74950
{
    BGSLoadGameSubBuffer_140c74950() : buffer(0) {}

    char* buffer;
};

struct ReferenceEffect_140c74950
{
    ReferenceEffect_140c74950(ReferenceEffectController_140c74950& arController) { ReferenceEffect_ctor_2(this, &arController); }

    void** vftable;                       // 00
    uint8_t referenceEffectData[0x40];    // 08
};

struct SimpleAnimationGraphManagerHolder_140c74950
{
    SimpleAnimationGraphManagerHolder_140c74950() { SimpleAnimationGraphManagerHolder_ctor(this); }

    void** vftable;          // 00
    void* graphManager;      // 08
    void* loadingGraph;      // 10
};

struct BSTEventSink_140c74950
{
    void** vftable;
};

struct ModelReferenceEffectBases_140c74950 : ReferenceEffect_140c74950, SimpleAnimationGraphManagerHolder_140c74950, BSTEventSink_140c74950
{
    ModelReferenceEffectBases_140c74950(ReferenceEffectController_140c74950& arController) : ReferenceEffect_140c74950(arController)
    {
        ReferenceEffect_140c74950::vftable = DAT_142d306f8;
        SimpleAnimationGraphManagerHolder_140c74950::vftable = DAT_142d30928;
        BSTEventSink_140c74950::vftable = DAT_142d30a08;
    }
};

struct ModelReferenceEffect_140c74950 : ModelReferenceEffectBases_140c74950
{
    ModelReferenceEffect_140c74950(ReferenceEffectController_140c74950& arController);

    RefAttachTechniqueInput_140c74950 HitEffectArtData; // 68
    BGSLoadGameSubBuffer_140c74950 LoadedDataSubBuffer; // B0
    BGSArtObject_140c74950* pArtObject;                 // B8
    NiPointer_140c74950<void> spCloneTask;              // C0
    NiPointer_140c74950<void> spArtObject3D;            // C8
    unsigned int uiFlags;                               // D0
};

ModelReferenceEffect_140c74950::ModelReferenceEffect_140c74950(ReferenceEffectController_140c74950& arController) : ModelReferenceEffectBases_140c74950(arController), uiFlags(0)
{
    pArtObject = arController.GetArtObject();
}
}   // namespace f4m_140c74950

// @f4 0x140c74ad0
// ModelReferenceEffect::Get3D   modelreferenceeffect.cpp:740
namespace f4m_140c74ae0 {
struct Obj {
    char m_pad_0x0[0xc8];
    void* m_value;
};

void* ModelReferenceEffect_Get3D(Obj* self) { return self->m_value; }
}   // namespace f4m_140c74ae0

// @f4 0x140c74bf0
// ModelReferenceEffect::Update   modelreferenceeffect.cpp:259
#pragma push_macro("RESERVED_VIRTUAL")
namespace f4m_140c74c00 {
// src: PC_PDB_2019 for symbol names, with reasoned names for the partial layouts.
class BSFixedString {
public:
    explicit BSFixedString(const char* text) throw();
    ~BSFixedString() throw();

private:
    const char* text;
};

class NiObjectNET {};
class NiAVObject : public NiObjectNET {};
class TESFile;
class TESObjectCELL;
class BSAnimationGraphManager;
struct BSAnimationGraphEvent;
class BGSArtObject;
class BGSArtObjectCloneTask;

// src: RTTI class names. Unused virtual slots are reserved in these partial declarations.
#define RESERVED_VIRTUAL(slot) virtual void ReservedVirtual##slot();

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

private:
    long refCount;
};

class TESForm {
    RESERVED_VIRTUAL(000) RESERVED_VIRTUAL(001) RESERVED_VIRTUAL(002) RESERVED_VIRTUAL(003) RESERVED_VIRTUAL(004)
    RESERVED_VIRTUAL(005) RESERVED_VIRTUAL(006) RESERVED_VIRTUAL(007) RESERVED_VIRTUAL(008) RESERVED_VIRTUAL(009)
    RESERVED_VIRTUAL(010) RESERVED_VIRTUAL(011) RESERVED_VIRTUAL(012) RESERVED_VIRTUAL(013) RESERVED_VIRTUAL(014)
    RESERVED_VIRTUAL(015) RESERVED_VIRTUAL(016) RESERVED_VIRTUAL(017) RESERVED_VIRTUAL(018) RESERVED_VIRTUAL(019)
    RESERVED_VIRTUAL(020) RESERVED_VIRTUAL(021) RESERVED_VIRTUAL(022) RESERVED_VIRTUAL(023) RESERVED_VIRTUAL(024)
    RESERVED_VIRTUAL(025) RESERVED_VIRTUAL(026) RESERVED_VIRTUAL(027) RESERVED_VIRTUAL(028) RESERVED_VIRTUAL(029)
    RESERVED_VIRTUAL(030) RESERVED_VIRTUAL(031) RESERVED_VIRTUAL(032) RESERVED_VIRTUAL(033) RESERVED_VIRTUAL(034)
    RESERVED_VIRTUAL(035) RESERVED_VIRTUAL(036) RESERVED_VIRTUAL(037) RESERVED_VIRTUAL(038) RESERVED_VIRTUAL(039)
    RESERVED_VIRTUAL(040) RESERVED_VIRTUAL(041) RESERVED_VIRTUAL(042) RESERVED_VIRTUAL(043) RESERVED_VIRTUAL(044)
    RESERVED_VIRTUAL(045) RESERVED_VIRTUAL(046) RESERVED_VIRTUAL(047) RESERVED_VIRTUAL(048) RESERVED_VIRTUAL(049)
    RESERVED_VIRTUAL(050) RESERVED_VIRTUAL(051) RESERVED_VIRTUAL(052) RESERVED_VIRTUAL(053) RESERVED_VIRTUAL(054)
    RESERVED_VIRTUAL(055) RESERVED_VIRTUAL(056) RESERVED_VIRTUAL(057) RESERVED_VIRTUAL(058) RESERVED_VIRTUAL(059)
    RESERVED_VIRTUAL(060) RESERVED_VIRTUAL(061) RESERVED_VIRTUAL(062) RESERVED_VIRTUAL(063) RESERVED_VIRTUAL(064)
    RESERVED_VIRTUAL(065) RESERVED_VIRTUAL(066) RESERVED_VIRTUAL(067) RESERVED_VIRTUAL(068) RESERVED_VIRTUAL(069)
    RESERVED_VIRTUAL(070) RESERVED_VIRTUAL(071) RESERVED_VIRTUAL(072) RESERVED_VIRTUAL(073) RESERVED_VIRTUAL(074)
    RESERVED_VIRTUAL(075) RESERVED_VIRTUAL(076) RESERVED_VIRTUAL(077) RESERVED_VIRTUAL(078) RESERVED_VIRTUAL(079)
    RESERVED_VIRTUAL(080) RESERVED_VIRTUAL(081) RESERVED_VIRTUAL(082) RESERVED_VIRTUAL(083)

private:
    void* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
    RESERVED_VIRTUAL(084) RESERVED_VIRTUAL(085) RESERVED_VIRTUAL(086) RESERVED_VIRTUAL(087) RESERVED_VIRTUAL(088)
    RESERVED_VIRTUAL(089) RESERVED_VIRTUAL(090) RESERVED_VIRTUAL(091) RESERVED_VIRTUAL(092) RESERVED_VIRTUAL(093)
    RESERVED_VIRTUAL(094) RESERVED_VIRTUAL(095) RESERVED_VIRTUAL(096) RESERVED_VIRTUAL(097) RESERVED_VIRTUAL(098)
    RESERVED_VIRTUAL(099) RESERVED_VIRTUAL(100) RESERVED_VIRTUAL(101) RESERVED_VIRTUAL(102) RESERVED_VIRTUAL(103)
    RESERVED_VIRTUAL(104) RESERVED_VIRTUAL(105) RESERVED_VIRTUAL(106) RESERVED_VIRTUAL(107) RESERVED_VIRTUAL(108)
    RESERVED_VIRTUAL(109) RESERVED_VIRTUAL(110) RESERVED_VIRTUAL(111) RESERVED_VIRTUAL(112) RESERVED_VIRTUAL(113)
    RESERVED_VIRTUAL(114) RESERVED_VIRTUAL(115) RESERVED_VIRTUAL(116) RESERVED_VIRTUAL(117) RESERVED_VIRTUAL(118)
    RESERVED_VIRTUAL(119) RESERVED_VIRTUAL(120) RESERVED_VIRTUAL(121) RESERVED_VIRTUAL(122) RESERVED_VIRTUAL(123)
    RESERVED_VIRTUAL(124) RESERVED_VIRTUAL(125) RESERVED_VIRTUAL(126) RESERVED_VIRTUAL(127) RESERVED_VIRTUAL(128)
    RESERVED_VIRTUAL(129) RESERVED_VIRTUAL(130) RESERVED_VIRTUAL(131) RESERVED_VIRTUAL(132) RESERVED_VIRTUAL(133)
    RESERVED_VIRTUAL(134) RESERVED_VIRTUAL(135) RESERVED_VIRTUAL(136) RESERVED_VIRTUAL(137) RESERVED_VIRTUAL(138)
    RESERVED_VIRTUAL(139)

public:
    virtual NiAVObject* Get3D() const throw();
};

template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}
    NiPointer& operator=(NiPointer&& source)
    {
        std::swap(object, source.object);
        return *this;
    }
    ~NiPointer()
    {
        if (object)
            object->DecRefCount();
    }

    T* get() const { return object; }
    T* operator->() const { return object; }

private:
    T* object;
};

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
    unsigned int handle;
};

template <class T, class Handle>
class BSPointerHandle {
    Handle handle;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > Handle;
    static bool GetSmartPointer(Handle& handle, NiPointer<T>& pointer) throw();
};

class ReferenceEffectController {
    RESERVED_VIRTUAL(000) RESERVED_VIRTUAL(001) RESERVED_VIRTUAL(002) RESERVED_VIRTUAL(003) RESERVED_VIRTUAL(004)
    RESERVED_VIRTUAL(005) RESERVED_VIRTUAL(006) RESERVED_VIRTUAL(007) RESERVED_VIRTUAL(008) RESERVED_VIRTUAL(009)
    RESERVED_VIRTUAL(010) RESERVED_VIRTUAL(011) RESERVED_VIRTUAL(012) RESERVED_VIRTUAL(013) RESERVED_VIRTUAL(014)

public:
    virtual NiAVObject* GetAttachRoot() const throw();
};

struct BSAnimationUpdateData {
    float timeDelta;
    void* updateContext;
    void* eventContext;
    unsigned char updateMode;
    bool forceUpdate;
    bool pauseAnimation;
    bool updateGraph;
    bool updateNodes;
    bool dispatchEvents;

    explicit BSAnimationUpdateData(float delta)
        : timeDelta(delta), updateContext(nullptr), eventContext(nullptr), updateMode(0),
          forceUpdate(false), pauseAnimation(false), updateGraph(true),
          updateNodes(true), dispatchEvents(true)
    {}
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& eventName) throw();
    bool UpdateAnimationGraphManager(const BSAnimationUpdateData& data) throw();
};

class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder {
    BSAnimationGraphManager* animationGraphManager;
    BSSpinLock animationGraphManagerLock;
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

class NiControllerSequence {
    RESERVED_VIRTUAL(000) RESERVED_VIRTUAL(001) RESERVED_VIRTUAL(002) RESERVED_VIRTUAL(003) RESERVED_VIRTUAL(004)
    RESERVED_VIRTUAL(005) RESERVED_VIRTUAL(006) RESERVED_VIRTUAL(007) RESERVED_VIRTUAL(008) RESERVED_VIRTUAL(009)
    RESERVED_VIRTUAL(010) RESERVED_VIRTUAL(011) RESERVED_VIRTUAL(012) RESERVED_VIRTUAL(013) RESERVED_VIRTUAL(014)
    RESERVED_VIRTUAL(015) RESERVED_VIRTUAL(016) RESERVED_VIRTUAL(017) RESERVED_VIRTUAL(018) RESERVED_VIRTUAL(019)
    RESERVED_VIRTUAL(020) RESERVED_VIRTUAL(021) RESERVED_VIRTUAL(022) RESERVED_VIRTUAL(023) RESERVED_VIRTUAL(024)
    RESERVED_VIRTUAL(025) RESERVED_VIRTUAL(026) RESERVED_VIRTUAL(027) RESERVED_VIRTUAL(028) RESERVED_VIRTUAL(029)
    RESERVED_VIRTUAL(030) RESERVED_VIRTUAL(031) RESERVED_VIRTUAL(032) RESERVED_VIRTUAL(033) RESERVED_VIRTUAL(034)
    RESERVED_VIRTUAL(035) RESERVED_VIRTUAL(036) RESERVED_VIRTUAL(037) RESERVED_VIRTUAL(038) RESERVED_VIRTUAL(039)

public:
    enum CycleType {
        kLoop,
        kReverse,
        kClamp
    };

    enum AnimState {
        kInactive
    };

    virtual bool Deactivate(float easeOutTime, bool transition) throw();

    unsigned int refCount;
    BSFixedString name;
    unsigned int arraySize;
    unsigned int arrayGrowBy;
    void* interpolators;
    void* interpolatorIDs;
    float weight;
    void* textKeys;
    CycleType cycleType;
    float frequency;
    float lastTime;
    float startTime;
    float stopTime;
    float lastWeightedTime;
    float lastScaledTime;
    void* owner;
    AnimState state;
};

class NiControllerManager {
public:
    static NiControllerManager* GetNiControllerManager(const NiObjectNET* object) throw();
    NiControllerSequence* GetSequenceByName(const BSFixedString& name) throw();
};

class BSTempEffect : public NiRefObject {
    RESERVED_VIRTUAL(002) RESERVED_VIRTUAL(003) RESERVED_VIRTUAL(004)
    RESERVED_VIRTUAL(005) RESERVED_VIRTUAL(006) RESERVED_VIRTUAL(007) RESERVED_VIRTUAL(008) RESERVED_VIRTUAL(009)
    RESERVED_VIRTUAL(010) RESERVED_VIRTUAL(011) RESERVED_VIRTUAL(012) RESERVED_VIRTUAL(013) RESERVED_VIRTUAL(014)
    RESERVED_VIRTUAL(015) RESERVED_VIRTUAL(016) RESERVED_VIRTUAL(017) RESERVED_VIRTUAL(018) RESERVED_VIRTUAL(019)
    RESERVED_VIRTUAL(020) RESERVED_VIRTUAL(021) RESERVED_VIRTUAL(022) RESERVED_VIRTUAL(023) RESERVED_VIRTUAL(024)
    RESERVED_VIRTUAL(025) RESERVED_VIRTUAL(026) RESERVED_VIRTUAL(027) RESERVED_VIRTUAL(028) RESERVED_VIRTUAL(029)
    RESERVED_VIRTUAL(030) RESERVED_VIRTUAL(031) RESERVED_VIRTUAL(032) RESERVED_VIRTUAL(033) RESERVED_VIRTUAL(034)
    RESERVED_VIRTUAL(035) RESERVED_VIRTUAL(036) RESERVED_VIRTUAL(037) RESERVED_VIRTUAL(038) RESERVED_VIRTUAL(039)
    RESERVED_VIRTUAL(040) RESERVED_VIRTUAL(041) RESERVED_VIRTUAL(042)

public:
    virtual bool Update(float timeDelta) throw();

private:
    RESERVED_VIRTUAL(044) RESERVED_VIRTUAL(045) RESERVED_VIRTUAL(046) RESERVED_VIRTUAL(047) RESERVED_VIRTUAL(048)
    RESERVED_VIRTUAL(049) RESERVED_VIRTUAL(050) RESERVED_VIRTUAL(051)

protected:
    float lifetime;
    TESObjectCELL* cell;
    float age;
    bool initialized;
    unsigned int effectID;
};

class ReferenceEffect : public BSTempEffect {
    RESERVED_VIRTUAL(052) RESERVED_VIRTUAL(053) RESERVED_VIRTUAL(054) RESERVED_VIRTUAL(055) RESERVED_VIRTUAL(056)
    RESERVED_VIRTUAL(057) RESERVED_VIRTUAL(058) RESERVED_VIRTUAL(059) RESERVED_VIRTUAL(060) RESERVED_VIRTUAL(061)
    RESERVED_VIRTUAL(062) RESERVED_VIRTUAL(063)

public:
    bool Update(float timeDelta) throw() override;
    bool CheckAge() const throw();
    virtual void UpdatePosition() throw();

protected:
    ReferenceEffectController* controller;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::Handle target;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::Handle aimAtTarget;
    bool finished;
};

struct NiMatrix3 {
    NiPoint3 xAxis;
    NiPoint3 yAxis;
    NiPoint3 zAxis;
};

struct RefAttachTechniqueInput {
    virtual ~RefAttachTechniqueInput();

    NiMatrix3 rotation;
    NiPoint3 translation;
    NiAVObject* attachRoot;
    NiAVObject* attachObject;
};

class BGSSaveFormBuffer;

class BGSLoadGameSubBuffer {
    BGSSaveFormBuffer* buffer;
};

// src: PC_PDB_2019 0x140c74c00
class ModelReferenceEffect : public ReferenceEffect,
                             public SimpleAnimationGraphManagerHolder,
                             public BSTEventSink<BSAnimationGraphEvent> {
public:
    virtual ~ModelReferenceEffect();
    bool Update(float afTimeDelta) throw() override;

protected:
    bool CheckArtReady() throw();

private:
    RefAttachTechniqueInput HitEffectArtData;
    BGSLoadGameSubBuffer LoadedDataSubBuffer;
    BGSArtObject* pArtObject;
    NiPointer<BGSArtObjectCloneTask> spCloneTask;
    NiPointer<NiAVObject> spArtObject3D;
    enum FlagBit {
        kSentStopEvent = 2,
        kArtFinished
    };

    bool IsFlagSet(FlagBit bit) const { return (uiFlags >> bit) & 1u; }
    void SetFlag(FlagBit bit) { uiFlags |= 1u << bit; }

    unsigned int uiFlags;
};

#undef RESERVED_VIRTUAL

extern SettingT<GameSettingCollection> fModelReferenceEffectMaxWaitTime;
extern const BSFixedString FixedStrings_strStopEffect;

// The hit-effect sequence name is initialized on its first use.
extern BSFixedString name_f;
extern unsigned int DAT_145a6aaf8;
void Update_17_destroy_name();

// src: PC_PDB_2019 0x140c74c00
bool ModelReferenceEffect::Update(float afTimeDelta) throw()
{
    NiPointer<TESObjectREFR> sptarget;
    {
        NiPointer<TESObjectREFR> resolvedTarget;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(target, resolvedTarget);
        sptarget = std::move(resolvedTarget);
    }
    const bool hasAttachRoot = (sptarget.get() && sptarget->Get3D()) ||
                               (controller && controller->GetAttachRoot());

    if (uiFlags &&
        (!sptarget.get() || !hasAttachRoot))
        return false;

    if (!CheckArtReady())
        return true;

    if (!ReferenceEffect::Update(afTimeDelta))
        return false;

    finished = CheckAge() || !controller;
    bool keepUpdating = true;

    if (spArtObject3D.get()) {
        UpdatePosition();
        BSAnimationUpdateData updateData(afTimeDelta);
        if (!UpdateAnimationGraphManager(updateData)) {
            NiControllerManager* manager =
                NiControllerManager::GetNiControllerManager(spArtObject3D.get());
            if (manager) {
                const unsigned int nameInitialized = 1;
                if (!(DAT_145a6aaf8 & nameInitialized)) {
                    const char* sequenceName = "SpecialIdle_HitEffect";
                    DAT_145a6aaf8 |= nameInitialized;
                    new (&name_f) BSFixedString(sequenceName);
                    atexit(Update_17_destroy_name);
                }

                NiControllerSequence* sequence = manager->GetSequenceByName(name_f);
                if (sequence && !(sequence->startTime >= sequence->stopTime) &&
                    sequence->state != NiControllerSequence::kInactive &&
                    (sequence->cycleType == NiControllerSequence::kClamp || finished)) {
                    finished = true;
                    sequence->Deactivate(0.0f, false);
                    lifetime = age;
                }
            }
        }
    }

    if (finished && (CheckAge() || !controller)) {
        if (!IsFlagSet(kSentStopEvent)) {
            if (NotifyAnimationGraphImpl(FixedStrings_strStopEffect)) {
                const float stopTime = age;
                SetFlag(kSentStopEvent);
                lifetime = stopTime;
            } else {
                SetFlag(kArtFinished);
            }
        } else if (!(fModelReferenceEffectMaxWaitTime.uValue.f + lifetime >= age)) {
            SetFlag(kArtFinished);
        }

        if (IsFlagSet(kArtFinished))
            keepUpdating = false;
    }
    return keepUpdating;
}
}   // namespace f4m_140c74c00
#pragma pop_macro("RESERVED_VIRTUAL")

// @f4 0x140c757b0
// ModelReferenceEffect::UpdateParentCell   modelreferenceeffect.cpp:248
namespace f4m_140c757c0 {
// Updates the parent cell as any reference effect does, unless bit 0 of the byte at +0xD0 is set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (NiAVObject)
class NiAVObject;

// src: RTTI (NiObject)
// src: RTTI (ReferenceEffect; base BSTempEffect)
class ReferenceEffect : public NiObject
{
public:
    void ReferenceEffect_UpdateParentCell(NiAVObject* root);   // the reference effect's own update
};

// src: RTTI (ModelReferenceEffect)
class ModelReferenceEffect : public ReferenceEffect
{
public:
    void ModelReferenceEffect_UpdateParentCell(NiAVObject* root);

    unsigned char unknown010[0xC0];
    uint8_t unknown0D0;   // 0D0
};

void ModelReferenceEffect::ModelReferenceEffect_UpdateParentCell(NiAVObject* root)
{
    if (!(unknown0D0 & 1))
        ReferenceEffect::ReferenceEffect_UpdateParentCell(root);
}
}   // namespace f4m_140c757c0

// @f4 0x140c757d0
// ModelReferenceEffect::GetAttachRoot   modelreferenceeffect.cpp:377
namespace f4m_140c757e0 {
// The root to attach to: the object at +0x78 when there is one, otherwise the reference effect's own.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (NiAVObject)
class NiAVObject;

// src: RTTI (NiObject)
// src: RTTI (ReferenceEffect; base BSTempEffect)
class ReferenceEffect : public NiObject
{
public:
    NiAVObject* ReferenceEffect_GetAttachRoot();   // the reference effect's own root
};

// src: RTTI (ModelReferenceEffect)
class ModelReferenceEffect : public ReferenceEffect
{
public:
    NiAVObject* ModelReferenceEffect_GetAttachRoot();

    unsigned char unknown010[0x68];
    NiAVObject* unknown078;   // 078
};

NiAVObject* ModelReferenceEffect::ModelReferenceEffect_GetAttachRoot()
{
    if (unknown078)
        return unknown078;
    return ReferenceEffect::ReferenceEffect_GetAttachRoot();
}
}   // namespace f4m_140c757e0

// @f4 0x140c757f0
// ModelReferenceEffect::SaveGame   modelreferenceeffect.cpp:574
namespace f4m_140c75800 {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019
class NiControllerManager;
class BGSSaveGameBuffer;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    static void SaveControllerManager(NiControllerManager* apManager, BGSSaveGameBuffer* apSaveGameBuffer, float afTime);
};

class HandleManager;

// src: PC_PDB_2019 (NiPointer<T>; released explicitly here)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<T, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPointer);
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: reasoned name (a looked-up pointer that holds one handle reference)
template <class T>
struct HandlePointer
{
    T* m_pointer;
};

// src: reasoned name (resolves a handle to a counted pointer)
template <class T>
inline HandlePointer<T> LookupHandle(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
{
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > handle = arHandle;
    NiPointer<T> sppointer;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, sppointer);
    HandlePointer<T> result;
    result.m_pointer = sppointer.m_pObject;
    return result;
}

// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    uint8_t GetVersion() const;
    uint32_t StartVariableSizedValue();
    void SaveVariableSizedValue(uint32_t auiSize, uint32_t auiPosition);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    // writes count copies of a value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 8) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                const T copy = aValue;
                const uint32_t uiSize = m_size + sizeof(T);
                if (uiSize > m_capacity)
                    ExpandBuffer(uiSize);
                *(T*)(m_buffer + m_size) = copy;
                m_size = uiSize;
            }
        }
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

class NiAVObject;
class NiObjectNET;
class BGSArtObject;

// src: PC_PDB_2019
class NiControllerManager
{
public:
    static NiControllerManager* GetNiControllerManager(const NiObjectNET* apObject);
};

// src: PC_PDB_2019 (NiPointer<NiAVObject>)
struct NiAVObjectPointer
{
    NiAVObject* m_pObject;
};

// src: PC_PDB_2019
class BGSSaveLoadGame
{
public:
    // src: reasoned name (flag bit 2 of the save/load manager)
    bool GetSaveAnimationGraphs() const { return (m_flags >> 2) & 1; }

    uint8_t pad000[0x360];
    uint32_t m_flags;       // 360
};

extern BGSSaveLoadGame* pSaveLoadGame;  // the save/load manager

// src: PC_PDB_2019
class IAnimationStreamWrite
{
public:
    virtual ~IAnimationStreamWrite() {}
};

// src: PC_PDB_2019
class AnimationStreamSaveGame : public IAnimationStreamWrite
{
public:
    AnimationStreamSaveGame(BGSSaveGameBuffer* apSaveGameBuffer) : pSaveGameBuffer(apSaveGameBuffer) {}
    virtual ~AnimationStreamSaveGame();

    BGSSaveGameBuffer* pSaveGameBuffer;     // 08
};

// src: PC_PDB_2019
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();

    bool SaveAnimationGraphManager(IAnimationStreamWrite& arStream, bool abSaveAll) const;
};

// src: PC_PDB_2019
class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder
{
public:
    uint8_t pad08[0x18 - 0x08];
};

// src: PC_PDB_2019 (BSTEventSink<BSAnimationGraphEvent>)
class AnimationGraphEventSink
{
public:
    virtual ~AnimationGraphEventSink();
};

// src: PC_PDB_2019 (vtable slots from the code)
class BSTempEffect
{
public:
    virtual ~BSTempEffect();
    virtual void vt01();
    virtual void vt02();
    virtual void vt03();
    virtual void vt04();
    virtual void vt05();
    virtual void vt06();
    virtual void vt07();
    virtual void vt08();
    virtual void vt09();
    virtual void vt10();
    virtual void vt11();
    virtual void vt12();
    virtual void vt13();
    virtual void vt14();
    virtual void vt15();
    virtual void vt16();
    virtual void vt17();
    virtual void vt18();
    virtual void vt19();
    virtual void vt20();
    virtual void vt21();
    virtual void vt22();
    virtual void vt23();
    virtual void vt24();
    virtual void vt25();
    virtual void vt26();
    virtual void vt27();
    virtual void vt28();
    virtual void vt29();
    virtual void vt30();
    virtual void vt31();
    virtual void vt32();
    virtual void vt33();
    virtual void vt34();
    virtual void vt35();
    virtual void vt36();
    virtual void vt37();
    virtual void vt38();
    virtual void vt39();
    virtual void vt40();
    virtual void vt41();
    virtual void vt42();
    virtual void vt43();
    virtual void vt44();
    virtual void vt45();
    virtual void vt46();
    virtual void vt47();
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);    // slot 48

    uint8_t pad08[0x30 - 0x08];
};

// src: PC_PDB_2019
class ReferenceEffect : public BSTempEffect
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    uint8_t pad30[0x48 - 0x30];
};

// src: PC_PDB_2019
class ModelReferenceEffect : public ReferenceEffect, public SimpleAnimationGraphManagerHolder, public AnimationGraphEventSink
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    uint8_t HitEffectArtData[0xb0 - 0x68];      // 68 RefAttachTechniqueInput
    void* LoadedDataSubBuffer;                  // b0 BGSLoadGameSubBuffer
    BGSArtObject* pArtObject;                   // b8
    void* spCloneTask;                          // c0 NiPointer<BGSArtObjectCloneTask>
    NiAVObjectPointer spArtObject3D;            // c8
    uint32_t uiFlags;                           // d0
};

// src: PC_PDB_2019 0x140c75800
void ModelReferenceEffect::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    ReferenceEffect::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveFormID((const TESForm*)pArtObject, 0);
    NiControllerManager* pmanager = NiControllerManager::GetNiControllerManager((const NiObjectNET*)spArtObject3D.m_pObject);
    if (apSaveGameBuffer) {
        __declspec(align(8)) char saveStreamStorage[sizeof(AnimationStreamSaveGame)];
        AnimationStreamSaveGame* saveStream = new (saveStreamStorage) AnimationStreamSaveGame(apSaveGameBuffer);
        const uint8_t ucversion = apSaveGameBuffer->GetVersion();
        apSaveGameBuffer->Write(ucversion);
        const uint32_t uistart = apSaveGameBuffer->StartVariableSizedValue();
        const uint32_t uiposition = apSaveGameBuffer->m_size;
        if (!SaveAnimationGraphManager(*saveStream, pSaveLoadGame->GetSaveAnimationGraphs()))
            TESObjectREFR::SaveControllerManager(pmanager, apSaveGameBuffer, -1.0f);
        apSaveGameBuffer->SaveVariableSizedValue(apSaveGameBuffer->m_size - uiposition, uistart);
        saveStream->AnimationStreamSaveGame::~AnimationStreamSaveGame();
    }
    const uint32_t uisaveFlags = uiFlags & ~0x10;
    apSaveGameBuffer->Write(uisaveFlags);
}
}   // namespace f4m_140c75800

// @f4 0x140c75a70
// ModelReferenceEffect::ProcessEvent   modelreferenceeffect.cpp:673
namespace f4m_140c75a80 {
extern "C" void* FixedStrings_strEndAnim;

struct FUN_140c75a80_Sub {
    void** vtable;
};

struct FUN_140c75a80_Obj {
    uint8_t unk00[0x70];
    uint32_t flags;
};

extern "C" int32_t ModelReferenceEffect_ProcessEvent(FUN_140c75a80_Obj* self, uint8_t* param)
{
    FUN_140c75a80_Sub* sub = *reinterpret_cast<FUN_140c75a80_Sub**>(reinterpret_cast<uint8_t*>(self) - 0x30);
    if (sub != nullptr) {
        void** vtable = sub->vtable;
        typedef void (*Fn)(FUN_140c75a80_Sub*, uint8_t*);
        Fn fn = reinterpret_cast<Fn>(vtable[1]);
        fn(sub, param + 8);
    }
    if (*reinterpret_cast<void**>(param + 8) == FixedStrings_strEndAnim) {
        self->flags |= 8;
    }
    return 0;
}
}   // namespace f4m_140c75a80

// @f4 0x140c75ac0
// ModelReferenceEffect::GetAttached   modelreferenceeffect.cpp:688
namespace f4m_140c75ad0 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskDwordAtD0By1(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[52]) & 0x1;
}
}   // namespace f4m_140c75ad0

// @f4 0x140c75ad0
// ModelReferenceEffect::DetachImpl   modelreferenceeffect.cpp:134
namespace f4m_140c75ae0 {
class NiNode;

class NiAVObject : public NiRefObject
{
public:
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void DetachChild(NiAVObject* apChild);

    void* pad10[3];
    NiNode* m_pkParent;   // 0x28
};

class NiNode : public NiAVObject
{
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

class IOTask
{
public:
    virtual ~IOTask();

    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    unsigned int DecRefCount()
    {
        unsigned int uiCount = _InterlockedDecrement(&iRefCount);
        if (!uiCount)
            delete this;
        return uiCount;
    }

    void* pad08[5];
    long iRefCount;   // 0x30
};

class BGSArtObjectCloneTask : public IOTask
{
};

class IOManager
{
public:
    bool TryCancelTask(IOTask* apTask, void* apUserData);
};

extern IOManager* pIOManager;

class Actor
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    virtual void Unk5C();
    virtual void Unk5D();
    virtual void Unk5E();
    virtual void Unk5F();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk6A();
    virtual void Unk6B();
    virtual void Unk6C();
    virtual void Unk6D();
    virtual void Unk6E();
    virtual void Unk6F();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72();
    virtual void Unk73();
    virtual void Unk74();
    virtual void Unk75();
    virtual void Unk76();
    virtual void Unk77();
    virtual void Unk78();
    virtual void Unk79();
    virtual void Unk7A();
    virtual void Unk7B();
    virtual void Unk7C();
    virtual void Unk7D();
    virtual void Unk7E();
    virtual void Unk7F();
    virtual void Unk80();
    virtual void Unk81();
    virtual void Unk82();
    virtual void Unk83();
    virtual void Unk84();
    virtual void Unk85();
    virtual void Unk86();
    virtual void Unk87();
    virtual void Unk88();
    virtual void Unk89();
    virtual void Unk8A();
    virtual void Unk8B();
    virtual void Unk8C();
    virtual void Unk8D();
    virtual void Unk8E();
    virtual void Unk8F();
    virtual void Unk90();
    virtual void Unk91();
    virtual void Unk92();
    virtual void Unk93();
    virtual void Unk94();
    virtual void Unk95();
    virtual void Unk96();
    virtual void Unk97();
    virtual void Unk98();
    virtual void Unk99();
    virtual void Unk9A();
    virtual void Unk9B();
    virtual void Unk9C();
    virtual void Unk9D();
    virtual void Unk9E();
    virtual void Unk9F();
    virtual void Unk_A0();
};

struct RefAttachTechniqueInput
{
    virtual ~RefAttachTechniqueInput();
    virtual void Clear();

    void* pad08[8];
};

class BGSAttachTechniques
{
public:
    static bool DetachItem(RefAttachTechniqueInput& arInput);
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();

protected:
    void ClearAnimationGraphManager();
};

class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder
{
protected:
    void ClearAnimationLoadingTask();

    void* pad08[2];
};

class BGSLoadGameSubBuffer
{
public:
    char* pBuffer;
};

class BGSArtObject;

class ReferenceEffect
{
public:
    virtual ~ReferenceEffect();

    Actor* GetTargetActor();

    void* pad08[8];
};

class ModelReferenceEffect : public ReferenceEffect, public SimpleAnimationGraphManagerHolder
{
protected:
    virtual void DetachImpl();

    void* pad60;
    RefAttachTechniqueInput HitEffectArtData;           // 0x68
    BGSLoadGameSubBuffer LoadedDataSubBuffer;           // 0xb0
    BGSArtObject* pArtObject;                           // 0xb8
    NiPointer<BGSArtObjectCloneTask> spCloneTask;       // 0xc0
    NiPointer<NiAVObject> spArtObject3D;                // 0xc8
    unsigned int uiFlags;                               // 0xd0
};

// src: PC_PDB_2019 0x140c75ae0
void ModelReferenceEffect::DetachImpl()
{
    ClearAnimationLoadingTask();
    ClearAnimationGraphManager();

    if (spCloneTask)
        pIOManager->TryCancelTask(spCloneTask, 0);
    spCloneTask = 0;

    if (spArtObject3D)
    {
        if (uiFlags & 1)
        {
            BGSAttachTechniques::DetachItem(HitEffectArtData);
            HitEffectArtData.Clear();
            Actor* pActor = GetTargetActor();
            if (pActor)
                pActor->Unk_A0();
        }
        else if (spArtObject3D->m_pkParent)
        {
            spArtObject3D->m_pkParent->DetachChild(spArtObject3D);
        }
        spArtObject3D = 0;
    }

    char* pBuffer = LoadedDataSubBuffer.pBuffer;
    MemoryManager::Instance().Deallocate(pBuffer, false);
    LoadedDataSubBuffer.pBuffer = 0;
}
}   // namespace f4m_140c75ae0

// @f4 0x140c75e20
// ModelReferenceEffect::DetachHitEffectArt   modelreferenceeffect.cpp:436
namespace f4m_140c75e30 {
extern "C" void BGSAttachTechniques_DetachItem(void* self);
extern "C" void* ReferenceEffect_GetTargetActor(void* self);

struct Sub_140c75e30 {
    void* vtable;
};

struct Obj_140c75e30 {
    uint8_t unk00[0x68];
    Sub_140c75e30 sub68;
};

extern "C" void ModelReferenceEffect_DetachHitEffectArt(Obj_140c75e30* self)
{
    BGSAttachTechniques_DetachItem(&self->sub68);
    Sub_140c75e30* sub = &self->sub68;
    void** vtbl = reinterpret_cast<void**>(sub->vtable);
    reinterpret_cast<void(*)(Sub_140c75e30*)>(vtbl[1])(sub);
    void* result = ReferenceEffect_GetTargetActor(self);
    if (result != nullptr) {
        void** rvtbl = *reinterpret_cast<void***>(result);
        reinterpret_cast<void(*)(void*)>(rvtbl[0xA0])(result);
    }
}
}   // namespace f4m_140c75e30

// @f4 0x140c75e70
// ModelReferenceEffect::SwitchFirstThirdPerson   modelreferenceeffect.cpp:347
namespace f4m_140c75e80 {
class TargetItem;

// Object returned by the actor's slot 178 query.
class TargetSource
{
public:
    virtual ~TargetSource();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual TargetItem* GetItem();
};

// Actor stand-in: only slot 178 is used here.
class Actor
{
public:
    virtual ~Actor();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    virtual void Unk5C();
    virtual void Unk5D();
    virtual void Unk5E();
    virtual void Unk5F();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk6A();
    virtual void Unk6B();
    virtual void Unk6C();
    virtual void Unk6D();
    virtual void Unk6E();
    virtual void Unk6F();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72();
    virtual void Unk73();
    virtual void Unk74();
    virtual void Unk75();
    virtual void Unk76();
    virtual void Unk77();
    virtual void Unk78();
    virtual void Unk79();
    virtual void Unk7A();
    virtual void Unk7B();
    virtual void Unk7C();
    virtual void Unk7D();
    virtual void Unk7E();
    virtual void Unk7F();
    virtual void Unk80();
    virtual void Unk81();
    virtual void Unk82();
    virtual void Unk83();
    virtual void Unk84();
    virtual void Unk85();
    virtual void Unk86();
    virtual void Unk87();
    virtual void Unk88();
    virtual void Unk89();
    virtual void Unk8A();
    virtual void Unk8B();
    virtual void Unk8C();
    virtual void Unk8D();
    virtual void Unk8E();
    virtual void Unk8F();
    virtual void Unk90();
    virtual void Unk91();
    virtual void Unk92();
    virtual void Unk93();
    virtual void Unk94();
    virtual void Unk95();
    virtual void Unk96();
    virtual void Unk97();
    virtual void Unk98();
    virtual void Unk99();
    virtual void Unk9A();
    virtual void Unk9B();
    virtual void Unk9C();
    virtual void Unk9D();
    virtual void Unk9E();
    virtual void Unk9F();
    virtual void UnkA0();
    virtual void UnkA1();
    virtual void UnkA2();
    virtual void UnkA3();
    virtual void UnkA4();
    virtual void UnkA5();
    virtual void UnkA6();
    virtual void UnkA7();
    virtual void UnkA8();
    virtual void UnkA9();
    virtual void UnkAA();
    virtual void UnkAB();
    virtual void UnkAC();
    virtual void UnkAD();
    virtual void UnkAE();
    virtual void UnkAF();
    virtual void UnkB0();
    virtual void UnkB1();
    virtual TargetSource* Unk178();
};

// Listener notified with the stored data and the new item.
class TargetListener
{
public:
    virtual ~TargetListener();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Notify(void* data, TargetItem* item);
};

struct TargetSlot
{
    const void* const* vtable;
    void* data;

    void BSAttachTechniques_AttachTechniqueInput_SetRoot(TargetItem* item);
};

extern Actor* TESObjectREFR_pPlayerRefr;

struct TargetTracker
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    TargetListener* listener;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    TargetSlot slot;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    uint8_t flags;

    Actor* ReferenceEffect_GetTargetActor();
    void ModelReferenceEffect_DetachHitEffectArt();
    void ModelReferenceEffect_AttachHitEffectArt();
    void ModelReferenceEffect_SwitchFirstThirdPerson();
};

// Refreshes the tracked item when the owner actor is the global actor and tells the listener.
void TargetTracker::ModelReferenceEffect_SwitchFirstThirdPerson()
{
    if ((flags & 1) && listener)
    {
        Actor* actor = ReferenceEffect_GetTargetActor();
        if (actor && actor == TESObjectREFR_pPlayerRefr)
        {
            void* data = slot.data;
            ModelReferenceEffect_DetachHitEffectArt();
            TargetItem* item = actor->Unk178()->GetItem();
            slot.BSAttachTechniques_AttachTechniqueInput_SetRoot(item);
            ModelReferenceEffect_AttachHitEffectArt();
            listener->Notify(data, item);
        }
    }
}
}   // namespace f4m_140c75e80

// @f4 0x140c76260
// ModelReferenceEffect::PostChangeAnimationManager   modelreferenceeffect.cpp:621
namespace f4m_140c76270 {
// src: modding community (NiRefObject-style reference count at +8; slot 0 the scalar deleting destructor)
class ModelReferenceNode {
public:
    virtual void DeletingDestructor(uint32_t flags);  // slot 0 (1 frees the memory)

    volatile long refCount;  // 08
};

// src: modding community (an NiPointer to a node, released by hand)
struct ModelReferenceNodePointer {
    ModelReferenceNode* object;

    void Release() throw()
    {
        ModelReferenceNode* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeletingDestructor(1);
        }
    }
};

// src: reasoned layout from this function: the model's interface at +0x48 (slot 4 fills the node)
class ModelReferenceInterface {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual bool v04(ModelReferenceNodePointer* node);
};

// src: reasoned layout from this function: the model the effect refers to
struct ModelReferenceModel {
    uint8_t unk00[0x48];
    ModelReferenceInterface node;   // 48
};

class ModelReferenceEffectBase;
ModelReferenceModel* ReferenceEffect_GetTargetActor(ModelReferenceEffectBase* effect) throw();               // the effect's model
void BSAnimationGraphManager_AddDependentManager(ModelReferenceNode* node, void** first, bool flag) throw();              // applies the first value
void BSAnimationGraphManager_RemoveDependentManager(ModelReferenceNode* node, void** second) throw();                        // applies the second value

// src: RTTI (slot 13 of ModelReferenceEffect's vtable for its base at +0x48); the function's name is not known. Gets
// the model's node and applies each value that is set to it.
void ModelReferenceEffect_PostChangeAnimationManager(void* base, void** first, void** second)
{
    ModelReferenceNodePointer node;
    node.object = 0;
    ModelReferenceModel* model = ReferenceEffect_GetTargetActor(reinterpret_cast<ModelReferenceEffectBase*>(reinterpret_cast<char*>(base) - 0x48));
    if (model && model->node.v04(&node)) {
        if (*first) {
            BSAnimationGraphManager_AddDependentManager(node.object, first, true);
        }
        if (*second) {
            BSAnimationGraphManager_RemoveDependentManager(node.object, second);
        }
    }
    node.Release();
}
}   // namespace f4m_140c76270

// @f4 0x140c76430
// ModelReferenceEffect::SetupAnimEventSinks   modelreferenceeffect.cpp:652
namespace f4m_140c76440 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object3* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x24];
    unsigned char m28; // +0x28
};

struct Object3
{
    uint8_t pad0[0x68];
    unsigned char m68; // +0x68
};

struct Object4
{
    uint8_t pad0[0x38];
    unsigned char m38; // +0x38
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
void* BSTEventSource_RegisterSink(void*, void*);

bool ModelReferenceEffect_SetupAnimEventSinks(Object2* apArg1, Object* apArg2)
{
    Object4* tmp;
    int tmp2;
    if (apArg2->m0 != 0)
    {
        void* value;
        if (((uint8_t*)apArg1 - 0x48) != 0)
        {
            value = &((Object2*)((uint8_t*)apArg1 - 0x10))->m28;
        }
        else
        {
            value = 0;
        }
        BSTEventSource_RegisterSink(&apArg2->m0->m68, value);
        tmp2 = ((Object2*)((uint8_t*)apArg1 - 0x10))->m0;
        tmp = 0;
        BSPointerHandleManagerInterface_GetSmartPointer(&tmp2, &tmp);
        void* value10 = tmp;
        if (tmp != 0)
        {
            Object5* value5 = (Object5*)tmp;
            BSTEventSource_RegisterSink(&apArg2->m0->m68, &tmp->m38);
            Object6* sub = (Object6*)&value5->m20;
            long result4 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
            if (((result4 - 1) & 0x3ff) == 0)
            {
                sub->vf1();
            }
            value10 = value5;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_140c76440

// @f4 0x140c764e0
// ModelReferenceEffect::RestoreLoadedAnimationData   modelreferenceeffect.cpp:694
namespace f4m_140c764f0 {
struct LoadBuffer140c764f0 {
    void** vtbl;                      
    uint8_t unk08[0x20];              
};

struct SubObject140c764f0 {
    uint8_t unk00[0x28];              
};

struct StreamObject140c764f0 {
    void** vtbl;                      
    LoadBuffer140c764f0* buffer;      
};

struct Locals140c764f0 {
    StreamObject140c764f0 stream;     
    LoadBuffer140c764f0 buffer;       
    SubObject140c764f0 sub;           
};

struct Owner140c764f0 {
    uint8_t unk00[0x48];              
    void* stream;                     
    uint8_t unk50[0x60];              
    void* buffer;                     
    uint8_t unkb8[0x10];              
    void* fallback;                   
};

extern "C" {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern float DAT_142c4b1f0;
extern void* DAT_142c56c68[];
extern void* DAT_142c897f8[];
}

void MemoryManager_UpdateInitState(void* allocator, void* state);
void BGSLoadGameBuffer_ctor(LoadBuffer140c764f0* buffer);
void BGSLoadFormData_ctor(SubObject140c764f0* sub);
void BGSLoadGameSubBuffer_CreateLoadFormData(void** slot, LoadBuffer140c764f0* buffer, int flags);
bool IAnimationGraphManagerHolder_LoadAnimationGraphManager(void* stream, StreamObject140c764f0* source);
void* NiControllerManager_GetNiControllerManager(void* handle);
void TESObjectREFR_LoadControllerManager(void* obj, LoadBuffer140c764f0* buffer, float value);
void AnimationStreamLoadGame_dtor(StreamObject140c764f0* stream);
void BGSLoadGameBuffer_dtor(LoadBuffer140c764f0* buffer);

void ModelReferenceEffect_RestoreLoadedAnimationData(Owner140c764f0* owner)
{
    void** bufferSlot = &owner->buffer;

    if (*bufferSlot != 0) {
        Locals140c764f0 locals;
        BGSLoadGameBuffer_ctor(&locals.buffer);
        BGSLoadFormData_ctor(&locals.sub);
        locals.buffer.vtbl = DAT_142c56c68;
        BGSLoadGameSubBuffer_CreateLoadFormData(bufferSlot, &locals.buffer, 0);

        locals.stream.vtbl = DAT_142c897f8;
        locals.stream.buffer = &locals.buffer;
        if (!IAnimationGraphManagerHolder_LoadAnimationGraphManager(&owner->stream, &locals.stream)) {
            void* obj = NiControllerManager_GetNiControllerManager(owner->fallback);
            if (obj != 0)
                TESObjectREFR_LoadControllerManager(obj, &locals.buffer, DAT_142c4b1f0);
        }

        AnimationStreamLoadGame_dtor(&locals.stream);
        BGSLoadGameBuffer_dtor(&locals.buffer);
    }

    void* oldBuffer = *bufferSlot;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(oldBuffer, false);
    *bufferSlot = 0;
}
}   // namespace f4m_140c764f0

// @f4 0x140c765f0
// ModelReferenceEffect::FinishArtReady   modelreferenceeffect.cpp:720
namespace f4m_140c76600 {
uint8_t ModelReferenceEffect_AttachHitEffectArt();
void ModelReferenceEffect_RestoreLoadedAnimationData(char*);
void SimpleAnimationGraphManagerHolder_ClearAnimationLoadingTask(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ModelReferenceEffect_FinishArtReady(char* arg0)
{
    uint8_t result1 = ModelReferenceEffect_AttachHitEffectArt();
    if (result1 != 0) {
        *reinterpret_cast<uint32_t*>((arg0 + 0xD0)) |= 0x1;
    } else {
        *reinterpret_cast<uint32_t*>((arg0 + 0xD0)) &= 0xFFFFFFFE;
    }
    uint8_t value2 = *reinterpret_cast<uint8_t*>((arg0 + 0xD0));
    if ((value2 & 1) == 0) {
        char* value3 = *reinterpret_cast<char**>(arg0);
        (*reinterpret_cast<void (***)(char*)>(arg0))[64](arg0);
    }
    ModelReferenceEffect_RestoreLoadedAnimationData(arg0);
    SimpleAnimationGraphManagerHolder_ClearAnimationLoadingTask((arg0 + 0x48));
    *reinterpret_cast<uint32_t*>((arg0 + 0xD0)) |= 0x10;
}
}   // namespace f4m_140c76600

// @f4 0x140c76660
// <lambda_4f218f1b23441f318d3473eebf876701>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c76670 {
struct Manager_140c76670
{
    char pad000[0x200];
    char registry[0x8];         // 0x200
};

extern Manager_140c76670* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* registry, void* object, uint32_t id);

// Registers the object under the id with the manager's registry; always returns false.
bool lambda_4f218f1b_op_call(const uint32_t* id, void** object)
{
    if (*object)
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0->registry, *object, *id);
    return false;
}
}   // namespace f4m_140c76670

// @f4 0x140c766e0
// <lambda_a3e298d138901d169c3f161c7671c669>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c766f0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_a3e298d1_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c766f0

// @f4 0x140c76760
// <lambda_7c4543fe31c1248019027c680b1963ce>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c76770 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_7c4543fe_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c76770

// @f4 0x140c767f0
// <lambda_0ce778e091c4a03572624053b1641f2f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c76800 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c76800 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c76800 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c76800* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140c76800* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_0ce778e0_op_call(void* context, Entry140c76800** item)
{
    EntryManager140c76800* manager = DAT_1438ccfd0;
    Entry140c76800* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c76800

// @f4 0x140c76840
// <lambda_0ce778e091c4a03572624053b1641f2f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c76850 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_0ce778e0(ManagedObject* const& object)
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
}   // namespace f4m_140c76850

// @f4 0x140c768c0
// <lambda_ecf1c6c7723aadd9d4d40017008f3082>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c768d0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_ecf1c6c7_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c768d0

// @f4 0x140c768e0
// <lambda_ecf1c6c7723aadd9d4d40017008f3082>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c768f0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_ecf1c6c7(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c768f0

// @f4 0x140c76910
// <lambda_c1ca08a1363b6be163495afe81254202>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c76920 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c76920 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c76920 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c76920* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140c76920* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_c1ca08a1_op_call(void* context, Entry140c76920** item)
{
    EntryManager140c76920* manager = DAT_1458cd0a0;
    Entry140c76920* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c76920

// @f4 0x140c76960
// <lambda_c1ca08a1363b6be163495afe81254202>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c76970 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c1ca08a1(ManagedObject* const& object)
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
}   // namespace f4m_140c76970

// @f4 0x140c76a00
// BSVisit::TraverseScenegraphAVObjects<`anonymous namespace'::SetAlwaysDrawFunctor>   bsnodevisitation.h:394
namespace f4m_140c76a10 {
struct Node_140c76a10;
struct Object_140c76a10;

struct Vtable_140c76a10 {
    void* unk00;                                    
    void* unk08;                                    
    void* unk10;                                    
    void* unk18;                                    
    Node_140c76a10* (*unk20)(Object_140c76a10*);   
};

struct Object_140c76a10 {
    Vtable_140c76a10* vtable;       
    uint8_t unk08[0xb4];            
    float unkbc;                    
    uint8_t unkc0[0x48];            
    uint64_t unk108;                
};

struct Node_140c76a10 {
    uint8_t unk00[0x128];           
    Object_140c76a10** children;    
    uint16_t capacity;              
    uint16_t count;                 
};

int BSVisit_TraverseScenegraphAVObjects(Object_140c76a10* object, void* visitor)
{
    int result = 0;
    if (object) {
        object->unk108 |= 0x800;
        Vtable_140c76a10* vtable = (&object->vtable)[0];
        object->unkbc = 1.0f;
        Node_140c76a10* node = vtable->unk20(object);
        if (node) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_140c76a10* child = node->children[i];
                result = BSVisit_TraverseScenegraphAVObjects(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_140c76a10

// @f4 0x140c76ad0
// ConcreteTempEffectFactory<ModelReferenceEffect,9>::ConcreteTempEffectFactory<ModelReferenceEffect,9>   bstempeffect.h:89
namespace f4m_140c76ae0 {
void ITempEffectFactory_RegisterFactory(uint8_t kind, void* object);
extern char DAT_142d30a20[];

// src: reasoned name (a constructor body written out: stores the vtable DAT_142d30a20, then registers the object with
// ITempEffectFactory_RegisterFactory under kind 9).
void** ConcreteTempEffectFactory_ctor(void** object)
{
    object[0] = DAT_142d30a20;
    ITempEffectFactory_RegisterFactory(9, object);
    return object;
}
}   // namespace f4m_140c76ae0

// @f4 0x140c76b00
// ConcreteTempEffectFactory<ModelReferenceEffect,9>::~ConcreteTempEffectFactory<ModelReferenceEffect,9>   bstempeffect.h:96
namespace f4m_140c76b10 {
uint64_t ITempEffectFactory_UnregisterFactory(uint8_t);

extern unsigned char DAT_142d30a20[];
extern unsigned char DAT_142c5afb8[];

uint64_t ConcreteTempEffectFactory_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d30a20);
    ITempEffectFactory_UnregisterFactory(9);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c5afb8);
    return reinterpret_cast<uintptr_t>(DAT_142c5afb8);
}
}   // namespace f4m_140c76b10

// @f4 0x140c76b30
// NiPointer<BGSArtObjectCloneTask>::operator==   nismartpointer.h:167
namespace f4m_140c76b68 {
class TESObjectCELL;
class TESObjectREFR;
class ReferenceEffectController;

// src: modding community, temporary effect base layout
class BSTempEffect : public NiRefObject
{
public:
    float lifetime;
    TESObjectCELL* cell;
    float age;
    bool initialized;
    uint32_t effectID;
};

// src: PC_PDB_2019 0x140c76b68
class ReferenceEffect : public BSTempEffect
{
public:
    ReferenceEffect();
    ReferenceEffectController* pController;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hAimAtTarget;
    bool bFinished;
    bool bOwnController;
};

static_assert(sizeof(ReferenceEffect) == 72, "ReferenceEffect size");

// src: RTTI
class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder
{
public:
    SimpleAnimationGraphManagerHolder();
};

// src: RTTI ModelReferenceEffect
class ModelReferenceEffect : public ReferenceEffect, public SimpleAnimationGraphManagerHolder
{
public:
    ModelReferenceEffect();
    virtual ~ModelReferenceEffect();
};

// Construction emits the secondary destructor thunk for the graph holder.
ModelReferenceEffect::ModelReferenceEffect()
{
}
}   // namespace f4m_140c76b68

// @f4 0x140c76b40
// `anonymous namespace'::SetAlwaysDrawFunctor::operator()   modelreferenceeffect.cpp:451
namespace f4m_140c76b74 {
struct ModelReferenceEffectPrimaryBase_140c76b74 {
    virtual ~ModelReferenceEffectPrimaryBase_140c76b74();
    char pad[0x58];
};

struct ModelReferenceEffectSecondaryBase_140c76b74 {
    virtual ~ModelReferenceEffectSecondaryBase_140c76b74();
};

class ModelReferenceEffect : public ModelReferenceEffectPrimaryBase_140c76b74, public ModelReferenceEffectSecondaryBase_140c76b74 {
public:
    // src: RTTI 0x140c76b74
    virtual ~ModelReferenceEffect();
};


template <class T>
void InstantiateVtable_140c76b74() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140c76b74<ModelReferenceEffect>();
}   // namespace f4m_140c76b74

// @f4 0x140c76b70
// ConcreteTempEffectFactory<ModelReferenceEffect,9>::`scalar deleting destructor'
namespace f4m_140c76b80 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c5afb8[];
extern unsigned char DAT_142d30a20[];
extern unsigned char DAT_1438cc980[];
void* ITempEffectFactory_UnregisterFactory(unsigned char, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* ConcreteTempEffectFactory_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d30a20;
    ITempEffectFactory_UnregisterFactory(9, apArg2);
    apArg1->m0 = DAT_142c5afb8;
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
}   // namespace f4m_140c76b80

// @f4 0x140c76be0
// ModelReferenceEffect::`scalar deleting destructor'
namespace f4m_140c76bf0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ModelReferenceEffect;

void ModelReferenceEffect_dtor(ModelReferenceEffect* object);  // ModelReferenceEffect's destructor

// src: RTTI (slot 0 of ModelReferenceEffect's vtable, .?AVModelReferenceEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ModelReferenceEffect* object, unsigned int flags)
{
    ModelReferenceEffect_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c76bf0

// @f4 0x140c76c40
// ConcreteTempEffectFactory<ModelReferenceEffect,9>::Create   bstempeffect.h:104
namespace f4m_140c76c50 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void ModelReferenceEffect_ctor(void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void ConcreteTempEffectFactory_Create()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_Allocate(DAT_1438cc980, 216, 0, 0);
    if (result != 0) {
        ModelReferenceEffect_ctor(result);
    }
}
}   // namespace f4m_140c76c50

// @f4 0x140c76ca0
// ReferenceEffect::GetClearWhenCellIsUnloaded   referenceeffect.h:139
namespace f4m_140c76cb0 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool ReferenceEffect_GetClearWhenCellIsUnloaded(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x30));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        return (*reinterpret_cast<bool (***)(char*)>(value1))[22](value1);
    }
    return true;
}
}   // namespace f4m_140c76cb0

// @f4 0x140c76cc0
// ReferenceEffect::GetManagerHandlesSaveLoad   referenceeffect.h:111
namespace f4m_140c76cd0 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool ReferenceEffect_GetManagerHandlesSaveLoad(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x30));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        return (*reinterpret_cast<bool (***)(char*)>(value1))[14](value1);
    }
    return true;
}
}   // namespace f4m_140c76cd0

// @f4 0x140c76ce0
// ModelReferenceEffect::GetRTTI   modelreferenceeffect.h:62
namespace f4m_140c76cf0 {
struct NiRTTI;
extern const NiRTTI ModelReferenceEffect_ms_RTTI;

class ModelReferenceEffect {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* ModelReferenceEffect::GetRTTI() const
{
    return &ModelReferenceEffect_ms_RTTI;
}
}   // namespace f4m_140c76cf0

// @f4 0x140c76cf0
// ModelReferenceEffect::GetType   modelreferenceeffect.h:77
namespace f4m_140c76d00 {
class ModelReferenceEffect;

unsigned int ModelReferenceEffect_GetType(const ModelReferenceEffect*)
{
    return 0x9u;
}
}   // namespace f4m_140c76d00

// @f4 0x140c76d00
// ModelReferenceEffect::IsFlagSet   modelreferenceeffect.h:97
namespace f4m_140c76d10 {
// src: REASONED tests whether any selected bits of the field are set.
bool DwordAtD0HasMaskBits(const uint32_t* fields, uint32_t mask) {
    return (fields[52] & mask) != 0;
}
}   // namespace f4m_140c76d10

// @f4 0x140c76d10
// FixedStrings::QEndAnim   globalfunc.h:620
namespace f4m_140c76d20 {
extern char FixedStrings_strEndAnim;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QEndAnim() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QEndAnim() const
{
    return &FixedStrings_strEndAnim;
}
}   // namespace f4m_140c76d20

// @f4 0x140c76d20
// FixedStrings::QStopEffect   globalfunc.h:621
namespace f4m_140c76d30 {
extern char FixedStrings_strStopEffect;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QStopEffect() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QStopEffect() const
{
    return &FixedStrings_strStopEffect;
}
}   // namespace f4m_140c76d30

// @f4 0x140c76d30
// ReferenceEffect::QTarget   referenceeffect.h:116
namespace f4m_140c76d40 {
// ReferenceEffect_QTarget: returns the 32-bit handle at +0x38 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_140c76d40 {
    Handle_140c76d40(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_140c76d40 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint32_t handle;  // 38

    Handle_140c76d40 ReferenceEffect_QTarget();
};

Handle_140c76d40 Object_140c76d40::ReferenceEffect_QTarget()
{
    return Handle_140c76d40(handle);
}
}   // namespace f4m_140c76d40

// @f4 0x140c76d40
// BGSArtObjectCloneTask::SetFlag   bgsartobject.h:105
namespace f4m_140c76d50 {
// An object with 32-bit flags at +0xc8.  src: reasoned name
struct Flags {
    char unknown000[0xc8];
    uint32_t bits;

    void BGSArtObjectCloneTask_SetFlag(uint32_t mask, bool on);
};

// Sets or clears the masked flags.
void Flags::BGSArtObjectCloneTask_SetFlag(uint32_t mask, bool on)
{
    if (on)
        bits |= mask;
    else
        bits &= ~mask;
}
}   // namespace f4m_140c76d50

// @f4 0x140c76d60
// ModelReferenceEffect::SetFlag   modelreferenceeffect.h:98
namespace f4m_140c76d70 {
// An object with 32-bit flags at +0xd0.  src: reasoned name
struct Flags {
    char unknown000[0xd0];
    uint32_t bits;

    void ModelReferenceEffect_SetFlag(uint32_t mask, bool on);
};

// Sets or clears the masked flags.
void Flags::ModelReferenceEffect_SetFlag(uint32_t mask, bool on)
{
    if (on)
        bits |= mask;
    else
        bits &= ~mask;
}
}   // namespace f4m_140c76d70

// @f4 0x142a97100
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a97110 {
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
}   // namespace f4m_142a97110

// @f4 0x142a97130
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a97140 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a97140

// @f4 0x142a97140
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a97150 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a97150

// @f4 0x142a97150
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a97160 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a97160

// @f4 0x142a97160
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a97170 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a97170

// @f4 0x142a97170
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a97180 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a97180

// @f4 0x142a97180
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a97190 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a97190

// @f4 0x142a97190
// `dynamic initializer for 'ModelReferenceEffect::ms_RTTI''   modelreferenceeffect.cpp:65
namespace f4m_142a971a0 {
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t ModelReferenceEffect_ms_RTTI;
extern uint8_t ReferenceEffect_ms_RTTI;
}

// src: string ModelReferenceEffect; registers this Gamebryo type.
void RegisterType_ModelReferenceEffect()
{
    NiRTTI_ctor(&ModelReferenceEffect_ms_RTTI, "ModelReferenceEffect", &ReferenceEffect_ms_RTTI);
}
}   // namespace f4m_142a971a0

// @f4 0x142a971b0
// BSAttachTechniques::`dynamic initializer for 'AttachTechniqueM''   bsattachtechniques.h:86
namespace f4m_142a971c0 {
void BSAttachTechniques_destroy_AttachTechniqueM();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void BSAttachTechniques_init_AttachTechniqueM()
{
    atexit_f(BSAttachTechniques_destroy_AttachTechniqueM);
}
}   // namespace f4m_142a971c0

// @f4 0x142a971c0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a971d0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a971d0

// @f4 0x142a971e0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a971f0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a971f0

// @f4 0x142a97200
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a97210 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a97210

// @f4 0x142a97210
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a97220 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a97220

// @f4 0x142a97230
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a97240 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a97240

// @f4 0x142a97250
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a97260 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a97260

// @f4 0x142a97270
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a97280 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a97280

// @f4 0x142a97290
// `anonymous namespace'::`dynamic initializer for 'sDefaultMagicModelEffectFactory''   modelreferenceeffect.cpp:62
namespace f4m_142a972a0 {
extern unsigned char sDefaultMagicModelEffectFactory_f[];
void ITempEffectFactory_RegisterFactory(unsigned char, void*);
void atexit_f(void (*)());
void destroy_sDefaultMagicModelEffectFactory();

void init_sDefaultMagicModelEffectFactory()
{
    ITempEffectFactory_RegisterFactory(9, sDefaultMagicModelEffectFactory_f);
    atexit_f(destroy_sDefaultMagicModelEffectFactory);
}
}   // namespace f4m_142a972a0

// @f4 0x142a972c0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a972d0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a6aad4;
extern float DAT_145a6aad8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a6aad4 = fBS2HkScaleSC_f;
	DAT_145a6aad8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a972d0

// @f4 0x142a972f0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a97300 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a6aac4;
extern float DAT_145a6aac8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a6aac4 = fHk2BSScaleSC;
	DAT_145a6aac8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a97300

// @f4 0x142bd57b0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd57c0 {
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
void DestroyNiPtrArray_142bd57c0() {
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
}   // namespace f4m_142bd57c0

// @f4 0x142bd5810
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd5820 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd5820

// @f4 0x142bd5820
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bd5830 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd5830

// @f4 0x142bd5830
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd5840 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd5840

// @f4 0x142bd5840
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bd5850 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bd5850

// @f4 0x142bd5850
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd5860 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bd5860

// @f4 0x142bd5860
// BSAttachTechniques::`dynamic atexit destructor for 'AttachTechniqueM''
namespace f4m_142bd5870 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1437871b8;
void BSTScatterTableBase_dtor(void *object);

void BSAttachTechniques_destroy_AttachTechniqueM() { BSTScatterTableBase_dtor(&DAT_1437871b8); }
}   // namespace f4m_142bd5870

// @f4 0x142bd5870
// `ModelReferenceEffect::Update'::`17'::`dynamic atexit destructor for 'name''
namespace f4m_142bd5880 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char name_f;
void BSFixedString_dtor(void *object);

void Update_17_destroy_name() { BSFixedString_dtor(&name_f); }
}   // namespace f4m_142bd5880

// @f4 0x142bd5880
// `ModelReferenceEffect::CheckArtReady'::`21'::`dynamic atexit destructor for 'name''
namespace f4m_142bd5890 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char name_2;
void BSFixedString_dtor(void *object);

void CheckArtReady_21_destroy_name() { BSFixedString_dtor(&name_2); }
}   // namespace f4m_142bd5890

// @f4 0x142bd5890
// `anonymous namespace'::`dynamic atexit destructor for 'sDefaultMagicModelEffectFactory''
namespace f4m_142bd58a0 {
extern unsigned char DAT_142c5afb8[];
extern unsigned char DAT_142d30a20[];
extern void* sDefaultMagicModelEffectFactory_f;
void ITempEffectFactory_UnregisterFactory(unsigned char);

void* destroy_sDefaultMagicModelEffectFactory()
{
    sDefaultMagicModelEffectFactory_f = DAT_142d30a20;
    ITempEffectFactory_UnregisterFactory(9);
    sDefaultMagicModelEffectFactory_f = DAT_142c5afb8;
    return DAT_142c5afb8;
}
}   // namespace f4m_142bd58a0

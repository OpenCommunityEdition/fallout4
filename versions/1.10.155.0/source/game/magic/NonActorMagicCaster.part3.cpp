#include "f4_common.h"
#include "MemoryManager.h"
#include "BSExtraData.h"
#include "NiAVObject.h"
#include "TESObjectREFR.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140c772a0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c772b0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c772b0

// @f4 0x140c772f0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c77300 {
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
}   // namespace f4m_140c77300

// @f4 0x140c77340
// NonActorMagicCaster::~NonActorMagicCaster   nonactormagiccaster.cpp:160
namespace f4m_140c77350 {
extern "C" void NonActorMagicCaster_Manager_Remove(void* a1, void* a2);
extern "C" void ExtraMagicCaster_dtor(void* a1);

extern char DAT_142c52b88;
extern void* DAT_145a6ab60;

struct NonActorMagicCaster {
    virtual void update() {}

    char pad0[0x10];
    void* field_18;
    char pad1[0x40];
    void* field_60;

    ~NonActorMagicCaster();
};

// src: RTTI
NonActorMagicCaster::~NonActorMagicCaster() {
    field_18 = &DAT_142c52b88;
    NonActorMagicCaster_Manager_Remove(DAT_145a6ab60, field_60);
    ExtraMagicCaster_dtor(this);
}
}   // namespace f4m_140c77350

// @f4 0x140c77390
// NonActorMagicCaster::CastSpellImmediate   nonactormagiccaster.cpp:179
namespace f4m_140c773a0 {
// src: PC_PDB_2019 0x140c773a0

class MagicItem;
class Actor;

class ActorObj {
public:
    char pad[0x28];
    uint32_t uiFlags;
};

struct CasterHandle {
    uint32_t value;
};

extern "C" {
    void BSPointerHandleManagerInterface_CreateHandle(CasterHandle* out, Actor*);

    extern uint32_t BSUntypedPointerHandle_hNull;
}

class MagicCaster {
public:
    virtual void casterV0();
    virtual void casterV1();
    virtual void CastSpellImmediate(MagicItem*, bool, TESObjectREFR*, float, bool, float, Actor*);
    virtual void casterV3();
    virtual void casterV4();
    virtual void casterV5();
    virtual void casterV6();
    virtual void casterV7();
    virtual void casterV8();
    virtual void casterV9();
    virtual void casterV10();
    virtual void casterV11();
    virtual TESObjectREFR* GetCasterObject();
    void PrepareCastingSounds(MagicItem*);
    void PlayReleaseSound(MagicItem*);
    char pad[0x48];
};

class MagicItemObj {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual int getEffectTypeB();
    virtual void v106();
    virtual int getEffectTypeA();
    char pad[0x10];
};

class NonActorMagicCaster : public MagicCaster {
public:
    class Manager {
    public:
        void Add(TESObjectREFR*);
    };
    virtual void CastSpellImmediate(MagicItem*, bool, TESObjectREFR*, float, bool, float, Actor*);
    uint32_t hBlameActor;
};

extern NonActorMagicCaster::Manager* DAT_145a6ab60;

void NonActorMagicCaster::CastSpellImmediate(MagicItem* apSpell, bool abLoadCast, TESObjectREFR* apDesiredTarget,
                                             float afEffectivenessMult, bool abAdjustOnlyHostileEffectiveness,
                                             float afMagnitudeOverride, Actor* apBlameActor)
{
    uint32_t handle;
    if (apBlameActor && !(((ActorObj*)apBlameActor)->uiFlags & 0x3ff))
        handle = BSUntypedPointerHandle_hNull;
    else {
        CasterHandle tmp;
        BSPointerHandleManagerInterface_CreateHandle(&tmp, apBlameActor);
        handle = tmp.value;
    }
    hBlameActor = handle;

    MagicCaster::CastSpellImmediate(apSpell, abLoadCast, apDesiredTarget, afEffectivenessMult,
                                    abAdjustOnlyHostileEffectiveness, afMagnitudeOverride, apBlameActor);

    if (this->GetCasterObject()) {
        this->PrepareCastingSounds(apSpell);
        this->PlayReleaseSound(apSpell);
        if (((MagicItemObj*)apSpell)->getEffectTypeA() == 2 && ((MagicItemObj*)apSpell)->getEffectTypeB() == 2)
        {
            NonActorMagicCaster::Manager* manager = DAT_145a6ab60;
            manager->Add(this->GetCasterObject());
        }
    }
}
}   // namespace f4m_140c773a0

// @f4 0x140c774b0
// NonActorMagicCaster::GetCasterAsActor   nonactormagiccaster.cpp:239
namespace f4m_140c774c0 {
template <int V0, int V1>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;   // 0x0
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

class Actor : public TESObjectREFR {};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(NULL) {}
    void Release() const
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    T* m_pObject;   // 0x0
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut) throw();
};

class MagicItem;
class MagicTarget;

namespace MagicSystem {
enum CannotCastReason : int;
}

class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void Update(float afDelta);
    virtual void CastSpellImmediate(MagicItem*, bool, TESObjectREFR*, float, bool, float, Actor*);
    virtual MagicTarget* FindTouchTarget();
    virtual void RequestCastImpl();
    virtual bool StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl(bool);
    virtual void SpellCast(bool, unsigned int, MagicItem*);
    virtual bool CheckCast(MagicItem*, bool, float*, MagicSystem::CannotCastReason*, bool);
    virtual TESObjectREFR* GetCasterStatsObject() const;
    virtual Actor* GetCasterAsActor() const;   // slot 13

    char pad08[0x40];
};

// The MagicCaster base sits at 0x18.
class ExtraMagicCaster : public BSExtraData, public MagicCaster {};

class NonActorMagicCaster : public ExtraMagicCaster
{
public:
    virtual Actor* GetCasterAsActor() const;

    TESObjectREFR* pCasterObject;        // 0x60
    BSPointerHandle<Actor> hBlameActor;  // 0x68
};

// src: PC_PDB_2019 0x140c774c0
Actor* NonActorMagicCaster::GetCasterAsActor() const
{
    NiPointer<Actor> spblameActor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hBlameActor, spblameActor);
    spblameActor.Release();
    return spblameActor.m_pObject;
}
}   // namespace f4m_140c774c0

// @f4 0x140c77500
// NonActorMagicCaster::GetCasterObjectReference   nonactormagiccaster.cpp:249
namespace f4m_140c77510 {
class Actor;
class MagicItem;
class MagicTarget;

namespace MagicSystem {
enum CannotCastReason : int;
}

class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void Update(float afDelta);
    virtual void CastSpellImmediate(MagicItem*, bool, TESObjectREFR*, float, bool, float, Actor*);
    virtual MagicTarget* FindTouchTarget();
    virtual void RequestCastImpl();
    virtual bool StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl(bool);
    virtual void SpellCast(bool, unsigned int, MagicItem*);
    virtual bool CheckCast(MagicItem*, bool, float*, MagicSystem::CannotCastReason*, bool);
    virtual TESObjectREFR* GetCasterStatsObject() const;
    virtual Actor* GetCasterAsActor() const;
    virtual TESObjectREFR* GetCasterObjectReference(Actor**) const;   // slot 14

    char pad08[0x40];
};

// The MagicCaster base sits at 0x18.
class ExtraMagicCaster : public BSExtraData, public MagicCaster {};

class NonActorMagicCaster : public ExtraMagicCaster
{
public:
    virtual TESObjectREFR* GetCasterObjectReference(Actor**) const;
};

// src: PC_PDB_2019 0x140c77510
TESObjectREFR* NonActorMagicCaster::GetCasterObjectReference(Actor**) const
{
    return GetCasterStatsObject();
}
}   // namespace f4m_140c77510

// @f4 0x140c77510
// NonActorMagicCaster::SaveGame   nonactormagiccaster.cpp:205
namespace f4m_140c77520 {
template <int V0, int V1>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;   // 0x0
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

class Actor : public TESObjectREFR {};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(NULL) {}

    T* m_pObject;   // 0x0
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut) throw();
};

class BGSSaveGameBuffer
{
public:
    void SaveFormID(const TESForm* apForm, unsigned int) throw();
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {};

class MagicItem;
class MagicTarget;
class NiNode;

namespace MagicSystem {
enum CannotCastReason : int;
enum CastingSource : int;
}

class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void Update(float afDelta);
    virtual void CastSpellImmediate(MagicItem*, bool, TESObjectREFR*, float, bool, float, Actor*);
    virtual MagicTarget* FindTouchTarget();
    virtual void RequestCastImpl();
    virtual bool StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl(bool);
    virtual void SpellCast(bool, unsigned int, MagicItem*);
    virtual bool CheckCast(MagicItem*, bool, float*, MagicSystem::CannotCastReason*, bool);
    virtual TESObjectREFR* GetCasterStatsObject() const;
    virtual Actor* GetCasterAsActor() const;
    virtual TESObjectREFR* GetCasterObjectReference(Actor**) const;
    virtual NiNode* GetMagicNode();
    virtual void ClearMagicNode();
    virtual void SetCurrentSpellImpl(MagicItem*);
    virtual void SelectSpellImpl();
    virtual void DeselectSpellImpl();
    virtual void SetSkipCheckCast();
    virtual void SetCastingTimerForCharge();
    virtual MagicSystem::CastingSource GetCastingSource() const;
    virtual bool GetIsDualCasting() const;
    virtual void SetDualCasting(bool);
    virtual void SaveGame(BGSSaveFormBuffer*);   // slot 25

    char pad08[0x40];
};

// The MagicCaster base sits at 0x18.
class ExtraMagicCaster : public BSExtraData, public MagicCaster {};

class NonActorMagicCaster : public ExtraMagicCaster
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    TESObjectREFR* pCasterObject;        // 0x60
    BSPointerHandle<Actor> hBlameActor;  // 0x68
};

// src: PC_PDB_2019 0x140c77520
void NonActorMagicCaster::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    MagicCaster::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveFormID(pCasterObject, 0);
    BSPointerHandle<Actor> hblameActor = hBlameActor;
    NiPointer<Actor> spblameActor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hblameActor, spblameActor);
    Actor* pblameActor = spblameActor.m_pObject;
    apSaveGameBuffer->SaveFormID(pblameActor, 0);
    if (pblameActor) {
        pblameActor->DecRefCount();
    }
}
}   // namespace f4m_140c77520

// @f4 0x140c775a0
// NonActorMagicCaster::LoadGame   nonactormagiccaster.cpp:215
namespace f4m_140c775b0 {
template <int V0, int V1>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;   // 0x0
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

class Actor;
class MagicItem;
class TESForm
{
public:
    static ::TESForm* GetFormByNumericID(unsigned int aiSearchID);
};

class BGSLoadGameBuffer
{
public:
    bool LoadFormID(unsigned int& aiFormID);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& arhHandle);
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer {};

class BGSSaveFormBuffer;
class MagicTarget;
class NiNode;

namespace MagicSystem {
enum CannotCastReason : int;
enum CastingSource : int;
enum CastingType { CONSTANT_EFFECT, FIRE_AND_FORGET, CONCENTRATION, CASTING_COUNT };

enum Delivery { SELF, TOUCH, AIMED, TARGET_ACTOR, TARGET_LOCATION, DELIVERY_COUNT };
}

// MagicItem::GetCastingType, slot 105, and MagicItem::GetDelivery, slot 107.
inline MagicSystem::CastingType GetCastingType(MagicItem* apSpell) { return (*reinterpret_cast<MagicSystem::CastingType (***)(MagicItem*)>(apSpell))[105](apSpell); }
inline MagicSystem::Delivery GetDelivery(MagicItem* apSpell) { return (*reinterpret_cast<MagicSystem::Delivery (***)(MagicItem*)>(apSpell))[107](apSpell); }

class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void Update(float afDelta);
    virtual void CastSpellImmediate(MagicItem*, bool, TESObjectREFR*, float, bool, float, Actor*);
    virtual MagicTarget* FindTouchTarget();
    virtual void RequestCastImpl();
    virtual bool StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl(bool);
    virtual void SpellCast(bool, unsigned int, MagicItem*);
    virtual bool CheckCast(MagicItem*, bool, float*, MagicSystem::CannotCastReason*, bool);
    virtual TESObjectREFR* GetCasterStatsObject() const;
    virtual Actor* GetCasterAsActor() const;
    virtual TESObjectREFR* GetCasterObjectReference(Actor**) const;
    virtual NiNode* GetMagicNode();
    virtual void ClearMagicNode();
    virtual void SetCurrentSpellImpl(MagicItem*);
    virtual void SelectSpellImpl();
    virtual void DeselectSpellImpl();
    virtual void SetSkipCheckCast();
    virtual void SetCastingTimerForCharge();
    virtual MagicSystem::CastingSource GetCastingSource() const;
    virtual bool GetIsDualCasting() const;
    virtual void SetDualCasting(bool);
    virtual void SaveGame(BGSSaveFormBuffer*);
    virtual void LoadGame(BGSLoadFormBuffer*);   // slot 26

    char pad08[0x20];
    MagicItem* pCurrentSpell;   // 0x28
    char pad30[0x18];
};

// The MagicCaster base sits at 0x18.
class ExtraMagicCaster : public BSExtraData, public MagicCaster {};

class NonActorMagicCaster : public ExtraMagicCaster
{
public:
    class Manager
    {
    public:
        static Manager& QInstance();
        void Add(TESObjectREFR* apCaster);
    };

    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    TESObjectREFR* pCasterObject;        // 0x60
    BSPointerHandle<Actor> hBlameActor;  // 0x68
};

extern NonActorMagicCaster::Manager* DAT_145a6ab60;   // the Manager singleton

inline NonActorMagicCaster::Manager& NonActorMagicCaster::Manager::QInstance() { return *DAT_145a6ab60; }

// src: PC_PDB_2019 0x140c775b0
void NonActorMagicCaster::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    MagicCaster::LoadGame(apLoadGameBuffer);
    unsigned int iformID = 0;
    apLoadGameBuffer->LoadFormID(iformID);
    pCasterObject = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(iformID));
    apLoadGameBuffer->LoadFormID(hBlameActor);
    MagicItem* pspell = pCurrentSpell;
    if (pspell && GetDelivery(pspell) == MagicSystem::AIMED && GetCastingType(pspell) == MagicSystem::CONCENTRATION && GetCasterStatsObject()) {
        Manager::QInstance().Add(GetCasterStatsObject());
    }
}
}   // namespace f4m_140c775b0

// @f4 0x140c77670
// NonActorMagicCaster::GetMagicNode   nonactormagiccaster.cpp:229
namespace f4m_140c77680 {
class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apScene, const BSFixedString& aName, bool bTestScenegraph, bool abDefer);
};

extern const BSFixedString FixedStrings_strProjectileNode;   // FixedStrings::strProjectileNode

// TESObjectREFR::Get3D, slot 140.
inline NiAVObject* Get3D(TESObjectREFR* apRefr) { return (*reinterpret_cast<NiAVObject* (***)(TESObjectREFR*)>(apRefr))[140](apRefr); }

class Actor;
class MagicItem;
class MagicTarget;

namespace MagicSystem {
enum CannotCastReason : int;
}

class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void Update(float afDelta);
    virtual void CastSpellImmediate(MagicItem*, bool, TESObjectREFR*, float, bool, float, Actor*);
    virtual MagicTarget* FindTouchTarget();
    virtual void RequestCastImpl();
    virtual bool StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl(bool);
    virtual void SpellCast(bool, unsigned int, MagicItem*);
    virtual bool CheckCast(MagicItem*, bool, float*, MagicSystem::CannotCastReason*, bool);
    virtual TESObjectREFR* GetCasterStatsObject() const;
    virtual Actor* GetCasterAsActor() const;
    virtual TESObjectREFR* GetCasterObjectReference(Actor**) const;
    virtual NiNode* GetMagicNode();   // slot 15

    char pad08[0x40];
};

// The MagicCaster base sits at 0x18.
class ExtraMagicCaster : public BSExtraData, public MagicCaster {};

class NonActorMagicCaster : public ExtraMagicCaster
{
public:
    virtual NiNode* GetMagicNode();

    TESObjectREFR* pCasterObject;   // 0x60
};

// src: PC_PDB_2019 0x140c77680
NiNode* NonActorMagicCaster::GetMagicNode()
{
    if (pCasterObject && Get3D(pCasterObject)) {
        NiAVObject* pmagicNode = BSUtilities::GetObjectByName(Get3D(pCasterObject), FixedStrings_strProjectileNode, true, true);
        if (pmagicNode) {
            return pmagicNode->IsNode();
        }
    }
    return NULL;
}
}   // namespace f4m_140c77680

// @f4 0x140c776e0
// NonActorMagicCaster::Manager::Manager   nonactormagiccaster.cpp:73
namespace f4m_140c776f0 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes the one object of a class reachable through a global.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
template <class T, T** Instance>
struct BSTSingletonSDM {
    BSTSingletonSDM() { *Instance = static_cast<T*>(this); }
};

namespace NonActorMagicCaster {

class Manager;
// The one Manager.  src: reasoned (.data)
extern Manager* DAT_145a6ab60;

// Keeps the magic casters of objects that are not actors.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class Manager : public BSTSingletonSDM<Manager, &DAT_145a6ab60> {
public:
    Manager();

    uint64_t unknown00;
    BSTArray casters;
};

// src: modding community (Buffout 4 PDB)
Manager::Manager()
{
}
}
}   // namespace f4m_140c776f0

// @f4 0x140c77ac0
// NonActorMagicCaster::GetCasterStatsObject   nonactormagiccaster.cpp:167
namespace f4m_140c77ad0 {
class Actor;
class MagicItem;
class MagicTarget;

namespace MagicSystem {
enum CannotCastReason : int;
}

class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void Update(float afDelta);
    virtual void CastSpellImmediate(MagicItem*, bool, TESObjectREFR*, float, bool, float, Actor*);
    virtual MagicTarget* FindTouchTarget();
    virtual void RequestCastImpl();
    virtual bool StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl(bool);
    virtual void SpellCast(bool, unsigned int, MagicItem*);
    virtual bool CheckCast(MagicItem*, bool, float*, MagicSystem::CannotCastReason*, bool);
    virtual TESObjectREFR* GetCasterStatsObject() const;   // slot 12

    char pad08[0x40];
};

// The MagicCaster base sits at 0x18.
class ExtraMagicCaster : public BSExtraData, public MagicCaster {};

class NonActorMagicCaster : public ExtraMagicCaster
{
public:
protected:
    virtual TESObjectREFR* GetCasterStatsObject() const;

    TESObjectREFR* pCasterObject;   // 0x60
};

// src: PC_PDB_2019 0x140c77ad0
TESObjectREFR* NonActorMagicCaster::GetCasterStatsObject() const
{
    return pCasterObject;
}
}   // namespace f4m_140c77ad0

// @f4 0x140c77ad0
// NonActorMagicCaster::FinishCastImpl   nonactormagiccaster.cpp:198
namespace f4m_140c77ae0 {
class Actor;
class MagicItem;
class MagicTarget;

namespace MagicSystem {
enum CannotCastReason : int;
}

class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void Update(float afDelta);
    virtual void CastSpellImmediate(MagicItem*, bool, TESObjectREFR*, float, bool, float, Actor*);
    virtual MagicTarget* FindTouchTarget();
    virtual void RequestCastImpl();
    virtual bool StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl(bool);
    virtual void SpellCast(bool, unsigned int, MagicItem*);
    virtual bool CheckCast(MagicItem*, bool, float*, MagicSystem::CannotCastReason*, bool);
    virtual TESObjectREFR* GetCasterStatsObject() const;   // slot 12

    char pad08[0x40];
};

// The MagicCaster base sits at 0x18.
class ExtraMagicCaster : public BSExtraData, public MagicCaster {};

class NonActorMagicCaster : public ExtraMagicCaster
{
public:
    class Manager
    {
    public:
        static Manager& QInstance();
        void Remove(TESObjectREFR* apCaster);
    };

protected:
    virtual void FinishCastImpl();
};

extern NonActorMagicCaster::Manager* DAT_145a6ab60;   // the Manager singleton

inline NonActorMagicCaster::Manager& NonActorMagicCaster::Manager::QInstance() { return *DAT_145a6ab60; }

// src: PC_PDB_2019 0x140c77ae0
void NonActorMagicCaster::FinishCastImpl()
{
    Manager::QInstance().Remove(GetCasterStatsObject());
}
}   // namespace f4m_140c77ae0

// @f4 0x140c77b00
// `anonymous namespace'::SpellRequiresUpdate   nonactormagiccaster.cpp:43
namespace f4m_140c77b10 {
struct Vtbl_140c77b10 {
    uint8_t unk00[0x348];
    int (__fastcall* fn348)(void* self);
    uint8_t unk350[0x8];
    int (__fastcall* fn358)(void* self);
};

struct Obj_140c77b10 {
    Vtbl_140c77b10* vtable;
};

extern "C" bool SpellRequiresUpdate_f(Obj_140c77b10* self)
{
    if (self->vtable->fn358(self) == 2) {
        if (self->vtable->fn348(self) == 2) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140c77b10

// @f4 0x140c77d40
// <lambda_05b114fbaf0c669da46edb772a6a6e18>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c77d50 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_05b114fb_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c77d50

// @f4 0x140c77dc0
// <lambda_1bd1d248e7be51aa97963e13327b9cf2>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c77dd0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_1bd1d248_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c77dd0

// @f4 0x140c77e40
// <lambda_b587ea4e96c8e809befed83caeb77f6c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c77e50 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_b587ea4e_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c77e50

// @f4 0x140c77ed0
// <lambda_b54090087bfe57da9d9fdead77c87cae>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c77ee0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b5409008_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c77ee0

// @f4 0x140c77f20
// <lambda_b54090087bfe57da9d9fdead77c87cae>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c77f30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b5409008(ManagedObject* const& object)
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
}   // namespace f4m_140c77f30

// @f4 0x140c77fa0
// <lambda_93dd8150293adef5ab809e6a766d6218>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c77fb0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_93dd8150_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c77fb0

// @f4 0x140c77fc0
// <lambda_93dd8150293adef5ab809e6a766d6218>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c77fd0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_93dd8150(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c77fd0

// @f4 0x140c78010
// <lambda_792b6fa5e2a741f7a29e9e833a76d1fc>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c78020 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_792b6fa5_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c78020

// @f4 0x140c78060
// <lambda_792b6fa5e2a741f7a29e9e833a76d1fc>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c78070 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_792b6fa5(ManagedObject* const& object)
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
}   // namespace f4m_140c78070

// @f4 0x140c78140
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_ada1221760370fee7fc2d726353515a2> >   bstarray.h:614
namespace f4m_140c78150 {
struct FormIDArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t* begin() { return size == 0 ? 0 : static_cast<uint32_t*>(data); }
    uint32_t* end() { return size == 0 ? 0 : static_cast<uint32_t*>(data) + size; }
};

class FormIDArrayIterator
{
public:
    FormIDArrayIterator(uint32_t* ptr) : ptr(ptr) {}
    FormIDArrayIterator(FormIDArray& array) : ptr(array.end()) {}
    ~FormIDArrayIterator() {}

    bool operator!=(const FormIDArrayIterator& other) const { return ptr != other.ptr; }
    FormIDArrayIterator& operator++()
    {
        ++ptr;
        return *this;
    }

    uint32_t* ptr;
};

int lambda_ada12217_op_call(void* context, uint32_t* item, int flags);

// src: reasoned name (visits each element until the visitor stops returning 1)
void VisitArrayElements(FormIDArray* items, void* context)
{
    FormIDArrayIterator it = items->begin();
    int result = 1;
    for (; it != FormIDArrayIterator(*items) && result == 1; ++it) {
        result = lambda_ada12217_op_call(context, it.ptr, 0);
    }
}
}   // namespace f4m_140c78150

// @f4 0x142a97440
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a97450 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a97450

// @f4 0x142a97460
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a97470 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a97470

// @f4 0x142a97480
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a97490 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a97490

// @f4 0x142a97490
// `anonymous namespace'::`dynamic initializer for 'ListDataLock''   nonactormagiccaster.cpp:66
namespace f4m_142a974a0 {
extern int DAT_145a6ab34;

void init_ListDataLock()
{
    DAT_145a6ab34 = 0;
}
}   // namespace f4m_142a974a0

// @f4 0x142a974a0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a974b0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a974b0

// @f4 0x142a974c0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a974d0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a974d0

// @f4 0x142a974e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a974f0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a974f0

// @f4 0x142a97500
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a97510 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a97510

// @f4 0x142a97520
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a97530 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a6ab54;
extern float DAT_145a6ab58;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a6ab54 = fBS2HkScaleSC_f;
	DAT_145a6ab58 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a97530

// @f4 0x142a97550
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a97560 {
extern const float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a6ab44;
extern float DAT_145a6ab48;

// Static initializer: sets three global floats to the same constant.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a6ab44 = fHk2BSScaleSC;
    DAT_145a6ab48 = fHk2BSScaleSC;
}
}   // namespace f4m_142a97560

// @f4 0x142bd5940
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd5950 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bd5950

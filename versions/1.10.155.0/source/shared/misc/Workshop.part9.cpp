#include "f4_common.h"
#include "TESForm.h"
#include <math.h>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <intrin.h>
#include "Setting.h"
#include <float.h>
#include "BSExtraData.h"
#include <cmath>
#include "BSTArray.h"

// @f4 0x1401ee760
// Workshop::GetBudgetFraction   workshop.cpp:15339
namespace f4m_1401ee770 {
extern uint32_t Workshop_Budget_TriangleCount;
extern uint32_t Workshop_Budget_MaxTriangles;
extern uint32_t Workshop_Budget_DrawCount;
extern uint32_t Workshop_Budget_MaxDraws;
extern float DAT_142c48d60;

float Workshop_GetBudgetFraction()
{
    float ratio1 = (float)Workshop_Budget_TriangleCount / (float)Workshop_Budget_MaxTriangles;
    float ratio2 = (float)Workshop_Budget_DrawCount / (float)Workshop_Budget_MaxDraws;
    if (ratio2 <= ratio1)
        ratio2 = ratio1;
    float result = DAT_142c48d60;
    if (ratio2 < result)
        result = ratio2;
    return result;
}
}   // namespace f4m_1401ee770

// @f4 0x1401f2ff0
// Workshop::IsResourceObject   workshop.cpp:6576
namespace f4m_1401f3000 {
class ActorValueInfo;
class TESObjectREFR;

class TESBoundObject
{
public:
    int GetFormType() const { return cFormType; }

    uint8_t formData[0x1a];
    uint8_t cFormType;
};

class TESFurniture : public TESBoundObject
{
public:
    bool CanSleepOn();
};

class ActorValueOwner
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual float GetActorValue(const ActorValueInfo& arInfo);
};

class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void Slot008();
    virtual void Slot010();
    virtual void Slot018();
    virtual void Slot020();
    virtual void Slot028();
    virtual void Slot030();
    virtual void Slot038();
    virtual void Slot040();
    virtual void Slot048();
    virtual void Slot050();
    virtual void Slot058();
    virtual void Slot060();
    virtual void Slot068();
    virtual void Slot070();
    virtual void Slot078();
    virtual void Slot080();
    virtual void Slot088();
    virtual void Slot090();
    virtual void Slot098();
    virtual void Slot0A0();
    virtual void Slot0A8();
    virtual void Slot0B0();
    virtual void Slot0B8();
    virtual void Slot0C0();
    virtual void Slot0C8();
    virtual void Slot0D0();
    virtual void Slot0D8();
    virtual void Slot0E0();
    virtual void Slot0E8();
    virtual void Slot0F0();
    virtual void Slot0F8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void Slot1E0();
    virtual void Slot1E8();
    virtual void Slot1F0();
    virtual void Slot1F8();
    virtual void Slot200();
    virtual void Slot208();
    virtual void Slot210();
    virtual void Slot218();
    virtual void Slot220();
    virtual void Slot228();
    virtual void Slot230();
    virtual void Slot238();
    virtual void Slot240();
    virtual void Slot248();
    virtual void Slot250();
    virtual void Slot258();
    virtual void Slot260();
    virtual void Slot268();
    virtual void Slot270();
    virtual void Slot278();
    virtual void Slot280();
    virtual void Slot288();
    virtual void Slot290();
    virtual void Slot298();
    virtual void Slot2A0();
    virtual void Slot2A8();
    virtual void Slot2B0();
    virtual void Slot2B8();
    virtual void Slot2C0();
    virtual void Slot2C8();
    virtual void Slot2D0();
    virtual void Slot2D8();
    virtual void Slot2E0();
    virtual void Slot2E8();
    virtual void Slot2F0();
    virtual void Slot2F8();
    virtual void Slot300();
    virtual void Slot308();
    virtual void Slot310();
    virtual void Slot318();
    virtual void Slot320();
    virtual void Slot328();
    virtual void Slot330();
    virtual void Slot338();
    virtual void Slot340();
    virtual void Slot348();
    virtual void Slot350();
    virtual void Slot358();
    virtual void Slot360();
    virtual void Slot368();
    virtual void Slot370();
    virtual void Slot378();
    virtual void Slot380();
    virtual void Slot388();
    virtual void Slot390();
    virtual void Slot398();
    virtual void Slot3A0();
    virtual void Slot3A8();
    virtual void Slot3B0();
    virtual void Slot3B8();
    virtual void Slot3C0();
    virtual void Slot3C8();
    virtual void Slot3D0();
    virtual void Slot3D8();
    virtual void Slot3E0();
    virtual void Slot3E8();
    virtual void Slot3F0();
    virtual void Slot3F8();
    virtual void Slot400();
    virtual void Slot408();
    virtual void Slot410();
    virtual void Slot418();
    virtual void Slot420();
    virtual void Slot428();
    virtual void Slot430();
    virtual void Slot438();
    virtual void Slot440();
    virtual void Slot448();
    virtual void Slot450();
    virtual void Slot458();
    virtual void Slot460();
    virtual void Slot468();
    virtual void Slot470();
    virtual void Slot478();
    virtual void Slot480();
    virtual void Slot488();
    virtual void Slot490();
    virtual void Slot498();
    virtual void Slot4A0();
    virtual void Slot4A8();
    virtual void Slot4B0();
    virtual void Slot4B8();
    virtual void Slot4C0();
    virtual void Slot4C8();
    virtual void Slot4D0();
    virtual void Slot4D8();
    virtual void Slot4E0();
    virtual void Slot4E8();
    virtual void Slot4F0();
    virtual void Slot4F8();
    virtual void Slot500();
    virtual void Slot508();
    virtual void Slot510();
    virtual void Slot518();
    virtual void Slot520();
    virtual void Slot528();
    virtual void Slot530();
    virtual void Slot538();
    virtual void Slot540();
    virtual void Slot548();
    virtual void Slot550();
    virtual void Slot558();
    virtual void Slot560();
    virtual void Slot568();
    virtual void Slot570();
    virtual void Slot578();
    virtual void Slot580();
    virtual void Slot588();
    virtual void Slot590();
    virtual void Slot598();
    virtual void Slot5A0();
    virtual void Slot5A8();
    virtual void Slot5B0();
    virtual void Slot5B8();
    virtual void Slot5C0();
    virtual void Slot5C8();
    virtual void Slot5D0();
    virtual void Slot5D8();
    virtual void Slot5E0();
    virtual void Slot5E8();
    virtual void Slot5F0();
    virtual void Slot5F8();
    virtual bool Slot600(bool abOption);

    bool IsSpline() const;
    bool IsFurniture() const;
    int GetFormType() const { return cFormType; }
    TESBoundObject* GetObjectReference() const { return pObjectReference; }

    uint8_t formData[0x12];
    uint8_t cFormType;
    uint8_t handleAndSinks[0x3d];
    ActorValueOwner kActorValues;
    uint8_t eventSourceAndCell[0x80];
    TESBoundObject* pObjectReference;
};

class Actor : public TESObjectREFR
{
public:
    bool IsImmobile() const;
};

extern ActorValueInfo* DAT_1458e0058;

namespace Workshop
{

bool IsMannequin(const TESObjectREFR* apRefr);
bool IsResourceObject(TESObjectREFR& arRefr);

inline Actor* AsActor(TESObjectREFR& arRefr)
{
    return arRefr.GetFormType() == 0x41 ? static_cast<Actor*>(&arRefr) : 0;
}

// src: PC_PDB_2019 0x1401f3000
bool IsResourceObject(TESObjectREFR& arRefr)
{
    const int eBaseType = arRefr.GetObjectReference()->GetFormType();
    if (!arRefr.IsSpline())
    {
        switch (eBaseType)
        {
        case 0x20:
        case 0x22:
        case 0x24:
            break;
        default:
        {
            TESFurniture* pFurniture = arRefr.IsFurniture() ? static_cast<TESFurniture*>(arRefr.GetObjectReference()) : 0;
            if ((pFurniture && pFurniture->CanSleepOn()) ||
                (AsActor(arRefr) && AsActor(arRefr)->IsImmobile() && !IsMannequin(&arRefr)) ||
                (AsActor(arRefr) && !arRefr.Slot600(true)))
            {
                return true;
            }
            ActorValueInfo* pResourceValue = DAT_1458e0058;
            if (!pResourceValue || arRefr.kActorValues.GetActorValue(*pResourceValue) != 0.0f)
                return true;
            break;
        }
        }
    }
    return false;
}

}
}   // namespace f4m_1401f3000

// @f4 0x1401f30f0
// Workshop::GetNavmeshLayer   workshop.cpp:15193
namespace f4m_1401f3100 {
// addr: 0x1401f3100
// src: reasoned name

extern "C" void* DAT_1458df800;
extern "C" void* DAT_1458df838;

struct CheckVtbl_1401f3100 {
    void* pad000;
    bool (*check)(void* self, void* key, int mode);
};
struct ValueVtbl_1401f3100 {
    void* pad000;
    float (*value)(void* self, void* key);
};
struct SubCheck_1401f3100 { CheckVtbl_1401f3100* vtable; };
struct SubValue_1401f3100 { ValueVtbl_1401f3100* vtable; };
struct TestObject_1401f3100 {
    char pad000[0x50];
    SubCheck_1401f3100 sub50;
    SubValue_1401f3100 sub58;
};

bool Workshop_IsPowered(void* self);
int32_t BGSOpenCloseForm_GetOpenState(void* self);

struct Ret_1401f3100 { bool value; };

Ret_1401f3100 Workshop_GetNavmeshLayer(TestObject_1401f3100* self)
{
    Ret_1401f3100 r = { false };
    if (self) {
        SubCheck_1401f3100* sub = &self->sub50;
        bool ok = sub->vtable->check(sub, DAT_1458df800, 0);
        if (!ok && DAT_1458df838 != 0) {
            SubValue_1401f3100* value = &self->sub58;
            ok = !(value->vtable->value(value, DAT_1458df838) == 0.0f);
        }
        if (ok) {
            if (Workshop_IsPowered(self)) {
                r.value = true;
                return r;
            }
            return r;
        }
        int32_t v = BGSOpenCloseForm_GetOpenState(self);
        if (v == 0) return r;
        switch (v) {
        case 1:
            r.value = true;
            return r;
        default:
            return r;
        }
    }
    return r;
}
}   // namespace f4m_1401f3100

// @f4 0x1401f5810
// Workshop::ShouldHideHappinessBar   workshop.cpp:16594
namespace f4m_1401f5820 {
struct Callback
{
    virtual void unknown000();
    virtual float unknown008(void* value);
};

struct Object
{
    uint8_t unknown000[0x58];
    Callback unknown058;
};

extern void* DAT_1458e0560;

bool Workshop_ShouldHideHappinessBar(Object* object)
{
    void* value = DAT_1458e0560;
    if (value != NULL)
    {
        if (object->unknown058.unknown008(value) != 0.0f)
        {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1401f5820

// @f4 0x1401f6280
// Workshop::CanProduce   workshop.cpp:6519
namespace f4m_1401f6290 {
class ActorValueInfo;
class BGSKeyword;
class BSExtraData;
class TBO_InstanceData;
class TESBoundObject;
class TESObjectREFR;

void* ResolveExtraOrBaseReferenceData(const void*);

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const;
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const;
    virtual float GetPermanentActorValue(const ActorValueInfo&) const;
    virtual float GetBaseActorValue(const ActorValueInfo&) const;
};

class ExtraDataList {
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword*, bool) const;
};

class TESObjectREFR {
private:
    struct VirtualFunctions {
        void* preceding[192];
        bool (*IsDead)(const TESObjectREFR*, bool);
    };

    const VirtualFunctions* functions;
    char precedingFormType[0x12];

public:
    enum { kActor = 0x41 };
    uint8_t formType;

private:
    char precedingKeywordForm[0x35];

public:
    IKeywordFormBase keywords;
    ActorValueOwner actorValues;

private:
    char precedingBaseObject[0x80];

public:
    TESBoundObject* baseObject;

private:
    char precedingExtraList[0x18];

public:
    ExtraDataList* extraList;

    bool IsDead(bool checkPending) const { return functions->IsDead(this, checkPending); }
    bool IsFurniture() const;
    TESBoundObject* GetBaseObject() const
    {
        const TESObjectREFR* actor = formType == kActor ? this : nullptr;
        if (actor) {
            return static_cast<TESBoundObject*>(ResolveExtraOrBaseReferenceData(this));
        }
        return baseObject;
    }
    BSExtraData* GetExtraData(uint8_t) const;
};

class TESFurniture {
public:
    bool CanSleepOn();
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class ActorValue : public BSTSingletonImplicit<ActorValue> {
private:
    char precedingPowerRequired[0x350];

public:
    ActorValueInfo* powerRequired;

private:
    char precedingBed[0x18];

public:
    ActorValueInfo* bed;
};

namespace PowerUtils {
class PowerGrid;
bool ItemInterruptsPower(TESObjectREFR&);
}

extern "C" BGSKeyword* DAT_1459d72a8;
extern "C" BGSKeyword* DAT_1458df800;
extern "C" ActorValueInfo* DAT_1458df838;
extern "C" BGSKeyword* DAT_1458dff40;

void* ResolveType41FormFromExtraData(const void*);

namespace Workshop {
class ExtraData {
public:
    PowerUtils::PowerGrid* GetPowerGrid(TESObjectREFR&);
};

bool ItemNeedsRepair(const TESObjectREFR*);
bool IsPowered(TESObjectREFR&);

// src: PC_PDB_2019 0x1401f6290
bool CanProduce(TESObjectREFR& reference)
{
    bool canSupplyResources;
    bool canProduce = !ItemNeedsRepair(&reference);
    if (canProduce && reference.keywords.HasKeyword(DAT_1459d72a8, nullptr)) {
        const TESObjectREFR* actor = static_cast<const TESObjectREFR*>(ResolveType41FormFromExtraData(reference.extraList));
        canProduce = actor && !actor->IsDead(false);
    }

    bool requiresPower = reference.keywords.HasKeyword(DAT_1458df800, nullptr);
    if (!requiresPower && DAT_1458df838) {
        requiresPower = reference.actorValues.GetActorValue(*DAT_1458df838) != 0.0f;
    }

    if (!(canProduce && (!requiresPower || IsPowered(reference)))) {
        if (!requiresPower) {
            goto cannotProduce;
        }
        const ActorValueInfo& powerRequired = *ActorValue::QInstance().powerRequired;
        if (reference.actorValues.GetBaseActorValue(powerRequired) != 0.0f) {
            goto cannotProduce;
        }
        TESObjectREFR* workshop = reference.extraList->GetLinkedRef(DAT_1458dff40, true);
        if (!workshop) {
            goto cannotProduce;
        }
        const uint8_t kWorkshopExtraData = 0xbf;
        ExtraData* data = reinterpret_cast<ExtraData*>(workshop->GetExtraData(kWorkshopExtraData));
        if (!data || !data->GetPowerGrid(reference) || ItemNeedsRepair(&reference)) {
            goto cannotProduce;
        }
    }
    if (PowerUtils::ItemInterruptsPower(reference)) {
        goto cannotProduce;
    }
    if (reference.IsFurniture()) {
        TESFurniture* furniture = reinterpret_cast<TESFurniture*>(reference.GetBaseObject());
        if (furniture && furniture->CanSleepOn()) {
            const ActorValueInfo& currentBed = *ActorValue::QInstance().bed;
            const ActorValueInfo& baseBed = *ActorValue::QInstance().bed;
            const float current = reference.actorValues.GetActorValue(currentBed);
            const float base = reference.actorValues.GetBaseActorValue(baseBed);
            canSupplyResources = current >= base;
        } else {
            canSupplyResources = true;
        }
    } else {
        canSupplyResources = true;
    }
    return canSupplyResources;

cannotProduce:
    return false;
}
}
}   // namespace f4m_1401f6290

// @f4 0x1401f6480
// Workshop::GetWorkshopResourceDamage   workshop.cpp:6740
namespace f4m_1401f6490 {
// src: PC_PDB_2019 0x1401f6490

class ActorValueInfo;

struct ActorValueOwner_1401f6490
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual float GetActorValue(const ActorValueInfo& arInfo);
};

struct ResourceDamageVisitor_1401f6490
{
    float* pResult;
    const ActorValueInfo* pResource;
};

struct WorkshopRef_1401f6490
{
    void* formVtable;                        // +0x00 TESForm
    void* sourceFiles;                       // +0x08
    uint32_t formFlags;                      // +0x10
    uint32_t formID;                         // +0x14
    uint16_t inGameFormFlags;                // +0x18
    uint8_t formType;                        // +0x1a
    void* handleRefVtable;                   // +0x20
    uint32_t handleRefCount;                 // +0x28
    void* activateEventSinkVtable;           // +0x30
    void* deathEventSinkVtable;              // +0x38
    void* stopHitEventSinkVtable;            // +0x40
    void* moveEventSinkVtable;               // +0x48
    void* animGraphHolderVtable;             // +0x50
    ActorValueOwner_1401f6490 actorValues;   // +0x58
    uint8_t referenceState[0xa0];            // +0x60
    void* extraList;                         // +0x100
};

extern void* DAT_1458dff40;
void ExtraDataList_ForEachLinkedRefChild(void* apExtraList, ResourceDamageVisitor_1401f6490* apVisitor, void* apKeyword);

// Sums the damage recorded against arResource on the workshop's linked objects.
float Workshop_GetWorkshopResourceDamage(WorkshopRef_1401f6490& arWorkshop, const ActorValueInfo& arResource)
{
    float fresult = 0.0f;
    if (arWorkshop.actorValues.GetActorValue(arResource) != 0.0f)
    {
        ResourceDamageVisitor_1401f6490 visitor;
        visitor.pResult = &fresult;
        visitor.pResource = &arResource;
        ExtraDataList_ForEachLinkedRefChild(arWorkshop.extraList, &visitor, DAT_1458dff40);
    }
    return fresult;
}
}   // namespace f4m_1401f6490

// @f4 0x1401faff0
// Workshop::AdjustComponentCount   workshop.cpp:184
namespace f4m_1401fb000 {
extern float DAT_1436dbbe8;

// src: the setting is named fWorkshopRepairComponentMult.
unsigned int GetWorkshopComponentCount(bool repairing, unsigned int count)
{
    if (repairing) {
        float scaled = count * DAT_1436dbbe8;
        count = static_cast<unsigned int>(scaled < 1.0f ? 1.0f : scaled);
    }
    return count;
}
}   // namespace f4m_1401fb000

// @f4 0x1401fc130
// PowerUtils::ItemIsPowerReceiver   workshop.cpp:2014
namespace f4m_1401fc140 {
struct BGSKeyword;
struct ActorValue;

extern unsigned __int64 DAT_1458df800;  // CanBePowered
extern unsigned __int64 DAT_1458df838;  // CanBePoweredAV
extern unsigned __int64 DAT_1458df8e0;  // PowerConnectionKeyword

// src: PDB 1.10.155 BSTSingletonImplicit<ActorValue>::QInstance
ActorValue* BSTSingletonImplicit_QInstance();

struct ActorValue  // src: PDB 1.10.155
{
    unsigned char pad0[0x348];
    ActorValue* pPOWER_RADIATION;
    unsigned char pad1[0x3F8 - 0x350];
    ActorValue* pWORKSHOP_SNAP_TRANSMITS_POWER;
    ActorValue* pWORKSHOP_POWER_CONNECTION;
};

struct IKeywordFormBase  // src: PDB 1.10.155
{
    virtual void slot0();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, void* apArgument);  // src: PDB 1.10.155
};

struct ActorValueOwner  // src: PDB 1.10.155
{
    virtual void slot0();
    virtual float GetActorValue(const ActorValue* apValue);  // src: PDB 1.10.155
    virtual void slot2();
    virtual float GetBaseActorValue(const ActorValue* apValue);  // src: PDB 1.10.155
};

struct TESObjectREFR  // src: PDB 1.10.155
{
    unsigned char pad[0x50];
    IKeywordFormBase keywordForm;
    ActorValueOwner actorValueOwner;
};

// PowerUtils::ItemIsPowerReceiver  // src: PDB 1.10.155
bool __fastcall PowerUtils_ItemIsPowerReceiver(TESObjectREFR* arRefr)
{
    IKeywordFormBase* keywords = &arRefr->keywordForm;

    if (keywords->HasKeyword(reinterpret_cast<BGSKeyword*>(DAT_1458df800), nullptr)
        || (DAT_1458df838 != 0
            && arRefr->actorValueOwner.GetActorValue(
                   reinterpret_cast<ActorValue*>(DAT_1458df838)) != 0.0f))
    {
        ActorValue* powerValues = BSTSingletonImplicit_QInstance();
        if (arRefr->actorValueOwner.GetActorValue(powerValues->pWORKSHOP_POWER_CONNECTION) == 0.0f
            && !keywords->HasKeyword(reinterpret_cast<BGSKeyword*>(DAT_1458df8e0), nullptr))
        {
            ActorValue* radiationValues = BSTSingletonImplicit_QInstance();
            if (arRefr->actorValueOwner.GetBaseActorValue(radiationValues->pPOWER_RADIATION) <= 0.0f)
            {
                ActorValue* transmitValues = BSTSingletonImplicit_QInstance();
                if (arRefr->actorValueOwner.GetActorValue(
                        transmitValues->pWORKSHOP_SNAP_TRANSMITS_POWER) == 0.0f)
                {
                    return true;
                }
            }
        }
    }
    return false;
}
}   // namespace f4m_1401fc140

// @f4 0x1401fc310
// PowerUtils::TransmitsPowerWhenSnapped   workshop.cpp:2004
namespace f4m_1401fc320 {
extern void *BSTSingletonImplicit_QInstance();

// src: reasoned test of a virtual scalar for the active registry property.
bool HasNonzeroRegistryScalar(void *object) {
  void *registry = BSTSingletonImplicit_QInstance();
  void *property = *reinterpret_cast<void **>(
      static_cast<uint8_t *>(registry) + 0x3F8);
  void *component = static_cast<uint8_t *>(object) + 0x58;
  typedef float (*Query)(void *, void *);
  float value = (*static_cast<Query **>(component))[1](component, property);
  if (value != 0.0f)
    return true;
  return false;
}
}   // namespace f4m_1401fc320

// @f4 0x1401fc3f0
// `anonymous namespace'::RewardWorkshopExperience   workshop.cpp:460
namespace f4m_1401fc400 {
// src: reasoned name unknown; kept as the placeholder.

class TBO_InstanceData;
class TESObjectREFR;
class TESObjectWEAP;
class BGSConstructibleObject : public TESForm {};

class TESValueForm {
public:
    static int GetFormValue(const TESForm* apForm, const TBO_InstanceData* apInstance);
};

class Actor {
public:
    void RewardExperience(float afAmount, bool abDirect, TESObjectREFR* apSource, TESObjectWEAP* apWeapon);
};

extern Actor* pPlayer;
extern float DAT_1436dbc00;
extern float DAT_1436dbc18;
extern float DAT_1436dbc30;

// Gives the player experience for building a workshop object, scaled by its value and capped.
void RewardWorkshopExperience_f(BGSConstructibleObject& arObject)
{
    float fMult = DAT_1436dbc00;
    float fBase = DAT_1436dbc18;
    float fExperience = floorf((float)TESValueForm::GetFormValue(&arObject, 0) * fMult + fBase);
    float fReward = 0.0f;
    if (fExperience >= 0.0f)
        fReward = fExperience;
    float fCap = DAT_1436dbc30;
    if (fReward >= fCap)
        fReward = fCap;
    pPlayer->RewardExperience(fReward, false, 0, 0);
}
}   // namespace f4m_1401fc400

// @f4 0x1401ffda0
// <lambda_0c7c8bb89cd00506b9e868a4b338ae87>::operator()   workshop.cpp:1326
namespace f4m_1401ffdb0 {
extern "C" float DAT_142c48d60;
extern "C" float DAT_1436dbbe8;

class TESBoundObject : public TESForm {};
class BGSComponent : public TESForm {};

class TESObjectREFR
{
public:
    unsigned int GetInventoryObjectCount(const TESBoundObject* apObject) const;
    unsigned int GetComponentItemCount(BGSComponent* apComponent, bool abIncludeScrap) const;
};

struct lambda_0c7c8bb89cd00506b9e868a4b338ae87
{
    const bool& useScaledCount;
    TESObjectREFR* const& inventory;
    unsigned char& hasMaterials;
    unsigned int& buildLimit;

    unsigned int operator()(TESForm* apForm, unsigned int auiCount) const;
};

// src: PC_PDB_2019 0x1401ffdb0
unsigned int lambda_0c7c8bb89cd00506b9e868a4b338ae87::operator()(TESForm* apForm, unsigned int auiCount) const
{
    unsigned int requiredCount;
    if (useScaledCount) {
        float minimum = DAT_142c48d60;
        float scaledCount = static_cast<float>(auiCount) * DAT_1436dbbe8;
        if (scaledCount >= minimum)
            minimum = scaledCount;
        requiredCount = static_cast<unsigned int>(minimum);
    } else {
        requiredCount = auiCount;
    }

    const unsigned int unavailable = 0;
    if (apForm && requiredCount) {
        unsigned int availableCount = unavailable;
        if (apForm->IsBoundObject()) {
            TESObjectREFR* container = inventory;
            availableCount = container->GetInventoryObjectCount(static_cast<TESBoundObject*>(apForm));
        }
        const unsigned char componentFormType = 8;
        if (apForm->cFormType == componentFormType)
            availableCount += inventory->GetComponentItemCount(static_cast<BGSComponent*>(apForm), true);

        if (availableCount < requiredCount) {
            hasMaterials = static_cast<unsigned char>(unavailable);
        } else {
            const float ratio = static_cast<float>(availableCount) / static_cast<float>(requiredCount);
            unsigned int affordable = static_cast<unsigned int>(floorf(ratio));
            if (buildLimit < affordable)
                affordable = buildLimit;
            buildLimit = affordable;
        }
    }
    return hasMaterials != unavailable;
}
}   // namespace f4m_1401ffdb0

// @f4 0x1401fff40
// SplineUtils::GetSplineSlack   workshop.cpp:1446
namespace f4m_1401fff50 {
extern float DAT_1436dbd20;
extern float DAT_142c48d60;
extern float DAT_1436dbd50;
extern float DAT_1436dbd38;

float SplineUtils_GetSplineSlack(float value)
{
    float limit = DAT_1436dbd20 * DAT_1436dbd20;
    float t = value;
    if (!(value < limit))
        t = limit;
    float f;
    if (limit != 0.0f)
        f = DAT_142c48d60 - (limit - t) / limit;
    else
        f = DAT_142c48d60;
    return (DAT_1436dbd50 - DAT_1436dbd38) * f + DAT_1436dbd38;
}
}   // namespace f4m_1401fff50

// @f4 0x140200580
// <lambda_7cb1745168a5ef10ad8964deffaf0890>::operator()   workshop.cpp:1576
namespace f4m_140200590 {
struct MarkerPoint {
  float x, y, z;
  MarkerPoint() {}
  MarkerPoint(float a, float b, float c) : x(a), y(b), z(c) {}
  MarkerPoint &operator=(const MarkerPoint &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
    return *this;
  }
};
struct __declspec(align(16)) MarkerVector : MarkerPoint {
  MarkerVector(float a, float b, float c) : MarkerPoint(a, b, c) {}
  MarkerVector(const MarkerPoint &p) : MarkerPoint(p.x, p.y, p.z) {}
  MarkerVector(__m128 v) { _mm_store_ps(&x, v); }
  MarkerVector operator+(const MarkerVector &p) const {
    return _mm_add_ps(packed(), p.packed());
  }
  MarkerVector operator*(float a) const {
    return _mm_mul_ps(packed(), _mm_set1_ps(a));
  }
  __m128 packed() const { return _mm_load_ps(&x); }
};
struct __declspec(align(16)) MarkerMatrix {
  float rotation[3][4];
  MarkerVector operator*(const MarkerPoint &v) const {
    return MarkerVector(
        v.x * rotation[0][0] + v.y * rotation[1][0] + v.z * rotation[2][0],
        v.x * rotation[0][1] + v.y * rotation[1][1] + v.z * rotation[2][1],
        v.x * rotation[0][2] + v.y * rotation[1][2] + v.z * rotation[2][2]);
  }
};
struct MarkerTransform {
  MarkerMatrix rotation;
  MarkerPoint translation;
  float scale;
  MarkerPoint apply(const MarkerPoint &v) const {
    return (rotation * v) * scale + MarkerVector(translation);
  }
  MarkerVector NiTransform_op_times(const MarkerPoint &) const;
};
struct MarkerNode {
  char sceneState[0x70];
  MarkerTransform world;
};
struct SceneOwner;
struct SceneOwnerMethods {
  void *baseMethods[4];
  MarkerNode *(*getNode)(SceneOwner *);
};
struct SceneOwner {
  SceneOwnerMethods *methods;
};
struct MarkerForm {
  char formState[0x1a];
  unsigned char type;
};
struct MarkerActor : MarkerForm {
  enum { FormType = 65 };
};
struct Marker {
  void *methods;
  void *parentName;
  void *type;
  float orientation[4];
  MarkerPoint position;
};
struct MarkerSearch {
  bool *present;
  SceneOwner **owner;
  MarkerForm **reference;
  MarkerTransform *transform;
  MarkerPoint *point;
  float *closestSquared;
  unsigned *exclude;
  bool *found;
  unsigned *closestType;
};
extern void *FixedStrings_strWorkshopPowerInputString;
extern void *FixedStrings_strWorkshopPowerOutputString;
extern void *FixedStrings_strWorkshopSnapPointString;
void *BSFixedString_QString(void **);
MarkerNode *BSConnectPoint_Parent_FindParent(Marker *, MarkerNode *, void *, MarkerNode *);
unsigned lambda_7cb17451_op_call(MarkerSearch *search, Marker *const &marker) {
  unsigned kind = marker->type == FixedStrings_strWorkshopPowerInputString   ? 1
                  : marker->type == FixedStrings_strWorkshopPowerOutputString ? 2
                                                  : 0;
  if (kind || marker->type == FixedStrings_strWorkshopSnapPointString) {
    *search->present = true;
    MarkerNode *root = (*search->owner)->methods->getNode(*search->owner);
    MarkerForm *form = *search->reference;
    MarkerActor *actor = form->type == MarkerActor::FormType
                             ? static_cast<MarkerActor *>(form)
                             : 0;
    MarkerPoint world;
    if (actor && root) {
      MarkerNode *parent =
          BSConnectPoint_Parent_FindParent(marker, root, BSFixedString_QString(&marker->parentName), 0);
      if (parent)
        world = parent->world.NiTransform_op_times(marker->position);
    } else
      world = search->transform->apply(marker->position);
    const MarkerPoint &point = *search->point;
    float dx = point.x - world.x;
    float dy = point.y - world.y;
    float dz = point.z - world.z;
    float distance = dx * dx + dy * dy + dz * dz;
    if (distance < *search->closestSquared &&
        (!kind || kind != *search->exclude)) {
      *search->found = true;
      *search->closestType = kind;
      *search->closestSquared = distance;
    }
  }
  return 1;
}
}   // namespace f4m_140200590

// @f4 0x140200b40
// SplineUtils::UpdateSpline   workshop.cpp:1753
namespace f4m_140200b50 {
// Three-component vector.
struct Point3
{
    float x;
    float y;
    float z;

    Point3() {}
    Point3(float px, float py, float pz) : x(px), y(py), z(pz) {}

    Point3 operator+(const Point3& other) const { return Point3(x + other.x, y + other.y, z + other.z); }
    Point3 operator-(const Point3& other) const { return Point3(x - other.x, y - other.y, z - other.z); }
    Point3 operator*(float scale) const { return Point3(x * scale, y * scale, z * scale); }
    float SquaredLength() const { return x * x + y * y + z * z; }
};

struct Path;
struct SceneNode;
struct ProcessManager;
struct Linker;

// Reference placed between two path points.
class SpanReference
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
    virtual void SetFlags(uint32_t flags);

    char unk08[0xf8];
    SceneNode* node;
};

extern float DAT_1436dbd20; // longest span
extern float DAT_1436dbd38; // scale of a zero-length span
extern float DAT_1436dbd50; // scale of the longest span
extern ProcessManager* TaskQueueInterface_pInstance;

void SplineUtils_GetSplineSnapPointLocation(Path* path, uint32_t index, Point3* point);
void TESObjectREFR_SetLocationOnReference(SpanReference* reference, const Point3* position);
void ExtraDataList_SetBendableSplineInfo(SceneNode* node, void* unused, float* scale, Point3* extent, void* data);
void TaskQueueInterface_QueueRebuildBendableSpline(ProcessManager* manager, SpanReference* reference, bool update, void* data);
bool Workshop_CheckSplineIntersections(Linker* linker, SpanReference* reference, Path* first, Path* second);
bool Workshop_IsSplineValid(SpanReference* reference);

// Centres the reference between the two path points, scales it by the span length and links it.
bool SplineUtils_UpdateSpline(Linker* linker, SpanReference* reference, Path* first, uint32_t firstIndex, Path* second,
                   uint32_t secondIndex)
{
    Point3 start;
    SplineUtils_GetSplineSnapPointLocation(first, firstIndex, &start);
    Point3 end;
    SplineUtils_GetSplineSnapPointLocation(second, secondIndex, &end);
    Point3 center = (start + end) * 0.5f;
    TESObjectREFR_SetLocationOnReference(reference, &center);
    Point3 delta = end - start;
    Point3 extent = delta * 0.5f;
    float squaredLength = delta.SquaredLength();
    float squaredLimit = DAT_1436dbd20 * DAT_1436dbd20;
    if (squaredLength >= squaredLimit)
        squaredLength = squaredLimit;
    float ratio = 1.0f;
    if (squaredLimit != 0.0f)
        ratio = 1.0f - (squaredLimit - squaredLength) / squaredLimit;
    float scale = (DAT_1436dbd50 - DAT_1436dbd38) * ratio + DAT_1436dbd38;
    ExtraDataList_SetBendableSplineInfo(reference->node, 0, &scale, &extent, 0);
    TaskQueueInterface_QueueRebuildBendableSpline(TaskQueueInterface_pInstance, reference, true, 0);
    reference->SetFlags(0x80000000);
    return !(linker && Workshop_CheckSplineIntersections(linker, reference, first, second)) && Workshop_IsSplineValid(reference);
}
}   // namespace f4m_140200b50

// @f4 0x140201140
// PowerUtils::ItemCanBePowered   workshop.cpp:1957
namespace f4m_140201150 {
struct Setting;
struct ConditionQuery
{
    virtual ~ConditionQuery();
    virtual bool Test(const Setting* setting, bool defaultValue);
};
struct FloatQuery
{
    virtual ~FloatQuery();
    virtual float GetValue(const Setting* setting);
};
struct SettingProvider
{
    uint8_t providerState[0x50];
    ConditionQuery condition;
    FloatQuery value;
};

extern Setting* DAT_1458df800;
extern Setting* DAT_1458df838;

bool PowerUtils_ItemCanBePowered(SettingProvider* provider)
{
    bool matched = provider->condition.Test(DAT_1458df800, false);
    if (!matched && DAT_1458df838)
    {
        if (provider->value.GetValue(DAT_1458df838) != 0.0f)
            return true;
        return false;
    }
    return matched;
}
}   // namespace f4m_140201150

// @f4 0x1402011a0
// PowerUtils::ItemIsPowerConnection   workshop.cpp:1976
namespace f4m_1402011b0 {
extern void* DAT_1458df8e0;

struct Stage0Probe {
    virtual void Slot0();
    virtual float Slot1(void* a);
};

struct Stage1Probe {
    virtual void Slot0();
    virtual bool Slot1(void* a, void* b);
};

struct Stage0Owner {
    char pad_000[0x400];
    void* field_400;
};

Stage0Owner* BSTSingletonImplicit_QInstance();

class Stage0Host {
public:
    char pad_000[0x50];
    Stage1Probe probe_50;
    Stage0Probe probe_58;

    bool PowerUtils_ItemIsPowerConnection();
};

bool Stage0Host::PowerUtils_ItemIsPowerConnection()
{
    Stage0Owner* owner = BSTSingletonImplicit_QInstance();
    float v = probe_58.Slot1(owner->field_400);
    if (v != 0.0f || probe_50.Slot1(DAT_1458df8e0, nullptr)) {
        return true;
    }
    return false;
}
}   // namespace f4m_1402011b0

// @f4 0x1402033f0
// <lambda_188a7328ca9b6a3e26927890c0dcb10e>::operator()   workshop.cpp:2576
namespace f4m_140203400 {
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);
extern "C" void* BSTSingletonImplicit_QInstance();

struct Cls_140203400 {
    uint8_t* flag;
};

struct Arg_140203400 {
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" bool lambda_188a7328_op_call(Cls_140203400* self, Arg_140203400* arg)
{
    uint8_t* p = self->flag;
    *p = (arg->unk04 != 0);
    if (*self->flag == 0) {
        void* rdi = TESForm_GetFormByNumericID(arg->unk00);
        if (rdi != nullptr) {
            void* rax = BSTSingletonImplicit_QInstance();
            void** vtbl = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(rdi) + 0x58);
            void* rdx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x3f8);
            float f = reinterpret_cast<float(*)(void*, void*)>(vtbl[1])(reinterpret_cast<uint8_t*>(rdi) + 0x58, rdx);
            if (f != 0.0f) {
                *self->flag = 1;
            }
        }
    }
    return *self->flag == 0;
}
}   // namespace f4m_140203400

// @f4 0x1402038e0
// PowerUtils::UpdateReferencePower   workshop.cpp:3791
namespace f4m_1402038f0 {
extern const float DAT_142c48d60;
extern unsigned char FixedStrings_strPowered[];
extern unsigned char FixedStrings_strUnpowered[];
extern unsigned __int64 DAT_1458df800;
extern unsigned __int64 DAT_1458df838;
extern unsigned __int64 DAT_1458e0ae8;

namespace
{
struct NiMatrix3
{
    float m[12];
};

struct NiTransform
{
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

struct ActorValue
{
    char gap[0xd8];
    void* pHEALTH;
};

struct BSHandleRefObject
{
    virtual void Unused() {}
    virtual void DeleteThis() {}
    long m_uiRefCount;
};

struct IAnimationGraphManagerHolder
{
    virtual void Unused() {}
    virtual void NotifyAnimationGraphImpl(const void* name) {}
};

struct IKeywordFormBase
{
    virtual void Unused() {}
    virtual bool HasKeyword(void* keyword, void* arg) { return false; }
};

struct ActorValueOwner
{
    virtual void Unused() {}
    virtual float GetActorValue(void* value) { return 0.0f; }
};

struct TESObjectREFR
{
    char base[0x1a];
    unsigned char cFormType;
    char gap0[5];
    BSHandleRefObject handleRef;
    char gap1[0x18];
    IAnimationGraphManagerHolder animGraph;
    IKeywordFormBase keywordBase;
    ActorValueOwner valueOwner;
};

struct ActorTurret
{
    char gap[0x58];
    ActorValueOwner valueOwner;
};

struct PowerOnEvent
{
    void* pItem;
    void* pPowerSource;
};

struct PowerOffEvent
{
    void* pReference;
};
} // namespace

extern "C"
{
void* BSTSingletonImplicit_QInstance();
void* Workshop_IsTurret(void*);
bool Workshop_IsMannequin(void*);
unsigned char Workshop_GetNavmeshLayer(void*);
void* Workshop_QSource();
void* Workshop_QSource_2();
void BSTEventSource_Notify(void*, const PowerOffEvent*);
void BSTEventSource_Notify_2(void*, const PowerOnEvent*);
void TESObjectLIGH_SwitchLight(void*, bool);
void TESObjectREFR_GetTransform(void*, NiTransform*);
void Actor_SetUnconscious(void*, bool);
bool Actor_IsImmobile(void*);
void DynamicNavmesh_UpdateNavmeshTransformsForObject(void*, void*, NiTransform*, unsigned char);
} // extern "C"

namespace PowerUtils
{

void UpdateReferencePower(TESObjectREFR& arReference, bool abDeactivated) // src: PC_PDB_2019 0x1402038f0
{
    TESObjectREFR* ref = &arReference;
    bool canPower = ref->keywordBase.HasKeyword((void*)DAT_1458df800, nullptr);
    void* actor = nullptr;

    if (!canPower)
    {
        void* poweredAV = (void*)DAT_1458df838;
        if (poweredAV != nullptr)
            canPower = ref->valueOwner.GetActorValue(poweredAV) != 0.0f;
    }

    if (canPower)
    {
        if (abDeactivated)
        {
            PowerOffEvent offEvent;
            offEvent.pReference = ref;
            _InterlockedIncrement(&ref->handleRef.m_uiRefCount);
            void* source = Workshop_QSource();
            BSTEventSource_Notify(source, &offEvent);
            if (offEvent.pReference != nullptr)
            {
                BSHandleRefObject* handle = (BSHandleRefObject*)((char*)offEvent.pReference + 0x20);
                if ((_InterlockedDecrement(&handle->m_uiRefCount) & 0x3ff) == 0)
                    handle->DeleteThis();
            }
            ref->animGraph.NotifyAnimationGraphImpl(&FixedStrings_strUnpowered);
        }
        else
        {
            PowerOnEvent onEvent;
            onEvent.pItem = ref;
            _InterlockedIncrement(&ref->handleRef.m_uiRefCount);
            onEvent.pPowerSource = nullptr;
            void* source = Workshop_QSource_2();
            BSTEventSource_Notify_2(source, &onEvent);
            if (onEvent.pPowerSource != nullptr)
            {
                BSHandleRefObject* handle = (BSHandleRefObject*)((char*)onEvent.pPowerSource + 0x20);
                if ((_InterlockedDecrement(&handle->m_uiRefCount) & 0x3ff) == 0)
                    handle->DeleteThis();
            }
            if (onEvent.pItem != nullptr)
            {
                BSHandleRefObject* handle = (BSHandleRefObject*)((char*)onEvent.pItem + 0x20);
                if ((_InterlockedDecrement(&handle->m_uiRefCount) & 0x3ff) == 0)
                    handle->DeleteThis();
            }
            ref->animGraph.NotifyAnimationGraphImpl(&FixedStrings_strPowered);
        }

        void* navActor = ref->cFormType == 0x41 ? ref : nullptr;
        if (navActor == nullptr)
        {
            NiTransform parentXF;
            parentXF.m_fScale = DAT_142c48d60;
            TESObjectREFR_GetTransform(ref, &parentXF);
            void* navmesh = (void*)DAT_1458e0ae8;
            unsigned char layer = Workshop_GetNavmeshLayer(ref);
            DynamicNavmesh_UpdateNavmeshTransformsForObject(navmesh, ref, &parentXF, layer);
        }
    }

    TESObjectLIGH_SwitchLight(ref, abDeactivated);

    actor = ref->cFormType == 0x41 ? ref : nullptr;
    if (actor != nullptr && Actor_IsImmobile(actor) && !Workshop_IsMannequin(ref))
    {
        void* turret = Workshop_IsTurret(ref);
        if (turret == nullptr)
        {
            if (canPower)
                Actor_SetUnconscious(actor, abDeactivated);
        }
        else
        {
            ActorValue* values = (ActorValue*)BSTSingletonImplicit_QInstance();
            float health = ((ActorTurret*)turret)->valueOwner.GetActorValue(values->pHEALTH);
            if (health > 0.0f && canPower)
                Actor_SetUnconscious(actor, abDeactivated);
        }
    }
}

} // namespace PowerUtils
}   // namespace f4m_1402038f0

// @f4 0x140203f30
// SoundUtils::RefWantsAcousticSpace   workshop.cpp:4114
namespace f4m_140203f40 {
class ActorValueInfo : public TESForm {
public:
    enum { kFormType = 0x62 };
};
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const = 0;
};
class TESObjectREFR {
public:
    const ActorValueOwner& ActorValues() const {
        return *reinterpret_cast<const ActorValueOwner*>(reinterpret_cast<const char*>(this) + 0x58);
    }
};
class BGSDefaultObject : public TESForm {
public:
    TESForm* object;
    template <class T> T* Get() const {
        T* value = 0;
        if (object && object->cFormType == T::kFormType)
            value = static_cast<T*>(object);
        return value;
    }
};
// src: STRING "WorkshopAcousticSpaceAV_DO"
extern "C" BGSDefaultObject WorkshopAcousticSpaceAV_DO_f;
namespace SoundUtils {
    // src: PC_PDB_2019 0x140203f40
    bool RefWantsAcousticSpace(const TESObjectREFR& reference)
    {
        bool wantsAcousticSpace = false;
        if (const ActorValueInfo* value = WorkshopAcousticSpaceAV_DO_f.Get<ActorValueInfo>())
            wantsAcousticSpace = reference.ActorValues().GetActorValue(*value) != 0.0f;
        return wantsAcousticSpace;
    }
}
}   // namespace f4m_140203f40

// @f4 0x140204e20
// Workshop::ItemStacksWhenSnapped   workshop.cpp:4622
namespace f4m_140204e30 {
struct Callback
{
    virtual void unknown000();
    virtual float unknown008(void* value);
};

struct Object
{
    uint8_t unknown000[0x58];
    Callback unknown058;
};

extern void* DAT_1458dfd58;

bool Workshop_ItemStacksWhenSnapped(Object* object)
{
    void* value = DAT_1458dfd58;
    if (value != NULL)
    {
        if (object->unknown058.unknown008(value) != 0.0f)
        {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140204e30

// @f4 0x14020a090
// Workshop::IsPlacementLocationInsideFrustum   workshop.cpp:11823
namespace f4m_14020a0a0 {
struct NiPoint3 {
  float x, y, z;

  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 NiPoint3_UnitCross(const NiPoint3 &other) const;
  NiPoint3 operator+(const NiPoint3 &other) const {
    return NiPoint3(x + other.x, y + other.y, z + other.z);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  float Dot(const NiPoint3 &other) const {
    return x * other.x + y * other.y + z * other.z;
  }
  NiPoint3 Cross(const NiPoint3 &v) const {
    return NiPoint3(y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x);
  }

  NiPoint3 operator*(float scale) const {
    return NiPoint3(x * scale, y * scale, z * scale);
  }
  NiPoint3 UnitCross(const NiPoint3 &other) const {
    NiPoint3 normal = Cross(other);
    float length = sqrtf(normal.Dot(normal));
    if (length > 1.0e-6f) {
      float inverseLength = 1.0f / length;
      return normal * inverseLength;
    }
    return NiPoint3(0.0f, 0.0f, 0.0f);
  }
};

extern const NiPoint3 NiPoint3_UNIT_Z;
extern bool Workshop_bAdjustMode;
extern NiPoint3 Workshop_PlacementItemTranslLS;
struct PlacementAxis {
  NiPoint3 origin;
  NiPoint3 direction;
};

struct PlacementTarget;
extern PlacementTarget *Main_WorldRootCamera();
extern bool PointInFrustum_f(const NiPoint3 &, PlacementTarget *, float);
extern const float DAT_1436dbe40;

bool Workshop_IsPlacementLocationInsideFrustum(const PlacementAxis &axis) {
  NiPoint3 right;
  {
    NiPoint3 result = NiPoint3_UNIT_Z.NiPoint3_UnitCross(axis.direction);
    right = result;
  }
  NiPoint3 up =
      !Workshop_bAdjustMode ? right.UnitCross(axis.direction) : NiPoint3_UNIT_Z;
  NiPoint3 forward = !Workshop_bAdjustMode ? axis.direction : right.UnitCross(up);
  return PointInFrustum_f(axis.origin + forward * Workshop_PlacementItemTranslLS.y +
                           right * Workshop_PlacementItemTranslLS.x + up * Workshop_PlacementItemTranslLS.z,
                       Main_WorldRootCamera(), DAT_1436dbe40);
}
}   // namespace f4m_14020a0a0

// @f4 0x14020a7c0
// Workshop::UpdatePlacementItemTransl   workshop.cpp:12300
namespace f4m_14020a7d0 {
struct NiPoint3 {
    float x, y, z;

    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3 NiPoint3_UnitCross(const NiPoint3& other) const;
    NiPoint3 operator-(const NiPoint3& other) const {
        return NiPoint3(x - other.x, y - other.y, z - other.z);
    }
    float Dot(const NiPoint3& other) const {
        return x * other.x + y * other.y + z * other.z;
    }
    NiPoint3 Cross(const NiPoint3 &v) const {
        return NiPoint3(y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x);
    }

    NiPoint3 operator*(float scale) const {
        return NiPoint3(x * scale, y * scale, z * scale);
    }
    NiPoint3 UnitCross(const NiPoint3& other) const {
        NiPoint3 normal = Cross(other);
        float length = sqrtf(normal.Dot(normal));
        if (length > 1.0e-6f) {
            float inverseLength = 1.0f / length;
            return normal * inverseLength;
        }
        return NiPoint3(0.0f, 0.0f, 0.0f);
    }
};

extern const NiPoint3 NiPoint3_UNIT_Z;
extern bool Workshop_bAdjustMode;
extern NiPoint3 Workshop_PlacementItemTranslLS;
struct PlacementAxis {
    NiPoint3 origin;
    NiPoint3 direction;
};

void Workshop_UpdatePlacementItemTransl(const NiPoint3& position, const PlacementAxis& axis) {
    NiPoint3 offset = position - axis.origin;
    NiPoint3 right = NiPoint3_UNIT_Z.NiPoint3_UnitCross(axis.direction);
    NiPoint3 up = !Workshop_bAdjustMode ? right.UnitCross(axis.direction) : NiPoint3_UNIT_Z;
    NiPoint3 forward = !Workshop_bAdjustMode ? axis.direction : right.UnitCross(up);
    Workshop_PlacementItemTranslLS.x = right.Dot(offset);
    Workshop_PlacementItemTranslLS.y = forward.Dot(offset);
    Workshop_PlacementItemTranslLS.z = up.Dot(offset);
}
}   // namespace f4m_14020a7d0

// @f4 0x14020b280
// Workshop::UpdateItemHoldDistance   workshop.cpp:13872
namespace f4m_14020b290 {
// Steps the current value (DAT_1458dfe44) up or down by the step rate (DAT_1436dbeb8) times `delta`, clamped to the
// maximum (DAT_1436dbe58) going up and the minimum (Workshop_fKeepDistanceFromContextCamera) going down, then applies it (Workshop_CheckFreeMovePosition); when
// applying fails the previous value is restored. Real names unknown.

extern float DAT_1436dbeb8;   // step rate
extern float DAT_1436dbe58;   // maximum
extern float Workshop_fKeepDistanceFromContextCamera;   // minimum
extern float DAT_1458dfe44;   // current value

bool Workshop_CheckFreeMovePosition();

struct Handler14020b290
{
    void Step(bool increase, float delta);
};

void Handler14020b290::Step(bool increase, float delta)
{
    float value = DAT_1436dbeb8 * delta;
    float previous = DAT_1458dfe44;
    if (!increase)
        value = -value;
    value += previous;
    if (increase) {
        if (value < DAT_1436dbe58)
            DAT_1458dfe44 = value;
        else
            DAT_1458dfe44 = DAT_1436dbe58;
    } else {
        if (value > Workshop_fKeepDistanceFromContextCamera)
            DAT_1458dfe44 = value;
        else
            DAT_1458dfe44 = Workshop_fKeepDistanceFromContextCamera;
    }
    if (!Workshop_CheckFreeMovePosition())
        DAT_1458dfe44 = previous;
}
}   // namespace f4m_14020b290

// @f4 0x1402103e0
// <lambda_fda6ddcdd01e48a537b905f57e561536>::operator()   workshop.cpp:6363
namespace f4m_1402103f0 {
class Target_1402103f0
{
public:
    virtual void v00(); virtual void v01(); virtual void v02();
    virtual float GetValue();
    virtual void v04(); virtual void v05();
    virtual void Subtract(int mode, void* arg, float amount);
    virtual void v07();
    virtual void Add(void* arg, float amount);
};

struct Owner_1402103f0
{
    char pad00[0x58];
    Target_1402103f0 target;        // 0x58
};

struct Context_1402103f0
{
    Owner_1402103f0* owner;         // 0x00
    bool* negate;                   // 0x08
};

int lambda_fda6ddcd_op_call(Context_1402103f0* ctx, void* arg)
{
    float value = ctx->owner->target.GetValue();
    if (value != 0.0f)
    {
        if (*ctx->negate)
            ctx->owner->target.Subtract(2, arg, -value);
        else
            ctx->owner->target.Add(arg, value);
    }
    return 1;
}
}   // namespace f4m_1402103f0

// @f4 0x140210670
// <lambda_73807de327c5e06590db18ed952c45a5>::operator()   workshop.cpp:6437
namespace f4m_140210680 {
class ActorValueInfo;

enum ACTOR_VALUE_MODIFIER {
    ACTOR_VALUE_MODIFIER_PERMANENT,
    ACTOR_VALUE_MODIFIER_TEMPORARY,
    ACTOR_VALUE_MODIFIER_DAMAGE,
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& info);
    virtual float GetPermanentActorValue(const ActorValueInfo& info);
    virtual float GetBaseActorValue(const ActorValueInfo& info);
    virtual void SetBaseActorValue(const ActorValueInfo& info, float value);
    virtual void ModBaseActorValue(const ActorValueInfo& info, float delta);
    virtual void ModActorValue(ACTOR_VALUE_MODIFIER modifier, const ActorValueInfo& info, float delta);
    virtual float GetModifier(ACTOR_VALUE_MODIFIER modifier, const ActorValueInfo& info);
    virtual void RestoreActorValue(const ActorValueInfo& info, float amount);
};

// The reference's actor value interface sits at +0x58.
class ObjectReference {
public:
    ActorValueOwner& GetActorValueOwner() { return *reinterpret_cast<ActorValueOwner*>(reinterpret_cast<uint8_t*>(this) + 0x58); }
};

// Per-value visitor: clears damage from values the reference has a base for.
struct ResetDamageVisitor {
    int lambda_73807de3_op_call(const ActorValueInfo& arInfo) const;

    ObjectReference& ref;
    const bool& clearDamage;
    const bool& restoreDamage;
};

int ResetDamageVisitor::lambda_73807de3_op_call(const ActorValueInfo& arInfo) const
{
    float base = ref.GetActorValueOwner().GetBaseActorValue(arInfo);
    if (base != 0.0f) {
        float damage = ref.GetActorValueOwner().GetModifier(ACTOR_VALUE_MODIFIER_DAMAGE, arInfo);
        if (clearDamage && damage == 0.0f) {
            ref.GetActorValueOwner().ModActorValue(ACTOR_VALUE_MODIFIER_DAMAGE, arInfo, -base);
        } else if (restoreDamage && damage < 0.0f) {
            ref.GetActorValueOwner().RestoreActorValue(arInfo, 1.0f - damage);
        }
    }
    return 1;
}
}   // namespace f4m_140210680

// @f4 0x140210830
// <lambda_b030d93a28416e4633fac2b0af906460>::operator()   workshop.cpp:6630
namespace f4m_140210840 {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

class ActorValueInfo;
class Actor;

enum ACTOR_VALUE_MODIFIER {
    kAVMod_Permanent = 0,
    kAVMod_Temporary = 1,
    kAVMod_Damage = 2
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo) const;
    virtual void SetBaseActorValue(const ActorValueInfo& arInfo, float afValue);
    virtual void ModBaseActorValue(const ActorValueInfo& arInfo, float afValue);
    virtual void ModActorValue(ACTOR_VALUE_MODIFIER aeMod, const ActorValueInfo& arInfo, float afValue);
};

class RefBase : public TESForm {
public:
    uint64_t m_unk20;
    uint64_t m_unk28;
    uint64_t m_unk30;
    uint64_t m_unk38;
    uint64_t m_unk40;
    uint64_t m_unk48;
    uint64_t m_unk50;
};

class TESObjectREFR : public RefBase, public ActorValueOwner {
public:
    Actor* AsActor() {
        return cFormType == 0x41 ? reinterpret_cast<Actor*>(this) : 0;
    }

    const Actor* AsActor() const {
        return cFormType == 0x41 ? reinterpret_cast<const Actor*>(this) : 0;
    }
};

class Actor : public TESObjectREFR {
public:
    bool IsImmobile() const;
};

namespace Workshop {
bool IsMannequin(const TESObjectREFR* apRef);
bool CanProduce(TESObjectREFR& arRef);
}

extern ActorValueInfo* DAT_1459dc670;

inline bool CanClampActor(const TESObjectREFR* apRef) {
    const Actor* pActor = apRef ? apRef->AsActor() : 0;
    if (!pActor || !pActor->IsImmobile()) {
        return true;
    }
    return Workshop::IsMannequin(apRef);
}

template <class T>
struct NiPointer {
    T* m_pObject;

    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
    operator T*() const { return m_pObject; }
};

struct WorkshopValueVisitor {
    NiPointer<TESObjectREFR>& rpSource;
    NiPointer<TESObjectREFR>& rpTarget;

    BSContainer::ForEachResult lambda_b030d93a_op_call(const ActorValueInfo& arInfo) const;
};

// src: PC_PDB_2019 0x140210840
BSContainer::ForEachResult WorkshopValueVisitor::lambda_b030d93a_op_call(const ActorValueInfo& arInfo) const {
    float fValue = rpSource->GetBaseActorValue(arInfo);
    if (rpSource->AsActor() && CanClampActor(rpSource)) {
        if (&arInfo == DAT_1459dc670 && fValue > 1.0f) {
            fValue = 1.0f;
        }
    }
    if (fValue != 0.0f) {
        rpTarget->ModBaseActorValue(arInfo, fValue);
        if (!Workshop::CanProduce(*rpSource)) {
            rpTarget->ModActorValue(kAVMod_Damage, arInfo, -fValue);
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140210840

// @f4 0x140210c40
// <lambda_62556a53dcfbad14df71c0f619cc4df0>::operator()   workshop.cpp:6793
namespace f4m_140210c50 {
// addr: 0x140210c50
// src: PC_PDB_2019 0x140210c50
// src: public symbol name, PC_PDB_2019 0x140210c50

struct BGSKeyword_140210c50;
struct ActorValueInfo_140210c50;
struct PowerGrid_140210c50;
struct WorkshopExtraData_140210c50;

extern BGSKeyword_140210c50* DAT_1458df800;
extern ActorValueInfo_140210c50* DAT_1458df838;

struct ActorValue_140210c50
{
    char pad[0x350];
    ActorValueInfo_140210c50* pPowerRequired;
};

ActorValue_140210c50& BSTSingletonImplicit_QInstance() throw();

struct IKeywordFormBase_140210c50
{
    virtual void V00() throw();
    virtual bool HasKeyword(const BGSKeyword_140210c50* keyword, const void* data) const throw();
};

struct ActorValueOwner_140210c50
{
    virtual void V00() throw();
    virtual float GetActorValue(const ActorValueInfo_140210c50& info) const throw();
    virtual void V02() throw();
    virtual float GetBaseActorValue(const ActorValueInfo_140210c50& info) const throw();
};

struct BSHandleRefObject_140210c50
{
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;
};

struct TESForm_140210c50
{
    virtual void V00() throw();
    char pad08[0x18];
};

struct EventSinks_140210c50
{
    virtual void V00() throw();
    char pad38[0x18];
};

struct TESObjectREFR_140210c50 : TESForm_140210c50, BSHandleRefObject_140210c50, EventSinks_140210c50, IKeywordFormBase_140210c50, ActorValueOwner_140210c50
{
};

struct NiPointer_140210c50
{
    TESObjectREFR_140210c50* m_pObject;
    NiPointer_140210c50(TESObjectREFR_140210c50* p) throw() : m_pObject(p) {}
    ~NiPointer_140210c50() throw()
    {
        if (m_pObject)
        {
            BSHandleRefObject_140210c50* o = m_pObject;
            if ((_InterlockedDecrement(&o->m_uiRefCount) & 0x3ff) == 0)
                o->DeleteThis();
        }
    }
    TESObjectREFR_140210c50* operator->() const throw() { return m_pObject; }
    operator TESObjectREFR_140210c50*() const throw() { return m_pObject; }
};

bool BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t* handle, TESObjectREFR_140210c50*& out) throw();
PowerGrid_140210c50* Workshop_ExtraData_GetPowerGrid(WorkshopExtraData_140210c50* pExtraData, TESObjectREFR_140210c50& ref) throw();

struct WorkshopLambda_140210c50
{
    bool* pResult;
    WorkshopExtraData_140210c50** ppExtraData;
    int lambda_62556a53_op_call(const uint32_t& arhItem) const throw();
};

int WorkshopLambda_140210c50::lambda_62556a53_op_call(const uint32_t& arhItem) const throw()
{
    TESObjectREFR_140210c50* pRef = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&arhItem, pRef);
    NiPointer_140210c50 spitem(pRef);
    if (spitem)
    {
        if (spitem->HasKeyword(DAT_1458df800, 0)
            || (DAT_1458df838 && spitem->GetActorValue(*DAT_1458df838) != 0.0f))
        {
            ActorValueOwner_140210c50* owner = spitem.m_pObject;
            const ActorValueInfo_140210c50& info = *BSTSingletonImplicit_QInstance().pPowerRequired;
            if (owner->GetBaseActorValue(info) > 0.0f)
            {
                bool hasGrid = Workshop_ExtraData_GetPowerGrid(*ppExtraData, *spitem) != 0;
                *pResult &= hasGrid;
            }
        }
    }
    return *pResult ? 1 : 0;
}
}   // namespace f4m_140210c50

// @f4 0x140214e90
// <lambda_d1f6400f8d8198a2f856be4cd3bde3ae>::operator()   workshop.cpp:9954
namespace f4m_140214ea0 {
// addr: 0x140214ea0
// src: reasoned

class Base140214ea0
{
};

class ActorValue : public Base140214ea0
{
public:
    char pad[0x400];
    void* unk400;
};

template <class T>
class BSTSingletonImplicit : public Base140214ea0
{
public:
    static T& QInstance();
};

class SubObj140214ea0
{
public:
    const void* const* vtable;
};

class TESObjectREFR : public Base140214ea0
{
public:
    const void* const* vtable;
    char pad[0x48];
    SubObj140214ea0 a50;
    SubObj140214ea0 b58;
};

class Owner140214ea0
{
public:
    TESObjectREFR** unk00;
};

typedef void* (*GetFn)(TESObjectREFR*);
typedef float (*FloatFn)(SubObj140214ea0*, void*);
typedef bool (*CheckFn)(SubObj140214ea0*, void*, int);

extern void* DAT_1458df8e0;
namespace Workshop { bool CheckSplineConnectionDistance(const TESObjectREFR& a, const TESObjectREFR& b); }
void SetHightlightedItem(void* data);

int lambda_d1f6400f_op_call(Owner140214ea0* owner, TESObjectREFR* target)
{
    if (!target)
        return 1;
    ActorValue& av = BSTSingletonImplicit<ActorValue>::QInstance();
    if (((FloatFn)target->b58.vtable[1])(&target->b58, av.unk400) == 0.0f)
    {
        if (!((CheckFn)target->a50.vtable[1])(&target->a50, DAT_1458df8e0, 0))
            return 1;
    }
    if (!((GetFn)target->vtable[0x460 / 8])(target))
        return 1;
    TESObjectREFR* cur = *owner->unk00;
    if (cur == target)
        return 1;
    if (cur && !Workshop::CheckSplineConnectionDistance(*cur, *target))
        return 1;
    SetHightlightedItem(((GetFn)target->vtable[0x460 / 8])(target));
    return 1;
}
}   // namespace f4m_140214ea0

// @f4 0x140217140
// Workshop::GetPlacementRestrictions   workshop.cpp:11490
namespace f4m_140217150 {
class TESForm {
public:
    virtual ~TESForm();
    uint64_t unk8;
    uint64_t unk10;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t formType;  // +0x1a
};

class ActorValueInfo : public TESForm {
};

enum { kFormType_AVIF = 0x62 };

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& akInfo) const;
};

class TESObjectREFR {
public:
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    ActorValueOwner actorValueOwner;  // +0x58 (ActorValueOwner base)
    bool IsSpline() const;
};

extern TESForm* DAT_1458e0100;
extern TESForm* DAT_1458e0090;
extern TESForm* DAT_1458e00c8;

static inline ActorValueInfo* AsActorValueInfo(TESForm* apForm)
{
    if (apForm && apForm->formType == kFormType_AVIF)
        return static_cast<ActorValueInfo*>(apForm);
    return 0;
}

namespace Workshop {

enum PlacementRestrictions {
    PR_NONE = 0,
    PR_ONE = 1,
    PR_TWO = 2,
    PR_THREE = 3
};

// src: PC_PDB_2019 0x140217150
PlacementRestrictions GetPlacementRestrictions(TESObjectREFR const& arRef)
{
    PlacementRestrictions eResult = PR_NONE;
    if (!arRef.IsSpline()) {
        ActorValueInfo* pFirst = AsActorValueInfo(DAT_1458e0100);
        if (pFirst && arRef.actorValueOwner.GetActorValue(*pFirst) != 0.0f) {
            eResult = PR_THREE;
        } else {
            ActorValueInfo* pSecond = AsActorValueInfo(DAT_1458e0090);
            ActorValueInfo* pThird = AsActorValueInfo(DAT_1458e00c8);
            if (pSecond && arRef.actorValueOwner.GetActorValue(*pSecond) != 0.0f)
                eResult = PR_ONE;
            else if (pThird && arRef.actorValueOwner.GetActorValue(*pThird) != 0.0f)
                eResult = PR_TWO;
        }
    }
    return eResult;
}

}
}   // namespace f4m_140217150

// @f4 0x1402173f0
// Workshop::CheckPlayerPosition   workshop.cpp:11849
namespace f4m_140217400 {
class TESObjectREFR;

namespace Workshop {
struct BuildableAreaEvent {
    bool outsideBuildableArea;
};
}

template <class Event>
class BSTEventSource {
public:
    void Notify(const Event& event);
};

extern "C" TESObjectREFR* pPlayer; // Player character.
extern "C" float fPlayerOutsideBuildAreaTimer;         // Remaining time before an automatic Workshop exit.
extern "C" SettingT<GameSettingCollection> Workshop_fPlayerOutsideBuildAreaTimerDuration; // fPlayerOutsideBuildAreaTimerDuration
extern "C" float DAT_145b5b6d0; // Frame time.
extern "C" bool Workshop_ExitSignaled;   // Exit requested.
extern "C" bool Workshop_AllowReentryOnExit;   // Automatic exit.
extern SettingT<GameSettingCollection> sWorkshopOutsideBuildableAreaMessage;
extern SettingT<GameSettingCollection> sWorkshopLeaveWorkshopModeMessage;
extern SettingT<GameSettingCollection> sWorkshopAutExitCanceledMessage;

int FormatTextBuffer(char* buffer, size_t capacity, const char* format, ...);

namespace SendHUDMessage {
void ShowHUDMessage(const char* message, const char* sound, bool cancel, bool queue);
}

namespace Workshop {
bool IsReferenceWithinBuildableArea(const TESObjectREFR& workshop, const TESObjectREFR& reference);

template <class Event>
BSTEventSource<Event>& QSource();

// src: PC_PDB_2019 0x140217400
void CheckPlayerPosition(TESObjectREFR* workshop)
{
    bool outside = false;
    if (workshop)
        outside = !IsReferenceWithinBuildableArea(*workshop, *pPlayer);

    if (outside) {
        if (fPlayerOutsideBuildAreaTimer == 0.0f) {
            fPlayerOutsideBuildAreaTimer = Workshop_fPlayerOutsideBuildAreaTimerDuration.uValue.f;
            BuildableAreaEvent event = { true };
            QSource<BuildableAreaEvent>().Notify(event);
            char message[260];
            FormatTextBuffer(message, sizeof(message), sWorkshopOutsideBuildableAreaMessage.uValue.str,
                             static_cast<double>(Workshop_fPlayerOutsideBuildAreaTimerDuration.uValue.f));
            SendHUDMessage::ShowHUDMessage(message, nullptr, true, true);
        } else {
            fPlayerOutsideBuildAreaTimer -= DAT_145b5b6d0;
            if (!(fPlayerOutsideBuildAreaTimer > 0.0f)) {
                SendHUDMessage::ShowHUDMessage(sWorkshopLeaveWorkshopModeMessage.uValue.str, nullptr, true, true);
                Workshop_ExitSignaled = true;
                Workshop_AllowReentryOnExit = true;
                fPlayerOutsideBuildAreaTimer = 0.0f;
            }
        }
    } else if (fPlayerOutsideBuildAreaTimer > 0.0f) {
        SendHUDMessage::ShowHUDMessage(sWorkshopAutExitCanceledMessage.uValue.str, nullptr, true, true);
        BuildableAreaEvent event = { false };
        QSource<BuildableAreaEvent>().Notify(event);
        fPlayerOutsideBuildAreaTimer = 0.0f;
    }
}
}
}   // namespace f4m_140217400

// @f4 0x140225090
// BSTScatterTableBase<BSTScatterTableTraits<PowerUtils::GridConnection,PowerUtils::GridConnection,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>,BSTScatterTableHeapAll   bstscattertable.h:1505
namespace f4m_1402250a0 {
// src: PC_PDB_2019 0x1402250a0

namespace BSContainer
{
	enum ForEachResult
	{
		kAbort = 0,
		kContinue = 1
	};
}

class ActorValueInfo;

struct ActorValue
{
	char pad00[0x3F8];
	ActorValueInfo* pWORKSHOP_SNAP_TRANSMITS_POWER;
};

class ActorValueOwner
{
public:
	virtual ~ActorValueOwner();
	virtual float GetValue(const ActorValueInfo& aInfo) const;
};

class TESForm;
extern "C" TESForm* TESForm_GetFormByNumericID(uint32_t aID);
extern "C" ActorValue* BSTSingletonImplicit_QInstance();

class TESForm
{
public:
	char pad00[0x58];
	ActorValueOwner avOwner;
};

namespace PowerUtils
{
	struct GridConnection
	{
		uint32_t uiConnection;
		uint32_t uiConnector;
	};
}

class BSTSetKeyValuePolicy;

template <class T>
class BSTScatterTableDefaultHashPolicy;

template <class T>
class BSTScatterTableHeapAllocator;

template <class Key, class Value, class KeyValuePolicy>
struct BSTScatterTableEntry
{
	Value Item;
	BSTScatterTableEntry* pNext;
};

template <class Key, class Value, class KeyValuePolicy, class HashPolicy, class Allocator, int N>
class BSTScatterTableTraits
{
};

template <class T, template <class> class HashPolicy, template <class> class Allocator>
class BSTSetTraits
{
};


typedef BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, BSTSetKeyValuePolicy> GridEntry;
static inline bool isEmpty(const GridEntry* cur, const GridEntry* end)
{
	return cur < end && cur->pNext == nullptr;
}

template <class Traits>
class BSTSetBase
{
public:
	template <class Functor>
	class SetForEachConstShimFunctor
	{
	public:
		const Functor* rFunctor;
	};
};

namespace PowerUtils
{
	struct PowerGrid
	{
		struct GatherPoweredLambda
		{
			bool* foundConnector;

			BSContainer::ForEachResult operator()(const GridConnection& aConn) const
			{
				*foundConnector = aConn.uiConnector != 0;
				if (!*foundConnector) {
					TESForm* form = TESForm_GetFormByNumericID(aConn.uiConnection);
					if (form != nullptr) {
						ActorValue* av = BSTSingletonImplicit_QInstance();
						if (form->avOwner.GetValue(*av->pWORKSHOP_SNAP_TRANSMITS_POWER) != 0.0f) {
							*foundConnector = true;
						}
					}
				}
				return *foundConnector ? BSContainer::kAbort : BSContainer::kContinue;
			}
		};
	};
}

template <class Traits>
class BSTScatterTableBase
{
public:
	struct ConstIterator
	{
		BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, BSTSetKeyValuePolicy>* pCurr;
		const BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, BSTSetKeyValuePolicy>* pEnd;

		ConstIterator& operator++()
		{
			do {
				++pCurr;
			} while (pCurr < pEnd && pCurr->pNext == nullptr);
			return *this;
		}

		bool operator!=(const ConstIterator& aRhs) const
		{
			return pCurr != aRhs.pCurr;
		}

		const PowerUtils::GridConnection& operator*() const
		{
			return pCurr->Item;
		}
	};

	ConstIterator begin() const
	{
		ConstIterator it;
		it.pCurr = nullptr;
		it.pEnd = nullptr;
		if (pTable != nullptr) {
			it.pCurr = pTable;
			it.pEnd = pTable + uiSize;
			while (isEmpty(it.pCurr, it.pEnd)) {
				++it.pCurr;
			}
		}
		return it;
	}

	ConstIterator end() const
	{
		ConstIterator it;
		it.pCurr = pTable != nullptr ? pTable + uiSize : nullptr;
		it.pEnd = nullptr;
		return it;
	}

	template <class Functor>
	void ForEachImpl(const Functor& aFunctor) const;

	uint32_t uiCapacity;
	uint32_t uiSize;
	char pad08[0x18];
	BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, BSTSetKeyValuePolicy>* pTable;
};

template <>
template <>
void BSTScatterTableBase<BSTScatterTableTraits<PowerUtils::GridConnection, PowerUtils::GridConnection, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, BSTSetKeyValuePolicy> >, 8> >::ForEachImpl<BSTSetBase<BSTSetTraits<PowerUtils::GridConnection, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator> >::SetForEachConstShimFunctor<PowerUtils::PowerGrid::GatherPoweredLambda> >(
	const BSTSetBase<BSTSetTraits<PowerUtils::GridConnection, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator> >::SetForEachConstShimFunctor<PowerUtils::PowerGrid::GatherPoweredLambda>& aFunctor) const
{
	ConstIterator it = begin();
	ConstIterator last = end();
	BSContainer::ForEachResult result = BSContainer::kContinue;
	for (; it != last && result == BSContainer::kContinue; ++it) {
		result = (*aFunctor.rFunctor)(*it);
	}
}
}   // namespace f4m_1402250a0

// @f4 0x14023fbf0
// PowerUtils::PowerGrid::AreDirectlyConnected   workshop.cpp:2467
namespace f4m_14023fc00 {
class ActorValueInfo;
class ActorValue {
public:
  char avData[0x3f8];
  ActorValueInfo *pPowerRadiation;
};
template <class T> class BSTSingletonImplicit {
public:
  static T &QInstance();
};

class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &arInfo) const;
};

class TESObjectREFR {
public:
  char formHeader[0x14];
  unsigned formID;
  char refrData[0x58 - 0x18];
  ActorValueOwner avOwner;
  float GetPowerRadiation() const {
    const ActorValueInfo &av = *BSTSingletonImplicit<ActorValue>::QInstance().pPowerRadiation;
    return avOwner.GetActorValue(av);
  }
};

namespace BSCRC32 {
void GenerateCRC(unsigned &aiCRC, unsigned auiData, unsigned aInitialValue);
}

namespace PowerUtils {
struct GridConnection {
  unsigned aToNode;
  unsigned aConnection;
};
struct ConnSet;

struct MapEntry {
  unsigned key;
  ConnSet *value;
  MapEntry *next;
};

struct AdjacencyTable {
  void *header;
  unsigned flags;
  unsigned capacity;
  unsigned freeCount;
  unsigned freeIdx;
  MapEntry *sentinel;
  void *allocator;
  MapEntry *entries;
  __forceinline MapEntry *Find(unsigned key) const {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, key, 0);
    MapEntry *match = 0;
    if (entries) {
      MapEntry *e = &entries[hash & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->key == key) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
  __forceinline bool GetAt(unsigned key, ConnSet *&out) const {
    MapEntry *e = Find(key);
    bool hit = e != 0;
    if (hit)
      out = e->value;
    return hit;
  }
};

struct ConnectionVisitor {
  const TESObjectREFR *pOther;
  bool *pDirectConnection;
  bool *pResult;
};
struct ReverseConnectionVisitor {
  const TESObjectREFR *pOther;
  bool *pDirectConnection;
  bool *pResult;
};

class PowerGrid {
public:
  AdjacencyTable AdjacencyMap;
  bool AreDirectlyConnected(const TESObjectREFR &arRefr0,
                            const TESObjectREFR &arRefr1);
};
}

extern void BSTSetBase_ForEach(PowerUtils::ConnSet *apSet,
                          PowerUtils::ConnectionVisitor *apVisitor);
extern void BSTSetBase_ForEach_2(PowerUtils::ConnSet *apSet,
                          PowerUtils::ReverseConnectionVisitor *apVisitor);

// src: PC_PDB_2019 0x14023fc00
bool PowerUtils::PowerGrid::AreDirectlyConnected(const TESObjectREFR &arRefr0,
                                                 const TESObjectREFR &arRefr1) {
  bool result = false;
  bool directConnection = arRefr0.GetPowerRadiation() != 0.0f && arRefr1.GetPowerRadiation() != 0.0f;
  {
    ConnSet *pSet;
    if (AdjacencyMap.GetAt(arRefr0.formID, pSet) && pSet) {
      ConnectionVisitor visitor = {&arRefr1, &directConnection, &result};
      BSTSetBase_ForEach(pSet, &visitor);
    }
  }
  if (!result) {
    ConnSet *pSet;
    if (AdjacencyMap.GetAt(arRefr1.formID, pSet) && pSet) {
      ReverseConnectionVisitor visitor = {&arRefr0, &directConnection, &result};
      BSTSetBase_ForEach_2(pSet, &visitor);
    }
  }
  return result;
}
}   // namespace f4m_14023fc00

// @f4 0x140240320
// ClampAngle   bscoremath.inl:188
namespace f4m_140240330 {
extern "C" float fmodf(float value, float divisor);
extern float DEG_360;

// src: reasoned from the floating remainder and negative result adjustment.
float WrapValueToPeriod(float value)
{
    float remainder = fmodf(value, DEG_360);
    if (remainder < 0.0f)
        remainder += DEG_360;
    return remainder;
}
}   // namespace f4m_140240330

// @f4 0x140240350
// Workshop::GroundInfo::ClampToGround   workshop.cpp:5475
namespace f4m_140240360 {
class NiCamera;
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

bool PointInFrustum(NiPoint3 point, NiCamera* camera, float margin);
extern "C" NiCamera* Main_WorldRootCamera(); // Gets the current world camera.
extern float DAT_1436dbf30; // Maximum ground clearance in workshop units.
extern float fHk2BSScaleSC; // World units per workshop unit.
extern float DAT_1436dbe40; // Placement frustum margin.

namespace Workshop {
struct PlacementItemData {
    char precedingData[0x80];
    float groundOffset;
    float baseHeightOffset;
    char placementOptions[0x2D];
    bool clampUpToGround;
    bool raiseOnly;
};

struct GroundInfo {
    char precedingData[0x38];
    float groundHeight;
    char groundHitData[0x1C];
    bool offsetClampingBlocked;

    bool ClampToGround(const PlacementItemData& item, NiPoint3& position, bool force);
};

// src: PC_PDB_2019 0x140240360
bool GroundInfo::ClampToGround(const PlacementItemData& item, NiPoint3& position, bool force)
{
    if (item.clampUpToGround) {
        if (position.z - item.baseHeightOffset >= groundHeight) {
            return false;
        }
        position.z = groundHeight + item.baseHeightOffset;
        return false;
    }

    if (item.groundOffset != 0.0f && offsetClampingBlocked) {
        return false;
    }

    if (groundHeight > -FLT_MAX) {
        if (!force && position.z - item.baseHeightOffset - groundHeight > fHk2BSScaleSC * DAT_1436dbf30) {
            return false;
        }

        NiPoint3 grounded;
        grounded.z = groundHeight + item.baseHeightOffset;
        grounded.x = position.x;
        grounded.y = position.y;
        if (force || !(fabsf(position.z - grounded.z) >= 10.0f) ||
            PointInFrustum(grounded, Main_WorldRootCamera(), DAT_1436dbe40)) {
            if (!item.raiseOnly || grounded.z > position.z) {
                position.z = grounded.z;
                return true;
            }
        }
    }
    return false;
}
}
}   // namespace f4m_140240360

// @f4 0x1402419a0
// Workshop::GroundInfo::CorrectZLocation   workshop.cpp:5440
namespace f4m_1402419b0 {
// The timing block of a timed event (from offset 0x38 of the event).
struct EventTiming
{
    float duration;
    float elapsed;
    float delay;
    float rate;
    float windowStart;
    float windowEnd;
    float fadeIn;
    float fadeOut;
    bool fired;
    bool leadEnabled;
};

// The clock block of an event's source (from offset 0x80 of the source).
struct SourceClock
{
    float lead;
    float startTime;
    float values[11];
    bool stopped;
    bool paused;
};

class TimedEvent
{
public:
    void Workshop_GroundInfo_CorrectZLocation(const void* source, float* time);
};

// Moves the event's time so that it ends a duration after the source's start; with a lead, schedules the event once,
// a lead earlier, when its window is not longer than its duration.
void TimedEvent::Workshop_GroundInfo_CorrectZLocation(const void* source, float* time)
{
    EventTiming* timing = (EventTiming*)((char*)this + 0x38);
    const SourceClock* clock = (const SourceClock*)((const char*)source + 0x80);
    if (clock->paused)
        return;
    float lead = clock->lead;
    if (lead != 0.0f && timing->leadEnabled)
    {
        float duration = timing->duration;
        if (duration > -FLT_MAX && !timing->fired && !(timing->windowEnd - timing->windowStart > duration))
        {
            *time = duration - lead + clock->startTime;
            timing->fired = true;
        }
        return;
    }
    float duration = timing->duration;
    if (duration > -FLT_MAX)
    {
        float startTime = clock->startTime;
        if (*time - startTime < duration)
            *time = startTime + duration;
    }
}
}   // namespace f4m_1402419b0

// @f4 0x140244830
// NiMatrix3::Inverse   nimatrix3.inl:326
namespace f4m_140244840 {
struct __declspec(align(16)) NiPoint4 {
    float x, y, z, w;
    void Scale3(float scale) {
        x *= scale;
        y *= scale;
        z *= scale;
        w = 0.0f;
    }
};

class NiMatrix3 {
    NiPoint4 m_pEntry[3];
public:
    bool Inverse(NiMatrix3& inv) const;
};

// src: PC_PDB_2019 0x140244840
bool NiMatrix3::Inverse(NiMatrix3& inv) const {
    inv.m_pEntry[0].x = m_pEntry[1].y * m_pEntry[2].z - m_pEntry[1].z * m_pEntry[2].y;
    inv.m_pEntry[0].y = m_pEntry[0].z * m_pEntry[2].y - m_pEntry[0].y * m_pEntry[2].z;
    inv.m_pEntry[0].z = m_pEntry[0].y * m_pEntry[1].z - m_pEntry[0].z * m_pEntry[1].y;
    inv.m_pEntry[1].x = m_pEntry[1].z * m_pEntry[2].x - m_pEntry[1].x * m_pEntry[2].z;
    inv.m_pEntry[1].y = m_pEntry[0].x * m_pEntry[2].z - m_pEntry[0].z * m_pEntry[2].x;
    inv.m_pEntry[1].z = m_pEntry[0].z * m_pEntry[1].x - m_pEntry[0].x * m_pEntry[1].z;
    inv.m_pEntry[2].x = m_pEntry[1].x * m_pEntry[2].y - m_pEntry[1].y * m_pEntry[2].x;
    inv.m_pEntry[2].y = m_pEntry[0].y * m_pEntry[2].x - m_pEntry[0].x * m_pEntry[2].y;
    inv.m_pEntry[2].z = m_pEntry[0].x * m_pEntry[1].y - m_pEntry[0].y * m_pEntry[1].x;
    float determinant = m_pEntry[0].x * inv.m_pEntry[0].x + m_pEntry[0].y * inv.m_pEntry[1].x + m_pEntry[0].z * inv.m_pEntry[2].x;
    if (fabsf(determinant) <= 1.0e-6f)
        return false;
    float scale = 1.0f / determinant;
    for (int row = 0; row < 3; ++row)
        inv.m_pEntry[row].Scale3(scale);
    return true;
}
}   // namespace f4m_140244840

// @f4 0x140244a90
// Workshop::FindCurrentPowerGenerator::IsValid   workshop.cpp:8742
namespace f4m_140244aa0 {
class ActorValueInfo;
class BGSKeyword;
class TBO_InstanceData;

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject() throw();
    virtual void DeleteThis() throw();

    void IncRefCount() throw() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount() throw()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase() throw();
    virtual bool HasKeyword(const BGSKeyword *apKeyword, const TBO_InstanceData *apData) const throw();
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner() throw();
    virtual float GetActorValue(const ActorValueInfo &arInfo) const throw();
};

class TESObjectREFREventSinks {
public:
    virtual ~TESObjectREFREventSinks() throw();
    void *otherSinks[3];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject, public TESObjectREFREventSinks, public IKeywordFormBase, public ActorValueOwner {
public:
    bool IsSpline() const throw();
    BSExtraData *GetExtraData(unsigned char aType) const throw();
};

class ActorValue {
public:
    char avData[0x400];
    ActorValueInfo *workshopPowerConnection;
};
template <class T> class BSTSingletonImplicit {
public:
    static T &QInstance() throw();
};

namespace Workshop {
class ExtraData : public BSExtraData {
public:
    bool AreDirectlyConnected(TESObjectREFR &arRefr0, TESObjectREFR &arRefr1) throw();
};
}

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() throw() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) throw() : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() throw()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject) throw()
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const throw() { return m_pObject; }
    operator T*() const throw() { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) throw() : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw();
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw()
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


extern BGSKeyword *DAT_1458df8e0;
extern ObjectRefHandle Workshop_hPlacementItem;
extern ObjectRefHandle Workshop_hFirstPowerConnection;
extern ObjectRefHandle Workshop_hCurrentWorkshop;

namespace Workshop {
class FindCurrentPowerGenerator {
public:
    bool IsValid(TESObjectREFR &arRefr) const;
};

// src: PC_PDB_2019 0x140244aa0
bool FindCurrentPowerGenerator::IsValid(TESObjectREFR &arRefr) const {
    const ActorValueInfo *pinfo = BSTSingletonImplicit<ActorValue>::QInstance().workshopPowerConnection;
    bool bValid = arRefr.GetActorValue(*pinfo) != 0.0f || arRefr.HasKeyword(DAT_1458df8e0, 0);
    NiPointer<TESObjectREFR> spplacementItem;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Workshop_hPlacementItem, spplacementItem);
    if (bValid && spplacementItem && spplacementItem->IsSpline()) {
        NiPointer<TESObjectREFR> spotherEnd;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Workshop_hFirstPowerConnection, spotherEnd);
        if (spotherEnd && spotherEnd != &arRefr) {
            NiPointer<TESObjectREFR> spworkshop;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Workshop_hCurrentWorkshop, spworkshop);
            if (spworkshop) {
                ExtraData *pextra = static_cast<ExtraData *>(spworkshop->GetExtraData(0xbf));
                if (pextra && pextra->AreDirectlyConnected(arRefr, *spotherEnd))
                    bValid = false;
            }
        }
    }
    return bValid;
}
}
}   // namespace f4m_140244aa0

// @f4 0x140251220
// Workshop::CheckBuildRadiusCollector::addHit   workshop.cpp:5355
namespace f4m_140251230 {
extern "C" void* TESHavokUtilities_FindBodyIdRef(void* self, uint32_t id);
extern "C" float Workshop_GetRestrictedBuildRadius(void* self);
extern "C" void hknpAnyHitCollector_addHit(void* self, void* arg);

struct Cls_140251230 {
    uint8_t unk00[0x90];
    void* ptr90;
    void* ptr98;
};

struct Arg_140251230 {
    uint8_t unk00[0x40];
    uint32_t id40;
};

extern "C" void Workshop_CheckBuildRadiusCollector_addHit(Cls_140251230* self, Arg_140251230* arg)
{
    void* result = TESHavokUtilities_FindBodyIdRef(self->ptr98, arg->id40);
    if (result != nullptr && result != self->ptr90) {
        if (Workshop_GetRestrictedBuildRadius(result) != 0.0f) {
            hknpAnyHitCollector_addHit(self, arg);
        }
    }
}
}   // namespace f4m_140251230

// @f4 0x140253ef0
// Workshop::hknpClosestConnectPointCollector::getClosestSnapPointTransf   workshop.cpp:9407
namespace f4m_140253f00 {
// addr: 0x140253f00
// src: reasoned name -- PC_PDB_2019 0x140253f00 Workshop::hknpClosestConnectPointCollector::getClosestSnapPointTransf

struct ConnectPointParent_140253f00;

struct ParentPointer_140253f00
{
    ConnectPointParent_140253f00* pPtr;
};

extern "C" const ParentPointer_140253f00* BSTSmartPointer_op_assign(ParentPointer_140253f00* self, const ParentPointer_140253f00* other) throw();

struct Point3_140253f00
{
    float x, y, z;
};

struct Point4_140253f00
{
    float x, y, z, w;

    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }
    Point4_140253f00& operator=(const Point4_140253f00& pt)
    {
        Set(pt.x, pt.y, pt.z, pt.w);
        return *this;
    }
};

struct Matrix3_140253f00
{
    Point4_140253f00 m_pEntry[3];
};

struct Transform_140253f00
{
    Matrix3_140253f00 m_Rotate;    // 00
    Point3_140253f00 m_Translate;  // 30
    float m_fScale;                // 3C
};

struct MatchingConnectPoint_140253f00
{
    char pad00[8];
    ParentPointer_140253f00 spConnectPoint;     // 0x08
    char pad10[0x10];
    Transform_140253f00 SnapPointTransf;        // 0x20
    float fDistance;                            // 0x60
    char pad64[0xc];
};

struct CandidateArray_140253f00
{
    MatchingConnectPoint_140253f00** data;
    uint32_t capacity;
    char pad0c[4];
    uint32_t size;
    char pad14[0xc];
};

struct ClosestConnectPointCollector_140253f00
{
    char pad000[0x420];
    CandidateArray_140253f00 CandidatesA;                 // 0x420
    MatchingConnectPoint_140253f00 ClosestConnectPoint;   // 0x440

    bool Workshop_hknpClosestConnectPointCollector_getClosestSnapPointTransf(Transform_140253f00& arTransfOut, ParentPointer_140253f00& arClosestItemPoint, unsigned int aCandidateIndex) const;
};

bool ClosestConnectPointCollector_140253f00::Workshop_hknpClosestConnectPointCollector_getClosestSnapPointTransf(Transform_140253f00& arTransfOut, ParentPointer_140253f00& arClosestItemPoint, unsigned int aCandidateIndex) const
{
    bool result = false;
    if (3.402823466e+38f != ClosestConnectPoint.fDistance)
    {
        const MatchingConnectPoint_140253f00* point;
        if (aCandidateIndex == 0 || aCandidateIndex > CandidatesA.size)
            point = &ClosestConnectPoint;
        else
            point = CandidatesA.data[aCandidateIndex - 1];
        if (point)
        {
            arTransfOut = point->SnapPointTransf;
            BSTSmartPointer_op_assign(&arClosestItemPoint, &point->spConnectPoint);
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_140253f00

// @f4 0x140254380
// Workshop::hknpClosestConnectPointCollector::getSnappedToPoint   workshop.cpp:9429
namespace f4m_140254390 {
// addr: 0x140254390
// src: reasoned; PC_PDB_2019 0x140254390 (Workshop::hknpClosestConnectPointCollector::getSnappedToPoint, params arSnappedToPoint, aCandidateIndex)

struct ParentPtr_140254390
{
    void* pPtr;
};

// smart pointer copy assignment
const ParentPtr_140254390& BSTSmartPointer_op_assign(ParentPtr_140254390* apThis, const ParentPtr_140254390& arOther);

struct MatchingConnectPoint_140254390
{
    char pad00[0x10];
    ParentPtr_140254390 spConnectPoint;   // 0x10
    char pad18[0x48];
    float fDistance;                      // 0x60
    char pad64[0xc];
};

struct hknpClosestConnectPointCollector_140254390
{
    char pad000[0x420];
    MatchingConnectPoint_140254390** pCandidates;         // 0x420
    char pad428[8];
    unsigned int uiCandidateCount;                        // 0x430
    char pad434[0xc];
    MatchingConnectPoint_140254390 ClosestConnectPoint;   // 0x440
};

bool Workshop_hknpClosestConnectPointCollector_getSnappedToPoint(const hknpClosestConnectPointCollector_140254390* apThis, ParentPtr_140254390& arSnappedToPoint, unsigned int aCandidateIndex)
{
    bool result = false;
    if (3.402823466e+38F != apThis->ClosestConnectPoint.fDistance) {
        const MatchingConnectPoint_140254390* pPoint;
        if (aCandidateIndex != 0 && aCandidateIndex <= apThis->uiCandidateCount)
            pPoint = apThis->pCandidates[aCandidateIndex - 1];
        else
            pPoint = &apThis->ClosestConnectPoint;
        if (pPoint) {
            BSTSmartPointer_op_assign(&arSnappedToPoint, pPoint->spConnectPoint);
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_140254390

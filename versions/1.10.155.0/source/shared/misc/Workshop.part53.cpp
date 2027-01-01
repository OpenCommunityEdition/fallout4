#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1401fc220
// PowerUtils::CheckLogicGate   workshop.cpp:4047
namespace f4m_1401fc230 {
// Compares two values according to a comparison mode (1..6).
int PowerUtils_CheckLogicGate(int aMode, unsigned int aValue, unsigned int aTest)
{
	int result = 0;
	switch (aMode) {
	case 1: result = aValue == aTest; break;
	case 2: result = aTest >= 1; break;
	case 4: result = aValue != aTest; break;
	case 5: result = aTest == 0; break;
	case 3: result = aTest == 1; break;
	case 6: if (aTest == 0 || aTest == aValue) result = 1; break;
	}
	return result;
}
}   // namespace f4m_1401fc230

// @f4 0x1401fc2b0
// PowerUtils::CheckConnectionType   workshop.cpp:4084
namespace f4m_1401fc2c0 {
// True unless the id is set and equals the other.
bool PowerUtils_CheckConnectionType(int id, int other)
{
    if (id && id == other)
        return false;
    return true;
}
}   // namespace f4m_1401fc2c0

// @f4 0x1401fc2d0
// PowerUtils::GetLogicOperation   workshop.cpp:2039
namespace f4m_1401fc2e0 {
struct ActorValueOwner;
struct ActorValueOwnerTable {
  const void *unknown00;
  float (*GetValue)(ActorValueOwner *owner, const void *value);
};
struct ActorValueOwner {
  const ActorValueOwnerTable *vtable;
};
extern const void *BSTSingletonImplicit_QInstance();
// src: reasoned integer value query through the embedded actor-value owner.
int32_t QueryEmbeddedActorValue(void *actor) {
  if (actor) {
    const uint8_t *definitions = static_cast<const uint8_t *>(BSTSingletonImplicit_QInstance());
    const void *value = *reinterpret_cast<void *const *>(definitions + 0x408);
    ActorValueOwner *owner = reinterpret_cast<ActorValueOwner *>(
        static_cast<uint8_t *>(actor) + 0x58);
    return static_cast<int32_t>(owner->vtable->GetValue(owner, value));
  }
  return 0;
}
}   // namespace f4m_1401fc2e0

// @f4 0x1401fc350
// PowerUtils::ItemInterruptsPower   workshop.cpp:2022
namespace f4m_1401fc360 {
class TESForm;
class ActorValueInfo;

class ActorValue
{
public:
    char pad00[0x408];
    ActorValueInfo* pAV1;       // 0x408
    ActorValueInfo* pAV2;       // 0x410
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetValue(const ActorValueInfo* apInfo);
};

class TESObjectREFR
{
public:
    char pad00[0x58];
    ActorValueOwner actorValueOwner;    // 0x58
    char pad60[0xe0 - 0x60];
    TESForm* pBaseForm;                 // 0xe0
};

class TESObjectACTI
{
public:
    static bool IsSwitch(const TESForm* apForm);
};

class BGSOpenCloseForm
{
public:
    enum OPEN_STATE { OPEN_STATE_NONE = 0, OPEN_STATE_OPEN = 1 };
    static OPEN_STATE GetOpenState(const TESObjectREFR* apRef);
};

namespace Workshop { bool ItemNeedsRepair(const TESObjectREFR* apRef); }

namespace PowerUtils {
bool ItemIsPowerReceiver(const TESObjectREFR& arRefr);
bool ItemInterruptsPower(TESObjectREFR& arRefr);
}

static float getPowerValue(TESObjectREFR& ref, bool first) {
    ActorValue& values = BSTSingletonImplicit<ActorValue>::QInstance();
    ActorValueInfo* info = first ? values.pAV1 : values.pAV2;
    return ref.actorValueOwner.GetValue(info);
}
// src: PC_PDB_2019 0x1401fc360
bool PowerUtils::ItemInterruptsPower(TESObjectREFR& arRefr) {
    return !ItemIsPowerReceiver(arRefr) && ((TESObjectACTI::IsSwitch(arRefr.pBaseForm) && BGSOpenCloseForm::GetOpenState(&arRefr) == BGSOpenCloseForm::OPEN_STATE_OPEN) || Workshop::ItemNeedsRepair(&arRefr) || (static_cast<int>(getPowerValue(arRefr, true)) && !(getPowerValue(arRefr, false) > 0.0f)));
}
}   // namespace f4m_1401fc360

// @f4 0x1401fc4a0
// `anonymous namespace'::RemoveHavok   workshop.cpp:472
namespace f4m_1401fc4b0 {
struct FUN_1401fc4b0_Part;
void bhkWorld_RemoveObjects(FUN_1401fc4b0_Part* part, bool a, bool b);

// Reasoned: applies the flag to this object's part (virtual at 0x460).
class FUN_1401fc4b0_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03A();
    virtual void Unk03B();
    virtual void Unk03C();
    virtual void Unk03D();
    virtual void Unk03E();
    virtual void Unk03F();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk04A();
    virtual void Unk04B();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void Unk04E();
    virtual void Unk04F();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk05A();
    virtual void Unk05B();
    virtual void Unk05C();
    virtual void Unk05D();
    virtual void Unk05E();
    virtual void Unk05F();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk06A();
    virtual void Unk06B();
    virtual void Unk06C();
    virtual void Unk06D();
    virtual void Unk06E();
    virtual void Unk06F();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk07A();
    virtual void Unk07B();
    virtual void Unk07C();
    virtual void Unk07D();
    virtual void Unk07E();
    virtual void Unk07F();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk08A();
    virtual void Unk08B();    virtual FUN_1401fc4b0_Part* GetPart(); // 0x460

    void RemoveHavok_f(bool flag);
};

void FUN_1401fc4b0_Object::RemoveHavok_f(bool flag)
{
    bhkWorld_RemoveObjects(GetPart(), true, flag);
}
}   // namespace f4m_1401fc4b0

// @f4 0x1401fc4d0
// `anonymous namespace'::IsValidSnapPoint   workshop.cpp:485
namespace f4m_1401fc4e0 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    void* m10; // +0x10
};

extern int DAT_1458e0a88;
extern void* FixedStrings_strAttachLight;
extern void* FixedStrings_strOriginPointString;
extern void* FixedStrings_strRotationPointString;
extern void* FixedStrings_strSinkMaxPointString;
extern void* FixedStrings_strForwardCastPointString;
extern void* FixedStrings_strWorkshopSnapPointString;
extern void* parentNameStr;
void* BSFixedString_ctor(void*, const char*);
void* atexit_f(void (*)());
void IsValidSnapPoint_2_destroy_parentNameStr();

bool IsValidSnapPoint_f(Object* apArg1)
{
    if ((DAT_1458e0a88 & 1) == 0)
    {
        DAT_1458e0a88 = DAT_1458e0a88 | 1;
        BSFixedString_ctor(&parentNameStr, "WorkshopConnectPoints");
        atexit_f(IsValidSnapPoint_2_destroy_parentNameStr);
    }
    if (((((((apArg1->m0 != 0 && (void*)apArg1->m0->m10 != (void*)FixedStrings_strOriginPointString) && (void*)apArg1->m0->m10 != (void*)FixedStrings_strRotationPointString) && (void*)apArg1->m0->m10 != (void*)FixedStrings_strSinkMaxPointString) && (void*)apArg1->m0->m10 != (void*)FixedStrings_strForwardCastPointString) && (void*)apArg1->m0->m10 != (void*)FixedStrings_strWorkshopSnapPointString) && (void*)apArg1->m0->m10 != (void*)FixedStrings_strAttachLight) && (void*)apArg1->m0->m8 == (void*)parentNameStr)
    {
        return true;
    }
    return false;
}
}   // namespace f4m_1401fc4e0

// @f4 0x1401fc570
// `anonymous namespace'::SetVATShaderColor   workshop.cpp:560
namespace f4m_1401fc580 {
extern const unsigned char DAT_1401fc6b4[0x1fc6b4] = {1};

extern void* pPlayer;
extern int BSUntypedPointerHandle_hNull;
extern float DAT_1436dbcd8;
extern uint8_t DAT_1436dbca8;
extern float DAT_1436dbcc0;
extern float ImageSpaceEffectVatsTarget_fBurstAmount;
extern uint8_t DAT_1436dbc90;
extern float DAT_142c66a50;
extern float DAT_142c5bf74;
extern float DAT_142c66a54;
extern float DAT_1436dbc60;
extern float DAT_1436dbc48;
extern float DAT_1436dbc78;
extern float DAT_142c5442c;
extern float DAT_142c66a48;
extern float DAT_142c66a4c;
extern float DAT_142c66a5c;
extern float DAT_142c66a58;
extern float DAT_142c48d60;
extern unsigned char DAT_140000000[];
void ImageSpaceEffectVatsTarget_SetOverrideColor(float, float, float);
void ImageSpaceEffectVatsTarget_ClearOverrideColor();

void SetVATShaderColor_f(int aeColor)
{
    int color = aeColor;
    float f0 = DAT_1436dbcd8;
    if (*(int*)((uint8_t*)pPlayer + 0xb1c) != BSUntypedPointerHandle_hNull)
        color = 1;
    uint8_t flag = DAT_1436dbca8;
    float f1 = DAT_1436dbcc0;
    ImageSpaceEffectVatsTarget_fBurstAmount = flag != 0 ? f1 : f0;

    switch (color) {
    case 1:
        ImageSpaceEffectVatsTarget_fBurstAmount = flag != 0 ? f0 : f1;

    case 0:
        if (DAT_1436dbc90 != 0) {
            ImageSpaceEffectVatsTarget_SetOverrideColor(DAT_142c66a54, DAT_142c5bf74, DAT_142c66a50);
            return;
        }
        ImageSpaceEffectVatsTarget_ClearOverrideColor();
        return;
    case 2:
        ImageSpaceEffectVatsTarget_SetOverrideColor(DAT_1436dbc48, DAT_1436dbc60, DAT_1436dbc78);
        return;
    case 4:
        {
            float sub = DAT_142c5442c;
            float blue = DAT_1436dbc78;
            float green = DAT_1436dbc60;
            float red = DAT_1436dbc48;
            ImageSpaceEffectVatsTarget_SetOverrideColor(red - sub, green - sub, blue - sub);
            return;
        }
    case 3:
        ImageSpaceEffectVatsTarget_SetOverrideColor(DAT_142c66a5c, DAT_142c66a4c, DAT_142c66a48);
        return;
    case 5:
        {
            float green = DAT_142c66a58;
            float red = DAT_142c48d60;
            float blue = 0.0f;
            ImageSpaceEffectVatsTarget_SetOverrideColor(red, green, blue);
            return;
        }
    default:
        ImageSpaceEffectVatsTarget_ClearOverrideColor();
        return;
    }
}
}   // namespace f4m_1401fc580

// @f4 0x1401fc6d0
// `anonymous namespace'::ClearHighlightedItem   workshop.cpp:601
namespace f4m_1401fc6e0 {
extern void VatsEffectControl_Disable(bool flag);
void ClearHighlightedItem_f()
{
    VatsEffectControl_Disable(true);
}
}   // namespace f4m_1401fc6e0

// @f4 0x1401fc6e0
// `anonymous namespace'::SetHightlightedItem   workshop.cpp:607
namespace f4m_1401fc6f0 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

struct NiAVObject;

struct VatsEffectTarget
{
    volatile long refCount;
};

struct BSTSmartPointerVatsEffectTarget
{
    VatsEffectTarget* ptr;
};

void VatsEffectControl_Enable(bool a, bool b);
void MemoryManager_UpdateInitState(void* pool, int* state);
void* MemoryManager_Allocate(void* pool, size_t size, uint32_t flags, bool aligned);
VatsEffectTarget* VatsEffectTarget_ctor(VatsEffectTarget* target, NiAVObject* object);
void VatsEffectControl_AddTarget(const BSTSmartPointerVatsEffectTarget& target);
void VatsEffectTarget_dtor(VatsEffectTarget* target);
void MemoryManager_Deallocate(void* pool, void* block, bool aligned);

namespace {

// src: PC_PDB_2019 0x1401fc6f0
void SetHightlightedItem(NiAVObject* apObject)
{
    VatsEffectControl_Enable(false, true);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    VatsEffectTarget* sptarget = static_cast<VatsEffectTarget*>(
        MemoryManager_Allocate(DAT_1438cc980, 0xA8u, 0, false));

    if (sptarget)
        sptarget = VatsEffectTarget_ctor(sptarget, apObject);

    BSTSmartPointerVatsEffectTarget smartTarget;
    smartTarget.ptr = sptarget;

    if (smartTarget.ptr)
        _InterlockedIncrement(&smartTarget.ptr->refCount);

    VatsEffectControl_AddTarget(smartTarget);

    sptarget = smartTarget.ptr;
    if (sptarget) {
        if (_InterlockedDecrement(&sptarget->refCount) == 0) {
            VatsEffectTarget_dtor(sptarget);

            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

            MemoryManager_Deallocate(DAT_1438cc980, sptarget, false);
        }
    }
}

}
}   // namespace f4m_1401fc6f0

// @f4 0x1401fc7c0
// `anonymous namespace'::EvaluateRequiredItems   workshop.cpp:1317
namespace f4m_1401fc7d0 {
int lambda_0c7c8bb8_op_call(__int64, __int64, int);

struct RequiredItem
{
    void* form;
    uint32_t count;
};

class RequiredItemArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool empty() const { return size == 0; }
    RequiredItem* begin() const { return empty() ? 0 : static_cast<RequiredItem*>(data); }
    RequiredItem* end() const { return empty() ? 0 : static_cast<RequiredItem*>(data) + size; }
};

struct ConstructibleObject
{
    uint8_t pad0[0x50];
    RequiredItemArray* pRequiredItemA;
};

struct ItemCheckContext
{
    bool* abRepair;
    void* arspWorkshopCont;
    bool* bhasAll;
    unsigned int* uiminimumBuildCount;
};

bool EvaluateRequiredItems_f(__int64 arRecipe, __int64 arspWorkshopCont, bool abRepair, unsigned int* aruiBuildCount)
{
    bool bhasAll = true;
    *aruiBuildCount = 0;
    unsigned int uiminimumBuildCount = (unsigned int)-1;
    if (*(void**)arspWorkshopCont != 0) {
        ItemCheckContext ctx = { &abRepair, (void*)arspWorkshopCont, &bhasAll, &uiminimumBuildCount };
        RequiredItemArray* items = (&((ConstructibleObject*)arRecipe)->pRequiredItemA)[0];
        if (items != 0) {
            for (RequiredItem& item : *items) {
                if (lambda_0c7c8bb8_op_call((__int64)&ctx, (__int64)item.form, (int)item.count) == 0) {
                    break;
                }
            }
        }
    }
    if (bhasAll && uiminimumBuildCount < 0xffffffffu) {
        *aruiBuildCount = uiminimumBuildCount;
    }
    return bhasAll;
}
}   // namespace f4m_1401fc7d0

// @f4 0x1401fc890
// `anonymous namespace'::UpdateReferenceTransform   workshop.cpp:539
namespace f4m_1401fc8a0 {
// For a reference: applies the given object (TESObjectREFR_SetLocationOnReference) and angle (TESObjectREFR_SetAngleOnReferenceZ), then adds the reference's
// handle to one of two global handle lists depending on the flag. Real name unknown.

struct ObjectRefHandle
{
    uint32_t handle;
};

struct HandleList;
extern HandleList Workshop_UpdatePositionItemsA;
extern HandleList Workshop_UpdatePositionAndMakeStaticItemsA;
void AddUnique(HandleList* list, const ObjectRefHandle& handle);

struct TESObjectREFR;
void TESObjectREFR_SetLocationOnReference(TESObjectREFR* ref, void* object);
void TESObjectREFR_SetAngleOnReferenceZ(TESObjectREFR* ref, float angle);
const ObjectRefHandle& TESObjectREFR_GetHandle(TESObjectREFR* ref, ObjectRefHandle* handle);   // CreateRefHandle

void UpdateReferenceTransform_f(TESObjectREFR* ref, void* object, float angle, bool useSecondList)
{
    if (ref) {
        TESObjectREFR_SetLocationOnReference(ref, object);
        TESObjectREFR_SetAngleOnReferenceZ(ref, angle);
        ObjectRefHandle handle;
        const ObjectRefHandle& h = TESObjectREFR_GetHandle(ref, &handle);
        if (useSecondList)
            AddUnique(&Workshop_UpdatePositionAndMakeStaticItemsA, h);
        else
            AddUnique(&Workshop_UpdatePositionItemsA, h);
    }
}
}   // namespace f4m_1401fc8a0

// @f4 0x1401fcdc0
// <lambda_a927b49a21e6cf56081a887ecaf91dc3>::operator()   workshop.cpp:631
namespace f4m_1401fcdd0 {
class Part_1401fcdd0
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void Apply(const void* what, void* value);   // 0x30
};

struct Object_1401fcdd0;

Part_1401fcdd0* bhkNPCollisionObject_GetShape(Object_1401fcdd0* object);
bool bhkNPCollisionObject_GetAabb(Object_1401fcdd0* object, void* key);
extern char DAT_143828620;

struct Functor_1401fcdd0
{
    void* key;              // 0x00
    void* value;            // 0x08

    int lambda_a927b49a_op_call(Object_1401fcdd0* object);
};

int Functor_1401fcdd0::lambda_a927b49a_op_call(Object_1401fcdd0* object)
{
    uint8_t applied = 0;
    if (object)
    {
        Part_1401fcdd0* part = bhkNPCollisionObject_GetShape(object);
        if (part && bhkNPCollisionObject_GetAabb(object, key))
        {
            part->Apply(&DAT_143828620, value);
            applied = 1;
        }
    }
    return applied != 0;
}
}   // namespace f4m_1401fcdd0

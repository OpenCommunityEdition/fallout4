#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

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

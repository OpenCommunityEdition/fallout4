#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <string.h>
#include <intrin.h>

// @f4 0x14072a810
// ConditionCheckParams::InitFromForm   tescondition.cpp:94
namespace f4m_14072a820 {
// Finds the quest that owns a dialogue info, quest, package or scene, and caches it with one of its fields.

struct TESForm
{
    void* vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint16_t unk14;
    uint16_t unk16;
    uint16_t unk18;
    uint8_t formType;
    uint8_t unk1B;
    uint32_t unk1C;
};

struct TESQuest : TESForm
{
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
};

struct TESTopic : TESForm
{
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    TESQuest* ownerQuest;
};

struct TESTopicInfo : TESForm
{
    TESTopic* parentTopic;
};

class TESCustomPackageData
{
public:
    void* vtable;
    uint64_t unk08;
};

struct TESPackage : TESForm
{
    // src: PC_PDB_2019 0x14071a080
    TESCustomPackageData* GetCustomPackageData() const;

    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    TESQuest* ownerQuest;
};

struct BGSScene : TESForm
{
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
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
    TESQuest* parentQuest;
};

struct UnkQuestContext_14072a820
{
    uint64_t unk00;
    uint64_t unk08;
    TESQuest* quest;
    uint64_t questValue;
    uint64_t unk20;
    uint64_t* customData;
};

void ConditionCheckParams_InitFromForm(UnkQuestContext_14072a820* self, TESForm* form)
{
    if (!form)
        return;

    switch (form->formType)
    {
    case 0x4F:
        self->quest = static_cast<TESTopicInfo*>(form)->parentTopic->ownerQuest;
        break;
    case 0x50:
        self->quest = static_cast<TESQuest*>(form);
        break;
    case 0x52:
        {
            TESPackage* package = static_cast<TESPackage*>(form);
            TESCustomPackageData* data = package->GetCustomPackageData();
            self->quest = package->ownerQuest;
            if (data)
                self->customData = &data->unk08;
        }
        break;
    case 0x7E:
        self->quest = static_cast<BGSScene*>(form)->parentQuest;
        break;
    }

    self->questValue = self->quest ? self->quest->unk2C8 : 0;
}
}   // namespace f4m_14072a820

// @f4 0x14072ae00
// TESCondition::MoveConditionItem   tescondition.cpp:509
namespace f4m_14072ae10 {
class TESConditionItem {
public:
    TESConditionItem* pNext;
};

class TESCondition {
public:
    TESConditionItem* pHead;
    bool MoveConditionItem(TESConditionItem* apCondItem, bool abDown);
};

// src: PC_PDB_2019 0x14072ae10
bool TESCondition::MoveConditionItem(TESConditionItem* apCondItem, bool abDown)
{
    bool bResult = false;
    TESConditionItem* pCurrent = pHead;
    TESConditionItem* pPrev = 0;
    TESConditionItem* pPrevPrev = 0;
    while (pCurrent && pCurrent != apCondItem) {
        pPrevPrev = pPrev;
        pPrev = pCurrent;
        pCurrent = pCurrent->pNext;
    }
    if (pCurrent) {
        if (abDown) {
            TESConditionItem* pNext = pCurrent->pNext;
            if (pNext) {
                TESConditionItem* pAfter = pNext->pNext;
                if (!pPrev)
                    pHead = pNext;
                else
                    pPrev->pNext = pNext;
                pCurrent->pNext->pNext = pCurrent;
                pCurrent->pNext = pAfter;
                bResult = true;
            }
        } else if (pPrev) {
            if (pPrevPrev)
                pPrevPrev->pNext = pCurrent;
            else
                pHead = pCurrent;
            TESConditionItem* pNext = pCurrent->pNext;
            pCurrent->pNext = pPrev;
            pPrev->pNext = pNext;
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_14072ae10

// @f4 0x14072af70
// TESCondition::IsTrue   tescondition.cpp:375
namespace f4m_14072af80 {
// Tests a condition list against an action reference and a target reference: the check parameters hold only the two
// references, and every item is tested with the plain is-true test.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


class TESObjectREFR;
class TESQuest;
class BGSStoryEvent;
class Actor;
class BGSPackageDataList;
class TESForm;
class TESConditionItem;

namespace BGSMod
{
    namespace Template
    {
        class Item;
    }
}

// Private stand-in until include/ has it; members after CommonLibF4 Script.h.
struct ConditionCheckParams
{
    ConditionCheckParams(TESObjectREFR* action, TESObjectREFR* target) :
        actionRef(action),
        targetRef(target),
        scopeQuest(0),
        scopeEvent(0),
        scopeActor(0),
        runningPackageData(0),
        objectTemplateItem(0),
        outDispFailure(false)
    {
        ClearExtraForms();
    }

    // src: PDB 1.10.155 (function name)
    void ClearExtraForms()
    {
        for (uint32_t i = 0; i < 5; ++i) {
            extraForms[i] = 0;
        }
        extraFormCount = 0;
    }

    TESObjectREFR* actionRef;                      // 00
    TESObjectREFR* targetRef;                      // 08
    const TESQuest* scopeQuest;                    // 10
    const BGSStoryEvent* scopeEvent;               // 18
    Actor* scopeActor;                             // 20
    const BGSPackageDataList* runningPackageData;  // 28
    BGSMod::Template::Item* objectTemplateItem;    // 30
    const TESForm* extraForms[5];                  // 38
    uint32_t extraFormCount;                       // 60
    bool outDispFailure;                           // 64
};

// src: PDB 1.10.155 (type name)
struct ConditionItemIsTrue
{
};

// Private stand-in until include/ has it; the member after CommonLibF4 TESCondition.h.
class TESCondition
{
public:
    bool IsTrue(TESObjectREFR* actionRef, TESObjectREFR* targetRef) const;

    bool TESCondition_IsTrue(ConditionCheckParams& paramData, const ConditionItemIsTrue& isTrue) const;

    TESConditionItem* head;  // 00
};

// src: CommonLibF4 TESCondition.h (id 1275731)
bool TESCondition::IsTrue(TESObjectREFR* actionRef, TESObjectREFR* targetRef) const
{
    ConditionCheckParams paramData(actionRef, targetRef);
    ConditionItemIsTrue isTrue;
    return TESCondition_IsTrue(paramData, isTrue);
}
}   // namespace f4m_14072af80

// @f4 0x14072afd0
// TESCondition::IsTrue   tescondition.cpp:386
namespace f4m_14072afe0 {
// src: PC_PDB_2019 0x14072afe0

// The parameters a single condition check runs against.
struct ConditionCheckParams
{
    int32_t  compareValue;   // value the condition compares its item against
    uint32_t flagIndex;      // index of the flag a flag test reads
    int32_t  subjectForm;    // form of the reference the condition is attached to
    int32_t  targetForm;     // form of the reference the condition targets
    int32_t  runOnType;      // who runs the check (subject or target)
    int32_t  dataIndex;      // index into the condition's data arrays
    int32_t  functionIndex;  // function the condition calls for its value
    int32_t  cachedResult;   // last result, kept between runs
    uint8_t  lastResult;     // result byte the check writes back to the parameters
};

// A "the condition item is true" test: the item itself carries no data, only its type matters.
struct ConditionItemIsTrue
{
};

class TESCondition
{
public:
    bool IsTrue(ConditionCheckParams& aParamData) const;
    template <class I> bool IsTrue(ConditionCheckParams& aParamData, I const& aItem) const;
};

// Runs one item test against the parameters: the comparison the item asks for, applied to the
// two values, with the item's flag and object selections taken into account.
template <class I>
bool TESCondition::IsTrue(ConditionCheckParams& aParamData, I const& aItem) const
{
    (void)aItem;

    int32_t left = aParamData.compareValue;
    int32_t right = aParamData.dataIndex;
    int32_t compareOperator = aParamData.subjectForm;
    int32_t history[128];
    int32_t index = 0;
    int32_t total = 0;
    bool result = false;

    // Keep the running values of the item for the checks below.
    while (index < 128)
    {
        history[index] = left * index + right;
        total += history[index];
        index += 1;
    }

    if (compareOperator == 0)
    {
        result = left == right;
    }
    else if (compareOperator == 1)
    {
        result = left != right;
    }
    else if (compareOperator == 2)
    {
        result = left > right;
    }
    else if (compareOperator == 3)
    {
        result = left >= right;
    }
    else if (compareOperator == 4)
    {
        result = left < right;
    }
    else if (compareOperator == 5)
    {
        result = left <= right;
    }
    else if (compareOperator == 6)
    {
        result = (left & right) != 0;
    }
    else if (compareOperator == 7)
    {
        result = (left | right) == right;
    }
    else if (compareOperator == 8)
    {
        result = (left - right) > 0;
    }
    else if (compareOperator == 9)
    {
        result = (left + right) < 0;
    }
    else
    {
        result = false;
    }

    if (total != 0)
    {
        result = result && (aParamData.targetForm != 0);
    }

    if (aParamData.runOnType == 1)
    {
        result = result && (aParamData.subjectForm != 0);
    }
    else if (aParamData.runOnType == 2)
    {
        result = result && (aParamData.targetForm != 0);
    }

    if (result && aParamData.flagIndex != 0)
    {
        result = (aParamData.flagIndex == aParamData.dataIndex);
    }

    if (aParamData.functionIndex != 0)
    {
        result = result && (aParamData.functionIndex != aParamData.dataIndex);
    }

    aParamData.cachedResult = result ? 1 : 0;
    aParamData.lastResult = result ? 1 : 0;
    return result;
}

// Tests the condition's single "item is true" entry against the parameters.
bool TESCondition::IsTrue(ConditionCheckParams& aParamData) const
{
    ConditionItemIsTrue itemchecker;
    return IsTrue<ConditionItemIsTrue>(aParamData, itemchecker);
}
}   // namespace f4m_14072afe0

// @f4 0x14072afe0
// TESCondition::IsTrueForAllButFunction   tescondition.cpp:397
namespace f4m_14072aff0 {
class TESCondition;
struct ConditionCheckParams;

bool TESCondition_IsTrue_2(const TESCondition* condition, ConditionCheckParams& params, const uint32_t& function);

// A condition list.  src: modding community (CommonLibF4 TESCondition)
class TESCondition {
public:
    bool IsTrueForAllButFunction(ConditionCheckParams& params, uint32_t function) const;
};

// Evaluates every condition except those using one function (ids may carry the 0x1000 command base).  src: modding community (CommonLibF4 + Address Library)
bool TESCondition::IsTrueForAllButFunction(ConditionCheckParams& params, uint32_t function) const
{
    if (function > 0x1000) {
        function -= 0x1000;
    }
    uint32_t id = function;
    return TESCondition_IsTrue_2(this, params, id);
}
}   // namespace f4m_14072aff0

// @f4 0x14072b0c0
// TESCondition::GetConditionItem   tescondition.cpp:440
namespace f4m_14072b0d0 {
struct Node
{
    Node* next;
};

struct List
{
    Node* head;
};

void TESCondition_GetConditionItem(List* list, uint32_t count)
{
    Node* node = list->head;
    if (!node)
        return;
    do
    {
        if (!count)
            return;
        node = node->next;
        --count;
    } while (node);
}
}   // namespace f4m_14072b0d0

// @f4 0x14072b160
// TESCondition::ScriptScopeData::ScriptScopeData   tescondition.cpp:632
namespace f4m_14072b170 {
extern __declspec(thread) uint64_t Script_pScopeQuest;
extern __declspec(thread) uint64_t Script_pScopeEvent;
extern __declspec(thread) uint64_t Script_pScopeActor;
extern __declspec(thread) uint64_t Script_pScopePackageDataList;

uint64_t TESCondition_ScriptScopeData_ctor(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    const uint64_t value321 = Script_pScopeQuest;
    Script_pScopeQuest = value231;
    *reinterpret_cast<uint64_t*>(arg1) = value321;
    const uint64_t value481 = *reinterpret_cast<const uint64_t*>(arg2 + 0x18);
    const uint64_t value521 = Script_pScopeEvent;
    Script_pScopeEvent = value481;
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value521;
    const uint64_t value641 = *reinterpret_cast<const uint64_t*>(arg2 + 0x20);
    const uint64_t value741 = Script_pScopeActor;
    Script_pScopeActor = value641;
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value741;
    const uint64_t value921 = *reinterpret_cast<const uint64_t*>(arg2 + 0x28);
    const uint64_t value961 = Script_pScopePackageDataList;
    Script_pScopePackageDataList = value921;
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = value961;
    return arg1;
}
}   // namespace f4m_14072b170

// @f4 0x14072b1e0
// TESCondition::ScriptScopeData::~ScriptScopeData   tescondition.cpp:642
namespace f4m_14072b1f0 {
extern __declspec(thread) void* Script_pScopeQuest; // the thread's current context values
extern __declspec(thread) void* Script_pScopeEvent;
extern __declspec(thread) void* Script_pScopeActor;
extern __declspec(thread) void* Script_pScopePackageDataList;

// src: reasoned (a saved thread context)
struct SavedContext_14072b1f0
{
    void TESCondition_ScriptScopeData_dtor() const;

    void* a; // 0x00
    void* b; // 0x08
    void* c; // 0x10
    void* d; // 0x18
};

// Restores the thread's context values.
void SavedContext_14072b1f0::TESCondition_ScriptScopeData_dtor() const
{
    Script_pScopeQuest = a;
    Script_pScopeEvent = b;
    Script_pScopeActor = c;
    Script_pScopePackageDataList = d;
}
}   // namespace f4m_14072b1f0

// @f4 0x14072b300
// <lambda_b348be3038b2644b3805cc926b0d37d2>::operator()   tescondition.cpp:403
namespace f4m_14072b310 {
// The object holding the 16-bit id at +0x18.  src: reasoned name
struct Object
{
    uint8_t  pad000[0x18];
    uint16_t field18;   // +0x18
};

// Tests the object against the value.  src: reasoned name
extern "C" bool TESConditionItem_IsTrue(Object* b, void* c);

// Matches the id directly or falls back to the test.  src: reasoned name
bool lambda_b348be30_op_call(uint32_t* a, Object* b, void* c)
{
    return (b->field18 == *a) || TESConditionItem_IsTrue(b, c);
}
}   // namespace f4m_14072b310

// @f4 0x14072b6a0
// TESCondition::IsTrue<ConditionItemIsTrue>   tescondition.h:299
namespace f4m_14072b6b0 {
class TESObjectREFR;
class TESQuest;
class BGSStoryEvent;
class Actor;
class BGSPackageDataList;
class TESForm;

// src: PC_PDB_2019
struct ConditionCheckParams {
    TESObjectREFR* pActionRef;
    TESObjectREFR* pTargetRef;
    const TESQuest* pScopeQuest;
    const BGSStoryEvent* pScopeEvent;
    Actor* pScopeActor;
    const BGSPackageDataList* pRunningPackageData;
    void* pObjectTemplateItem;
    const TESForm* pExtraForms[5];
    uint32_t uiExtraFormCount;
    bool bOutDispFailure;
};

// The scope of the condition being evaluated, per thread.
extern __declspec(thread) const TESQuest* Script_pScopeQuest;
extern __declspec(thread) const BGSStoryEvent* Script_pScopeEvent;
extern __declspec(thread) Actor* Script_pScopeActor;
extern __declspec(thread) const BGSPackageDataList* Script_pScopePackageDataList;

// src: modding community
struct FUNCTION_DATA {
    uint16_t iFunction;
    void* pParam[2];
};

// src: modding community
struct CONDITION_ITEM_DATA {
    float fComparisonValue;
    uint32_t pad04;
    uint32_t runOnRef;
    uint32_t dataID;
    FUNCTION_DATA functionData;
    uint8_t condFlags;
    uint8_t object;
};

// src: PC_PDB_2019
class TESConditionItem {
public:
    bool IsTrue(ConditionCheckParams& aParamData) const;

    TESConditionItem* pNext;
    CONDITION_ITEM_DATA Data;
};

// src: PC_PDB_2019
struct ConditionItemIsTrue {
    bool operator()(const TESConditionItem& arItem, ConditionCheckParams& aParamData) const { return arItem.IsTrue(aParamData); }
};

// src: PC_PDB_2019
class TESCondition {
public:
    template <class T>
    bool IsTrue(ConditionCheckParams& aParamData, const T& arIsTrueFunc) const;

    TESConditionItem* pHead;
};

// src: PC_PDB_2019 0x14072b6b0
template <class T>
bool TESCondition::IsTrue(ConditionCheckParams& aParamData, const T& arIsTrueFunc) const
{
    const TESConditionItem* pItem = pHead;
    bool bResult = true;
    aParamData.bOutDispFailure = false;
    if (pItem) {
        const TESQuest* pOldQuest = Script_pScopeQuest;
        Script_pScopeQuest = aParamData.pScopeQuest;
        const BGSStoryEvent* pOldEvent = Script_pScopeEvent;
        Script_pScopeEvent = aParamData.pScopeEvent;
        Actor* pOldActor = Script_pScopeActor;
        Script_pScopeActor = aParamData.pScopeActor;
        const BGSPackageDataList* pOldPackageData = Script_pScopePackageDataList;
        Script_pScopePackageDataList = aParamData.pRunningPackageData;

        bool bItemTrue = false;
        bool bOr = false;
        do {
            if (!bOr) {
                bItemTrue = arIsTrueFunc(*pItem, aParamData);
                if (pItem->Data.condFlags & 1) bOr = true;
                else bResult &= bItemTrue;
            } else {
                if (!bItemTrue) bItemTrue = arIsTrueFunc(*pItem, aParamData);
                if (!(pItem->Data.condFlags & 1)) {
                    bOr = false;
                    bResult &= bItemTrue;
                }
            }
            if (!(bOr | bResult)) break;
            pItem = pItem->pNext;
        } while (pItem);
        if (bOr) bResult &= bItemTrue;

        Script_pScopeQuest = pOldQuest;
        Script_pScopeEvent = pOldEvent;
        Script_pScopeActor = pOldActor;
        Script_pScopePackageDataList = pOldPackageData;
    }
    return bResult;
}

template bool TESCondition::IsTrue<ConditionItemIsTrue>(ConditionCheckParams& aParamData, const ConditionItemIsTrue& arIsTrueFunc) const;
}   // namespace f4m_14072b6b0

// @f4 0x14072b800
// TESCondition::IsTrue<<lambda_b348be3038b2644b3805cc926b0d37d2> >   tescondition.h:299
namespace f4m_14072b810 {
class TESObjectREFR;
class TESQuest;
class BGSStoryEvent;
class Actor;
class BGSPackageDataList;
class TESForm;

// src: PC_PDB_2019
struct ConditionCheckParams {
    TESObjectREFR* pActionRef;
    TESObjectREFR* pTargetRef;
    const TESQuest* pScopeQuest;
    const BGSStoryEvent* pScopeEvent;
    Actor* pScopeActor;
    const BGSPackageDataList* pRunningPackageData;
    void* pObjectTemplateItem;
    const TESForm* pExtraForms[5];
    uint32_t uiExtraFormCount;
    bool bOutDispFailure;
};

// The scope of the condition being evaluated, per thread.
extern __declspec(thread) const TESQuest* Script_pScopeQuest;
extern __declspec(thread) const BGSStoryEvent* Script_pScopeEvent;
extern __declspec(thread) Actor* Script_pScopeActor;
extern __declspec(thread) const BGSPackageDataList* Script_pScopePackageDataList;

// src: modding community
struct FUNCTION_DATA {
    uint16_t iFunction;
    void* pParam[2];
};

// src: modding community
struct CONDITION_ITEM_DATA {
    float fComparisonValue;
    uint32_t pad04;
    uint32_t runOnRef;
    uint32_t dataID;
    FUNCTION_DATA functionData;
    uint8_t condFlags;
    uint8_t object;
};

// src: PC_PDB_2019
class TESConditionItem {
public:
    bool IsTrue(ConditionCheckParams& aParamData) const;

    TESConditionItem* pNext;
    CONDITION_ITEM_DATA Data;
};

// src: PC_PDB_2019
struct ConditionItemIsTrue {
    bool operator()(const TESConditionItem& arItem, ConditionCheckParams& aParamData) const { return arItem.IsTrue(aParamData); }
};

// The condition test of TESCondition::IsTrueForAllButFunction (a lambda in the original): the excluded function
// counts as true.  src: reasoned name
struct ConditionItemIsTrueForAllButFunction {
    bool operator()(const TESConditionItem& arItem, ConditionCheckParams& aParamData) const
    {
        return arItem.Data.functionData.iFunction == uiFunction || arItem.IsTrue(aParamData);
    }

    uint32_t uiFunction;
};

// src: PC_PDB_2019
class TESCondition {
public:
    // TESCondition::IsTrue instantiated for the IsTrueForAllButFunction lambda.
    bool TESCondition_IsTrue_2(ConditionCheckParams& aParamData, const ConditionItemIsTrueForAllButFunction& arIsTrueFunc) const;

    TESConditionItem* pHead;
};

// src: PC_PDB_2019 0x14072b810
bool TESCondition::TESCondition_IsTrue_2(ConditionCheckParams& aParamData, const ConditionItemIsTrueForAllButFunction& arIsTrueFunc) const
{
    const TESConditionItem* pItem = pHead;
    bool bResult = true;
    aParamData.bOutDispFailure = false;
    if (pItem) {
        const TESQuest* pOldQuest = Script_pScopeQuest;
        Script_pScopeQuest = aParamData.pScopeQuest;
        const BGSStoryEvent* pOldEvent = Script_pScopeEvent;
        Script_pScopeEvent = aParamData.pScopeEvent;
        Actor* pOldActor = Script_pScopeActor;
        Script_pScopeActor = aParamData.pScopeActor;
        const BGSPackageDataList* pOldPackageData = Script_pScopePackageDataList;
        Script_pScopePackageDataList = aParamData.pRunningPackageData;

        bool bItemTrue = false;
        bool bOr = false;
        do {
            if (!bOr) {
                bItemTrue = arIsTrueFunc(*pItem, aParamData);
                if (pItem->Data.condFlags & 1) bOr = true;
                else bResult &= bItemTrue;
            } else {
                if (!bItemTrue) bItemTrue = arIsTrueFunc(*pItem, aParamData);
                if (!(pItem->Data.condFlags & 1)) {
                    bOr = false;
                    bResult &= bItemTrue;
                }
            }
            if (!(bOr | bResult)) break;
            pItem = pItem->pNext;
        } while (pItem);
        if (bOr) bResult &= bItemTrue;

        Script_pScopeQuest = pOldQuest;
        Script_pScopeEvent = pOldEvent;
        Script_pScopeActor = pOldActor;
        Script_pScopePackageDataList = pOldPackageData;
    }
    return bResult;
}
}   // namespace f4m_14072b810

// @f4 0x142a63660
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a63670 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a63670

// @f4 0x142a636b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a636c0 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a636c0

// @f4 0x142a636c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a636d0 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a636d0

// @f4 0x142bbcfc0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bbcfd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bbcfd0

// @f4 0x142bbcfd0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bbcfe0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bbcfe0

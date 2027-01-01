#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <new>
#include "MemoryManager.h"
#include <string.h>
#include <limits.h>
#include "BSFixedString.h"
#include <emmintrin.h>
#include "Actor.h"
#include "TESObjectREFR.h"
#include "Setting.h"
#include <stdlib.h>
#include <intrin.h>
#include "NiPoint3.h"
#include <float.h>
#include "TESForm.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include "SCRIPT_PARAMETER.h"
#include "ScriptLocals.h"
#include "BaseFormComponent.h"
#include "BSExtraData.h"
#include <type_traits>
#include "BSScrapArray.h"
#include <functional>

// @f4 0x1404eebb0
// Script::BuildMessageBoxStringFromParameters   tesscriptfunctions.cpp:520
namespace f4m_1404eebc0 {
struct ScriptValue {
  float value;
};
struct Script;
struct TESObjectREFR;
struct ScriptLocals;
struct ScriptParameter;
extern bool Script_GetValue(float *value, const char *code, unsigned *offset,
                          TESObjectREFR *reference, TESObjectREFR *target,
                          Script *script, ScriptLocals *locals, bool parseOnly);
extern bool BGSMessage_IsValidMessageText(const char *format);
int FormatTextBuffer(char *output, size_t size, const char *format, ...);

bool Script_BuildMessageBoxStringFromParameters(const ScriptParameter *, const char *code,
                   TESObjectREFR *reference, TESObjectREFR *target,
                   Script *script, ScriptLocals *locals, void *,
                   unsigned *offset, const char *format, char *output,
                   size_t size) {
  short count = *reinterpret_cast<const short *>(code + *offset);
  *offset += sizeof(short);
  ScriptValue values[10] = {{}};
  for (short i = 0; i < count; ++i) {
    values[i].value = 0;
    if (!Script_GetValue(&values[i].value, code, offset, reference, target,
                       script, locals, true))
      return false;
  }
  if (BGSMessage_IsValidMessageText(format))
    FormatTextBuffer(output, size, format, values[0].value, values[1].value,
                     values[2].value, values[3].value, values[4].value,
                     values[5].value, values[6].value, values[7].value,
                     values[8].value, values[9].value);
  else
    FormatTextBuffer(output, size, format);
  return true;
}
}   // namespace f4m_1404eebc0

// @f4 0x1404eede0
// Script::BuildMessageBoxButtonsFromParameters   tesscriptfunctions.cpp:555
namespace f4m_1404eedf0 {
template <class T> inline T smaller(T a, T b) { return b < a ? b : a; }

struct Heap;
extern Heap DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(Heap *, unsigned *);
extern void *MemoryManager_Allocate(Heap *, size_t, unsigned, bool);
extern void MemoryManager_Deallocate(Heap *, void *, bool);

inline Heap *getHeap() {
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
  return &DAT_1438cc980;
}
struct ScriptString {
  char *data;
  unsigned short length, capacity;
  void assign(const char *text) {
    size_t characters = strlen(text);
    size_t required = characters + 1;
    char *oldData = data;
    if (required > capacity) {
      size_t bytes = smaller<size_t>(required, size_t(-1) / sizeof(*data));
      data = static_cast<char *>(MemoryManager_Allocate(getHeap(), bytes, 0, false));
      size_t allocated = data ? bytes : 0;
      capacity = static_cast<unsigned short>(
          allocated <= USHRT_MAX ? allocated : USHRT_MAX);
      required = smaller<size_t>(required, capacity);
    }
    if (required <= characters)
      characters = required - 1;
    if (data) {
      if (capacity >= 1) {
        size_t available = smaller<size_t>(characters, capacity);
        if (text + characters > data && data + available > text)
          memmove_s(data, available, text, characters);
        else
          memcpy_s(data, available, text, characters);
        data[characters] = 0;
        length = static_cast<unsigned short>(
            characters <= USHRT_MAX ? characters : USHRT_MAX);
      } else {
        length = 0;
      }
      if (oldData != data && oldData)
        MemoryManager_Deallocate(getHeap(), oldData, false);
    }
  }
  void BSStringT_Set(const char *text, size_t length);
};
struct ScriptParameter {
  const char *name;
  unsigned type, optional;
};
struct Script;
struct ScriptLocals;
struct Reference;
extern bool Script_ParseParameters(const ScriptParameter *, const char *, unsigned *,
                          Reference *, Reference *, Script *, ScriptLocals *,
                          ...);
extern const char *DAT_14372e318;

bool Script_BuildMessageBoxButtonsFromParameters(const ScriptParameter *, const char *code, Reference *source,
                   Reference *target, Script *script, ScriptLocals *locals,
                   double *, unsigned &offset, ScriptString *strings) {
  short count = *reinterpret_cast<const short *>(code + offset);
  offset += sizeof(count);
  for (short i = 0; i < count; ++i) {
    ScriptParameter parameter = {"String", 0, 0};
    char text[512];
    if (!Script_ParseParameters(&parameter, code, &offset, source, target, script,
                       locals, text))
      return false;
    strings[i].assign(text);
  }
  if (count < 1)
    strings->BSStringT_Set(DAT_14372e318, 0);
  return true;
}
}   // namespace f4m_1404eedf0

// @f4 0x1404ef3a0
// Script::ShowHelpMessageFunction   tesscriptfunctions.cpp:605
namespace f4m_1404ef3b0 {
struct SCRIPT_PARAMETER;
struct TESObjectREFR;
struct Script;
struct ScriptLocals;
struct BGSMessage;

bool Script_ParseParameters(const SCRIPT_PARAMETER*, const char*, unsigned int&, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, ...);
void BSFixedString_ctor(void*, const char*);
void HelpMessageManager_ResetHelpMessage(void*, const BSFixedString&);
const BSFixedString& BSFixedString_QEmptyString();
void HelpMessageManager_AddHelpMessage(void*, void*, const BSFixedString&, float, float, int, const BSFixedString&, int);
void BSFixedString_dtor(void*);
extern void* DAT_1459da118;

bool Script_ShowHelpMessageFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    BGSMessage* pmessage;
    char cevent[0x200];
    float finterval;
    float fduration;
    int imaxTimes;
    memset(cevent, 0, 0x200);
    finterval = 0.0f;
    fduration = 0.0f;
    imaxTimes = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pmessage, cevent, &finterval, &fduration, &imaxTimes))
        return false;
    if (!pmessage)
        return false;
    BSFixedString strevent;
    BSFixedString_ctor(&strevent, cevent);
    void* mgr = DAT_1459da118;
    HelpMessageManager_ResetHelpMessage(mgr, strevent);
    mgr = DAT_1459da118;
    const BSFixedString& empty = BSFixedString_QEmptyString();
    HelpMessageManager_AddHelpMessage(mgr, pmessage, strevent, finterval, fduration, imaxTimes, empty, 0);
    BSFixedString_dtor(&strevent);
    return true;
}
}   // namespace f4m_1404ef3b0

// @f4 0x1404ef500
// Script::GetButtonPressedFunction   tesscriptfunctions.cpp:639
namespace f4m_1404ef510 {
struct SCRIPT_PARAMETER;

class ScriptLocals;

// stand-in: TESForm (only the flags and form id are used here)
class TESForm {
public:
    bool IsTemporary() const { return (m_formFlags >> 14) & 1; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x10 - 0x08];
    uint32_t m_formFlags;               // 10 (bit 14: temporary)
    uint32_t m_formID;                  // 14
};

class TESObjectREFR : public TESForm {};
class Script : public TESForm {};

extern int8_t Script_m_cButtonValue;                        // button pressed in the last script message box (-1: none)
extern uint32_t Script_m_iButtonOwner;                      // form id of the script or reference that showed it

// src: string in the executable (console command table: GetButtonPressed)
bool Cmd_GetButtonPressed_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    uint32_t ownerID;
    if (thisObj && !thisObj->IsTemporary())
        ownerID = thisObj->m_formID;
    else if (scriptObj)
        ownerID = scriptObj->m_formID;
    else
        return false;

    if (Script_m_cButtonValue > -1 && ownerID == Script_m_iButtonOwner) {
        result = Script_m_cButtonValue;
        Script_m_cButtonValue = -1;
        Script_m_iButtonOwner = 0;
        return true;
    }
    result = -1.0f;
    return true;
}
}   // namespace f4m_1404ef510

// @f4 0x1404ef660
// Script::GetWithinDistanceFunction   tesscriptfunctions.cpp:713
namespace f4m_1404ef670 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: what a condition function is evaluated on
struct ConditionCheckParams {
    void ConditionCheckParams_ctor(TESObjectREFR* subject);     // the constructor: subject reference, no target

    uint8_t data[0x70];
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool Script_GetWithinDistanceConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);   // the condition

// src: string in the executable (console command table: GetWithinDistance)
bool Cmd_GetWithinDistance_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESObjectREFR* target = 0;
    float distance = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &target,
            &distance))
        return false;
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(thisObj);
    return Script_GetWithinDistanceConditionFunction(params, target, (void*)(uintptr_t)(uint32_t)distance, result);
}
}   // namespace f4m_1404ef670

// @f4 0x1404f0040
// Script::DropItemFunction   tesscriptfunctions.cpp:1296
namespace f4m_1404f0050 {
struct Bits_1404f0050
{
    uint32_t capacity : 31;
    uint32_t local : 1;
};

struct Target_1404f0050
{
    virtual void unk000();
    virtual void unk001();
    virtual void unk002();
    virtual void unk003();
    virtual void unk004();
    virtual void unk005();
    virtual void unk006();
    virtual void unk007();
    virtual void unk008();
    virtual void unk009();
    virtual void unk010();
    virtual void unk011();
    virtual void unk012();
    virtual void unk013();
    virtual void unk014();
    virtual void unk015();
    virtual void unk016();
    virtual void unk017();
    virtual void unk018();
    virtual void unk019();
    virtual void unk020();
    virtual void unk021();
    virtual void unk022();
    virtual void unk023();
    virtual void unk024();
    virtual void unk025();
    virtual void unk026();
    virtual void unk027();
    virtual void unk028();
    virtual void unk029();
    virtual void unk030();
    virtual void unk031();
    virtual void unk032();
    virtual void unk033();
    virtual void unk034();
    virtual void unk035();
    virtual void unk036();
    virtual void unk037();
    virtual void unk038();
    virtual void unk039();
    virtual void unk040();
    virtual void unk041();
    virtual void unk042();
    virtual void unk043();
    virtual void unk044();
    virtual void unk045();
    virtual void unk046();
    virtual void unk047();
    virtual void unk048();
    virtual void unk049();
    virtual void unk050();
    virtual void unk051();
    virtual void unk052();
    virtual void unk053();
    virtual void unk054();
    virtual void unk055();
    virtual void unk056();
    virtual void unk057();
    virtual void unk058();
    virtual void unk059();
    virtual void unk060();
    virtual void unk061();
    virtual void unk062();
    virtual void unk063();
    virtual void unk064();
    virtual void unk065();
    virtual void unk066();
    virtual void unk067();
    virtual void unk068();
    virtual void unk069();
    virtual void unk070();
    virtual void unk071();
    virtual void unk072();
    virtual void unk073();
    virtual void unk074();
    virtual void unk075();
    virtual void unk076();
    virtual void unk077();
    virtual void unk078();
    virtual void unk079();
    virtual void unk080();
    virtual void unk081();
    virtual void unk082();
    virtual void unk083();
    virtual void unk084();
    virtual void unk085();
    virtual void unk086();
    virtual void unk087();
    virtual void unk088();
    virtual void unk089();
    virtual void unk090();
    virtual void unk091();
    virtual void unk092();
    virtual void unk093();
    virtual void unk094();
    virtual void unk095();
    virtual void unk096();
    virtual void unk097();
    virtual void unk098();
    virtual void unk099();
    virtual void unk100();
    virtual void unk101();
    virtual void unk102();
    virtual void unk103();
    virtual void unk104();
    virtual void unk105();
    virtual void unk106();
    virtual void unk107();
    virtual void unk108();
    virtual void invoke(uint32_t* first, Bits_1404f0050* second);
};

struct CallResult_1404f0050
{
    uint32_t code;
    uint32_t subcode;
};

struct DataArray_1404f0050
{
    Bits_1404f0050 flags;
    uint32_t unk04;
    void* cleanup;
    uint64_t unk10;
    uint32_t size;
    uint32_t unk1c;
    void* owner;
    uint32_t code;
    uint32_t type;
    __m128i zero;
    uint64_t unk40;
};

bool Script_ParseParameters(void* context, void* arg2, void* arg8, Target_1404f0050* target,
                   void* arg4, void* arg5, void* arg6,
                   void** pItem, CallResult_1404f0050* result);

void BSTArrayBase_ctor(uint32_t* size);
void BSTSmallArrayHeapAllocatorCore_Deallocate(Bits_1404f0050* flags);
void BSTArrayBase_dtor(uint32_t* size);

bool Script_DropItemFunction(void* context, void* arg2, Target_1404f0050* target,
                   void* arg4, void* arg5, void* arg6, void* arg7, void* arg8)
{
    void* pItem = 0;
    CallResult_1404f0050 result;

    result.code = 0;

    if (!Script_ParseParameters(context, arg2, arg8, target, arg4, arg5, arg6, &pItem, &result))
        return false;

    if (target != 0) {
        void* owner = pItem;
        uint32_t code = result.code;
        DataArray_1404f0050 data;
        Bits_1404f0050* bits = &data.flags;
        bits->capacity = 0;
        bits->local = 1;

        BSTArrayBase_ctor(&data.size);

        __m128i zeroVec = {0};
        data.zero = zeroVec;
        data.owner = owner;
        data.code = code;
        data.type = 3;
        data.unk40 = 0;

        target->invoke(&result.subcode, &data.flags);

        if (data.flags.local || data.cleanup != 0) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&data.flags);
            data.size = 0;
        }

        BSTArrayBase_dtor(&data.size);
    }

    return true;
}
}   // namespace f4m_1404f0050

// @f4 0x1404f0400
// Script::RemoveAllItemsFunction   tesscriptfunctions.cpp:1132
namespace f4m_1404f0410 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    void TESObjectREFR_RemoveAllItems(TESObjectREFR* container, int32_t retainOwnership);  // moves or removes all items
};

// stand-in: PlayerCharacter
class PlayerCharacter {
public:
    void PlayerCharacter_CheckForQuestTargetUpdate(TESObjectREFR* ref);     // notes that the inventory of a reference changed
};

extern PlayerCharacter* pPlayer;  // the player

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: RemoveAllItems)
bool Cmd_RemoveAllItems_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESObjectREFR* container = 0;
    uint32_t retainOwnership = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &container,
            &retainOwnership))
        return false;
    uint8_t retain = 0;
    if (retainOwnership)
        retain = 1;
    if (thisObj) {
        thisObj->TESObjectREFR_RemoveAllItems(container, retain != 0);
        pPlayer->PlayerCharacter_CheckForQuestTargetUpdate(thisObj);
    }
    return true;
}
}   // namespace f4m_1404f0410

// @f4 0x1404f0760
// Script::ActivateFunction   tesscriptfunctions.cpp:1355
namespace f4m_1404f0770 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESBoundObject;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();

    bool IsDisabled() const { return (m_formFlags >> 11) & 1; }

    TESObjectREFR* TESObjectREFR_GetActionRef();     // the reference that activates this one by default
    bool TESObjectREFR_GetAction(uint32_t flag);  // whether an activation flag is set
    void TESObjectREFR_SetAction(uint32_t flag);  // sets an activation flag
    void TESObjectREFR_ClearAction(uint32_t flag);  // clears an activation flag
    bool TESObjectREFR_ActivateRef(TESObjectREFR* activator, TESBoundObject* object, int32_t count, bool defaultProcessingOnly,
        bool fromPrefab, bool looping);  // activates the reference

    uint8_t pad08[0x10 - 0x08];
    uint32_t m_formFlags;               // 10 (bit 11: disabled)
};

extern TESObjectREFR* pPlayer;                // the player
extern __declspec(thread) uint32_t DAT_146a8c898;   // how deeply Activate commands are nested on this thread

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: Activate)
bool Cmd_Activate_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESObjectREFR* activator = 0;
    uint32_t runOnActivate = 0;
    if (pPlayer == thisObj)
        return false;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &activator, &runOnActivate))
        return false;
    if (!thisObj || DAT_146a8c898 > 5)
        return true;
    ++DAT_146a8c898;
    if (!activator)
        activator = thisObj->TESObjectREFR_GetActionRef();
    if (activator && !activator->IsDisabled()) {
        if (runOnActivate == 0) {
            const bool wasSet = thisObj->TESObjectREFR_GetAction(1);
            if (!wasSet)
                thisObj->TESObjectREFR_SetAction(1);
            thisObj->TESObjectREFR_SetAction(2);
            thisObj->TESObjectREFR_ActivateRef(activator, 0, 1, false, false, false);
            thisObj->TESObjectREFR_ClearAction(2);
            if (!wasSet)
                thisObj->TESObjectREFR_ClearAction(1);
        } else {
            thisObj->TESObjectREFR_ActivateRef(activator, 0, 1, false, false, false);
        }
    }
    --DAT_146a8c898;
    return true;
}
}   // namespace f4m_1404f0770

// @f4 0x1404f0900
// Script::IsActionRefFunction   tesscriptfunctions.cpp:1322
namespace f4m_1404f0910 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: TESObjectREFR (only the action reference is used here)
class TESObjectREFR {
public:
    TESObjectREFR* TESObjectREFR_GetActionRef();     // the reference this one is acting on
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsActionRef)
bool Cmd_IsActionRef_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    result = 0;
    TESObjectREFR* ref = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &ref))
        return false;
    if (thisObj && ref && ref == thisObj->TESObjectREFR_GetActionRef())
        result = 1.0f;
    if (Script_m_bSystemOutput)
        DAT_1458e0ae0->ConsoleLog_PrintLine("IsActionRef >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404f0910

// @f4 0x1404f1170
// Script::ModActorValueFunction   tesscriptfunctions.cpp:1913
namespace f4m_1404f1180 {
struct ScriptParameters;
struct Script;
struct ScriptState;
struct ScriptLogger;
struct ObjectReference;
struct EffectTarget;

typedef const char* (*GetReferenceName)(ObjectReference*);
typedef void (*ApplyEffect)(EffectTarget*, uint32_t, ObjectReference*, float);

struct EffectTarget
{
    ApplyEffect* operations;

    void Apply(ObjectReference* effect, float magnitude)
    {
        operations[6](this, 0, effect, magnitude);
    }
};

struct ObjectReference
{
    GetReferenceName* operations;
    uint8_t referenceState[0x50];
    EffectTarget effects;
    uint8_t effectState[0x10c];
    uint32_t flags;

    bool IsUnavailable() const { return (flags >> 3) & 1; }

    const char* GetName()
    {
        return operations[0x1d0 / sizeof(GetReferenceName)](this);
    }
};

extern __declspec(thread) bool Script_m_bSystemOutput;
extern ScriptLogger* DAT_1458e0ae0;
extern const char DAT_142c9a4c0[];
void ConsoleLog_PrintLine(ScriptLogger* logger, const char* format, ...);
bool Script_ParseParameters(const ScriptParameters* parameters, const uint8_t* bytecode, uint32_t* offset,
                   ObjectReference* subject, ObjectReference* caller, Script* script, ScriptState* state, ...);

bool Script_ModActorValueFunction(const ScriptParameters* parameters, const uint8_t* bytecode,
                   ObjectReference* subject, ObjectReference* caller, Script* script,
                   ScriptState* state, double* result, uint32_t* offset)
{
    ObjectReference* effect = 0;
    float magnitude = 0.0f;
    const bool parsed = Script_ParseParameters(parameters, bytecode, offset, subject, caller,
                                    script, state, &effect, &magnitude);
    if (!parsed)
        return parsed;

    if (subject && effect)
    {
        if (!effect->IsUnavailable())
        {
            subject->effects.Apply(effect, magnitude);
            return true;
        }
        if (Script_m_bSystemOutput)
        {
            ScriptLogger* logger = DAT_1458e0ae0;
            ConsoleLog_PrintLine(logger, DAT_142c9a4c0, effect->GetName());
        }
    }
    return true;
}
}   // namespace f4m_1404f1180

// @f4 0x1404f15b0
// Script::RestoreActorValueFunction   tesscriptfunctions.cpp:2022
namespace f4m_1404f15c0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: ActorValueInfo (TESForm virtuals up to the editor id; only the fields used here)
class ActorValueInfo {
public:
    virtual ~ActorValueInfo();
    virtual void vf08(); virtual void vf10(); virtual void vf18(); virtual void vf20();
    virtual void vf28(); virtual void vf30(); virtual void vf38(); virtual void vf40();
    virtual void vf48(); virtual void vf50(); virtual void vf58(); virtual void vf60();
    virtual void vf68(); virtual void vf70(); virtual void vf78(); virtual void vf80();
    virtual void vf88(); virtual void vf90(); virtual void vf98(); virtual void vfA0();
    virtual void vfA8(); virtual void vfB0(); virtual void vfB8(); virtual void vfC0();
    virtual void vfC8(); virtual void vfD0(); virtual void vfD8(); virtual void vfE0();
    virtual void vfE8(); virtual void vfF0(); virtual void vfF8(); virtual void vf100();
    virtual void vf108(); virtual void vf110(); virtual void vf118(); virtual void vf120();
    virtual void vf128(); virtual void vf130(); virtual void vf138(); virtual void vf140();
    virtual void vf148(); virtual void vf150(); virtual void vf158(); virtual void vf160();
    virtual void vf168(); virtual void vf170(); virtual void vf178(); virtual void vf180();
    virtual void vf188(); virtual void vf190(); virtual void vf198(); virtual void vf1A0();
    virtual void vf1A8(); virtual void vf1B0(); virtual void vf1B8(); virtual void vf1C0();
    virtual void vf1C8();
    virtual const char* GetFormEditorID();          // 1d0

    bool IsEnumeration() const { return (m_avFlags >> 2) & 1; }
    bool IsScriptLocked() const { return (m_avFlags >> 3) & 1; }

    uint8_t pad08[0x16c - 0x08];
    uint32_t m_avFlags;                 // 16c (bit 2: takes one of a fixed set of whole values, bit 3: not for scripts)
    uint8_t pad170[0x178 - 0x170];
    uint32_t m_numEnumValues;           // 178
};

// stand-in: ActorValueOwner
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual void vf08(); virtual void vf10(); virtual void vf18();
    virtual void vf20(); virtual void vf28(); virtual void vf30(); virtual void vf38();
    virtual void RestoreActorValue(const ActorValueInfo& info, float amount);   // 40
    virtual void SetActorValue(const ActorValueInfo& info, float value);   // 48
};

// stand-in: TESObjectREFR (only its actor value owner is used here)
class TESObjectREFR {
public:
    uint8_t pad00[0x58];
    ActorValueOwner m_actorValueOwner;  // 58
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: RestoreValue)
bool Cmd_RestoreValue_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    ActorValueInfo* info = 0;
    float amount = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &info, &amount))
        return false;

    if (thisObj && info) {
        if (!info->IsScriptLocked()) {
            thisObj->m_actorValueOwner.RestoreActorValue(*info, amount);
        } else if (Script_m_bSystemOutput) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->ConsoleLog_PrintLine("Actor Value '%s' cannot be modified in scripts or the console.", info->GetFormEditorID());
        }
    }
    return true;
}
}   // namespace f4m_1404f15c0

// @f4 0x1404f16a0
// Script::GetGameSettingFunction   tesscriptfunctions.cpp:2362
namespace f4m_1404f16b0 {
struct SettingLookup {
  Setting **result;
};
struct SettingTable;
struct SettingIndex {
  void *allocator;
  unsigned height, order;
  SettingTable *root;
};
extern GameSettingCollection *SettingT_pCollection;
extern void *DAT_1458e0ae0;
extern __declspec(thread) bool Script_m_bSystemOutput;
extern void SettingT_InitCollection();
extern BSFixedString *BSFixedString_ctor(BSFixedString *, const char *);
extern void BSFixedString_dtor(BSFixedString *);
extern void BSTBTreePolicy_Search(SettingTable *, const BSFixedString &,
                          SettingLookup &);
extern int Setting_DataType(const char *);
extern bool Script_ParseParameters(void *, void *, void *, void *, void *, void *,
                          void *, ...);
extern void ConsoleLog_PrintLine(void *, const char *, ...);
// src: STRING GameSetting console messages.
bool Script_GetGameSettingFunction(void *params, void *data, void *self, void *containing,
                   void *script, void *locals, float *result, void *offset) {
  char name[512];
  *result = 0;
  if (!Script_ParseParameters(params, data, offset, self, containing, script, locals,
                     name))
    return false;
  SettingT_InitCollection();
  GameSettingCollection *collection = SettingT_pCollection;
  Setting *found = 0;
  BSFixedString key;
  BSFixedString *fixed = BSFixedString_ctor(&key, name);
  SettingLookup lookup = {&found};
  SettingTable *table =
      reinterpret_cast<const SettingIndex *>(collection->Settings)->root;
  if (table)
    BSTBTreePolicy_Search(table, *fixed, lookup);
  BSFixedString_dtor(&key);
  Setting *setting = found;
  if (setting) {
    switch (Setting_DataType(setting->pKey)) {
    case 3:
      *result = static_cast<float>(setting->uValue.i);
      if (Script_m_bSystemOutput)
        ConsoleLog_PrintLine(DAT_1458e0ae0, "GameSetting %s >> %i", setting->pKey,
                      setting->uValue.i);
      break;
    case 5:
      *result = setting->uValue.f;
      if (Script_m_bSystemOutput)
        ConsoleLog_PrintLine(DAT_1458e0ae0, "GameSetting %s >> %.2f", setting->pKey,
                      setting->uValue.f);
      break;
    case 6:
      if (Script_m_bSystemOutput)
        ConsoleLog_PrintLine(DAT_1458e0ae0, "GameSetting %s >> '%s'", setting->pKey,
                      setting->uValue.str);
      break;
    default:
      if (Script_m_bSystemOutput)
        ConsoleLog_PrintLine(DAT_1458e0ae0, "GameSetting %s >> UNKNOWN TYPE",
                      setting->pKey);
    }
  } else if (Script_m_bSystemOutput)
    ConsoleLog_PrintLine(DAT_1458e0ae0, "GameSetting %s >> NOT FOUND", name);
  return true;
}
}   // namespace f4m_1404f16b0

// @f4 0x1404f18f0
// Script::SetGameSettingFunction   tesscriptfunctions.cpp:2414
namespace f4m_1404f1900 {
// SetGameSetting console command: looks a game setting up by name, parses the new value by the setting's type,
// stores it and echoes the result to the console.

class TESObjectREFR;
class ConsoleLog;

// A game setting: vtable, value, then the name (whose first letter gives the type).
class Setting
{
public:
    enum Type
    {
        kType_Bool = 0,
        kType_Char = 1,
        kType_UChar = 2,
        kType_Int = 3,
        kType_UInt = 4,
        kType_Float = 5,
        kType_String = 6,
        kType_RGB = 7,
        kType_RGBA = 8,
    };

    virtual void Unk_00();

    union
    {
        bool b;
        int32_t i;
        uint32_t u;
        float f;
        char* s;
    } value;          // 08
    const char* name; // 10
};

// Collects the setting a lookup finds.
struct SettingFinder
{
    explicit SettingFinder(Setting** a_result) : result(a_result) {}

    Setting** result;
};

class SettingMap;

class GameSettingCollection
{
public:
    void* unk000[0x25];  // 000
    SettingMap* settings; // 128
};

extern GameSettingCollection* SettingT_pCollection;
extern ConsoleLog* DAT_1458e0ae0;
extern __declspec(thread) bool Script_m_bSystemOutput;
extern Setting fSurvivalCompassLocationMaxDist;
extern Setting fSurvivalPerceptionCompassBase;
extern Setting fSurvivalPerceptionCompassMult;
extern Setting bEnableConsoleMenuDuringSurvival;

bool Script_ParseParameters(void* paramInfo, void* scriptData, uint32_t* opcodeOffset, TESObjectREFR* thisObj,
                   void* containingObj, void* scriptObj, void* locals, ...);
void SettingT_InitCollection();
BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
void BSFixedString_dtor(BSFixedString* string);
void BSTBTreePolicy_Search(SettingMap* map, BSFixedString* key, SettingFinder& finder);
int Setting_DataType(const char* name);
void SettingHandlerMap_SettingUpdated(Setting* setting);
void Setting_op_assign(Setting* setting, const char* text);
void ConsoleLog_PrintLine(ConsoleLog* log, const char* format, ...);

// Looks a game setting up by name.
inline Setting* GetGameSetting(const char* settingName)
{
    SettingT_InitCollection();
    GameSettingCollection* collection = SettingT_pCollection;
    Setting* setting = 0;
    BSFixedString name;
    BSFixedString* key = BSFixedString_ctor(&name, settingName);
    SettingFinder finder(&setting);
    if (collection->settings)
        BSTBTreePolicy_Search(collection->settings, key, finder);
    BSFixedString_dtor(&name);
    return setting;
}

bool Script_SetGameSettingFunction(void* paramInfo, void* scriptData, TESObjectREFR* thisObj, void* containingObj, void* scriptObj,
                   void* locals, double* result, uint32_t* opcodeOffset)
{
    char settingName[512];
    char valueText[512];
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, settingName,
                       valueText))
        return false;

    Setting* setting = GetGameSetting(settingName);

    if (setting == &fSurvivalCompassLocationMaxDist || setting == &fSurvivalPerceptionCompassBase || setting == &fSurvivalPerceptionCompassMult)
        setting = 0;
    if (setting == &bEnableConsoleMenuDuringSurvival || !setting) {
        ConsoleLog_PrintLine(DAT_1458e0ae0, "GameSetting %s >> NOT FOUND", settingName);
        return true;
    }

    switch (Setting_DataType(setting->name)) {
    case Setting::kType_Int:
        setting->value.i = atoi(valueText);
        SettingHandlerMap_SettingUpdated(setting);
        if (Script_m_bSystemOutput)
            ConsoleLog_PrintLine(DAT_1458e0ae0, "GameSetting %s >> %i", setting->name, setting->value.i);
        return true;
    case Setting::kType_UInt:
        setting->value.u = atoi(valueText);
        SettingHandlerMap_SettingUpdated(setting);
        if (Script_m_bSystemOutput)
            ConsoleLog_PrintLine(DAT_1458e0ae0, "GameSetting %s >> %u", setting->name, setting->value.u);
        return true;
    case Setting::kType_Float:
        setting->value.f = (float)atof(valueText);
        SettingHandlerMap_SettingUpdated(setting);
        if (Script_m_bSystemOutput)
            ConsoleLog_PrintLine(DAT_1458e0ae0, "GameSetting %s >> %.2f", setting->name, setting->value.f);
        return true;
    case Setting::kType_String:
        Setting_op_assign(setting, valueText);
        if (Script_m_bSystemOutput)
            ConsoleLog_PrintLine(DAT_1458e0ae0, "GameSetting %s >> '%s'", setting->name, setting->value.s);
        return true;
    case Setting::kType_RGB:
        setting->value.u = strtoul(valueText, 0, 16) << 8;
        SettingHandlerMap_SettingUpdated(setting);
        if (Script_m_bSystemOutput)
            ConsoleLog_PrintLine(DAT_1458e0ae0, "GameSetting %s >> %06x", setting->name, setting->value.u >> 8);
        return true;
    case Setting::kType_RGBA:
        setting->value.u = strtoul(valueText, 0, 16);
        SettingHandlerMap_SettingUpdated(setting);
        if (Script_m_bSystemOutput)
            ConsoleLog_PrintLine(DAT_1458e0ae0, "GameSetting %s >> %08x", setting->name, setting->value.u);
        return true;
    case Setting::kType_Bool:
        setting->value.b = atoi(valueText) != 0;
        SettingHandlerMap_SettingUpdated(setting);
        if (Script_m_bSystemOutput)
            ConsoleLog_PrintLine(DAT_1458e0ae0, "GameSetting %s >> %i", setting->name, setting->value.i);
        return true;
    default:
        ConsoleLog_PrintLine(DAT_1458e0ae0, "GameSetting %s >> UNKNOWN TYPE", settingName);
        return true;
    }
}
}   // namespace f4m_1404f1900

// @f4 0x1404f1d00
// Script::GetINISettingFunction   tesscriptfunctions.cpp:2559
namespace f4m_1404f1d10 {
struct ScriptParameter;
struct Script;
struct ScriptLocals;
struct TESObjectREFR;
struct SettingCollection;
struct ConsoleLog;

struct Setting {
    enum Type { Boolean, Character, UnsignedCharacter, Integer, UnsignedInteger, Float, String, RGB, RGBA };
    void* vtable;
    union {
        bool boolean;
        int integer;
        float number;
        const char* string;
        uint32_t color;
    } value;
    const char* name;
};

bool Script_ParseParameters(const ScriptParameter*, const void*, uint32_t*, TESObjectREFR*,
                   TESObjectREFR*, Script*, ScriptLocals*, ...);
void SettingT_InitCollection_2();
void SettingT_InitCollection_3();
extern SettingCollection* SettingT_pCollection_2;
extern SettingCollection* SettingT_pCollection_3;
Setting* SettingCollectionList_GetPtr(SettingCollection*, const char*);
Setting::Type Setting_DataType(const char*);
extern ConsoleLog* DAT_1458e0ae0;
void ConsoleLog_PrintLine(ConsoleLog*, const char*, ...);

// src: INISetting console messages, argument decoding and typed script result.
bool GetINISetting(const ScriptParameter* params, const void* data, TESObjectREFR* self,
                   TESObjectREFR* container, Script* script, ScriptLocals* locals,
                   float* result, uint32_t* offset)
{
    char name[512];
    if (!Script_ParseParameters(params, data, offset, self, container, script, locals, name))
        return false;

    SettingT_InitCollection_2();
    Setting* setting = SettingCollectionList_GetPtr(SettingT_pCollection_2, name);
    if (!setting) {
        SettingT_InitCollection_3();
        setting = SettingCollectionList_GetPtr(SettingT_pCollection_3, name);
    }
    if (!setting) {
        ConsoleLog_PrintLine(DAT_1458e0ae0, "INISetting %s >> NOT FOUND", name);
        return true;
    }

    switch (Setting_DataType(setting->name)) {
    case Setting::Integer:
        ConsoleLog_PrintLine(DAT_1458e0ae0, "INISetting %s >> %i", name, setting->value.integer);
        *result = static_cast<float>(setting->value.integer);
        break;
    case Setting::Float:
        ConsoleLog_PrintLine(DAT_1458e0ae0, "INISetting %s >> %.2f", name, setting->value.number);
        *result = setting->value.number;
        break;
    case Setting::String:
        ConsoleLog_PrintLine(DAT_1458e0ae0, "INISetting %s >> '%s'", name, setting->value.string);
        break;
    case Setting::Boolean:
        ConsoleLog_PrintLine(DAT_1458e0ae0, "INISetting %s >> %i", name, setting->value.boolean ? 1 : 0);
        *result = static_cast<float>(setting->value.boolean);
        break;
    case Setting::RGB:
        ConsoleLog_PrintLine(DAT_1458e0ae0, "INISetting %s >> %06x", name, setting->value.color >> 8);
        *result = static_cast<float>(setting->value.color >> 8);
        break;
    case Setting::RGBA:
        ConsoleLog_PrintLine(DAT_1458e0ae0, "INISetting %s >> %08x", name, setting->value.color);
        *result = static_cast<float>(setting->value.color);
        break;
    default:
        ConsoleLog_PrintLine(DAT_1458e0ae0, "INISetting %s >> UNKNOWN TYPE", name);
    }
    return true;
}
}   // namespace f4m_1404f1d10

// @f4 0x1404f23f0
// Script::KillActorFunction   tesscriptfunctions.cpp:2095
namespace f4m_1404f2400 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESForm;
class TESObjectREFR;

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);  // parses the command's parameters

// stand-in: TBO_InstanceData (refcounted instance data of an object)
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();

    volatile long m_refCount;           // 08
};

// stand-in: BGSObjectInstance (an object with its instance data)
struct BGSObjectInstance {
    void BGSObjectInstance_ctor(TESForm* object, TBO_InstanceData* data);    // the constructor

    TESForm* m_object;                  // 00
    TBO_InstanceData* m_instanceData;   // 08
};

// stand-in: HitData (what a hit did)
struct HitData {
    void HitData_ctor();               // the constructor
    void HitData_dtor();               // the destructor

    uint8_t pad00[0xc4];
    uint32_t m_flags;                   // c4
    uint8_t padc8[0xd0 - 0xc8];
    uint32_t m_dealtDamage;             // d0
    uint8_t padd4[0xe0 - 0xd4];
};

class ActorValueInfo;

// stand-in: ActorValueOwner (the actor value interface of an actor)
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float vf008(ActorValueInfo* value);     // 08: the current value
    virtual void vf010();
    virtual void vf018();
    virtual void vf020();
    virtual void vf028();
    virtual void vf030(int32_t modifier, ActorValueInfo* value, float delta);   // 30: changes a modifier
};

// stand-in: the interface at Actor+0x110
class ActorState {
public:
    virtual ~ActorState();
    virtual void vf008();
    virtual void vf010();
    virtual void vf018();
    virtual bool vf020();               // 20: whether the actor is dead
};

// stand-in: the magic effect whose value the kill restores
class EffectSetting {
public:
    uint8_t pad00[0x100];
    ActorValueInfo* m_primaryValue;     // 100
    uint8_t pad108[0x114 - 0x108];
    uint8_t m_flags;                    // 114
};

// stand-in: the race-like data returned by Actor_GetBodyPartData
class ActorKillData {
public:
    EffectSetting* BGSBodyPartData_GetBodyPart(uint32_t index);   // an effect of this data
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void vf008();
    virtual void vf010();
    virtual void vf018();
    virtual void vf020();
    virtual void vf028();
    virtual void vf030();
    virtual void vf038();
    virtual void vf040();
    virtual void vf048();
    virtual void vf050();
    virtual void vf058();
    virtual void vf060();
    virtual void vf068();
    virtual void vf070();
    virtual void vf078();
    virtual void vf080();
    virtual void vf088();
    virtual void vf090();
    virtual void vf098();
    virtual void vf0a0();
    virtual void vf0a8();
    virtual void vf0b0();
    virtual void vf0b8();
    virtual void vf0c0();
    virtual void vf0c8();
    virtual void vf0d0();
    virtual void vf0d8();
    virtual void vf0e0();
    virtual void vf0e8();
    virtual void vf0f0();
    virtual void vf0f8();
    virtual void vf100();
    virtual void vf108();
    virtual void vf110();
    virtual void vf118();
    virtual void vf120();
    virtual void vf128();
    virtual void vf130();
    virtual void vf138();
    virtual void vf140();
    virtual void vf148();
    virtual void vf150();
    virtual void vf158();
    virtual void vf160();
    virtual void vf168();
    virtual void vf170();
    virtual void vf178();
    virtual void vf180();
    virtual void vf188();
    virtual void vf190();
    virtual void vf198();
    virtual void vf1a0();
    virtual void vf1a8();
    virtual void vf1b0();
    virtual void vf1b8();
    virtual void vf1c0();
    virtual void vf1c8();
    virtual void vf1d0();
    virtual void vf1d8();
    virtual void vf1e0();
    virtual void vf1e8();
    virtual void vf1f0();
    virtual void vf1f8();
    virtual void vf200();
    virtual void vf208();
    virtual void vf210();
    virtual void vf218();
    virtual void vf220();
    virtual void vf228();
    virtual void vf230();
    virtual void vf238();
    virtual void vf240();
    virtual void vf248();
    virtual void vf250();
    virtual void vf258();
    virtual void vf260();
    virtual void vf268();
    virtual void vf270();
    virtual void vf278();
    virtual void vf280();
    virtual void vf288();
    virtual void vf290();
    virtual void vf298();
    virtual void vf2a0();
    virtual void vf2a8();
    virtual void vf2b0();
    virtual void vf2b8();
    virtual void vf2c0();
    virtual void vf2c8();
    virtual void vf2d0();
    virtual void vf2d8();
    virtual void vf2e0();
    virtual void vf2e8();
    virtual void vf2f0();
    virtual void vf2f8();
    virtual void vf300();
    virtual void vf308();
    virtual void vf310();
    virtual void vf318();
    virtual void vf320();
    virtual void vf328();
    virtual void vf330();
    virtual void vf338();
    virtual void vf340();
    virtual void vf348();
    virtual void vf350();
    virtual void vf358();
    virtual void vf360();
    virtual void vf368();
    virtual void vf370();
    virtual void vf378();
    virtual void vf380();
    virtual void vf388();
    virtual void vf390();
    virtual void vf398();
    virtual void vf3a0();
    virtual void vf3a8();
    virtual void vf3b0();
    virtual void vf3b8();
    virtual void vf3c0();
    virtual void vf3c8();
    virtual void vf3d0();
    virtual void vf3d8();
    virtual void vf3e0();
    virtual void vf3e8();
    virtual bool vf3f0();               // 3f0
    virtual void vf3f8();
    virtual void vf400();
    virtual void vf408();
    virtual void vf410();
    virtual void vf418();
    virtual void vf420();
    virtual void vf428();
    virtual void vf430();
    virtual void vf438();
    virtual void vf440();
    virtual void vf448();
    virtual void vf450();
    virtual void vf458();
    virtual void vf460();
    virtual void vf468();
    virtual void vf470();
    virtual void vf478();
    virtual void vf480();
    virtual void vf488();
    virtual void vf490();
    virtual void vf498();
    virtual void vf4a0();
    virtual void vf4a8();
    virtual void vf4b0();
    virtual void vf4b8();
    virtual void vf4c0();
    virtual void vf4c8();
    virtual void vf4d0();
    virtual void vf4d8();
    virtual void vf4e0();
    virtual void vf4e8();
    virtual void vf4f0();
    virtual void vf4f8();
    virtual void vf500();
    virtual void vf508();
    virtual void vf510();
    virtual void vf518();
    virtual void vf520();
    virtual void vf528();
    virtual void vf530();
    virtual void vf538();
    virtual void vf540();
    virtual void vf548();
    virtual void vf550();
    virtual void vf558();
    virtual void vf560();
    virtual void vf568();
    virtual void vf570();
    virtual void vf578();
    virtual void vf580();
    virtual void vf588();
    virtual void vf590();
    virtual void vf598();
    virtual void vf5a0();
    virtual void vf5a8();
    virtual void vf5b0();
    virtual void vf5b8();
    virtual void vf5c0();
    virtual void vf5c8();
    virtual void vf5d0();
    virtual void vf5d8();
    virtual void vf5e0();
    virtual void vf5e8();
    virtual void vf5f0();
    virtual void vf5f8();
    virtual void vf600();
    virtual void vf608();
    virtual void vf610();
    virtual void vf618();
    virtual void vf620();
    virtual void vf628();
    virtual void vf630();
    virtual void vf638();
    virtual void vf640();
    virtual void vf648();
    virtual void vf650();
    virtual void vf658();
    virtual void vf660();
    virtual void vf668();
    virtual void vf670();
    virtual void vf678();
    virtual void vf680();
    virtual void vf688();
    virtual void vf690();
    virtual void vf698();
    virtual void vf6a0();
    virtual void vf6a8();
    virtual void vf6b0();
    virtual void vf6b8();
    virtual void vf6c0();
    virtual void vf6c8();
    virtual void vf6d0();
    virtual void vf6d8();
    virtual void vf6e0();
    virtual void vf6e8();
    virtual void vf6f0();
    virtual void vf6f8();
    virtual void vf700();
    virtual void vf708();
    virtual void vf710();
    virtual void vf718();
    virtual void vf720();
    virtual void vf728();
    virtual void vf730();
    virtual void vf738();
    virtual void vf740();
    virtual void vf748();
    virtual void vf750();
    virtual void vf758();
    virtual void vf760();
    virtual void vf768();
    virtual void vf770();
    virtual void vf778();
    virtual void vf780();
    virtual void vf788();
    virtual void vf790();
    virtual void vf798();
    virtual void vf7a0();
    virtual void vf7a8();
    virtual void vf7b0();
    virtual void vf7b8();
    virtual void vf7c0();
    virtual void vf7c8();
    virtual void vf7d0();
    virtual void vf7d8();
    virtual void vf7e0();
    virtual void vf7e8();
    virtual void vf7f0();
    virtual void vf7f8();
    virtual void vf800();
    virtual void vf808();
    virtual void vf810();
    virtual void vf818();
    virtual void vf820();
    virtual void vf828(bool arg);       // 828

    uint8_t pad08[0x58 - 0x08];
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    void Actor_Kill(Actor* killer, float damage, bool sendEvent, bool ragdollInstant);  // kills the actor
    ActorKillData* Actor_GetBodyPartData();
    bool Actor_IsDeferredKill();
    void Actor_DismemberLimbs(HitData& hit, BGSObjectInstance& weapon, uint32_t arg3, bool arg4, bool arg5, bool arg6);   // applies a hit

    ActorValueOwner m_actorValueOwner;  // 58
    uint8_t pad60[0x110 - 0x60];
    ActorState m_actorState;            // 110
    uint8_t pad118[0x130 - 0x118];
    uint32_t m_lifeFlags;               // 130
};

// stand-in: PlayerCharacter
class PlayerCharacter : public Actor {
};

extern PlayerCharacter* pPlayer;              // the player

// src: string in the executable (console command table: KillActor)
bool Cmd_KillActor_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    Actor* killer = 0;
    int32_t limb = -1;
    int32_t cause = -1;
    Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &killer, &limb, &cause);
    Actor* actor = dynamic_cast<Actor*>(thisObj);
    if (actor && !actor->m_actorState.vf020()) {
        if (actor == pPlayer && actor->vf3f0())
            limb = -1;
        if ((actor->m_lifeFlags & 0x1e0000) == 0xe0000)
            actor->vf828(false);
        actor->Actor_Kill(killer, 0.0f, true, false);
        ActorKillData* data = actor->Actor_GetBodyPartData();
        if (data) {
            EffectSetting* effect = data->BGSBodyPartData_GetBodyPart(0);
            if (effect && (effect->m_flags & 8) && (effect->m_flags & 0x40) && !actor->Actor_IsDeferredKill()) {
                ActorValueInfo* value = effect->m_primaryValue;
                BGSObjectInstance weapon;
                weapon.BGSObjectInstance_ctor(0, 0);
                HitData hit;
                hit.HitData_ctor();
                actor->m_actorValueOwner.vf030(2, value, actor->m_actorValueOwner.vf008(value));
                hit.m_flags |= 0x80;
                hit.m_dealtDamage = 0;
                actor->Actor_DismemberLimbs(hit, weapon, 0, false, false, false);
                hit.HitData_dtor();
                TBO_InstanceData* instanceData = weapon.m_instanceData;
                if (instanceData && _InterlockedDecrement(&instanceData->m_refCount) == 0)
                    delete instanceData;
            }
        }
    }
    return true;
}
}   // namespace f4m_1404f2400

// @f4 0x1404f2820
// Script::ResurrectActorFunction   tesscriptfunctions.cpp:2216
namespace f4m_1404f2830 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class NiAVObject;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    virtual void vf000(); virtual void vf008(); virtual void vf010(); virtual void vf018();
    virtual void vf020(); virtual void vf028(); virtual void vf030(); virtual void vf038();
    virtual void vf040(); virtual void vf048(); virtual void vf050(); virtual void vf058();
    virtual void vf060(); virtual void vf068(); virtual void vf070(); virtual void vf078();
    virtual void vf080(); virtual void vf088(); virtual void vf090(); virtual void vf098();
    virtual void vf0A0(); virtual void vf0A8(); virtual void vf0B0(); virtual void vf0B8();
    virtual void vf0C0(); virtual void vf0C8(); virtual void vf0D0(); virtual void vf0D8();
    virtual void vf0E0(); virtual void vf0E8(); virtual void vf0F0(); virtual void vf0F8();
    virtual void vf100(); virtual void vf108(); virtual void vf110(); virtual void vf118();
    virtual void vf120(); virtual void vf128(); virtual void vf130(); virtual void vf138();
    virtual void vf140(); virtual void vf148(); virtual void vf150(); virtual void vf158();
    virtual void vf160(); virtual void vf168(); virtual void vf170(); virtual void vf178();
    virtual void vf180(); virtual void vf188(); virtual void vf190(); virtual void vf198();
    virtual void vf1A0(); virtual void vf1A8(); virtual void vf1B0(); virtual void vf1B8();
    virtual void vf1C0(); virtual void vf1C8(); virtual void vf1D0(); virtual void vf1D8();
    virtual void vf1E0(); virtual void vf1E8(); virtual void vf1F0(); virtual void vf1F8();
    virtual void vf200(); virtual void vf208(); virtual void vf210(); virtual void vf218();
    virtual void vf220(); virtual void vf228(); virtual void vf230(); virtual void vf238();
    virtual void vf240(); virtual void vf248(); virtual void vf250(); virtual void vf258();
    virtual void vf260(); virtual void vf268(); virtual void vf270(); virtual void vf278();
    virtual void vf280(); virtual void vf288(); virtual void vf290(); virtual void vf298();
    virtual void vf2A0(); virtual void vf2A8(); virtual void vf2B0(); virtual void vf2B8();
    virtual void vf2C0(); virtual void vf2C8(); virtual void vf2D0(); virtual void vf2D8();
    virtual void vf2E0(); virtual void vf2E8(); virtual void vf2F0(); virtual void vf2F8();
    virtual void vf300(); virtual void vf308(); virtual void vf310(); virtual void vf318();
    virtual void vf320(); virtual void vf328(); virtual void vf330(); virtual void vf338();
    virtual void vf340(); virtual void vf348(); virtual void vf350(); virtual void vf358();
    virtual void vf360(); virtual void vf368(); virtual void vf370(); virtual void vf378();
    virtual void vf380(); virtual void vf388(); virtual void vf390(); virtual void vf398();
    virtual void vf3A0(); virtual void vf3A8(); virtual void vf3B0(); virtual void vf3B8();
    virtual void vf3C0(); virtual void vf3C8(); virtual void vf3D0(); virtual void vf3D8();
    virtual void vf3E0(); virtual void vf3E8(); virtual void vf3F0(); virtual void vf3F8();
    virtual void vf400(); virtual void vf408(); virtual void vf410(); virtual void vf418();
    virtual void vf420(); virtual void vf428(); virtual void vf430(); virtual void vf438();
    virtual void vf440(); virtual void vf448(); virtual void vf450(); virtual void vf458();
    virtual void vf460(); virtual void vf468(); virtual void vf470(); virtual void vf478();
    virtual void vf480(); virtual void vf488(); virtual void vf490(); virtual void vf498();
    virtual void vf4A0(); virtual void vf4A8(); virtual void vf4B0(); virtual void vf4B8();
    virtual void vf4C0(); virtual void vf4C8(); virtual void vf4D0(); virtual void vf4D8();
    virtual void vf4E0(); virtual void vf4E8(); virtual void vf4F0(); virtual void vf4F8();
    virtual void vf500(); virtual void vf508(); virtual void vf510(); virtual void vf518();
    virtual void vf520(); virtual void vf528(); virtual void vf530(); virtual void vf538();
    virtual void vf540(); virtual void vf548(); virtual void vf550(); virtual void vf558();
    virtual void vf560(); virtual void vf568(); virtual void vf570(); virtual void vf578();
    virtual void vf580(); virtual void vf588(); virtual void vf590(); virtual void vf598();
    virtual void vf5A0(); virtual void vf5A8(); virtual void vf5B0(); virtual void vf5B8();
    virtual void vf5C0(); virtual void vf5C8(); virtual void vf5D0(); virtual void vf5D8();
    virtual void vf5E0(); virtual void vf5E8(); virtual void vf5F0(); virtual void vf5F8();
    virtual void vf600(); virtual void vf608(); virtual void vf610(); virtual void vf618();
    virtual void vf620(); virtual void vf628(); virtual void vf630(); virtual void vf638();
    virtual void vf640(); virtual void vf648(); virtual void vf650(); virtual void vf658();
    virtual void Resurrect(bool resetInventory, bool attach3D);

    NiAVObject* TESObjectREFR_Get3D();        // the reference's loaded 3D
};

// stand-in: Actor
class Actor : public TESObjectREFR {
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: ResurrectActor)
bool Cmd_ResurrectActor_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    Actor* actor = dynamic_cast<Actor*>(thisObj);
    int32_t animate = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &animate))
        return false;
    if (actor) {
        const bool has3D = actor->TESObjectREFR_Get3D() != 0;
        actor->Resurrect(true, has3D);
    }
    return true;
}
}   // namespace f4m_1404f2830

// @f4 0x1404f2900
// Script::ResetReferenceFunction   tesscriptfunctions.cpp:20784
namespace f4m_1404f2910 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;
class TESObjectCELL;
class TESWorldSpace;
class Actor;

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);  // parses the command's parameters

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void vf008();
    virtual void vf010();
    virtual void vf018();
    virtual void vf020();
    virtual void vf028();
    virtual void vf030();
    virtual void vf038();
    virtual void vf040();
    virtual void vf048();
    virtual void vf050();
    virtual void vf058();
    virtual void vf060();
    virtual void vf068();
    virtual void vf070();
    virtual void vf078();
    virtual void vf080();
    virtual void vf088();
    virtual void vf090();
    virtual void vf098();
    virtual void vf0a0();
    virtual void vf0a8();
    virtual void vf0b0();
    virtual void vf0b8();
    virtual void vf0c0();
    virtual void vf0c8();
    virtual void vf0d0();
    virtual void vf0d8();
    virtual void vf0e0();
    virtual void vf0e8();
    virtual void vf0f0();
    virtual void vf0f8();
    virtual void vf100();
    virtual void vf108();
    virtual void vf110();
    virtual void vf118();
    virtual void vf120();
    virtual void vf128();
    virtual void vf130();
    virtual void vf138();
    virtual void vf140();
    virtual void vf148();
    virtual void vf150();
    virtual void vf158();
    virtual void vf160();
    virtual void vf168();
    virtual void vf170();
    virtual void vf178();
    virtual void vf180();
    virtual void vf188();
    virtual void vf190();
    virtual void vf198();
    virtual void vf1a0();
    virtual void vf1a8();
    virtual void vf1b0();
    virtual void vf1b8();
    virtual void vf1c0();
    virtual void vf1c8();
    virtual void vf1d0();
    virtual void vf1d8();
    virtual void vf1e0();
    virtual void vf1e8();
    virtual void vf1f0();
    virtual void vf1f8();
    virtual void vf200();
    virtual void vf208();
    virtual void vf210();
    virtual void vf218();
    virtual void vf220();
    virtual void vf228();
    virtual void vf230();
    virtual void vf238();
    virtual void vf240();
    virtual void vf248();
    virtual void vf250();
    virtual void vf258();
    virtual void vf260();
    virtual void vf268();
    virtual void vf270();
    virtual void vf278();
    virtual void vf280();
    virtual void vf288();
    virtual void vf290();
    virtual void vf298();
    virtual void vf2a0();
    virtual void vf2a8();
    virtual void vf2b0();
    virtual void vf2b8();
    virtual void vf2c0();
    virtual void vf2c8();
    virtual void vf2d0();
    virtual void vf2d8();
    virtual void vf2e0();
    virtual void vf2e8();
    virtual void vf2f0();
    virtual void vf2f8();
    virtual void vf300();
    virtual void vf308();
    virtual void vf310();
    virtual void vf318();
    virtual void vf320();
    virtual void vf328();
    virtual void vf330();
    virtual void vf338();
    virtual void vf340();
    virtual void vf348();
    virtual void vf350();
    virtual void vf358();
    virtual void vf360();
    virtual void vf368();
    virtual void vf370();
    virtual void vf378();
    virtual void vf380();
    virtual void vf388();
    virtual void vf390();
    virtual void vf398();
    virtual void vf3a0();
    virtual void vf3a8();
    virtual void vf3b0();
    virtual void vf3b8();
    virtual void vf3c0();
    virtual void vf3c8();
    virtual void vf3d0();
    virtual void vf3d8();
    virtual void vf3e0();
    virtual void vf3e8();
    virtual void vf3f0();
    virtual void vf3f8();
    virtual void vf400();
    virtual void vf408();
    virtual void vf410();
    virtual void vf418();
    virtual void vf420();
    virtual void vf428();
    virtual void vf430();
    virtual void vf438();
    virtual void vf440(bool arg1, bool arg2);   // 440
    virtual void vf448();
    virtual void vf450();
    virtual void vf458();
    virtual void* vf460();              // 460: the loaded 3D data
    virtual void vf468();
    virtual void vf470();
    virtual void vf478();
    virtual void vf480();
    virtual void vf488();
    virtual void vf490();
    virtual void vf498();
    virtual void vf4a0();
    virtual void vf4a8();
    virtual void vf4b0();
    virtual void vf4b8();
    virtual void vf4c0();
    virtual void vf4c8();
    virtual void vf4d0();
    virtual void vf4d8();
    virtual void vf4e0();
    virtual void vf4e8();
    virtual void vf4f0();
    virtual void vf4f8();
    virtual void vf500();
    virtual void vf508();
    virtual void vf510();
    virtual void vf518();
    virtual void vf520();
    virtual void vf528();
    virtual void vf530();
    virtual void vf538();
    virtual void vf540();
    virtual void vf548();
    virtual void vf550();
    virtual void vf558();
    virtual void vf560();
    virtual void vf568();
    virtual void vf570();
    virtual void vf578();
    virtual void vf580();
    virtual void vf588(bool arg);       // 588
    virtual void vf590();
    virtual void vf598();
    virtual void vf5a0();
    virtual void vf5a8();
    virtual void vf5b0();
    virtual void vf5b8();
    virtual void vf5c0();
    virtual void vf5c8();
    virtual void vf5d0();
    virtual void vf5d8();
    virtual void vf5e0();
    virtual void vf5e8();
    virtual void vf5f0();
    virtual void vf5f8();
    virtual bool vf600(bool arg);       // 600
    virtual void vf608();
    virtual void vf610();
    virtual void vf618();
    virtual void vf620();
    virtual void vf628();
    virtual void vf630();
    virtual void vf638();
    virtual void vf640();
    virtual void vf648();
    virtual void vf650(const NiPoint3* position, bool arg2);   // 650: moves an actor
    virtual void vf658();
    virtual void vf660(bool arg1, bool arg2);   // 660
    virtual void vf668();
    virtual void vf670();
    virtual void vf678();
    virtual void vf680();
    virtual void vf688();
    virtual void vf690();
    virtual void vf698();
    virtual void vf6a0();
    virtual void vf6a8();
    virtual void vf6b0();
    virtual void vf6b8();
    virtual void vf6c0();
    virtual void vf6c8();
    virtual void vf6d0();
    virtual void vf6d8();
    virtual void vf6e0();
    virtual void vf6e8();
    virtual void vf6f0();
    virtual void vf6f8();
    virtual void vf700();
    virtual void vf708();
    virtual void vf710();
    virtual void vf718();
    virtual void vf720();
    virtual void vf728();
    virtual void vf730();
    virtual void vf738();
    virtual void vf740();
    virtual void vf748();
    virtual void vf750();
    virtual void vf758();
    virtual void vf760();
    virtual void vf768();
    virtual void vf770();
    virtual void vf778();
    virtual void vf780();
    virtual void vf788();
    virtual void vf790();
    virtual void vf798();
    virtual void vf7a0();
    virtual void vf7a8();
    virtual void vf7b0();
    virtual void vf7b8();
    virtual void vf7c0();
    virtual void vf7c8();
    virtual void vf7d0();
    virtual void vf7d8();
    virtual void vf7e0();
    virtual void vf7e8();
    virtual void vf7f0();
    virtual void vf7f8();
    virtual void vf800();
    virtual void vf808();
    virtual void vf810();
    virtual void vf818();
    virtual void vf820();
    virtual void vf828(uint32_t state);     // 828

    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }
    TESWorldSpace* TESObjectREFR_GetWorldSpace();     // the reference's worldspace
    void TESObjectREFR_MoveRefToNewSpace(TESObjectCELL* cell, TESWorldSpace* worldSpace);    // sets the reference's cell
    void TESObjectREFR_SetLocationOnReference(const NiPoint3* position);  // moves the reference
    void TESObjectREFR_MoveToEditorLocation(void* arg1, void* arg2);    // moves the reference to its editor location

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
    uint8_t pad1b[0xb8 - 0x1b];
    TESObjectCELL* m_parentCell;        // b8
    uint8_t padc0[0xd0 - 0xc0];
    NiPoint3 m_position;                // d0
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    void Actor_FadeOut();
    void Actor_SetCurrentTarget(TESObjectREFR* target);
    void Actor_RecalcLeveledActor(int32_t arg);

    uint8_t pade0[0x300 - 0xe0];
    void* m_currentProcess;             // 300
};

// stand-in: TES (the loaded world)
class TES {
public:
    bool TES_IsCellLoaded(TESObjectCELL* cell, bool arg2);    // whether a cell is attached
    uint32_t TES_GetCellPriority(TESObjectCELL* cell, bool arg2);
};

// stand-in: the manager at DAT_1458cee90
class CellLoadManager {
public:
    void ModelLoader_QueueReference(TESObjectREFR* ref, uint32_t arg2, uint32_t arg3);
};

extern TES* tes_f;                          // the loaded world
extern CellLoadManager* DAT_1458cee90;

// src: string in the executable (console command table: ResetReference)
bool Cmd_ResetReference_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESObjectREFR* target = 0;
    if (thisObj) {
        if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &target))
            return false;
        Actor* actor = thisObj->AsActor();
        if (actor) {
            if (target && actor->vf600(false) && actor->m_currentProcess) {
                if (actor->vf460()) {
                    actor->vf828(5);
                    actor->Actor_FadeOut();
                    actor->Actor_SetCurrentTarget(target);
                    return true;
                }
                actor->vf650(&target->m_position, true);
                TESObjectCELL* cell = target->m_parentCell;
                actor->TESObjectREFR_MoveRefToNewSpace(cell, target->TESObjectREFR_GetWorldSpace());
                actor->vf660(true, true);
                return true;
            }
            actor->Actor_RecalcLeveledActor(-1);
            if (actor->vf460())
                actor->vf440(false, true);
            actor->vf660(false, false);
        }
        thisObj->vf588(false);
        if (target)
            thisObj->TESObjectREFR_SetLocationOnReference(&target->m_position);
        else
            thisObj->TESObjectREFR_MoveToEditorLocation(0, 0);
        TESObjectCELL* cell = thisObj->m_parentCell;
        if (cell) {
            if (thisObj->vf460() && !tes_f->TES_IsCellLoaded(cell, false)) {
                thisObj->vf440(false, true);
                return true;
            }
            if (!thisObj->vf460() && tes_f->TES_IsCellLoaded(cell, false)) {
                CellLoadManager* manager = DAT_1458cee90;
                manager->ModelLoader_QueueReference(thisObj, tes_f->TES_GetCellPriority(cell, false), 0);
            }
        }
    }
    return true;
}
}   // namespace f4m_1404f2910

// @f4 0x1404f2b80
// Script::ForceActorValueFunction   tesscriptfunctions.cpp:2057
namespace f4m_1404f2b90 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: ActorValueInfo (TESForm virtuals up to the editor id; only the fields used here)
class ActorValueInfo {
public:
    virtual ~ActorValueInfo();
    virtual void vf08(); virtual void vf10(); virtual void vf18(); virtual void vf20();
    virtual void vf28(); virtual void vf30(); virtual void vf38(); virtual void vf40();
    virtual void vf48(); virtual void vf50(); virtual void vf58(); virtual void vf60();
    virtual void vf68(); virtual void vf70(); virtual void vf78(); virtual void vf80();
    virtual void vf88(); virtual void vf90(); virtual void vf98(); virtual void vfA0();
    virtual void vfA8(); virtual void vfB0(); virtual void vfB8(); virtual void vfC0();
    virtual void vfC8(); virtual void vfD0(); virtual void vfD8(); virtual void vfE0();
    virtual void vfE8(); virtual void vfF0(); virtual void vfF8(); virtual void vf100();
    virtual void vf108(); virtual void vf110(); virtual void vf118(); virtual void vf120();
    virtual void vf128(); virtual void vf130(); virtual void vf138(); virtual void vf140();
    virtual void vf148(); virtual void vf150(); virtual void vf158(); virtual void vf160();
    virtual void vf168(); virtual void vf170(); virtual void vf178(); virtual void vf180();
    virtual void vf188(); virtual void vf190(); virtual void vf198(); virtual void vf1A0();
    virtual void vf1A8(); virtual void vf1B0(); virtual void vf1B8(); virtual void vf1C0();
    virtual void vf1C8();
    virtual const char* GetFormEditorID();          // 1d0

    bool IsEnumeration() const { return (m_avFlags >> 2) & 1; }
    bool IsScriptLocked() const { return (m_avFlags >> 3) & 1; }

    uint8_t pad08[0x16c - 0x08];
    uint32_t m_avFlags;                 // 16c (bit 2: takes one of a fixed set of whole values, bit 3: not for scripts)
    uint8_t pad170[0x178 - 0x170];
    uint32_t m_numEnumValues;           // 178
};

// stand-in: ActorValueOwner
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& info);            // 08
    virtual float GetPermanentActorValue(const ActorValueInfo& info);   // 10
    virtual float GetBaseActorValue(const ActorValueInfo& info);        // 18
    virtual void vf20(); virtual void vf28();
    virtual void ModActorValue(uint32_t modifier, const ActorValueInfo& info, float delta);   // 30
    virtual void vf38();
    virtual void RestoreActorValue(const ActorValueInfo& info, float amount);   // 40
    virtual void SetActorValue(const ActorValueInfo& info, float value);   // 48
};

// stand-in: TESObjectREFR (only its actor value owner is used here)
class TESObjectREFR {
public:
    uint8_t pad00[0x58];
    ActorValueOwner m_actorValueOwner;  // 58
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: ForceValue)
bool Cmd_ForceValue_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    ActorValueInfo* info = 0;
    float value = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &info, &value))
        return false;

    if (thisObj && info) {
        if (!info->IsScriptLocked()) {
            float current = thisObj->m_actorValueOwner.GetActorValue(*info);
            thisObj->m_actorValueOwner.ModActorValue(0, *info, value - current);
        } else if (Script_m_bSystemOutput) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->ConsoleLog_PrintLine("Actor Value '%s' cannot be modified in scripts or the console.", info->GetFormEditorID());
        }
    }
    return true;
}
}   // namespace f4m_1404f2b90

// @f4 0x1404f2de0
// Script::WornCoversBipedSlotFunction   tesscriptfunctions.cpp:17106
namespace f4m_1404f2df0 {
struct ConditionParameters;
struct ObjectReference;
struct ConditionSource;
struct ConditionState;
struct Form;

struct ConditionContext
{
    ObjectReference* subject;
    void* parameters[11];
    uint32_t flags;
    bool swapSubjectAndTarget;
};

ConditionContext* ConditionCheckParams_ctor(ConditionContext* context, ObjectReference* subject);
bool Script_ParseParameters(const ConditionParameters* parameters, const uint8_t* script,
    uint32_t* cursor, ObjectReference* subject, ConditionSource* source,
    ConditionState* state, ObjectReference** references, uint32_t* selector);
bool Script_WornCoversBipedSlotConditionFunction(ConditionContext* context, const void* selector,
    const void* conditionData, float* result);

bool Script_WornCoversBipedSlotFunction(const ConditionParameters* parameters, const uint8_t* script,
    ObjectReference* subject, ConditionSource* source, ConditionState* state,
    ObjectReference** references, float* result, uint32_t* cursor)
{
    uint32_t selector = 0;
    if (!Script_ParseParameters(parameters, script, cursor, subject, source, state, references, &selector))
        return false;

    ConditionContext context;
    ConditionCheckParams_ctor(&context, subject);
    const void* parsedSelector = reinterpret_cast<const void*>(static_cast<uintptr_t>(selector));
    return Script_WornCoversBipedSlotConditionFunction(&context, parsedSelector, 0, result);
}
}   // namespace f4m_1404f2df0

// @f4 0x1404f2eb0
// Script::SetEssentialFunction   tesscriptfunctions.cpp:10117
namespace f4m_1404f2ec0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: TESActorBaseData (the ACBS flags of an actor base)
class TESActorBaseData {
public:
    void TESActorBaseData_SetFlagBit(uint32_t flag, bool set, bool markChanged);  // sets or clears a base flag
};

// stand-in: TESNPC (only the actor base data is used here)
class TESNPC {
public:
    uint8_t pad00[0x68];
    TESActorBaseData m_actorData;       // 68
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetEssential)
bool Cmd_SetEssential_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    result = 0;
    TESNPC* npc = 0;
    int32_t essential = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &npc,
            &essential))
        return false;
    if (npc) {
        const bool isEssential = essential > 0;
        TESActorBaseData* data = &npc->m_actorData;
        if (isEssential)
            data->TESActorBaseData_SetFlagBit(0x800, false, true);
        data->TESActorBaseData_SetFlagBit(2, isEssential, true);
    }
    return true;
}
}   // namespace f4m_1404f2ec0

// @f4 0x1404f2f80
// Script::RotateFunction   tesscriptfunctions.cpp:2866
namespace f4m_1404f2f90 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: NiPoint4
struct __declspec(align(16)) NiPoint4 {
    void Set(float x_, float y_, float z_, float w_) { x = x_; y = y_; z = z_; w = w_; }
    NiPoint4& operator=(const NiPoint4& p) { Set(p.x, p.y, p.z, p.w); return *this; }

    float x, y, z, w;
};

// stand-in: NiMatrix3
struct NiMatrix3 {
    NiPoint4 entry[3];
};

// stand-in: NiAVObject (only the local rotation is used here)
class NiAVObject {
public:
    uint8_t pad00[0x30];
    NiMatrix3 m_localRotate;            // 30
};

// stand-in: TESObjectREFR (virtuals up to the 3D getter)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void vf008(); virtual void vf010(); virtual void vf018(); virtual void vf020();
    virtual void vf028(); virtual void vf030(); virtual void vf038(); virtual void vf040();
    virtual void vf048(); virtual void vf050(); virtual void vf058(); virtual void vf060();
    virtual void vf068(); virtual void vf070(); virtual void vf078(); virtual void vf080();
    virtual void vf088(); virtual void vf090(); virtual void vf098(); virtual void vf0A0();
    virtual void vf0A8(); virtual void vf0B0(); virtual void vf0B8(); virtual void vf0C0();
    virtual void vf0C8(); virtual void vf0D0(); virtual void vf0D8(); virtual void vf0E0();
    virtual void vf0E8(); virtual void vf0F0(); virtual void vf0F8(); virtual void vf100();
    virtual void vf108(); virtual void vf110(); virtual void vf118(); virtual void vf120();
    virtual void vf128(); virtual void vf130(); virtual void vf138(); virtual void vf140();
    virtual void vf148(); virtual void vf150(); virtual void vf158(); virtual void vf160();
    virtual void vf168(); virtual void vf170(); virtual void vf178(); virtual void vf180();
    virtual void vf188(); virtual void vf190(); virtual void vf198(); virtual void vf1A0();
    virtual void vf1A8(); virtual void vf1B0(); virtual void vf1B8(); virtual void vf1C0();
    virtual void vf1C8(); virtual void vf1D0(); virtual void vf1D8(); virtual void vf1E0();
    virtual void vf1E8(); virtual void vf1F0(); virtual void vf1F8(); virtual void vf200();
    virtual void vf208(); virtual void vf210(); virtual void vf218(); virtual void vf220();
    virtual void vf228(); virtual void vf230(); virtual void vf238(); virtual void vf240();
    virtual void vf248(); virtual void vf250(); virtual void vf258(); virtual void vf260();
    virtual void vf268(); virtual void vf270(); virtual void vf278(); virtual void vf280();
    virtual void vf288(); virtual void vf290(); virtual void vf298(); virtual void vf2A0();
    virtual void vf2A8(); virtual void vf2B0(); virtual void vf2B8(); virtual void vf2C0();
    virtual void vf2C8(); virtual void vf2D0(); virtual void vf2D8(); virtual void vf2E0();
    virtual void vf2E8(); virtual void vf2F0(); virtual void vf2F8(); virtual void vf300();
    virtual void vf308(); virtual void vf310(); virtual void vf318(); virtual void vf320();
    virtual void vf328(); virtual void vf330(); virtual void vf338(); virtual void vf340();
    virtual void vf348(); virtual void vf350(); virtual void vf358(); virtual void vf360();
    virtual void vf368(); virtual void vf370(); virtual void vf378(); virtual void vf380();
    virtual void vf388(); virtual void vf390(); virtual void vf398(); virtual void vf3A0();
    virtual void vf3A8(); virtual void vf3B0(); virtual void vf3B8(); virtual void vf3C0();
    virtual void vf3C8(); virtual void vf3D0(); virtual void vf3D8(); virtual void vf3E0();
    virtual void vf3E8(); virtual void vf3F0(); virtual void vf3F8(); virtual void vf400();
    virtual void vf408(); virtual void vf410(); virtual void vf418(); virtual void vf420();
    virtual void vf428(); virtual void vf430(); virtual void vf438(); virtual void vf440();
    virtual void vf448(); virtual void vf450(); virtual void vf458();
    virtual NiAVObject* GetCurrent3D(); // 460

    void TESObjectREFR_SetAngleOnReferenceX(float angle);    // sets the X angle
    void TESObjectREFR_SetAngleOnReferenceY(float angle);    // sets the Y angle
    void TESObjectREFR_SetAngleOnReferenceZ(float angle);    // sets the Z angle
    NiMatrix3 TESObjectREFR_GetOrientation();          // the rotation matrix of the angles

    uint8_t pad08[0xc0 - 0x08];
    NiPoint3 m_angle;                   // c0
};

extern float DEG_TO_RAD;             // radians per degree
extern float DAT_145b5b6d0;             // the seconds the last frame took
extern float DEG_360_f;             // 2 pi

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: Rotate)
bool Cmd_Rotate_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    char axis;
    int32_t degreesPerSecond = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &axis, &degreesPerSecond))
        return false;
    if (thisObj) {
        NiAVObject* obj = thisObj->GetCurrent3D();
        if (obj) {
            float angle = 0.0f;
            switch (axis) {
            case 'X': angle = thisObj->m_angle.x; break;
            case 'Y': angle = thisObj->m_angle.y; break;
            case 'Z': angle = thisObj->m_angle.z; break;
            }
            angle += degreesPerSecond * DEG_TO_RAD * DAT_145b5b6d0;
            while (angle >= DEG_360_f)
                angle -= DEG_360_f;
            while (!(angle >= 0.0f))
                angle += DEG_360_f;
            switch (axis) {
            case 'X': thisObj->TESObjectREFR_SetAngleOnReferenceX(angle); break;
            case 'Y': thisObj->TESObjectREFR_SetAngleOnReferenceY(angle); break;
            case 'Z': thisObj->TESObjectREFR_SetAngleOnReferenceZ(angle); break;
            }
            obj->m_localRotate = thisObj->TESObjectREFR_GetOrientation();
        }
    }
    return true;
}
}   // namespace f4m_1404f2f90

// @f4 0x1404f3150
// Script::GetPosFunction   tesscriptfunctions.cpp:2945
namespace f4m_1404f3160 {
struct ConditionCheckParams {
    unsigned char data[0x68];
};

bool Script_ParseParameters(void* a, void* b, void* h, void* c, void* d, void* e, void* f, char* out);
unsigned char* InitializeFieldsFromArgumentAt0And8And10And18And20And28And30And64And38And40And48And50And58And60(unsigned char* fields, unsigned long long arg);
bool Cmd_GetPos_Eval(ConditionCheckParams& params, int axis, void* unused, float& result);

bool Script_GetPosFunction(void* p1, void* p2, void* p3, void* p4, void* p5, void* p6, float* p7, void* p8)
{
    char axis;
    if (!Script_ParseParameters(p1, p2, p8, p3, p4, p5, p6, &axis))
        return false;
    ConditionCheckParams params;
    InitializeFieldsFromArgumentAt0And8And10And18And20And28And30And64And38And40And48And50And58And60(params.data, (unsigned long long)p3);
    int64_t a = axis;
    return Cmd_GetPos_Eval(params, (int)a, 0, *p7);
}
}   // namespace f4m_1404f3160

// @f4 0x1404f31e0
// Script::SetPosFunction   tesscriptfunctions.cpp:2969
namespace f4m_1404f31f0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: the task queue the main thread runs
class TaskQueueInterface {
public:
    void TaskQueueInterface_QueueScriptFunctionCall(uint32_t type, ...);     // queues a task
};

extern TaskQueueInterface* TaskQueueInterface_pInstance;   // the task queue singleton

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetPos)
bool Cmd_SetPos_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    char axis;
    float value = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &axis, &value))
        return false;
    TaskQueueInterface_pInstance->TaskQueueInterface_QueueScriptFunctionCall(0x1007, thisObj, (int32_t)axis, value);
    return true;
}
}   // namespace f4m_1404f31f0

// @f4 0x1404f3280
// Script::ModPosFunction   tesscriptfunctions.cpp:3002
namespace f4m_1404f3290 {
struct ScriptParameters;
struct Script;
struct ScriptLocals;
struct ReferenceCommandQueue;

struct Position
{
    float x;
    float y;
    float z;
};

struct ObjectReference
{
    const Position& GetPosition() const
    {
        return *reinterpret_cast<const Position*>(reinterpret_cast<const uint8_t*>(this) + 0xd0);
    }
};

extern ReferenceCommandQueue* TaskQueueInterface_pInstance;

bool Script_ParseParameters(const ScriptParameters* parameters, const uint8_t* bytecode,
    uint32_t* offset, ObjectReference* subject, ObjectReference* container, Script* script,
    ScriptLocals* locals, ...);
void TaskQueueInterface_QueueScriptFunctionCall(ReferenceCommandQueue* queue, uint32_t command, ObjectReference* subject, ...);

bool Script_ModPosFunction(const ScriptParameters* parameters, const uint8_t* bytecode,
    ObjectReference* subject, ObjectReference* container, Script* script,
    ScriptLocals* locals, float* result, uint32_t* offset)
{
    char axis;
    float displacement = 0.0f;
    const bool parsed = Script_ParseParameters(parameters, bytecode, offset, subject, container,
        script, locals, &axis, &displacement);
    if (!parsed)
        return parsed;

    if (subject)
    {
        switch (axis)
        {
        case 'X':
            displacement += subject->GetPosition().x;
            break;
        case 'Y':
            displacement += subject->GetPosition().y;
            break;
        case 'Z':
            displacement += subject->GetPosition().z;
            break;
        }
    }
    const uint32_t setPosition = 0x1007;
    TaskQueueInterface_QueueScriptFunctionCall(TaskQueueInterface_pInstance, setPosition, subject, axis, displacement);
    return true;
}
}   // namespace f4m_1404f3290

// @f4 0x1404f3370
// Script::GetStartingPosFunction   tesscriptfunctions.cpp:3088
namespace f4m_1404f3380 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;

// stand-in: what a condition function is evaluated on
struct ConditionCheckParams {
    void ConditionCheckParams_ctor(TESObjectREFR* subject);     // the constructor: subject reference, no target
    void ConditionCheckParams_ctor_2();                           // the constructor: no subject or target

    uint8_t data[0x70];
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool Script_GetStartingPosConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);   // the condition (GetStartingPos)

// src: string in the executable (console command table: GetStartingPos)
bool Cmd_GetStartingPos_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    char axis;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &axis))
        return false;
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(thisObj);
    return Script_GetStartingPosConditionFunction(params, (void*)(intptr_t)axis, 0, result);
}
}   // namespace f4m_1404f3380

// @f4 0x1404f3400
// Script::GetAngleFunction   tesscriptfunctions.cpp:3112
namespace f4m_1404f3410 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;

// stand-in: what a condition function is evaluated on
struct ConditionCheckParams {
    void ConditionCheckParams_ctor(TESObjectREFR* subject);     // the constructor: subject reference, no target
    void ConditionCheckParams_ctor_2();                           // the constructor: no subject or target

    uint8_t data[0x70];
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool Script_GetAngleConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);   // the condition (GetAngle)

// src: string in the executable (console command table: GetAngle)
bool Cmd_GetAngle_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    char axis;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &axis))
        return false;
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(thisObj);
    return Script_GetAngleConditionFunction(params, (void*)(intptr_t)axis, 0, result);
}
}   // namespace f4m_1404f3410

// @f4 0x1404f3490
// Script::GetRelativeAngleFunction   tesscriptfunctions.cpp:3140
namespace f4m_1404f34a0 {
// Reads a script command's arguments into the variables whose addresses follow.
bool Script_ParseParameters(void* paramInfo, void* scriptData, uint32_t* opcodeOffset, void* thisObject, void* containingObject,
                   void* script, void* locals, ...);

// The helper object a command builds on the target reference to do its work.
struct CommandHelper {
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
    uint64_t unk68;
};

void ConditionCheckParams_ctor(CommandHelper* helper, void* thisObject);
bool Script_GetRelativeAngleConditionFunction(CommandHelper* helper, void* form, int64_t option, double* result);

// Script command: reads a form and a one-character option, then runs the helper on the target reference with them.
// Returns true when the arguments could not be read.
bool Script_GetRelativeAngleFunction(void* paramInfo, void* scriptData, void* thisObject, void* containingObject, void* script,
                   void* locals, double* result, uint32_t* opcodeOffset)
{
    void* form = 0;
    char option;
    if (Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObject, containingObject, script, locals, &form,
                      &option)) {
        CommandHelper helper;
        ConditionCheckParams_ctor(&helper, thisObject);
        return Script_GetRelativeAngleConditionFunction(&helper, form, option, result);
    }
    return true;
}
}   // namespace f4m_1404f34a0

// @f4 0x1404f3530
// Script::GetStartingAngleFunction   tesscriptfunctions.cpp:3162
namespace f4m_1404f3540 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;

// Reference state captured for an angle query.
struct AngleQuery {
    TESObjectREFR* reference;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
                   TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* script, ScriptLocals* locals, ...);
AngleQuery* ConditionCheckParams_ctor(AngleQuery* query, TESObjectREFR* reference);
bool Script_GetStartingAngleConditionFunction(AngleQuery* query, int64_t axis, void* unused, float* result);

// Reads an axis letter and returns the reference's starting angle around that axis.
// src: STRING "GetStartingAngle" (the command's name in its script function entry)
bool Cmd_GetStartingAngle_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
                                  TESObjectREFR* containingObj, Script* script, ScriptLocals* locals, float& result,
                                  uint32_t& opcodeOffset)
{
    char axis;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, script, locals, &axis))
        return false;
    AngleQuery query;
    ConditionCheckParams_ctor(&query, thisObj);
    return Script_GetStartingAngleConditionFunction(&query, axis, 0, &result);
}
}   // namespace f4m_1404f3540

// @f4 0x1404f35c0
// Script::SetAngleFunction   tesscriptfunctions.cpp:3186
namespace f4m_1404f35d0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: the task queue the main thread runs
class TaskQueueInterface {
public:
    void TaskQueueInterface_QueueScriptFunctionCall(uint32_t type, ...);     // queues a task
};

extern TaskQueueInterface* TaskQueueInterface_pInstance;   // the task queue singleton

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetAngle)
bool Cmd_SetAngle_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    char axis;
    float value = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &axis, &value))
        return false;
    TaskQueueInterface_pInstance->TaskQueueInterface_QueueScriptFunctionCall(0x1009, thisObj, (int32_t)axis, value);
    return true;
}
}   // namespace f4m_1404f35d0

// @f4 0x1404f3660
// Script::ModAngleFunction   tesscriptfunctions.cpp:3256
namespace f4m_1404f3670 {
// Script command: parses the axis argument and, for a reference, reports the reference's rotation about that axis
// in degrees.

struct NiPoint3_1404f3670
{
	float x;  // 00
	float y;  // 04
	float z;  // 08
};

class TESObjectREFR
{
public:
	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	NiPoint3_1404f3670 angle;  // C0
};

bool Script_ParseParameters(const void* a_paramInfo, const void* a_scriptData, uint32_t& a_opcodeOffset, TESObjectREFR* a_ref,
	TESObjectREFR* a_container, void* a_script, void* a_locals, ...);
void TaskQueueInterface_QueueScriptFunctionCall(void* a_log, uint32_t a_messageID, TESObjectREFR* a_ref, ...);

extern void* TaskQueueInterface_pInstance;
extern const float RAD_TO_DEG;

bool Script_ModAngleFunction(const void* a_paramInfo, const void* a_scriptData, TESObjectREFR* a_ref, TESObjectREFR* a_container,
	void* a_script, void* a_locals, double& a_result, uint32_t& a_opcodeOffset)
{
	char axis;
	float angle = 0.0f;
	if (!Script_ParseParameters(a_paramInfo, a_scriptData, a_opcodeOffset, a_ref, a_container, a_script, a_locals, &axis,
			&angle))
		return false;
	if (a_ref) {
		switch (axis) {
		case 'X':
			angle += a_ref->angle.x * RAD_TO_DEG;
			break;
		case 'Y':
			angle += a_ref->angle.y * RAD_TO_DEG;
			break;
		case 'Z':
			angle += a_ref->angle.z * RAD_TO_DEG;
			break;
		}
		TaskQueueInterface_QueueScriptFunctionCall(TaskQueueInterface_pInstance, 0x1009, a_ref, axis, angle);
	}
	return true;
}
}   // namespace f4m_1404f3670

// @f4 0x1404f3c20
// Script::SetPosBase   tesscriptfunctions.cpp:3037
namespace f4m_1404f3c30 {
class NiAVObject {
public:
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
    NiPoint3 translate60;
};

struct NiUpdateData {
    float fTime;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
};

class TESObjectREFR {
public:
    virtual void vfunc000();
    virtual void vfunc001();
    virtual void vfunc002();
    virtual void vfunc003();
    virtual void vfunc004();
    virtual void vfunc005();
    virtual void vfunc006();
    virtual void vfunc007();
    virtual void vfunc008();
    virtual void vfunc009();
    virtual void vfunc010();
    virtual void vfunc011();
    virtual void vfunc012();
    virtual void vfunc013();
    virtual void vfunc014();
    virtual void vfunc015();
    virtual void vfunc016();
    virtual void vfunc017();
    virtual void vfunc018();
    virtual void vfunc019();
    virtual void vfunc020();
    virtual void vfunc021();
    virtual void vfunc022();
    virtual void vfunc023();
    virtual void vfunc024();
    virtual void vfunc025();
    virtual void vfunc026();
    virtual void vfunc027();
    virtual void vfunc028();
    virtual void vfunc029();
    virtual void vfunc030();
    virtual void vfunc031();
    virtual void vfunc032();
    virtual void vfunc033();
    virtual void vfunc034();
    virtual void vfunc035();
    virtual void vfunc036();
    virtual void vfunc037();
    virtual void vfunc038();
    virtual void vfunc039();
    virtual void vfunc040();
    virtual void vfunc041();
    virtual void vfunc042();
    virtual void vfunc043();
    virtual void vfunc044();
    virtual void vfunc045();
    virtual void vfunc046();
    virtual void vfunc047();
    virtual void vfunc048();
    virtual void vfunc049();
    virtual void vfunc050();
    virtual void vfunc051();
    virtual void vfunc052();
    virtual void vfunc053();
    virtual void vfunc054();
    virtual void vfunc055();
    virtual void vfunc056();
    virtual void vfunc057();
    virtual void vfunc058();
    virtual void vfunc059();
    virtual void vfunc060();
    virtual void vfunc061();
    virtual void vfunc062();
    virtual void vfunc063();
    virtual void vfunc064();
    virtual void vfunc065();
    virtual void vfunc066();
    virtual void vfunc067();
    virtual void vfunc068();
    virtual void vfunc069();
    virtual void vfunc070();
    virtual void vfunc071();
    virtual void vfunc072();
    virtual void vfunc073();
    virtual void vfunc074();
    virtual void vfunc075();
    virtual void vfunc076();
    virtual void vfunc077();
    virtual void vfunc078();
    virtual void vfunc079();
    virtual void vfunc080();
    virtual void vfunc081();
    virtual void vfunc082();
    virtual void vfunc083();
    virtual void vfunc084();
    virtual void vfunc085();
    virtual void vfunc086();
    virtual void vfunc087();
    virtual void vfunc088();
    virtual void vfunc089();
    virtual void vfunc090();
    virtual void vfunc091();
    virtual void vfunc092();
    virtual void vfunc093();
    virtual void vfunc094();
    virtual void vfunc095();
    virtual void vfunc096();
    virtual void vfunc097();
    virtual void vfunc098();
    virtual void vfunc099();
    virtual void vfunc100();
    virtual void vfunc101();
    virtual void vfunc102();
    virtual void vfunc103();
    virtual void vfunc104();
    virtual void vfunc105();
    virtual void vfunc106();
    virtual void vfunc107();
    virtual void vfunc108();
    virtual void vfunc109();
    virtual void vfunc110();
    virtual void vfunc111();
    virtual void vfunc112();
    virtual void vfunc113();
    virtual void vfunc114();
    virtual void vfunc115();
    virtual void vfunc116();
    virtual void vfunc117();
    virtual void vfunc118();
    virtual void vfunc119();
    virtual void vfunc120();
    virtual void vfunc121();
    virtual void vfunc122();
    virtual void vfunc123();
    virtual void vfunc124();
    virtual void vfunc125();
    virtual void vfunc126();
    virtual void vfunc127();
    virtual void vfunc128();
    virtual void vfunc129();
    virtual void vfunc130();
    virtual void vfunc131();
    virtual void vfunc132();
    virtual void vfunc133();
    virtual void vfunc134();
    virtual void vfunc135();
    virtual void vfunc136();
    virtual void vfunc137();
    virtual void vfunc138();
    virtual void vfunc139();
    virtual NiAVObject* Get3D();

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
    uint64_t unkC8;
    NiPoint3 posD0;
};

struct CharacterContext_1404f3c30 {
    uint32_t unk00;
};

struct CharacterController_1404f3c30 {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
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
    CharacterContext_1404f3c30 context2A0;
};

void TESObjectREFR_SetLocationOnReference(TESObjectREFR* ref, const NiPoint3* pos);
CharacterController_1404f3c30* Actor_GetCharController(Actor* actor);
uint32_t hknpCharacterContext_getState(const CharacterContext_1404f3c30* context);
void bhkCharacterController_SetPosition(CharacterController_1404f3c30* controller, const NiPoint3* pos);
void bhkNPCollisionObject_ResetSim(NiAVObject* node, bool flag);
void NiAVObject_Update(NiAVObject* node, NiUpdateData* data);

void Script_SetPosBase(TESObjectREFR* apRefObject, char acAxis, float afValue)
{
    if (apRefObject) {
        NiPoint3 kPos = apRefObject->posD0;
        switch (acAxis) {
        case 'X':
            kPos.x = afValue;
            break;
        case 'Y':
            kPos.y = afValue;
            break;
        case 'Z':
            kPos.z = afValue;
            break;
        }

        TESObjectREFR_SetLocationOnReference(apRefObject, &kPos);

        Actor* actor = dynamic_cast<Actor*>(apRefObject);
        if (actor) {
            CharacterController_1404f3c30* controller = Actor_GetCharController(actor);
            if (controller) {
                if (hknpCharacterContext_getState(&controller->context2A0) != 4)
                    bhkCharacterController_SetPosition(controller, &kPos);
            }
        }

        NiAVObject* node = apRefObject->Get3D();
        if (node) {
            node->translate60 = kPos;
            bhkNPCollisionObject_ResetSim(node, true);
            NiUpdateData kData;
            kData.fTime = 0.0f;
            kData.unk08 = 0;
            kData.unk10 = 0;
            kData.unk18 = 0;
            NiAVObject_Update(node, &kData);
        }
    }
}
}   // namespace f4m_1404f3c30

// @f4 0x1404f3d60
// Script::SetAngleBase   tesscriptfunctions.cpp:3210
namespace f4m_1404f3d70 {
class NiPoint4 {
public:
    NiPoint4& operator=(const NiPoint4& arPt)
    {
        Set(arPt.x, arPt.y, arPt.z, arPt.w);
        return *this;
    }
    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};

// A rotation matrix: three rows of three floats, each padded to four.
class NiMatrix3 {
public:
    NiPoint4 entry[3];
};

// Parameters of a scene graph update.
struct NiUpdateData {
    NiUpdateData() : fTime(0.0f), pCamera(0), pCuller(0), uiFlags(0) {}

    float fTime;
    void* pCamera;
    void* pCuller;
    uint32_t uiFlags;
};

class NiAVObject {
public:
    void NiAVObject_Update(NiUpdateData& arData);  // Update

    uint8_t objectData[0x30];
    NiMatrix3 localRotate;
};

class bhkNPCollisionObject {
public:
    static void ResetSim(NiAVObject* apObject, bool abRecursive);
};

class TESObjectREFR;

// The reference's virtual function table (only the slot used here is named).
struct TESObjectREFRVTable {
    void* earlierEntries[140];
    NiAVObject* (*Get3D)(const TESObjectREFR* apThis);
};

class TESObjectREFR {
public:
    NiAVObject* Get3D() const { return vtable->Get3D(this); }
    void SetAngleOnReferenceX(float afAngle);
    void SetAngleOnReferenceY(float afAngle);
    void SetAngleOnReferenceZ(float afAngle);
    NiMatrix3& GetOrientation(NiMatrix3& arRot) const;

    TESObjectREFRVTable* vtable;
};

class Script {
public:
    static void SetAngleBase(TESObjectREFR* apRefObject, char acAxis, float afValue);
};

// Degrees to radians.
extern const float DEG_TO_RAD;

// Sets one rotation angle of a reference (given in degrees) and moves its loaded 3D to match.  src: PC_PDB_2019 0x1404f3d70
void Script::SetAngleBase(TESObjectREFR* apRefObject, char acAxis, float afValue)
{
    if (!apRefObject)
        return;
    float fAngle = afValue * DEG_TO_RAD;
    switch (acAxis) {
    case 'X':
        apRefObject->SetAngleOnReferenceX(fAngle);
        break;
    case 'Y':
        apRefObject->SetAngleOnReferenceY(fAngle);
        break;
    case 'Z':
        apRefObject->SetAngleOnReferenceZ(fAngle);
        break;
    }
    NiAVObject* p3D = apRefObject->Get3D();
    if (p3D) {
        NiMatrix3 rot;
        p3D->localRotate = apRefObject->GetOrientation(rot);
        bhkNPCollisionObject::ResetSim(p3D, true);
        NiUpdateData UpdateData;
        p3D->NiAVObject_Update(UpdateData);
    }
}
}   // namespace f4m_1404f3d70

// @f4 0x1404f3eb0
// Script::SetRigidBodyMassBase   tesscriptfunctions.cpp:13432
namespace f4m_1404f3ec0 {
// The effect's vtable; slot 140 is at +0x460.  src: reasoned name
struct EffectVtbl {
    void* m_pad000[0x460 / 8];
    void* (*GetResult)(void* pSelf, float value);   // +0x460
};

// The effect object.  src: reasoned name
struct Effect {
    EffectVtbl* m_pVTable;   // +0x00
};

// The callback sink.  src: traced callee
extern "C" void bhkWorld_DoObjects(void* a1, void* a2, void* a3);

// The callback function.  src: traced function
extern "C" void SetRBMass_f();

// The parameter block passed to the callback.  src: reasoned name
struct Params {
    uint64_t m_uField00;   // +0x00
    uint32_t m_uField08;   // +0x08
    uint8_t m_pad00c[4];
    float m_fField10;      // +0x10
    uint8_t m_pad014[0x24];
    uint8_t m_ucField38;   // +0x38
};

// Applies the effect through the callback.  src: reasoned name
void Script_SetRigidBodyMassBase(Effect* self, float value)
{
    Params params;
    params.m_fField10 = value;
    params.m_uField00 = 0;
    params.m_uField08 = 0xb;
    params.m_ucField38 = 1;

    void* result = self->m_pVTable->GetResult(self, value);
    bhkWorld_DoObjects(result, &params, (void*)SetRBMass_f);
}
}   // namespace f4m_1404f3ec0

// @f4 0x1404f3f90
// Script::PlayGroupFunction   tesscriptfunctions.cpp:3374
namespace f4m_1404f3fa0 {
class NiAVObject;
class NiObjectNET;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class BSFixedString {
public:
  BSFixedString(const char *apString) throw();
  ~BSFixedString() throw();
  const char *QString() const throw();
  const char *pString;
};

class NiControllerSequence {
  struct Methods {
    void *methods[40];
    void (*Deactivate)(NiControllerSequence *, float, bool) throw();
  } *methods;

public:
  bool Activate(char cPriority, bool bStartOver, float fWeight, float fEaseInTime,
                NiControllerSequence *pkTimeSyncSeq, bool bTransition) throw();
  void Deactivate(float fEaseOutTime, bool bTransition) throw() {
    methods->Deactivate(this, fEaseOutTime, bTransition);
  }
  char pad08[8];
  BSFixedString name;
  char pad18[0x54];
  float fOffset;
};

class NiControllerManager {
public:
  static NiControllerManager *GetNiControllerManager(const NiObjectNET *apObject) throw();
  char pad00[0x10];
  unsigned short usFlags;
  char pad12[0x3e];
  NiControllerSequence **ppSequences;
  unsigned short usSequenceCapacity;
  unsigned short usSequenceCount;
};
extern NiControllerSequence *NiControllerManager_GetSequenceByName(NiControllerManager *self,
                                           const BSFixedString &kName) throw();

class TESObjectREFR {
  struct Methods {
    void *slots00[13];
    bool (*AddChange)(TESObjectREFR *, unsigned int) throw();
    void *slots0e[27];
    void (*SetAltered)(TESObjectREFR *, bool) throw();
    void *slots2a[98];
    NiAVObject *(*Get3D)(const TESObjectREFR *) throw();
  } *methods;

public:
  bool AddChange(unsigned int auiChangeFlags) throw() { return methods->AddChange(this, auiChangeFlags); }
  void SetAltered(bool abAltered) throw() { methods->SetAltered(this, abAltered); }
  NiAVObject *Get3D() const throw() { return methods->Get3D(this); }
};

extern const char *animGroupInfo[];

class Script {
public:
  static bool ParseParameters(const SCRIPT_PARAMETER *, const char *, unsigned int &,
                              TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                              ...) throw();
  static bool PlayGroupFunction(const SCRIPT_PARAMETER *apParameters,
                                const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript,
                                ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset);
};

// src: PC_PDB_2019 0x1404f3fa0
bool Script::PlayGroupFunction(const SCRIPT_PARAMETER *apParameters,
                               const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript,
                               ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset) {
  int eAnimGroup;
  int iFlags = 0;
  if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer,
                       apScript, apScriptLocals, &eAnimGroup, &iFlags))
    return false;
  if (apRefObject) {
    apRefObject->AddChange(0x10000000);
    if (eAnimGroup != 0xff) {
      NiAVObject *p3D = apRefObject->Get3D();
      if (p3D) {
        NiControllerManager *pManager = NiControllerManager::GetNiControllerManager(
            reinterpret_cast<NiObjectNET *>(p3D));
        if (pManager) {
          NiControllerSequence *pSequence =
              NiControllerManager_GetSequenceByName(pManager, BSFixedString(animGroupInfo[eAnimGroup]));
          if (pSequence) {
            for (unsigned int i = 0; i < pManager->usSequenceCount; ++i) {
              NiControllerSequence *pOther = pManager->ppSequences[i];
              if (_stricmp(pOther->name.QString(), animGroupInfo[0]))
                pOther->Deactivate(0.0f, false);
            }
            if (iFlags)
              pSequence->Activate(0, true, 1.0f, iFlags * 0.1f, 0, false);
            else
              pSequence->Activate(0, false, 1.0f, 0.0f, 0, false);
            pSequence->fOffset = -FLT_MAX;
            pManager->usFlags |= 8;
          }
        }
      }
    }
    apRefObject->SetAltered(true);
  }
  return true;
}
}   // namespace f4m_1404f3fa0

// @f4 0x1404f4190
// Script::LoopGroupFunction   tesscriptfunctions.cpp:3453
namespace f4m_1404f41a0 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

class TESIdleForm;

// src: string in the executable (console command table: LoopGroup)
bool Cmd_LoopGroup_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESIdleForm* group;
    uint32_t loops = 0;
    uint32_t flags = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &group, &loops, &flags))
        return false;
    return true;
}
}   // namespace f4m_1404f41a0

// @f4 0x1404f4210
// Script::StartCombatFunction   tesscriptfunctions.cpp:3542
namespace f4m_1404f4220 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;
class Actor;

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);  // parses the command's parameters

void* AllocateDefaultAlignedBytes(size_t size);

class CombatController;

// stand-in: the combat package a forced combat start pushes (0x38 bytes)
class CombatPackage {
public:
    CombatPackage* CombatTargetSelectorPreferred_ctor(CombatController* controller, Actor* target, uint32_t arg3);  // the constructor

    uint8_t pad00[0x38];
};

// stand-in: CombatController
class CombatController {
public:
    bool CombatController_IsActoraCombatTarget(Actor* target);  // whether the actor already fights a target
    void CombatController_SetInactive(bool arg);
    void CombatController_SetDefaultTargetSelector(CombatPackage* package);    // starts a combat package
};

class TESPackage;

// stand-in: AIProcess
class AIProcess {
public:
    void AIProcess_SetIsAggressor(bool arg);
    void AIProcess_EnterCombat(Actor* actor, Actor* target, uint32_t arg3);   // sets the combat target
    TESPackage* AIProcess_GetCurrentPackageSpell();        // the running package
};

// stand-in: the handler returned by Actor::vf3e0
class ActorPackageHandler {
public:
    void MagicCaster_CastSpell(TESPackage* package, Actor* actor, uint32_t arg3);
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void vf008();
    virtual void vf010();
    virtual void vf018();
    virtual void vf020();
    virtual void vf028();
    virtual void vf030();
    virtual void vf038();
    virtual void vf040();
    virtual void vf048();
    virtual void vf050();
    virtual void vf058();
    virtual void vf060();
    virtual void vf068();
    virtual void vf070();
    virtual void vf078();
    virtual void vf080();
    virtual void vf088();
    virtual void vf090();
    virtual void vf098();
    virtual void vf0a0();
    virtual void vf0a8();
    virtual void vf0b0();
    virtual void vf0b8();
    virtual void vf0c0();
    virtual void vf0c8();
    virtual void vf0d0();
    virtual void vf0d8();
    virtual void vf0e0();
    virtual void vf0e8();
    virtual void vf0f0();
    virtual void vf0f8();
    virtual void vf100();
    virtual void vf108();
    virtual void vf110();
    virtual void vf118();
    virtual void vf120();
    virtual void vf128();
    virtual void vf130();
    virtual void vf138();
    virtual void vf140();
    virtual void vf148();
    virtual void vf150();
    virtual void vf158();
    virtual void vf160();
    virtual void vf168();
    virtual void vf170();
    virtual void vf178();
    virtual void vf180();
    virtual void vf188();
    virtual void vf190();
    virtual void vf198();
    virtual void vf1a0();
    virtual void vf1a8();
    virtual void vf1b0();
    virtual void vf1b8();
    virtual void vf1c0();
    virtual void vf1c8();
    virtual void vf1d0();
    virtual void vf1d8();
    virtual void vf1e0();
    virtual void vf1e8();
    virtual void vf1f0();
    virtual void vf1f8();
    virtual void vf200();
    virtual void vf208();
    virtual void vf210();
    virtual void vf218();
    virtual void vf220();
    virtual void vf228();
    virtual void vf230();
    virtual void vf238();
    virtual void vf240();
    virtual void vf248();
    virtual void vf250();
    virtual void vf258();
    virtual void vf260();
    virtual void vf268();
    virtual void vf270();
    virtual void vf278();
    virtual void vf280();
    virtual void vf288();
    virtual void vf290();
    virtual void vf298();
    virtual void vf2a0();
    virtual void vf2a8();
    virtual void vf2b0();
    virtual void vf2b8();
    virtual void vf2c0();
    virtual void vf2c8();
    virtual void vf2d0();
    virtual void vf2d8();
    virtual void vf2e0();
    virtual void vf2e8();
    virtual void vf2f0();
    virtual void vf2f8();
    virtual void vf300();
    virtual void vf308();
    virtual void vf310();
    virtual void vf318();
    virtual void vf320();
    virtual void vf328();
    virtual void vf330();
    virtual void vf338();
    virtual void vf340();
    virtual void vf348();
    virtual void vf350();
    virtual void vf358();
    virtual void vf360();
    virtual void vf368();
    virtual void vf370();
    virtual void vf378();
    virtual void vf380();
    virtual void vf388();
    virtual void vf390();
    virtual void vf398();
    virtual void vf3a0();
    virtual void vf3a8();
    virtual void vf3b0();
    virtual void vf3b8();
    virtual void vf3c0();
    virtual void vf3c8();
    virtual void vf3d0();
    virtual void vf3d8();
    virtual ActorPackageHandler* vf3e0(uint32_t type);  // 3e0
    virtual void vf3e8();
    virtual void vf3f0();
    virtual void vf3f8();
    virtual void vf400();
    virtual void vf408();
    virtual void vf410();
    virtual void vf418();
    virtual void vf420();
    virtual void vf428();
    virtual void vf430();
    virtual void vf438();
    virtual void vf440();
    virtual void vf448();
    virtual void vf450();
    virtual void vf458();
    virtual void vf460();
    virtual void vf468();
    virtual void vf470();
    virtual void vf478();
    virtual void vf480();
    virtual void vf488();
    virtual void vf490();
    virtual void vf498();
    virtual void vf4a0();
    virtual void vf4a8();
    virtual void vf4b0();
    virtual void vf4b8();
    virtual void vf4c0();
    virtual void vf4c8();
    virtual void vf4d0();
    virtual void vf4d8();
    virtual void vf4e0();
    virtual void vf4e8();
    virtual void vf4f0();
    virtual void vf4f8();
    virtual void vf500();
    virtual void vf508();
    virtual void vf510();
    virtual void vf518();
    virtual void vf520();
    virtual void vf528();
    virtual void vf530();
    virtual void vf538();
    virtual void vf540();
    virtual void vf548();
    virtual void vf550();
    virtual void vf558();
    virtual void vf560();
    virtual void vf568();
    virtual void vf570();
    virtual void vf578();
    virtual void vf580();
    virtual void vf588();
    virtual void vf590();
    virtual void vf598();
    virtual void vf5a0();
    virtual void vf5a8();
    virtual void vf5b0();
    virtual void vf5b8();
    virtual void vf5c0();
    virtual void vf5c8();
    virtual void vf5d0();
    virtual void vf5d8();
    virtual void vf5e0();
    virtual void vf5e8();
    virtual void vf5f0();
    virtual void vf5f8();
    virtual bool vf600(bool arg);       // 600: whether the actor is dead
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool Actor_IsinDialogue();
    bool Actor_IsInCombatantFaction();
    void* Actor_GetCrimeTrackingFaction();
    void Actor_SetPlayerResistingArrest(bool arg1, void* arg2);

    bool IsFlag30() const { return (m_flags2d0 >> 30) & 1; }

    uint8_t pad08[0x2d0 - 0x08];
    uint32_t m_flags2d0;                // 2d0
    uint8_t pad2d4[0x300 - 0x2d4];
    AIProcess* m_currentProcess;        // 300
    uint8_t pad308[0x328 - 0x308];
    CombatController* m_combatController;   // 328
};

// stand-in: PlayerCharacter
class PlayerCharacter : public Actor {
public:
    bool PlayerCharacter_IsSleepingorResting();
    void PlayerCharacter_InterruptSleep();
};

// stand-in: ProcessLists
class ProcessLists {
public:
    void ProcessLists_RemoveActorFromTempChangeList(Actor* actor);
};

extern PlayerCharacter* pPlayer;              // the player
extern Actor* TESObjectREFR_pPlayerRefr;
extern ProcessLists* DAT_1458cee98;                 // the process lists

// src: string in the executable (console command table: StartCombat)
bool Cmd_StartCombat_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    Actor* target = 0;
    int32_t forced = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &target, &forced))
        return false;
    if (thisObj && thisObj != TESObjectREFR_pPlayerRefr) {
        Actor* actor = dynamic_cast<Actor*>(thisObj);
        if (actor && !actor->vf600(false) && target && !target->vf600(false) && actor->m_currentProcess
            && target->m_currentProcess) {
            if (actor->Actor_IsinDialogue() && target != pPlayer)
                return true;
            if (target == pPlayer && pPlayer->PlayerCharacter_IsSleepingorResting()) {
                pPlayer->PlayerCharacter_InterruptSleep();
                DAT_1458cee98->ProcessLists_RemoveActorFromTempChangeList(actor);
            }
            bool updated = false;
            if (!actor->IsFlag30()) {
                updated = true;
                if (actor->m_currentProcess)
                    actor->m_currentProcess->AIProcess_SetIsAggressor(updated);
            }
            if (!actor->Actor_IsInCombatantFaction() && !updated)
                actor->Actor_SetPlayerResistingArrest(true, actor->Actor_GetCrimeTrackingFaction());
            if (!actor->m_combatController || !actor->m_combatController->CombatController_IsActoraCombatTarget(target)) {
                if (actor->m_currentProcess) {
                    actor->m_currentProcess->AIProcess_EnterCombat(actor, target, 0);
                    if (actor->m_combatController)
                        actor->m_combatController->CombatController_SetInactive(false);
                }
            }
            if (actor->m_combatController) {
                if (forced) {
                    CombatPackage* package = 0;
                    void* memory = AllocateDefaultAlignedBytes(sizeof(CombatPackage));
                    if (memory)
                        package = ((CombatPackage*)memory)->CombatTargetSelectorPreferred_ctor(actor->m_combatController, target, 1);
                    actor->m_combatController->CombatController_SetDefaultTargetSelector(package);
                }
                if (actor->m_currentProcess->AIProcess_GetCurrentPackageSpell()) {
                    ActorPackageHandler* handler = actor->vf3e0(4);
                    if (handler)
                        handler->MagicCaster_CastSpell(actor->m_currentProcess->AIProcess_GetCurrentPackageSpell(), actor, 0);
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_1404f4220

// @f4 0x1404f44b0
// Script::StopCombatFunction   tesscriptfunctions.cpp:3629
namespace f4m_1404f44c0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }
    virtual ~TESObjectREFR();
    virtual void vf008();
    virtual void vf010();
    virtual void vf018();
    virtual void vf020();
    virtual void vf028();
    virtual void vf030();
    virtual void vf038();
    virtual void vf040();
    virtual void vf048();
    virtual void vf050();
    virtual void vf058();
    virtual void vf060();
    virtual void vf068();
    virtual void vf070();
    virtual void vf078();
    virtual void vf080();
    virtual void vf088();
    virtual void vf090();
    virtual void vf098();
    virtual void vf0a0();
    virtual void vf0a8();
    virtual void vf0b0();
    virtual void vf0b8();
    virtual void vf0c0();
    virtual void vf0c8();
    virtual void vf0d0();
    virtual void vf0d8();
    virtual void vf0e0();
    virtual void vf0e8();
    virtual void vf0f0();
    virtual void vf0f8();
    virtual void vf100();
    virtual void vf108();
    virtual void vf110();
    virtual void vf118();
    virtual void vf120();
    virtual void vf128();
    virtual void vf130();
    virtual void vf138();
    virtual void vf140();
    virtual void vf148();
    virtual void vf150();
    virtual void vf158();
    virtual void vf160();
    virtual void vf168();
    virtual void vf170();
    virtual void vf178();
    virtual void vf180();
    virtual void vf188();
    virtual void vf190();
    virtual void vf198();
    virtual void vf1a0();
    virtual void vf1a8();
    virtual void vf1b0();
    virtual void vf1b8();
    virtual void vf1c0();
    virtual void vf1c8();
    virtual void vf1d0();
    virtual void vf1d8();
    virtual void vf1e0();
    virtual void vf1e8();
    virtual void vf1f0();
    virtual void vf1f8();
    virtual void vf200();
    virtual void vf208();
    virtual void vf210();
    virtual void vf218();
    virtual void vf220();
    virtual void vf228();
    virtual void vf230();
    virtual void vf238();
    virtual void vf240();
    virtual void vf248();
    virtual void vf250();
    virtual void vf258();
    virtual void vf260();
    virtual void vf268();
    virtual void vf270();
    virtual void vf278();
    virtual void vf280();
    virtual void vf288();
    virtual void vf290();
    virtual void vf298();
    virtual void vf2a0();
    virtual void vf2a8();
    virtual void vf2b0();
    virtual void vf2b8();
    virtual void vf2c0();
    virtual void vf2c8();
    virtual void vf2d0();
    virtual void vf2d8();
    virtual void vf2e0();
    virtual void vf2e8();
    virtual void vf2f0();
    virtual void vf2f8();
    virtual void vf300();
    virtual void vf308();
    virtual void vf310();
    virtual void vf318();
    virtual void vf320();
    virtual void vf328();
    virtual void vf330();
    virtual void vf338();
    virtual void vf340();
    virtual void vf348();
    virtual void vf350();
    virtual void vf358();
    virtual void vf360();
    virtual void vf368();
    virtual void vf370();
    virtual void vf378();
    virtual void vf380();
    virtual void vf388();
    virtual void vf390();
    virtual void vf398();
    virtual void vf3a0();
    virtual void vf3a8();
    virtual void vf3b0();
    virtual void vf3b8();
    virtual void vf3c0();
    virtual void vf3c8();
    virtual void vf3d0();
    virtual void vf3d8();
    virtual void vf3e0();
    virtual void vf3e8();
    virtual void vf3f0();
    virtual void vf3f8();
    virtual void vf400();
    virtual void vf408();
    virtual void vf410();
    virtual void vf418();
    virtual void vf420();
    virtual void vf428();
    virtual void vf430();
    virtual void vf438();
    virtual void vf440();
    virtual void vf448();
    virtual void vf450();
    virtual void vf458();
    virtual void vf460();
    virtual void vf468();
    virtual void vf470();
    virtual void vf478();
    virtual void vf480();
    virtual void vf488();
    virtual void vf490();
    virtual void vf498();
    virtual void vf4a0();
    virtual void vf4a8();
    virtual void vf4b0();
    virtual void vf4b8();
    virtual void vf4c0();
    virtual void vf4c8();
    virtual void vf4d0();
    virtual void vf4d8();
    virtual void vf4e0();
    virtual void vf4e8();
    virtual void vf4f0();
    virtual void vf4f8();
    virtual void vf500();
    virtual void vf508();
    virtual void vf510();
    virtual void vf518();
    virtual void vf520();
    virtual void vf528();
    virtual void vf530();
    virtual void vf538();
    virtual void vf540();
    virtual void vf548();
    virtual void vf550();
    virtual void vf558();
    virtual void vf560();
    virtual void vf568();
    virtual void vf570();
    virtual void vf578();
    virtual void vf580();
    virtual void vf588();
    virtual void vf590();
    virtual void vf598();
    virtual void vf5a0();
    virtual void vf5a8();
    virtual void vf5b0();
    virtual void vf5b8();
    virtual void vf5c0();
    virtual void vf5c8();
    virtual void vf5d0();
    virtual void vf5d8();
    virtual void vf5e0();
    virtual void vf5e8();
    virtual void vf5f0();
    virtual void vf5f8();
    virtual void vf600();
    virtual void vf608();
    virtual void vf610();
    virtual void vf618();
    virtual void vf620();
    virtual void vf628();
    virtual void vf630();
    virtual void vf638();
    virtual void vf640();
    virtual void vf648();
    virtual void vf650();
    virtual void vf658();
    virtual void vf660();
    virtual void vf668();
    virtual void vf670();
    virtual void vf678();
    virtual void vf680();
    virtual void vf688();
    virtual void vf690();
    virtual void vf698();
    virtual void vf6a0();
    virtual void vf6a8();
    virtual void vf6b0();
    virtual void vf6b8();
    virtual void vf6c0();
    virtual void vf6c8();
    virtual void vf6d0();
    virtual void vf6d8();
    virtual void vf6e0();
    virtual void vf6e8();
    virtual void vf6f0();
    virtual void vf6f8();
    virtual void vf700();
    virtual void vf708();
    virtual void vf710();
    virtual void vf718();
    virtual void vf720();
    virtual void vf728();
    virtual void vf730();
    virtual void vf738();
    virtual void vf740();
    virtual void vf748();
    virtual void vf750();
    virtual void vf758();
    virtual void vf760();
    virtual void vf768();
    virtual void vf770();
    virtual void vf778();
    virtual void vf780();
    virtual void vf788();
    virtual void vf790();
    virtual void vf798();
    virtual void vf7a0();
    virtual void vf7a8();
    virtual void vf7b0();
    virtual void vf7b8();
    virtual void vf7c0();
    virtual void vf7c8();
    virtual void vf7d0();
    virtual void vf7d8();
    virtual void vf7e0();
    virtual void vf7e8();
    virtual void vf7f0();
    virtual void vf7f8();
    virtual void vf800();               // 800: stops the actor's combat

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: CombatController (what runs an actor's combat)
struct CombatController {
    uint8_t pad00[0x189];
    bool m_stopRequested;               // 189
};

class ExtraDataList;

// stand-in: Actor (virtuals up to 0x800)
class Actor : public TESObjectREFR {
public:
    void Actor_SetAngryAtPlayer(bool clearAlarm);    // stops the combat alarm on the actor

    uint8_t pad20[0x100 - 0x20];
    ExtraDataList* m_extraList;         // 100
    uint8_t pad108[0x328 - 0x108];
    CombatController* m_combatController;   // 328
};

// stand-in: ExtraDataList (the extra data of a reference)
class ExtraDataList {
public:
    void ExtraDataList_RemovePlayerCrimeListExtra(Actor* actor);   // clears the combat data of the actor
};

extern Actor* TESObjectREFR_pPlayerRefr;            // the actor a combat is forced on

// src: string in the executable (console command table: StopCombat)
bool Cmd_StopCombat_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    if (thisObj) {
        Actor* actor = thisObj->AsActor();
        if (actor) {
            if (actor->m_combatController)
                actor->m_combatController->m_stopRequested = true;
            else if (actor == TESObjectREFR_pPlayerRefr)
                actor->vf800();
            actor->m_extraList->ExtraDataList_RemovePlayerCrimeListExtra(actor);
            actor->Actor_SetAngryAtPlayer(false);
            return true;
        }
        return true;
    }
    return true;
}
}   // namespace f4m_1404f44c0

// @f4 0x1404f45f0
// Script::SetScaleFunction   tesscriptfunctions.cpp:3701
namespace f4m_1404f4600 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: the task queue the main thread runs
class TaskQueueInterface {
public:
    void TaskQueueInterface_QueueScriptFunctionCall(uint32_t type, ...);     // queues a task
};

extern TaskQueueInterface* TaskQueueInterface_pInstance;   // the task queue singleton

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetScale)
bool Cmd_SetScale_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    float scale = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &scale))
        return false;
    TaskQueueInterface_pInstance->TaskQueueInterface_QueueScriptFunctionCall(0x113c, thisObj, scale);
    return true;
}
}   // namespace f4m_1404f4600

// @f4 0x1404f47e0
// Script::AddSpellFunction   tesscriptfunctions.cpp:3795
namespace f4m_1404f47f0 {
// src: PC_PDB_2019 0x1404f47f0

class ConsoleLog;
class Actor;
class MemoryManager;

extern "C" char        DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;
extern "C" ConsoleLog*  DAT_1458e0ae0;
extern "C" Actor*       pPlayer;
extern "C" char const*  DAT_14372e7b0;

extern "C" void MemoryManager_UpdateInitState(char* apHeap, unsigned int* apFence);

class SpellItem;
class Script;
class ScriptLocals;
enum SCRIPT_PARAM_TYPE
{
    SCRIPT_PARAM_TYPE_NONE = 0
};

struct SCRIPT_PARAMETER
{
    char const*        pParamName;
    SCRIPT_PARAM_TYPE  eParamType;
    bool               bOptional;
};

class TESObjectREFR : public TESForm
{
public:
    char const* GetBaseFullName() const;
};

class Actor : public TESObjectREFR
{
public:
    bool AddSpell(SpellItem* apSpell);
};

class ScriptLocals
{
public:
    Script*  m_pMasterScript;
    char     m_cFlags;
    void*    m_pActionList;
    void*    m_pLocalList;
    void*    m_pScriptEffectData;
};

class Script : public TESForm
{
public:
    static bool ParseParameters(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams,
                                unsigned int& auiOffset, TESObjectREFR* apRefObject,
                                TESObjectREFR* apContainer, Script* apScript,
                                ScriptLocals* apScriptLocals, ...);
    static bool AddSpellFunction(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams,
                                 TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
                                 Script* apScript, ScriptLocals* apScriptLocals,
                                 float& afReturnValue, unsigned int& auiOffset);
};

// Full-name sub-object embedded in a magic item at +0x68.
class TESFullName
{
public:
    virtual void f00();
    virtual void f01();
    virtual void f02();
    virtual void f03();
    virtual void f04();
    virtual void f05();
    virtual void f06();
    virtual void f07();
    virtual char const* GetFullName() const;
};

class SpellItem
{
public:
    virtual void f00();
    virtual void f01();
    virtual void f02();
    virtual void f03();
    virtual void f04();
    virtual void f05();
    virtual void f06();
    virtual void f07();
    virtual void f08();
    virtual void f09();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    char pad[0x5c];
    TESFullName fullName;   // +0x68
};

class ConsoleLog
{
public:
    void PrintLine(char const* apFormat, ...);
};

class MemoryManager
{
public:
    void Deallocate(void* apMem, bool abNoLock);
};

class BSString
{
public:
    char*          pString;
    unsigned short sLen;
    unsigned short sMaxLen;

};

namespace SendHUDMessage
{
    void ShowHUDMessage(char const* apText, char const* apUnused, bool abFlag1, bool abFlag2);
}

int FormatBSString(BSString* apString, char const* apFormat, ...);

bool Script::AddSpellFunction(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams,
                              TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
                              Script* apScript, ScriptLocals* apScriptLocals,
                              float& afReturnValue, unsigned int& auiOffset)
{
    SpellItem* pSpellItem = 0;
    if (!Script::ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
                                 apContainer, apScript, apScriptLocals, &pSpellItem))
        return false;

    if (apRefObject && pSpellItem)
    {
        Actor* pActor = dynamic_cast<Actor*>(apRefObject);
        if (pActor)
        {
            if (pActor->AddSpell(pSpellItem))
            {
                afReturnValue = 1.0f;
                ConsoleLog* pLog = DAT_1458e0ae0;
                pLog->PrintLine("Spell '%s' added to %s",
                                pSpellItem->fullName.GetFullName(),
                                pActor->GetBaseFullName());
                if (pActor == pPlayer)
                {
                    BSString xstring;
                    xstring.pString = 0;
                    xstring.sLen = 0;
                    xstring.sMaxLen = 0;
                    FormatBSString(&xstring, "%s %s",
                                   pSpellItem->fullName.GetFullName(), DAT_14372e7b0);
                    char* text = xstring.pString;
                    SendHUDMessage::ShowHUDMessage(text ? text : "", 0, true, true);
                    if (text)
                    {
                        if (DAT_1438cce00 != 2)
                            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                        ((MemoryManager*)DAT_1438cc980)->Deallocate(text, false);
                    }
                }
            }
            else
            {
                ConsoleLog* pLog = DAT_1458e0ae0;
                pLog->PrintLine("Spell '%s' not added to %s",
                                pSpellItem->fullName.GetFullName(),
                                pActor->GetBaseFullName());
            }
        }
    }
    return true;
}
}   // namespace f4m_1404f47f0

// @f4 0x1404f49e0
// Script::RemoveSpellFunction   tesscriptfunctions.cpp:3840
namespace f4m_1404f49f0 {
class NamedObject
{
public:
    virtual ~NamedObject();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual const char* GetName();
};

struct SpellEntry
{
    char field_00[0x68];
    NamedObject nameSource;
};

struct Console;

extern Console* DAT_1458e0ae0;

extern bool Script_ParseParameters(void* context, void* source, Console* console, TESObjectREFR* target, void* argument4,
                          void* argument5, void* argument6, SpellEntry** spell);
extern bool Actor_RemoveSpell(Actor* actor, SpellEntry* spell);
extern const char* TESObjectREFR_GetBaseFullName(Actor* actor);
extern void ConsoleLog_PrintLine(Console* console, const char* format, const char* spellName, const char* actorName);

bool Script_RemoveSpellFunction(void* context, void* source, TESObjectREFR* target, void* argument4, void* argument5,
                   void* argument6, float* result, Console* console)
{
    SpellEntry* spell = 0;
    if (!Script_ParseParameters(context, source, console, target, argument4, argument5, argument6, &spell))
        return false;
    if (target && spell) {
        Actor* actor = dynamic_cast<Actor*>(target);
        if (actor) {
            if (Actor_RemoveSpell(actor, spell)) {
                *result = 1.0f;
                SpellEntry* removedSpell = spell;
                Console* log = DAT_1458e0ae0;
                const char* actorName = TESObjectREFR_GetBaseFullName(actor);
                ConsoleLog_PrintLine(log, "Spell '%s' removed from %s", removedSpell->nameSource.GetName(), actorName);
            } else {
                SpellEntry* missingSpell = spell;
                Console* log = DAT_1458e0ae0;
                const char* actorName = TESObjectREFR_GetBaseFullName(actor);
                ConsoleLog_PrintLine(log, "Spell '%s' not found in %s", missingSpell->nameSource.GetName(), actorName);
            }
        }
    }
    return true;
}
}   // namespace f4m_1404f49f0

// @f4 0x1404f4b10
// Script::CastFunction   tesscriptfunctions.cpp:3877
namespace f4m_1404f4b20 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class Actor;
class TESObjectCELL;
class TESObjectREFR;
class MagicCaster;

// stand-in: MagicItem (virtuals up to the spell type getter)
class MagicItem {
public:
    virtual ~MagicItem();
    virtual void vf008(); virtual void vf010(); virtual void vf018(); virtual void vf020();
    virtual void vf028(); virtual void vf030(); virtual void vf038(); virtual void vf040();
    virtual void vf048(); virtual void vf050(); virtual void vf058(); virtual void vf060();
    virtual void vf068(); virtual void vf070(); virtual void vf078(); virtual void vf080();
    virtual void vf088(); virtual void vf090(); virtual void vf098(); virtual void vf0A0();
    virtual void vf0A8(); virtual void vf0B0(); virtual void vf0B8(); virtual void vf0C0();
    virtual void vf0C8(); virtual void vf0D0(); virtual void vf0D8(); virtual void vf0E0();
    virtual void vf0E8(); virtual void vf0F0(); virtual void vf0F8(); virtual void vf100();
    virtual void vf108(); virtual void vf110(); virtual void vf118(); virtual void vf120();
    virtual void vf128(); virtual void vf130(); virtual void vf138(); virtual void vf140();
    virtual void vf148(); virtual void vf150(); virtual void vf158(); virtual void vf160();
    virtual void vf168(); virtual void vf170(); virtual void vf178(); virtual void vf180();
    virtual void vf188(); virtual void vf190(); virtual void vf198(); virtual void vf1A0();
    virtual void vf1A8(); virtual void vf1B0(); virtual void vf1B8(); virtual void vf1C0();
    virtual void vf1C8(); virtual void vf1D0(); virtual void vf1D8(); virtual void vf1E0();
    virtual void vf1E8(); virtual void vf1F0(); virtual void vf1F8(); virtual void vf200();
    virtual void vf208(); virtual void vf210(); virtual void vf218(); virtual void vf220();
    virtual void vf228(); virtual void vf230(); virtual void vf238(); virtual void vf240();
    virtual void vf248(); virtual void vf250(); virtual void vf258(); virtual void vf260();
    virtual void vf268(); virtual void vf270(); virtual void vf278(); virtual void vf280();
    virtual void vf288(); virtual void vf290(); virtual void vf298(); virtual void vf2A0();
    virtual void vf2A8(); virtual void vf2B0(); virtual void vf2B8(); virtual void vf2C0();
    virtual void vf2C8(); virtual void vf2D0(); virtual void vf2D8(); virtual void vf2E0();
    virtual void vf2E8(); virtual void vf2F0(); virtual void vf2F8(); virtual void vf300();
    virtual void vf308(); virtual void vf310(); virtual void vf318(); virtual void vf320();
    virtual void vf328(); virtual void vf330();
    virtual int32_t GetSpellType();     // 338
};

// stand-in: MagicCaster
class MagicCaster {
public:
    virtual ~MagicCaster();
    virtual void vf008();
    virtual void CastSpellImmediate(MagicItem* spell, bool noHitEffectArt, TESObjectREFR* target, float effectiveness,
        bool hostileEffectivenessOnly, float magnitudeOverride, Actor* blameActor);    // 10

    void MagicCaster_InterruptCast(bool a1);        // finishes the caster's current cast
};

// stand-in: TESObjectREFR (virtuals up to the magic caster getter)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void vf008(); virtual void vf010(); virtual void vf018(); virtual void vf020();
    virtual void vf028(); virtual void vf030(); virtual void vf038(); virtual void vf040();
    virtual void vf048(); virtual void vf050(); virtual void vf058(); virtual void vf060();
    virtual void vf068(); virtual void vf070(); virtual void vf078(); virtual void vf080();
    virtual void vf088(); virtual void vf090(); virtual void vf098(); virtual void vf0A0();
    virtual void vf0A8(); virtual void vf0B0(); virtual void vf0B8(); virtual void vf0C0();
    virtual void vf0C8(); virtual void vf0D0(); virtual void vf0D8(); virtual void vf0E0();
    virtual void vf0E8(); virtual void vf0F0(); virtual void vf0F8(); virtual void vf100();
    virtual void vf108(); virtual void vf110(); virtual void vf118(); virtual void vf120();
    virtual void vf128(); virtual void vf130(); virtual void vf138(); virtual void vf140();
    virtual void vf148(); virtual void vf150(); virtual void vf158(); virtual void vf160();
    virtual void vf168(); virtual void vf170(); virtual void vf178(); virtual void vf180();
    virtual void vf188(); virtual void vf190(); virtual void vf198(); virtual void vf1A0();
    virtual void vf1A8(); virtual void vf1B0(); virtual void vf1B8(); virtual void vf1C0();
    virtual void vf1C8(); virtual void vf1D0(); virtual void vf1D8(); virtual void vf1E0();
    virtual void vf1E8(); virtual void vf1F0(); virtual void vf1F8(); virtual void vf200();
    virtual void vf208(); virtual void vf210(); virtual void vf218(); virtual void vf220();
    virtual void vf228(); virtual void vf230(); virtual void vf238(); virtual void vf240();
    virtual void vf248(); virtual void vf250(); virtual void vf258(); virtual void vf260();
    virtual void vf268(); virtual void vf270(); virtual void vf278(); virtual void vf280();
    virtual void vf288(); virtual void vf290(); virtual void vf298(); virtual void vf2A0();
    virtual void vf2A8(); virtual void vf2B0(); virtual void vf2B8(); virtual void vf2C0();
    virtual void vf2C8(); virtual void vf2D0(); virtual void vf2D8(); virtual void vf2E0();
    virtual void vf2E8(); virtual void vf2F0(); virtual void vf2F8(); virtual void vf300();
    virtual void vf308(); virtual void vf310(); virtual void vf318(); virtual void vf320();
    virtual void vf328(); virtual void vf330(); virtual void vf338(); virtual void vf340();
    virtual void vf348(); virtual void vf350(); virtual void vf358(); virtual void vf360();
    virtual void vf368(); virtual void vf370(); virtual void vf378(); virtual void vf380();
    virtual void vf388(); virtual void vf390(); virtual void vf398(); virtual void vf3A0();
    virtual void vf3A8(); virtual void vf3B0(); virtual void vf3B8(); virtual void vf3C0();
    virtual void vf3C8(); virtual void vf3D0(); virtual void vf3D8();
    virtual MagicCaster* GetMagicCaster(uint32_t source);    // 3e0

    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
    uint8_t pad1b[0xb8 - 0x1b];
    TESObjectCELL* m_parentCell;        // b8
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    void Actor_SetSelectedSpell(uint32_t source, MagicItem* spell);  // puts the spell in the actor's hand for the source
};

// stand-in: TES (the loaded world)
class TES {
public:
    bool TES_IsCellLoaded(TESObjectCELL* cell, bool a2);       // whether the cell is loaded
};

extern TES* tes_f;              // the loaded world singleton

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: Cast)
bool Cmd_Cast_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    MagicItem* spell = 0;
    TESObjectREFR* target = 0;
    uint32_t source = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &spell, &target, &source))
        return false;
    if (thisObj) {
        Actor* actor = thisObj->AsActor();
        if (actor && spell && source <= 3) {
            const int32_t type = spell->GetSpellType();
            if (type != 1 && type != 4 && type != 10) {
                actor->Actor_SetSelectedSpell(source, spell);
                MagicCaster* caster = actor->GetMagicCaster(source);
                if (caster) {
                    TESObjectCELL* cell = thisObj->m_parentCell;
                    if (cell && tes_f->TES_IsCellLoaded(cell, true) && tes_f->TES_IsCellLoaded(cell, false)) {
                        caster->MagicCaster_InterruptCast(false);
                        caster->CastSpellImmediate(spell, false, target, 1.0f, false, 0.0f, 0);
                    }
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_1404f4b20

// @f4 0x1404f4cb0
// Script::CastImmediateOnSelfFunction   tesscriptfunctions.cpp:3926
namespace f4m_1404f4cc0 {
struct ScriptParameters;
struct Script;
struct ScriptState;
struct Cell;
struct CellManager;
struct ObjectReference;

struct AnimationChannel;
typedef void (*PlayAnimation)(AnimationChannel*, ObjectReference*, uint32_t,
    ObjectReference*, float, bool, float, void*);

struct ObjectReference
{
    uint32_t State()
    {
        typedef uint32_t (*GetState)(ObjectReference*);
        GetState** table = reinterpret_cast<GetState**>(this);
        return (*table)[0x338 / sizeof(GetState)](this);
    }

    AnimationChannel* Channel(uint32_t category)
    {
        typedef AnimationChannel* (*GetChannel)(ObjectReference*, uint32_t);
        GetChannel** table = reinterpret_cast<GetChannel**>(this);
        return (*table)[0x3e0 / sizeof(GetChannel)](this, category);
    }

    Cell* ParentCell()
    {
        return *reinterpret_cast<Cell**>(reinterpret_cast<uint8_t*>(this) + 0xb8);
    }
};

extern CellManager* tes_f;

bool Script_ParseParameters(const ScriptParameters* parameters, const uint8_t* bytecode, uint32_t* offset,
    ObjectReference* subject, ObjectReference* caller, Script* script, ScriptState* state, ...);
void MagicCaster_InterruptCast(AnimationChannel* channel, bool preserveState);
bool TES_IsCellLoaded(CellManager* manager, Cell* cell, bool requireComplete);

bool Script_CastImmediateOnSelfFunction(const ScriptParameters* parameters, const uint8_t* bytecode, ObjectReference* subject,
    ObjectReference* caller, Script* script, ScriptState* state, double* result, uint32_t* offset)
{
    ObjectReference* target = 0;
    if (!Script_ParseParameters(parameters, bytecode, offset, subject, caller, script, state, &target))
        return false;

    if (subject && target && target->State() != 4)
    {
        AnimationChannel* channel = subject->Channel(3);
        if (channel)
        {
            MagicCaster_InterruptCast(channel, false);
            Cell* cell = subject->ParentCell();
            if (cell && TES_IsCellLoaded(tes_f, cell, true) &&
                TES_IsCellLoaded(tes_f, cell, false))
            {
                PlayAnimation** operations = reinterpret_cast<PlayAnimation**>(channel);
                (*operations)[2](channel, target, 0, subject, 1.0f, false, 0.0f, 0);
            }
        }
    }
    return true;
}
}   // namespace f4m_1404f4cc0

// @f4 0x1404f4df0
// Script::DispelFunction   tesscriptfunctions.cpp:3973
namespace f4m_1404f4e00 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class MagicItem;
class ActiveEffect;

// stand-in: MagicTarget (the part of an actor that magic effects are applied to)
class MagicTarget {
public:
    bool MagicTarget_Dispel(MagicItem* spell, uint32_t& casterHandle, ActiveEffect* except);   // dispels the spell's effects
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint8_t pad08[0x110 - 0x08];
    MagicTarget m_magicTarget;          // 110
};

bool MagicItem_HasScript(MagicItem* spell, Script* script);   // whether the script belongs to the spell's own effects

extern const uint32_t BSUntypedPointerHandle_hNull;    // the invalid reference handle

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: Dispel)
bool Cmd_Dispel_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    MagicItem* spell = 0;
    TESObjectREFR* caster = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &spell, &caster))
        return false;
    if (thisObj && spell) {
        Actor* actor = dynamic_cast<Actor*>(thisObj);
        if (actor) {
            uint32_t casterHandle = BSUntypedPointerHandle_hNull;
            actor->m_magicTarget.MagicTarget_Dispel(spell, casterHandle, 0);
            if (MagicItem_HasScript(spell, scriptObj))
                return false;
        }
    }
    return true;
}
}   // namespace f4m_1404f4e00

// @f4 0x1404f4f30
// Script::HasEquippedSpellFunction   tesscriptfunctions.cpp:19245
namespace f4m_1404f4f40 {
// A block of working storage that the callees fill in.
struct WorkBlock {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint64_t field_58;
    uint64_t field_60;
    uint64_t field_68;
};

bool Script_ParseParameters(void* context, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7, uint32_t* index);
void ConditionCheckParams_ctor(WorkBlock* block, void* a3);
bool Script_HasEquippedSpellConditionFunction(WorkBlock* block, uint64_t index, void* unused, void* a7);

bool Script_HasEquippedSpellFunction(void* context, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7, void* a8)
{
    uint32_t index = 0xffffffffU;
    if (Script_ParseParameters(context, a2, a8, a3, a4, a5, a6, &index)) {
        WorkBlock block;
        ConditionCheckParams_ctor(&block, a3);
        return Script_HasEquippedSpellConditionFunction(&block, index, 0, a7);
    }
    return false;
}
}   // namespace f4m_1404f4f40

// @f4 0x1404f4fd0
// Script::GetCurrentCastingTypeFunction   tesscriptfunctions.cpp:19354
namespace f4m_1404f4fe0 {
// A block of working storage that the callees fill in.
struct WorkBlock {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint64_t field_58;
    uint64_t field_60;
    uint64_t field_68;
};

bool Script_ParseParameters(void* context, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7, uint32_t* index);
void ConditionCheckParams_ctor(WorkBlock* block, void* a3);
bool Script_GetCurrentCastingTypeConditionFunction(WorkBlock* block, uint64_t index, void* unused, void* a7);

bool Script_GetCurrentCastingTypeFunction(void* context, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7, void* a8)
{
    uint32_t index = 0xffffffffU;
    if (Script_ParseParameters(context, a2, a8, a3, a4, a5, a6, &index)) {
        WorkBlock block;
        ConditionCheckParams_ctor(&block, a3);
        return Script_GetCurrentCastingTypeConditionFunction(&block, index, 0, a7);
    }
    return false;
}
}   // namespace f4m_1404f4fe0

// @f4 0x1404f5070
// Script::GetCurrentDeliveryTypeFunction   tesscriptfunctions.cpp:19391
namespace f4m_1404f5080 {
struct ScriptParameters;
struct Script;
struct ScriptState;
struct ObjectReference;

struct ConditionContext
{
    ObjectReference* subject;
    void* evaluationState[11];
    uint32_t flags;
    bool swapSubjectAndTarget;
};

bool Script_ParseParameters(const ScriptParameters* parameters, const uint8_t* bytecode, uint32_t* offset,
                   ObjectReference* subject, ObjectReference* caller, Script* script, ScriptState* state, ...);
ConditionContext* ConditionCheckParams_ctor(ConditionContext* context, ObjectReference* subject);
bool Script_GetCurrentDeliveryTypeConditionFunction(ConditionContext* context, const void* deliverySlot, const void* conditionData, float* result);

bool Script_GetCurrentDeliveryTypeFunction(const ScriptParameters* parameters, const uint8_t* bytecode, ObjectReference* subject,
                  ObjectReference* caller, Script* script, ScriptState* state, float* result, uint32_t* offset)
{
    uint32_t deliverySlot = UINT32_MAX;
    if (Script_ParseParameters(parameters, bytecode, offset, subject, caller, script, state, &deliverySlot))
    {
        ConditionContext context;
        ConditionCheckParams_ctor(&context, subject);
        const void* slot = reinterpret_cast<const void*>(static_cast<uintptr_t>(deliverySlot));
        return Script_GetCurrentDeliveryTypeConditionFunction(&context, slot, 0, result);
    }
    return false;
}
}   // namespace f4m_1404f5080

// @f4 0x1404f5110
// Script::IsCurrentSpellFunction   tesscriptfunctions.cpp:19281
namespace f4m_1404f5120 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;
class TESForm;

// stand-in: what a condition function is evaluated on
struct ConditionCheckParams {
    void ConditionCheckParams_ctor(TESObjectREFR* subject);     // the constructor: subject reference, no target

    uint8_t data[0x70];
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool Script_IsCurrentSpellConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);   // the condition (IsCurrentSpell)

// src: string in the executable (console command table: IsCurrentSpell)
bool Cmd_IsCurrentSpell_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    int32_t castingSource = -1;
    TESForm* spell = 0;
    if (Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &castingSource,
            &spell)) {
        ConditionCheckParams params;
        params.ConditionCheckParams_ctor(thisObj);
        return Script_IsCurrentSpellConditionFunction(params, (void*)(uintptr_t)(uint32_t)castingSource, spell, result);
    }
    return false;
}
}   // namespace f4m_1404f5120

// @f4 0x1404f51c0
// Script::CurrentSpellHasKeywordFunction   tesscriptfunctions.cpp:19317
namespace f4m_1404f51d0 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;
class BGSKeyword;

// stand-in: what a condition function is evaluated on
struct ConditionCheckParams {
    void ConditionCheckParams_ctor(TESObjectREFR* subject);     // the constructor: subject reference, no target

    uint8_t data[0x70];
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool Script_CurrentSpellHasKeywordConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);   // the condition (SpellHasKeyword)

// src: string in the executable (console command table: SpellHasKeyword)
bool Cmd_SpellHasKeyword_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    int32_t castingSource = -1;
    BGSKeyword* keyword = 0;
    if (Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &castingSource,
            &keyword)) {
        ConditionCheckParams params;
        params.ConditionCheckParams_ctor(thisObj);
        return Script_CurrentSpellHasKeywordConditionFunction(params, (void*)(uintptr_t)(uint32_t)castingSource, keyword, result);
    }
    return false;
}
}   // namespace f4m_1404f51d0

// @f4 0x1404f5270
// Script::GetEquippedItemTypeFunction   tesscriptfunctions.cpp:20861
namespace f4m_1404f5280 {
// A block of working storage that the callees fill in.
struct WorkBlock {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint64_t field_58;
    uint64_t field_60;
    uint64_t field_68;
};

bool Script_ParseParameters(void* context, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7, uint32_t* index);
void ConditionCheckParams_ctor(WorkBlock* block, void* a3);
bool Script_GetEquippedItemTypeConditionFunction(WorkBlock* block, uint64_t index, void* unused, void* a7);

bool Script_GetEquippedItemTypeFunction(void* context, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7, void* a8)
{
    uint32_t index = 0xffffffffU;
    if (Script_ParseParameters(context, a2, a8, a3, a4, a5, a6, &index)) {
        WorkBlock block;
        ConditionCheckParams_ctor(&block, a3);
        return Script_GetEquippedItemTypeConditionFunction(&block, index, 0, a7);
    }
    return false;
}
}   // namespace f4m_1404f5280

// @f4 0x1404f5310
// Script::PlaySoundFunction   tesscriptfunctions.cpp:4027
namespace f4m_1404f5320 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: BSISoundDescriptor
class BSISoundDescriptor {
public:
    virtual ~BSISoundDescriptor();
};

// stand-in: BGSSoundDescriptorForm
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor {};

// stand-in: BSSoundHandle
struct BSSoundHandle {
    BSSoundHandle() : m_soundID(0xffffffff), m_assumeSuccess(false), m_state(0) {}

    bool BSSoundHandle_Play();                   // plays the sound

    uint32_t m_soundID;                 // 00
    bool m_assumeSuccess;               // 04
    uint8_t m_state;                    // 05
};

// stand-in: BSAudioManager
class BSAudioManager {
public:
    bool BSAudioManager_GetSoundHandle(BSSoundHandle* handle, BSISoundDescriptor* descriptor, float volume, uint32_t flags, void* a5);
                                                    // builds a sound from a descriptor
};

BSAudioManager* BSAudioManager_QInstance();        // the audio manager singleton

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: PlaySound)
bool Cmd_PlaySound_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESForm* form = 0;
    int32_t unused = 0;
    if (Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &form, &unused)) {
        if (form && form->cFormType == 0x84) {
            BSSoundHandle handle;
            BSAudioManager_QInstance()->BSAudioManager_GetSoundHandle(&handle, (BGSSoundDescriptorForm*)form, 0.0f, 0x12, 0);
            handle.BSSoundHandle_Play();
            return true;
        }
        return true;
    }
    return true;
}
}   // namespace f4m_1404f5320

// @f4 0x1404f53e0
// Script::PlaySound3DFunction   tesscriptfunctions.cpp:4058
namespace f4m_1404f53f0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class NiAVObject;

// stand-in: TESForm
class TESForm {
public:
    virtual ~TESForm();

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

// stand-in: BSISoundDescriptor
class BSISoundDescriptor {
public:
    virtual ~BSISoundDescriptor();
};

// stand-in: BGSSoundDescriptorForm
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor {};

// stand-in: TESObjectREFR (virtuals up to the 3D getter)
class TESObjectREFR : public TESForm {
public:
    virtual void vf008(); virtual void vf010(); virtual void vf018(); virtual void vf020();
    virtual void vf028(); virtual void vf030(); virtual void vf038(); virtual void vf040();
    virtual void vf048(); virtual void vf050(); virtual void vf058(); virtual void vf060();
    virtual void vf068(); virtual void vf070(); virtual void vf078(); virtual void vf080();
    virtual void vf088(); virtual void vf090(); virtual void vf098(); virtual void vf0A0();
    virtual void vf0A8(); virtual void vf0B0(); virtual void vf0B8(); virtual void vf0C0();
    virtual void vf0C8(); virtual void vf0D0(); virtual void vf0D8(); virtual void vf0E0();
    virtual void vf0E8(); virtual void vf0F0(); virtual void vf0F8(); virtual void vf100();
    virtual void vf108(); virtual void vf110(); virtual void vf118(); virtual void vf120();
    virtual void vf128(); virtual void vf130(); virtual void vf138(); virtual void vf140();
    virtual void vf148(); virtual void vf150(); virtual void vf158(); virtual void vf160();
    virtual void vf168(); virtual void vf170(); virtual void vf178(); virtual void vf180();
    virtual void vf188(); virtual void vf190(); virtual void vf198(); virtual void vf1A0();
    virtual void vf1A8(); virtual void vf1B0(); virtual void vf1B8(); virtual void vf1C0();
    virtual void vf1C8(); virtual void vf1D0(); virtual void vf1D8(); virtual void vf1E0();
    virtual void vf1E8(); virtual void vf1F0(); virtual void vf1F8(); virtual void vf200();
    virtual void vf208(); virtual void vf210(); virtual void vf218(); virtual void vf220();
    virtual void vf228(); virtual void vf230(); virtual void vf238(); virtual void vf240();
    virtual void vf248(); virtual void vf250(); virtual void vf258(); virtual void vf260();
    virtual void vf268(); virtual void vf270(); virtual void vf278(); virtual void vf280();
    virtual void vf288(); virtual void vf290(); virtual void vf298(); virtual void vf2A0();
    virtual void vf2A8(); virtual void vf2B0(); virtual void vf2B8(); virtual void vf2C0();
    virtual void vf2C8(); virtual void vf2D0(); virtual void vf2D8(); virtual void vf2E0();
    virtual void vf2E8(); virtual void vf2F0(); virtual void vf2F8(); virtual void vf300();
    virtual void vf308(); virtual void vf310(); virtual void vf318(); virtual void vf320();
    virtual void vf328(); virtual void vf330(); virtual void vf338(); virtual void vf340();
    virtual void vf348(); virtual void vf350(); virtual void vf358(); virtual void vf360();
    virtual void vf368(); virtual void vf370(); virtual void vf378(); virtual void vf380();
    virtual void vf388(); virtual void vf390(); virtual void vf398(); virtual void vf3A0();
    virtual void vf3A8(); virtual void vf3B0(); virtual void vf3B8(); virtual void vf3C0();
    virtual void vf3C8(); virtual void vf3D0(); virtual void vf3D8(); virtual void vf3E0();
    virtual void vf3E8(); virtual void vf3F0(); virtual void vf3F8(); virtual void vf400();
    virtual void vf408(); virtual void vf410(); virtual void vf418(); virtual void vf420();
    virtual void vf428(); virtual void vf430(); virtual void vf438(); virtual void vf440();
    virtual void vf448(); virtual void vf450(); virtual void vf458();
    virtual NiAVObject* GetCurrent3D(); // 460

    uint8_t pad20[0xd0 - 0x20];
    NiPoint3 m_position;                // d0
};

// stand-in: BSSoundHandle
struct BSSoundHandle {
    BSSoundHandle() : m_soundID(0xffffffff), m_assumeSuccess(false), m_state(0) {}

    bool BSSoundHandle_SetObjectToFollow(NiAVObject* node);   // makes the sound follow a node
    bool BSSoundHandle_Play();                   // plays the sound

    uint32_t m_soundID;                 // 00
    bool m_assumeSuccess;               // 04
    uint8_t m_state;                    // 05
};

// stand-in: BSAudioManager
class BSAudioManager {
public:
    float BSAudioManager_GetListenerDistance(const NiPoint3* position);  // the volume a sound gets at a position
    bool BSAudioManager_GetSoundHandle(BSSoundHandle* handle, BSISoundDescriptor* descriptor, float volume, uint32_t flags, void* a5);
                                                    // builds a sound from a descriptor
};

BSAudioManager* BSAudioManager_QInstance();        // the audio manager singleton

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: PlaySound3D)
bool Cmd_PlaySound3D_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESForm* form = 0;
    if (Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &form)) {
        if (thisObj && thisObj->GetCurrent3D() && form && form->m_formType == 0x84) {
            BSSoundHandle handle;
            const float volume = BSAudioManager_QInstance()->BSAudioManager_GetListenerDistance(&thisObj->m_position);
            BSAudioManager_QInstance()->BSAudioManager_GetSoundHandle(&handle, (BGSSoundDescriptorForm*)form, volume, 0x11, 0);
            handle.BSSoundHandle_SetObjectToFollow(thisObj->GetCurrent3D());
            handle.BSSoundHandle_Play();
        }
        return true;
    }
    return false;
}
}   // namespace f4m_1404f53f0

// @f4 0x1404f5520
// Script::RemoveMusicFunction   tesscriptfunctions.cpp:4090
namespace f4m_1404f5530 {
extern void* DAT_1459da110;

bool Script_ParseParameters(void* object, void* parent, void* target, void* source, void* entry, void* buffer, void* context, void** result);
void TESAudio_ScriptedMusicState_Remove(void* manager, void* item);

bool Script_RemoveMusicFunction(void* object, void* parent, void* source, void* entry, void* buffer, void* context, void* reserved, void* target)
{
    void* item;
    if (Script_ParseParameters(object, parent, target, source, entry, buffer, context, &item))
        TESAudio_ScriptedMusicState_Remove(DAT_1459da110, item);
    return true;
}
}   // namespace f4m_1404f5530

// @f4 0x1404f5580
// Script::AddMusicFunction   tesscriptfunctions.cpp:4113
namespace f4m_1404f5590 {
extern void* DAT_1459da110;

bool Script_ParseParameters(void* object, void* parent, void* target, void* source, void* entry, void* buffer, void* context, void** result);
void TESAudio_ScriptedMusicState_Add(void* manager, void* item);

bool Script_AddMusicFunction(void* object, void* parent, void* source, void* entry, void* buffer, void* context, void* reserved, void* target)
{
    void* item;
    if (Script_ParseParameters(object, parent, target, source, entry, buffer, context, &item))
        TESAudio_ScriptedMusicState_Add(DAT_1459da110, item);
    return true;
}
}   // namespace f4m_1404f5590

// @f4 0x1404f6240
// Script::MenuModeFunction   tesscriptfunctions.cpp:4415
namespace f4m_1404f6250 {
struct ConditionTarget {
    uint8_t data[0x70];
};

bool Script_ParseParameters(void*, void*, void*, void*, void*, void*, void*, int*);
void ConditionCheckParams_ctor_2(ConditionTarget*);
bool Script_GetMenuModeConditionFunction(ConditionTarget*, int64_t, void*, void*);

bool Script_MenuModeFunction(void* a, void* b, void* c, void* d, void* e, void* f, void* g, void* h)
{
    int value = 0;
    if (!Script_ParseParameters(a, b, h, c, d, e, f, &value))
    {
        return false;
    }
    ConditionTarget t;
    ConditionCheckParams_ctor_2(&t);
    return Script_GetMenuModeConditionFunction(&t, (int64_t)value, nullptr, g);
}
}   // namespace f4m_1404f6250

// @f4 0x1404f62d0
// Script::GameModeFunction   tesscriptfunctions.cpp:4438
namespace f4m_1404f62e0 {
struct GlobalObject
{
    uint8_t unk000[0x1e0];
    uint32_t count;   
};

extern GlobalObject* DAT_1458d0898;

bool Script_GameModeFunction(void* unused1, void* unused2, void* unused3, void* unused4, void* unused5, void* unused6, float* out)
{
    GlobalObject* obj = DAT_1458d0898;
    if (obj != NULL && obj->count > 0)
    {
        *out = 0.0f;
        return true;
    }
    *out = 1.0f;
    return true;
}
}   // namespace f4m_1404f62e0

// @f4 0x1404f68a0
// Script::DisableAllActors   tesscriptfunctions.cpp:4623
namespace f4m_1404f68b0 {
struct SCRIPT_PARAMETER;
class Script;

// stand-in: the engine's dynamic array (only indexing is used here)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return ((T*)data)[index]; }
};

// stand-in: ActorHandle
struct ActorHandle {
    uint32_t m_handle;                  // 00
};

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();

    bool IsDisabled() const { return (m_flags >> 11) & 1; }

    uint8_t pad08[0x10 - 0x08];
    uint32_t m_flags;                   // 10
    uint8_t pad14[0x20 - 0x14];
    BSHandleRefObject m_handleRefObject;    // 20
};

// stand-in: Actor
class Actor : public TESObjectREFR {
};

// stand-in: ScriptLocals (the variables of a running script)
class ScriptLocals {
public:
    uint8_t pad00[0x08];
    uint8_t m_flags;                    // 08
};

// stand-in: ProcessLists (the actors in each process level)
class ProcessLists {
public:
    uint8_t pad00[0xa0];
    BSTArray<ActorHandle>* m_allActorHandles;   // a0: the four process level arrays
};

extern ProcessLists* DAT_1458cee98;                 // the process lists

bool BSPointerHandleManagerInterface_GetSmartPointer(const ActorHandle& handle, Actor*& actor);    // looks up an actor by handle (adds a reference)
void Script_AddPendingDisabledReference(TESObjectREFR* ref, bool fade);  // disables a reference

inline Actor* LookupActor(const ActorHandle& handle)
{
    Actor* actor = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(handle, actor);
    return actor;
}

// src: string in the executable (console command table: DisableAllActors)
bool Cmd_DisableAllActors_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    Actor* self = dynamic_cast<Actor*>(thisObj);
    for (uint32_t level = 0; level < 4; ++level) {
        for (uint32_t i = 0; i < DAT_1458cee98->m_allActorHandles[level].size; ++i) {
            Actor* actor = LookupActor(DAT_1458cee98->m_allActorHandles[level][i]);
            if (actor) {
                if (actor != self && !actor->IsDisabled()) {
                    Script_AddPendingDisabledReference(actor, false);
                    locals->m_flags |= 1;
                }
                actor->m_handleRefObject.DecRefHandle();
            }
        }
    }
    return true;
}
}   // namespace f4m_1404f68b0

// @f4 0x1404f69d0
// Script::GetIsFormTypeFunction   tesscriptfunctions.cpp:4712
namespace f4m_1404f69e0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: TESForm (only the form type is used here)
class TESForm {
public:
    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: TESObjectREFR (only the base object is used here)
class TESObjectREFR : public TESForm {
public:
    uint8_t pad20[0xe0 - 0x20];
    TESForm* m_baseObject;              // e0
};

// stand-in: an entry of the form type table (indexed by form type)
struct FormTypeInfo {
    const char* m_name;                 // 00 (four-letter record name)
    uint8_t pad08[0x18 - 0x08];
};

extern FormTypeInfo DAT_1436d67d8[];                // the form type table

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: GetIsFormType)
bool Cmd_GetIsFormType_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    result = 0;
    char typeName[512] = "";
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, typeName))
        return false;

    if (!strcmp(DAT_1436d67d8[thisObj->m_baseObject->m_formType].m_name, typeName))
        result = 1.0f;
    if (Script_m_bSystemOutput)
        DAT_1458e0ae0->ConsoleLog_PrintLine("Get Is Form Type >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404f69e0

// @f4 0x1404f6bc0
// Script::PlaceAtMeFunction   tesscriptfunctions.cpp:4762
namespace f4m_1404f6bd0 {
struct ScriptParameters;
struct Script;
struct ScriptState;
struct BoundObject;

struct ReferenceCounter
{
    virtual void Dispose();
    virtual void Delete();
    long countAndFlags;

    void Release()
    {
        if ((_InterlockedDecrement(&countAndFlags) & 0x3ff) == 0)
            Delete();
    }
};

struct ObjectReference
{
    void* operations;
    void* sourceFile;
    uint32_t flags;
    uint32_t formId;
    uint16_t type;
    uint16_t loadState;
    uint32_t changeFlags;
    ReferenceCounter lifetime;
};

struct ReferenceHandle
{
    uint32_t value;
};

extern ObjectReference* pPlayer;

bool Script_ParseParameters(const ScriptParameters* parameters, const uint8_t* bytecode, uint32_t* offset,
    ObjectReference* subject, ObjectReference* caller, Script* script, ScriptState* state, ...);
ReferenceHandle* ScriptUtil_PlaceAtMeFunctionBase(ReferenceHandle* handle, ObjectReference* anchor, BoundObject* object,
    uint32_t count, uint32_t persist, uint32_t initiallyDisabled, float scale, bool preventActivation);
bool BSPointerHandleManagerInterface_GetSmartPointer_2(const ReferenceHandle* handle, ObjectReference** result);
void Script_PutNumericIDInFloat(const uint32_t* formId, uint32_t* result);

bool Script_PlaceAtMeFunction(const ScriptParameters* parameters, const uint8_t* bytecode, ObjectReference* subject,
    ObjectReference* caller, Script* script, ScriptState* state, uint32_t* result, uint32_t* offset)
{
    *result = 0;
    BoundObject* object = 0;
    uint32_t count = 1;
    uint32_t persist = 0;
    uint32_t initiallyDisabled = 0;
    uint32_t preventActivation = 0;
    if (!Script_ParseParameters(parameters, bytecode, offset, subject, caller, script, state,
        &object, &count, &persist, &initiallyDisabled, &preventActivation))
    {
        return false;
    }

    if (!subject)
        subject = pPlayer;
    ReferenceHandle handle;
    const ReferenceHandle* created = ScriptUtil_PlaceAtMeFunctionBase(&handle, subject, object, count, persist,
        initiallyDisabled, 1.0f, preventActivation != 0);
    ObjectReference* placed = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_2(created, &placed);
    ObjectReference* reference = placed;
    if (reference)
    {
        uint32_t formId = reference->formId;
        Script_PutNumericIDInFloat(&formId, result);
        reference->lifetime.Release();
    }
    return true;
}
}   // namespace f4m_1404f6bd0

// @f4 0x1404f7490
// Script::CopySaveGames   tesscriptfunctions.cpp:5287
namespace f4m_1404f74a0 {
extern "C" __declspec(dllimport) int _stricmp(const char*, const char*);

extern char DAT_142c4bb83[];
extern void* pSaveLoadManager;

bool Script_ParseParameters(void*, void*, void*, void*, void*, void*, void*, char*);
void BGSSaveLoadManager_CopySaveGames(void*, bool);

bool Script_CopySaveGames(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7, void* a8)
{
    char buf[512];
    char* dst = buf;
    const char* src = DAT_142c4bb83;
    char c;
    do
    {
        c = *src++;
        *dst++ = c;
    } while (c != 0);

    if (!Script_ParseParameters(a1, a2, a8, a3, a4, a5, a6, buf))
    {
        return false;
    }

    if (pSaveLoadManager)
    {
        if (_stricmp(buf, "ms") == 0)
        {
            BGSSaveLoadManager_CopySaveGames(pSaveLoadManager, true);
            return true;
        }
        BGSSaveLoadManager_CopySaveGames(pSaveLoadManager, false);
    }
    return true;
}
}   // namespace f4m_1404f74a0

// @f4 0x1404f7550
// Script::SexChange   tesscriptfunctions.cpp:5320
namespace f4m_1404f7560 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;
class BGSHeadPart;
class Actor;

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);  // parses the command's parameters

enum SEX {
    SEX_MALE = 0,
    SEX_FEMALE = 1
};

// stand-in: the scrap heap allocator of a BSScrapArray
class BSScrapArrayAllocator {
public:
    void* m_heap;                       // 00
    void* data;                         // 08
    uint32_t capacity;                  // 10
};

void BSTArrayBase_ctor(BSTArrayBase* array);            // BSTArrayBase constructor
void BSTArrayBase_dtor(BSTArrayBase* array);            // BSTArrayBase destructor
void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);  // frees a scrap array's block

// stand-in: BSScrapArray<BGSHeadPart*> (constructed and destroyed by hand, see BSTArray.h)
class HeadPartArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

// stand-in: TESActorBaseData
class TESActorBaseData {
public:
    void TESActorBaseData_SetFlagBit(uint32_t flag, bool set, bool arg3);    // sets an actor base flag
};

class TESRace;

void TESNPC_FillCharGenPresetList(TESRace* race, SEX sex, HeadPartArray& headParts);  // the default head parts of a race

// stand-in: TESNPC
class TESNPC {
public:
    SEX GetSex();
    void TESNPC_CopyHeadData(BGSHeadPart* headPart, bool arg2);
    void TESNPC_ClearHeadParts();
    void TESNPC_GenerateFlattenedHeadPartArray(HeadPartArray& headParts);
    void TESNPC_CopyHeadPartsFrom(HeadPartArray& headParts);
    void TESNPC_ResetFacialBoneValues();
    void TESNPC_FreeTintingData(bool arg);
    void TESNPC_ReplaceInvalidFacePresets(bool arg);

    uint8_t pad00[0x68];
    TESActorBaseData m_actorData;       // 68
    uint8_t pad69[0x1b8 - 0x69];
    TESRace* m_race;                    // 1b8
};

// stand-in: the loaded 3D data of a reference
class LoadedRefData {
public:
    virtual ~LoadedRefData();
    virtual void vf008();
    virtual void vf010();
    virtual void vf018();
    virtual void vf020();               // 20
};

// stand-in: AIProcess
class AIProcess {
public:
    void AIProcess_Set3DUpdateFlag(uint32_t flags);     // requests an update
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void vf008();
    virtual void vf010();
    virtual void vf018();
    virtual void vf020();
    virtual void vf028();
    virtual void vf030();
    virtual void vf038();
    virtual void vf040();
    virtual void vf048();
    virtual void vf050();
    virtual void vf058();
    virtual void vf060();
    virtual void vf068();
    virtual void vf070();
    virtual void vf078();
    virtual void vf080();
    virtual void vf088();
    virtual void vf090();
    virtual void vf098();
    virtual void vf0a0();
    virtual void vf0a8();
    virtual void vf0b0();
    virtual void vf0b8();
    virtual void vf0c0();
    virtual void vf0c8();
    virtual void vf0d0();
    virtual void vf0d8();
    virtual void vf0e0();
    virtual void vf0e8();
    virtual void vf0f0();
    virtual void vf0f8();
    virtual void vf100();
    virtual void vf108();
    virtual void vf110();
    virtual void vf118();
    virtual void vf120();
    virtual void vf128();
    virtual void vf130();
    virtual void vf138();
    virtual void vf140();
    virtual void vf148();
    virtual void vf150();
    virtual void vf158();
    virtual void vf160();
    virtual void vf168();
    virtual void vf170();
    virtual void vf178();
    virtual void vf180();
    virtual void vf188();
    virtual void vf190();
    virtual void vf198();
    virtual void vf1a0();
    virtual void vf1a8();
    virtual void vf1b0();
    virtual void vf1b8();
    virtual void vf1c0();
    virtual void vf1c8();
    virtual void vf1d0();
    virtual void vf1d8();
    virtual void vf1e0();
    virtual void vf1e8();
    virtual void vf1f0();
    virtual void vf1f8();
    virtual void vf200();
    virtual void vf208();
    virtual void vf210();
    virtual void vf218();
    virtual void vf220();
    virtual void vf228();
    virtual void vf230();
    virtual void vf238();
    virtual void vf240();
    virtual void vf248();
    virtual void vf250();
    virtual void vf258();
    virtual void vf260();
    virtual void vf268();
    virtual void vf270();
    virtual void vf278();
    virtual void vf280();
    virtual void vf288();
    virtual void vf290();
    virtual void vf298();
    virtual void vf2a0();
    virtual void vf2a8();
    virtual void vf2b0();
    virtual void vf2b8();
    virtual void vf2c0();
    virtual void vf2c8();
    virtual void vf2d0();
    virtual void vf2d8();
    virtual void vf2e0();
    virtual void vf2e8();
    virtual void vf2f0();
    virtual void vf2f8();
    virtual void vf300();
    virtual void vf308();
    virtual void vf310();
    virtual void vf318();
    virtual void vf320();
    virtual void vf328();
    virtual void vf330();
    virtual void vf338();
    virtual void vf340();
    virtual void vf348();
    virtual void vf350();
    virtual void vf358();
    virtual void vf360();
    virtual void vf368();
    virtual void vf370();
    virtual void vf378();
    virtual void vf380();
    virtual void vf388();
    virtual void vf390();
    virtual void vf398();
    virtual void vf3a0();
    virtual void vf3a8();
    virtual void vf3b0();
    virtual void vf3b8();
    virtual void vf3c0();
    virtual void vf3c8();
    virtual void vf3d0();
    virtual void vf3d8();
    virtual void vf3e0();
    virtual void vf3e8();
    virtual void vf3f0();
    virtual void vf3f8();
    virtual void vf400();
    virtual void vf408();
    virtual void vf410();
    virtual void vf418();
    virtual void vf420();
    virtual void vf428();
    virtual void vf430();
    virtual void vf438();
    virtual void vf440();
    virtual void vf448();
    virtual void vf450();
    virtual void vf458();
    virtual LoadedRefData* vf460();     // 460

    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
    uint8_t pad1b[0xe0 - 0x1b];
    TESNPC* m_baseForm;                 // e0
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    SEX Actor_GetSex();                // the actor's sex
    void Actor_Reset3D(uint32_t arg1, uint32_t arg2, bool arg3, uint32_t arg4);   // resets the actor's 3D

    uint8_t pade8[0x300 - 0xe8];
    AIProcess* m_currentProcess;        // 300
};

// stand-in: PlayerCharacter
class PlayerCharacter : public Actor {
};

extern PlayerCharacter* pPlayer;              // the player
extern Actor* TESObjectREFR_pPlayerRefr;

// src: string in the executable (console command table: SexChange)
bool Cmd_SexChange_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    int32_t sex = -1;
    uint32_t resetHead = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &sex, &resetHead))
        return false;
    Actor* actor = pPlayer;
    if (thisObj && thisObj->AsActor())
        actor = (Actor*)thisObj;
    if (actor && actor->Actor_GetSex() != sex) {
        TESNPC* npc = actor->m_baseForm;
        SEX newSex = SEX_MALE;
        LoadedRefData* loaded = actor->vf460();
        if (loaded)
            loaded->vf020();
        if (sex == -1) {
            if (actor->Actor_GetSex() == SEX_MALE)
                newSex = SEX_FEMALE;
        } else if (sex == SEX_FEMALE) {
            newSex = SEX_FEMALE;
        }
        npc->m_actorData.TESActorBaseData_SetFlagBit(1, newSex == SEX_FEMALE, true);
        HeadPartArray headParts;
        if (actor == TESObjectREFR_pPlayerRefr && resetHead) {
            headParts.m_heap = 0;
            headParts.data = 0;
            headParts.capacity = 0;
            BSTArrayBase_ctor(&headParts);
            TESRace* race = npc->m_race;
            TESNPC_FillCharGenPresetList(race, npc->GetSex(), headParts);
            npc->TESNPC_CopyHeadData(*(BGSHeadPart**)headParts.data, true);
            if (headParts.data) {
                BSScrapArrayAllocator_Deallocate(&headParts);
                headParts.size = 0;
            }
            BSTArrayBase_dtor(&headParts);
        } else {
            npc->TESNPC_ClearHeadParts();
            headParts.m_heap = 0;
            headParts.data = 0;
            headParts.capacity = 0;
            BSTArrayBase_ctor(&headParts);
            npc->TESNPC_GenerateFlattenedHeadPartArray(headParts);
            npc->TESNPC_CopyHeadPartsFrom(headParts);
            if (headParts.data) {
                BSScrapArrayAllocator_Deallocate(&headParts);
                headParts.size = 0;
            }
            BSTArrayBase_dtor(&headParts);
        }
        npc->TESNPC_ResetFacialBoneValues();
        npc->TESNPC_FreeTintingData(false);
        npc->TESNPC_ReplaceInvalidFacePresets(false);
        if (actor->m_currentProcess)
            actor->m_currentProcess->AIProcess_Set3DUpdateFlag(0x20);
        actor->Actor_Reset3D(0, 0, true, 0);
    }
    return true;
}
}   // namespace f4m_1404f7560

// @f4 0x1404f7780
// Script::SetLastExtDoorActivated   tesscriptfunctions.cpp:17586
namespace f4m_1404f7790 {
// The console command's argument parser.  src: reasoned name
extern "C" bool Script_ParseParameters(void* a1, void* a2, void* a3, void* a4,
                              void* a5, void* a6, void* a7, void* a8);

// Reads the current value of the argument.  src: reasoned name
extern "C" void BSPointerHandleManagerInterface_CreateHandle(uint32_t* pValue, void* pArgument);

// Applies the value to the target.  src: reasoned name
extern "C" void AIProcess_SetDoorActivated(void* pTarget, uint32_t* pValue, bool bFlag);

// The default value used when the argument has no explicit one.
// src: reasoned name
extern "C" uint32_t BSUntypedPointerHandle_hNull;

// The object holding the target at +0x300.  src: reasoned name
struct TargetHolder {
    uint8_t pad000[0x300];
    void* m_pTarget;   // +0x300
};
extern "C" TargetHolder* pPlayer;

// Console handler: sets the requested value on the target.
// src: reasoned name
bool Script_SetLastExtDoorActivated(void* a1, void* a2, void* a3, void* a4,
                   void* a5, void* a6, void* a7, void* a8)
{
    void* pArgument = NULL;
    if (!Script_ParseParameters(a1, a2, a8, a3, a4, a5, a6, &pArgument))
        return false;

    uint32_t uiValue;
    if (pArgument != NULL &&
        (*(uint32_t*)((char*)pArgument + 0x28) & 0x3ff) == 0)
        uiValue = BSUntypedPointerHandle_hNull;
    else
        BSPointerHandleManagerInterface_CreateHandle(&uiValue, pArgument);

    AIProcess_SetDoorActivated(pPlayer->m_pTarget, &uiValue, false);
    return true;
}
}   // namespace f4m_1404f7790

// @f4 0x1404f7a80
// Script::SameFactionAsPC   tesscriptfunctions.cpp:5541
namespace f4m_1404f7a90 {
void ConditionCheckParams_ctor(void* buffer, uint64_t value);
void Script_SameFactionConditionFunction(void* buffer, uint64_t source, uint64_t index, uint64_t result);

extern uint64_t pPlayer;

void Script_SameFactionAsPC(uint64_t object, uint64_t count, uint64_t value, uint64_t index, uint64_t flags, uint64_t mode, uint64_t result)
{
    uint8_t buffer[0x70];
    uint64_t source = pPlayer;
    ConditionCheckParams_ctor(buffer, value);
    Script_SameFactionConditionFunction(buffer, source, 0, result);
}
}   // namespace f4m_1404f7a90

// @f4 0x1404f7ad0
// Script::SameRaceAsPC   tesscriptfunctions.cpp:5563
namespace f4m_1404f7ae0 {
void ConditionCheckParams_ctor(void* buffer, uint64_t value);
void Script_SameRaceConditionFunction(void* buffer, uint64_t source, uint64_t index, uint64_t result);

extern uint64_t pPlayer;

void Script_SameRaceAsPC(uint64_t object, uint64_t count, uint64_t value, uint64_t index, uint64_t flags, uint64_t mode, uint64_t result)
{
    uint8_t buffer[0x70];
    uint64_t source = pPlayer;
    ConditionCheckParams_ctor(buffer, value);
    Script_SameRaceConditionFunction(buffer, source, 0, result);
}
}   // namespace f4m_1404f7ae0

// @f4 0x1404f7b20
// Script::SameSexAsPC   tesscriptfunctions.cpp:5585
namespace f4m_1404f7b30 {
void ConditionCheckParams_ctor(void* buffer, uint64_t value);
void Script_SameSexConditionFunction(void* buffer, uint64_t source, uint64_t index, uint64_t result);

extern uint64_t pPlayer;

void Script_SameSexAsPC(uint64_t object, uint64_t count, uint64_t value, uint64_t index, uint64_t flags, uint64_t mode, uint64_t result)
{
    uint8_t buffer[0x70];
    uint64_t source = pPlayer;
    ConditionCheckParams_ctor(buffer, value);
    Script_SameSexConditionFunction(buffer, source, 0, result);
}
}   // namespace f4m_1404f7b30

// @f4 0x1404f8480
// Script::SetNoBleedoutRecoveryFunction   tesscriptfunctions.cpp:19537
namespace f4m_1404f8490 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    void Actor_SetNoBleedoutRecovery(bool noRecovery);    // sets whether the actor recovers from bleedout
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetNoBleedoutRecovery)
bool Cmd_SetNoBleedoutRecovery_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    Actor* actor = thisObj ? thisObj->AsActor() : 0;
    int32_t noRecovery = 0;
    if (actor && Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals,
            &noRecovery)) {
        actor->Actor_SetNoBleedoutRecovery(noRecovery != 0);
        return true;
    }
    return false;
}
}   // namespace f4m_1404f8490

// @f4 0x1404f85d0
// Script::IsCastingFunction   tesscriptfunctions.cpp:21882
namespace f4m_1404f85e0 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;

// stand-in: what a condition function is evaluated on
struct ConditionCheckParams {
    void ConditionCheckParams_ctor(TESObjectREFR* subject);     // the constructor: subject reference, no target
    void ConditionCheckParams_ctor_2();                           // the constructor: no subject or target

    uint8_t data[0x70];
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool Script_IsCastingConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);   // the condition (IsCasting)

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsCasting)
bool Cmd_IsCasting_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(thisObj);
    const bool casting = Script_IsCastingConditionFunction(params, locals, 0, result);
    if (Script_m_bSystemOutput)
        DAT_1458e0ae0->ConsoleLog_PrintLine("Actor %s casting.", casting ? "is" : "is not");
    return casting;
}
}   // namespace f4m_1404f85e0

// @f4 0x1404f8780
// Script::GetStageDone   tesscriptfunctions.cpp:6147
namespace f4m_1404f8790 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;
class TESQuest;

// stand-in: what a condition function is evaluated on
struct ConditionCheckParams {
    void ConditionCheckParams_ctor(TESObjectREFR* subject);     // the constructor: subject reference, no target

    uint8_t data[0x70];
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool Script_GetStageDoneConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);   // the condition (GetStageDone)

// src: string in the executable (console command table: GetStageDone)
bool Cmd_GetStageDone_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESQuest* quest = 0;
    int32_t stage = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &quest, &stage))
        return false;

    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(thisObj);
    return Script_GetStageDoneConditionFunction(params, quest, (void*)(intptr_t)stage, result);
}
}   // namespace f4m_1404f8790

// @f4 0x1404f8820
// Script::StartQuestFunction   tesscriptfunctions.cpp:6223
namespace f4m_1404f8830 {
struct Localm10;
struct Type1_0;
struct Localm18;

struct Localm10
{
	Type1_0* p0;
};

struct Type1_0
{
	char pad00[0xf8];
	unsigned int uf8;
};

struct Localm18
{
	unsigned char u0;
};

unsigned char Script_ParseParameters(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, void*);
unsigned __int64 TESQuest_EnsureQuestStarted(Type1_0*, void*, unsigned char);

unsigned char Script_StartQuestFunction(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, void*, unsigned __int64 auiArg7)
{
	Localm18 kLocalm18;
	Localm10 kLocalm10;
	kLocalm10.p0 = 0;
	unsigned char r0 = Script_ParseParameters(auiArg0, auiArg1, auiArg7, auiArg2, auiArg3, auiArg4, auiArg5, &kLocalm10);
	if (!(unsigned char)r0)
	{
	return (unsigned char)r0;
	}
	Type1_0* v0 = (Type1_0*)kLocalm10.p0;
	unsigned __int64 v2;
	v2 = r0;
	if (v0)
	{
	unsigned __int64 v1;
	v1 = r0;
	if (v0->uf8 == 0xffffffff)
	{
	kLocalm18.u0 = 0;
	unsigned __int64 r1 = TESQuest_EnsureQuestStarted(v0, &kLocalm18, 1);
	v1 = r1;
	}
	v2 = v1;
	}
	return 1;
}
}   // namespace f4m_1404f8830

// @f4 0x1404f88b0
// Script::StopQuestFunction   tesscriptfunctions.cpp:6262
namespace f4m_1404f88c0 {
struct ScriptParameter;
struct Script;
struct ScriptLocals;

struct ObjectReference
{
    bool NeedsUpdate() const
    {
        const size_t updateFlagsOffset = 0xf4;
        const uint8_t* record = reinterpret_cast<const uint8_t*>(this);
        return (record[updateFlagsOffset] & 1) != 0;
    }
};

bool Script_ParseParameters(const ScriptParameter* parameters, const char* bytecode, uint32_t* offset,
                   ObjectReference* subject, ObjectReference* container, Script* script,
                   ScriptLocals* locals, ObjectReference** target);
void TESQuest_SetEnabled(ObjectReference* target, bool needsUpdate);

bool Script_StopQuestFunction(const ScriptParameter* parameters, const char* bytecode,
                   ObjectReference* subject, ObjectReference* container, Script* script,
                   ScriptLocals* locals, double*, uint32_t* offset)
{
    ObjectReference* target = 0;
    if (!Script_ParseParameters(parameters, bytecode, offset, subject, container, script, locals, &target))
        return false;

    if (target && target->NeedsUpdate())
        TESQuest_SetEnabled(target, false);
    return true;
}
}   // namespace f4m_1404f88c0

// @f4 0x1404f8930
// Script::SetStageFunction   tesscriptfunctions.cpp:6176
namespace f4m_1404f8940 {
struct SCRIPT_PARAMETER;
class ScriptLocals;
class TESObjectREFR;
class BSFixedString;

// echo script results to the console (per thread)
extern __declspec(thread) bool Script_m_bSystemOutput;

class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* DAT_1458e0ae0;

// "SetStage ignored - please start the game or go into a cell first"
extern const char DAT_142c9ab10[];

// set once a game is running (a save loaded or a cell entered)
extern bool Main_bGameSystemsShouldUpdate;

class TESQuest
{
public:
    char pad00[0xf4];
    uint8_t ucFlags;      // +0xf4, bit 0: start game enabled
    char padf5[3];
    int32_t iInstanceID;  // +0xf8
};

namespace REFREventCallbacks
{
    class IEventCallback
    {
    public:
        virtual ~IEventCallback();
        volatile long lRefCount;
    };
}

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class R = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p && _InterlockedDecrement((long*)&p->lRefCount) == 0)
            delete p;
    }
    T* pObject;
};

// the std::_Func_base of a BSTThreadScrapFunction<void(BSFixedString&)>
class __declspec(novtable) ScrapFunctionImplBase
{
public:
    virtual ScrapFunctionImplBase* _Copy(void* apWhere);
    virtual ScrapFunctionImplBase* _Move(void* apWhere);
    virtual void _Do_call(BSFixedString& arString);
    virtual const void* _Target_type() const;
    virtual void _Delete_this(bool abDeallocate);
};

// vftable of the _Func_impl holding SetStageFunction's lambda
extern const void* const DAT_142c9bd88[];

template <class T>
class BSTThreadScrapSTLAllocator
{
public:
    BSTThreadScrapSTLAllocator() {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    template <class U>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&)
    {
    }
    ~BSTThreadScrapSTLAllocator() {}

    T* allocate(size_t auiCount);
};

// SetStageFunction's lambda (captures nothing)
struct SetStageLambda
{
};

class __declspec(novtable) Lambdafad6a62dFuncImpl : public ScrapFunctionImplBase
{
public:
    Lambdafad6a62dFuncImpl(const SetStageLambda&) { *(const void**)this = DAT_142c9bd88; }
    Lambdafad6a62dFuncImpl(const SetStageLambda&, const BSTThreadScrapSTLAllocator<void>&) { *(const void**)this = DAT_142c9bd88; }
};

template <class F>
class BSTThreadScrapFunction;

template <>
class BSTThreadScrapFunction<void(BSFixedString&)>
{
public:
    template <class _Fx>
    explicit BSTThreadScrapFunction(_Fx _Func)
    {
        _Reset_alloc(_Func, BSTThreadScrapSTLAllocator<void>());
    }
    ~BSTThreadScrapFunction()
    {
        if (_Impl)
            _Impl->_Delete_this(!_Local());
    }
    template <class _Fty, class _Alloc>
    void _Reset_alloc(const _Fty& _Val, _Alloc _Ax)
    {
        _Do_alloc(_Val, _Ax);
    }
    template <class _Fty, class _Alloc>
    void _Do_alloc(const _Fty& _Val, _Alloc _Ax)
    {
        void* _Vptr = 0;
        Lambdafad6a62dFuncImpl* _Ptr = 0;
        if (sizeof(Lambdafad6a62dFuncImpl) <= sizeof(_Space))
        {
            _Vptr = &_Space;
            _Ptr = ::new (_Vptr) Lambdafad6a62dFuncImpl(_Val);
        }
        else
        {
            BSTThreadScrapSTLAllocator<Lambdafad6a62dFuncImpl> _Al = _Ax;
            _Vptr = _Al.allocate(1);
            _Ptr = ::new (_Vptr) Lambdafad6a62dFuncImpl(_Val, _Al);
        }
        _Impl = _Ptr;
    }
    bool _Local() const { return (const void*)_Impl == (const void*)&_Space; }

    union
    {
        void* _Pfnalign;
        char _Alias[24];
    } _Space;
    ScrapFunctionImplBase* _Impl;
};

class GameVM
{
public:
    void SetQuestStage(const TESQuest* apQuest, uint16_t ausStage, const BSTSmartPointer<REFREventCallbacks::IEventCallback>& arspCallback, const BSTThreadScrapFunction<void(BSFixedString&)>& arFunctor);
};

extern GameVM* DAT_1458d3308;

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, uint32_t& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool SetStageFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset) throw();
};

// src: PC_PDB_2019 0x1404f8940
bool Script::SetStageFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset) throw()
{
    *(uint32_t*)&afReturnValue = 0;
    TESQuest* pquest = 0;
    int stageIndex = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pquest, &stageIndex))
        return false;
    if (!pquest || (pquest->ucFlags & 1) || pquest->iInstanceID == -1)
    {
        if (!Main_bGameSystemsShouldUpdate)
        {
            pquest = 0;
            if (Script_m_bSystemOutput)
                DAT_1458e0ae0->PrintLine(DAT_142c9ab10);
        }
        if (pquest)
            DAT_1458d3308->SetQuestStage(pquest, (uint16_t)stageIndex, BSTSmartPointer<REFREventCallbacks::IEventCallback>(), BSTThreadScrapFunction<void(BSFixedString&)>(SetStageLambda()));
    }
    return true;
}
}   // namespace f4m_1404f8940

// @f4 0x1404f8aa0
// Script::UpdateQuestInstanceGlobalFunction   tesscriptfunctions.cpp:22155
namespace f4m_1404f8ab0 {
class BGSQuestInstanceText;

// src: RTTI; layout verified from TESGlobal::Load (0x1404df030) and TESGlobal::GetTextForParsedSubTag (0x1404df220).
class TESGlobal : public TESForm
{
public:
    float GetValue() const { return fValue; }

    char* pFormEditorID;          // 0x20 (BSStringT::pData)
    uint16_t sFormEditorIDLen;    // 0x28
    uint16_t sFormEditorIDMaxLen; // 0x2a
    uint32_t pad2C;               // 0x2c
    float fValue;                 // 0x30
};

// src: PC_PDB_2019 0x1405d96c0 (TESQuest::UpdateCurrentInstanceGlobal and TESQuest layout).
class TESQuest : public TESForm
{
public:
    // src: PC_PDB_2019 0x1405d96c0
    bool UpdateCurrentInstanceGlobal(TESGlobal* apGlobal);
    unsigned int GetCurrentInstanceID() const { return uiCurrentInstanceID; }

    unsigned int uiLastVisitorID;                                      // 0x20 (BGSStoryManagerTreeForm)
    unsigned int pad24;                                                // 0x24
    void* pFullNameVftable;                                            // 0x28 (TESFullName / BaseFormComponent)
    BSFixedString cFullName;                                           // 0x30 (TESFullName)
    BSTArray<BGSQuestInstanceText*, BSTArrayHeapAllocator> InstanceDataA; // 0x38
    unsigned int uiCurrentInstanceID;                                  // 0x50
};

// src: PC_PDB_2019 0x141262e90 (ConsoleLog::PrintLine)
class ConsoleLog : public BSTSingletonSDM<ConsoleLog, BSTSingletonSDMOpStaticBuffer>
{
public:
    // src: PC_PDB_2019 0x141262e90
    void PrintLine(const char* apFormat, ...);
    static ConsoleLog* QInstance();
};

extern ConsoleLog* DAT_1458e0ae0;             // src: PC_PDB_2019, ConsoleLog::pinstanceS
extern __declspec(thread) bool Script_m_bSystemOutput; // src: reasoned, per-thread console mode flag

inline ConsoleLog* ConsoleLog::QInstance()
{
    return DAT_1458e0ae0;
}

// src: PC_PDB_2019 0x1404e37d0, 0x1404f8ab0
class Script : public TESForm
{
public:
    // src: PC_PDB_2019 0x1404e37d0
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
        unsigned int& arOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
        Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool UpdateQuestInstanceGlobalFunction(const SCRIPT_PARAMETER* apParameters,
        const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
        Script* apScript, ScriptLocals* apScriptLocals, float& arReturnValue, unsigned int& arOffset);
};

// src: PC_PDB_2019 0x1404f8ab0
bool Script::UpdateQuestInstanceGlobalFunction(const SCRIPT_PARAMETER* apParameters,
    const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
    Script* apScript, ScriptLocals* apScriptLocals, float& arReturnValue, unsigned int& arOffset)
{
    arReturnValue = 0.0f;
    TESQuest* pquest = nullptr;
    TESGlobal* pglobal = nullptr;
    bool bRet = true;
    if (!ParseParameters(apParameters, apCompiledParams, arOffset, apRefObject, apContainer,
            apScript, apScriptLocals, &pquest, &pglobal))
    {
        bRet = false;
    }
    else
    {
        if (pquest && pquest->UpdateCurrentInstanceGlobal(pglobal))
        {
            arReturnValue = 1.0f;
            if (Script_m_bSystemOutput)
            {
                ConsoleLog::QInstance()->PrintLine("%s[%u].%s >> %.02f",
                    pquest->GetFormEditorID(), pquest->GetCurrentInstanceID(),
                    pglobal->GetFormEditorID(), pglobal->GetValue());
            }
        }
        else if (Script_m_bSystemOutput)
        {
            ConsoleLog::QInstance()->PrintLine("UpdateQuestInstanceGlobal >> FAILED");
        }
    }
    return bRet;
}
}   // namespace f4m_1404f8ab0

// @f4 0x1404f9220
// Script::GetInCellParam   tesscriptfunctions.cpp:6653
namespace f4m_1404f9230 {
bool Script_ParseParameters(void* a, void* b, void* h, void* c, void* d, void* e, void* f, ...);

struct QueryBuilder {
    uint8_t unk00[0x70];
};

void ConditionCheckParams_ctor(QueryBuilder* builder, void* c);
bool Script_GetInCellConditionFunction(QueryBuilder* builder, void* second, void* first, void* g);

// Runs the lookup and then the query built for c.
bool Script_GetInCellParam(void* a, void* b, void* c, void* d, void* e, void* f, void* g, void* h) {
    void* first = 0;
    void* second = 0;
    if (!Script_ParseParameters(a, b, h, c, d, e, f, &second, &first)) {
        return false;
    }
    QueryBuilder builder;
    ConditionCheckParams_ctor(&builder, c);
    return Script_GetInCellConditionFunction(&builder, second, first, g);
}
}   // namespace f4m_1404f9230

// @f4 0x1404f95c0
// Script::GetIsCreatureType   tesscriptfunctions.cpp:6819
namespace f4m_1404f95d0 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;

// stand-in: what a condition function is evaluated on
struct ConditionCheckParams {
    void ConditionCheckParams_ctor(TESObjectREFR* subject);     // the constructor: subject reference, no target
    void ConditionCheckParams_ctor_2();                           // the constructor: no subject or target

    uint8_t data[0x70];
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool Script_GetIsCreatureTypeConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);   // the condition (GetIsCreatureType)

// src: string in the executable (console command table: GetIsCreatureType)
bool Cmd_GetIsCreatureType_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    int32_t type = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &type))
        return false;
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(thisObj);
    return Script_GetIsCreatureTypeConditionFunction(params, (void*)(intptr_t)type, 0, result);
}
}   // namespace f4m_1404f95d0

// @f4 0x1404f9650
// Script::GetIsSex   tesscriptfunctions.cpp:6847
namespace f4m_1404f9660 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;

// stand-in: what a condition function is evaluated on
struct ConditionCheckParams {
    void ConditionCheckParams_ctor(TESObjectREFR* subject);     // the constructor: subject reference, no target
    void ConditionCheckParams_ctor_2();                           // the constructor: no subject or target

    uint8_t data[0x70];
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool Script_GetIsSexConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);   // the condition (GetIsSex)

// src: string in the executable (console command table: GetIsSex)
bool Cmd_GetIsSex_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    int32_t sex;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &sex))
        return false;
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(thisObj);
    return Script_GetIsSexConditionFunction(params, (void*)(intptr_t)sex, 0, result);
}
}   // namespace f4m_1404f9660

// @f4 0x1404f9940
// Script::GetIsUsedItemType   tesscriptfunctions.cpp:7027
namespace f4m_1404f9950 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;

// stand-in: what a condition function is evaluated on
struct ConditionCheckParams {
    void ConditionCheckParams_ctor(TESObjectREFR* subject);     // the constructor: subject reference, no target
    void ConditionCheckParams_ctor_2();                           // the constructor: no subject or target

    uint8_t data[0x70];
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool Script_GetIsUsedItemTypeConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);   // the condition (GetIsUsedItemType)

// src: string in the executable (console command table: GetIsUsedItemType)
bool Cmd_GetIsUsedItemType_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    uint8_t type;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &type))
        return false;
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(thisObj);
    return Script_GetIsUsedItemTypeConditionFunction(params, (void*)(uintptr_t)type, 0, result);
}
}   // namespace f4m_1404f9950

// @f4 0x1404f9bb0
// Script::SetFactionRank   tesscriptfunctions.cpp:7109
namespace f4m_1404f9bc0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESFaction;

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    void Actor_SetFactionRank(TESFaction* faction, int8_t rank);              // sets the rank, joining if needed
};

extern Actor* pPlayer;                        // the player

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetFactionRank)
bool Cmd_SetFactionRank_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESFaction* faction = 0;
    int32_t rank = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &faction, &rank))
        return false;

    result = 0;
    Actor* actor = dynamic_cast<Actor*>(thisObj);
    if (actor && faction)
        actor->Actor_SetFactionRank(faction, (int8_t)rank);
    return true;
}
}   // namespace f4m_1404f9bc0

// @f4 0x1404f9c70
// Script::ModFactionRank   tesscriptfunctions.cpp:7141
namespace f4m_1404f9c80 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESFaction;

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    void Actor_ModFactionRank(TESFaction* faction, int8_t change, bool isPlayer);  // changes the rank by an amount
};

extern Actor* pPlayer;                        // the player

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: ModFactionRank)
bool Cmd_ModFactionRank_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESFaction* faction = 0;
    int32_t rank = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &faction, &rank))
        return false;

    result = 0;
    Actor* actor = dynamic_cast<Actor*>(thisObj);
    if (actor && faction)
        actor->Actor_ModFactionRank(faction, (int8_t)rank, actor == pPlayer);
    return true;
}
}   // namespace f4m_1404f9c80

// @f4 0x1404f9d40
// Script::GetFactionReaction   tesscriptfunctions.cpp:7173
namespace f4m_1404f9d50 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;

// stand-in: TESForm (polymorphic; only the vtable is used here)
class TESForm {
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// stand-in: TESFullName (only the name getter is used here)
class TESFullName {
public:
    virtual ~TESFullName();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual const char* GetFullName();  // 40
};

// stand-in: TESFaction (its TESFullName follows TESForm)
class TESFaction : public TESForm, public TESFullName {
public:
    int32_t TESFaction_GetFactionReaction(TESFaction* other);   // the reaction of this faction to another
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: GetFactionReaction)
bool Cmd_GetFactionReaction_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    result = 0;
    TESFaction* faction = 0;
    TESFaction* other = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &faction, &other))
        return false;
    if (faction && other) {
        const float reaction = (float)faction->TESFaction_GetFactionReaction(other);
        result = reaction;
        if (Script_m_bSystemOutput) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->ConsoleLog_PrintLine("%.20s reaction to %.20s is %.1f", faction->GetFullName(), other->GetFullName(), reaction);
        }
    }
    return true;
}
}   // namespace f4m_1404f9d50

// @f4 0x1404fa1c0
// Script::AddMarkerToMap   tesscriptfunctions.cpp:7498
namespace f4m_1404fa1d0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: MapMarkerData (the map marker extra data of a reference)
class MapMarkerData {
public:
    bool MapMarkerData_GetVisible();               // whether the marker is shown on the map
    void MapMarkerData_SetVisible(bool visible);   // shows or hides the marker on the map
    bool MapMarkerData_GetTravelLoc();               // whether the player can fast travel to the marker
    void MapMarkerData_SetTravelLoc(bool canTravel); // allows or forbids fast travel to the marker
    const char* MapMarkerData_GetLocationName();        // the marker's name
};

// stand-in: ObjectRefHandle (returned through memory, so it is not a plain struct)
struct ObjectRefHandle {
    ObjectRefHandle();

    uint32_t m_handle;
};

// stand-in: TESObjectREFR (virtuals up to AddChange)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void vf008(); virtual void vf010(); virtual void vf018(); virtual void vf020();
    virtual void vf028(); virtual void vf030(); virtual void vf038(); virtual void vf040();
    virtual void vf048(); virtual void vf050(); virtual void vf058(); virtual void vf060();
    virtual void AddChange(uint32_t changeFlags);   // 68

    MapMarkerData* TESObjectREFR_GetMapMarkerData();     // the reference's map marker data
    ObjectRefHandle TESObjectREFR_GetHandle();    // a handle to the reference
};

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
void SendHUDMessage_ShowHUDMessage(const char* message, const char* sound, bool a3, bool a4);   // shows a HUD message
void TravelMarkerStateChange_NotifyOfChange(const ObjectRefHandle& marker, MapMarkerData* data, uint32_t a3, bool changed);   // reports the marker change

extern const char* DAT_14372f560;       // the format of the "marker added" message

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: AddToMap)
bool Cmd_AddToMap_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    bool changed = false;
    TESObjectREFR* marker = 0;
    uint32_t canTravel = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &marker, &canTravel))
        return false;
    if (marker && marker->TESObjectREFR_GetMapMarkerData()) {
        if (!marker->TESObjectREFR_GetMapMarkerData()->MapMarkerData_GetVisible())
            changed = true;
        marker->TESObjectREFR_GetMapMarkerData()->MapMarkerData_SetVisible(true);
        marker->AddChange(0x80000000);
        if (canTravel) {
            if (!marker->TESObjectREFR_GetMapMarkerData()->MapMarkerData_GetTravelLoc())
                changed = true;
            marker->TESObjectREFR_GetMapMarkerData()->MapMarkerData_SetTravelLoc(true);
        }
        if (changed) {
            char message[260];
            const char* format = DAT_14372f560;
            FormatTextBuffer(message, sizeof(message), format, marker->TESObjectREFR_GetMapMarkerData()->MapMarkerData_GetLocationName());
            SendHUDMessage_ShowHUDMessage(message, 0, true, true);
            TravelMarkerStateChange_NotifyOfChange(marker->TESObjectREFR_GetHandle(), marker->TESObjectREFR_GetMapMarkerData(), 0, changed);
        }
    }
    result = 1.0f;
    return true;
}
}   // namespace f4m_1404fa1d0

// @f4 0x1404fa360
// Script::StartConversation   tesscriptfunctions.cpp:7544
namespace f4m_1404fa370 {
// Starts a dialogue-style interaction between two references once the target query succeeds.

class ActorState {
public:
    virtual void Unk_000();
    virtual void Unk_001();
    virtual void Unk_002();
    virtual void Unk_003();
    virtual void Unk_004();
    virtual void Unk_005();
    virtual void Unk_006();
    virtual void Unk_007();
    virtual void Unk_008();
    virtual void Unk_009();
    virtual void Unk_00A();
    virtual void Unk_00B();
    virtual void Unk_00C();
    virtual void Unk_00D();
    virtual void Unk_00E();
    virtual void Unk_00F();
    virtual void Unk_010();
    virtual void Unk_011();
    virtual void Unk_012();
    virtual void Unk_013();
    virtual void Unk_014();
    virtual void Unk_015();
    virtual void Unk_016();
    virtual void Unk_017();
    virtual void Unk_018();
    virtual void Unk_019();
    virtual void Unk_01A();
    virtual void Unk_01B();
    virtual void Unk_01C();
    virtual void Unk_01D();
    virtual void Unk_01E();
    virtual void Unk_01F();
    virtual void Unk_020();
    virtual void Unk_021();
    virtual void Unk_022();
    virtual void Unk_023();
    virtual int GetLifeState();  // 120
};

class TESObjectREFR {
public:
    virtual void Unk_000();
    virtual void Unk_001();
    virtual void Unk_002();
    virtual void Unk_003();
    virtual void Unk_004();
    virtual void Unk_005();
    virtual void Unk_006();
    virtual void Unk_007();
    virtual void Unk_008();
    virtual void Unk_009();
    virtual void Unk_00A();
    virtual void Unk_00B();
    virtual void Unk_00C();
    virtual void Unk_00D();
    virtual void Unk_00E();
    virtual void Unk_00F();
    virtual void Unk_010();
    virtual void Unk_011();
    virtual void Unk_012();
    virtual void Unk_013();
    virtual void Unk_014();
    virtual void Unk_015();
    virtual void Unk_016();
    virtual void Unk_017();
    virtual void Unk_018();
    virtual void Unk_019();
    virtual void Unk_01A();
    virtual void Unk_01B();
    virtual void Unk_01C();
    virtual void Unk_01D();
    virtual void Unk_01E();
    virtual void Unk_01F();
    virtual void Unk_020();
    virtual void Unk_021();
    virtual void Unk_022();
    virtual void Unk_023();
    virtual void Unk_024();
    virtual void Unk_025();
    virtual void Unk_026();
    virtual void Unk_027();
    virtual void Unk_028();
    virtual void Unk_029();
    virtual void Unk_02A();
    virtual void Unk_02B();
    virtual void Unk_02C();
    virtual void Unk_02D();
    virtual void Unk_02E();
    virtual void Unk_02F();
    virtual void Unk_030();
    virtual void Unk_031();
    virtual void Unk_032();
    virtual void Unk_033();
    virtual void Unk_034();
    virtual void Unk_035();
    virtual void Unk_036();
    virtual void Unk_037();
    virtual void Unk_038();
    virtual void Unk_039();
    virtual void Unk_03A();
    virtual void Unk_03B();
    virtual void Unk_03C();
    virtual void Unk_03D();
    virtual void Unk_03E();
    virtual void Unk_03F();
    virtual void Unk_040();
    virtual void Unk_041();
    virtual void Unk_042();
    virtual void Unk_043();
    virtual void Unk_044();
    virtual void Unk_045();
    virtual void Unk_046();
    virtual void Unk_047();
    virtual void Unk_048();
    virtual void Unk_049();
    virtual void Unk_04A();
    virtual void Unk_04B();
    virtual void Unk_04C();
    virtual void Unk_04D();
    virtual void Unk_04E();
    virtual void Unk_04F();
    virtual void Unk_050();
    virtual void Unk_051();
    virtual void Unk_052();
    virtual void Unk_053();
    virtual void Unk_054();
    virtual void Unk_055();
    virtual void Unk_056();
    virtual void Unk_057();
    virtual void Unk_058();
    virtual void Unk_059();
    virtual void Unk_05A();
    virtual void Unk_05B();
    virtual void Unk_05C();
    virtual void Unk_05D();
    virtual void Unk_05E();
    virtual void Unk_05F();
    virtual void Unk_060();
    virtual void Unk_061();
    virtual void Unk_062();
    virtual void Unk_063();
    virtual void Unk_064();
    virtual void Unk_065();
    virtual void Unk_066();
    virtual void Unk_067();
    virtual void Unk_068();
    virtual void Unk_069();
    virtual void Unk_06A();
    virtual void Unk_06B();
    virtual void Unk_06C();
    virtual void Unk_06D();
    virtual void Unk_06E();
    virtual void Unk_06F();
    virtual void Unk_070();
    virtual void Unk_071();
    virtual void Unk_072();
    virtual void Unk_073();
    virtual void Unk_074();
    virtual void Unk_075();
    virtual void Unk_076();
    virtual void Unk_077();
    virtual void Unk_078();
    virtual void Unk_079();
    virtual void Unk_07A();
    virtual void Unk_07B();
    virtual void Unk_07C();
    virtual void Unk_07D();
    virtual void Unk_07E();
    virtual void Unk_07F();
    virtual void Unk_080();
    virtual void Unk_081();
    virtual void Unk_082();
    virtual void Unk_083();
    virtual void Unk_084();
    virtual void Unk_085();
    virtual void Unk_086();
    virtual void Unk_087();
    virtual void Unk_088();
    virtual void Unk_089();
    virtual void Unk_08A();
    virtual void Unk_08B();
    virtual void Unk_08C();
    virtual void Unk_08D();
    virtual void Unk_08E();
    virtual void Unk_08F();
    virtual void Unk_090();
    virtual void Unk_091();
    virtual void Unk_092();
    virtual void Unk_093();
    virtual void Unk_094();
    virtual void Unk_095();
    virtual void Unk_096();
    virtual void Unk_097();
    virtual void Unk_098();
    virtual void Unk_099();
    virtual void Unk_09A();
    virtual void Unk_09B();
    virtual void Unk_09C();
    virtual void Unk_09D();
    virtual void Unk_09E();
    virtual void Unk_09F();
    virtual void Unk_0A0();
    virtual void Unk_0A1();
    virtual void Unk_0A2();
    virtual void Unk_0A3();
    virtual void Unk_0A4();
    virtual void Unk_0A5();
    virtual void Unk_0A6();
    virtual void Unk_0A7();
    virtual void Unk_0A8();
    virtual void Unk_0A9();
    virtual void Unk_0AA();
    virtual void Unk_0AB();
    virtual void Unk_0AC();
    virtual void Unk_0AD();
    virtual void Unk_0AE();
    virtual void Unk_0AF();
    virtual void Unk_0B0();
    virtual void Unk_0B1();
    virtual void Unk_0B2();
    virtual void Unk_0B3();
    virtual void Unk_0B4();
    virtual void Unk_0B5();
    virtual void Unk_0B6();
    virtual void Unk_0B7();
    virtual void Unk_0B8();
    virtual void Unk_0B9();
    virtual void Unk_0BA();
    virtual void Unk_0BB();
    virtual void Unk_0BC();
    virtual void Unk_0BD();
    virtual void Unk_0BE();
    virtual void Unk_0BF();
    virtual void Unk_0C0();
    virtual void Unk_0C1();
    virtual void Unk_0C2();
    virtual void Unk_0C3();
    virtual void Unk_0C4();
    virtual void Unk_0C5();
    virtual void Unk_0C6();
    virtual void Unk_0C7();
    virtual void Unk_0C8();
    virtual void Unk_0C9();
    virtual void Unk_0CA();
    virtual void Unk_0CB();
    virtual void Unk_0CC();
    virtual void Unk_0CD();
    virtual void Unk_0CE();
    virtual void Unk_0CF();
    virtual void Unk_0D0();
    virtual void Unk_0D1();
    virtual void Unk_0D2();
    virtual void Unk_0D3();
    virtual void Unk_0D4();
    virtual void Unk_0D5();
    virtual void Unk_0D6();
    virtual void Unk_0D7();
    virtual void Unk_0D8();
    virtual void Unk_0D9();
    virtual void Unk_0DA();
    virtual void Unk_0DB();
    virtual void Unk_0DC();
    virtual void Unk_0DD();
    virtual void Unk_0DE();
    virtual void Unk_0DF();
    virtual void Unk_0E0();
    virtual void Unk_0E1();
    virtual void Unk_0E2();
    virtual void Unk_0E3();
    virtual void Unk_0E4();
    virtual void Unk_0E5();
    virtual void Unk_0E6();
    virtual void Unk_0E7();
    virtual void Unk_0E8();
    virtual void Unk_0E9();
    virtual void Unk_0EA();
    virtual void Unk_0EB();
    virtual void Unk_0EC();
    virtual void Unk_0ED();
    virtual void Unk_0EE();
    virtual void Unk_0EF();
    virtual void Unk_0F0();
    virtual void Unk_0F1();
    virtual void Unk_0F2();
    virtual void Unk_0F3();
    virtual void Unk_0F4();
    virtual void StartInteraction(TESObjectREFR* other, void* first, void* second);  // 7A8
    void* unk008;
    uint32_t formFlags;    // 10
    uint32_t formID;       // 14
    uint16_t unk018;
    uint8_t formType;      // 1A
    uint8_t unk01B;
    uint32_t unk01C;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    ActorState actorState;  // 128
};

class PlayerCharacter : public TESObjectREFR {
public:
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    void* unk1E0;
    void* unk1E8;
    void* unk1F0;
    void* unk1F8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    void* unk270;
    void* unk278;
    void* unk280;
    void* unk288;
    void* unk290;
    void* unk298;
    void* unk2A0;
    void* unk2A8;
    void* unk2B0;
    void* unk2B8;
    void* unk2C0;
    void* unk2C8;
    void* unk2D0;
    void* unk2D8;
    void* unk2E0;
    void* unk2E8;
    void* unk2F0;
    void* unk2F8;
    void* unk300;
    void* unk308;
    void* unk310;
    void* unk318;
    void* unk320;
    void* unk328;
    void* unk330;
    void* unk338;
    void* unk340;
    void* unk348;
    void* unk350;
    void* unk358;
    void* unk360;
    void* unk368;
    void* unk370;
    void* unk378;
    void* unk380;
    void* unk388;
    void* unk390;
    void* unk398;
    void* unk3A0;
    void* unk3A8;
    void* unk3B0;
    void* unk3B8;
    void* unk3C0;
    void* unk3C8;
    void* unk3D0;
    void* unk3D8;
    void* unk3E0;
    void* unk3E8;
    void* unk3F0;
    void* unk3F8;
    void* unk400;
    void* unk408;
    void* unk410;
    void* unk418;
    void* unk420;
    void* unk428;
    void* unk430;
    void* unk438;
    void* unk440;
    void* unk448;
    void* unk450;
    void* unk458;
    void* unk460;
    void* unk468;
    void* unk470;
    void* unk478;
    void* unk480;
    void* unk488;
    void* unk490;
    void* unk498;
    void* unk4A0;
    void* unk4A8;
    void* unk4B0;
    void* unk4B8;
    void* unk4C0;
    void* unk4C8;
    void* unk4D0;
    void* unk4D8;
    void* unk4E0;
    void* unk4E8;
    void* unk4F0;
    void* unk4F8;
    void* unk500;
    void* unk508;
    void* unk510;
    void* unk518;
    void* unk520;
    void* unk528;
    void* unk530;
    void* unk538;
    void* unk540;
    void* unk548;
    void* unk550;
    void* unk558;
    void* unk560;
    void* unk568;
    void* unk570;
    void* unk578;
    void* unk580;
    void* unk588;
    void* unk590;
    void* unk598;
    void* unk5A0;
    void* unk5A8;
    void* unk5B0;
    void* unk5B8;
    void* unk5C0;
    void* unk5C8;
    void* unk5D0;
    void* unk5D8;
    void* unk5E0;
    void* unk5E8;
    void* unk5F0;
    void* unk5F8;
    void* unk600;
    void* unk608;
    void* unk610;
    void* unk618;
    void* unk620;
    void* unk628;
    void* unk630;
    void* unk638;
    void* unk640;
    void* unk648;
    void* unk650;
    void* unk658;
    void* unk660;
    void* unk668;
    void* unk670;
    void* unk678;
    void* unk680;
    void* unk688;
    void* unk690;
    void* unk698;
    void* unk6A0;
    void* unk6A8;
    void* unk6B0;
    void* unk6B8;
    void* unk6C0;
    void* unk6C8;
    void* unk6D0;
    void* unk6D8;
    void* unk6E0;
    void* unk6E8;
    void* unk6F0;
    void* unk6F8;
    void* unk700;
    void* unk708;
    void* unk710;
    void* unk718;
    void* unk720;
    void* unk728;
    void* unk730;
    void* unk738;
    void* unk740;
    void* unk748;
    void* unk750;
    void* unk758;
    void* unk760;
    void* unk768;
    void* unk770;
    void* unk778;
    void* unk780;
    void* unk788;
    void* unk790;
    void* unk798;
    void* unk7A0;
    void* unk7A8;
    void* unk7B0;
    void* unk7B8;
    void* unk7C0;
    void* unk7C8;
    void* unk7D0;
    void* unk7D8;
    void* unk7E0;
    void* unk7E8;
    void* unk7F0;
    void* unk7F8;
    void* unk800;
    void* unk808;
    void* unk810;
    void* unk818;
    void* unk820;
    void* unk828;
    void* unk830;
    void* unk838;
    void* unk840;
    void* unk848;
    void* unk850;
    void* unk858;
    void* unk860;
    void* unk868;
    void* unk870;
    void* unk878;
    void* unk880;
    void* unk888;
    void* unk890;
    void* unk898;
    void* unk8A0;
    void* unk8A8;
    void* unk8B0;
    void* unk8B8;
    void* unk8C0;
    void* unk8C8;
    void* unk8D0;
    void* unk8D8;
    void* unk8E0;
    void* unk8E8;
    void* unk8F0;
    void* unk8F8;
    void* unk900;
    void* unk908;
    void* unk910;
    void* unk918;
    void* unk920;
    void* unk928;
    void* unk930;
    void* unk938;
    void* unk940;
    void* unk948;
    void* unk950;
    void* unk958;
    void* unk960;
    void* unk968;
    void* unk970;
    void* unk978;
    void* unk980;
    void* unk988;
    void* unk990;
    void* unk998;
    void* unk9A0;
    void* unk9A8;
    void* unk9B0;
    void* unk9B8;
    void* unk9C0;
    void* unk9C8;
    void* unk9D0;
    void* unk9D8;
    void* unk9E0;
    void* unk9E8;
    void* unk9F0;
    void* unk9F8;
    void* lastScene;  // A00
};

struct SceneInfo {
    void* unk00;
    void* unk08;
    void* unk10;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;
    uint8_t type;  // 24
};

// Topic data block used while the interaction is set up.
struct TopicState {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

extern PlayerCharacter* pPlayer;

bool Script_ParseParameters(void* arg1, void* arg2, void* arg8, TESObjectREFR* speaker, void* arg4, void* arg5, void* arg6,
    TESObjectREFR** target, void** unk29, void** firstTopic, void** secondTopic, bool* flag1, bool* flag2);
void PackageLocation_ctor(TopicState* state);
void PackageLocation_SetLocReference(TopicState* state, void* topic);
void PackageLocation_dtor(TopicState* state);
SceneInfo* Actor_GetCurrentPackage(TESObjectREFR* actor);
void TESObjectREFR_ActivateRef(TESObjectREFR* speaker, TESObjectREFR* target, void* topic, int mode, bool a, bool b, bool c);

bool Script_StartConversation(void* arg1, void* arg2, TESObjectREFR* speaker, void* arg4, void* arg5, void* arg6, void* arg7, void* arg8)
{
    TESObjectREFR* target = 0;
    void* unk29 = 0;
    void* firstTopic = 0;
    void* secondTopic = 0;
    bool flag1 = true;
    bool flag2 = false;
    if (!Script_ParseParameters(arg1, arg2, arg8, speaker, arg4, arg5, arg6, &target, &unk29, &firstTopic, &secondTopic, &flag1, &flag2))
        return false;
    if (speaker && target && !(bool)((speaker->formFlags >> 11) & 1) && !(bool)((target->formFlags >> 11) & 1)) {
        TopicState first;
        TopicState second;
        TopicState* firstState = 0;
        TopicState* secondState = 0;
        PackageLocation_ctor(&first);
        PackageLocation_ctor(&second);
        if (firstTopic) {
            firstState = &first;
            PackageLocation_SetLocReference(&first, firstTopic);
        }
        if (secondTopic) {
            secondState = &second;
            PackageLocation_SetLocReference(&second, secondTopic);
        }
        TESObjectREFR* actor = speaker->formType == 0x41 ? speaker : 0;
        TESObjectREFR* other = 0;
        if (target && target->formType == 0x41)
            other = target;
        if (actor && other && !(bool)((actor->formFlags >> 11) & 1) && !(bool)((other->formFlags >> 11) & 1) &&
            actor->actorState.GetLifeState() != 7) {
            PlayerCharacter* player = pPlayer;
            if (actor == player) {
                TESObjectREFR_ActivateRef(other, player, 0, 1, false, false, false);
            } else {
                actor->StartInteraction(other, firstState, secondState);
                SceneInfo* scene = Actor_GetCurrentPackage(actor);
                if (scene && scene->type == 0x1c)
                    pPlayer->lastScene = scene;
            }
        } else {
            TESObjectREFR_ActivateRef(speaker, target, 0, 1, false, false, false);
        }
        PackageLocation_dtor(&second);
        PackageLocation_dtor(&first);
    }
    return true;
}
}   // namespace f4m_1404fa370

// @f4 0x1404fa580
// Script::AddTopicFunction   tesscriptfunctions.cpp:7864
namespace f4m_1404fa590 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: the dialogue data a topic points to (only the flags are used here)
struct TopicData {
    uint8_t pad00[0x20];
    uint32_t m_flags;                   // 20 (bit 0: known to the player)
};

// stand-in: TESTopic (only the data pointer is used here)
struct TESTopic {
    uint8_t pad00[0x38];
    TopicData* m_data;                  // 38
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: AddTopic)
bool Cmd_AddTopic_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESTopic* topic = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &topic))
        return false;
    if (topic)
        topic->m_data->m_flags |= 1;
    return true;
}
}   // namespace f4m_1404fa590

// @f4 0x1404fa5f0
// Script::SayFunction   tesscriptfunctions.cpp:7616
namespace f4m_1404fa600 {
class AIProcess;
class Actor;
class BGSDefaultObjectManager;
class BGSSoundCategory;
class BGSSoundOutput;
class BSSoundHandle;
class DialogueItem;
class NiPoint3;
class PlayerCharacter;
class Script;
class ScriptLocals;
class TESForm;
class TESObjectREFR;
class TESTopic;
class TESTopicInfo;
struct SCRIPT_PARAMETER;
template <unsigned A, unsigned B> class BSUntypedPointerHandle {
public:
  unsigned handle;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  BSPointerHandle(const BSPointerHandle &h) throw() { this->handle = h.handle; }
  BSPointerHandle(unsigned n) throw() { this->handle = n; }
  BSPointerHandle() throw() { this->handle = 0; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  void IncRefCount() throw() {
    _InterlockedIncrement(reinterpret_cast<long *>(&refCount));
  }
  void DecRefCount() throw() {
    unsigned count = _InterlockedDecrement(reinterpret_cast<long *>(&refCount));
    if ((count & 0x3ff) == 0)
      DeleteThis();
  }
  unsigned refCount;
};

class TESForm {
public:
  virtual ~TESForm();
  char pad08[8];
  unsigned formFlags;
  unsigned formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
  char pad1b[5];
  bool IsDeleted() const { return (formFlags >> 5) & 1; }
  bool IsDisabled() const { return (formFlags >> 11) & 1; }
};

class TESBoundObject : public TESForm {};
class TESNPC : public TESBoundObject {};
class NiPoint3 {
public:
  float x, y, z;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  virtual void RefSlot01();
  virtual void RefSlot02();
  virtual void RefSlot03();
  virtual void RefSlot04();
  virtual void RefSlot05();
  virtual void RefSlot06();
  virtual void RefSlot07();
  virtual void RefSlot08();
  virtual void RefSlot09();
  virtual void RefSlot0a();
  virtual void RefSlot0b();
  virtual void RefSlot0c();
  virtual void RefSlot0d();
  virtual void RefSlot0e();
  virtual void RefSlot0f();
  virtual void RefSlot10();
  virtual void RefSlot11();
  virtual void RefSlot12();
  virtual void RefSlot13();
  virtual void RefSlot14();
  virtual void RefSlot15();
  virtual void RefSlot16();
  virtual void RefSlot17();
  virtual void RefSlot18();
  virtual void RefSlot19();
  virtual void RefSlot1a();
  virtual void RefSlot1b();
  virtual void RefSlot1c();
  virtual void RefSlot1d();
  virtual void RefSlot1e();
  virtual void RefSlot1f();
  virtual void RefSlot20();
  virtual void RefSlot21();
  virtual void RefSlot22();
  virtual void RefSlot23();
  virtual void RefSlot24();
  virtual void RefSlot25();
  virtual void RefSlot26();
  virtual void RefSlot27();
  virtual void RefSlot28();
  virtual void RefSlot29();
  virtual void RefSlot2a();
  virtual void RefSlot2b();
  virtual void RefSlot2c();
  virtual void RefSlot2d();
  virtual void RefSlot2e();
  virtual void RefSlot2f();
  virtual void RefSlot30();
  virtual void RefSlot31();
  virtual void RefSlot32();
  virtual void RefSlot33();
  virtual void RefSlot34();
  virtual void RefSlot35();
  virtual void RefSlot36();
  virtual void RefSlot37();
  virtual void RefSlot38();
  virtual void RefSlot39();
  virtual void RefSlot3a();
  virtual void RefSlot3b();
  virtual void RefSlot3c();
  virtual void RefSlot3d();
  virtual void RefSlot3e();
  virtual void RefSlot3f();
  virtual void RefSlot40();
  virtual void RefSlot41();
  virtual void RefSlot42();
  virtual void RefSlot43();
  virtual void RefSlot44();
  virtual void RefSlot45();
  virtual void RefSlot46();
  virtual void RefSlot47();
  virtual void RefSlot48();
  virtual void RefSlot49();
  virtual void RefSlot4a();
  virtual void RefSlot4b();
  virtual void RefSlot4c();
  virtual void RefSlot4d();
  virtual void RefSlot4e();
  virtual void RefSlot4f();
  virtual void RefSlot50();
  virtual void UpdateSoundCallBack(bool);
  virtual void RefSlot52();
  virtual void RefSlot53();
  virtual void RefSlot54();
  virtual void RefSlot55();
  virtual void RefSlot56();
  virtual void RefSlot57();
  virtual void RefSlot58();
  virtual void RefSlot59();
  virtual void RefSlot5a();
  virtual void RefSlot5b();
  virtual void RefSlot5c();
  virtual void RefSlot5d();
  virtual void RefSlot5e();
  virtual void RefSlot5f();
  virtual void RefSlot60();
  virtual void RefSlot61();
  virtual void RefSlot62();
  virtual void RefSlot63();
  virtual void RefSlot64();
  virtual void RefSlot65();
  virtual void RefSlot66();
  virtual void RefSlot67();
  virtual void RefSlot68();
  virtual void RefSlot69();
  virtual void RefSlot6a();
  virtual void RefSlot6b();
  virtual void RefSlot6c();
  virtual void RefSlot6d();
  virtual void RefSlot6e();
  virtual void RefSlot6f();
  virtual void RefSlot70();
  virtual void RefSlot71();
  virtual void RefSlot72();
  virtual void RefSlot73();
  virtual void RefSlot74();
  virtual void RefSlot75();
  virtual void RefSlot76();
  virtual void RefSlot77();
  virtual void RefSlot78();
  virtual void RefSlot79();
  virtual void RefSlot7a();
  virtual void RefSlot7b();
  virtual void RefSlot7c();
  virtual void RefSlot7d();
  virtual void RefSlot7e();
  virtual void RefSlot7f();
  virtual void RefSlot80();
  virtual void RefSlot81();
  virtual void RefSlot82();
  virtual void RefSlot83();
  virtual void RefSlot84();
  virtual void RefSlot85();
  virtual void RefSlot86();
  virtual void RefSlot87();
  virtual void RefSlot88();
  virtual void RefSlot89();
  virtual void RefSlot8a();
  virtual void RefSlot8b();
  virtual void *Get3D() const;
  virtual void RefSlot8d();
  virtual void RefSlot8e();
  virtual void RefSlot8f();
  virtual void RefSlot90();
  virtual void RefSlot91();
  virtual void RefSlot92();
  virtual void RefSlot93();
  virtual void RefSlot94();
  virtual void RefSlot95();
  virtual void RefSlot96();
  virtual void RefSlot97();
  virtual void RefSlot98();
  virtual void RefSlot99();
  virtual void RefSlot9a();
  virtual void RefSlot9b();
  virtual void RefSlot9c();
  virtual void RefSlot9d();
  virtual void RefSlot9e();
  virtual void RefSlot9f();
  virtual void RefSlota0();
  virtual void RefSlota1();
  virtual void RefSlota2();
  virtual void RefSlota3();
  virtual void RefSlota4();
  virtual void RefSlota5();
  virtual void RefSlota6();
  virtual void RefSlota7();
  virtual void RefSlota8();
  virtual void RefSlota9();
  virtual void SetObjectReference(TESBoundObject *);
  virtual void RefSlotab();
  virtual void RefSlotac();
  virtual void RefSlotad();
  virtual void RefSlotae();
  virtual void RefSlotaf();
  virtual void RefSlotb0();
  virtual void RefSlotb1();
  virtual void RefSlotb2();
  virtual void RefSlotb3();
  virtual void RefSlotb4();
  virtual void RefSlotb5();
  virtual void RefSlotb6();
  virtual void RefSlotb7();
  virtual void RefSlotb8();
  virtual void RefSlotb9();
  virtual void RefSlotba();
  virtual void RefSlotbb();
  virtual void RefSlotbc();
  virtual void RefSlotbd();
  virtual void RefSlotbe();
  virtual void RefSlotbf();
  virtual bool IsDead(bool) const;
  void SetBaseObject(TESBoundObject *obj) throw() { SetObjectReference(obj); }
  char referenceData[0xd0 - 0x30];
  NiPoint3 location;
  static ObjectHandle CreateReference(unsigned char, bool) throw();
};
class Actor : public TESObjectREFR {
public:
  char actorData[0x130 - sizeof(TESObjectREFR)];
  unsigned int actorState;
  char processState[0x300 - 0x134];
  AIProcess *currentProcess;
  char voiceState[0x38c - 0x308];
  float voiceTimer;
};
class PlayerCharacter : public Actor {};
class AIProcess {
public:
  enum HEAD_TRACK_TYPE { ScriptTarget = 4 };
  ObjectHandle GetCurrentHeadTrackTarget(HEAD_TRACK_TYPE) const throw();
};
template <class T> class NiPointer {
public:
  T *ptr;
  explicit NiPointer(const ObjectHandle &h) throw();
  NiPointer() throw() : ptr(0) {}
  NiPointer(const NiPointer &o) throw() : ptr(o.ptr) {
    if (ptr)
      ptr->IncRefCount();
  }
  ~NiPointer() throw() {
    if (ptr)
      ptr->DecRefCount();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->DecRefCount();
    }
  }
};

// One slot of the handle manager's table.
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  // Resolves a handle; a stale handle is cleared.
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw() {
    unsigned value = aHandle.handle;
    if (!value) {
      spSmartPointerOut.Set(0);
    } else {
      unsigned index = value & 0x1fffff;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) ||
          ((entry.state ^ value) & 0x3e00000) != 0 ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) !=
              index) {
        aHandle.handle = 0;
        spSmartPointerOut.Set(0);
      }
    }
    return spSmartPointerOut.ptr != 0;
  }

  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut) throw() {
    unsigned value = aHandle.handle;
    if (!value) {
      spSmartPointerOut.Set(0);
    } else {
      unsigned index = value & 0x1fffff;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) ||
          ((entry.state ^ value) & 0x3e00000) != 0 ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) !=
              index) {
        spSmartPointerOut.Set(0);
      }
    }
    return spSmartPointerOut.ptr != 0;
  }
};

extern PlayerCharacter *pPlayer;
extern unsigned BSUntypedPointerHandle_hNull;
extern ObjectHandle BSPointerHandleManagerInterface_CreateHandle(TESObjectREFR *) throw();
struct SCRIPT_PARAMETER;
class BGSDefaultObjectManager {
public:
  char objectData[0x628];
  BGSSoundOutput *playerVoice;
};
class DialogueItem {
public:
  DialogueItem() throw();
  ~DialogueItem() throw();
  BSTArrayHeapAllocator responseBuffer;
  BSTArrayBase responses;
  TESTopicInfo *pInfo;
  TESTopic *topic;
  void *speakerData;
  void *response;
  int responseIndex;
  unsigned short flags;
  bool state;
};
class BSSoundHandle {
public:
  unsigned iSoundID;
  bool bAssumeSuccess;
  unsigned char eState;
  BSSoundHandle() throw() : iSoundID(~0u), bAssumeSuccess(false), eState(0) {}
};
extern bool Script_ParseParameters(struct SCRIPT_PARAMETER const *arg0, char const *arg1,
                          unsigned int &arg2, class TESObjectREFR *arg3,
                          class TESObjectREFR *arg4, class Script *arg5,
                          class ScriptLocals *arg6, ...) throw();
extern class BGSDefaultObjectManager &BSTSingletonImplicit_QInstance() throw();
extern void AIProcess_ClearLipAnim(AIProcess *self, class Actor *apActor) throw();
extern void AIProcess_ClearDialogTarget(AIProcess *self) throw();
extern int Actor_GetCurrentProcessType(Actor const *self) throw();
extern void AIProcess_ClearScriptHeadTrackTarget(AIProcess *self, class Actor *apForActor) throw();
extern void AIProcess_SetActionHeadTrackTarget(AIProcess *self, class Actor *apForActor,
                          class TESObjectREFR *apRef) throw();
extern void AIProcess_ClearGreetingInfoData(AIProcess *self) throw();
extern bool PlayerCharacter_IsSleepingorResting(PlayerCharacter *self) throw();
extern int Actor_GetProcessLevel(Actor const *self) throw();
extern bool Actor_GetEssential(Actor const *self, bool abIncludeProtected) throw();
extern bool AIProcess_ProcessGreet(AIProcess *self, class Actor *apActor,
                          class TESTopic *apGreetTopic,
                          class TESTopicInfo *apGreetTopicInfo, bool abForceSub,
                          bool abStop, bool abQue, bool abSayCallBack) throw();
extern void Actor_VoiceSoundFunctionEx(Actor *self, class BSSoundHandle &arOutHandle,
                          class TESTopic *apTopic, class Actor *apTarget,
                          class BGSSoundOutput *apOutputModel,
                          bool abNeverSubtitle, bool abForceCorrectDuration,
                          bool abSayTo) throw();
extern void Actor_SayToCallBack(void *apContext, bool abSucceeded) throw();
extern bool TESTopic_InitDialogueItem(TESTopic *self, class DialogueItem &arOutItem,
                          class TESObjectREFR *apSpeaker,
                          class TESObjectREFR *apTarget,
                          class TESTopicInfo *apInfo,
                          class TESTopic *apPreviousTopic,
                          void *apConversationList) throw();
extern bool DialogueItem_FirstResponse(DialogueItem *self) throw();
extern void DialogueItem_RunResult(DialogueItem *self, int aeScript,
                          bool abMenuWaiting) throw();
extern void AIProcess_SetDoingSayTo(AIProcess *self, bool abFlag) throw();
extern void TESForm_SetTemporary(TESForm *self) throw();
extern void TESObjectREFR_SetLocationOnReference(TESObjectREFR *self,
                          class NiPoint3 const &arPoint) throw();
extern void TESObjectREFR_SetSayToTopic(TESObjectREFR *self, class TESTopic *apTopic) throw();
extern class DialogueItem *TESTopic_CreateDialogueItem(TESTopic *self,
                                         class TESObjectREFR *apSpeaker,
                                         class TESObjectREFR *apTarget,
                                         class TESTopicInfo *apInfo,
                                         class TESTopic *apPreviousTopic,
                                         void *apConversationList) throw();
extern bool TESTopicInfo_QHasCustomOutputModel(TESTopicInfo const *self) throw();
extern class BGSSoundOutput *TESTopicInfo_GetSoundOutputModel(TESTopicInfo const *self) throw();
extern bool TESObjectREFR_VoiceSoundFunction(TESObjectREFR *self, class BSSoundHandle &arOutHandle,
                          class TESTopic *apTopic, class Actor *apTarget,
                          class BGSSoundOutput const *apOutputModel,
                          class BGSSoundCategory const *apCategory) throw();
extern void BSPointerHandleManagerInterface_Destroy(void *aHandle) throw();
extern void TESObjectREFR_SetSayToTopicInfo(TESObjectREFR *, DialogueItem *, BGSSoundOutput *,
                          BGSSoundCategory *) throw();
class Script {
public:
  static bool SayFunction(const SCRIPT_PARAMETER *, const char *,
                          TESObjectREFR *, TESObjectREFR *, Script *,
                          ScriptLocals *, float &, unsigned &);
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefrHandles;

template <>
inline NiPointer<TESObjectREFR>::NiPointer(const ObjectHandle &h) throw()
    : ptr(0) {
  RefrHandles::GetSmartPointer(h, *this);
}
static inline ObjectHandle HandleFor(TESObjectREFR *ref) throw() {
  if (ref && !(ref->refCount & 0x3ff))
    return ObjectHandle(BSUntypedPointerHandle_hNull);
  return BSPointerHandleManagerInterface_CreateHandle(ref);
}
// src: PC_PDB_2019 0x1404fa600
bool Script::SayFunction(const SCRIPT_PARAMETER *apParameters,
                         const char *apCompiledParams,
                         TESObjectREFR *apRefObject, TESObjectREFR *apContainer,
                         Script *apScript, ScriptLocals *apScriptLocals,
                         float &afReturnValue, unsigned &auiOffset) {
  afReturnValue = 0;
  TESTopic *ptopic = 0;
  int isubtitle = 0;
  TESNPC *pNpc = 0;
  int iPCHead = 0, iAlwaysPlay = 0;
  if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
                     apContainer, apScript, apScriptLocals, &ptopic, &isubtitle,
                     &pNpc, &iPCHead, &iAlwaysPlay))
    return false;
  bool subtitle = isubtitle != 0;
  BGSSoundOutput *output = iPCHead ? BSTSingletonImplicit_QInstance().playerVoice : 0;
  bool alwaysPlay = iAlwaysPlay != 0;
  Actor *actor = dynamic_cast<Actor *>(apRefObject);
  if (ptopic) {
    if (actor) {
      if (actor->currentProcess && !actor->IsDead(true)) {
        actor->voiceTimer = -1.0f;
        AIProcess_ClearLipAnim(actor->currentProcess, actor);
        AIProcess_ClearDialogTarget(actor->currentProcess);
        if (Actor_GetCurrentProcessType(actor) == 0) {
          NiPointer<TESObjectREFR> spcurrentScriptTarget(
              actor->currentProcess->GetCurrentHeadTrackTarget(
                  AIProcess::ScriptTarget));
          AIProcess_ClearScriptHeadTrackTarget(actor->currentProcess, actor);
          AIProcess_SetActionHeadTrackTarget(actor->currentProcess, actor,
                        spcurrentScriptTarget.ptr);
          AIProcess_ClearGreetingInfoData(actor->currentProcess);
        } else if (iPCHead) {
          BSSoundHandle aSoundHand;
          Actor_VoiceSoundFunctionEx(actor, aSoundHand, ptopic, actor, output, alwaysPlay,
                        false, true);
          Actor_SayToCallBack((void *)(size_t)actor->formID, true);
          actor->UpdateSoundCallBack(true);
          return true;
        }
        if (!PlayerCharacter_IsSleepingorResting(pPlayer) && !Actor_GetProcessLevel(actor) &&
            !(Actor_GetEssential(actor, true) &&
              ((actor->actorState >> 17) & 15) == 7)) {
          AIProcess_ProcessGreet(actor->currentProcess, actor, ptopic, 0, subtitle,
                        false, true, true);
        } else {
          DialogueItem voice;
          if (TESTopic_InitDialogueItem(ptopic, voice, actor, 0, 0, 0, 0)) {
            DialogueItem_FirstResponse(&voice);
            DialogueItem_RunResult(&voice, 0, false);
            DialogueItem_RunResult(&voice, 1, false);
          }
        }
      } else if (actor->currentProcess)
        AIProcess_SetDoingSayTo(actor->currentProcess, false);
    } else if (apRefObject && pNpc) {
      BGSSoundOutput *selected = output;
      ObjectHandle htempactor = TESObjectREFR::CreateReference(0x41, false);
      NiPointer<TESObjectREFR> sptempactor;
      RefrHandles::GetSmartPointer(htempactor, sptempactor);
      Actor *temp = static_cast<Actor *>(sptempactor.ptr);
      TESForm_SetTemporary(temp);
      temp->SetBaseObject(pNpc);
      TESObjectREFR_SetLocationOnReference(temp, apRefObject->location);
      TESObjectREFR_SetSayToTopic(apRefObject, ptopic);
      DialogueItem *item = TESTopic_CreateDialogueItem(ptopic, temp, 0, 0, 0, 0);
      if (item) {
        TESTopicInfo *info;
        if (!selected && (info = item->pInfo) && TESTopicInfo_QHasCustomOutputModel(info))
          selected = TESTopicInfo_GetSoundOutputModel(info);
        TESObjectREFR_SetSayToTopicInfo(apRefObject, item, selected, 0);
      }
      BSSoundHandle aSoundHand;
      TESObjectREFR_VoiceSoundFunction(temp, aSoundHand, ptopic, temp, selected, 0);
      ObjectHandle h = HandleFor(temp);
      BSPointerHandleManagerInterface_Destroy(&h);
    } else if (apRefObject->Get3D()) {
      TESObjectREFR_SetSayToTopic(apRefObject, ptopic);
      DialogueItem *item = TESTopic_CreateDialogueItem(ptopic, apRefObject, 0, 0, 0, 0);
      if (item) {
        TESTopicInfo *info = item->pInfo;
        if (info && TESTopicInfo_QHasCustomOutputModel(info))
          output = TESTopicInfo_GetSoundOutputModel(info);
        TESObjectREFR_SetSayToTopicInfo(apRefObject, item, output, 0);
      }
      BSSoundHandle aSoundHand;
      TESObjectREFR_VoiceSoundFunction(apRefObject, aSoundHand, ptopic, 0, output, 0);
    }
  }
  return true;
}
}   // namespace f4m_1404fa600

// @f4 0x1404faea0
// Script::EvaluatePackageFunction   tesscriptfunctions.cpp:7847
namespace f4m_1404faeb0 {
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);
uint64_t Actor_EvaluatePackage(uint64_t, uint32_t, uint32_t);

extern unsigned char DAT_1436cc750[];
extern unsigned char DAT_1436cb328[];

uint8_t Script_EvaluatePackageFunction(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t callResult1 = RTDynamicCast(arg3, 0, reinterpret_cast<uintptr_t>(DAT_1436cb328), reinterpret_cast<uintptr_t>(DAT_1436cc750), 0);
    if (!(callResult1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x10);
        if (!((static_cast<uint8_t>((value2 >> 11)) & 1) != 0)) {
            if (!((static_cast<uint8_t>((value2 >> 5)) & 1) != 0)) {
                Actor_EvaluatePackage(callResult1, 0, 0);
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_1404faeb0

// @f4 0x1404faf00
// Script::ResetAIFunction   tesscriptfunctions.cpp:7830
namespace f4m_1404faf10 {
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);
uint64_t Actor_EvaluatePackage(uint64_t, uint32_t, uint8_t);

extern unsigned char DAT_1436cc750[];
extern unsigned char DAT_1436cb328[];

uint8_t Script_ResetAIFunction(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t callResult1 = RTDynamicCast(arg3, 0, reinterpret_cast<uintptr_t>(DAT_1436cb328), reinterpret_cast<uintptr_t>(DAT_1436cc750), 0);
    if (!(callResult1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x10);
        if (!((static_cast<uint8_t>((value2 >> 11)) & 1) != 0)) {
            if (!((static_cast<uint8_t>((value2 >> 5)) & 1) != 0)) {
                Actor_EvaluatePackage(callResult1, 0, 1);
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_1404faf10

// @f4 0x1404faf60
// Script::SendAssaultAlarmFunction   tesscriptfunctions.cpp:15939
namespace f4m_1404faf70 {
struct ScriptParam;
struct Script;
struct ScriptLocals;
struct AIProcess;
struct TESForm;
struct TESObjectREFR;
struct Actor;
struct ProcessLists;

struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long refCount;

    void DecRefCount() {
        if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

struct TESForm {
    uint8_t headerBytes[0x1A];
    uint8_t formType;
    uint8_t tailBytes[0x05];
};

struct TESObjectREFR : public TESForm {
    BSHandleRefObject handleRefObject;
};

struct Actor : public TESObjectREFR {
    uint8_t actorDataBeforeFlags[0x2D0 - sizeof(TESObjectREFR)];
    uint32_t actorFlags;
    uint8_t actorDataBeforeProcess[0x300 - 0x2D4];
    AIProcess* currentProcess;

    bool IsFlag30Set() const {
        return ((actorFlags >> 30) & 1) != 0;
    }

    static Actor* FromRef(TESObjectREFR* ref) {
        return (ref->formType == 0x41) ? static_cast<Actor*>(ref) : nullptr;
    }
};

template <class T>
class NiPointer {
public:
    T* ptr;

    explicit NiPointer(T* adoptedPtr = nullptr) : ptr(adoptedPtr) {}

    ~NiPointer() {
        if (ptr) {
            ptr->handleRefObject.DecRefCount();
        }
    }

    T* Get() const {
        return ptr;
    }
};

struct ObjectRefHandle {
    uint32_t handle;
};

extern "C" bool Script_ParseParameters(const ScriptParam* paramInfo,
                              const char* scriptData,
                              uint32_t& opcodeOffsetPtr,
                              TESObjectREFR* thisObj,
                              TESObjectREFR* containingObj,
                              Script* scriptObj,
                              ScriptLocals* locals,
                              ...);
extern "C" void Actor_AttackAlarm(Actor* actor, Actor* target, bool flag);
extern "C" void AIProcess_EnterCombat(AIProcess* process, Actor* actor, Actor* target, void* extra);
extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer(const ObjectRefHandle& handle, Actor** outRef);
extern "C" ObjectRefHandle* ProcessLists_GetActorRefInHigh(ProcessLists* lists,
                                          ObjectRefHandle* outHandle,
                                          TESForm* form,
                                          bool flag1,
                                          bool flag2);

extern "C" Actor* pPlayer;
extern "C" ProcessLists* DAT_1458cee98;

// Script command execute handler  // src: reasoned
bool Script_SendAssaultAlarmFunction(const ScriptParam* paramInfo,
                   const char* scriptData,
                   TESObjectREFR* thisObj,
                   TESObjectREFR* containingObj,
                   Script* scriptObj,
                   ScriptLocals* locals,
                   double&,
                   uint32_t& opcodeOffsetPtr) {
    Actor* targetActor = nullptr;
    TESForm* targetForm = nullptr;

    Script_ParseParameters(paramInfo,
                  scriptData,
                  opcodeOffsetPtr,
                  thisObj,
                  containingObj,
                  scriptObj,
                  locals,
                  &targetActor,
                  &targetForm);

    if (!thisObj) {
        return true;
    }

    Actor* selfActor = Actor::FromRef(thisObj);
    if (!selfActor) {
        return true;
    }

    if (!targetActor && !targetForm) {
        Actor_AttackAlarm(selfActor, pPlayer, false);
        if (!selfActor->IsFlag30Set()) {
            AIProcess_EnterCombat(selfActor->currentProcess, selfActor, pPlayer, nullptr);
        }
        return true;
    }

    if (targetActor && targetActor != pPlayer) {
        Actor_AttackAlarm(targetActor, pPlayer, false);
        if (!targetActor->IsFlag30Set()) {
            AIProcess_EnterCombat(targetActor->currentProcess, targetActor, pPlayer, nullptr);
        }
        return true;
    }

    if (targetForm) {
        ObjectRefHandle handle;
        const ObjectRefHandle* resolvedHandle =
            ProcessLists_GetActorRefInHigh(DAT_1458cee98, &handle, targetForm, true, true);
        Actor* foundRaw = nullptr;
        BSPointerHandleManagerInterface_GetSmartPointer(*resolvedHandle, &foundRaw);
        NiPointer<Actor> foundActor(foundRaw);
        if (foundActor.Get()) {
            Actor_AttackAlarm(foundActor.Get(), pPlayer, false);
            if (!foundActor.Get()->IsFlag30Set()) {
                AIProcess_EnterCombat(foundActor.Get()->currentProcess,
                              foundActor.Get(),
                              pPlayer,
                              nullptr);
            }
        }
    }

    return true;
}
}   // namespace f4m_1404faf70

// @f4 0x1404fb230
// Script::GetPCMiscStat   tesscriptfunctions.cpp:13101
namespace f4m_1404fb240 {
uint64_t Script_ParseParameters(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
void ConditionCheckParams_ctor(uint64_t, uint64_t);
void Script_GetPCMiscStatConditionFunction(uint64_t, uint64_t, uint64_t, uint64_t);

uint8_t
Script_GetPCMiscStat(uint64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4,
             uint64_t argument5,uint64_t argument6,uint64_t argument7,uint64_t argument8)

{
  char value1;
  uint32_t value2 [4];
  uint8_t value3 [112];
  
  value2[0] = 0;
  value1 = (char)(Script_ParseParameters((uint64_t)(argument1),(uint64_t)(argument2),(uint64_t)(argument8),(uint64_t)(argument3),(uint64_t)(argument4),(uint64_t)(argument5),(uint64_t)(argument6),(uint64_t)(value2)));
  if (value1 == '\0') {
    return 0;
  }
  ConditionCheckParams_ctor((uint64_t)(value3),(uint64_t)(argument3));
  Script_GetPCMiscStatConditionFunction((uint64_t)(value3),(uint64_t)(value2[0]),(uint64_t)(0),(uint64_t)(argument7));
  return 1;
}
}   // namespace f4m_1404fb240

// @f4 0x1404fb3f0
// Script::LookFunction   tesscriptfunctions.cpp:7996
namespace f4m_1404fb400 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class Actor;

// stand-in: ObjectRefHandle (returned through memory, so it is not a plain struct)
struct ObjectRefHandle {
    ObjectRefHandle();

    uint32_t m_handle;
};

// stand-in: TESObjectREFR (polymorphic, RTTI name used by dynamic_cast)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void vf008(); virtual void vf010(); virtual void vf018(); virtual void vf020();
    virtual void vf028(); virtual void vf030(); virtual void vf038(); virtual void vf040();
    virtual void vf048(); virtual void vf050(); virtual void vf058(); virtual void vf060();
    virtual void AddChange(uint32_t changeFlags);   // 68

    ObjectRefHandle TESObjectREFR_GetHandle();    // a handle to the reference
    void TESObjectREFR_SetTargeted(bool a1);        // marks the reference as looked at

    uint8_t pad08[0xd0 - 0x08];
    NiPoint3 m_position;                // d0
};

ObjectRefHandle BSPointerHandleManagerInterface_GetHandle(TESObjectREFR* ref);  // a handle to a reference

// stand-in: AIProcess (only the look target is used here)
class AIProcess {
public:
    void AIProcess_SetScriptHeadTrackTarget(Actor* actor, TESObjectREFR* target);    // makes the actor look at a target
    void AIProcess_SetPathLookAtTarget(const ObjectRefHandle& target);          // sets the head-tracking target
};

// stand-in: what the actor keeps at +0x100 (its look controller)
class ActorLookController {
public:
    void ExtraDataList_SetHeadTrackTargetExtra(const ObjectRefHandle& target);          // sets the look target
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    void Actor_SetLookAtTarget(const NiPoint3& position, float a2, float a3, float a4);  // turns the head toward a point

    uint8_t pade0[0x100 - 0xe0];
    ActorLookController* m_lookController;  // 100
    uint8_t pad108[0x300 - 0x108];
    AIProcess* m_currentProcess;        // 300
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: Look)
bool Cmd_Look_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESObjectREFR* target = 0;
    uint32_t headTrackOnly = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &target, &headTrackOnly))
        return false;
    if (thisObj && target) {
        Actor* actor = dynamic_cast<Actor*>(thisObj);
        if (actor && actor->m_currentProcess) {
            if (headTrackOnly == 0) {
                actor->m_currentProcess->AIProcess_SetScriptHeadTrackTarget(actor, target);
                ActorLookController* look = actor->m_lookController;
                look->ExtraDataList_SetHeadTrackTargetExtra(target->TESObjectREFR_GetHandle());
            } else {
                actor->Actor_SetLookAtTarget(target->m_position, FLT_MIN, 1.0f, 1.0f);
                AIProcess* process = actor->m_currentProcess;
                process->AIProcess_SetPathLookAtTarget(BSPointerHandleManagerInterface_GetHandle(target));
                target->TESObjectREFR_SetTargeted(true);
            }
            actor->AddChange(0x80000000);
        }
    }
    return true;
}
}   // namespace f4m_1404fb400

// @f4 0x1404fb550
// Script::StopLookFunction   tesscriptfunctions.cpp:8042
namespace f4m_1404fb560 {
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);
uint64_t ExtraDataList_SetHeadTrackTargetExtra(uint64_t, uint64_t);
uint64_t AIProcess_ClearScriptHeadTrackTarget(uint64_t, uint64_t);
uint64_t Actor_ClearLookAtTarget(uint64_t);
uint64_t AIProcess_SetPathLookAtTarget(uint64_t, uint64_t);

extern unsigned char DAT_1436cc750[];
extern unsigned char DAT_1436cb328[];
extern uint32_t BSUntypedPointerHandle_hNull;

uint8_t Script_StopLookFunction(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint32_t outputValue1;
    if (!(arg3 == 0)) {
        const uint64_t callResult481 = RTDynamicCast(arg3, 0, reinterpret_cast<uintptr_t>(DAT_1436cb328), reinterpret_cast<uintptr_t>(DAT_1436cc750), 0);
        if (!(callResult481 == 0)) {
            const uint32_t value611 = BSUntypedPointerHandle_hNull;
            outputValue1 = value611;
            const uint64_t value761 = *reinterpret_cast<const uint64_t*>(callResult481 + 0x100);
            ExtraDataList_SetHeadTrackTargetExtra(value761, reinterpret_cast<uintptr_t>(&outputValue1));
            const uint64_t value881 = *reinterpret_cast<const uint64_t*>(callResult481 + 0x300);
            if (!(value881 == 0)) {
                AIProcess_ClearScriptHeadTrackTarget(value881, callResult481);
                Actor_ClearLookAtTarget(callResult481);
                const uint32_t value1161 = BSUntypedPointerHandle_hNull;
                const uint64_t value1221 = *reinterpret_cast<const uint64_t*>(callResult481 + 0x300);
                outputValue1 = value1161;
                AIProcess_SetPathLookAtTarget(value1221, reinterpret_cast<uintptr_t>(&outputValue1));
            }
        }
    }
    return 1;
}
}   // namespace f4m_1404fb560

// @f4 0x1404fb9c0
// Script::OnHitWithFunction   tesscriptfunctions.cpp:8444
namespace f4m_1404fb9d0 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;

// src: PC_PDB_2019 ScriptLocals, f4decomp_symbols.json
class ScriptLocals {
public:
    bool CheckActionFlag(TESForm* apForm, uint32_t auiFlag);
};

namespace {
// Sets the return value when a form of the list carries the action flag.  src: PC_PDB_2019 `anonymous-namespace'::CheckFlagFunctor
struct CheckFlagFunctor {
    TESObjectREFR& rRefObject;
    ScriptLocals& rScriptLocals;
    float& rReturnValue;
};
}

// A list of forms.  src: PC_PDB_2019 BGSListForm
class BGSListForm : public TESForm {
public:
    // ForEachInList<CheckFlagFunctor>.  src: PC_PDB_2019 0x140514ac0
    void BGSListForm_ForEachInList(CheckFlagFunctor& arFunc);
};

class Script;

// A script.  src: PC_PDB_2019 Script, f4decomp_symbols.json
class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, uint32_t& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool OnHitWithFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

// src: PC_PDB_2019 0x1404fb9d0
bool Script::OnHitWithFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    TESForm* phitform = nullptr;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &phitform)) {
        return false;
    }
    if (phitform && phitform->cFormType == 0x5e) {
        CheckFlagFunctor func = { *apRefObject, *apScriptLocals, afReturnValue };
        static_cast<BGSListForm*>(phitform)->BGSListForm_ForEachInList(func);
    } else {
        afReturnValue = 0.0f;
        if (apRefObject && apScriptLocals && apScriptLocals->CheckActionFlag(phitform, 0x100)) {
            afReturnValue = 1.0f;
        }
    }
    return true;
}
}   // namespace f4m_1404fb9d0

// @f4 0x1404fc540
// Script::EnablePlayerControlsFunction   tesscriptfunctions.cpp:8773
namespace f4m_1404fc550 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: an input enable layer
struct BSInputEnableLayer {
    uint32_t m_layerID;                 // 00
};

// stand-in: BSInputEnableManager
class BSInputEnableManager {
public:
    void BSInputEnableManager_AllocateNewLayer(BSInputEnableLayer** layer, const char* name);   // creates an input layer
    void BSInputEnableManager_EnableUserEvent(uint32_t layerID, uint32_t userEvents, bool enable, int32_t context);   // enables user events on a layer
    void BSInputEnableManager_EnableOtherEvent(uint32_t layerID, uint32_t otherEvents, bool enable, int32_t context);  // enables other events on a layer
};

extern BSInputEnableManager* DAT_1458d0780;     // the input enable manager singleton
extern BSInputEnableLayer* ScriptUtil_pEnableLayer;       // the input layer of console and old script commands

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: EnablePlayerControls)
bool Cmd_EnablePlayerControls_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    uint32_t movement = 1;
    uint32_t activate = 1;
    uint32_t fighting = 1;
    uint32_t camSwitch = 1;
    uint32_t looking = 1;
    uint32_t sneaking = 1;
    uint32_t menu = 1;
    uint32_t journalTabs = 1;
    uint32_t vats = 1;
    uint32_t favorites = 1;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &movement,
            &fighting, &camSwitch, &looking, &sneaking, &menu, &activate, &journalTabs, &vats, &favorites))
        return false;
    uint32_t userEvents = 0;
    uint32_t otherEvents = 0;
    if (movement)
        userEvents |= 0x401;
    if (fighting)
        userEvents |= 0x40;
    if (looking)
        userEvents |= 2;
    if (sneaking)
        userEvents |= 0x80;
    if (menu)
        userEvents |= 0x100;
    if (camSwitch)
        otherEvents |= 8;
    if (journalTabs)
        otherEvents |= 1;
    if (activate)
        otherEvents |= 2;
    if (vats)
        otherEvents |= 0x10;
    if (favorites)
        otherEvents |= 0x20;
    if (!ScriptUtil_pEnableLayer)
        DAT_1458d0780->BSInputEnableManager_AllocateNewLayer(&ScriptUtil_pEnableLayer, "Console/old script system");
    if (ScriptUtil_pEnableLayer) {
        if (userEvents)
            DAT_1458d0780->BSInputEnableManager_EnableUserEvent(ScriptUtil_pEnableLayer->m_layerID, userEvents, true, 3);
        if (otherEvents)
            DAT_1458d0780->BSInputEnableManager_EnableOtherEvent(ScriptUtil_pEnableLayer->m_layerID, otherEvents, true, 3);
    }
    return true;
}
}   // namespace f4m_1404fc550

// @f4 0x1404fc730
// Script::DisablePlayerControlsFunction   tesscriptfunctions.cpp:8825
namespace f4m_1404fc740 {
struct Console;
struct TESObjectREFR;
struct SettingsManager;

struct SettingHandle {
    int id;
};

extern SettingsManager* DAT_1458d0780;
extern SettingHandle* ScriptUtil_pEnableLayer;

extern bool Script_ParseParameters(void* context, void* source, Console* console, TESObjectREFR* target, void* argument4,
                          void* argument5, void* argument6, int* flagA, int* flagB, int* flagC, int* flagD,
                          int* flagE, int* flagF, int* flagG, int* flagH, int* flagI, int* flagJ);
extern void BSInputEnableManager_AllocateNewLayer(SettingsManager* manager, SettingHandle** handle, const char* name);
extern void BSInputEnableManager_EnableUserEvent(SettingsManager* manager, int id, uint32_t flags, int unused, int mode);
extern void BSInputEnableManager_EnableOtherEvent(SettingsManager* manager, int id, uint32_t flags, int unused, int mode);

bool Script_DisablePlayerControlsFunction(void* context, void* source, TESObjectREFR* target, void* argument4, void* argument5,
                   void* argument6, float* result, Console* console)
{
    int flagA = 1;
    int flagG = 1;
    int flagB = 1;
    int flagC = 0;
    int flagD = 0;
    int flagE = 0;
    int flagF = 0;
    int flagH = 0;
    int flagI = 1;
    int flagJ = 1;
    if (!Script_ParseParameters(context, source, console, target, argument4, argument5, argument6, &flagA, &flagB, &flagC,
                       &flagD, &flagE, &flagF, &flagG, &flagH, &flagI, &flagJ))
        return false;
    uint32_t first = 0;
    if (flagA)
        first = 0x401;
    if (flagB)
        first |= 0x40;
    if (flagD)
        first |= 2;
    if (flagE)
        first |= 0x80;
    if (flagF)
        first |= 0x100;
    uint32_t second = 0;
    if (flagC)
        second = 8;
    if (flagH)
        second |= 1;
    if (flagG)
        second |= 2;
    if (flagI)
        second |= 0x10;
    if (flagJ)
        second |= 0x20;
    if (!ScriptUtil_pEnableLayer)
        BSInputEnableManager_AllocateNewLayer(DAT_1458d0780, &ScriptUtil_pEnableLayer, "Console/old script system");
    if (ScriptUtil_pEnableLayer) {
        if (first)
            BSInputEnableManager_EnableUserEvent(DAT_1458d0780, ScriptUtil_pEnableLayer->id, first, 0, 3);
        if (second)
            BSInputEnableManager_EnableOtherEvent(DAT_1458d0780, ScriptUtil_pEnableLayer->id, second, 0, 3);
    }
    return true;
}
}   // namespace f4m_1404fc740

// @f4 0x1404fc910
// Script::GetPlayerControlsDisabledFunction   tesscriptfunctions.cpp:8876
namespace f4m_1404fc920 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;

// stand-in: what a condition function is evaluated on
struct ConditionCheckParams {
    void ConditionCheckParams_ctor_2();               // the constructor: no subject or target

    uint8_t data[0x70];
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool Script_GetPlayerControlsDisabledConditionFunction(ConditionCheckParams& params, void* controls, void* param2, float& result);  // the condition

// src: string in the executable (console command table: GetPlayerControlsDisabled)
bool Cmd_GetPlayerControlsDisabled_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result,
    uint32_t& opcodeOffset)
{
    uint32_t controls = 0;
    uint32_t movement = 1;
    uint32_t activate = 1;
    uint32_t fighting = 1;
    uint32_t cameraSwitch = 1;
    uint32_t looking = 1;
    uint32_t sneaking = 1;
    uint32_t menu = 1;
    uint32_t journalTabs = 1;
    uint32_t vats = 1;
    uint32_t favorites = 1;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &movement,
            &fighting, &cameraSwitch, &looking, &sneaking, &menu, &activate, &journalTabs, &vats, &favorites))
        return false;

    if (movement)
        controls = 0x401;
    if (fighting)
        controls |= 0x40;
    if (looking)
        controls |= 0x2;
    if (sneaking)
        controls |= 0x80;
    if (menu)
        controls |= 0x100;

    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_2();
    Script_GetPlayerControlsDisabledConditionFunction(params, (void*)(uintptr_t)controls, 0, result);
    return true;
}
}   // namespace f4m_1404fc920

// @f4 0x1404fccc0
// Script::PlayIdleFunction   tesscriptfunctions.cpp:8970
namespace f4m_1404fccd0 {
// src: RTTI
class TESForm {
public:
    virtual ~TESForm();

    uint8_t unk08[0x12];
    uint8_t formType;
};

// src: RTTI
class TESIdleForm : public TESForm {
};

struct IdleManager1404fccd0;

struct Actor1404fccd0 {
    uint8_t unk000[0x1a];
    uint8_t formType;
    uint8_t unk01B[0x2e5];
    IdleManager1404fccd0* idleManager;
};

bool Script_ParseParameters(void* arg1, void* arg2, void* arg8, Actor1404fccd0* target, void* arg4, void* arg5, void* arg6,
                   char* buffer, void** extra);
TESForm* TESForm_GetFormByEditorID(const char* name);
bool AIProcess_SetupSpecialIdle(IdleManager1404fccd0* manager, Actor1404fccd0* actor, uint32_t type, TESIdleForm* idle,
                   bool queue, void* extra);

// Resolves an idle by name for an actor target and plays it; anything else counts as handled.
bool Script_PlayIdleFunction(void* arg1, void* arg2, Actor1404fccd0* target, void* arg4, void* arg5, void* arg6, void* arg7,
                   void* arg8)
{
    Actor1404fccd0* actor = nullptr;
    if (target && target->formType == 0x41)
        actor = target;
    void* extra = nullptr;
    if (actor && actor->idleManager) {
        char name[0x200];
        if (Script_ParseParameters(arg1, arg2, arg8, target, arg4, arg5, arg6, name, &extra)) {
            TESIdleForm* idle = dynamic_cast<TESIdleForm*>(TESForm_GetFormByEditorID(name));
            if (idle) {
                IdleManager1404fccd0* manager = actor->idleManager;
                return AIProcess_SetupSpecialIdle(manager, actor, 0x35, idle, true, extra);
            }
        }
    }
    return true;
}
}   // namespace f4m_1404fccd0

// @f4 0x1404fd040
// Script::IsWeaponSkillTypeFunction   tesscriptfunctions.cpp:9184
namespace f4m_1404fd050 {
struct Localm88;

struct Member10_Localm88
{
	char data[0x8];
};

struct Localm88
{
	int u0;
	char pad04[0xc];
	Member10_Localm88 k10;
	char pad18[0x68];
};

unsigned char Script_ParseParameters(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, void*);
void ConditionCheckParams_ctor(void*, unsigned __int64);
unsigned char Script_IsWeaponSkillTypeConditionFunction(void*, unsigned __int64, unsigned int, unsigned __int64);

unsigned char Script_IsWeaponSkillTypeFunction(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, unsigned __int64 auiArg6, unsigned __int64 auiArg7)
{
	Localm88 kLocalm88;
	kLocalm88.u0 = 0;
	unsigned char r0 = Script_ParseParameters(auiArg0, auiArg1, auiArg7, auiArg2, auiArg3, auiArg4, auiArg5, &kLocalm88);
	if (!(unsigned char)r0)
	{
	return (unsigned char)r0;
	}
	if (auiArg2)
	{
	ConditionCheckParams_ctor(&kLocalm88.k10, auiArg2);
	unsigned char r2 = Script_IsWeaponSkillTypeConditionFunction(&kLocalm88.k10, kLocalm88.u0, 0, auiArg6);
	return (unsigned char)r2;
	}
	return 1;
}
}   // namespace f4m_1404fd050

// @f4 0x1404fd310
// Script::LockFunction   tesscriptfunctions.cpp:9263
namespace f4m_1404fd320 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESForm;

// stand-in: REFR_LOCK (the lock data of a door or container)
struct REFR_LOCK {
    void REFR_LOCK_SetLocked(bool locked);    // locks or unlocks

    int8_t m_baseLevel;                 // 00
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    virtual void vf000(); virtual void vf008(); virtual void vf010(); virtual void vf018();
    virtual void vf020(); virtual void vf028(); virtual void vf030(); virtual void vf038();
    virtual void vf040(); virtual void vf048(); virtual void vf050(); virtual void vf058();
    virtual void vf060(); virtual void vf068(); virtual void vf070(); virtual void vf078();
    virtual void vf080(); virtual void vf088(); virtual void vf090(); virtual void vf098();
    virtual void vf0A0(); virtual void vf0A8(); virtual void vf0B0(); virtual void vf0B8();
    virtual void vf0C0(); virtual void vf0C8(); virtual void vf0D0(); virtual void vf0D8();
    virtual void vf0E0(); virtual void vf0E8(); virtual void vf0F0(); virtual void vf0F8();
    virtual void vf100(); virtual void vf108(); virtual void vf110(); virtual void vf118();
    virtual void vf120(); virtual void vf128(); virtual void vf130(); virtual void vf138();
    virtual void vf140();
    virtual void SetHasChanged(bool changed);

    REFR_LOCK* TESObjectREFR_GetLock();         // the reference's lock
    REFR_LOCK* TESObjectREFR_AddLock();         // adds a lock to the reference
    bool TESObjectREFR_GetAction(int32_t state);  // whether the reference's open state is this one
    void BGSOpenCloseForm_SetOpenState(int32_t state, bool snap);  // sets the open state
    void TESObjectREFR_AddLockChange();               // updates the lock's 3D state
    TESObjectREFR* TESObjectREFR_GetTeleport();     // the door on the other side
    const char* TESObjectREFR_GetBaseFullName();        // the reference's display name
    void DoorTeleportData_SetConnectedCellsPublic(TESObjectREFR* from, bool unlocked);    // copies the lock state from the linked door
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: Lock)
bool Cmd_Lock_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    if (!thisObj)
        return false;
    int32_t level = 0;
    int32_t linkedDoors = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &level,
            &linkedDoors))
        return false;
    if (thisObj->TESObjectREFR_GetAction(4))
        thisObj->BGSOpenCloseForm_SetOpenState(0, true);
    REFR_LOCK* lock = thisObj->TESObjectREFR_GetLock();
    if (!lock)
        lock = thisObj->TESObjectREFR_AddLock();
    if (lock) {
        if (level)
            lock->m_baseLevel = (int8_t)level;
        lock->REFR_LOCK_SetLocked(true);
        thisObj->TESObjectREFR_AddLockChange();
        if (linkedDoors > 0) {
            TESObjectREFR* door = thisObj->TESObjectREFR_GetTeleport();
            if (door)
                door->DoorTeleportData_SetConnectedCellsPublic(thisObj, false);
        }
        thisObj->SetHasChanged(true);
    }
    if (Script_m_bSystemOutput) {
        ConsoleLog* log = DAT_1458e0ae0;
        log->ConsoleLog_PrintLine("Locked %s with lock level %d", thisObj->TESObjectREFR_GetBaseFullName(), level);
    }
    return true;
}
}   // namespace f4m_1404fd320

// @f4 0x1404fd470
// Script::UnlockFunction   tesscriptfunctions.cpp:9320
namespace f4m_1404fd480 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESForm;

// stand-in: REFR_LOCK (the lock data of a door or container)
struct REFR_LOCK {
    void REFR_LOCK_SetLocked(bool locked);    // locks or unlocks
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    virtual void vf000(); virtual void vf008(); virtual void vf010(); virtual void vf018();
    virtual void vf020(); virtual void vf028(); virtual void vf030(); virtual void vf038();
    virtual void vf040(); virtual void vf048(); virtual void vf050(); virtual void vf058();
    virtual void vf060(); virtual void vf068(); virtual void vf070(); virtual void vf078();
    virtual void vf080(); virtual void vf088(); virtual void vf090(); virtual void vf098();
    virtual void vf0A0(); virtual void vf0A8(); virtual void vf0B0(); virtual void vf0B8();
    virtual void vf0C0(); virtual void vf0C8(); virtual void vf0D0(); virtual void vf0D8();
    virtual void vf0E0(); virtual void vf0E8(); virtual void vf0F0(); virtual void vf0F8();
    virtual void vf100(); virtual void vf108(); virtual void vf110(); virtual void vf118();
    virtual void vf120(); virtual void vf128(); virtual void vf130(); virtual void vf138();
    virtual void vf140();
    virtual void SetHasChanged(bool changed);

    REFR_LOCK* TESObjectREFR_GetLock();         // the reference's lock
    void TESObjectREFR_AddLockChange();               // updates the lock's 3D state
    TESObjectREFR* TESObjectREFR_GetTeleport();     // the door on the other side
    const char* TESObjectREFR_GetBaseFullName();        // the reference's display name
    void DoorTeleportData_SetConnectedCellsPublic(TESObjectREFR* from, bool unlocked);    // copies the lock state from the linked door
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: UnLock)
bool Cmd_UnLock_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    if (!thisObj)
        return false;
    int32_t linkedDoors = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &linkedDoors))
        return false;
    REFR_LOCK* lock = thisObj->TESObjectREFR_GetLock();
    if (lock) {
        lock->REFR_LOCK_SetLocked(false);
        thisObj->TESObjectREFR_AddLockChange();
        if (linkedDoors > 0) {
            TESObjectREFR* door = thisObj->TESObjectREFR_GetTeleport();
            if (door)
                door->DoorTeleportData_SetConnectedCellsPublic(thisObj, true);
        }
        thisObj->SetHasChanged(true);
    }
    if (Script_m_bSystemOutput) {
        ConsoleLog* log = DAT_1458e0ae0;
        log->ConsoleLog_PrintLine("Unlocked %s ", thisObj->TESObjectREFR_GetBaseFullName());
    }
    return true;
}
}   // namespace f4m_1404fd480

// @f4 0x1404fd570
// Script::GetCrimeFunction   tesscriptfunctions.cpp:9391
namespace f4m_1404fd580 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;

// stand-in: what a condition function is evaluated on
struct ConditionCheckParams {
    void ConditionCheckParams_ctor(TESObjectREFR* subject);     // the constructor: subject reference, no target

    uint8_t data[0x70];
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool Script_GetCrimeConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);   // the condition

// src: string in the executable (console command table: GetCrime)
bool Cmd_GetCrime_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    result = 0;
    TESObjectREFR* criminal = 0;
    int32_t crimeType = -1;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &criminal,
            &crimeType))
        return false;

    if (thisObj) {
        ConditionCheckParams params;
        params.ConditionCheckParams_ctor(thisObj);
        return Script_GetCrimeConditionFunction(params, criminal, (void*)(intptr_t)crimeType, result);
    }
    return true;
}
}   // namespace f4m_1404fd580

// @f4 0x1404fd650
// Script::GetCrimeKnownFunction   tesscriptfunctions.cpp:9364
namespace f4m_1404fd660 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: the process lists (only the crime query is used here)
class ProcessLists {
public:
    // whether the witness knows of a crime of this type by the criminal against the victim
    bool ProcessLists_IsCrimeinGlobalCrimeList(Actor* victim, Actor* criminal, Actor* witness, uint32_t crimeType, void* param5,
        uint32_t param6);
};

extern ProcessLists* DAT_1458cee98;                 // the process lists singleton

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: GetCrimeKnown)
bool Cmd_GetCrimeKnown_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    result = 0;
    uint32_t crimeType = 0;
    Actor* criminal = 0;
    Actor* victim = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &crimeType,
            &criminal, &victim))
        return false;

    ProcessLists* processLists = DAT_1458cee98;
    if (processLists->ProcessLists_IsCrimeinGlobalCrimeList(victim, criminal, dynamic_cast<Actor*>(thisObj), crimeType, 0, 0))
        result = 1.0f;
    return true;
}
}   // namespace f4m_1404fd660

// @f4 0x1404fdb60
// Script::RemoveFlamesFunction   tesscriptfunctions.cpp:9612
namespace f4m_1404fdb70 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: NiAVObject (only the virtual at 0x20 is used here)
class NiAVObject {
public:
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual NiAVObject* vf20();         // 20
};

bool TESObjectREFR_RemoveAddonNodes(NiAVObject* object);             // removes the flames attached to a 3D object

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    virtual void vf000();
    virtual void vf008();
    virtual void vf010();
    virtual void vf018();
    virtual void vf020();
    virtual void vf028();
    virtual void vf030();
    virtual void vf038();
    virtual void vf040();
    virtual void vf048();
    virtual void vf050();
    virtual void vf058();
    virtual void vf060();
    virtual void vf068();
    virtual void vf070();
    virtual void vf078();
    virtual void vf080();
    virtual void vf088();
    virtual void vf090();
    virtual void vf098();
    virtual void vf0a0();
    virtual void vf0a8();
    virtual void vf0b0();
    virtual void vf0b8();
    virtual void vf0c0();
    virtual void vf0c8();
    virtual void vf0d0();
    virtual void vf0d8();
    virtual void vf0e0();
    virtual void vf0e8();
    virtual void vf0f0();
    virtual void vf0f8();
    virtual void vf100();
    virtual void vf108();
    virtual void vf110();
    virtual void vf118();
    virtual void vf120();
    virtual void vf128();
    virtual void vf130();
    virtual void vf138();
    virtual void vf140();
    virtual void vf148();
    virtual void vf150();
    virtual void vf158();
    virtual void vf160();
    virtual void vf168();
    virtual void vf170();
    virtual void vf178();
    virtual void vf180();
    virtual void vf188();
    virtual void vf190();
    virtual void vf198();
    virtual void vf1a0();
    virtual void vf1a8();
    virtual void vf1b0();
    virtual void vf1b8();
    virtual void vf1c0();
    virtual void vf1c8();
    virtual void vf1d0();
    virtual void vf1d8();
    virtual void vf1e0();
    virtual void vf1e8();
    virtual void vf1f0();
    virtual void vf1f8();
    virtual void vf200();
    virtual void vf208();
    virtual void vf210();
    virtual void vf218();
    virtual void vf220();
    virtual void vf228();
    virtual void vf230();
    virtual void vf238();
    virtual void vf240();
    virtual void vf248();
    virtual void vf250();
    virtual void vf258();
    virtual void vf260();
    virtual void vf268();
    virtual void vf270();
    virtual void vf278();
    virtual void vf280();
    virtual void vf288();
    virtual void vf290();
    virtual void vf298();
    virtual void vf2a0();
    virtual void vf2a8();
    virtual void vf2b0();
    virtual void vf2b8();
    virtual void vf2c0();
    virtual void vf2c8();
    virtual void vf2d0();
    virtual void vf2d8();
    virtual void vf2e0();
    virtual void vf2e8();
    virtual void vf2f0();
    virtual void vf2f8();
    virtual void vf300();
    virtual void vf308();
    virtual void vf310();
    virtual void vf318();
    virtual void vf320();
    virtual void vf328();
    virtual void vf330();
    virtual void vf338();
    virtual void vf340();
    virtual void vf348();
    virtual void vf350();
    virtual void vf358();
    virtual void vf360();
    virtual void vf368();
    virtual void vf370();
    virtual void vf378();
    virtual void vf380();
    virtual void vf388();
    virtual void vf390();
    virtual void vf398();
    virtual void vf3a0();
    virtual void vf3a8();
    virtual void vf3b0();
    virtual void vf3b8();
    virtual void vf3c0();
    virtual void vf3c8();
    virtual void vf3d0();
    virtual void vf3d8();
    virtual void vf3e0();
    virtual void vf3e8();
    virtual void vf3f0();
    virtual void vf3f8();
    virtual void vf400();
    virtual void vf408();
    virtual void vf410();
    virtual void vf418();
    virtual void vf420();
    virtual void vf428();
    virtual void vf430();
    virtual void vf438();
    virtual void vf440();
    virtual void vf448();
    virtual void vf450();
    virtual void vf458();
    virtual NiAVObject* vf460();        // 460 the current 3D
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: RemoveFlames)
bool Cmd_RemoveFlames_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    if (thisObj && thisObj->vf460()) {
        NiAVObject* root = thisObj->vf460();
        if (root)
            result = (float)TESObjectREFR_RemoveAddonNodes(root->vf20());
        if (Script_m_bSystemOutput)
            DAT_1458e0ae0->ConsoleLog_PrintLine("RemoveFlames >> %0.2f", result);
    }
    return true;
}
}   // namespace f4m_1404fdb70

// @f4 0x1404fdc60
// Script::MoveToFunction   tesscriptfunctions.cpp:9755
namespace f4m_1404fdc70 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: the queue of script commands that run later on the main thread
class TaskQueueInterface {
public:
    void TaskQueueInterface_QueueScriptFunctionCall(uint32_t opcode, TESObjectREFR* ref, ...);   // queues a script command for the reference
};

extern TaskQueueInterface* TaskQueueInterface_pInstance;   // the task queue singleton

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: MoveToMarker)
bool Cmd_MoveToMarker_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESObjectREFR* marker = 0;
    float x = 0;
    float y = 0;
    float z = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &marker,
            &x, &y, &z))
        return false;
    if (marker)
        TaskQueueInterface_pInstance->TaskQueueInterface_QueueScriptFunctionCall(0x109e, thisObj, marker, x, y, z);
    return true;
}
}   // namespace f4m_1404fdc70

// @f4 0x1404fe2f0
// Script::WakeUpPCFunction   tesscriptfunctions.cpp:9851
namespace f4m_1404fe300 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: PlayerCharacter
class PlayerCharacter {
public:
    bool IsSleeping() const { return (m_flagsdfd & 4) != 0; }
    void PlayerCharacter_InterruptSleep();               // wakes the player up now
    void PlayerCharacter_Sleep(int32_t hours);  // wakes the player up after some hours

    uint8_t pad000[0xdfd];
    uint8_t m_flagsdfd;                 // dfd
};

extern PlayerCharacter* pPlayer;              // the player

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: WakeUpPC)
bool Cmd_WakeUpPC_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    int32_t hours = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &hours))
        return false;
    if (pPlayer->IsSleeping()) {
        if (hours < 0)
            hours = 0;
        if (hours == 0)
            pPlayer->PlayerCharacter_InterruptSleep();
        else
            pPlayer->PlayerCharacter_Sleep(hours);
    }
    return true;
}
}   // namespace f4m_1404fe300

// @f4 0x1404fe4d0
// Script::SelectPlayerSpellFunction   tesscriptfunctions.cpp:9935
namespace f4m_1404fe4e0 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;
class Actor;

// stand-in: TESForm (polymorphic, RTTI name used by dynamic_cast)
class TESForm {
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// stand-in: a SpellItem up to its TESFullName component
class SpellItemBase : public TESForm {
public:
    uint8_t pad20[0x68 - 0x20];
};

// stand-in: TESFullName (only the name getter is used here)
class TESFullName {
public:
    virtual ~TESFullName();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual const char* GetFullName();  // 40
};

// stand-in: SpellItem
class SpellItem : public SpellItemBase, public TESFullName {};

// stand-in: ActorEquipManager (only the spell equip is used here)
class ActorEquipManager {
public:
    void ActorEquipManager_EquipSpell(Actor* actor, SpellItem* spell, uint32_t slot);  // equips a spell in a hand
};

extern ActorEquipManager* DAT_1459d75c8;            // the equip manager singleton
extern Actor* pPlayer;                        // the player

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SelectPlayerSpell)
bool Cmd_SelectPlayerSpell_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESForm* form = 0;
    uint32_t slot = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &form, &slot))
        return false;
    if (form && slot <= 3) {
        SpellItem* spell = dynamic_cast<SpellItem*>(form);
        if (spell)
            DAT_1459d75c8->ActorEquipManager_EquipSpell(pPlayer, spell, slot);
        if (Script_m_bSystemOutput)
            DAT_1458e0ae0->ConsoleLog_PrintLine("Player %s Spell set to %s", slot == 0 ? "Left" : "Right",
                !spell ? "NONE" : spell->GetFullName());
    }
    return true;
}
}   // namespace f4m_1404fe4e0

// @f4 0x1404fe5f0
// Script::EquipSpellFunction   tesscriptfunctions.cpp:9978
namespace f4m_1404fe600 {
class ScriptLocals;

// src: PC_PDB_2019 (SCRIPT_PARAMETER, 16 bytes)
struct SCRIPT_PARAMETER
{
    const char* pParamName;
    unsigned int eParamType;
    bool bOptional;
};

// src: PC_PDB_2019 (TESForm, 32 bytes: its form type at 0x1a)
class TESForm
{
public:
    virtual ~TESForm();

    char cFormData[0x1a - 0x08];
    unsigned char cFormType;   // 0x1a
    char cFormData1b[0x20 - 0x1b];
};

// src: PC_PDB_2019 (TESFullName: GetFullName in slot 8)
class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual const char* GetFullName() const;   // slot 8 (+0x40)
};

// The form part of a spell up to its name (MagicItem and its bases).
class MagicItemBase : public TESForm
{
public:
    char cData20[0x68 - 0x20];
};

// src: PC_PDB_2019 (SpellItem: its TESFullName at 0x68)
class SpellItem : public MagicItemBase, public TESFullName
{
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR : public TESForm
{
public:
    enum
    {
        FORM_TYPE_ACHR = 0x41
    };

    const char* GetBaseFullName() const;
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 (PlayerCharacter)
class PlayerCharacter : public Actor
{
};

namespace MagicSystem
{
    enum CastingSource
    {
        CASTING_SOURCE_LEFT_HAND = 0,
        CASTING_SOURCE_RIGHT_HAND = 1,
        CASTING_SOURCE_VOICE = 2,
        CASTING_SOURCE_INSTANT = 3
    };
}

// src: PC_PDB_2019 (ActorEquipManager)
class ActorEquipManager
{
public:
    bool EquipSpell(Actor* apActor, SpellItem* apSpell, MagicSystem::CastingSource aeSource);
};

// src: PC_PDB_2019 (ConsoleLog)
class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};

extern ActorEquipManager* DAT_1459d75c8;          // the equip manager
extern PlayerCharacter* pPlayer;            // the player
extern ConsoleLog* DAT_1458e0ae0;                 // the console log
extern __declspec(thread) bool Script_m_bSystemOutput;     // the thread's script runs from the console
extern const char DAT_142c59088[];                // "NONE"
extern const char DAT_142c4ffc0[];                // "Left"
extern const char DAT_142c4ffc8[];                // "Right"
extern const char DAT_142c9ac48[];                // "%s %s Spell set to %s"

// src: PC_PDB_2019 (Script)
class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset,
                                TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                ScriptLocals* apScriptLocals, ...);
    static bool EquipSpellFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
                                   TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals,
                                   float& afReturnValue, unsigned int& auiOffset);
};

// The EquipSpell console command: puts the spell in the given hand (casting source) and reports it in the console.
// src: PC_PDB_2019 0x1404fe600
bool Script::EquipSpellFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
                                TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals,
                                float& afReturnValue, unsigned int& auiOffset)
{
    bool bResult = true;
    Actor* pActor = apRefObject->cFormType == TESObjectREFR::FORM_TYPE_ACHR ? static_cast<Actor*>(apRefObject) : 0;
    if (pActor)
    {
        TESForm* pparamForm = 0;
        unsigned int iwhichHand = 0;
        if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pparamForm, &iwhichHand))
        {
            if (pparamForm && iwhichHand <= MagicSystem::CASTING_SOURCE_INSTANT)
            {
                SpellItem* pSpell = dynamic_cast<SpellItem*>(pparamForm);
                if (pSpell)
                    DAT_1459d75c8->EquipSpell(pPlayer, pSpell, static_cast<MagicSystem::CastingSource>(iwhichHand));
                if (Script_m_bSystemOutput)
                {
                    const char* pSpellName;
                    if (!pSpell)
                        pSpellName = DAT_142c59088;
                    else
                        pSpellName = pSpell->GetFullName();
                    ConsoleLog* pLog = DAT_1458e0ae0;
                    const char* pHand = iwhichHand == MagicSystem::CASTING_SOURCE_LEFT_HAND ? DAT_142c4ffc0 : DAT_142c4ffc8;
                    pLog->PrintLine(DAT_142c9ac48, pActor->GetBaseFullName(), pHand, pSpellName);
                }
            }
        }
        else
            bResult = false;
    }
    return bResult;
}
}   // namespace f4m_1404fe600

// @f4 0x1404fe970
// Script::WaitFunction   tesscriptfunctions.cpp:10159
namespace f4m_1404fe980 {
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();

    uint8_t unk008[0xF8];
    void*   extraList; // 0x100
    uint8_t unk108[0x8];
};

class Actor : public TESObjectREFR
{
public:
    uint8_t unk110[0x1F0];
    void*   currentProcess; // 0x300
};

struct TESPackage
{
    uint8_t unk00[0x24];
    uint8_t procedureType; // 0x24
};

bool        Script_ParseParameters(const void* paramInfo, const void* scriptData, uint32_t* opcodeOffsetPtr,
                          TESObjectREFR* thisObj, TESObjectREFR* containingObj, void* scriptObj, void* locals, ...);
TESPackage* Actor_GetPackageSetAsPcurrent(Actor* actor);
TESPackage* ExtraDataList_GetPackageExtra(void* extraList);
void        TESPackage_SetWaiting(TESPackage* package, bool enable);
void        AIProcess_SetProcedureIndexRunning(void* process, int32_t value);

// Execute handler of the "Wait" script command (one Package parameter): when the calling actor is running that
// package, updates it (and for procedure type 2 the actor's process) according to its procedure type.
// src: STRING "Wait" (script command table entry; named after the Fallout 3 / New Vegas command handlers)
bool Cmd_Wait_Execute(const void* paramInfo, const void* scriptData, TESObjectREFR* thisObj, TESObjectREFR* containingObj,
                      void* scriptObj, void* locals, double* result, uint32_t* opcodeOffsetPtr)
{
    TESPackage* package = NULL;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffsetPtr, thisObj, containingObj, scriptObj, locals, &package))
        return false;

    Actor* actor = dynamic_cast<Actor*>(thisObj);
    if (actor && package)
    {
        if (Actor_GetPackageSetAsPcurrent(actor) == package || ExtraDataList_GetPackageExtra(actor->extraList) == package)
        {
            uint8_t type = package->procedureType;
            if (type == 2)
            {
                TESPackage_SetWaiting(package, true);
                AIProcess_SetProcedureIndexRunning(actor->currentProcess, 2);
            }
            else if (type == 7 || type == 1)
            {
                TESPackage_SetWaiting(package, true);
            }
        }
    }
    return true;
}
}   // namespace f4m_1404fe980

// @f4 0x1404fec70
// Script::GetPlayerSleepHours   tesscriptfunctions.cpp:10254
namespace f4m_1404fec80 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: PlayerCharacter (only the fields used here)
struct PlayerCharacter {
    uint8_t pad000[0xb6c];
    uint32_t m_sleepSeconds;            // b6c
    uint8_t padb70[0xbac - 0xb70];
    int32_t m_amountSoldStolen;         // bac
    uint8_t padbb0[0xdfc - 0xbb0];
    uint8_t m_flagsDFC;                 // dfc (bit 5: show quest items)
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

extern PlayerCharacter* pPlayer;              // the player

// src: string in the executable (console command table: GetPCSleepHours)
bool Cmd_GetPCSleepHours_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    result = (float)(int32_t)((pPlayer->m_sleepSeconds + 3599) / 3600);
    return true;
}
}   // namespace f4m_1404fec80

// @f4 0x1404fed60
// Script::ModAmountStolenSoldFunction   tesscriptfunctions.cpp:10300
namespace f4m_1404fed70 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: PlayerCharacter (only the fields used here)
struct PlayerCharacter {
    uint8_t pad000[0xb6c];
    uint32_t m_sleepSeconds;            // b6c
    uint8_t padb70[0xbac - 0xb70];
    int32_t m_amountSoldStolen;         // bac
    uint8_t padbb0[0xdfc - 0xbb0];
    uint8_t m_flagsDFC;                 // dfc (bit 5: show quest items)
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

extern PlayerCharacter* pPlayer;              // the player

// src: string in the executable (console command table: ModAmountSoldStolen)
bool Cmd_ModAmountSoldStolen_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    int32_t amount = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &amount))
        return false;
    pPlayer->m_amountSoldStolen += amount;
    return true;
}
}   // namespace f4m_1404fed70

// @f4 0x1404fee70
// Script::SetPCExpelledFunction   tesscriptfunctions.cpp:10339
namespace f4m_1404fee80 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: TESFaction
class TESFaction {
public:
    void TESFaction_SetFlag(uint32_t flag, bool set);    // sets or clears a faction flag (4: the player is expelled)
};

// stand-in: the object TESObjectCELL_GetOwner runs on
class FactionStateHolder {
public:
    void TESObjectCELL_GetOwner();               // refreshes after a faction change
};

// stand-in: the singleton at pPlayer
struct FactionManager {
    uint8_t pad00[0xb8];
    FactionStateHolder* m_b8;           // b8
};

extern FactionManager* pPlayer;

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetPCExpelled)
bool Cmd_SetPCExpelled_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESFaction* faction = 0;
    int32_t expelled = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &faction, &expelled))
        return false;
    if (faction) {
        if (expelled) {
            faction->TESFaction_SetFlag(4, true);
            FactionStateHolder* holder = pPlayer->m_b8;
            if (holder) {
                holder->TESObjectCELL_GetOwner();
                return true;
            }
        } else {
            faction->TESFaction_SetFlag(4, false);
        }
    }
    return true;
}
}   // namespace f4m_1404fee80

// @f4 0x1404fefc0
// Script::SetPCFactionMurderFunction   tesscriptfunctions.cpp:10426
namespace f4m_1404fefd0 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;

// stand-in: TESFaction
class TESFaction {
public:
    void TESFaction_SetFlag(uint32_t flag, bool set);    // sets or clears a faction flag
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetPCFactionMurder)
bool Cmd_SetPCFactionMurder_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESFaction* faction = 0;
    int32_t murder = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &faction,
            &murder))
        return false;
    if (faction) {
        if (murder)
            faction->TESFaction_SetFlag(0x20, true);
        else
            faction->TESFaction_SetFlag(0x20, false);
    }
    return true;
}
}   // namespace f4m_1404fefd0

// @f4 0x1404ff220
// Script::SetPCFactionAttackFunction   tesscriptfunctions.cpp:10521
namespace f4m_1404ff230 {
struct Script;
struct ScriptEventList;
struct ScriptParameters;
struct WorldReference;

bool Script_ParseParameters(const ScriptParameters* parameters, const char* arguments,
                 uint32_t* offset, WorldReference* reference, WorldReference* callingReference,
                 Script* script, ScriptEventList* events, WorldReference** target, uint32_t* enabled);
void TESFaction_SetFlag(WorldReference* target, uint32_t flags, bool enabled);

bool Script_SetPCFactionAttackFunction(const ScriptParameters* parameters, const char* arguments,
                  WorldReference* reference, WorldReference* callingReference,
                  Script* script, ScriptEventList* events, double*, uint32_t* offset)
{
    WorldReference* target = 0;
    uint32_t enabled = 0;
    if (!Script_ParseParameters(parameters, arguments, offset, reference, callingReference, script, events, &target, &enabled))
        return false;

    if (target)
    {
        if (enabled)
            TESFaction_SetFlag(target, 0x10, true);
        else
            TESFaction_SetFlag(target, 0x10, false);
    }
    return true;
}
}   // namespace f4m_1404ff230

// @f4 0x1404ff2f0
// Script::SetDestroyedFunction   tesscriptfunctions.cpp:10565
namespace f4m_1404ff300 {
// Runs the check Script_ParseParameters and, when it succeeds and a target is given, tells the target whether the check
// reported a non-zero result.

struct CheckTarget
{
	void TESForm_SetDestroyed(bool a_flag);
};

bool Script_ParseParameters(void* a_first, void* a_second, void* a_eighth, CheckTarget* a_target, void* a_fourth,
                   void* a_fifth, void* a_sixth, int32_t* a_result);

bool Script_SetDestroyedFunction(void* a_first, void* a_second, CheckTarget* a_target, void* a_fourth, void* a_fifth, void* a_sixth,
                   void* a_seventh, void* a_eighth)
{
	int32_t result = 0;
	if (!Script_ParseParameters(a_first, a_second, a_eighth, a_target, a_fourth, a_fifth, a_sixth, &result))
		return false;
	if (a_target) {
		if (result)
			a_target->TESForm_SetDestroyed(true);
		else
			a_target->TESForm_SetDestroyed(false);
	}
	return true;
}
}   // namespace f4m_1404ff300

// @f4 0x1404ff380
// Script::GetActionRefFunction   tesscriptfunctions.cpp:10591
namespace f4m_1404ff390 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    TESObjectREFR* TESObjectREFR_GetActionRef();     // the reference's action reference

    uint8_t pad00[0x14];
    uint32_t m_formID;                  // 14
};

void Script_PutNumericIDInFloat(uint32_t& formID, float& result);   // stores a form ID as a script reference result

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetActionRef)
bool Cmd_GetActionRef_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    result = 0;
    uint32_t formID = 0;
    if (thisObj && thisObj->TESObjectREFR_GetActionRef()) {
        formID = thisObj->TESObjectREFR_GetActionRef()->m_formID;
        Script_PutNumericIDInFloat(formID, result);
    }
    if (Script_m_bSystemOutput)
        DAT_1458e0ae0->ConsoleLog_PrintLine("GetActionRef >> (%08x)", formID);
    return true;
}
}   // namespace f4m_1404ff390

// @f4 0x1404ff420
// Script::GetSelfFunction   tesscriptfunctions.cpp:10618
namespace f4m_1404ff430 {
struct ScriptParameters;
struct ScriptBytecode;
struct ScriptContext;
struct ScriptExecutionState;
struct ScriptLog;

struct FormHeader
{
    void* dispatch;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadFlags;
    uint8_t type;
};

struct ObjectReference
{
    FormHeader form;

    const FormHeader* BaseForm() const
    {
        return *reinterpret_cast<const FormHeader* const*>(
            reinterpret_cast<const unsigned char*>(this) + 0xe0);
    }
};

extern __declspec(thread) uint8_t Script_m_bSystemOutput;
extern ScriptLog* DAT_1458e0ae0;

bool TESObjectREFR_GetRefPersists(const ObjectReference* reference);
bool TESContainer_ContainerCanHoldType(uint8_t formType);
void Script_PutNumericIDInFloat(const uint32_t* formId, uint32_t* result);
void ConsoleLog_PrintLine(ScriptLog* log, const char* format, ...);

bool Script_GetSelfFunction(const ScriptParameters* parameters, ScriptBytecode* bytecode,
                   const ObjectReference* self, const ObjectReference* containingReference,
                   ScriptContext* context, ScriptExecutionState* state, uint32_t* result,
                   uint32_t* instructionOffset)
{
    *result = 0;
    uint32_t formId = 0;
    if (self && (TESObjectREFR_GetRefPersists(self) || !TESContainer_ContainerCanHoldType(self->BaseForm()->type)))
    {
        formId = self->form.formId;
        Script_PutNumericIDInFloat(&formId, result);
    }

    if (Script_m_bSystemOutput)
        ConsoleLog_PrintLine(DAT_1458e0ae0, "GetSelf >> (%08x)", formId);
    return true;
}
}   // namespace f4m_1404ff430

// @f4 0x1404ff4c0
// Script::GetContainerFunction   tesscriptfunctions.cpp:10715
namespace f4m_1404ff4d0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

void Script_PutNumericIDInFloat(uint32_t& formID, float& result);   // stores a form ID as a script reference result

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetContainer)
bool Cmd_GetContainer_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    result = 0;
    uint32_t formID = 0;
    if (thisObj && containingObj) {
        formID = containingObj->iFormID;
        Script_PutNumericIDInFloat(formID, result);
    }
    if (Script_m_bSystemOutput)
        DAT_1458e0ae0->ConsoleLog_PrintLine("GetContainer >>(%08x)", formID);
    return true;
}
}   // namespace f4m_1404ff4d0

// @f4 0x1404ff540
// Script::GetCombatTargetFunction   tesscriptfunctions.cpp:10649
namespace f4m_1404ff550 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: ActorHandle
struct ActorHandle {
    uint32_t m_handle;                  // 00
};

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// stand-in: TESObjectREFR (polymorphic, RTTI name used by dynamic_cast)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;                  // 14
    uint8_t pad18[0x20 - 0x18];
    BSHandleRefObject m_handleRefObject;    // 20
};

class Actor;

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint8_t pad30[0x380 - 0x30];
    ActorHandle m_combatTarget;         // 380
};

bool BSPointerHandleManagerInterface_GetSmartPointer(const ActorHandle& handle, Actor*& actor);    // looks up an actor by handle (adds a reference)

// looks up the actor a handle stands for; the caller releases it
inline Actor* LookupActor(const ActorHandle& handle)
{
    Actor* actor = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(handle, actor);
    return actor;
}

void Script_PutNumericIDInFloat(const uint32_t& formID, float& result);  // stores a form ID as a script result

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetCombatTarget)
bool Cmd_GetCombatTarget_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    result = 0;
    Actor* actor = dynamic_cast<Actor*>(thisObj);
    uint32_t formID = 0;
    if (actor) {
        ActorHandle handle = actor->m_combatTarget;
        Actor* target = LookupActor(handle);
        if (target) {
            formID = target->m_formID;
            Script_PutNumericIDInFloat(formID, result);
            target->m_handleRefObject.DecRefHandle();
        }
    }
    if (Script_m_bSystemOutput)
        DAT_1458e0ae0->ConsoleLog_PrintLine("GetCombatTarget >> (%08x)", formID);
    return true;
}
}   // namespace f4m_1404ff550

// @f4 0x1404ff630
// Script::GetPackageTargetFunction   tesscriptfunctions.cpp:10682
namespace f4m_1404ff640 {
extern __declspec(thread) bool Script_m_bSystemOutput;

struct Log1404ff640;
extern Log1404ff640* DAT_1458e0ae0;

// src: RTTI
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();

    uint8_t unk08[0xc];
    uint32_t formID;
    uint8_t unk18[0x8];
    struct HandleRef {
        virtual ~HandleRef();
        virtual void DeleteThis();

        volatile long refCount;
    } handleRef;
};

void* Actor_GetCurrentPackageTarget(Actor* actor, uint32_t* handle);
void BSPointerHandleManagerInterface_GetSmartPointer_2(void* handle, TESObjectREFR** reference);
void Script_PutNumericIDInFloat(const uint32_t* source, uint32_t* destination);
void ConsoleLog_PrintLine(Log1404ff640* log, const char* format, ...);

// Papyrus GetPackageTarget: the form id of the actor's current package target, 0 if none.
bool Script_GetPackageTargetFunction(void* vm, void* stackId, TESObjectREFR* self, void* arg4, void* arg5, void* arg6, uint32_t* result)
{
    *result = 0;
    Actor* actor = dynamic_cast<Actor*>(self);
    uint32_t formID = 0;
    if (actor) {
        uint32_t handle;
        void* targetHandle = Actor_GetCurrentPackageTarget(actor, &handle);
        TESObjectREFR* lookup = nullptr;
        BSPointerHandleManagerInterface_GetSmartPointer_2(targetHandle, &lookup);
        TESObjectREFR* target = lookup;
        if (target) {
            formID = target->formID;
            Script_PutNumericIDInFloat(&formID, result);
            TESObjectREFR::HandleRef* handleRef = &target->handleRef;
            if ((_InterlockedDecrement(&handleRef->refCount) & 0x3ff) == 0)
                handleRef->DeleteThis();
        }
    }
    if (Script_m_bSystemOutput)
        ConsoleLog_PrintLine(DAT_1458e0ae0, "GetPackageTarget >> (%08x)", formID);
    return true;
}
}   // namespace f4m_1404ff640

// @f4 0x1404ff720
// Script::GetParentRefFunction   tesscriptfunctions.cpp:10742
namespace f4m_1404ff730 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: ObjectRefHandle (returned by value)
struct ObjectRefHandle {
    ObjectRefHandle(const ObjectRefHandle& other);

    uint32_t m_handle;                  // 00
};

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    ObjectRefHandle TESObjectREFR_GetEnableStateParent();    // the handle of the enable state parent

    uint8_t pad00[0x14];
    uint32_t m_formID;                  // 14
    uint8_t pad18[0x20 - 0x18];
    BSHandleRefObject m_handleRefObject;    // 20
};

bool BSPointerHandleManagerInterface_GetSmartPointer_2(const ObjectRefHandle& handle, TESObjectREFR*& ref);  // looks up a reference by handle (adds a reference)

// looks up the reference a handle stands for; the caller releases it
inline TESObjectREFR* LookupReference(const ObjectRefHandle& handle)
{
    TESObjectREFR* ref = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_2(handle, ref);
    return ref;
}

void Script_PutNumericIDInFloat(const uint32_t& formID, float& result);  // stores a form ID as a script result

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetParentRef)
bool Cmd_GetParentRef_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    result = 0;
    uint32_t formID = 0;
    if (thisObj && thisObj->TESObjectREFR_GetEnableStateParent().m_handle != 0) {
        TESObjectREFR* parent = LookupReference(thisObj->TESObjectREFR_GetEnableStateParent());
        if (parent) {
            formID = parent->m_formID;
            Script_PutNumericIDInFloat(formID, result);
            parent->m_handleRefObject.DecRefHandle();
        }
    }
    if (Script_m_bSystemOutput)
        DAT_1458e0ae0->ConsoleLog_PrintLine("GetParentRef >> (%08x)", formID);
    return true;
}
}   // namespace f4m_1404ff730

// @f4 0x1404ff8b0
// Script::GetLinkedRefFunction   tesscriptfunctions.cpp:10799
namespace f4m_1404ff8c0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class BGSKeyword;

// stand-in: TESObjectREFR (only the form ID and the linked reference are used here)
class TESObjectREFR {
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* keyword);

    uint8_t pad00[0x14];
    uint32_t m_formID;                  // 14
};

void Script_PutNumericIDInFloat(uint32_t& formID, float& result);   // stores a form ID as a script reference result

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetLinkedRef)
bool Cmd_GetLinkedRef_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    result = 0;
    BGSKeyword* keyword = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &keyword))
        return false;
    uint32_t formID = 0;
    if (thisObj) {
        TESObjectREFR* linked = thisObj->GetLinkedRef(keyword);
        if (linked) {
            formID = linked->m_formID;
            Script_PutNumericIDInFloat(formID, result);
        }
    }
    if (Script_m_bSystemOutput)
        DAT_1458e0ae0->ConsoleLog_PrintLine("GetLinkedRef >> (%08x)", formID);
    return true;
}
}   // namespace f4m_1404ff8c0

// @f4 0x1404ff9a0
// Script::GetForceRun   tesscriptfunctions.cpp:10836
namespace f4m_1404ff9b0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: TESObjectREFR (polymorphic, RTTI name used by dynamic_cast)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool GetForceRun() const { return (m_boolFlags >> 29) & 1; }

    uint8_t pad08[0x130 - 0x08];
    uint32_t m_boolFlags;               // 130 (bit 29: force run, bit 30: force sneak)
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetForceRun)
bool Cmd_GetForceRun_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    result = 0;
    Actor* actor = dynamic_cast<Actor*>(thisObj);
    if (actor && actor->GetForceRun())
        result = 1.0f;
    if (Script_m_bSystemOutput)
        DAT_1458e0ae0->ConsoleLog_PrintLine("GetForceRun >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404ff9b0

// @f4 0x1404ffa40
// Script::SetForceRun   tesscriptfunctions.cpp:10860
namespace f4m_1404ffa50 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: TESObjectREFR (polymorphic, RTTI name used by dynamic_cast)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    void SetForceRun(bool forceRun)
    {
        if (forceRun)
            m_boolFlags |= 0x20000000;
        else
            m_boolFlags &= ~0x20000000;
    }

    uint8_t pad08[0x130 - 0x08];
    uint32_t m_boolFlags;               // 130 (bit 29: force run, bit 30: force sneak)
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: SetForceRun)
bool Cmd_SetForceRun_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    Actor* actor = dynamic_cast<Actor*>(thisObj);
    if (actor) {
        result = 1.0f;
        uint32_t forceRun = 0;
        if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &forceRun))
            return false;
        actor->SetForceRun(forceRun != 0);
        if (Script_m_bSystemOutput)
            DAT_1458e0ae0->ConsoleLog_PrintLine("SetForceRun >> %i", forceRun);
    }
    return true;
}
}   // namespace f4m_1404ffa50

// @f4 0x1404ffb60
// Script::GetForceSneak   tesscriptfunctions.cpp:10891
namespace f4m_1404ffb70 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: TESObjectREFR (polymorphic, RTTI name used by dynamic_cast)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool GetForceSneak() const { return (m_boolFlags >> 30) & 1; }

    uint8_t pad08[0x130 - 0x08];
    uint32_t m_boolFlags;               // 130 (bit 29: force run, bit 30: force sneak)
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetForceSneak)
bool Cmd_GetForceSneak_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    result = 0;
    Actor* actor = dynamic_cast<Actor*>(thisObj);
    if (actor && actor->GetForceSneak())
        result = 1.0f;
    if (Script_m_bSystemOutput)
        DAT_1458e0ae0->ConsoleLog_PrintLine("GetForceSneak >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404ffb70

// @f4 0x1404ffc00
// Script::SetForceSneak   tesscriptfunctions.cpp:10917
namespace f4m_1404ffc10 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: TESObjectREFR (polymorphic, RTTI name used by dynamic_cast)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    void SetForceSneak(bool forceSneak)
    {
        if (forceSneak)
            m_boolFlags |= 0x40000000;
        else
            m_boolFlags &= ~0x40000000;
    }

    uint8_t pad08[0x130 - 0x08];
    uint32_t m_boolFlags;               // 130 (bit 29: force run, bit 30: force sneak)
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: SetForceSneak)
bool Cmd_SetForceSneak_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    Actor* actor = dynamic_cast<Actor*>(thisObj);
    if (actor) {
        result = 1.0f;
        uint32_t forceSneak = 0;
        if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &forceSneak))
            return false;
        actor->SetForceSneak(forceSneak != 0);
        if (Script_m_bSystemOutput)
            DAT_1458e0ae0->ConsoleLog_PrintLine("SetForceSneak >> %i", forceSneak);
    }
    return true;
}
}   // namespace f4m_1404ffc10

// @f4 0x140500000
// Script::GetTargetHeightFunction   tesscriptfunctions.cpp:11101
namespace f4m_140500010 {
// src: reasoned
struct TargetRef {
    uint64_t unk[14];
};

// src: reasoned
extern uint64_t DAT_1458e0ae0;

// src: reasoned
extern __declspec(thread) uint8_t Script_m_bSystemOutput;

// src: reasoned
extern "C" bool Script_ParseParameters(const void* paramInfo,
                               const void* scriptData,
                               void* opcodeOffsetPtr,
                               void* thisObj,
                               void* containingObj,
                               void* scriptObj,
                               void* locals,
                               void** refOut);
extern "C" void ConditionCheckParams_ctor(TargetRef* target, void* thisObj);
extern "C" void Script_GetTargetHeightConditionFunction(TargetRef* target, void* refObj, uint32_t unusedFlag, float* result);
extern "C" void ConsoleLog_PrintLine(uint64_t logChannel, const char* fmt, ...);

// src: reasoned
bool Script_GetTargetHeightFunction(const void* paramInfo,
                   const void* scriptData,
                   void* thisObj,
                   void* containingObj,
                   void* scriptObj,
                   void* locals,
                   float* result,
                   void* opcodeOffsetPtr) {
    void* refOut = 0;
    if (!Script_ParseParameters(paramInfo,
                       scriptData,
                       opcodeOffsetPtr,
                       thisObj,
                       containingObj,
                       scriptObj,
                       locals,
                       &refOut)) {
        return false;
    }

    TargetRef target;
    ConditionCheckParams_ctor(&target, thisObj);
    Script_GetTargetHeightConditionFunction(&target, refOut, 0, result);

    if (Script_m_bSystemOutput) {
        ConsoleLog_PrintLine(DAT_1458e0ae0, "Target Height >> %0.2f", *result);
    }
    return true;
}
}   // namespace f4m_140500010

// @f4 0x1405000e0
// Script::GetDefaultOpenFunction   tesscriptfunctions.cpp:11129
namespace f4m_1405000f0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The GetDefaultOpen condition, evaluated into result.
bool Script_GetDefaultOpenConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetDefaultOpen" (help "Returns 1 if this object is open by default."), opcode 0x10d7; this is the
// command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates GetDefaultOpen on the calling reference; when it succeeds and console echo is on, prints the result.
bool Cmd_GetDefaultOpen_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(refObject);
    if (!Script_GetDefaultOpenConditionFunction(params, NULL, NULL, result)) {
        return false;
    }
    if (Script_m_bSystemOutput) {
        DAT_1458e0ae0->ConsoleLog_PrintLine("GetDefaultOpen >> %0.2f", result);
    }
    return true;
}
}   // namespace f4m_1405000f0

// @f4 0x140500170
// Script::SetDefaultOpenFunction   tesscriptfunctions.cpp:11148
namespace f4m_140500180 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

class ExtraDataList;

extern void* pSaveLoadGame;  // the save/load change tracker

// The base form class's virtual functions up to slot 14 (vtable offset 0x70); the earlier slots are not used here.
class TESFormVirtuals14 {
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
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void RemoveChange(uint32_t changeFlags);  // 13
    virtual void AddChange(uint32_t changeFlags);     // 14
};

bool TESObjectREFR_GetAction(TESObjectREFR* ref, uint32_t flag);     // whether a reference flag is set
void TESObjectREFR_SetAction(TESObjectREFR* ref, uint32_t flag);     // sets a reference flag
void TESObjectREFR_ClearAction(TESObjectREFR* ref, uint32_t flag);     // clears a reference flag
void ExtraDataList_RemoveSavedAnimation(ExtraDataList* extraList);              // updates the extra data after the change
void ExtraDataList_RemoveLastFinishedSequence(ExtraDataList* extraList);              // and refreshes it
bool BGSSaveLoadGame_GetChange(void* tracker, TESObjectREFR* ref, uint32_t changeFlags);  // whether the change differs from the saved state
void BGSOpenCloseForm_SetOpenState(TESObjectREFR* ref, bool open, bool unk);                 // opens or closes the reference

// src: STRING "SetDefaultOpen" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Sets whether the calling reference is open by default (reference flag 8), records the change for the save game when
// it changed, and opens or closes the reference to match.
bool Cmd_SetDefaultOpen_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t open = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &open)) {
        return false;
    }
    if (refObject) {
        const bool wasOpen = TESObjectREFR_GetAction(refObject, 8);
        if (open) {
            TESObjectREFR_SetAction(refObject, 8);
        } else {
            TESObjectREFR_ClearAction(refObject, 8);
        }
        const bool isOpen = TESObjectREFR_GetAction(refObject, 8);
        ExtraDataList_RemoveSavedAnimation(*reinterpret_cast<ExtraDataList**>(reinterpret_cast<char*>(refObject) + 0x100));
        ExtraDataList_RemoveLastFinishedSequence(*reinterpret_cast<ExtraDataList**>(reinterpret_cast<char*>(refObject) + 0x100));
        if (wasOpen != isOpen) {
            if (BGSSaveLoadGame_GetChange(pSaveLoadGame, refObject, 0x400000)) {
                reinterpret_cast<TESFormVirtuals14*>(refObject)->AddChange(0x400000);
            } else {
                reinterpret_cast<TESFormVirtuals14*>(refObject)->RemoveChange(0x400000);
            }
        }
        BGSOpenCloseForm_SetOpenState(refObject, isOpen, true);
    }
    if (Script_m_bSystemOutput) {
        DAT_1458e0ae0->ConsoleLog_PrintLine("SetDefaultOpen >> %i", open);
    }
    return true;
}
}   // namespace f4m_140500180

// @f4 0x1405002c0
// Script::SetOpenStateFunction   tesscriptfunctions.cpp:11206
namespace f4m_1405002d0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class ExtraDataList;
class TESForm;

// stand-in: TESObjectREFR (only the extra data is used here)
class TESObjectREFR {
public:
    int32_t BGSOpenCloseForm_GetOpenState();            // the open state (1-2 opening or open, 3-4 closing or closed)
    void TESObjectREFR_ActivateRef(TESObjectREFR* actionRef, TESForm* item, int32_t count, bool defaultProcessingOnly,
        bool fromScript, bool looping);  // activates the reference
    bool TESObjectREFR_SetLastFinishedSequence(const char* eventName);  // sends an animation graph event

    void* m_vtable;                     // 00
    uint8_t pad08[0x100 - 0x08];
    ExtraDataList* m_extraList;         // 100
};

bool RemoveSavedAnimationExtraData(ExtraDataList* list);

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetOpenState)
bool Cmd_SetOpenState_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    uint32_t open = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &open))
        return false;
    if (thisObj) {
        const char* eventName;
        if (open) {
            if (thisObj->BGSOpenCloseForm_GetOpenState() > 2)
                thisObj->TESObjectREFR_ActivateRef(0, 0, 1, false, false, false);
            eventName = "Open";
        } else {
            if (thisObj->BGSOpenCloseForm_GetOpenState() < 3)
                thisObj->TESObjectREFR_ActivateRef(0, 0, 1, false, false, false);
            eventName = "Close";
        }
        thisObj->TESObjectREFR_SetLastFinishedSequence(eventName);
        RemoveSavedAnimationExtraData(thisObj->m_extraList);
    }
    return true;
}
}   // namespace f4m_1405002d0

// @f4 0x1405003d0
// Script::ShowRaceMenu   tesscriptfunctions.cpp:11281
namespace f4m_1405003e0 {
struct ScriptParameter;
struct TESForm;
struct TESObjectREFR;
struct PlayerCharacter;
struct Script;
struct ScriptLocals;

extern PlayerCharacter* pPlayer;

bool Script_ParseParameters(const ScriptParameter* parameters, const uint8_t* bytecode, uint32_t* offset,
                  TESObjectREFR* subject, TESObjectREFR* containingReference, Script* script,
                  ScriptLocals* locals, ...);
void LooksMenuUtils_ShowLooksMenu(TESObjectREFR* subject, uint32_t mode, TESObjectREFR* firstReference,
                  TESObjectREFR* secondReference, TESForm* appearancePreset);

bool Script_ShowRaceMenu(const ScriptParameter* parameters, const uint8_t* bytecode, TESObjectREFR* subject,
                   TESObjectREFR* containingReference, Script* script, ScriptLocals* locals,
                   float*, uint32_t* offset)
{
    TESObjectREFR* appearanceSubject = nullptr;
    uint32_t mode = 0;
    TESForm* appearancePreset = nullptr;

    if (pPlayer && Script_ParseParameters(parameters, bytecode, offset, subject, containingReference,
                                       script, locals, &appearanceSubject, &mode, &appearancePreset))
    {
        LooksMenuUtils_ShowLooksMenu(appearanceSubject, mode, nullptr, nullptr, appearancePreset);
        return true;
    }
    return false;
}
}   // namespace f4m_1405003e0

// @f4 0x140500480
// Script::ShowBarterMenu   tesscriptfunctions.cpp:11345
namespace f4m_140500490 {
struct ParameterInfo;
class Script;
struct ScriptEventList;
class TESBoundObject
{
public:
    virtual ~TESBoundObject();
};
class BGSTalkingActivator : public TESBoundObject {};
struct ObjectReference
{
    uint8_t formHeader[0x1a];
    uint8_t formType;
    uint8_t referenceState[0xc5];
    TESBoundObject* baseObject;
};
struct Actor;

extern ObjectReference* pPlayer;
bool Script_ParseParameters(const ParameterInfo*, const void*, uint32_t*, ObjectReference*, ObjectReference*, Script*, ScriptEventList*, uint32_t*);
Actor* BGSTalkingActivator_GetTempRef(BGSTalkingActivator* activator);
void BarterMenu_OpenBarterMenu(Actor* actor);

bool Script_ShowBarterMenu(const ParameterInfo* parameters, const void* scriptData,
                   ObjectReference* subject, ObjectReference* container,
                   Script* script, ScriptEventList* eventList, double*,
                   uint32_t* opcodeOffset)
{
    uint32_t argument = 0;
    Script_ParseParameters(parameters, scriptData, opcodeOffset, subject, container, script, eventList, &argument);
    if (subject && subject != pPlayer)
    {
        Actor* actor = subject->formType == 0x41 ? reinterpret_cast<Actor*>(subject) : 0;
        if (!actor)
        {
            BGSTalkingActivator* activator = dynamic_cast<BGSTalkingActivator*>(subject->baseObject);
            if (activator)
                actor = BGSTalkingActivator_GetTempRef(activator);
        }
        if (actor)
            BarterMenu_OpenBarterMenu(actor);
    }
    return true;
}
}   // namespace f4m_140500490

// @f4 0x140500540
// Script::ShowGenericMenu   tesscriptfunctions.cpp:11376
namespace f4m_140500550 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
// opens a generic Scaleform menu
void GenericMenu_ShowGenericMenu(const char* movieName, const char* string1, const char* string2, int32_t int1, int32_t int2,
    TESObjectREFR* ref, void* callback, bool a8, bool a9);

// src: string in the executable (console command table: ShowGenericMenu)
bool Cmd_ShowGenericMenu_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    char movieName[260];                // the .swf name without ".swf"
    char string1[260];
    char string2[260];
    int32_t int1;
    int32_t int2;
    string1[0] = 0;
    string2[0] = 0;
    int1 = 0;
    int2 = 0;
    bool parsed = false;
    if (Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, movieName,
            string1, string2, &int1, &int2)) {
        parsed = true;
        GenericMenu_ShowGenericMenu(movieName, string1, string2, int1, int2, thisObj, 0, false, false);
    } else if (Script_m_bSystemOutput) {
        DAT_1458e0ae0->ConsoleLog_PrintLine("Failed to extract the parameters.");
    }
    return parsed;
}
}   // namespace f4m_140500550

// @f4 0x1405007a0
// Script::SetGhostFunction   tesscriptfunctions.cpp:11667
namespace f4m_1405007b0 {
struct ScriptParameter;
struct Script;
struct ScriptLocals;
struct ScriptLogger;

extern __declspec(thread) bool Script_m_bSystemOutput;
extern ScriptLogger* DAT_1458e0ae0;
bool Script_ParseParameters(const ScriptParameter* parameters, const char* bytecode,
                   uint32_t* offset, TESObjectREFR* subject, TESObjectREFR* container,
                   Script* script, ScriptLocals* locals, int32_t* ghost);
void Actor_SetGhost(Actor* actor, bool ghost);
void ConsoleLog_PrintLine(ScriptLogger* logger, const char* format, ...);

bool Script_SetGhostFunction(const ScriptParameter* parameters, const char* bytecode,
                   TESObjectREFR* subject, TESObjectREFR* container, Script* script,
                   ScriptLocals* locals, float*, uint32_t* offset)
{
    int32_t ghost = 0;
    bool parsed = Script_ParseParameters(parameters, bytecode, offset, subject, container, script, locals, &ghost);
    if (!parsed)
    {
        return parsed;
    }
    Actor* actor = dynamic_cast<Actor*>(subject);
    if (actor)
    {
        Actor_SetGhost(actor, ghost > 0);
    }
    if (Script_m_bSystemOutput)
    {
        ConsoleLog_PrintLine(DAT_1458e0ae0, "SetGhost >> %d", ghost);
    }
    return true;
}
}   // namespace f4m_1405007b0

// @f4 0x140500c30
// Script::UnEquipItemFunction   tesscriptfunctions.cpp:11830
namespace f4m_140500c40 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

class TESForm;
class Actor;
class PlayerCharacter;
class BGSEquipSlot;
class ActorEquipManager;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

extern PlayerCharacter* pPlayer;      // the player
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;        // the player's reference as the equip code compares it
extern ActorEquipManager* DAT_1459d75c8;    // the equip manager
extern const char* DAT_14372e570;           // the "unequipped" message word

// The reference as an actor (form type 0x41), or NULL.
inline Actor* AsActor(TESObjectREFR* ref)
{
    return reinterpret_cast<const uint8_t*>(ref)[0x1A] == 0x41 ? reinterpret_cast<Actor*>(ref) : NULL;
}

// The reference class's virtual functions up to slot 114 (vtable offset 0x390); the earlier slots are not used here.
class TESObjectREFRVirtuals114 {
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
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void PrepareItemChange(TESForm* item, void* unk);  // 114
};

// Shared, reference-counted instance data of an object (count at +8); the last release deletes it.
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();

    volatile long refCount;  // 08
};

// An object together with its instance data, holding a reference on the data.
class BGSObjectInstance {
public:
    BGSObjectInstance* BGSObjectInstance_ctor(TESForm* object, TBO_InstanceData* instanceData);  // constructor

    TESForm* object;                  // 00
    TBO_InstanceData* instanceData;   // 08
};

// A heap-allocated text buffer.
struct UnequipItemString {
    char* data;        // 00
    uint32_t sizes;    // 08
};

// Drops one reference on instance data (as an exchange-add), deleting it with the last one.
inline void UnequipItemRelease(TBO_InstanceData* data)
{
    if (data && _InterlockedExchangeAdd(&data->refCount, -1) - 1 == 0) {
        delete data;
    }
}

bool TESObjectREFR_WearingObject(TESObjectREFR* ref, TESForm* item, uint32_t* count);       // whether the reference holds the item
BGSEquipSlot* Actor_GetMagicEquipSlot(Actor* actor, uint32_t slot);                     // the actor's equip slot by index
// Unequips an object instance from an actor.
bool ActorEquipManager_UnequipObject(ActorEquipManager* manager, Actor* actor, BGSObjectInstance* instance, uint32_t count,
                   BGSEquipSlot* slot, uint32_t stackID, bool queue, bool preventEquip, bool playSounds, bool applyNow,
                   void* replacedSlot);
const char* TESFullName_GetFullName(TESForm* item);                                     // the item's display name
void BSStringT_SPrintF(UnequipItemString* text, const char* format, ...);         // formats into the buffer
void SendHUDMessage_ShowHUDMessage(const char* text, const char* sound, bool unk1, bool unk2);  // shows a HUD message
void PlayerCharacter_UpdatePlayer3d(PlayerCharacter* player);                                  // refreshes the player's inventory menus

// src: STRING "%s %s." with the "unequipped" message (this handler's player message); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Unequips an item the calling actor holds (from an equip slot index, 4 by default), optionally preventing it from
// being re-equipped; for the player it shows the "<item> unequipped." message unless told not to.
bool Cmd_UnequipItem_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                             TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                             ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* item = NULL;
    int32_t prevent = 0;
    uint32_t slotIndex = 4;
    uint32_t silent = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &item,
                       &prevent, &slotIndex, &silent)) {
        return false;
    }
    if (refObject) {
        TESForm* const object = item;
        Actor* actor = AsActor(refObject);
        const bool preventEquip = prevent > 0;
        if (object && actor) {
            uint32_t count = 0;
            if (TESObjectREFR_WearingObject(refObject, object, &count)) {
                reinterpret_cast<TESObjectREFRVirtuals114*>(refObject)->PrepareItemChange(object, NULL);
                BGSEquipSlot* slot = Actor_GetMagicEquipSlot(actor, slotIndex);
                UnequipItemString text;
                BGSObjectInstance instance;
                instance.BGSObjectInstance_ctor(object, NULL);
                ActorEquipManager_UnequipObject(DAT_1459d75c8, actor, &instance, 1, slot, 0xFFFFFFFF, true, preventEquip, true, false, NULL);
                UnequipItemRelease(instance.instanceData);
                if (reinterpret_cast<TESObjectREFR*>(actor) == TESObjectREFR_pPlayerRefr && !silent) {
                    text.data = NULL;
                    text.sizes = 0;
                    BSStringT_SPrintF(&text, "%s %s.", TESFullName_GetFullName(item), DAT_14372e570);
                    char* message = text.data;
                    SendHUDMessage_ShowHUDMessage(message ? message : "", NULL, true, true);
                    PlayerCharacter_UpdatePlayer3d(pPlayer);
                    if (message) {
                        if (DAT_1438cce00 != 2) {
                            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                        }
                        DAT_1438cc980.Deallocate(message, false);
                    }
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_140500c40

// @f4 0x140500f20
// Script::SetClassFunction   tesscriptfunctions.cpp:11902
namespace f4m_140500f30 {
// The interpreter that fills the output slot.  src: reasoned name
extern "C" bool Script_ParseParameters(void* a1, const void* a2, void* a3, void* a4,
                              unsigned long long a5, unsigned long long a6,
                              unsigned long long a7, void** a8);

// The runtime cast helper.  src: symbol (__RTDynamicCast thunk)
extern "C" void* RTDynamicCast(void* inptr, int vfDelta, void* srcType, void* tgtType, int isReference);

// The casts' type descriptors.  src: RTTI
extern "C" char DAT_1436cc750[];   // ??_R0?AVActor@@@8
extern "C" char DAT_1436cb328[];   // ??_R0?AVTESObjectREFR@@@8
extern "C" char DAT_1436d54e0[];   // ??_R0?AVTESNPC@@@8
extern "C" char DAT_1436cecb8[];   // ??_R0?AVTESBoundObject@@@8

// The object a placed reference points at.  src: reasoned name

void TESNPC_SetClass(void* a1, void* a2);
void Actor_InitValues(void* a1);

// Evaluates the arguments, then applies the result to the reference's base object.
// src: reasoned name
bool Script_SetClassFunction(void* a1, const void* a2, TESObjectREFR* a3, unsigned long long a4,
                   unsigned long long a5, unsigned long long a6, unsigned long long a7,
                   void* a8)
{
    void* out = NULL;
    if (!Script_ParseParameters(a1, a2, a8, a3, a4, a5, a6, &out))
        return false;

    if (a3)
    {
        void* actor = RTDynamicCast(a3, 0, DAT_1436cb328, DAT_1436cc750, 0);
        if (actor)
        {
            if (out)
            {
                void* npc = RTDynamicCast(((TESObjectREFR*)actor)->data.pObjectReference, 0,
                                          DAT_1436cecb8, DAT_1436d54e0, 0);
                if (npc)
                {
                    TESNPC_SetClass(npc, out);
                    Actor_InitValues(actor);
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_140500f30

// @f4 0x140501000
// Script::SetUnconsciousFunction   tesscriptfunctions.cpp:11936
namespace f4m_140501010 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: AIProcess
class AIProcess {
public:
    void AIProcess_SetCurrentProcessIdle(void* target);   // sets the process's combat target handler
    void AIProcess_SetIdleTimer(float delay);    // schedules the process's next knockdown update
};

// stand-in: TESObjectREFR (polymorphic, RTTI name used by dynamic_cast; virtuals up to 0x800)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void vf008(); virtual void vf010(); virtual void vf018(); virtual void vf020();
    virtual void vf028(); virtual void vf030(); virtual void vf038(); virtual void vf040();
    virtual void vf048(); virtual void vf050(); virtual void vf058(); virtual void vf060();
    virtual void vf068(); virtual void vf070(); virtual void vf078(); virtual void vf080();
    virtual void vf088(); virtual void vf090(); virtual void vf098(); virtual void vf0A0();
    virtual void vf0A8(); virtual void vf0B0(); virtual void vf0B8(); virtual void vf0C0();
    virtual void vf0C8(); virtual void vf0D0(); virtual void vf0D8(); virtual void vf0E0();
    virtual void vf0E8(); virtual void vf0F0(); virtual void vf0F8(); virtual void vf100();
    virtual void vf108(); virtual void vf110(); virtual void vf118(); virtual void vf120();
    virtual void vf128(); virtual void vf130(); virtual void vf138(); virtual void vf140();
    virtual void vf148(); virtual void vf150(); virtual void vf158(); virtual void vf160();
    virtual void vf168(); virtual void vf170(); virtual void vf178(); virtual void vf180();
    virtual void vf188(); virtual void vf190(); virtual void vf198(); virtual void vf1A0();
    virtual void vf1A8(); virtual void vf1B0(); virtual void vf1B8(); virtual void vf1C0();
    virtual void vf1C8(); virtual void vf1D0(); virtual void vf1D8(); virtual void vf1E0();
    virtual void vf1E8(); virtual void vf1F0(); virtual void vf1F8(); virtual void vf200();
    virtual void vf208(); virtual void vf210(); virtual void vf218(); virtual void vf220();
    virtual void vf228(); virtual void vf230(); virtual void vf238(); virtual void vf240();
    virtual void vf248(); virtual void vf250(); virtual void vf258(); virtual void vf260();
    virtual void vf268(); virtual void vf270(); virtual void vf278(); virtual void vf280();
    virtual void vf288(); virtual void vf290(); virtual void vf298(); virtual void vf2A0();
    virtual void vf2A8(); virtual void vf2B0(); virtual void vf2B8(); virtual void vf2C0();
    virtual void vf2C8(); virtual void vf2D0(); virtual void vf2D8(); virtual void vf2E0();
    virtual void vf2E8(); virtual void vf2F0(); virtual void vf2F8(); virtual void vf300();
    virtual void vf308(); virtual void vf310(); virtual void vf318(); virtual void vf320();
    virtual void vf328(); virtual void vf330(); virtual void vf338(); virtual void vf340();
    virtual void vf348(); virtual void vf350(); virtual void vf358(); virtual void vf360();
    virtual void vf368(); virtual void vf370(); virtual void vf378(); virtual void vf380();
    virtual void vf388(); virtual void vf390(); virtual void vf398(); virtual void vf3A0();
    virtual void vf3A8(); virtual void vf3B0(); virtual void vf3B8(); virtual void vf3C0();
    virtual void vf3C8(); virtual void vf3D0(); virtual void vf3D8(); virtual void vf3E0();
    virtual void vf3E8(); virtual void vf3F0(); virtual void vf3F8(); virtual void vf400();
    virtual void vf408(); virtual void vf410(); virtual void vf418(); virtual void vf420();
    virtual void vf428(); virtual void vf430(); virtual void vf438(); virtual void vf440();
    virtual void vf448(); virtual void vf450(); virtual void vf458(); virtual void vf460();
    virtual void vf468(); virtual void vf470(); virtual void vf478(); virtual void vf480();
    virtual void vf488(); virtual void vf490(); virtual void vf498(); virtual void vf4A0();
    virtual void vf4A8(); virtual void vf4B0(); virtual void vf4B8(); virtual void vf4C0();
    virtual void vf4C8(); virtual void vf4D0(); virtual void vf4D8(); virtual void vf4E0();
    virtual void vf4E8(); virtual void vf4F0(); virtual void vf4F8(); virtual void vf500();
    virtual void vf508(); virtual void vf510(); virtual void vf518(); virtual void vf520();
    virtual void vf528(); virtual void vf530(); virtual void vf538(); virtual void vf540();
    virtual void vf548(); virtual void vf550(); virtual void vf558(); virtual void vf560();
    virtual void vf568(); virtual void vf570(); virtual void vf578(); virtual void vf580();
    virtual void vf588(); virtual void vf590(); virtual void vf598(); virtual void vf5A0();
    virtual void vf5A8(); virtual void vf5B0(); virtual void vf5B8(); virtual void vf5C0();
    virtual void vf5C8(); virtual void vf5D0(); virtual void vf5D8(); virtual void vf5E0();
    virtual void vf5E8(); virtual void vf5F0(); virtual void vf5F8(); virtual void vf600();
    virtual void vf608(); virtual void vf610(); virtual void vf618(); virtual void vf620();
    virtual void vf628(); virtual void vf630(); virtual void vf638(); virtual void vf640();
    virtual void vf648(); virtual void vf650(); virtual void vf658(); virtual void vf660();
    virtual void vf668(); virtual void vf670(); virtual void vf678(); virtual void vf680();
    virtual void vf688(); virtual void vf690(); virtual void vf698(); virtual void vf6A0();
    virtual void vf6A8(); virtual void vf6B0(); virtual void vf6B8(); virtual void vf6C0();
    virtual void vf6C8(); virtual void vf6D0(); virtual void vf6D8(); virtual void vf6E0();
    virtual void vf6E8(); virtual void vf6F0(); virtual void vf6F8(); virtual void vf700();
    virtual void vf708(); virtual void vf710(); virtual void vf718(); virtual void vf720();
    virtual void vf728(); virtual void vf730(); virtual void vf738(); virtual void vf740();
    virtual void vf748(); virtual void vf750(); virtual void vf758(); virtual void vf760();
    virtual void vf768(); virtual void vf770(); virtual void vf778(); virtual void vf780();
    virtual void vf788(); virtual void vf790(); virtual void vf798(); virtual void vf7A0();
    virtual void vf7A8(); virtual void vf7B0(); virtual void vf7B8(); virtual void vf7C0();
    virtual void vf7C8(); virtual void vf7D0(); virtual void vf7D8(); virtual void vf7E0();
    virtual void vf7E8(); virtual void vf7F0(); virtual void vf7F8();
    virtual void StopCombatAlarm();     // 800
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint32_t GetLifeState() const { return (m_boolBits >> 17) & 0xf; }

    void Actor_SetUnconscious(bool unconscious);   // sets whether the actor is unconscious
    void Actor_ClearPath();                   // stops the actor's current actions

    uint8_t pad08[0x130 - 0x08];
    uint32_t m_boolBits;                // 130 (bits 17-20: life state)
    uint8_t pad134[0x300 - 0x134];
    AIProcess* m_currentProcess;        // 300
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetUnconscious)
bool Cmd_SetUnconscious_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    uint32_t unconscious = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &unconscious))
        return false;
    if (thisObj) {
        Actor* actor = dynamic_cast<Actor*>(thisObj);
        if (actor) {
            if (unconscious) {
                actor->StopCombatAlarm();
                if (actor->GetLifeState() != 3 && actor->m_currentProcess)
                    actor->m_currentProcess->AIProcess_SetCurrentProcessIdle(0);
                actor->Actor_SetUnconscious(true);
                actor->Actor_ClearPath();
                if (actor->m_currentProcess)
                    actor->m_currentProcess->AIProcess_SetIdleTimer(-1.0f);
            } else {
                if (actor->GetLifeState() == 3 && actor->m_currentProcess)
                    actor->m_currentProcess->AIProcess_SetCurrentProcessIdle(0);
                actor->Actor_SetUnconscious(false);
            }
        }
    }
    return true;
}
}   // namespace f4m_140501010

// @f4 0x140501280
// Script::ForceFleeFunction   tesscriptfunctions.cpp:12049
namespace f4m_140501290 {
// Reference: saved confirmed F03 script command FUN_0052a970; target has pointer arguments and an Actor operation with target-specific defaults.
class TESObjectREFR {public:
virtual void slot0();
virtual void slot1();
virtual void slot2();
virtual void slot3();
virtual void slot4();
virtual void slot5();
virtual void slot6();
virtual void slot7();
virtual void slot8();
virtual void slot9();
virtual void slot10();
virtual void slot11();
virtual void slot12();
virtual void slot13();
virtual void slot14();
virtual void slot15();
virtual void slot16();
virtual void slot17();
virtual void slot18();
virtual void slot19();
virtual void slot20();
virtual void slot21();
virtual void slot22();
virtual void slot23();
virtual void slot24();
virtual void slot25();
virtual void slot26();
virtual void slot27();
virtual void slot28();
virtual void slot29();
virtual void slot30();
virtual void slot31();
virtual void slot32();
virtual void slot33();
virtual void slot34();
virtual void slot35();
virtual void slot36();
virtual void slot37();
virtual void slot38();
virtual void slot39();
virtual void slot40();
virtual void slot41();
virtual void slot42();
virtual void slot43();
virtual void slot44();
virtual void slot45();
virtual void slot46();
virtual void slot47();
virtual void slot48();
virtual void slot49();
virtual void slot50();
virtual void slot51();
virtual void slot52();
virtual void slot53();
virtual void slot54();
virtual void slot55();
virtual void slot56();
virtual void slot57();
virtual void slot58();
virtual void slot59();
virtual void slot60();
virtual void slot61();
virtual void slot62();
virtual void slot63();
virtual void slot64();
virtual void slot65();
virtual void slot66();
virtual void slot67();
virtual void slot68();
virtual void slot69();
virtual void slot70();
virtual void slot71();
virtual void slot72();
virtual void slot73();
virtual void slot74();
virtual void slot75();
virtual void slot76();
virtual void slot77();
virtual void slot78();
virtual void slot79();
virtual void slot80();
virtual void slot81();
virtual void slot82();
virtual void slot83();
virtual void slot84();
virtual void slot85();
virtual void slot86();
virtual void slot87();
virtual void slot88();
virtual void slot89();
virtual void slot90();
virtual void slot91();
virtual void slot92();
virtual void slot93();
virtual void slot94();
virtual void slot95();
virtual void slot96();
virtual void slot97();
virtual void slot98();
virtual void slot99();
virtual void slot100();
virtual void slot101();
virtual void slot102();
virtual void slot103();
virtual void slot104();
virtual void slot105();
virtual void slot106();
virtual void slot107();
virtual void slot108();
virtual void slot109();
virtual void slot110();
virtual void slot111();
virtual void slot112();
virtual void slot113();
virtual void slot114();
virtual void slot115();
virtual void slot116();
virtual void slot117();
virtual void slot118();
virtual void slot119();
virtual void slot120();
virtual void slot121();
virtual void slot122();
virtual void slot123();
virtual void slot124();
virtual void slot125();
virtual void slot126();
virtual void slot127();
virtual void slot128();
virtual void slot129();
virtual void slot130();
virtual void slot131();
virtual void slot132();
virtual void slot133();
virtual void slot134();
virtual void slot135();
virtual void slot136();
virtual void slot137();
virtual void slot138();
virtual void slot139();
virtual void slot140();
virtual void slot141();
virtual void slot142();
virtual void slot143();
virtual void slot144();
virtual void slot145();
virtual void slot146();
virtual void slot147();
virtual void slot148();
virtual void slot149();
virtual void slot150();
virtual void slot151();
virtual void slot152();
virtual void slot153();
virtual void slot154();
virtual void slot155();
virtual void slot156();
virtual void slot157();
virtual void slot158();
virtual void slot159();
virtual void slot160();
virtual void slot161();
virtual void slot162();
virtual void slot163();
virtual void slot164();
virtual void slot165();
virtual void slot166();
virtual void slot167();
virtual void slot168();
virtual void slot169();
virtual void slot170();
virtual void slot171();
virtual void slot172();
virtual void slot173();
virtual void slot174();
virtual void slot175();
virtual void slot176();
virtual void slot177();
virtual void slot178();
virtual void slot179();
virtual void slot180();
virtual void slot181();
virtual void slot182();
virtual void slot183();
virtual void slot184();
virtual void slot185();
virtual void slot186();
virtual void slot187();
virtual void slot188();
virtual void slot189();
virtual void slot190();
virtual void slot191();
virtual void slot192();
virtual void slot193();
virtual void slot194();
virtual void slot195();
virtual void slot196();
virtual void slot197();
virtual void slot198();
virtual void slot199();
virtual void slot200();
virtual void slot201();
virtual void slot202();
virtual void slot203();
virtual void slot204();
virtual void slot205();
virtual void slot206();
virtual void slot207();
virtual void slot208();
virtual void slot209();
virtual void slot210();
virtual void slot211();
virtual void slot212();
virtual void slot213();
virtual void slot214();
virtual void slot215();
virtual void slot216();
virtual void slot217();
virtual void slot218();
virtual void slot219();
virtual void slot220();
virtual void slot221();
virtual void slot222();
virtual void slot223();
virtual void slot224();
virtual void slot225();
virtual void slot226();
virtual void slot227();
virtual void slot228();
virtual void slot229();
virtual void slot230();
virtual void slot231();
virtual void slot232();
virtual void slot233();
virtual void slot234();
virtual void slot235();
virtual void slot236();
virtual void slot237();
virtual void slot238();
virtual void slot239();
virtual void slot240();
virtual void slot241();
virtual void slot242();
virtual void slot243();
virtual void slot244();
virtual void slot245();
virtual void slot246();
virtual void slot247();
virtual void Operation(unsigned,unsigned,unsigned,bool,void*,void*,float,float);
virtual void slot249();
virtual void slot250();
virtual void slot251();
virtual void slot252();
virtual void slot253();
virtual bool Blocked();
void* field8;
void* field10;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
void* field58;
void* field60;
void* field68;
void* field70;
void* field78;
void* field80;
void* field88;
void* field90;
void* field98;
void* fielda0;
void* fielda8;
void* fieldb0;
void* fieldb8;
void* fieldc0;
void* fieldc8;
void* fieldd0;
void* fieldd8;
void* fielde0;
void* fielde8;
void* fieldf0;
void* fieldf8;
void* field100;
void* field108;
void* field110;
void* field118;
void* field120;
void* field128;
void* field130;
void* field138;
void* field140;
void* field148;
void* field150;
void* field158;
void* field160;
void* field168;
void* field170;
void* field178;
void* field180;
void* field188;
void* field190;
void* field198;
void* field1a0;
void* field1a8;
void* field1b0;
void* field1b8;
void* field1c0;
void* field1c8;
void* field1d0;
void* field1d8;
void* field1e0;
void* field1e8;
void* field1f0;
void* field1f8;
void* field200;
void* field208;
void* field210;
void* field218;
void* field220;
void* field228;
void* field230;
void* field238;
void* field240;
void* field248;
void* field250;
void* field258;
void* field260;
void* field268;
void* field270;
void* field278;
void* field280;
void* field288;
void* field290;
void* field298;
void* field2a0;
void* field2a8;
void* field2b0;
void* field2b8;
void* field2c0;
void* field2c8;
void* field2d0;
void* field2d8;
void* field2e0;
void* field2e8;
void* field2f0;
void* field2f8;
};
class Actor:public TESObjectREFR {public:void* process;};extern TESObjectREFR* pPlayer;extern const float DAT_142c4b1f0;
extern bool Script_ParseParameters(void*,void*,unsigned*,TESObjectREFR*,void*,void*,void*,...);
bool Script_ForceFleeFunction(void* paramInfo,void* scriptData,TESObjectREFR* object,void* containing,void* script,void* events,double* result,unsigned* offset){void* second=0;void* first=0;if(!Script_ParseParameters(paramInfo,scriptData,offset,object,containing,script,events,&first,&second))return false;if(object!=pPlayer && object){Actor* actor=dynamic_cast<Actor*>(object);if(actor && actor->process && !actor->Blocked())actor->Operation(0,0,0,true,first,second,DAT_142c4b1f0,DAT_142c4b1f0);}return true;}
}   // namespace f4m_140501290

// @f4 0x1405013d0
// Script::SetActiveWeather   tesscriptfunctions.cpp:1436
namespace f4m_1405013e0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESWeather;

// The object 0x140128cb0 returns; it applies a weather to the world.
class WeatherHost {
public:
    void Sky_SetWeatherExternal(TESWeather* weather, bool forceOverride, bool quiet);  // switches the active weather
};

WeatherHost* Sky_GetInstance();  // the weather host

extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes command results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetWeather" (short name "sw", help "Sets the active weather to the specified type"), opcode 0x1104; this
// is the command's execute function, named the way the modding community names command handlers
// (Cmd_<command>_Execute).
// Switches to the given weather; the optional integer makes it an override, and console echo decides the verbosity.
bool Cmd_SetWeather_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                            TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                            uint32_t& offset)
{
    TESWeather* weather = NULL;
    int32_t forceOverride = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &weather, &forceOverride)) {
        return false;
    }
    bool quiet = !Script_m_bSystemOutput;
    bool overrideWeather = forceOverride != 0;
    Sky_GetInstance()->Sky_SetWeatherExternal(weather, overrideWeather, quiet);
    return true;
}
}   // namespace f4m_1405013e0

// @f4 0x140501500
// Script::DoTrapFunction   tesscriptfunctions.cpp:12280
namespace f4m_140501510 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// What a trap hit passes to the reference it hits (only the members set here; the rest stay unset).
struct TrapHitData {
    uint32_t sourceHandle;   // 00  handle of the trap reference
    float value04;           // 04
    float value08;           // 08
    float value0C;           // 0C
    float value10;           // 10
    float value14;           // 14
    float value18;           // 18
    bool flag1C;             // 1C
    uint8_t pad1D[0x23];     // 1D
    uint32_t unk40;          // 40
};

// The reference class's virtual functions up to slot 112 (vtable offset 0x380); the earlier slots are not used here.
class TESObjectREFRVirtuals112 {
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
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void TakeTrapHit(TrapHitData* hit);  // 112
};

extern uint32_t BSUntypedPointerHandle_hNull;  // the invalid handle

uint32_t* BSPointerHandleManagerInterface_CreateHandle(uint32_t* handle, TESObjectREFR* ref);  // makes a handle for a reference

// src: STRING "DoTrap" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Hits the calling reference with a trap: the trap reference and seven parsed values go into the hit data.
bool Cmd_DoTrap_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                        TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                        ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    if (refObject) {
        TESObjectREFR* trap = NULL;
        float value1 = 0;
        float value2 = 0;
        float value4 = 0;
        float value5 = 0;
        float value3 = 0;
        float value6 = 0;
        int32_t flag = 0;
        if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &trap,
                          &value1, &value2, &value4, &value5, &value3, &flag, &value6)) {
            uint32_t handle;
            if (trap && (*reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(trap) + 0x28) & 0x3FF) == 0) {
                handle = BSUntypedPointerHandle_hNull;
            } else {
                uint32_t made;
                BSPointerHandleManagerInterface_CreateHandle(&made, trap);
                handle = made;
            }
            TrapHitData hit;
            hit.sourceHandle = handle;
            hit.value04 = value1;
            hit.value08 = value2;
            hit.value0C = value3;
            hit.value10 = value4;
            hit.value14 = value5;
            hit.value18 = value6;
            hit.flag1C = flag != 0;
            hit.unk40 = 0;
            reinterpret_cast<TESObjectREFRVirtuals112*>(refObject)->TakeTrapHit(&hit);
        }
    }
    return true;
}
}   // namespace f4m_140501510

// @f4 0x140501670
// Script::UseSkillFunction   tesscriptfunctions.cpp:12318
namespace f4m_140501680 {
// The target of the follow-up call (virtual 0x840).
class FUN_140501680_Manager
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
    virtual void Unk08B();
    virtual void Unk08C();
    virtual void Unk08D();
    virtual void Unk08E();
    virtual void Unk08F();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk09A();
    virtual void Unk09B();
    virtual void Unk09C();
    virtual void Unk09D();
    virtual void Unk09E();
    virtual void Unk09F();
    virtual void Unk0A0();
    virtual void Unk0A1();
    virtual void Unk0A2();
    virtual void Unk0A3();
    virtual void Unk0A4();
    virtual void Unk0A5();
    virtual void Unk0A6();
    virtual void Unk0A7();
    virtual void Unk0A8();
    virtual void Unk0A9();
    virtual void Unk0AA();
    virtual void Unk0AB();
    virtual void Unk0AC();
    virtual void Unk0AD();
    virtual void Unk0AE();
    virtual void Unk0AF();
    virtual void Unk0B0();
    virtual void Unk0B1();
    virtual void Unk0B2();
    virtual void Unk0B3();
    virtual void Unk0B4();
    virtual void Unk0B5();
    virtual void Unk0B6();
    virtual void Unk0B7();
    virtual void Unk0B8();
    virtual void Unk0B9();
    virtual void Unk0BA();
    virtual void Unk0BB();
    virtual void Unk0BC();
    virtual void Unk0BD();
    virtual void Unk0BE();
    virtual void Unk0BF();
    virtual void Unk0C0();
    virtual void Unk0C1();
    virtual void Unk0C2();
    virtual void Unk0C3();
    virtual void Unk0C4();
    virtual void Unk0C5();
    virtual void Unk0C6();
    virtual void Unk0C7();
    virtual void Unk0C8();
    virtual void Unk0C9();
    virtual void Unk0CA();
    virtual void Unk0CB();
    virtual void Unk0CC();
    virtual void Unk0CD();
    virtual void Unk0CE();
    virtual void Unk0CF();
    virtual void Unk0D0();
    virtual void Unk0D1();
    virtual void Unk0D2();
    virtual void Unk0D3();
    virtual void Unk0D4();
    virtual void Unk0D5();
    virtual void Unk0D6();
    virtual void Unk0D7();
    virtual void Unk0D8();
    virtual void Unk0D9();
    virtual void Unk0DA();
    virtual void Unk0DB();
    virtual void Unk0DC();
    virtual void Unk0DD();
    virtual void Unk0DE();
    virtual void Unk0DF();
    virtual void Unk0E0();
    virtual void Unk0E1();
    virtual void Unk0E2();
    virtual void Unk0E3();
    virtual void Unk0E4();
    virtual void Unk0E5();
    virtual void Unk0E6();
    virtual void Unk0E7();
    virtual void Unk0E8();
    virtual void Unk0E9();
    virtual void Unk0EA();
    virtual void Unk0EB();
    virtual void Unk0EC();
    virtual void Unk0ED();
    virtual void Unk0EE();
    virtual void Unk0EF();
    virtual void Unk0F0();
    virtual void Unk0F1();
    virtual void Unk0F2();
    virtual void Unk0F3();
    virtual void Unk0F4();
    virtual void Unk0F5();
    virtual void Unk0F6();
    virtual void Unk0F7();
    virtual void Unk0F8();
    virtual void Unk0F9();
    virtual void Unk0FA();
    virtual void Unk0FB();
    virtual void Unk0FC();
    virtual void Unk0FD();
    virtual void Unk0FE();
    virtual void Unk0FF();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Apply(void* object, float amount, void* extra); // 0x840
};

extern FUN_140501680_Manager* pPlayer;

bool Script_ParseParameters(void* a, void* b, void* h, void* c, void* d, void* e, void* f, void** object, float* amount);

// Reasoned: runs the check; when it reports an object and a positive amount, applies it.
bool Script_UseSkillFunction(void* a, void* b, void* c, void* d, void* e, void* f, void* g, void* h)
{
    void* object = NULL;
    float amount = 0.0f;
    if (!Script_ParseParameters(a, b, h, c, d, e, f, &object, &amount))
        return false;
    if (object && amount > 0.0f)
        pPlayer->Apply(object, amount, NULL);
    return true;
}
}   // namespace f4m_140501680

// @f4 0x1405017a0
// Script::UpdateLevelFunction   tesscriptfunctions.cpp:12365
namespace f4m_1405017b0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: PlayerCharacter
class PlayerCharacter {
public:
    uint16_t Actor_GetLevel();           // the player's level
    void PlayerCharacter_UpdateLevel();               // advances the player's level for the experience gained
};

extern PlayerCharacter* pPlayer;  // the player

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: UpdateLevel)
bool Cmd_UpdateLevel_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    const uint16_t oldLevel = pPlayer->Actor_GetLevel();
    pPlayer->PlayerCharacter_UpdateLevel();
    const uint16_t newLevel = pPlayer->Actor_GetLevel();
    if (newLevel > oldLevel && Script_m_bSystemOutput)
        DAT_1458e0ae0->ConsoleLog_PrintLine("Player Level advanced from %u to %u", oldLevel, newLevel);
    return true;
}
}   // namespace f4m_1405017b0

// @f4 0x140501820
// Script::SetCanPCFastTravelFunction   tesscriptfunctions.cpp:12388
namespace f4m_140501830 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// One layer of input enabling; its first field is the layer's id.
struct BSInputEnableLayer {
    uint32_t layerID;  // 00
};

// src: public modding-community class name. Grants and blocks groups of user input per layer.
class BSInputEnableManager {
public:
    void BSInputEnableManager_AllocateNewLayer(BSInputEnableLayer** layer, const char* debugName);                    // allocates a layer
    void BSInputEnableManager_EnableOtherEvent(uint32_t layerID, uint32_t flags, bool enable, uint32_t priority);  // sets flags on a layer
};

extern BSInputEnableManager* DAT_1458d0780;  // the input-enable manager
extern BSInputEnableLayer* ScriptUtil_pEnableLayer;     // the layer the console and old scripts use

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "EnableFastTravel" (short name "EnableFast"), opcode 0x1111; this is the command's execute function,
// named the way the modding community names command handlers (Cmd_<command>_Execute).
// Allows (nonzero) or blocks (zero) fast travel through the console's input-enable layer, creating the layer first.
bool Cmd_EnableFastTravel_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t enable = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &enable)) {
        return false;
    }
    if (!ScriptUtil_pEnableLayer) {
        DAT_1458d0780->BSInputEnableManager_AllocateNewLayer(&ScriptUtil_pEnableLayer, "Console/old script system");
        if (!ScriptUtil_pEnableLayer) {
            return true;
        }
    }
    DAT_1458d0780->BSInputEnableManager_EnableOtherEvent(ScriptUtil_pEnableLayer->layerID, 4, enable != 0, 3);
    return true;
}
}   // namespace f4m_140501830

// @f4 0x1405019b0
// Script::SetOwnershipFunction   tesscriptfunctions.cpp:1182
namespace f4m_1405019c0 {
extern "C" {
extern void* pPlayer;

bool Script_ParseParameters(void* a1, void* a2, void* a3, void* a4,
                   void* a5, void* a6, void* a7, void** a8);
void ExtraDataList_SetOwnership(void* a1, void* a2, void* a3);
}

struct GlobalDefaults {
    char pad[0xe0];
    void* fallback;
};

struct TargetObject {
    void** vtable;
    char pad[0xf8];
    void* field100;
};

extern "C" bool Script_SetOwnershipFunction(void* a1, void* a2, TargetObject* a3, void* a4,
                              void* a5, void* a6, void* a7, void* a8)
{
    void* result = nullptr;

    if (!Script_ParseParameters(a1, a2, a8, a3, a4, a5, a6, &result))
        return false;

    if (!result)
        result = ((GlobalDefaults*)pPlayer)->fallback;

    if (a3) {
        ExtraDataList_SetOwnership(a3->field100, result, nullptr);
        void (__fastcall* fn)(TargetObject*, uint32_t) =
            (void (__fastcall*)(TargetObject*, uint32_t))a3->vtable[13];
        fn(a3, 0x40);
    }
    return true;
}
}   // namespace f4m_1405019c0

// @f4 0x140501a60
// Script::GetActorRefOwnerFunction   tesscriptfunctions.cpp:1206
namespace f4m_140501a70 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: TESForm (only the name getters and the form ID are used here)
class TESForm {
public:
    virtual void vf000();
    virtual void vf008();
    virtual void vf010();
    virtual void vf018();
    virtual void vf020();
    virtual void vf028();
    virtual void vf030();
    virtual void vf038();
    virtual void vf040();
    virtual void vf048();
    virtual void vf050();
    virtual void vf058();
    virtual void vf060();
    virtual void vf068();
    virtual void vf070();
    virtual void vf078();
    virtual void vf080();
    virtual void vf088();
    virtual void vf090();
    virtual void vf098();
    virtual void vf0a0();
    virtual void vf0a8();
    virtual void vf0b0();
    virtual void vf0b8();
    virtual void vf0c0();
    virtual void vf0c8();
    virtual void vf0d0();
    virtual void vf0d8();
    virtual void vf0e0();
    virtual void vf0e8();
    virtual void vf0f0();
    virtual void vf0f8();
    virtual void vf100();
    virtual void vf108();
    virtual void vf110();
    virtual void vf118();
    virtual void vf120();
    virtual void vf128();
    virtual void vf130();
    virtual void vf138();
    virtual void vf140();
    virtual void vf148();
    virtual void vf150();
    virtual void vf158();
    virtual void vf160();
    virtual void vf168();
    virtual void vf170();
    virtual void vf178();
    virtual void vf180();
    virtual void vf188();
    virtual void vf190();
    virtual void vf198();
    virtual void vf1a0();
    virtual void vf1a8();
    virtual void vf1b0();
    virtual void vf1b8();
    virtual void vf1c0();
    virtual int32_t vf1c8();            // 1c8 whether the form has a full name to show
    virtual const char* vf1d0();        // 1d0 the full name

    const char* TESObjectREFR_GetBaseFullName();        // the editor name

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;                  // 14
};

// stand-in: ExtraDataList (the extra data of a reference)
class ExtraDataList {
public:
    TESForm* ExtraDataList_GetOwnerAsRef();           // the owner of the reference
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    uint8_t pad00[0x100];
    ExtraDataList* m_extraList;         // 100
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton

// src: string in the executable (console command table: IsActorRefOwner)
bool Cmd_IsActorRefOwner_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    result = 0;
    TESForm* owner = thisObj->m_extraList->ExtraDataList_GetOwnerAsRef();
    if (owner) {
        result = 1.0f;
        const char* name = owner->vf1c8() ? owner->vf1d0() : owner->TESObjectREFR_GetBaseFullName();
        DAT_1458e0ae0->ConsoleLog_PrintLine("%s (%08x) is the owner.", name, owner->m_formID);
    } else {
        DAT_1458e0ae0->ConsoleLog_PrintLine("Not owned by a ref.");
    }
    return true;
}
}   // namespace f4m_140501a70

// @f4 0x140501b00
// Script::SetActorRefOwnerFunction   tesscriptfunctions.cpp:1230
namespace f4m_140501b10 {
// The context object that receives the result; slot 13 of its vtable takes a state flag.
class ResultContext
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void SetStateFlag(uint32_t flag);
};

bool Script_ParseParameters(void* first, void* second, void* source, ResultContext* context, void* fourth, void* fifth,
                   void* sixth, void** result);
void ExtraDataList_SetOwnership(void* holder, void* result, bool replace);

extern void* pPlayer;

// Runs Script_ParseParameters; on success hands its result (or the default one) to the context's holder and flags the context.
bool Script_SetActorRefOwnerFunction(void* first, void* second, ResultContext* context, void* fourth, void* fifth, void* sixth,
                   void* unused, void* source)
{
    void* result = 0;
    if (!Script_ParseParameters(first, second, source, context, fourth, fifth, sixth, &result))
        return false;
    if (!result)
        result = pPlayer;
    if (context)
    {
        ExtraDataList_SetOwnership(*(void**)((char*)context + 0x100), result, false);
        context->SetStateFlag(0x40);
    }
    return true;
}
}   // namespace f4m_140501b10

// @f4 0x140501ba0
// Script::HasActorRefOwnerFunction   tesscriptfunctions.cpp:1254
namespace f4m_140501bb0 {
extern bool ExtraDataList_HasOwnerRef(const void *value);
// src: reasoned seven-argument condition callback, writing a numeric boolean.
bool EvaluateReferencedObjectCondition(void *, void *, const void *reference,
    void *, void *, void *, float *result) {
  *result = 0.0f;
  const void *value = *reinterpret_cast<void *const *>(
      static_cast<const uint8_t *>(reference) + 0x100);
  if (ExtraDataList_HasOwnerRef(value))
    *result = 1.0f;
  return true;
}
}   // namespace f4m_140501bb0

// @f4 0x140501e20
// Script::GetCellOwnershipFunction   tesscriptfunctions.cpp:12413
namespace f4m_140501e30 {
struct ScriptParameter;
struct Script;
struct ScriptLocals;
struct ObjectReference;
struct OwnerForm;

struct PlayerCharacter
{
    unsigned char stateBeforeOwner[0xe0];
    OwnerForm* defaultOwner;
};

struct OwnershipContext
{
    ObjectReference* subject;
    unsigned char contextState[0x60];
};

extern PlayerCharacter* pPlayer;

bool Script_ParseParameters(const ScriptParameter* parameters, const uint8_t* bytecode, uint32_t* offset,
                   ObjectReference* subject, ObjectReference* caller, Script* script,
                   ScriptLocals* locals, ...);
OwnershipContext* ConditionCheckParams_ctor(OwnershipContext* context, ObjectReference* subject);
bool Script_GetCellOwnershipConditionFunction(OwnershipContext* context, ObjectReference* reference, OwnerForm* owner,
                   float* result);

bool Script_GetCellOwnershipFunction(const ScriptParameter* parameters, const uint8_t* bytecode,
                   ObjectReference* subject, ObjectReference* caller, Script* script,
                   ScriptLocals* locals, float* result, uint32_t* offset)
{
    *result = 0.0f;
    ObjectReference* reference = 0;
    OwnerForm* owner = 0;
    if (!Script_ParseParameters(parameters, bytecode, offset, subject, caller, script, locals,
                       &reference, &owner))
        return false;

    if (!owner)
        owner = pPlayer->defaultOwner;

    OwnershipContext context;
    ConditionCheckParams_ctor(&context, subject);
    Script_GetCellOwnershipConditionFunction(&context, reference, owner, result);
    return true;
}
}   // namespace f4m_140501e30

// @f4 0x140501f00
// Script::SetCellOwnershipFunction   tesscriptfunctions.cpp:12436
namespace f4m_140501f10 {
struct ProcessLists {
    uint8_t unk00[0xe0];
    void* defaultTarget;
};

extern ProcessLists* pPlayer;

bool Script_ParseParameters(void* a, void* b, void* h, void* c, void* d, void* e, void* f, void** second, void** first);
void TESObjectCELL_SetCellOwnership(void* second, void* first);

// Runs the lookup and notifies the found object with its target (or the default target).
bool Script_SetCellOwnershipFunction(void* a, void* b, void* c, void* d, void* e, void* f, void* unused, void* h) {
    void* first = 0;
    void* second = 0;
    if (!Script_ParseParameters(a, b, h, c, d, e, f, &second, &first)) {
        return false;
    }
    if (!first) {
        first = pPlayer->defaultTarget;
    }
    if (second) {
        TESObjectCELL_SetCellOwnership(second, first);
    }
    return true;
}
}   // namespace f4m_140501f10

// @f4 0x140501fd0
// Script::SetCellFullNameFunction   tesscriptfunctions.cpp:12477
namespace f4m_140501fe0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);  // parses the command's parameters

// stand-in: TESForm
class TESForm {
public:
    virtual ~TESForm();
    virtual void vf008();
    virtual void vf010();
    virtual void vf018();
    virtual void vf020();
    virtual void vf028();
    virtual void vf030();
    virtual void vf038();
    virtual void vf040();
    virtual void vf048();
    virtual void vf050();
    virtual void vf058();
    virtual void vf060();
    virtual void vf068(uint32_t changeFlags);   // 68: marks the form changed

    uint8_t pad08[0x20 - 0x08];
};

// stand-in: TESFullName (a form's display name)
class TESFullName {
public:
    virtual ~TESFullName();
    virtual void nameVf008();
    virtual void nameVf010();
    virtual void nameVf018();
    virtual void nameVf020();
    virtual void nameVf028();
    virtual void nameVf030();
    virtual void nameVf038();
    virtual const char* nameVf040();        // 40: the full name

    void TESFullName_SetFullName(const char* name);   // sets the full name

    uint8_t pad08[0x10 - 0x08];
};

// stand-in: TESObjectCELL
class TESObjectCELL : public TESForm, public TESFullName {
};

// stand-in: a form with a name (the second parameter)
class TESNamedForm : public TESForm, public TESFullName {
};

// src: string in the executable (console command table: SetCellFullName)
bool Cmd_SetCellFullName_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESObjectCELL* cell = 0;
    TESNamedForm* name = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &cell, &name))
        return false;
    if (cell && name) {
        cell->TESFullName_SetFullName(name->nameVf040());
        cell->vf068(4);
    }
    return true;
}
}   // namespace f4m_140501fe0

// @f4 0x140502080
// Script::SetActorFullNameFunction   tesscriptfunctions.cpp:12502
namespace f4m_140502090 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class Actor;

// stand-in: TESForm (virtuals up to AddChange)
class TESForm {
public:
    virtual ~TESForm();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual void vf40();
    virtual void vf48();
    virtual void vf50();
    virtual void vf58();
    virtual void vf60();
    virtual void AddChange(uint32_t changeFlags);   // 68

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: TESFullName
class TESFullName {
public:
    virtual ~TESFullName();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual const char* GetFullName();  // 40

    void TESFullName_SetFullName(const char* name);   // sets the name
};

// stand-in: BGSMessage (its TESFullName follows TESForm)
class BGSMessage : public TESForm, public TESFullName {};

// stand-in: a TESNPC up to its TESFullName component
class TESNPCBase : public TESForm {
public:
    uint8_t pad20[0x120 - 0x20];
};

// stand-in: TESNPC
class TESNPC : public TESNPCBase, public TESFullName {};

// stand-in: a BGSTalkingActivator up to its TESFullName component
class BGSTalkingActivatorBase : public TESForm {
public:
    uint8_t pad20[0x68 - 0x20];
};

// stand-in: BGSTalkingActivator
class BGSTalkingActivator : public BGSTalkingActivatorBase, public TESFullName {};

// stand-in: TESObjectREFR (only the form type and the base object are used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
    uint8_t pad1B[0xe0 - 0x1b];
    TESForm* m_baseObject;              // e0
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    TESNPC* Actor_GetActorBase();            // the actor's base object
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetActorFullName)
bool Cmd_SetActorFullName_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    BGSMessage* message = 0;
    if (thisObj) {
        if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &message))
            return false;
        if (message) {
            Actor* actor = thisObj->AsActor();
            if (actor) {
                const char* name = message->GetFullName();
                actor->Actor_GetActorBase()->TESFullName_SetFullName(name);
                actor->Actor_GetActorBase()->AddChange(0x20);
                return true;
            }
            TESForm* base = thisObj->m_baseObject;
            if (base->m_formType == 0x1c) {
                ((BGSTalkingActivator*)base)->TESFullName_SetFullName(message->GetFullName());
                base->AddChange(4);
            }
        }
    }
    return true;
}
}   // namespace f4m_140502090

// @f4 0x140502310
// Script::IsInCombatFunction   tesscriptfunctions.cpp:12626
namespace f4m_140502320 {
struct Localm88;

struct Member10_Localm88
{
	char data[0x8];
};

struct Localm88
{
	int u0;
	char pad04[0xc];
	Member10_Localm88 k10;
	char pad18[0x68];
};

unsigned char Script_ParseParameters(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, void*);
void ConditionCheckParams_ctor(void*, unsigned __int64);
void Script_IsInCombatConditionFunction(void*, unsigned __int64, unsigned int, unsigned __int64);

unsigned char Script_IsInCombatFunction(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, unsigned __int64 auiArg6, unsigned __int64 auiArg7)
{
	Localm88 kLocalm88;
	kLocalm88.u0 = 0;
	unsigned char r0 = Script_ParseParameters(auiArg0, auiArg1, auiArg7, auiArg2, auiArg3, auiArg4, auiArg5, &kLocalm88);
	if (!(unsigned char)r0)
	{
	return (unsigned char)r0;
	}
	ConditionCheckParams_ctor(&kLocalm88.k10, auiArg2);
	Script_IsInCombatConditionFunction(&kLocalm88.k10, kLocalm88.u0, 0, auiArg6);
	return 1;
}
}   // namespace f4m_140502320

// @f4 0x1405023b0
// Script::SetPackageDurationFunction   tesscriptfunctions.cpp:12645
namespace f4m_1405023c0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: AIProcess (only the package duration setter is used here)
class AIProcess {
public:
    void AIProcess_SetPackageEndTimerValue(float duration);  // sets how long the current package runs
};

// stand-in: TESObjectREFR (polymorphic, RTTI name used by dynamic_cast)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
};

// stand-in: Actor (only the process is used here)
class Actor : public TESObjectREFR {
public:
    uint8_t pad08[0x300 - 0x08];
    AIProcess* m_currentProcess;        // 300
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetPackDuration)
bool Cmd_SetPackDuration_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    float duration = 0;
    Actor* actor = dynamic_cast<Actor*>(thisObj);
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &duration))
        return false;
    if (actor) {
        if (actor->m_currentProcess)
            actor->m_currentProcess->AIProcess_SetPackageEndTimerValue(duration);
        if (Script_m_bSystemOutput)
            DAT_1458e0ae0->ConsoleLog_PrintLine("Package duration is set to  %.02f ", duration);
    }
    return true;
}
}   // namespace f4m_1405023c0

// @f4 0x1405024d0
// Script::PlayMagicShader   tesscriptfunctions.cpp:12672
namespace f4m_1405024e0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

class PlayerCharacter;
class TES;
class TESObjectCELL;
class TESForm;
class NiAVObject;

extern PlayerCharacter* pPlayer;  // the player
extern TES* tes_f;              // the world/cell manager
extern __declspec(thread) uint32_t etMemContextS;  // this thread's current allocation context

// The reference class's virtual functions up to slot 140 (vtable offset 0x460); the earlier slots are not used here.
class TESObjectREFRVirtuals140 {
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
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual NiAVObject* Get3D();  // 140
};

bool TES_IsCellLoaded(TES* tes, TESObjectCELL* cell, bool unk);  // whether the cell is loaded
// Plays a visual form (an effect shader or an art object) on a reference.
void ReferenceEffect_InstantiateTransientHitEffect(TESObjectREFR* ref, TESForm* visual, float duration, void* unk1, bool unk2, bool unk3, void* unk4,
                   bool unk5);

// src: STRING "PlayMagicShaderVisuals" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Plays an effect shader on the calling reference (or the player) for the given duration (default -1) when its cell
// is loaded and it has 3D. The thread's allocation context is set to 0x5C while it plays.
bool Cmd_PlayMagicShaderVisuals_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                        TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                        ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    float duration = -1.0f;
    TESForm* shader = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &shader,
                       &duration)) {
        return false;
    }
    if (!refObject) {
        refObject = reinterpret_cast<TESObjectREFR*>(pPlayer);
    }
    if (TES_IsCellLoaded(tes_f, *reinterpret_cast<TESObjectCELL**>(reinterpret_cast<char*>(refObject) + 0xB8), false) &&
        reinterpret_cast<TESObjectREFRVirtuals140*>(refObject)->Get3D()) {
        const uint32_t savedContext = etMemContextS;
        etMemContextS = 0x5C;
        ReferenceEffect_InstantiateTransientHitEffect(refObject, shader, duration, NULL, false, false, NULL, false);
        etMemContextS = savedContext;
    }
    return true;
}
}   // namespace f4m_1405024e0

// @f4 0x1405027b0
// Script::StopMagicShader   tesscriptfunctions.cpp:12815
namespace f4m_1405027c0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESEffectShader;

// stand-in: TESObjectREFR (only the display name is used here)
class TESObjectREFR {
public:
    const char* TESObjectREFR_GetBaseFullName();        // the reference's display name
};

// stand-in: the manager of the running effect shaders and art objects
class ReferenceEffectController {
public:
    void ProcessLists_FinishShaderEffect(TESObjectREFR* target, TESEffectShader* shader);  // stops the shader on the target
};

extern ReferenceEffectController* DAT_1458cee98;    // the reference effect manager
extern TESObjectREFR* pPlayer;    // the player reference

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: StopMagicShaderVisuals)
bool Cmd_StopMagicShaderVisuals_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    float fadeTime = -1.0f;
    TESEffectShader* shader = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &shader,
            &fadeTime))
        return false;
    if (!thisObj)
        thisObj = pPlayer;
    DAT_1458cee98->ProcessLists_FinishShaderEffect(thisObj, shader);
    if (thisObj->TESObjectREFR_GetBaseFullName()) {
        ConsoleLog* log = DAT_1458e0ae0;
        log->ConsoleLog_PrintLine("Shader effect has been removed from %s", thisObj->TESObjectREFR_GetBaseFullName());
        return true;
    }
    DAT_1458e0ae0->ConsoleLog_PrintLine("Shader effect has been removed from reference");
    return true;
}
}   // namespace f4m_1405027c0

// @f4 0x1405028a0
// Script::StopMagicEffect   tesscriptfunctions.cpp:12845
namespace f4m_1405028b0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

class PlayerCharacter;
class EffectSetting;
class ProcessLists;

extern PlayerCharacter* pPlayer;  // the player
extern ProcessLists* DAT_1458cee98;     // the process lists, which play effect shaders and art on references

void ProcessLists_FinishModelEffect(ProcessLists* manager, TESObjectREFR* target, void* effectShader);  // stops an effect shader on a reference
void ProcessLists_FinishShaderEffect(ProcessLists* manager, TESObjectREFR* target, void* artObject);     // stops an art object on a reference
const char* TESObjectREFR_GetBaseFullName(TESObjectREFR* ref);                                 // a reference's display name, or NULL

// A pointer member of an object.
inline void* PointerAt(const void* object, uint32_t offset)
{
    return *reinterpret_cast<void* const*>(static_cast<const char*>(object) + offset);
}

// src: STRING "StopMagicEffectVisuals" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Stops the effect shader and art object of a magic effect on the calling reference (or the player). They come from
// the effect's visual data (+0x138) when it has some, otherwise from the effect itself (+0x108 and +0xA8).
bool Cmd_StopMagicEffectVisuals_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                        TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                        ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    float duration = -1.0f;
    EffectSetting* effect = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &effect,
                       &duration)) {
        return false;
    }
    if (!refObject) {
        refObject = reinterpret_cast<TESObjectREFR*>(pPlayer);
    }
    if (effect) {
        void* visuals = PointerAt(effect, 0x138);
        void* effectShader = visuals ? PointerAt(visuals, 0x20) : PointerAt(effect, 0x108);
        void* artObject = visuals ? PointerAt(visuals, 0x28) : PointerAt(effect, 0xA8);
        if (effectShader) {
            ProcessLists_FinishModelEffect(DAT_1458cee98, refObject, effectShader);
        }
        if (artObject) {
            ProcessLists_FinishShaderEffect(DAT_1458cee98, refObject, artObject);
        }
        if (Script_m_bSystemOutput) {
            if (TESObjectREFR_GetBaseFullName(refObject)) {
                ConsoleLog* console = DAT_1458e0ae0;
                console->ConsoleLog_PrintLine("Visual effect has been removed from %s", TESObjectREFR_GetBaseFullName(refObject));
            } else {
                DAT_1458e0ae0->ConsoleLog_PrintLine("Visual effect has been removed from reference");
            }
        }
    }
    return true;
}
}   // namespace f4m_1405028b0

// @f4 0x140502a00
// Script::PreloadMagicEffect   tesscriptfunctions.cpp:12935
namespace f4m_140502a10 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class EffectSetting;

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "PreloadMagicEffect", opcode 0x1163; this is the command's execute function, named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Reads its Magic Effect argument; this build does nothing further with it.
bool Cmd_PreloadMagicEffect_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                    TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                    ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    EffectSetting* effect = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &effect)) {
        return false;
    }
    return true;
}
}   // namespace f4m_140502a10

// @f4 0x140502a60
// Script::SetActorAlpha   tesscriptfunctions.cpp:12961
namespace f4m_140502a70 {
class AIProcess;

class Actor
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
    virtual void Unk08B();
    virtual void Unk08C();
    virtual void Unk08D();
    virtual void Unk08E();
    virtual void Unk08F();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk09A();
    virtual void Unk09B();
    virtual void Unk09C();
    virtual void Unk09D();
    virtual void Unk09E();
    virtual void Unk09F();
    virtual void Unk0A0();
    virtual void Unk0A1();
    virtual void Unk0A2();
    virtual void Unk0A3();
    virtual void Unk0A4();
    virtual void Unk0A5();
    virtual void Unk0A6();
    virtual void Unk0A7();
    virtual void Unk0A8();
    virtual void Unk0A9();
    virtual void Unk0AA();
    virtual void Unk0AB();
    virtual void Unk0AC();
    virtual void Unk0AD();
    virtual void Unk0AE();
    virtual void Unk0AF();
    virtual void Unk0B0();
    virtual void Unk0B1();
    virtual void Unk0B2();
    virtual void Unk0B3();
    virtual void Unk0B4();
    virtual void Unk0B5();
    virtual void Unk0B6();
    virtual void Unk0B7();
    virtual void Unk0B8();
    virtual void Unk0B9();
    virtual void Unk0BA();
    virtual void Unk0BB();
    virtual void Unk0BC();
    virtual void Unk0BD();
    virtual void Unk0BE();
    virtual void Unk0BF();
    virtual void Unk0C0();
    virtual void Unk0C1();
    virtual void Unk0C2();
    virtual void Unk0C3();
    virtual void Unk0C4();
    virtual void Unk0C5();
    virtual void Unk0C6();
    virtual void Unk0C7();
    virtual void Unk0C8();
    virtual void Unk0C9();
    virtual void Unk0CA();
    virtual void Unk0CB();
    virtual void Unk0CC();
    virtual void Unk0CD();
    virtual void Unk0CE();
    virtual void Unk0CF();
    virtual void Unk0D0();
    virtual void Unk0D1();
    virtual void Unk0D2();
    virtual void Unk0D3();
    virtual void Unk0D4();
    virtual void Unk0D5();
    virtual void Unk0D6();
    virtual void Unk0D7();
    virtual void Unk0D8();
    virtual void Unk0D9();
    virtual void Unk0DA();
    virtual void Unk0DB();
    virtual void Unk0DC();
    virtual void Unk0DD();
    virtual void Unk0DE();
    virtual void Unk0DF();
    virtual void Unk0E0();
    virtual void Unk0E1();
    virtual void Unk0E2();
    virtual void Unk0E3();
    virtual void Unk0E4();
    virtual void Unk0E5();
    virtual void Unk0E6();
    virtual void Unk0E7();
    virtual void Unk0E8();
    virtual void Unk0E9();
    virtual void Unk0EA();
    virtual void Unk0EB();
    virtual void Unk0EC();
    virtual void Unk0ED();
    virtual void Unk0EE();
    virtual void Unk0EF();
    virtual void Unk0F0();
    virtual void Unk0F1();
    virtual void Unk0F2();
    virtual void Unk0F3();
    virtual void Unk0F4();
    virtual void Unk0F5();
    virtual void Unk0F6();
    virtual void Unk0F7();
    virtual void Unk0F8();
    virtual void Unk0F9();
    virtual void Unk0FA();
    virtual void UpdateProcessState();

    unsigned int unk08;
    unsigned int unk0C;
    unsigned int unk10;
    unsigned int unk14;
    unsigned char unk18;
    unsigned char unk19;
    unsigned char formType;
    char pad1B[0x300 - 0x1B];
    AIProcess* currentProcess;
};

extern Actor* pPlayer;

bool Script_ParseParameters(void* vm, void* stackId, void* arg8, Actor* ref, void* arg4, void* arg5, void* arg6,
                   float* value, int* mode);
void AIProcess_SetAlphaMult(AIProcess* process, float value);

// Reads a value and mode through Script_ParseParameters, clamps the value to [0, 1] (offset when the mode
// is zero) and hands it to the target actor's process, defaulting to pPlayer when no
// reference is given.
bool Script_SetActorAlpha(void* vm, void* stackId, Actor* ref, void* arg4, void* arg5, void* arg6, void* arg7,
                   void* arg8)
{
    float value = 0.0f;
    int mode = 0;
    if (!Script_ParseParameters(vm, stackId, arg8, ref, arg4, arg5, arg6, &value, &mode)) {
        return false;
    }

    if (!ref) {
        ref = pPlayer;
    }
    Actor* actor = ref->formType == 0x41 ? ref : 0;
    if (actor && ref->currentProcess) {
        float lower = 0.0f;
        if (value >= 0.0f) {
            lower = value;
        }
        value = lower > 1.0f ? 1.0f : lower;
        if (mode == 0) {
            value += 2.0f;
        }
        AIProcess_SetAlphaMult(ref->currentProcess, value);
        ref->UpdateProcessState();
    }
    return true;
}
}   // namespace f4m_140502a70

// @f4 0x140502bf0
// Script::IsAnimPlayingFunction   tesscriptfunctions.cpp:3474
namespace f4m_140502c00 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

class NiAVObject;
class NiControllerManager;

// The reference class's virtual functions up to slot 140 (vtable offset 0x460); the earlier slots are not used here.
class TESObjectREFRVirtuals140 {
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
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual NiAVObject* Get3D();  // 140
};

// A scene graph object's virtual functions up to slot 4 (vtable offset 0x20); the earlier slots are not used here.
class NiObjectVirtuals4 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void* AsNode();  // 4
};

// An animation sequence (only its state is used: nonzero while it plays).
struct NiControllerSequenceState {
    uint8_t pad00[0x68];  // 00
    int32_t state;        // 68
};

// The controller manager's sequence list (+0x50) and its count (+0x5A).
struct NiControllerManagerSequences {
    uint8_t pad00[0x50];                     // 00
    NiControllerSequenceState** sequences;   // 50
    uint16_t pad58;                          // 58
    uint16_t count;                          // 5A
};

extern const char* animGroupInfo[];  // the animation group names, indexed by group

NiControllerManagerSequences* NiControllerManager_GetNiControllerManager(void* node);                            // the node's controller manager
NiControllerSequenceState* NiControllerManager_GetSequenceByName(NiControllerManagerSequences* manager, void* name);  // a sequence by name
void* BSFixedString_ctor(void* string, const char* text);                                // makes a string from text; returns it
void BSFixedString_dtor(void* string);                                                   // destroys the string

// src: STRING "IsAnimPlaying" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Sets result to 1 when the calling reference is playing the given animation group, or any animation when no group
// (0xFF) is given, and reports it when console echo is on.
bool Cmd_IsAnimPlaying_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t group = 0xFF;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &group)) {
        return false;
    }
    result = 0.0f;
    if (refObject) {
        NiAVObject* root = reinterpret_cast<TESObjectREFRVirtuals140*>(refObject)->Get3D();
        NiControllerManagerSequences* manager = NiControllerManager_GetNiControllerManager(root ? reinterpret_cast<NiObjectVirtuals4*>(root)->AsNode() : NULL);
        if (manager) {
            if (group == 0xFF) {
                for (uint32_t i = 0; i < manager->count; ++i) {
                    NiControllerSequenceState* sequence = manager->sequences[i];
                    if (sequence && sequence->state != 0) {
                        result = 1.0f;
                    }
                }
            } else {
                void* name;
                NiControllerSequenceState* sequence = NiControllerManager_GetSequenceByName(manager, BSFixedString_ctor(&name, animGroupInfo[group]));
                BSFixedString_dtor(&name);
                if (sequence && sequence->state != 0) {
                    result = 1.0f;
                }
            }
        }
        if (Script_m_bSystemOutput) {
            DAT_1458e0ae0->ConsoleLog_PrintLine("IsAnimPlaying -> %1.0f", result);
        }
    }
    return true;
}
}   // namespace f4m_140502c00

// @f4 0x140502e50
// Script::ToggleActorAI   tesscriptfunctions.cpp:23877
namespace f4m_140502e60 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();

    const char* TESObjectREFR_GetBaseFullName();        // the reference's display name
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool IsAIProcessing() const { return (m_boolFlags >> 1) & 1; }
    void Actor_SetProcessMe(bool processing, bool arg2);    // turns the actor's AI processing on or off

    uint8_t pad08[0x2d0 - 0x08];
    uint32_t m_boolFlags;               // 2d0
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: ToggleActorsAI)
bool Cmd_ToggleActorsAI_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    Actor* actor = dynamic_cast<Actor*>(thisObj);
    if (actor) {
        actor->Actor_SetProcessMe(!actor->IsAIProcessing(), false);
        if (Script_m_bSystemOutput) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->ConsoleLog_PrintLine("%s processing is  %s", actor->TESObjectREFR_GetBaseFullName(), actor->IsAIProcessing() ? "On" : "Off");
        }
    }
    return true;
}
}   // namespace f4m_140502e60

// @f4 0x140502f20
// Script::IsActorsAIOff   tesscriptfunctions.cpp:1668
namespace f4m_140502f30 {
extern char DAT_1436cc750,DAT_1436cb328;extern const char DAT_142c9a4a0[],DAT_142c9a4a4[],DAT_142c9a4a8[];extern __declspec(thread) bool Script_m_bSystemOutput;
void* RTDynamicCast(void*,int,const void*,const void*,int);
struct Actor{unsigned long long unk000; unsigned long long unk008; unsigned long long unk010; unsigned long long unk018; unsigned long long unk020; unsigned long long unk028; unsigned long long unk030; unsigned long long unk038; unsigned long long unk040; unsigned long long unk048; unsigned long long unk050; unsigned long long unk058; unsigned long long unk060; unsigned long long unk068; unsigned long long unk070; unsigned long long unk078; unsigned long long unk080; unsigned long long unk088; unsigned long long unk090; unsigned long long unk098; unsigned long long unk0a0; unsigned long long unk0a8; unsigned long long unk0b0; unsigned long long unk0b8; unsigned long long unk0c0; unsigned long long unk0c8; unsigned long long unk0d0; unsigned long long unk0d8; unsigned long long unk0e0; unsigned long long unk0e8; unsigned long long unk0f0; unsigned long long unk0f8; unsigned long long unk100; unsigned long long unk108; unsigned long long unk110; unsigned long long unk118; unsigned long long unk120; unsigned long long unk128; unsigned long long unk130; unsigned long long unk138; unsigned long long unk140; unsigned long long unk148; unsigned long long unk150; unsigned long long unk158; unsigned long long unk160; unsigned long long unk168; unsigned long long unk170; unsigned long long unk178; unsigned long long unk180; unsigned long long unk188; unsigned long long unk190; unsigned long long unk198; unsigned long long unk1a0; unsigned long long unk1a8; unsigned long long unk1b0; unsigned long long unk1b8; unsigned long long unk1c0; unsigned long long unk1c8; unsigned long long unk1d0; unsigned long long unk1d8; unsigned long long unk1e0; unsigned long long unk1e8; unsigned long long unk1f0; unsigned long long unk1f8; unsigned long long unk200; unsigned long long unk208; unsigned long long unk210; unsigned long long unk218; unsigned long long unk220; unsigned long long unk228; unsigned long long unk230; unsigned long long unk238; unsigned long long unk240; unsigned long long unk248; unsigned long long unk250; unsigned long long unk258; unsigned long long unk260; unsigned long long unk268; unsigned long long unk270; unsigned long long unk278; unsigned long long unk280; unsigned long long unk288; unsigned long long unk290; unsigned long long unk298; unsigned long long unk2a0; unsigned long long unk2a8; unsigned long long unk2b0; unsigned long long unk2b8; unsigned long long unk2c0; unsigned long long unk2c8;unsigned flags;bool Disabled()const{return (flags>>1)&1;}const char* TESObjectREFR_GetBaseFullName();};
struct Console{void ConsoleLog_PrintLine(const char*,...);};extern Console* DAT_1458e0ae0;
bool Script_IsActorsAIOff(void*,const char*,void* target,void*,void*,void*,float& result,unsigned&){
 Actor* actor=(Actor*)RTDynamicCast(target,0,&DAT_1436cb328,&DAT_1436cc750,0);
 if(actor){if(!actor->Disabled())result=1.0f;else result=0.0f;
 if(Script_m_bSystemOutput){Console* console=DAT_1458e0ae0;console->ConsoleLog_PrintLine(DAT_142c9a4a8,actor->TESObjectREFR_GetBaseFullName(),actor->Disabled()?DAT_142c9a4a0:DAT_142c9a4a4);}}
 return true;
}
}   // namespace f4m_140502f30

// @f4 0x140502ff0
// Script::SetAllReachable   tesscriptfunctions.cpp:1693
namespace f4m_140503000 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetAllReachable", opcode 0x1159; this is the command's execute function, named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Reads its Integer argument; this build does nothing further with it.
bool Cmd_SetAllReachable_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                 TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                 ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t allReachable = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &allReachable)) {
        return false;
    }
    return true;
}
}   // namespace f4m_140503000

// @f4 0x1405030c0
// Script::SetNoAvoidance   tesscriptfunctions.cpp:1743
namespace f4m_1405030d0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetNoAvoidance", opcode 0x115b; this is the command's execute function, named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Reads its Integer argument; this build does nothing further with it.
bool Cmd_SetNoAvoidance_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t noAvoidance = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &noAvoidance)) {
        return false;
    }
    return true;
}
}   // namespace f4m_1405030d0

// @f4 0x140503160
// Script::SetLevelFunction   tesscriptfunctions.cpp:12107
namespace f4m_140503170 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: TESActorBaseData (only the level fields are used here)
class TESActorBaseData {
public:
    void TESActorBaseData_SetLevel(uint16_t level);         // sets the level (or the level multiplier)
    void TESActorBaseData_SetCalcLevelMin(uint16_t level);         // sets the minimum level
    void TESActorBaseData_SetCalcLevelMax(uint16_t level);         // sets the maximum level
    void TESActorBaseData_SetFlagBit(uint32_t flag, bool set, bool a3);  // sets or clears an actor base flag
};

// stand-in: TESNPC (only the actor base data is used here)
class TESNPC {
public:
    uint8_t pad00[0x68];
    TESActorBaseData m_actorData;       // 68
};

// stand-in: what the actor keeps at +0xf8 (refreshed after a level change)
class ActorLevelCache {
public:
    void BGSInventoryList_RemoveDefaultLeveledItems();               // recomputes it
};

// stand-in: TESObjectREFR (polymorphic, RTTI name used by dynamic_cast)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void vf008(); virtual void vf010(); virtual void vf018(); virtual void vf020();
    virtual void vf028(); virtual void vf030(); virtual void vf038(); virtual void vf040();
    virtual void vf048(); virtual void vf050(); virtual void vf058(); virtual void vf060();
    virtual void vf068(); virtual void vf070(); virtual void vf078(); virtual void vf080();
    virtual void vf088(); virtual void vf090(); virtual void vf098(); virtual void vf0A0();
    virtual void vf0A8(); virtual void vf0B0(); virtual void vf0B8(); virtual void vf0C0();
    virtual void vf0C8(); virtual void vf0D0(); virtual void vf0D8(); virtual void vf0E0();
    virtual void vf0E8(); virtual void vf0F0(); virtual void vf0F8(); virtual void vf100();
    virtual void vf108(); virtual void vf110(); virtual void vf118(); virtual void vf120();
    virtual void vf128(); virtual void vf130(); virtual void vf138(); virtual void vf140();
    virtual void vf148(); virtual void vf150(); virtual void vf158(); virtual void vf160();
    virtual void vf168(); virtual void vf170(); virtual void vf178(); virtual void vf180();
    virtual void vf188(); virtual void vf190(); virtual void vf198(); virtual void vf1A0();
    virtual void vf1A8(); virtual void vf1B0(); virtual void vf1B8(); virtual void vf1C0();
    virtual void vf1C8(); virtual void vf1D0(); virtual void vf1D8(); virtual void vf1E0();
    virtual void vf1E8(); virtual void vf1F0(); virtual void vf1F8(); virtual void vf200();
    virtual void vf208(); virtual void vf210(); virtual void vf218(); virtual void vf220();
    virtual void vf228(); virtual void vf230(); virtual void vf238(); virtual void vf240();
    virtual void vf248(); virtual void vf250(); virtual void vf258(); virtual void vf260();
    virtual void vf268(); virtual void vf270(); virtual void vf278(); virtual void vf280();
    virtual void vf288(); virtual void vf290(); virtual void vf298(); virtual void vf2A0();
    virtual void vf2A8(); virtual void vf2B0(); virtual void vf2B8(); virtual void vf2C0();
    virtual void vf2C8(); virtual void vf2D0(); virtual void vf2D8(); virtual void vf2E0();
    virtual void vf2E8(); virtual void vf2F0(); virtual void vf2F8(); virtual void vf300();
    virtual void vf308(); virtual void vf310(); virtual void vf318(); virtual void vf320();
    virtual void vf328(); virtual void vf330(); virtual void vf338(); virtual void vf340();
    virtual void vf348(); virtual void vf350(); virtual void vf358(); virtual void vf360();
    virtual void vf368(); virtual void vf370(); virtual void vf378(); virtual void vf380();
    virtual void vf388(); virtual void vf390(); virtual void vf398(); virtual void vf3A0();
    virtual void UpdateLevel();         // 3a8

    void TESObjectREFR_InitLeveledItems();               // refreshes the reference after a base change
    void TESObjectREFR_InitDefaultWorn(bool a1, bool a2);   // refreshes the 3D after a base change

    uint8_t pad08[0xf8 - 0x08];
    ActorLevelCache* m_levelCache;      // f8
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    TESNPC* Actor_GetActorBase();            // the actor's base NPC
    void Actor_InitValues();               // refreshes the actor's values after a level change
};

// stand-in: PlayerCharacter
class PlayerCharacter : public Actor {
public:
    void PlayerCharacter_RaiseLevelTo(uint32_t level); // sets the player's level
};

extern PlayerCharacter* pPlayer;  // the player
extern Actor* TESObjectREFR_pPlayerRefr;            // the actor the player controls

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetLevel)
bool Cmd_SetLevel_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    uint32_t level = 0;
    uint32_t levelToPC = 0;
    int32_t minLevel = -1;
    int32_t maxLevel = -1;
    Actor* actor = dynamic_cast<Actor*>(thisObj);
    if (actor) {
        TESNPC* npc = actor->Actor_GetActorBase();
        if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &level,
                &levelToPC, &minLevel, &maxLevel))
            return false;
        if (actor == TESObjectREFR_pPlayerRefr) {
            pPlayer->PlayerCharacter_RaiseLevelTo(level);
        } else {
            TESActorBaseData* data = &npc->m_actorData;
            data->TESActorBaseData_SetLevel((uint16_t)level);
            if (levelToPC)
                data->TESActorBaseData_SetFlagBit(0x80, true, true);
            if (minLevel != -1) {
                data->TESActorBaseData_SetCalcLevelMin((uint16_t)minLevel);
                data->TESActorBaseData_SetFlagBit(0x80, true, true);
            }
            if (maxLevel != -1) {
                data->TESActorBaseData_SetCalcLevelMax((uint16_t)maxLevel);
                data->TESActorBaseData_SetFlagBit(0x80, true, true);
            }
            actor->UpdateLevel();
            if (actor->m_levelCache)
                actor->m_levelCache->BGSInventoryList_RemoveDefaultLeveledItems();
            actor->TESObjectREFR_InitLeveledItems();
            actor->TESObjectREFR_InitDefaultWorn(true, true);
            actor->Actor_InitValues();
        }
    }
    return true;
}
}   // namespace f4m_140503170

// @f4 0x140503330
// Script::ResetFallDamageTimerFunction   tesscriptfunctions.cpp:12163
namespace f4m_140503340 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: the actor's AI process (only the fall timer is used here)
struct AIProcess {
    uint8_t pad000[0x328];
    float m_fallTimer;                  // 328
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    AIProcess* Actor_GetCharController();         // the actor's current AI process
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: ResetFallDamageTimer)
bool Cmd_ResetFallDamageTimer_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result,
    uint32_t& opcodeOffset)
{
    Actor* actor = dynamic_cast<Actor*>(thisObj);
    if (actor && actor->Actor_GetCharController()) {
        AIProcess* process = actor->Actor_GetCharController();
        if (Script_m_bSystemOutput)
            DAT_1458e0ae0->ConsoleLog_PrintLine(" Actor's fall timer is %.02f ", process->m_fallTimer);
    }
    return true;
}
}   // namespace f4m_140503340

// @f4 0x140503510
// Script::GetNoRumorsFunction   tesscriptfunctions.cpp:13170
namespace f4m_140503520 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The GetNoRumors condition, evaluated into result.
bool Script_GetNoRumorsConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetNoRumors", opcode 0x1140; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates GetNoRumors on the calling reference and, when console echo is on, prints the result; returns the condition's status.
bool Cmd_GetNoRumors_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                             TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                             uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(refObject);
    bool evaluated = Script_GetNoRumorsConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        DAT_1458e0ae0->ConsoleLog_PrintLine("GetNoRumors >> %0.2f", result);
    }
    return evaluated;
}
}   // namespace f4m_140503520

// @f4 0x1405035a0
// Script::SetNoRumorsFunction   tesscriptfunctions.cpp:13191
namespace f4m_1405035b0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class ExtraDataList;

// stand-in: the base object of an actor (only the flags word is used here)
struct TESNPC {
    uint8_t pad00[0x70];
    bool GetNoRumors() const { return (m_actorBaseFlags >> 13) & 1; }

    uint32_t m_actorBaseFlags;          // 70 (bit 13: no rumors)
};

// stand-in: TESObjectREFR (polymorphic, RTTI name used by dynamic_cast)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual void vf40();
    virtual void vf48();
    virtual void vf50();
    virtual void vf58();
    virtual void vf60();
    virtual void AddChange(uint32_t changeFlags);   // 68

    uint8_t pad08[0x100 - 0x08];
    ExtraDataList* m_extraList;         // 100
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    TESNPC* Actor_GetActorBase();            // the actor's base object
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool RemoveNoRumorsExtraData(ExtraDataList* list);
void ExtraDataList_SetNoRumors(ExtraDataList* list, bool noRumors);

// src: reasoned name (console command block between Cmd_GetNoRumors_Execute and Cmd_TriggerHitShader_Execute)
bool Cmd_SetNoRumors_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    uint32_t value = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &value))
        return false;

    Actor* actor = dynamic_cast<Actor*>(thisObj);
    if (actor) {
        bool noRumors = false;
        if (value)
            noRumors = true;
        if (noRumors == actor->Actor_GetActorBase()->GetNoRumors())
            RemoveNoRumorsExtraData(actor->m_extraList);
        else
            ExtraDataList_SetNoRumors(actor->m_extraList, noRumors);
        actor->AddChange(0x80000000);
    }
    return true;
}
}   // namespace f4m_1405035b0

// @f4 0x140503680
// Script::TriggerHitShaderFunction   tesscriptfunctions.cpp:13224
namespace f4m_140503690 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class TESImageSpaceModifier : public TESForm {
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);  // looks a form up by its id

// Applies an image-space modifier with a strength.
void ImageSpaceModifierInstanceForm_Trigger(TESImageSpaceModifier* modifier, float strength, void* unk);

extern bool TESImageSpaceModifier_bAllowGetHit;                    // whether the hit shader is enabled
extern TESImageSpaceModifier* TESImageSpaceModifier_pGetHit;  // the hit shader modifier, looked up once

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "TriggerHitShader" (short name "ths"), opcode 0x1144; this is the command's execute function, named the
// way the modding community names command handlers (Cmd_<command>_Execute).
// Plays the hit shader image-space modifier (form 0x162) at the given strength (default 1).
bool Cmd_TriggerHitShader_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    float strength = 1.0f;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &strength)) {
        return false;
    }
    TESImageSpaceModifier* modifier;
    if (!TESImageSpaceModifier_bAllowGetHit) {
        modifier = NULL;
    } else {
        modifier = TESImageSpaceModifier_pGetHit;
        if (!modifier) {
            modifier = dynamic_cast<TESImageSpaceModifier*>(TESForm_GetFormByNumericID(0x162));
            TESImageSpaceModifier_pGetHit = modifier;
        }
    }
    ImageSpaceModifierInstanceForm_Trigger(modifier, strength, NULL);
    return true;
}
}   // namespace f4m_140503690

// @f4 0x140503740
// Script::Reset3DStateFunction   tesscriptfunctions.cpp:13344
namespace f4m_140503750 {
extern "C" void TESObjectREFR_ResetAnimation(void* self);
extern "C" bool ExtraDataList_RemoveSavedAnimation(void* extraDataList);
extern "C" bool ExtraDataList_RemoveSavedHavokData(void* extraDataList);

struct Cls_140503750 {
    uint8_t unk00[0x100];
    void* extraDataList;
};

extern "C" bool Script_Reset3DStateFunction(void* a, void* b, Cls_140503750* self)
{
    if (self != nullptr) {
        TESObjectREFR_ResetAnimation(self);
        ExtraDataList_RemoveSavedAnimation(self->extraDataList);
        ExtraDataList_RemoveSavedHavokData(self->extraDataList);
    }
    return true;
}
}   // namespace f4m_140503750

// @f4 0x140503780
// Script::IsActorRidingMountFunction   tesscriptfunctions.cpp:13261
namespace f4m_140503790 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The IsRidingMount condition, evaluated into result.
bool Script_IsActorRidingMountConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsRidingMount", opcode 0x1147; this is the command's execute function, named the way the modding
// community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsRidingMount on the calling reference and, when console echo is on, prints the result; returns the condition's status.
bool Cmd_IsRidingMount_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(refObject);
    bool evaluated = Script_IsActorRidingMountConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        DAT_1458e0ae0->ConsoleLog_PrintLine("Is actor riding mount >> %0.2f", result);
    }
    return evaluated;
}
}   // namespace f4m_140503790

// @f4 0x140503810
// Script::IsActorBeingRiddenFunction   tesscriptfunctions.cpp:13282
namespace f4m_140503820 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The IsBeingRidden condition, evaluated into result.
bool Script_IsActorBeingRiddenConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsBeingRidden", opcode 0x12ca; this is the command's execute function, named the way the modding
// community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsBeingRidden on the calling reference and, when console echo is on, prints the result; returns the condition's status.
bool Cmd_IsBeingRidden_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(refObject);
    bool evaluated = Script_IsActorBeingRiddenConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        DAT_1458e0ae0->ConsoleLog_PrintLine("Is actor being ridden >> %0.2f", result);
    }
    return evaluated;
}
}   // namespace f4m_140503820

// @f4 0x1405038f0
// Script::SetRigidBodyMass   tesscriptfunctions.cpp:13406
namespace f4m_140503900 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: the task queue the main thread runs
class TaskQueueInterface {
public:
    void TaskQueueInterface_QueueScriptFunctionCall(uint32_t type, ...);     // queues a task
};

extern TaskQueueInterface* TaskQueueInterface_pInstance;   // the task queue singleton

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetRigidBodyMass)
bool Cmd_SetRigidBodyMass_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    float mass;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &mass))
        return false;
    if (!thisObj)
        return false;
    TaskQueueInterface_pInstance->TaskQueueInterface_QueueScriptFunctionCall(0x1156, thisObj, mass);
    return true;
}
}   // namespace f4m_140503900

// @f4 0x140503a10
// Script::IsInDangerousWaterFunction   tesscriptfunctions.cpp:13323
namespace f4m_140503a20 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The IsInDangerousWater condition, evaluated into result.
bool Script_IsInDangerousWaterConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsInDangerousWater", opcode 0x114c; this is the command's execute function, named the way the modding
// community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsInDangerousWater on the calling reference and, when console echo is on, prints the result; returns the condition's status.
bool Cmd_IsInDangerousWater_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                    TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                    ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(refObject);
    bool evaluated = Script_IsInDangerousWaterConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        DAT_1458e0ae0->ConsoleLog_PrintLine("Actor is in lava >> %0.2f", result);
    }
    return evaluated;
}
}   // namespace f4m_140503a20

// @f4 0x140503aa0
// Script::EssentailDeathReloadFunction   tesscriptfunctions.cpp:383
namespace f4m_140503ab0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "EssentialDeathReload", opcode 0x114d; this is the command's execute function.
// Reads its save name argument; this build does nothing further with it.
bool Script_EssentailDeathReloadFunction(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    char saveName[512];
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, saveName)) {
        return false;
    }
    return true;
}
}   // namespace f4m_140503ab0

// @f4 0x140503b10
// Script::SetShowQuestItemsFunction   tesscriptfunctions.cpp:5757
namespace f4m_140503b20 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: PlayerCharacter (only the fields used here)
struct PlayerCharacter {
    uint8_t pad000[0xb6c];
    uint32_t m_sleepSeconds;            // b6c
    uint8_t padb70[0xbac - 0xb70];
    int32_t m_amountSoldStolen;         // bac
    uint8_t padbb0[0xdfc - 0xbb0];
    uint8_t m_flagsDFC;                 // dfc (bit 5: show quest items)
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

extern PlayerCharacter* pPlayer;              // the player

// src: string in the executable (console command table: SetShowQuestItems)
bool Cmd_SetShowQuestItems_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    int32_t show = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &show))
        return false;
    if (show > 0)
        pPlayer->m_flagsDFC |= 0x20;
    else
        pPlayer->m_flagsDFC &= ~0x20;
    return true;
}
}   // namespace f4m_140503b20

// @f4 0x140503b90
// Script::DuplicateNPCStatsFunction   tesscriptfunctions.cpp:5805
namespace f4m_140503ba0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class TESBoundObject : public TESForm {
};

class TESNPC : public TESBoundObject {
};

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

class Actor;
class TESClass;

// The reference as an actor (form type 0x41), or NULL.
inline Actor* AsActor(TESObjectREFR* ref)
{
    return reinterpret_cast<const uint8_t*>(ref)[0x1A] == 0x41 ? reinterpret_cast<Actor*>(ref) : NULL;
}

// A reference's base object (+0xE0).
inline TESBoundObject* BaseObjectOf(void* ref)
{
    return *reinterpret_cast<TESBoundObject**>(static_cast<char*>(ref) + 0xE0);
}

void TESNPC_SetClass(TESNPC* npc, TESClass* npcClass);    // sets the NPC's class
uint16_t TESActorBaseData_GetLevel(void* actorData);                 // the level in an NPC's actor data (+0x68)
void TESActorBaseData_SetLevel(void* actorData, uint16_t level);     // sets that level
void Actor_InitValues(Actor* actor);                        // refreshes the actor after its base changed

// src: STRING "DuplicateNPCStats" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Copies the class (+0x240) and level of the given reference's NPC onto the calling actor's NPC.
bool Cmd_DuplicateNPCStats_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* source = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &source)) {
        return false;
    }
    if (refObject) {
        Actor* actor = AsActor(refObject);
        if (actor && source) {
            TESNPC* npc = dynamic_cast<TESNPC*>(BaseObjectOf(actor));
            TESNPC* sourceNPC = dynamic_cast<TESNPC*>(BaseObjectOf(source));
            if (npc && sourceNPC) {
                TESNPC_SetClass(npc, *reinterpret_cast<TESClass**>(reinterpret_cast<char*>(sourceNPC) + 0x240));
                TESActorBaseData_SetLevel(reinterpret_cast<char*>(npc) + 0x68, TESActorBaseData_GetLevel(reinterpret_cast<char*>(sourceNPC) + 0x68));
                Actor_InitValues(actor);
            }
        }
    }
    return true;
}
}   // namespace f4m_140503ba0

// @f4 0x140503e20
// Script::IsPlayersLastRiddenMountFunction   tesscriptfunctions.cpp:13303
namespace f4m_140503e30 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The IsPlayersLastRiddenMount condition, evaluated into result.
bool Script_IsPlayersLastRiddenMountConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsPlayersLastRiddenMount" (reference function), opcode 0x1153; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsPlayersLastRiddenMount on the calling reference, prints the result when console echo is on, and
// returns its status.
bool Cmd_IsPlayersLastRiddenMount_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                          TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                          ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(refObject);
    bool evaluated = Script_IsPlayersLastRiddenMountConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        DAT_1458e0ae0->ConsoleLog_PrintLine("Actor players last ridden horse >> %0.2f", result);
    }
    return evaluated;
}
}   // namespace f4m_140503e30

// @f4 0x1405040f0
// Script::SetItemValueFunction   tesscriptfunctions.cpp:13512
namespace f4m_140504100 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: TESObject (a base object)
class TESObject {
public:
    virtual ~TESObject();
};

// stand-in: TESValueForm (the gold value component of a base object)
class TESValueForm {
public:
    virtual ~TESValueForm();

    void TESValueForm_SetFormValue(int32_t value);  // sets the value
};

// stand-in: TESObjectREFR (only the base object and the display name are used here)
class TESObjectREFR {
public:
    const char* TESObjectREFR_GetBaseFullName();        // the reference's display name

    uint8_t pad00[0xe0];
    TESObject* m_baseObject;            // e0
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: SetItemValue)
bool Cmd_SetItemValue_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    int32_t value = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &value))
        return false;
    if (thisObj && thisObj->m_baseObject) {
        TESValueForm* valueForm = dynamic_cast<TESValueForm*>(thisObj->m_baseObject);
        if (valueForm) {
            valueForm->TESValueForm_SetFormValue(value);
            if (Script_m_bSystemOutput) {
                ConsoleLog* log = DAT_1458e0ae0;
                log->ConsoleLog_PrintLine("%s has been set to a VALUE of %i", thisObj->TESObjectREFR_GetBaseFullName(), value);
            }
        }
    }
    return true;
}
}   // namespace f4m_140504100

// @f4 0x1405041e0
// Script::ShowQuestObjectives   tesscriptfunctions.cpp:23929
namespace f4m_1405041f0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

class TESQuest;
class PlayerCharacter;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

extern PlayerCharacter* pPlayer;  // the player

// A heap-allocated text buffer.
struct ShowQuestObjectivesString {
    char* data;      // 00
    uint32_t sizes;  // 08
};

// The full-name component of a form (its virtual GetFullName is slot 8, vtable offset 0x40).
class ShowQuestObjectivesFullName {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual const char* GetFullName();  // 8
};

// A quest objective: its quest at +0x08 and its index at +0x1C.
struct ShowQuestObjectivesObjective {
    void* unk00;       // 00
    TESQuest* quest;   // 08
    char unk10[0x0C];  // 10
    uint16_t index;    // 1C
};

// One of the player's objective entries (16 bytes).
struct ShowQuestObjectivesEntry {
    ShowQuestObjectivesObjective* objective;  // 00
    uint32_t instance;                        // 08
    uint32_t state;                           // 0C
};

// The player's objective array (at +0x7D8 of the player): its data and, at +0x10, its size.
struct ShowQuestObjectivesArray {
    ShowQuestObjectivesEntry* data;  // 00
    uint64_t capacity;               // 08
    uint32_t size;                   // 10
};

// The first entry of the array, or NULL when it is empty.
inline ShowQuestObjectivesEntry* ObjectivesBegin(ShowQuestObjectivesArray* array)
{
    return array->size == 0 ? 0 : array->data;
}

// One past the last entry of the array, or NULL when it is empty.
inline ShowQuestObjectivesEntry* ObjectivesEnd(ShowQuestObjectivesArray* array)
{
    return array->size == 0 ? 0 : array->data + array->size;
}

// The per-quest printer (it carries no state).
struct ShowQuestObjectivesPrinter {
};

void BSTArray_ForEach(void* objectives, ShowQuestObjectivesPrinter* printer);                 // prints a quest's objectives
void BGSInstancedQuestObjective_GetDisplayText(ShowQuestObjectivesEntry* entry, ShowQuestObjectivesString* text);       // an entry's display text
void BSStringT_Set(ShowQuestObjectivesString* text, const char* source, uint32_t unk);    // sets the text
void BGSQuestInstanceText_ParseString(ShowQuestObjectivesString* text, TESQuest* quest, uint32_t instance);   // fills in alias names

// Frees a text buffer's heap block, if it has one.
inline void ShowQuestObjectivesFree(ShowQuestObjectivesString& text)
{
    char* block = text.data;
    if (block) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(block, false);
        text.data = NULL;
    }
}

// The quest's full-name component (+0x28).
inline ShowQuestObjectivesFullName* QuestObjectivesNameOf(TESQuest* quest)
{
    return reinterpret_cast<ShowQuestObjectivesFullName*>(reinterpret_cast<char*>(quest) + 0x28);
}

// The quest's current instance (+0x50).
inline uint32_t QuestInstanceOf(TESQuest* quest)
{
    return *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(quest) + 0x50);
}

// src: STRING "ShowQuestObjectives" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Prints the given quest's objectives, or else every objective the player has, grouped under a "== name ==" header
// and "( Instance: n )" line per quest instance, each as "index text state".
bool Cmd_ShowQuestObjectives_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                     TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                     ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESQuest* quest = NULL;
    ShowQuestObjectivesPrinter printer;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &quest)) {
        return false;
    }
    if (quest) {
        BSTArray_ForEach(reinterpret_cast<char*>(quest) + 0x118, &printer);
    } else {
        ShowQuestObjectivesArray* objectives =
            reinterpret_cast<ShowQuestObjectivesArray*>(reinterpret_cast<char*>(pPlayer) + 0x7D8);
        TESQuest* lastQuest = NULL;
        for (ShowQuestObjectivesEntry* it = ObjectivesBegin(objectives), *end = ObjectivesEnd(objectives); it != end; ++it) {
            ShowQuestObjectivesString text;
            text.data = NULL;
            text.sizes = 0;
            BGSInstancedQuestObjective_GetDisplayText(it, &text);
            if (it->objective->quest != lastQuest || (lastQuest && it->instance != QuestInstanceOf(lastQuest))) {
                if (lastQuest) {
                    DAT_1458e0ae0->ConsoleLog_PrintLine(" ");
                }
                lastQuest = it->objective->quest;
                if (lastQuest) {
                    const char* fullName = QuestObjectivesNameOf(lastQuest)->GetFullName();
                    ShowQuestObjectivesString name;
                    name.data = NULL;
                    name.sizes = 0;
                    BSStringT_Set(&name, fullName, 0);
                    BGSQuestInstanceText_ParseString(&name, lastQuest, it->instance);
                    DAT_1458e0ae0->ConsoleLog_PrintLine("== %s ==", name.data ? name.data : "");
                    DAT_1458e0ae0->ConsoleLog_PrintLine("( Instance: %u )", it->instance);
                    ShowQuestObjectivesFree(name);
                }
            }
            const char* state;
            switch (it->state) {
            case 2:
            case 3:
                state = "COMPLETED";
                break;
            default:
                state = it->state == 1 || it->state == 5 ? "DISPLAYED" : "DORMANT";
                break;
            }
            DAT_1458e0ae0->ConsoleLog_PrintLine("%u %s %s", it->objective->index, text.data ? text.data : "", state);
            ShowQuestObjectivesFree(text);
        }
    }
    return true;
}
}   // namespace f4m_1405041f0

// @f4 0x140504580
// Script::SetSceneIsComplex   tesscriptfunctions.cpp:13645
namespace f4m_140504590 {
// src: F03 script extraction reference; original diagnostic string SceneComplex count.
extern bool Script_ParseParameters(void*,void*,unsigned*,void*,void*,void*,void*,...);
extern __declspec(thread) unsigned char Script_m_bSystemOutput;extern long Main_iSceneIsComplex;extern void* DAT_1458e0ae0;void ConsoleLog_PrintLine(void*,const char*,...);
bool Script_SetSceneIsComplex(void* params,void* data,void* object,void* containing,void* script,void* events,double* result,unsigned* offset){unsigned value;if(!Script_ParseParameters(params,data,offset,object,containing,script,events,&value))return false;if(Script_m_bSystemOutput){if(value)_InterlockedIncrement(&Main_iSceneIsComplex);else _InterlockedDecrement(&Main_iSceneIsComplex);ConsoleLog_PrintLine(DAT_1458e0ae0,"SceneComplex count >> %i",Main_iSceneIsComplex);}return true;}
}   // namespace f4m_140504590

// @f4 0x140504650
// Script::IsEssentialFunction   tesscriptfunctions.cpp:13706
namespace f4m_140504660 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The IsEssential condition, evaluated into result.
bool Script_IsEssentialConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsEssential" (reference function), opcode 0x1162; this is the command's execute function, named the
// way the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsEssential on the calling reference and, when console echo is on, prints the result.
bool Cmd_IsEssential_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                             TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                             uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(refObject);
    Script_IsEssentialConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        DAT_1458e0ae0->ConsoleLog_PrintLine("IsEssential >> %0.2f", result);
    }
    return true;
}
}   // namespace f4m_140504660

// @f4 0x1405046d0
// Script::IsActorFunction   tesscriptfunctions.cpp:13724
namespace f4m_1405046e0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The IsActor condition, evaluated into result.
bool Script_IsActorConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsActor" (reference function), opcode 0x1161; this is the command's execute function, named the way
// the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsActor on the calling reference and, when console echo is on, prints the result.
bool Cmd_IsActor_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                         TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                         uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(refObject);
    Script_IsActorConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        DAT_1458e0ae0->ConsoleLog_PrintLine("IsActor >> %0.2f", result);
    }
    return true;
}
}   // namespace f4m_1405046e0

// @f4 0x140504750
// Script::IsPlayerMovingIntoNewSpaceFunction   tesscriptfunctions.cpp:13744
namespace f4m_140504760 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The IsPlayerMovingIntoNewSpace condition, evaluated into result.
bool Script_IsPlayerMovingIntoNewSpaceConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsPlayerMovingIntoNewSpace", opcode 0x1166; this is the command's execute function, named the way the
// modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsPlayerMovingIntoNewSpace on the calling reference and, when console echo is on, prints the result.
bool Cmd_IsPlayerMovingIntoNewSpace_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                            TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                            ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(refObject);
    Script_IsPlayerMovingIntoNewSpaceConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        DAT_1458e0ae0->ConsoleLog_PrintLine("Player is moving to new area >> %0.2f", result);
    }
    return true;
}
}   // namespace f4m_140504760

// @f4 0x1405047f0
// Script::GetTimeDeadFunction   tesscriptfunctions.cpp:13764
namespace f4m_140504800 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The GetTimeDead condition, evaluated into result.
bool Script_GetTimeDeadConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetTimeDead", opcode 0x1169; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates GetTimeDead on the calling reference and, when console echo is on, prints the result.
bool Cmd_GetTimeDead_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                             TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                             uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(refObject);
    Script_GetTimeDeadConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        DAT_1458e0ae0->ConsoleLog_PrintLine("time dead >> %0.2f", result);
    }
    return true;
}
}   // namespace f4m_140504800

// @f4 0x140504870
// Script::DamageObjectFunction   tesscriptfunctions.cpp:13783
namespace f4m_140504880 {
bool Script_ParseParameters(void* a, void* b, void* h, void* c, void* d, void* e, void* f, ...);

struct ConsoleLog;
extern ConsoleLog* TaskQueueInterface_pInstance;
void TaskQueueInterface_QueueScriptFunctionCall(ConsoleLog* log, uint32_t messageID, void* target, ...);

// Runs the lookup and reports its value for the target.
bool Script_DamageObjectFunction(void* a, void* b, void* c, void* d, void* e, void* f, void* unused, void* h) {
    float value = 0.0f;
    if (!Script_ParseParameters(a, b, h, c, d, e, f, &value)) {
        return false;
    }
    if (!c) {
        return false;
    }
    TaskQueueInterface_QueueScriptFunctionCall(TaskQueueInterface_pInstance, 0x116c, c, value);
    return true;
}
}   // namespace f4m_140504880

// @f4 0x140504940
// Script::IsPlayerActionActiveFunction   tesscriptfunctions.cpp:13834
namespace f4m_140504950 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The IsPlayerActionActive condition, evaluated into result with the parsed arguments as its parameters.
bool Script_IsPlayerActionActiveConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsPlayerActionActive", opcode 0x1170; this is the command's execute function, named the way the
// modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Integer) and evaluates IsPlayerActionActive on the calling reference with them.
bool Cmd_IsPlayerActionActive_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                      TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                      ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t first = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(refObject);
    return Script_IsPlayerActionActiveConditionFunction(params, reinterpret_cast<void*>(static_cast<intptr_t>(first)), NULL, result);
}
}   // namespace f4m_140504950

// @f4 0x140504ae0
// Script::AddPerkFunction   tesscriptfunctions.cpp:13902
namespace f4m_140504af0 {
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class TESFaction;

class Actor : public TESObjectREFR {
public:
    void Actor_SetCrimeTrackingFaction(TESFaction* faction);         // sets the actor's crime faction
    void Actor_SetCommandState(bool commandable, bool unk);  // sets whether the actor accepts commands
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes command results to the console

// src: public modding-community layout of the full-name form component; slot 8 returns the name.
class TESFullName {
public:
    virtual ~TESFullName();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual uint32_t GetFullNameLength() const;
    virtual const char* GetFullName() const;  // slot 8
};

// A perk form; its full-name component follows the form header.
struct BGSPerk {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    TESFullName fullName;  // 20
};

void Actor_AddPerk(Actor* actor, BGSPerk* perk, uint8_t rank);  // adds the perk to the actor
uint8_t Actor_GetPerkRank(Actor* actor, BGSPerk* perk);             // the actor's rank in the perk
const char* TESObjectREFR_GetBaseFullName(TESObjectREFR* ref);                   // the reference's display name

// src: STRING "AddPerk" (reference function), opcode 0x1176; this is the command's execute function, named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Gives the calling actor the perk; with console echo on, reports the rank it now has.
bool Cmd_AddPerk_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                         TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                         uint32_t& offset)
{
    Actor* actor = NULL;
    BGSPerk* perk = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &perk)) {
        return false;
    }
    if (refObject && refObject->cFormType == 0x41) {
        actor = static_cast<Actor*>(refObject);
    }
    if (perk && actor) {
        Actor_AddPerk(actor, perk, 0);
        uint8_t rank = Actor_GetPerkRank(actor, perk);
        if (Script_m_bSystemOutput && rank) {
            ConsoleLog* console = DAT_1458e0ae0;
            console->ConsoleLog_PrintLine("Added Perk %s to %s with rank %u", perk->fullName.GetFullName(),
                                   TESObjectREFR_GetBaseFullName(actor), rank);
        }
    }
    return true;
}
}   // namespace f4m_140504af0

// @f4 0x140504c00
// Script::RemovePerkFunction   tesscriptfunctions.cpp:13931
namespace f4m_140504c10 {
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class TESFaction;
class BGSPerk;

class Actor : public TESObjectREFR {
public:
    void Actor_SetCrimeTrackingFaction(TESFaction* faction);         // sets the actor's crime faction
    void Actor_SetCommandState(bool commandable, bool unk);  // sets whether the actor accepts commands
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

void Actor_RemovePerk(Actor* actor, BGSPerk* perk);  // removes the perk from the actor

// src: STRING "RemovePerk" (reference function), opcode 0x11a7; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Applies to the calling reference only when it is an actor.
bool Cmd_RemovePerk_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                            TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                            uint32_t& offset)
{
    Actor* actor = NULL;
    BGSPerk* perk = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &perk)) {
        return false;
    }
    if (refObject && refObject->cFormType == 0x41) {
        actor = static_cast<Actor*>(refObject);
    }
    if (perk && actor) {
        Actor_RemovePerk(actor, perk);
    }
    return true;
}
}   // namespace f4m_140504c10

// @f4 0x140504d30
// Script::SetAllyFunction   tesscriptfunctions.cpp:7236
namespace f4m_140504d40 {
struct Command;
struct Script;
struct ScriptContext;
struct Actor;
struct RelationshipManager;

extern RelationshipManager* DAT_1458cee98;

bool Script_ParseParameters(const Command* command, const uint8_t* data, uint32_t* cursor,
                   Actor* subject, Actor* target, const Script* script, ScriptContext* context,
                   Actor** first, Actor** second, uint32_t* firstState, uint32_t* secondState);
void TESFaction_SetFactionFightReaction(Actor* actor, Actor* other, uint32_t relationship);
void ProcessLists_ClearCachedFactionFightReactions(RelationshipManager* manager);

bool Script_SetAllyFunction(const Command* command, const uint8_t* data, Actor* subject, Actor* target,
                   const Script* script, ScriptContext* context, uint32_t* result, uint32_t* cursor)
{
    Actor* first = 0;
    Actor* second = 0;
    uint32_t firstState = 0;
    uint32_t secondState = 0;
    if (!Script_ParseParameters(command, data, cursor, subject, target, script, context,
                       &first, &second, &firstState, &secondState))
        return false;

    *result = 0;
    if (second && first)
    {
        if (!firstState)
            TESFaction_SetFactionFightReaction(first, second, 2);
        else
            TESFaction_SetFactionFightReaction(first, second, 3);
        if (!secondState)
            TESFaction_SetFactionFightReaction(second, first, 2);
        else
            TESFaction_SetFactionFightReaction(second, first, 3);
        ProcessLists_ClearCachedFactionFightReactions(DAT_1458cee98);
    }
    return true;
}
}   // namespace f4m_140504d40

// @f4 0x140504e20
// Script::SetEnemyFunction   tesscriptfunctions.cpp:7275
namespace f4m_140504e30 {
struct ScriptParameters;
struct ScriptContext;
struct ScriptState;
struct ScriptLocals;
struct ObjectReference;
struct ProcessList;

extern ProcessList* DAT_1458cee98;

bool Script_ParseParameters(const ScriptParameters* parameters, const uint8_t* bytecode,
                   uint32_t* cursor, ObjectReference* caller, ObjectReference* target,
                   ScriptContext* context, ScriptLocals* locals,
                   ObjectReference** first, ObjectReference** second,
                   uint32_t* firstMode, uint32_t* secondMode);
void TESFaction_SetFactionFightReaction(ObjectReference* object, ObjectReference* other, uint32_t useDefault);
void ProcessLists_ClearCachedFactionFightReactions(ProcessList* processes);

bool Script_SetEnemyFunction(const ScriptParameters* parameters, const uint8_t* bytecode,
                   ObjectReference* caller, ObjectReference* target,
                   ScriptContext* context, ScriptLocals* locals,
                   uint32_t* result, uint32_t* cursor)
{
    ObjectReference* first = 0;
    ObjectReference* second = 0;
    uint32_t firstMode = 0;
    uint32_t secondMode = 0;
    if (!Script_ParseParameters(parameters, bytecode, cursor, caller, target, context, locals,
                      &first, &second, &firstMode, &secondMode))
    {
        return false;
    }

    *result = 0;
    if (second && first)
    {
        if (firstMode == 0)
            TESFaction_SetFactionFightReaction(first, second, 1u);
        else
            TESFaction_SetFactionFightReaction(first, second, 0u);

        if (secondMode == 0)
            TESFaction_SetFactionFightReaction(second, first, 1u);
        else
            TESFaction_SetFactionFightReaction(second, first, 0u);
        ProcessLists_ClearCachedFactionFightReactions(DAT_1458cee98);
    }
    return true;
}
}   // namespace f4m_140504e30

// @f4 0x140504f90
// Script::AddFactionFunction   tesscriptfunctions.cpp:14052
namespace f4m_140504fa0 {
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class TESFaction;

class Actor : public TESObjectREFR {
public:
    void Actor_SetCrimeTrackingFaction(TESFaction* faction);         // sets the actor's crime faction
    void Actor_SetCommandState(bool commandable, bool unk);  // sets whether the actor accepts commands
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

void Actor_AddFaction(Actor* actor, TESFaction* faction, int32_t rank);  // adds the actor to the faction at a rank

// src: STRING "AddToFaction" (short name "Addfac", reference function), opcode 0x117e; this is the command's execute
// function, named the way the modding community names command handlers (Cmd_<command>_Execute).
// Adds the calling actor to the faction at the given rank; other references are ignored.
bool Cmd_AddToFaction_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                              TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                              ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    Actor* actor = NULL;
    TESFaction* faction = NULL;
    int32_t rank = -1;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &faction, &rank)) {
        return false;
    }
    if (refObject && refObject->cFormType == 0x41) {
        actor = static_cast<Actor*>(refObject);
    }
    if (faction && actor) {
        Actor_AddFaction(actor, faction, rank);
    }
    return true;
}
}   // namespace f4m_140504fa0

// @f4 0x140505040
// Script::RemoveFactionFunction   tesscriptfunctions.cpp:14079
namespace f4m_140505050 {
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class TESFaction;

class Actor : public TESObjectREFR {
public:
    void Actor_SetCrimeTrackingFaction(TESFaction* faction);         // sets the actor's crime faction
    void Actor_SetCommandState(bool commandable, bool unk);  // sets whether the actor accepts commands
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

void Actor_RemoveFaction(Actor* actor, TESFaction* faction);  // removes the actor from the faction

// src: STRING "RemoveFromFaction" (short name "Removefac", reference function), opcode 0x117f; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Applies to the calling reference only when it is an actor.
bool Cmd_RemoveFromFaction_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    Actor* actor = NULL;
    TESFaction* faction = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &faction)) {
        return false;
    }
    if (refObject && refObject->cFormType == 0x41) {
        actor = static_cast<Actor*>(refObject);
    }
    if (faction && actor) {
        Actor_RemoveFaction(actor, faction);
    }
    return true;
}
}   // namespace f4m_140505050

// @f4 0x1405050d0
// Script::SetGlobalTimeMultiplierFunction   tesscriptfunctions.cpp:14108
namespace f4m_1405050e0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: BSTimer (the game clock)
class BSTimer {
public:
    void BSTimer_SetGlobalTimeMultiplier(float multiplier, bool immediate);  // sets the global time multiplier
};

extern BSTimer appTimer;           // the game timer
extern float DAT_145b5b6d0;             // the seconds the last frame took
void bhkWorld_SetDeltaTime(float frameTime, int32_t arg2, bool arg3);  // passes the frame time on to Havok

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: SetGlobalTimeMultiplier)
bool Cmd_SetGlobalTimeMultiplier_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    float multiplier = 1.0f;
    float blendTime = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &multiplier,
            &blendTime))
        return false;
    appTimer.BSTimer_SetGlobalTimeMultiplier(multiplier, true);
    bhkWorld_SetDeltaTime(DAT_145b5b6d0, 0, false);
    if (Script_m_bSystemOutput)
        DAT_1458e0ae0->ConsoleLog_PrintLine("Global Time Multiplier >> '%0.2f'", multiplier);
    return true;
}
}   // namespace f4m_1405050e0

// @f4 0x1405051b0
// Script::GetHitLocationFunction   tesscriptfunctions.cpp:14140
namespace f4m_1405051c0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The GetHitLocation condition, evaluated into result.
bool Script_GetHitLocationConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetHitLocation" (help "What BGSBodyPartDefs::LIMB_ENUM was hit. -1 = none, 0 = torso, ..."), opcode
// 0x1186; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates GetHitLocation on the calling reference and, when console echo is on, prints the result.
bool Cmd_GetHitLocation_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(refObject);
    Script_GetHitLocationConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        DAT_1458e0ae0->ConsoleLog_PrintLine("GetHitLocation >> %0.2f", result);
    }
    return true;
}
}   // namespace f4m_1405051c0

// @f4 0x140505230
// Script::IsPC1stPersonFunction   tesscriptfunctions.cpp:14176
namespace f4m_140505240 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The IsPC1stPerson condition, evaluated into result.
bool Script_IsPC1stPersonConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsPC1stPerson" (short name "pc1st", help "Is the player playing in 1st person mode?"), opcode 0x1187;
// this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsPC1stPerson on the calling reference and, when console echo is on, prints the result.
bool Cmd_IsPC1stPerson_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(refObject);
    Script_IsPC1stPersonConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        DAT_1458e0ae0->ConsoleLog_PrintLine("IsPC1stPerson >> %0.2f", result);
    }
    return true;
}
}   // namespace f4m_140505240

// @f4 0x1405052b0
// Script::IsCameraUnderWaterFunction   tesscriptfunctions.cpp:14194
namespace f4m_1405052c0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The IsCameraUnderWater condition, evaluated into result.
bool Script_IsCameraUnderWaterConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsCameraUnderWater" (help "Is the camera under the water?"), opcode 0x12ef; this is the command's
// execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsCameraUnderWater on the calling reference and, when console echo is on, prints the result.
bool Cmd_IsCameraUnderWater_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                    TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                    ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(refObject);
    Script_IsCameraUnderWaterConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        DAT_1458e0ae0->ConsoleLog_PrintLine("IsCameraUnderWater >> %0.2f", result);
    }
    return true;
}
}   // namespace f4m_1405052c0

// @f4 0x140505330
// Script::SetActorsAIFunction   tesscriptfunctions.cpp:14212
namespace f4m_140505340 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class Actor;

// stand-in: TESObjectREFR (polymorphic, RTTI name used by dynamic_cast; only the form type is used here)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();

    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    void Actor_SetProcessMe(bool enable, bool a2);    // turns the actor's AI processing on or off
    const char* TESObjectREFR_GetBaseFullName();        // the display name
    bool GetAIProcessing() const { return (m_actorFlags2D0 >> 1) & 1; }

    uint8_t pad20[0x2d0 - 0x20];
    uint32_t m_actorFlags2D0;           // 2d0 (bit 1: AI processing on)
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetActorsAI)
bool Cmd_SetActorsAI_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    if (thisObj->AsActor()) {
        uint32_t enable;
        if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &enable))
            return false;
        Actor* actor = dynamic_cast<Actor*>(thisObj);
        if (actor) {
            if (enable == 0)
                actor->Actor_SetProcessMe(false, false);
            else
                actor->Actor_SetProcessMe(true, false);
            if (Script_m_bSystemOutput) {
                ConsoleLog* log = DAT_1458e0ae0;
                log->ConsoleLog_PrintLine("%s processing is  %s", actor->TESObjectREFR_GetBaseFullName(), actor->GetAIProcessing() ? "On" : "Off");
            }
        }
    }
    return true;
}
}   // namespace f4m_140505340

// @f4 0x140505450
// Script::ClearOwnershipFunction   tesscriptfunctions.cpp:14291
namespace f4m_140505460 {
class ExtraDataList;
extern bool RemoveOwnershipExtraData(ExtraDataList *data);
// src: reasoned — clears an optional reference's ownership and marks extra data
// changed.
bool ClearOptionalReferenceOwnership(void *context, void *argument,
                                     void *reference) {
  (void)context;
  (void)argument;
  if (reference) {
    ExtraDataList *data = *reinterpret_cast<ExtraDataList **>(
        static_cast<uint8_t *>(reference) + 0x100);
    RemoveOwnershipExtraData(data);
    typedef void (*AddChange)(void *, uint32_t);
    AddChange *methods = *static_cast<AddChange **>(reference);
    methods[13](reference, 0x40);
  }
  return true;
}
}   // namespace f4m_140505460

// @f4 0x140505490
// Script::PushActorAwayFunction   tesscriptfunctions.cpp:14254
namespace f4m_1405054a0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class Actor;

// stand-in: TESObjectREFR (only the form type and the position are used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
    uint8_t pad1b[0xd0 - 0x1b];
    NiPoint3 m_position;                // d0
};

// stand-in: AIProcess
class AIProcess {
public:
    void AIProcess_KnockExplosion(Actor* actor, const NiPoint3& from, float force);   // knocks the actor away from a point
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    int32_t Actor_GetProcessLevel();            // non-zero while the actor can't be knocked over

    uint8_t pad0dc[0x300 - 0xdc];
    AIProcess* m_currentProcess;        // 300
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: PushActorAway)
bool Cmd_PushActorAway_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESObjectREFR* ref = 0;
    int32_t force = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &ref, &force))
        return false;
    Actor* actor = ref ? ref->AsActor() : 0;
    if (actor) {
        AIProcess* process = actor->m_currentProcess;
        if (process && !actor->Actor_GetProcessLevel())
            process->AIProcess_KnockExplosion(actor, thisObj->m_position, (float)force);
    }
    return true;
}
}   // namespace f4m_1405054a0

// @f4 0x1405058a0
// Script::SetCellImageSpace   tesscriptfunctions.cpp:1560
namespace f4m_1405058b0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESImageSpace;

class TESObjectCELL {
public:
    void TESObjectCELL_SetDetachTime(int32_t unk1, bool unk2);    // resets the interior cell
    void TESObjectCELL_SetImageSpace(TESImageSpace* imageSpace);  // sets the cell's image space
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetCellImageSpace", opcode 0x1195; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Gives the cell the given image space.
bool Cmd_SetCellImageSpace_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESImageSpace* imageSpace = NULL;
    TESObjectCELL* cell = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &cell, &imageSpace)) {
        return false;
    }
    if (cell) {
        cell->TESObjectCELL_SetImageSpace(imageSpace);
    }
    return true;
}
}   // namespace f4m_1405058b0

// @f4 0x140505920
// Script::SetImageSpace   tesscriptfunctions.cpp:1580
namespace f4m_140505930 {
struct Localm18;

struct Localm18
{
	unsigned __int64 u0;
};

extern unsigned __int64 ImageSpaceManager_pInstance;
unsigned char Script_ParseParameters(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, void*);
void ImageSpaceManager_SetOverrideBaseData(unsigned __int64, unsigned __int64);

unsigned char Script_SetImageSpace(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, void*, unsigned __int64 auiArg7)
{
	Localm18 kLocalm18;
	kLocalm18.u0 = 0;
	unsigned char r0 = Script_ParseParameters(auiArg0, auiArg1, auiArg7, auiArg2, auiArg3, auiArg4, auiArg5, &kLocalm18);
	if (!(unsigned char)r0)
	{
	return (unsigned char)r0;
	}
	unsigned __int64 v0 = kLocalm18.u0;
	unsigned __int64 v1 = ImageSpaceManager_pInstance;
	if (v0)
	{
	ImageSpaceManager_SetOverrideBaseData(v1, v0 + 0x20);
	return 1;
	}
	ImageSpaceManager_SetOverrideBaseData(v1, v0);
	return 1;
}
}   // namespace f4m_140505930

// @f4 0x140505c60
// Script::GetIsMovingFunction   tesscriptfunctions.cpp:14567
namespace f4m_140505c70 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The IsMoving condition, evaluated into result.
bool Script_GetIsMovingConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsMoving" (help "Is the actor moving?"), opcode 0x1019; this is the command's execute function, named
// the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsMoving on the calling reference and, when console echo is on, prints the result.
bool Cmd_IsMoving_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                          TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                          uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(refObject);
    Script_GetIsMovingConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        DAT_1458e0ae0->ConsoleLog_PrintLine("IsMoving >> %0.0f", result);
    }
    return true;
}
}   // namespace f4m_140505c70

// @f4 0x140505ce0
// Script::GetIsTurningFunction   tesscriptfunctions.cpp:14585
namespace f4m_140505cf0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The IsTurning condition, evaluated into result.
bool Script_GetIsTurningConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsTurning" (help "Is the actor turning?"), opcode 0x101a; this is the command's execute function,
// named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsTurning on the calling reference and, when console echo is on, prints the result.
bool Cmd_IsTurning_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                           TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                           uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(refObject);
    Script_GetIsTurningConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        DAT_1458e0ae0->ConsoleLog_PrintLine("IsTurning >> %0.0f", result);
    }
    return true;
}
}   // namespace f4m_140505cf0

// @f4 0x140505d60
// Script::UseWeaponFunction   tesscriptfunctions.cpp:14621
namespace f4m_140505d70 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

class Actor;
class TESForm;

// The reference as an actor (form type 0x41), or NULL.
inline Actor* AsActor(TESObjectREFR* ref)
{
    return reinterpret_cast<const uint8_t*>(ref)[0x1A] == 0x41 ? reinterpret_cast<Actor*>(ref) : NULL;
}

// The actor class's virtual functions up to slot 256 (vtable offset 0x800); the earlier slots are not used here.
class ActorVirtuals256 {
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
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual void Unk140();
    virtual void Unk141();
    virtual void Unk142();
    virtual void Unk143();
    virtual void Unk144();
    virtual void Unk145();
    virtual void Unk146();
    virtual void Unk147();
    virtual void Unk148();
    virtual void Unk149();
    virtual void Unk150();
    virtual void Unk151();
    virtual void Unk152();
    virtual void Unk153();
    virtual void Unk154();
    virtual void Unk155();
    virtual void Unk156();
    virtual void Unk157();
    virtual void Unk158();
    virtual void Unk159();
    virtual void Unk160();
    virtual void Unk161();
    virtual void Unk162();
    virtual void Unk163();
    virtual void Unk164();
    virtual void Unk165();
    virtual void Unk166();
    virtual void Unk167();
    virtual void Unk168();
    virtual void Unk169();
    virtual void Unk170();
    virtual void Unk171();
    virtual void Unk172();
    virtual void Unk173();
    virtual void Unk174();
    virtual void Unk175();
    virtual void Unk176();
    virtual void Unk177();
    virtual void Unk178();
    virtual void Unk179();
    virtual void Unk180();
    virtual void Unk181();
    virtual void Unk182();
    virtual void Unk183();
    virtual void Unk184();
    virtual void Unk185();
    virtual void Unk186();
    virtual void Unk187();
    virtual void Unk188();
    virtual void Unk189();
    virtual void Unk190();
    virtual void Unk191();
    virtual void Unk192();
    virtual void Unk193();
    virtual void Unk194();
    virtual void Unk195();
    virtual void Unk196();
    virtual void Unk197();
    virtual void Unk198();
    virtual void Unk199();
    virtual void Unk200();
    virtual void Unk201();
    virtual void Unk202();
    virtual void Unk203();
    virtual void Unk204();
    virtual void Unk205();
    virtual void Unk206();
    virtual void Unk207();
    virtual void Unk208();
    virtual void Unk209();
    virtual void Unk210();
    virtual void Unk211();
    virtual void Unk212();
    virtual void Unk213();
    virtual void Unk214();
    virtual void Unk215();
    virtual void Unk216();
    virtual void Unk217();
    virtual void Unk218();
    virtual void Unk219();
    virtual void Unk220();
    virtual void Unk221();
    virtual void Unk222();
    virtual void Unk223();
    virtual void Unk224();
    virtual void Unk225();
    virtual void Unk226();
    virtual void Unk227();
    virtual void Unk228();
    virtual void Unk229();
    virtual void Unk230();
    virtual void Unk231();
    virtual void Unk232();
    virtual void Unk233();
    virtual void Unk234();
    virtual void Unk235();
    virtual void Unk236();
    virtual void Unk237();
    virtual void Unk238();
    virtual void Unk239();
    virtual void Unk240();
    virtual void Unk241();
    virtual void Unk242();
    virtual void Unk243();
    virtual void Unk244();
    virtual void Unk245();
    virtual void Unk246();
    virtual void Unk247();
    virtual void Unk248();
    virtual void Unk249();
    virtual void Unk250();
    virtual void Unk251();
    virtual void Unk252();
    virtual void Unk253();
    virtual void Unk254();
    virtual void Unk255();
    virtual void Unk256();  // called before the actor uses a weapon
};

// Makes an actor use a weapon on a target.
void Actor_InitiateUseWeaponPackage(Actor* actor, TESForm* weapon, TESObjectREFR* target, TESForm* ammo, int32_t count, void* unk,
                   bool flag1, bool flag2, bool flag3, bool flag4);

// src: STRING "UseWeapon" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Makes the calling actor use a weapon on a target with the parsed options.
bool Cmd_UseWeapon_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                           TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                           ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t flag1 = 1;
    TESForm* weapon = NULL;
    TESObjectREFR* target = NULL;
    TESForm* ammo = NULL;
    int32_t count = 0;
    int32_t flag2 = 1;
    int32_t flag3 = 0;
    int32_t flag4 = 0;
    void* unk = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &weapon,
                       &target, &ammo, &count, &flag1, &flag2, &flag3, &flag4, &unk)) {
        return false;
    }
    if (refObject) {
        Actor* actor = AsActor(refObject);
        if (actor) {
            reinterpret_cast<ActorVirtuals256*>(actor)->Unk256();
            Actor_InitiateUseWeaponPackage(actor, weapon, target, ammo, count, unk, flag1 != 0, flag2 != 0, flag3 != 0, flag4 != 0);
        }
    }
    return true;
}
}   // namespace f4m_140505d70

// @f4 0x140505eb0
// Script::IsOverEncumberedFunction   tesscriptfunctions.cpp:14603
namespace f4m_140505ec0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The IsOverEncumbered condition, evaluated into result.
bool Script_IsOverEncumberedConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsOverEncumbered" (help "Is the actor overencumbered?"), opcode 0x1301; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsOverEncumbered on the calling reference and, when console echo is on, prints the result.
bool Cmd_IsOverEncumbered_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(refObject);
    Script_IsOverEncumberedConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        DAT_1458e0ae0->ConsoleLog_PrintLine("IsOverEncumbered >> %0.0f", result);
    }
    return true;
}
}   // namespace f4m_140505ec0

// @f4 0x140506010
// Script::PlaceLocationMarkerFunction   tesscriptfunctions.cpp:15202
namespace f4m_140506020 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

class PlayerCharacter;

extern PlayerCharacter* pPlayer;  // the player

// A position in the world.
struct PlaceLocationMarkerPoint {
    float x;  // 00
    float y;  // 04
    float z;  // 08
};

// One of the ten marker kinds the command can place (16 bytes each).
struct PlaceLocationMarkerKind {
    void* unk00;  // 00
    void* unk08;  // 08
};

extern PlaceLocationMarkerKind BSTestObjects_pColorA[];  // the marker kinds, indexed by kind % 10

// Places a location marker at a position with an optional name.
void TESObjectCELL_AddLocationMarker(void* markers, const PlaceLocationMarkerPoint* position, const char* name,
                   const PlaceLocationMarkerKind* kind);

// src: STRING "PlaceLocationMarker" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Places a location marker of one of ten kinds at the given position, named by the optional text, in the player's
// marker list (+0xB8) when the player has one.
bool Cmd_PlaceLocationMarker_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                     TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                     ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char name[512] = "";
    uint32_t kind = 0;
    float x;
    float y;
    float z;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &x, &y, &z,
                       name, &kind)) {
        return false;
    }
    void* markers = *reinterpret_cast<void**>(reinterpret_cast<char*>(pPlayer) + 0xB8);
    if (markers) {
        PlaceLocationMarkerPoint position;
        position.x = x;
        position.y = y;
        position.z = z;
        if (strlen(name)) {
            TESObjectCELL_AddLocationMarker(markers, &position, name, &BSTestObjects_pColorA[kind % 10]);
        } else {
            TESObjectCELL_AddLocationMarker(markers, &position, NULL, &BSTestObjects_pColorA[kind % 10]);
        }
    }
    return true;
}
}   // namespace f4m_140506020

// @f4 0x1405064b0
// Script::SetObjectiveCompletedFunction   tesscriptfunctions.cpp:14745
namespace f4m_1405064c0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: BGSQuestObjective
class BGSQuestObjective {
public:
    // whether the objective is shown in the Pip-Boy in this state
    static bool IsDisplayedState(uint8_t state) { return state == 1 || state == 3 || state == 5; }
    static bool IsCompletedState(uint8_t state) { return state == 2 || state == 3 || state == 4 || state == 5; }

    void BGSQuestObjective_SetState(int32_t state);  // sets the objective state

    uint8_t pad00[0x1f];
    uint8_t m_state;                    // 1f
};

// stand-in: TESQuest
class TESQuest {
public:
    BGSQuestObjective* TESQuest_GetObjective(uint32_t index);   // the objective with this index
    bool IsCompleted() const { return (m_flags >> 1) & 1; }

    uint8_t pad00[0xf4];
    uint16_t m_flags;                   // f4
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetObjectiveCompleted)
bool Cmd_SetObjectiveCompleted_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESQuest* quest;
    uint32_t index;
    int32_t completed;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &quest,
            &index, &completed))
        return false;
    if (quest) {
        BGSQuestObjective* objective = quest->TESQuest_GetObjective(index);
        if (objective && !quest->IsCompleted()) {
            const uint8_t state = objective->m_state;
            if (completed) {
                if (!BGSQuestObjective::IsCompletedState(state))
                    objective->BGSQuestObjective_SetState(BGSQuestObjective::IsDisplayedState(state) ? 3 : 2);
            } else if (BGSQuestObjective::IsCompletedState(state)) {
                objective->BGSQuestObjective_SetState(BGSQuestObjective::IsDisplayedState(state) ? 1 : 0);
            }
        }
    }
    return true;
}
}   // namespace f4m_1405064c0

// @f4 0x1405065a0
// Script::SetObjectiveDisplayedFunction   tesscriptfunctions.cpp:14798
namespace f4m_1405065b0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: BGSQuestObjective (only the state is used here)
struct BGSQuestObjective {
    bool IsDisplayed() const { return m_state == 1 || m_state == 3 || m_state == 5; }
    bool IsCompleted() const { return m_state >= 2 && m_state <= 5; }
    void BGSQuestObjective_SetState(uint32_t state);    // changes the objective state

    uint8_t pad00[0x1f];
    uint8_t m_state;                    // 1f
};

// stand-in: TESQuest
class TESQuest {
public:
    BGSQuestObjective* TESQuest_GetObjective(int32_t index);   // the objective with this index, or null
    bool IsStopping() const { return (m_flagsF4 >> 1) & 1; }

    uint8_t pad00[0xf4];
    uint16_t m_flagsF4;                 // f4
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetObjectiveDisplayed)
bool Cmd_SetObjectiveDisplayed_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESQuest* quest;
    int32_t index;
    int32_t displayed;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &quest, &index,
            &displayed))
        return false;
    if (quest) {
        BGSQuestObjective* objective = quest->TESQuest_GetObjective(index);
        if (objective && !quest->IsStopping()) {
            if (displayed) {
                if (!objective->IsDisplayed())
                    objective->BGSQuestObjective_SetState(1);
            } else {
                objective->BGSQuestObjective_SetState(0);
            }
        }
    }
    return true;
}
}   // namespace f4m_1405065b0

// @f4 0x140506670
// Script::SetObjectiveFailedFunction   tesscriptfunctions.cpp:14856
namespace f4m_140506680 {
enum SCRIPT_PARAM_TYPE {
    SCRIPT_PARAM_INVALID = -1
};

struct SCRIPT_PARAMETER {
    const char* pParamName;
    SCRIPT_PARAM_TYPE eParamType;
    bool bOptional;
};

class TESObjectREFR;
class ScriptLocals;
class TESQuest;
class BGSBaseAlias;
class BGSQuestInstanceText;
class BGSLocation;
class TESGlobal;

enum QUEST_OBJECTIVE_STATE {
    QOS_DORMANT = 0,
    QOS_DISPLAYED = 1,
    QOS_COMPLETED = 2,
    QOS_COMPLETED_DISPLAYED = 3,
    QOS_FAILED = 4,
    QOS_FAILED_DISPLAYED = 5
};

class BGSQuestObjective {
public:
    void SetState(QUEST_OBJECTIVE_STATE aeNewState);
    bool IsDisplayed() const {
        return cState == QOS_DISPLAYED || cState == QOS_COMPLETED_DISPLAYED || cState == QOS_FAILED_DISPLAYED;
    }
    bool IsCompleted() const {
        return cState == QOS_COMPLETED || cState == QOS_COMPLETED_DISPLAYED;
    }
    bool IsFailed() const {
        return cState == QOS_FAILED || cState == QOS_FAILED_DISPLAYED;
    }

    BSFixedString DisplayText;
    TESQuest* pOwnerQuest;
    void* Targets;
    uint32_t uiFlags;
    uint16_t usIndex;
    uint8_t bInitialized;
    uint8_t cState;
};

class BGSStoryManagerTreeForm : public TESForm {
public:
    uint32_t uiLastVisitorID;
};

class TESFullName : public BaseFormComponent {
public:
    BSFixedString fullName;
};

struct QUEST_DATA {
    float fQuestDelayTime;
    uint16_t flags;
    int8_t cPriority;
    uint8_t cType;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

struct QuestMapBlock {
    void* pVtableOrAllocator;
    void* pEntries;
    uint32_t uiCapacity;
    uint32_t uiFreeCount;
    uint32_t uiLastFree;
    uint32_t uiSize;
    void* pSentinel;
    void* pTableTail;
};

class TESQuest : public BGSStoryManagerTreeForm {
public:
    BGSQuestObjective* GetObjective(unsigned int auiIndex);
    bool IsCompleted() const { return ((data.flags >> 1) & 1) != 0; }

    TESFullName fullName;
    BSTArray<BGSQuestInstanceText*> InstanceDataA;
    uint32_t uiCurrentInstanceID;
    BSTArray<void*> FileOffsetA;
    BSTArray<BGSBaseAlias*> pAliasesA;
    QuestMapBlock pAliasedLocMap;
    BSTArray<void*> hAliasedHandlesA;
    uint64_t AliasAccessLock;
    BGSLocation* pNonDormantLocation;
    TESGlobal* pQuestCompleteXPGlobal;
    BSFixedString cSWFFile;
    QUEST_DATA data;
};

class Script : public TESForm {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
        unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
        Script* apScript, ScriptLocals* apScriptLocals, ...);

    static bool SetObjectiveFailedFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
        TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals,
        float& afReturnValue, unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x140506680
bool Script::SetObjectiveFailedFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
    TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals,
    float& afReturnValue, unsigned int& auiOffset)
{
    TESQuest* pquest;
    unsigned int iindex;
    int ival;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pquest, &iindex, &ival)) {
        return false;
    }

    if (pquest) {
        BGSQuestObjective* pObjective = pquest->GetObjective(iindex);
        if (pObjective && !pquest->IsCompleted()) {
            if (ival) {
                if (!pObjective->IsCompleted() && !pObjective->IsFailed()) {
                    pObjective->SetState(pObjective->IsDisplayed() ? QOS_FAILED_DISPLAYED : QOS_FAILED);
                }
            } else {
                pObjective->SetState(QOS_DORMANT);
            }
        }
    }
    return true;
}
}   // namespace f4m_140506680

// @f4 0x140506740
// Script::GetObjectiveFailedFunction   tesscriptfunctions.cpp:14914
namespace f4m_140506750 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: BGSQuestObjective (only the state is used here)
struct BGSQuestObjective {
    bool IsDisplayed() const { return m_state == 1 || m_state == 3 || m_state == 5; }
    bool IsFailed() const { return m_state == 4 || m_state == 5; }

    uint8_t pad00[0x1f];
    uint8_t m_state;                    // 1f
};

// stand-in: TESQuest
class TESQuest {
public:
    BGSQuestObjective* TESQuest_GetObjective(int32_t index);   // the objective with this index, or null
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetObjectiveFailed)
bool Cmd_GetObjectiveFailed_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESQuest* quest;
    int32_t index;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &quest, &index))
        return false;
    if (quest) {
        BGSQuestObjective* objective = quest->TESQuest_GetObjective(index);
        if (objective) {
            result = objective->IsFailed() ? 1.0f : 0.0f;
            if (Script_m_bSystemOutput)
                DAT_1458e0ae0->ConsoleLog_PrintLine("GetObjectiveFailed >> %0.2f", result);
        }
    }
    return true;
}
}   // namespace f4m_140506750

// @f4 0x140506810
// Script::GetObjectiveCompletedFunction   tesscriptfunctions.cpp:14947
namespace f4m_140506820 {
struct Quest;
struct Script;
struct ScriptReference;
struct ScriptEventList;
struct ScriptParameters;
struct ScriptLog;

struct Objective
{
    const char* text;
    Quest* quest;
    void* targets;
    uint32_t index;
    uint16_t flags;
    uint8_t targetCount;
    uint8_t state;
};

extern __declspec(thread) bool Script_m_bSystemOutput;
extern ScriptLog* DAT_1458e0ae0;

bool Script_ParseParameters(const ScriptParameters*, const char*, uint32_t*, ScriptReference*, ScriptReference*, Script*, ScriptEventList*, Quest**, uint32_t*);
Objective* TESQuest_GetObjective(Quest*, uint32_t);
void ConsoleLog_PrintLine(ScriptLog*, const char*, ...);

bool Script_GetObjectiveCompletedFunction(const ScriptParameters* parameters, const char* arguments,
                  ScriptReference* reference, ScriptReference* callingReference,
                  Script* script, ScriptEventList* events, float* result, uint32_t* offset)
{
    uint32_t objectiveIndex;
    Quest* quest;
    if (!Script_ParseParameters(parameters, arguments, offset, reference, callingReference, script, events, &quest, &objectiveIndex))
        return false;

    if (quest)
    {
        Objective* objective = TESQuest_GetObjective(quest, objectiveIndex);
        if (objective)
        {
            const float completed = objective->state >= 2 && objective->state <= 3 ? 1.0f : 0.0f;
            *result = completed;
            if (Script_m_bSystemOutput)
                ConsoleLog_PrintLine(DAT_1458e0ae0, "GetObjectiveCompleted >> %0.2f", completed);
        }
    }
    return true;
}
}   // namespace f4m_140506820

// @f4 0x1405068e0
// Script::GetObjectiveDisplayedFunction   tesscriptfunctions.cpp:14980
namespace f4m_1405068f0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: BGSQuestObjective (only the state is used here)
struct BGSQuestObjective {
    bool IsDisplayed() const { return m_state == 1 || m_state == 3 || m_state == 5; }
    bool IsFailed() const { return m_state == 4 || m_state == 5; }

    uint8_t pad00[0x1f];
    uint8_t m_state;                    // 1f
};

// stand-in: TESQuest
class TESQuest {
public:
    BGSQuestObjective* TESQuest_GetObjective(int32_t index);   // the objective with this index, or null
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetObjectiveDisplayed)
bool Cmd_GetObjectiveDisplayed_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESQuest* quest;
    int32_t index;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &quest, &index))
        return false;
    if (quest) {
        BGSQuestObjective* objective = quest->TESQuest_GetObjective(index);
        if (objective) {
            result = objective->IsDisplayed() ? 1.0f : 0.0f;
            if (Script_m_bSystemOutput)
                DAT_1458e0ae0->ConsoleLog_PrintLine("GetObjectiveDisplayed >> %0.2f", result);
        }
    }
    return true;
}
}   // namespace f4m_1405068f0

// @f4 0x140506ae0
// Script::GetIsObjectTypeFunction   tesscriptfunctions.cpp:15249
namespace f4m_140506af0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetIsObjectType condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetIsObjectTypeConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetIsObjectType" (reference function), opcode 0x11b0; this is the command's execute function, named
// the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Form Type) and evaluates GetIsObjectType on the calling reference with them.
bool Cmd_GetIsObjectType_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                 TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                 ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint8_t first = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(refObject);
    return Script_GetIsObjectTypeConditionFunction(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), NULL, result);
}
}   // namespace f4m_140506af0

// @f4 0x140506c70
// Script::TriggerEnterFunction   tesscriptfunctions.cpp:15361
namespace f4m_140506c80 {
struct ScriptParameter;
struct TESObjectREFR;
struct Script;
struct ScriptEventList;
struct TESForm;

bool Script_ParseParameters(const ScriptParameter* parameters, const uint8_t* bytecode,
    uint32_t* opcodeOffset, TESObjectREFR* callingReference, TESObjectREFR* containingReference,
    Script* script, ScriptEventList* eventList, ...);

bool Script_TriggerEnterFunction(const ScriptParameter* parameters, const uint8_t* bytecode,
    TESObjectREFR* callingReference, TESObjectREFR* containingReference, Script* script,
    ScriptEventList* eventList, double* result, uint32_t* opcodeOffset)
{
    TESForm* form = 0;
    return Script_ParseParameters(parameters, bytecode, opcodeOffset, callingReference,
        containingReference, script, eventList, &form) ? true : false;
}
}   // namespace f4m_140506c80

// @f4 0x140506cd0
// Script::MarkForDeleteFunction   tesscriptfunctions.cpp:15378
namespace f4m_140506ce0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESFile;

extern MemoryManager DAT_1438cc980;     // the heap
extern int32_t DAT_1438cce00;           // the heap's init state (2 = ready)
void MemoryManager_UpdateInitState(MemoryManager* heap, int32_t* state);   // initialises the heap once

// the heap singleton, set up on first use
__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// stand-in: BSSimpleList (a singly linked list whose head node is stored inline)
template <class T>
class BSSimpleList {
public:
    struct Node {
        Node(T item) : m_item(item), m_next(0) {}
        void* operator new(size_t, void* where) { return where; }
        void operator delete(void*, void*) {}
        void operator delete(void*) {}

        T m_item;                       // 00
        Node* m_next;                   // 08
    };

    void PushFront(T item)
    {
        if (m_head.m_item) {
            Node* node = new Node(m_head.m_item);
            node->m_next = m_head.m_next;
            m_head.m_next = node;
        }
        m_head.m_item = item;
    }

    Node m_head;                        // 00
};

// stand-in: TESForm
class TESForm {
public:
    virtual void vf000(); virtual void vf008(); virtual void vf010(); virtual void vf018();
    virtual void vf020(); virtual void vf028(); virtual void vf030(); virtual void vf038();
    virtual void vf040(); virtual void vf048(); virtual void vf050(); virtual void vf058();
    virtual void vf060(); virtual void vf068(); virtual void vf070(); virtual void vf078();
    virtual void vf080(); virtual void vf088(); virtual void vf090(); virtual void vf098();
    virtual void vf0A0(); virtual void vf0A8(); virtual void vf0B0(); virtual void vf0B8();
    virtual void vf0C0(); virtual void vf0C8(); virtual void vf0D0(); virtual void vf0D8();
    virtual void vf0E0(); virtual void vf0E8(); virtual void vf0F0(); virtual void vf0F8();
    virtual void vf100(); virtual void vf108(); virtual void vf110(); virtual void vf118();
    virtual void vf120(); virtual void vf128(); virtual void vf130(); virtual void vf138();
    virtual void SetDelete(bool deleted);

    bool IsDeleted() const { return (m_formFlags >> 5) & 1; }
    TESFile* GetFile(int32_t index);    // the file that defines the form (0 = the first)

    uint8_t pad08[0x10 - 0x08];
    uint32_t m_formFlags;               // 10
};

// stand-in: TESObjectREFR
class TESObjectREFR : public TESForm {
public:
    bool TESObjectREFR_GetRefPersists();               // whether the reference is persistent
};

void SetReferenceWantsDelete(TESObjectREFR* ref, bool wantsDelete);

extern TESObjectREFR* pPlayer;    // the player
extern BSSimpleList<TESObjectREFR*> Script_ReferencesToDelete;  // references created at runtime that wait to be deleted

// src: string in the executable (console command table: MarkForDelete)
bool Cmd_MarkForDelete_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    if (thisObj && !thisObj->IsDeleted() && thisObj != pPlayer) {
        thisObj->SetDelete(true);
        if (!thisObj->GetFile(0) && !thisObj->TESObjectREFR_GetRefPersists()) {
            SetReferenceWantsDelete(thisObj, true);
            if (Script_ReferencesToDelete.m_head.m_item) {
                BSSimpleList<TESObjectREFR*>::Node* node = new (GetMemoryManager().Allocate(sizeof(BSSimpleList<TESObjectREFR*>::Node), 0, false)) BSSimpleList<TESObjectREFR*>::Node(Script_ReferencesToDelete.m_head.m_item);
                node->m_next = Script_ReferencesToDelete.m_head.m_next;
                Script_ReferencesToDelete.m_head.m_next = node;
            }
            Script_ReferencesToDelete.m_head.m_item = thisObj;
        }
    }
    return true;
}
}   // namespace f4m_140506ce0

// @f4 0x140506dc0
// Script::PipboyRadio   tesscriptfunctions.cpp:15015
namespace f4m_140506dd0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

void RadioManager_EnablePlayerRadio(bool enable, bool unk);      // turns the Pip-Boy radio on or off
void RadioManager_TunePlayerRadio(float frequency, bool unk);  // tunes the Pip-Boy radio

// src: STRING "PipboyRadio" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Turns the Pip-Boy radio on ("enable"/"on") or off ("disable"/"off"), or tunes it to the given frequency (a positive
// number, or else an unsigned station number).
bool Cmd_PipboyRadio_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                             TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                             ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char command[512];
    float unused = -1.0f;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, command, &unused)) {
        if (!_stricmp("enable", command) || !_stricmp("on", command)) {
            RadioManager_EnablePlayerRadio(true, true);
            return true;
        }
        if (!_stricmp("disable", command) || !_stricmp("off", command)) {
            RadioManager_EnablePlayerRadio(false, true);
            return true;
        }
        float frequency = static_cast<float>(atof(command));
        if (!(frequency > 0.0f)) {
            const uint32_t station = atoi(command);
            if (!station) {
                return true;
            }
            frequency = static_cast<float>(station);
        }
        RadioManager_TunePlayerRadio(frequency, false);
        return true;
    }
    return false;
}
}   // namespace f4m_140506dd0

// @f4 0x140506f00
// Script::SetNPCRadio   tesscriptfunctions.cpp:15056
namespace f4m_140506f10 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESForm;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetNPCRadio)
bool Cmd_SetNPCRadio_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESForm* radio = 0;
    uint32_t enable = 0;
    if (Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &enable, &radio)) {
        Actor* actor = thisObj ? thisObj->AsActor() : 0;
        if (actor && radio)
            return true;
    }
    return false;
}
}   // namespace f4m_140506f10

// @f4 0x140506fa0
// Script::SetBroadcastState   tesscriptfunctions.cpp:15109
namespace f4m_140506fb0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetBroadcastState", opcode 0x11d4; this is the command's execute function, named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Reads its Integer argument; this build does nothing further with it.
bool Cmd_SetBroadcastState_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t broadcastState = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &broadcastState)) {
        return false;
    }
    return true;
}
}   // namespace f4m_140506fb0

// @f4 0x140507010
// Script::StartRadioConversation   tesscriptfunctions.cpp:15146
namespace f4m_140507020 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESTopic;

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "StartRadioConversation", opcode 0x11d5; this is the command's execute function, named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Reads its optional Topic argument; this build does nothing further with it.
bool Cmd_StartRadioConversation_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                        TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                        ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESTopic* topic = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &topic)) {
        return false;
    }
    return true;
}
}   // namespace f4m_140507020

// @f4 0x140507140
// Script::GetVelocityFunction   tesscriptfunctions.cpp:795
namespace f4m_140507150 {
struct ScriptParameter;
struct Script;
struct ScriptLocals;
struct ObjectReference;

struct ConditionContext
{
    ObjectReference* subject;
    uintptr_t arguments[11];
    uint32_t argumentCount;
    bool hasResult;
};

bool Script_ParseParameters(const ScriptParameter* parameters, const uint8_t* bytecode,
                   uint32_t* offset, ObjectReference* subject, ObjectReference* container,
                   Script* script, ScriptLocals* locals, signed char* axis);
ConditionContext* ConditionCheckParams_ctor(ConditionContext* context, ObjectReference* subject);
bool Script_GetVelocityConditionFunction(ConditionContext* context, intptr_t axis, uint32_t flags, float* result);

bool Script_GetVelocityFunction(const ScriptParameter* parameters, const uint8_t* bytecode,
                   ObjectReference* subject, ObjectReference* container,
                   Script* script, ScriptLocals* locals, float* result, uint32_t* offset)
{
    signed char axis;
    if (!Script_ParseParameters(parameters, bytecode, offset, subject, container, script, locals, &axis))
        return false;

    ConditionContext context;
    ConditionCheckParams_ctor(&context, subject);
    Script_GetVelocityConditionFunction(&context, axis, 0, result);
    return true;
}
}   // namespace f4m_140507150

// @f4 0x140507450
// Script::OpenActorContainerFunction   tesscriptfunctions.cpp:15517
namespace f4m_140507460 {
struct Local18;
struct Arg2;

struct Local18
{
	unsigned int u0;
	char pad04[0x4];
};

struct Arg2
{
	char pad00[0x1a];
	unsigned char u1a;
	char pad1b[0x2b5];
	unsigned int u2d0;
};

void Script_ParseParameters(unsigned __int64, unsigned __int64, unsigned __int64, Arg2*, unsigned __int64, unsigned __int64, unsigned __int64, void*);
void ContainerMenu_OpenContainerMenu(Arg2*, unsigned int, unsigned int);

unsigned char Script_OpenActorContainerFunction(unsigned __int64 auiArg0, unsigned __int64 auiArg1, Arg2* apArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, void*, unsigned __int64 auiArg7)
{
	Local18 kLocal18;
	kLocal18.u0 = 0;
	Script_ParseParameters(auiArg0, auiArg1, auiArg7, apArg2, auiArg3, auiArg4, auiArg5, &kLocal18);
	if (apArg2)
	{
	if ((apArg2->u1a == 0x41 ? apArg2 : 0))
	{
	if (((unsigned char)(apArg2->u2d0 >> 0x1a) & 1) || kLocal18.u0)
	{
	ContainerMenu_OpenContainerMenu(apArg2, 3, 0);
	}
	}
	}
	return 1;
}
}   // namespace f4m_140507460

// @f4 0x1405075c0
// Script::GetPlayerGrabbedRefFunction   tesscriptfunctions.cpp:15596
namespace f4m_1405075d0 {
struct ScriptParameters;
struct Script;
struct ScriptLocals;
struct ConsoleLogger;

struct ReferenceCounter
{
    virtual void Dispose();
    virtual void DeleteThis();
    long countAndFlags;

    void Release()
    {
        if ((_InterlockedDecrement(&countAndFlags) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct ObjectReference
{
    void* operations;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadFlags;
    uint8_t formType;
    uint8_t formState;
    uint32_t changeFlags;
    ReferenceCounter lifetime;
};

struct ReferenceHandle
{
    uint32_t value;
};

struct PlayerCharacter
{
    ReferenceHandle GrabbedReference() const
    {
        return *reinterpret_cast<const ReferenceHandle*>(reinterpret_cast<const uint8_t*>(this) + 0xb5c);
    }
};

extern PlayerCharacter* pPlayer;
extern ConsoleLogger* DAT_1458e0ae0;
extern __declspec(thread) bool Script_m_bSystemOutput;

bool BSPointerHandleManagerInterface_GetSmartPointer_2(const ReferenceHandle* handle, ObjectReference** reference);
void Script_PutNumericIDInFloat(const uint32_t* formId, uint32_t* result);
void ConsoleLog_PrintLine(ConsoleLogger* logger, const char* format, ...);

bool Script_GetPlayerGrabbedRefFunction(const ScriptParameters* parameters, const uint8_t* bytecode, ObjectReference* subject,
    ObjectReference* container, Script* script, ScriptLocals* locals, uint32_t* result)
{
    *result = 0;
    uint32_t formId = 0;
    ReferenceHandle handle = pPlayer->GrabbedReference();
    ObjectReference* grabbed = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_2(&handle, &grabbed);
    ObjectReference* reference = grabbed;
    if (reference)
    {
        formId = reference->formId;
        Script_PutNumericIDInFloat(&formId, result);
    }
    if (Script_m_bSystemOutput)
        ConsoleLog_PrintLine(DAT_1458e0ae0, "GetPlayerGrabbedRef >> (%08x)", formId);
    if (reference)
        reference->lifetime.Release();
    return true;
}
}   // namespace f4m_1405075d0

// @f4 0x140507a50
// Script::SetRumbleFunction   tesscriptfunctions.cpp:16256
namespace f4m_140507a60 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

void Rumble_AddDiscreteRumble(uint32_t motor, float strength, float seconds);  // runs one controller rumble motor

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetRumble" (help "Creates rumble in the controller (left motor) (right motor) (duration)"), opcode
// 0x11f9; this is the command's execute function, named the way the modding community names command handlers
// (Cmd_<command>_Execute).
// Runs the left (0) and right (1) rumble motors at the given strengths for the given time.
bool Cmd_SetRumble_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                           TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                           uint32_t& offset)
{
    float left = 0.0f;
    float right = 0.0f;
    float seconds = 0.0f;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &left, &right, &seconds)) {
        return false;
    }
    Rumble_AddDiscreteRumble(0, left, seconds);
    Rumble_AddDiscreteRumble(1, right, seconds);
    return true;
}
}   // namespace f4m_140507a60

// @f4 0x140507cd0
// Script::GetIsAlignmentFunction   tesscriptfunctions.cpp:15821
namespace f4m_140507ce0 {
extern "C" bool Script_ParseParameters(void*, void*, void*, void*, void*, void*, void*, int*);
extern "C" void ConditionCheckParams_ctor(void*, void*);
extern "C" bool Script_GetIsAlignmentConditionFunction(void*, int64_t, int, void*);

// src: reasoned name
bool Script_GetIsAlignmentFunction(void* a, void* b, void* c, void* d,
                   void* e, void* f, void* g, void* h)
{
    int32_t count = 1;
    if (!Script_ParseParameters(a, b, h, c, d, e, f, &count))
        return false;

    char obj[0x68];
    ConditionCheckParams_ctor(obj, c);
    return Script_GetIsAlignmentConditionFunction(obj, count, 0, g);
}
}   // namespace f4m_140507ce0

// @f4 0x140507d60
// Script::ResetQuestFunction   tesscriptfunctions.cpp:15845
namespace f4m_140507d70 {
struct CheckedObject
{
	void TESQuest_ResetQuest();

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
	uint64_t unkC8;
	uint64_t unkD0;
	uint64_t unkD8;
	uint64_t unkE0;
	uint64_t unkE8;
	uint32_t unkF0;
	uint16_t flags;
};

struct StateManager
{
	void BGSStoryTeller_BeginStartUpQuest(CheckedObject* a_object);
	void BGSStoryTeller_BeginShutDownQuest(CheckedObject* a_object);
};

extern StateManager* DAT_1458d0778;

bool Script_ParseParameters(void* a_paramInfo, void* a_scriptData, void* a_opcodeOffset, void* a_thisObj,
                   void* a_containingObj, void* a_scriptObj, void* a_locals, CheckedObject** a_object);

// Parses an object parameter, refreshes it, and notifies the state manager when its current and wanted flags differ.
// src: reasoned
bool ExecuteSyncObjectStateCommand(void* a_paramInfo, void* a_scriptData, void* a_thisObj, void* a_containingObj,
                                   void* a_scriptObj, void* a_locals, void* a_result, void* a_opcodeOffset)
{
	CheckedObject* object = 0;
	if (!Script_ParseParameters(a_paramInfo, a_scriptData, a_opcodeOffset, a_thisObj, a_containingObj, a_scriptObj, a_locals,
	                   &object))
		return false;
	if (object) {
		object->TESQuest_ResetQuest();
		bool wanted = (object->flags & 0x10) != 0;
		bool current = (object->flags & 1) != 0;
		if (current != wanted) {
			if (wanted)
				DAT_1458d0778->BGSStoryTeller_BeginStartUpQuest(object);
			else
				DAT_1458d0778->BGSStoryTeller_BeginShutDownQuest(object);
		}
	}
	return true;
}
}   // namespace f4m_140507d70

// @f4 0x140507e10
// Script::SetQuestDelayFunction   tesscriptfunctions.cpp:15880
namespace f4m_140507e20 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: TESQuest (virtuals up to AddChange)
class TESQuest {
public:
    virtual ~TESQuest();
    virtual void vf008(); virtual void vf010(); virtual void vf018(); virtual void vf020();
    virtual void vf028(); virtual void vf030(); virtual void vf038(); virtual void vf040();
    virtual void vf048(); virtual void vf050(); virtual void vf058(); virtual void vf060();
    virtual void AddChange(uint32_t changeFlags);   // 68

    uint8_t pad08[0xf0 - 0x08];
    float m_questDelay;                 // f0
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetQuestDelay)
bool Cmd_SetQuestDelay_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESQuest* quest = 0;
    float delay = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &quest, &delay))
        return false;
    if (quest) {
        quest->m_questDelay = delay;
        quest->AddChange(4);
    }
    return true;
}
}   // namespace f4m_140507e20

// @f4 0x140507f50
// Script::MatchFaceGeometryFunction   tesscriptfunctions.cpp:15750
namespace f4m_140507f60 {
struct Localm18;

struct Localm18
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};

extern unsigned __int64 TaskQueueInterface_pInstance;
unsigned char Script_ParseParameters(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, void*, void*);
void TaskQueueInterface_QueueScriptFunctionCall(unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned int);

unsigned char Script_MatchFaceGeometryFunction(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, void*, unsigned __int64 auiArg7)
{
	Localm18 kLocalm18;
	kLocalm18.u8 = 0;
	kLocalm18.u0 = 0;
	unsigned char r0 = Script_ParseParameters(auiArg0, auiArg1, auiArg7, auiArg2, auiArg3, auiArg4, auiArg5, &kLocalm18.u8, &kLocalm18);
	if (!(unsigned char)r0)
	{
	return (unsigned char)r0;
	}
	TaskQueueInterface_QueueScriptFunctionCall(TaskQueueInterface_pInstance, 0x11de, auiArg2, kLocalm18.u8, kLocalm18.u0);
	return 1;
}
}   // namespace f4m_140507f60

// @f4 0x140508090
// Script::FireWeaponFunction   tesscriptfunctions.cpp:16008
namespace f4m_1405080a0 {
class ScriptLocals;
struct SCRIPT_PARAMETER;

// src: PC_PDB_2019 (TBO_InstanceData: reference counted, the count after the virtual table)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData() throw();

    unsigned int uiRefCount;     // 0x08
};

inline void DeletePointer(TBO_InstanceData* apData) { delete apData; }

// src: PC_PDB_2019 (BSTSmartPointer with the intrusive reference count)
template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && !_InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)))
            DeletePointer(pOld);
    }
    T* operator->() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 (TESForm: its form type at 0x1a)
class TESForm
{
public:
    char cFormData[0x1a];
    unsigned char cFormType;   // 0x1a
};

enum
{
    FORM_TYPE_WEAP = 0x2b,
    FORM_TYPE_AMMO = 0x2c,
    FORM_TYPE_ACHR = 0x41,
};

// src: PC_PDB_2019 (BGSObjectInstance: an object and its instance data)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData) throw();

    TESForm* pObject;                                    // 0x00
    BSTSmartPointer<TBO_InstanceData> spInstanceData;    // 0x08
};

class TESObjectWEAP;
class TESAmmo;

// src: PC_PDB_2019 (BGSObjectInstanceT<T>)
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(reinterpret_cast<TESForm*>(apObject), apInstanceData) {}
};

// src: PC_PDB_2019 (BGSEquipIndex)
class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

// src: PC_PDB_2019 (TESObjectREFR: its form type at 0x1a)
class TESObjectREFR : public TESForm
{
};

// src: PC_PDB_2019 (Actor::GetWeaponEquipIndex)
class Actor : public TESObjectREFR
{
public:
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) const throw();
};

// src: PC_PDB_2019 (TaskQueueInterface::QueueWeaponFire)
class TaskQueueInterface
{
public:
    void QueueWeaponFire(TESObjectWEAP* apWeapon, TESObjectREFR* apShooter, BGSEquipIndex aEquipIndex, TESAmmo* apAmmo) throw();
};

// src: PC_PDB_2019 (Script)
class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset,
                                TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                ScriptLocals* apScriptLocals, ...) throw();
    static bool FireWeaponFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
                                   TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals,
                                   float& afReturnValue, unsigned int& auiOffset);
};

extern TaskQueueInterface* TaskQueueInterface_pInstance;   // the task queue
extern BGSEquipIndex BGSEquipIndex_DEFAULT;         // the default equip index

// The FireWeapon script command: the reference fires the weapon (with the ammo, if given).
// src: PC_PDB_2019 0x1405080a0
bool Script::FireWeaponFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
                                TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals,
                                float& afReturnValue, unsigned int& auiOffset)
{
    TESForm* pWeapon = 0;
    TESForm* pAmmo = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pWeapon, &pAmmo))
        return false;
    if (apRefObject && pWeapon && pWeapon->cFormType == FORM_TYPE_WEAP && (!pAmmo || pAmmo->cFormType == FORM_TYPE_AMMO))
    {
        TESObjectWEAP* pWeaponForm = reinterpret_cast<TESObjectWEAP*>(pWeapon);
        TESAmmo* pAmmoForm = reinterpret_cast<TESAmmo*>(pAmmo);
        Actor* pActor = apRefObject->cFormType == FORM_TYPE_ACHR ? static_cast<Actor*>(apRefObject) : 0;
        TaskQueueInterface_pInstance->QueueWeaponFire(pWeaponForm, apRefObject,
                                       pActor ? pActor->GetWeaponEquipIndex(BGSObjectInstanceT<TESObjectWEAP>(pWeaponForm, 0)) : BGSEquipIndex_DEFAULT,
                                       pAmmoForm);
    }
    return true;
}
}   // namespace f4m_1405080a0

// @f4 0x140508210
// Script::MatchRaceFunction   tesscriptfunctions.cpp:16045
namespace f4m_140508220 {
// A link record reached through an actor's 0xe0 pointer.
struct LinkTarget {
    uint64_t unk000; // 0x0
    uint64_t unk008; // 0x8
    uint64_t unk010; // 0x10
    uint64_t unk018; // 0x18
    uint64_t unk020; // 0x20
    uint64_t unk028; // 0x28
    uint64_t unk030; // 0x30
    uint64_t unk038; // 0x38
    uint64_t unk040; // 0x40
    uint64_t unk048; // 0x48
    uint64_t unk050; // 0x50
    uint64_t unk058; // 0x58
    uint64_t unk060; // 0x60
    uint64_t unk068; // 0x68
    uint64_t unk070; // 0x70
    uint64_t unk078; // 0x78
    uint64_t unk080; // 0x80
    uint64_t unk088; // 0x88
    uint64_t unk090; // 0x90
    uint64_t unk098; // 0x98
    uint64_t unk0A0; // 0xA0
    uint64_t unk0A8; // 0xA8
    uint64_t unk0B0; // 0xB0
    uint64_t unk0B8; // 0xB8
    uint64_t unk0C0; // 0xC0
    uint64_t unk0C8; // 0xC8
    uint64_t unk0D0; // 0xD0
    uint64_t unk0D8; // 0xD8
    uint64_t unk0E0; // 0xE0
    uint64_t unk0E8; // 0xE8
    uint64_t unk0F0; // 0xF0
    uint64_t unk0F8; // 0xF8
    uint64_t unk100; // 0x100
    uint64_t unk108; // 0x108
    uint64_t unk110; // 0x110
    uint64_t unk118; // 0x118
    uint64_t unk120; // 0x120
    uint64_t unk128; // 0x128
    uint64_t unk130; // 0x130
    uint64_t unk138; // 0x138
    uint64_t unk140; // 0x140
    uint64_t unk148; // 0x148
    uint64_t unk150; // 0x150
    uint64_t unk158; // 0x158
    uint64_t unk160; // 0x160
    uint64_t unk168; // 0x168
    uint64_t unk170; // 0x170
    uint64_t unk178; // 0x178
    uint64_t unk180; // 0x180
    uint64_t unk188; // 0x188
    uint64_t unk190; // 0x190
    uint64_t unk198; // 0x198
    uint64_t unk1A0; // 0x1A0
    uint64_t unk1A8; // 0x1A8
    uint64_t unk1B0; // 0x1B0
    void* location;
};

// The object whose 0x1a byte and 0xe0 link the script inspects.
struct ActorRecord {
    uint64_t unk000; // 0x0
    uint64_t unk008; // 0x8
    uint64_t unk010; // 0x10
    uint16_t unk018; // 0x18
    uint8_t  marker;  // 0x1a, 'A' marks the expected actor kind
    uint8_t  unk01B; // 0x1b
    uint32_t unk01C; // 0x1c
    uint64_t unk020; // 0x20
    uint64_t unk028; // 0x28
    uint64_t unk030; // 0x30
    uint64_t unk038; // 0x38
    uint64_t unk040; // 0x40
    uint64_t unk048; // 0x48
    uint64_t unk050; // 0x50
    uint64_t unk058; // 0x58
    uint64_t unk060; // 0x60
    uint64_t unk068; // 0x68
    uint64_t unk070; // 0x70
    uint64_t unk078; // 0x78
    uint64_t unk080; // 0x80
    uint64_t unk088; // 0x88
    uint64_t unk090; // 0x90
    uint64_t unk098; // 0x98
    uint64_t unk0A0; // 0xA0
    uint64_t unk0A8; // 0xA8
    uint64_t unk0B0; // 0xB0
    uint64_t unk0B8; // 0xB8
    uint64_t unk0C0; // 0xC0
    uint64_t unk0C8; // 0xC8
    uint64_t unk0D0; // 0xD0
    uint64_t unk0D8; // 0xD8
    LinkTarget* link; // 0xe0
};

bool Script_ParseParameters(void* context, void* script, void* extra, ActorRecord* actor,
                   void* arg4, void* arg5, void* arg6, ActorRecord** result);
void Actor_SwitchRace(ActorRecord* actor, void* target, bool clear, bool notify);
void Actor_Reset3D(ActorRecord* actor, bool a, bool b, bool c, int d);

// Script_MatchRaceFunction: relocate an actor to another link target when a script asks for it.
bool Script_MatchRaceFunction(void* context, void* script, ActorRecord* actor, void* arg4,
                   void* arg5, void* arg6, int arg7, void* arg8)
{
    ActorRecord* target = nullptr;
    if (!Script_ParseParameters(context, script, arg8, actor, arg4, arg5, arg6, &target))
        return false;
    if (!target || !actor)
        return true;
    ActorRecord* checked = (actor->marker == 0x41) ? actor : nullptr;
    if (!checked)
        return true;
    void* oldTarget = target->link->location;
    if (oldTarget == actor->link->location)
        return true;
    Actor_SwitchRace(target, oldTarget, false, true);
    target = actor;
    Actor_Reset3D(actor, false, false, true, 0);
    return true;
}
}   // namespace f4m_140508220

// @f4 0x1405083c0
// Script::SetZoneRespawnsFunction   tesscriptfunctions.cpp:16179
namespace f4m_1405083d0 {
// The parser this wrapper forwards to.
extern "C" bool Script_ParseParameters(void* table, void* text, uint32_t* cursor,
                              void* arg4, void* arg5, void* arg6, void* arg7,
                              void** outObject, int* outFlag);

namespace {

struct TargetObject {
    char pad[0x32];
    uint8_t flags;
};

struct TargetVTable {
    char pad[0x68];
    void (*method)(void*, int);
};

} // namespace

bool Script_SetZoneRespawnsFunction(void* p0, void* p1, void* p2, void* p3, void* p4,
                   void* p5, void* p6, uint32_t* p7)
{
    void* outObject = nullptr;
    int outFlag = 0;

    bool ok = Script_ParseParameters(p0, p1, p7, p2, p3, p4, p5, &outObject, &outFlag);
    if (!ok)
        return false;

    if (outObject != nullptr) {
        TargetObject* obj = static_cast<TargetObject*>(outObject);
        if (outFlag == 0)
            obj->flags |= 1;
        else
            obj->flags &= 0xfe;

        TargetVTable* vtable = *reinterpret_cast<TargetVTable**>(outObject);
        vtable->method(outObject, 2);
    }
    return true;
}
}   // namespace f4m_1405083d0

// @f4 0x140508450
// Script::SetVATSTargetFunction   tesscriptfunctions.cpp:16143
namespace f4m_140508460 {
// Data block whose byte at 0x05 carries the active bit.
struct StateData
{
    uint8_t header[5];
    uint8_t flags;  // 0x05
};

// Entry looked up by key; its state data sits at 0x08.
struct StateEntry
{
    void* key;
    StateData* data;  // 0x08
};

// The object being updated: a flag byte at 0x13 and the lookup key at 0xe0.
struct TrackedObject
{
    uint8_t header[0x13];
    uint8_t flags13;  // 0x13
    uint8_t pad14[0xcc];
    void* stateKey;   // 0xe0
};

bool Script_ParseParameters(void* context, void* source, void* extra, TrackedObject* object, void* arg4, void* arg5, void* arg6, int* result);
StateEntry* BGSDestructibleObjectForm_GetDestructionForm(void* key);
void TESForm_SetVATSTargetOverride(TrackedObject* object, bool changed);

// Runs the update; when it succeeds and the object tracks its state, reports whether the active state
// differs from the update's result.
bool Script_SetVATSTargetFunction(void* context, void* source, TrackedObject* object, void* arg4, void* arg5, void* arg6, void* unused,
                   void* extra)
{
    int result = 0;
    if (!Script_ParseParameters(context, source, extra, object, arg4, arg5, arg6, &result))
        return false;
    if (object->flags13 & 1)
    {
        bool wanted = result != 0;
        bool active = false;
        StateEntry* entry = BGSDestructibleObjectForm_GetDestructionForm(object->stateKey);
        if (entry)
        {
            StateData* data = entry->data;
            active = data && (data->flags & 1) > 0;
        }
        if (active == wanted)
            TESForm_SetVATSTargetOverride(object, false);
        else
            TESForm_SetVATSTargetOverride(object, true);
    }
    return true;
}
}   // namespace f4m_140508460

// @f4 0x140508710
// Script::CreateDetectionEventFunction   tesscriptfunctions.cpp:16224
namespace f4m_140508720 {
struct SCRIPT_PARAMETER;  // src: PDB 1.10.155
struct Script;  // src: PDB 1.10.155
struct ScriptLocals;  // src: PDB 1.10.155
struct AIProcess;  // src: PDB 1.10.155

struct TESObjectREFR  // src: PDB 1.10.155
{
    unsigned char pad[0x1a];
    unsigned char cFormType;  // src: PDB 1.10.155
};

struct Actor : TESObjectREFR  // src: PDB 1.10.155
{
    unsigned char pad2[0x300 - 0x1b];
    AIProcess *pCurrentProcess;  // src: PDB 1.10.155
};

bool __fastcall Script_ParseParameters(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
    unsigned int *auiOffset, TESObjectREFR *apRefObject, TESObjectREFR *apContainer,
    Script *apScript, ScriptLocals *apScriptLocals, TESObjectREFR **apFoundRef, int *barc);
NiPoint3 *__fastcall TESObjectREFR_GetObjectCenter(TESObjectREFR *apRefObject, NiPoint3 *apCenter);
void __fastcall AIProcess_SetActorsDetectionEvent(AIProcess *apProcess, Actor *apActor, NiPoint3 *apCenter,
    int aiSoundLevel, TESObjectREFR *apRefObject);

// Script::CreateDetectionEventFunction  // src: PDB 1.10.155
bool __fastcall Script_CreateDetectionEventFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
    TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
    ScriptLocals *apScriptLocals, float *afReturnValue, unsigned int *auiOffset)
{
    if (apRefObject != nullptr)
    {
        Actor *actor;
        TESObjectREFR *pref;
        int isound;

        actor = nullptr;
        pref = nullptr;
        isound = 0;

        if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer,
                           apScript, apScriptLocals, &pref, &isound))
            return false;

        if (pref != nullptr)
        {
            actor = (pref->cFormType == 65) ? reinterpret_cast<Actor *>(pref) : nullptr;
            if (actor != nullptr)
            {
                AIProcess *process = actor->pCurrentProcess;
                if (process != nullptr)
                {
                    NiPoint3 center;
                    NiPoint3 *objectCenter = TESObjectREFR_GetObjectCenter(apRefObject, &center);
                    AIProcess_SetActorsDetectionEvent(process, actor, objectCenter, isound, apRefObject);
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_140508720

// @f4 0x140508840
// Script::StartSandmanFunction   tesscriptfunctions.cpp:11548
namespace f4m_140508850 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class Actor;


// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "StartMisterSandMan", opcode 0x107c; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Reads its actor argument; this build does nothing further with it.
bool Cmd_StartMisterSandMan_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                    TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                    ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    Actor* actor = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &actor)) {
        return false;
    }
    return true;
}
}   // namespace f4m_140508850

// @f4 0x1405088a0
// Script::StartCannibalFunction   tesscriptfunctions.cpp:11575
namespace f4m_1405088b0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    virtual void vf000();
    virtual void vf008();
    virtual void vf010();
    virtual void vf018();
    virtual void vf020();
    virtual void vf028();
    virtual void vf030();
    virtual void vf038();
    virtual void vf040();
    virtual void vf048();
    virtual void vf050();
    virtual void vf058();
    virtual void vf060();
    virtual void vf068();
    virtual void vf070();
    virtual void vf078();
    virtual void vf080();
    virtual void vf088();
    virtual void vf090();
    virtual void vf098();
    virtual void vf0a0();
    virtual void vf0a8();
    virtual void vf0b0();
    virtual void vf0b8();
    virtual void vf0c0();
    virtual void vf0c8();
    virtual void vf0d0();
    virtual void vf0d8();
    virtual void vf0e0();
    virtual void vf0e8();
    virtual void vf0f0();
    virtual void vf0f8();
    virtual void vf100();
    virtual void vf108();
    virtual void vf110();
    virtual void vf118();
    virtual void vf120();
    virtual void vf128();
    virtual void vf130();
    virtual void vf138();
    virtual void vf140();
    virtual void vf148();
    virtual void vf150();
    virtual void vf158();
    virtual void vf160();
    virtual void vf168();
    virtual void vf170();
    virtual void vf178();
    virtual void vf180();
    virtual void vf188();
    virtual void vf190();
    virtual void vf198();
    virtual void vf1a0();
    virtual void vf1a8();
    virtual void vf1b0();
    virtual void vf1b8();
    virtual void vf1c0();
    virtual void vf1c8();
    virtual void vf1d0();
    virtual void vf1d8();
    virtual void vf1e0();
    virtual void vf1e8();
    virtual void vf1f0();
    virtual void vf1f8();
    virtual void vf200();
    virtual void vf208();
    virtual void vf210();
    virtual void vf218();
    virtual void vf220();
    virtual void vf228();
    virtual void vf230();
    virtual void vf238();
    virtual void vf240();
    virtual void vf248();
    virtual void vf250();
    virtual void vf258();
    virtual void vf260();
    virtual void vf268();
    virtual void vf270();
    virtual void vf278();
    virtual void vf280();
    virtual void vf288();
    virtual void vf290();
    virtual void vf298();
    virtual void vf2a0();
    virtual void vf2a8();
    virtual void vf2b0();
    virtual void vf2b8();
    virtual void vf2c0();
    virtual void vf2c8();
    virtual void vf2d0();
    virtual void vf2d8();
    virtual void vf2e0();
    virtual void vf2e8();
    virtual void vf2f0();
    virtual void vf2f8();
    virtual void vf300();
    virtual void vf308();
    virtual void vf310();
    virtual void vf318();
    virtual void vf320();
    virtual void vf328();
    virtual void vf330();
    virtual void vf338();
    virtual void vf340();
    virtual void vf348();
    virtual void vf350();
    virtual void vf358();
    virtual void vf360();
    virtual void vf368();
    virtual void vf370();
    virtual void vf378();
    virtual void vf380();
    virtual void vf388();
    virtual void vf390();
    virtual void vf398();
    virtual void vf3a0();
    virtual void vf3a8();
    virtual void vf3b0();
    virtual void vf3b8();
    virtual void vf3c0();
    virtual void vf3c8();
    virtual void vf3d0();
    virtual void vf3d8();
    virtual void vf3e0();
    virtual void vf3e8();
    virtual void vf3f0();
    virtual void vf3f8();
    virtual void vf400();
    virtual void vf408();
    virtual void vf410();
    virtual void vf418();
    virtual void vf420();
    virtual void vf428();
    virtual void vf430();
    virtual void vf438();
    virtual void vf440();
    virtual void vf448();
    virtual void vf450();
    virtual void vf458();
    virtual void vf460();
    virtual void vf468();
    virtual void vf470();
    virtual void vf478();
    virtual void vf480();
    virtual void vf488();
    virtual void vf490();
    virtual void vf498();
    virtual void vf4a0();
    virtual void vf4a8();
    virtual void vf4b0();
    virtual void vf4b8();
    virtual void vf4c0();
    virtual void vf4c8();
    virtual void vf4d0();
    virtual void vf4d8();
    virtual void vf4e0();
    virtual void vf4e8();
    virtual void vf4f0();
    virtual void vf4f8();
    virtual void vf500();
    virtual void vf508();
    virtual void vf510();
    virtual void vf518();
    virtual void vf520();
    virtual void vf528();
    virtual void vf530();
    virtual void vf538();
    virtual void vf540();
    virtual void vf548();
    virtual void vf550();
    virtual void vf558();
    virtual void vf560();
    virtual void vf568();
    virtual void vf570();
    virtual void vf578();
    virtual void vf580();
    virtual void vf588();
    virtual void vf590();
    virtual void vf598();
    virtual void vf5a0();
    virtual void vf5a8();
    virtual void vf5b0();
    virtual void vf5b8();
    virtual void vf5c0();
    virtual void vf5c8();
    virtual void vf5d0();
    virtual void vf5d8();
    virtual void vf5e0();
    virtual void vf5e8();
    virtual void vf5f0();
    virtual void vf5f8();
    virtual void vf600();
    virtual void vf608();
    virtual void vf610();
    virtual void vf618();
    virtual void vf620();
    virtual void vf628();
    virtual void vf630();
    virtual void vf638();
    virtual void vf640();
    virtual void vf648();
    virtual void vf650();
    virtual void vf658();
    virtual void vf660();
    virtual void vf668();
    virtual void vf670();
    virtual void vf678();
    virtual void vf680();
    virtual void vf688();
    virtual void vf690();
    virtual void vf698();
    virtual void vf6a0();
    virtual void vf6a8();
    virtual void vf6b0();
    virtual void vf6b8();
    virtual void vf6c0();
    virtual void vf6c8();
    virtual void vf6d0();
    virtual void vf6d8();
    virtual void vf6e0();
    virtual void vf6e8();
    virtual void vf6f0();
    virtual void vf6f8();
    virtual void vf700();
    virtual void vf708();
    virtual void vf710();
    virtual void vf718();
    virtual void vf720(Actor* cannibal);    // 720 starts a cannibal action on the reference

    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: StartCannibal)
bool Cmd_StartCannibal_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESObjectREFR* target = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &target))
        return false;
    if (thisObj) {
        Actor* actor = thisObj->AsActor();
        if (actor && target) {
            if (target->AsActor())
                target->vf720(actor);
        }
    }
    return true;
}
}   // namespace f4m_1405088b0

// @f4 0x140508a10
// Script::GetLastHitCriticalFunction   tesscriptfunctions.cpp:14158
namespace f4m_140508a20 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The GetLastHitCritical condition, evaluated into result.
bool Script_GetLastHitCriticalConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetLastHitCritical", opcode 0x11fc; this is the command's execute function, named the way the modding
// community
// names command handlers (Cmd_<command>_Execute).
// Evaluates GetLastHitCritical on the calling reference and, when console echo is on, prints the result.
bool Cmd_GetLastHitCritical_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                    TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                    ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(refObject);
    Script_GetLastHitCriticalConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        DAT_1458e0ae0->ConsoleLog_PrintLine("GetLastHitCritical >> %0.2f", result);
    }
    return true;
}
}   // namespace f4m_140508a20

// @f4 0x140509a10
// Script::IsInCritStageFunction   tesscriptfunctions.cpp:16862
namespace f4m_140509a20 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The IsInCriticalStage condition, evaluated into result with the parsed arguments as its parameters.
bool Script_IsInCritStageConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsInCriticalStage" (reference function), opcode 0x1210; this is the command's execute function, named
// the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (CriticalStage) and evaluates IsInCriticalStage on the calling reference with them.
bool Cmd_IsInCriticalStage_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t first = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(refObject);
    return Script_IsInCritStageConditionFunction(params, reinterpret_cast<void*>(static_cast<intptr_t>(first)), NULL, result);
}
}   // namespace f4m_140509a20

// @f4 0x140509aa0
// Script::RemoveFromAllFactionsFunction   tesscriptfunctions.cpp:7344
namespace f4m_140509ab0 {
class TESFaction;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
struct FACTION_RANK;
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};
typedef BSTArray<FACTION_RANK, BSTArrayHeapAllocator> FactionRanks;

void BSTArrayBase_ctor(BSTArrayBase *) throw();
void BSTArrayBase_dtor(BSTArrayBase *) throw();
template <class T, unsigned N> class BSTSmallArrayHeapAllocator {
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    T storage[N];
    T *heap;
  };

public:
  BSTSmallArrayHeapAllocator() {
    capacity = 0;
    local = 1;
  }
  T *data() { return local ? storage : heap; }
  void BSTSmallArrayHeapAllocatorCore_Deallocate() throw();
};
template <class T, unsigned N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>,
                      public BSTArrayBase {
public:
  BSTSmallArray() { BSTArrayBase_ctor(this); }
  ~BSTSmallArray() {
    if (this->data()) {
      this->BSTSmallArrayHeapAllocatorCore_Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  class iterator {
    T *item;

  public:
    iterator(T *p) : item(p) {}
    bool operator!=(const iterator &other) const { return item != other.item; }
    iterator &operator++() {
      ++item;
      return *this;
    }
    T &operator*() const { return *item; }
  };
  iterator begin() { return size == 0 ? 0 : this->data(); }
  iterator end() { return size == 0 ? 0 : this->data() + size; }
};
typedef BSTSmallArray<TESFaction *, 128> FactionArray;
void FactionUtil_CopyFactionArray(FactionArray &, const FactionRanks &) throw();

class TESActorBaseData {
public:
  bool GetUsesLeveledTemplate(unsigned int aCheckFlags) const throw();
  void SetFactionRank(TESFaction *apFaction, char acRank) throw();
  bool GetUnique() const { return ((uiFlags >> 5) & 1) != 0; }

  void *vtable;
  unsigned int uiFlags;
  char pad[0x44];
  FactionRanks FactionsA;
};
class TESActorBase {
public:
  char formData[0x68];
  TESActorBaseData actorData;
};
class TESNPC : public TESActorBase {};

class ExtraDataList {
public:
  void AddFactionChangesExtra() throw();
};
class ExtraFactionChanges : public BSExtraData {
public:
  void ExpelFromAllFactions(TESActorBase *apActorBase) throw();
};
BSExtraData *GetFactionChangesExtraData(const ExtraDataList *) throw();

class TESForm {
public:
  virtual ~TESForm();
  virtual void V1();
  virtual void V2();
  virtual void V3();
  virtual void V4();
  virtual void V5();
  virtual void V6();
  virtual void V7();
  virtual void V8();
  virtual void V9();
  virtual void V10();
  virtual void V11();
  virtual void V12();
  virtual void AddChange(unsigned int auiChangeFlags);
  char pad[0x12];
  unsigned char formType;
};
class TESObjectREFR : public TESForm {
public:
  char pad2[0x100 - 0x20];
  ExtraDataList *pExtraList;
};
class Actor : public TESObjectREFR {
public:
  TESNPC *GetNPC() const throw();
  TESActorBase *GetActorBase() const throw();
  void UpdateCachedFactionData() throw();
};

class Script {
public:
  static bool RemoveFromAllFactionsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                            TESObjectREFR *apRefObject, TESObjectREFR *apContainer,
                                            Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset);
};

// src: PC_PDB_2019 0x140509ab0
bool Script::RemoveFromAllFactionsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                           TESObjectREFR *apRefObject, TESObjectREFR *apContainer,
                                           Script *apScript, ScriptLocals *apScriptLocals,
                                           float &afReturnValue, unsigned int &auiOffset) {
  if (apRefObject) {
    Actor *pActor = apRefObject->formType == 0x41 ? static_cast<Actor *>(apRefObject) : 0;
    if (pActor) {
      pActor->AddChange(0x80000000);
      TESNPC *pNPC = pActor->GetNPC();
      if (pNPC && pNPC->actorData.GetUnique() && !pNPC->actorData.GetUsesLeveledTemplate(0xffffffff)) {
        TESActorBase *pBase = pActor->GetActorBase();
        FactionArray myfactionsA;
        FactionUtil_CopyFactionArray(myfactionsA, pBase->actorData.FactionsA);
        for (TESFaction *pFaction : myfactionsA)
          pNPC->actorData.SetFactionRank(pFaction, -1);
      } else {
        ExtraFactionChanges *pChanges =
            static_cast<ExtraFactionChanges *>(GetFactionChangesExtraData(pActor->pExtraList));
        if (!pChanges) {
          pActor->pExtraList->AddFactionChangesExtra();
          pChanges = static_cast<ExtraFactionChanges *>(GetFactionChangesExtraData(pActor->pExtraList));
        }
        pChanges->ExpelFromAllFactions(pActor->GetActorBase());
      }
      pActor->UpdateCachedFactionData();
    }
  }
  return true;
}
}   // namespace f4m_140509ab0

// @f4 0x140509cd0
// Script::SetMinimalUseFunction   tesscriptfunctions.cpp:17142
namespace f4m_140509ce0 {
// src: F03 script command ABI; target base-form type0x20 flag8 update.
struct BaseFormView{void* field0;void* field8;void* field10;unsigned short field18;unsigned char formType,field1b;unsigned field1c;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;unsigned char flags;};
struct ReferenceView{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;BaseFormView* base;};
extern bool Script_ParseParameters(void*,void*,unsigned*,ReferenceView*,void*,void*,void*,...);extern void* pPlayer;void PlayerCharacter_CheckForQuestTargetUpdate(void*,void*);
bool Script_SetMinimalUseFunction(void* params,void* data,ReferenceView* object,void* containing,void* script,void* events,double* result,unsigned* offset){unsigned value=0;if(!Script_ParseParameters(params,data,offset,object,containing,script,events,&value))return false;if(object){BaseFormView* form=object->base;if(form && form->formType==0x20){if(value)form->flags|=8;else form->flags&=~8;PlayerCharacter_CheckForQuestTargetUpdate(pPlayer,pPlayer);}}return true;}
}   // namespace f4m_140509ce0

// @f4 0x140509d70
// Script::ShowQuestStagesFunction   tesscriptfunctions.cpp:17169
namespace f4m_140509d80 {
class TESObjectREFR;
class Script;
class TESQuestStage;
class QueuedPromoteQuestTask;

// src: PDB 1.10.155
template <class T>
struct NiPointer
{
    T* m_pObject;
};

extern void MemoryManager_Deallocate(void* apCbuffer, void* apBlock, bool abAligned);  // MemoryManager::Deallocate
extern void MemoryManager_UpdateInitState(void* apCbuffer, unsigned int* apuiInitFence);    // MemoryManager::UpdateInitState

// ConsoleLog singleton.
extern void* DAT_1458e0ae0;

// Per-thread switch that mirrors script output to the console.
extern __declspec(thread) char Script_m_bSystemOutput;

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// src: PDB 1.10.155
struct QUEST_DATA
{
    float fQuestDelayTime;
    unsigned short usFlags;
    unsigned char ucPriority;
    unsigned char ucQuestType;
};

// BSTArray<TESQuestStage*, BSTArrayHeapAllocator>  // src: PDB 1.10.155
template <class T, class Allocator>
class QuestStageArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() const
    {
        T* p = nullptr;
        if (size != 0)
            p = (T*)data;
        return p;
    }

    T* end() const
    {
        T* p = nullptr;
        if (size != 0)
            p = (T*)data + size;
        return p;
    }
};

// src: PDB 1.10.155, fields placed at the offsets the disassembly reads
class TESQuest : public TESForm
{
public:
    unsigned char pad_0020[0xd0];
    QUEST_DATA data;                                                    // 0xf0
    unsigned int uiEventID;                                             // 0xf8
    QuestStageArray<TESQuestStage*, BSTArrayHeapAllocator> m_listStages;   // 0x100
    unsigned char pad_0118[0x1b8];
    NiPointer<QueuedPromoteQuestTask> spPromoteTask;                    // 0x2d0
};

// The dynamic string the script functions build their console lines in.
// src: PDB 1.10.155
struct BSStringT
{
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;

    BSStringT() : pString(nullptr), sLen(0), sMaxLen(0) {}

    // Hands the buffer back to the game's memory manager.
    void Release()
    {
        char* pText = pString;
        if (pText != nullptr)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(DAT_1438cc980, pText, false);
        }
    }
};

// Capture block of the callable that prints one stage and its log entries.
struct QuestStagePrinter
{
    BSStringT* pLine;
    char* pBuffer;
    TESQuest* pQuest;
};

extern const char DAT_142c4bb83[];
extern const char DAT_142c9b408[];   // "Quest: %s - Running - Current Stage: %u"
extern const char DAT_142c9b430[];   // "Quest: %s - Stopped"

extern bool Script_ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
    unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
    ScriptLocals* apScriptLocals, TESQuest** appQuest);                 // Script::ParseParameters
extern void BSStringT_SPrintF(BSStringT* apString, const char* apFormat, ...);  // BSStringT::SPrintF
extern unsigned int TESQuest_GetCurrentStage(TESQuest* apQuest);                   // TESQuest::GetCurrentStage
// Q14: noalias models the same-TU lambda body's non-aliasing of pquest->m_listStages.
extern __declspec(noalias) int lambda_be15c2ae_op_call(QuestStagePrinter* apPrinter, TESQuestStage* apStage);
extern void ConsoleLog_PrintLine(void* apLog, const char* apText);             // ConsoleLog::PrintLine

class Script
{
public:
    static bool ShowQuestStagesFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
        TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals,
        float& afReturnValue, unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x140509d80
bool Script::ShowQuestStagesFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
    TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals,
    float& afReturnValue, unsigned int& auiOffset)
{
    TESQuest* pquest = nullptr;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
            apScriptLocals, &pquest))
    {
        return false;
    }

    BSStringT line;
    if (Script_m_bSystemOutput != 0 && pquest != nullptr)
    {
        if (((unsigned char)pquest->data.usFlags & 1) == 0 || ((unsigned char)(pquest->data.usFlags >> 7) & 1) != 0
            || pquest->spPromoteTask.m_pObject != nullptr)
        {
            BSStringT_SPrintF(&line, DAT_142c9b430, pquest->GetFormEditorID());
        }
        else
        {
            unsigned int uiCurrentStage = TESQuest_GetCurrentStage(pquest);
            BSStringT_SPrintF(&line, DAT_142c9b408, pquest->GetFormEditorID(), uiCurrentStage);
        }

        const char* pText = line.pString != nullptr ? line.pString : DAT_142c4bb83;
        ConsoleLog_PrintLine(DAT_1458e0ae0, pText);

        char buf[260];
        QuestStagePrinter printer;
        printer.pLine = &line;
        printer.pBuffer = buf;
        printer.pQuest = pquest;

        QuestStageArray<TESQuestStage*, BSTArrayHeapAllocator>& stages = pquest->m_listStages;
        TESQuestStage** pStage = stages.begin();
        TESQuestStage** pStageEnd = stages.end();
        for (; pStage != pStageEnd; ++pStage)
        {
            if (lambda_be15c2ae_op_call(&printer, *pStage) != 1)
                break;
        }

        line.Release();
    }

    return true;
}
}   // namespace f4m_140509d80

// @f4 0x14050a170
// Script::ReceiveAnimEvent   tesscriptfunctions.cpp:17718
namespace f4m_14050a180 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

class PlayerCharacter;

extern PlayerCharacter* pPlayer;  // the player

// A reference-counted animation graph manager (count at +8); the last release deletes it through slot 0, its scalar
// deleting destructor.
class AnimationGraphManagerRef {
public:
    virtual void DeleteThis(uint32_t flags);  // 0

    volatile long refCount;  // 08
};

// The animation graph manager holder part of a reference (+0x48); slot 4 (vtable offset 0x20) hands out the manager.
class AnimationGraphHolderVirtuals4 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool GetAnimationGraphManager(AnimationGraphManagerRef** manager);  // 4
};

// Sends an animation event (with an optional argument) through a graph manager.
bool BGSAnimationSystemUtils_NotifySinksAnimEvent(AnimationGraphManagerRef** manager, const char* eventName, const char* argument, TESObjectREFR* ref);

// src: STRING "RecvAnimEvent" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Sends an animation event to the calling reference (or the player) through its animation graph manager.
bool Cmd_RecvAnimEvent_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char eventName[512];
    char argument[512] = "";
    const bool parsed = Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals,
                                      eventName, argument);
    if (parsed) {
        AnimationGraphManagerRef* manager = NULL;
        if (!refObject) {
            refObject = reinterpret_cast<TESObjectREFR*>(pPlayer);
        }
        if (refObject && reinterpret_cast<AnimationGraphHolderVirtuals4*>(reinterpret_cast<char*>(refObject) + 0x48)->GetAnimationGraphManager(&manager)) {
            if (!BGSAnimationSystemUtils_NotifySinksAnimEvent(&manager, eventName, argument, refObject)) {
                DAT_1458e0ae0->ConsoleLog_PrintLine("Unable to Call Notify properly for unspecified reason.");
            }
        } else {
            DAT_1458e0ae0->ConsoleLog_PrintLine("No reference selected or it has no animation graph manager.");
        }
        AnimationGraphManagerRef* held = manager;
        if (held && _InterlockedExchangeAdd(&held->refCount, -1) - 1 == 0) {
            held->DeleteThis(1);
        }
    }
    return parsed;
}
}   // namespace f4m_14050a180

// @f4 0x14050a4f0
// Script::CreateEventA   tesscriptfunctions.cpp:18195
namespace f4m_14050a500 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;
class BGSKeyword;
class BGSLocation;

// stand-in: the story manager event a script sends through a keyword
struct BGSScriptEvent {
    void BGSScriptEvent_ctor(BGSKeyword* keyword, BGSLocation* location, TESObjectREFR* ref1, TESObjectREFR* ref2,
        int32_t value1, int32_t value2);    // constructor

    uint8_t data[0x20];
};

// stand-in: the story event manager
class BGSStoryEventManager {
public:
    void BGSStoryEventManager_AddEvent(uint32_t eventID, BGSScriptEvent* event);    // queues the event
};

BGSStoryEventManager* BSTSingletonImplicit_QInstance_2();  // the story event manager singleton
extern uint32_t BGSScriptEvent_uiIndex;          // the event ID of a script event

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: CreateEvent)
bool Cmd_CreateEvent_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    BGSKeyword* keyword = 0;
    BGSLocation* location = 0;
    TESObjectREFR* ref1 = 0;
    TESObjectREFR* ref2 = 0;
    int32_t value1 = 0;
    int32_t value2 = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals,
            &keyword, &location, &ref1, &ref2, &value1, &value2))
        return false;
    BGSScriptEvent event;
    event.BGSScriptEvent_ctor(keyword, location, ref1, ref2, value1, value2);
    BSTSingletonImplicit_QInstance_2()->BGSStoryEventManager_AddEvent(BGSScriptEvent_uiIndex, &event);
    return true;
}
}   // namespace f4m_14050a500

// @f4 0x14050a5f0
// Script::SetRelationshipRankFunction   tesscriptfunctions.cpp:19623
namespace f4m_14050a600 {
struct SCRIPT_PARAMETER;
class ScriptLocals;
class TESNPC;
class Actor;

class TESObjectREFR
{
public:
    Actor* AsActor() { return cFormType == 0x41 ? (Actor*)this : 0; }
    char pad00[0x1a];
    unsigned char cFormType;
};

class Actor : public TESObjectREFR
{
public:
    TESNPC* GetNPC() const;
    void ClearCachedFactionFightReaction(Actor* apTarget);
};

class BGSRelationship
{
public:
    enum RELATIONSHIP_LEVEL
    {
        RL_LOVER,
        RL_ALLY,
        RL_CONFIDANT,
        RL_FRIEND,
        RL_ACQUAINTANCE,
        RL_RIVAL,
        RL_FOE,
        RL_ENEMY,
        RL_ARCHNEMESIS,
        RL_COUNT
    };
    static RELATIONSHIP_LEVEL NumericValueToRelationship(int aiValue);
    static RELATIONSHIP_LEVEL GetRelationshipLevel(const TESNPC* apNPC1, const TESNPC* apNPC2);
    static BGSRelationship* SetRelationshipLevel(TESNPC* apNPC1, TESNPC* apNPC2, RELATIONSHIP_LEVEL aeLevel);
};

// relationship level -> rank number
extern const uint32_t BGSRelationship_iNumericValueForRelationShip[];

extern uint32_t BGSRelationshipChangeRankEvent_uiIndex;

class BGSRelationshipChangeRankEvent
{
public:
    BGSRelationshipChangeRankEvent(TESObjectREFR* apRef1, TESObjectREFR* apRef2, uint32_t auiOldRank, uint32_t auiNewRank);
    static uint32_t GetEventType() { return BGSRelationshipChangeRankEvent_uiIndex; }

    TESObjectREFR* pRef1;
    TESObjectREFR* pRef2;
    uint32_t uiOldRank;
    uint32_t uiNewRank;
};

class BGSStoryEventManager
{
public:
    template <class T>
    uint32_t AddEvent(const T& arEvent) { return AddEvent(T::GetEventType(), &arEvent); }
protected:
    uint32_t AddEvent(uint32_t auiType, const void* apEvent);
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, uint32_t& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool SetRelationshipRankFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

// src: PC_PDB_2019 0x14050a600
bool Script::SetRelationshipRankFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    bool bResult = true;
    Actor* pactor = apRefObject ? apRefObject->AsActor() : 0;
    if (pactor)
    {
        Actor* pTarget = 0;
        int ilevel = 0;
        TESNPC* pNPC = pactor->GetNPC();
        ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pTarget, &ilevel);
        if (pTarget)
        {
        TESNPC* pTargetNPC = pTarget->GetNPC();
        BGSRelationship::RELATIONSHIP_LEVEL eNew = BGSRelationship::NumericValueToRelationship(ilevel);
        if (eNew < BGSRelationship::RL_COUNT)
        {
            BGSRelationship::RELATIONSHIP_LEVEL eOld = BGSRelationship::GetRelationshipLevel(pNPC, pTargetNPC);
            BGSRelationship::SetRelationshipLevel(pNPC, pTargetNPC, eNew);
            pactor->ClearCachedFactionFightReaction(pTarget);
            if (eNew != eOld)
            {
                BGSRelationshipChangeRankEvent changerelationshipEvent(pactor, pTarget, BGSRelationship_iNumericValueForRelationShip[eOld], BGSRelationship_iNumericValueForRelationShip[eNew]);
                BSTSingletonImplicit<BGSStoryEventManager>::QInstance().AddEvent(changerelationshipEvent);
            }
        }
        }
        else
            bResult = false;
    }
    return bResult;
}
}   // namespace f4m_14050a600

// @f4 0x14050a810
// Script::StartSceneFunction   tesscriptfunctions.cpp:19706
namespace f4m_14050a820 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: TESQuest
class TESQuest {
public:
    bool IsRunning() const { return (m_flags & 1) != 0; }
    bool IsStopping() const { return ((m_flags >> 7) & 1) != 0; }

    uint8_t pad000[0xf4];
    uint16_t m_flags;                   // 0f4
    uint8_t pad0f6[0x2d0 - 0xf6];
    void* m_pendingStart;               // 2d0
};

// stand-in: BGSScene
class BGSScene {
public:
    void BGSScene_ResetAllSceneActions();               // resets the scene
    void BGSScene_SetSceneActive(bool start);     // starts or stops the scene

    uint8_t pad00[0xa8];
    TESQuest* m_parentQuest;            // a8
    uint8_t padb0[0xd0 - 0xb0];
    uint32_t m_startPhase;              // d0
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: StartScene)
bool Cmd_StartScene_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    BGSScene* scene = 0;
    uint32_t phase = 0;
    if (Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &scene, &phase)) {
        if (scene) {
            TESQuest* quest = scene->m_parentQuest;
            if (quest && quest->IsRunning() && !quest->IsStopping() && !quest->m_pendingStart) {
                scene->BGSScene_ResetAllSceneActions();
                scene->BGSScene_SetSceneActive(true);
                scene->m_startPhase = phase;
            }
        }
        return true;
    }
    return false;
}
}   // namespace f4m_14050a820

// @f4 0x14050a8d0
// Script::StopSceneFunction   tesscriptfunctions.cpp:19750
namespace f4m_14050a8e0 {
struct ScriptParameter;
struct Script;
struct ScriptEventList;
struct ScriptReference;

struct ScriptCondition
{
    void* vtable;
    void* next;
    uint64_t comparisonValue;
    uint64_t functionArguments;
    uint32_t functionIndex;
    uint32_t runOnType;
    uint32_t flags;
};

bool Script_ParseParameters(const ScriptParameter* parameters, const uint8_t* bytecode,
    uint32_t* cursor, ScriptReference* callingReference, ScriptReference* targetReference,
    Script* script, ScriptEventList* events, ScriptCondition** condition);

bool Script_StopSceneFunction(const ScriptParameter* parameters, const uint8_t* bytecode,
    ScriptReference* callingReference, ScriptReference* targetReference, Script* script,
    ScriptEventList* events, void* commandResult, uint32_t* cursor)
{
    ScriptCondition* condition = 0;
    if (Script_ParseParameters(parameters, bytecode, cursor, callingReference, targetReference,
            script, events, &condition))
    {
        if (condition)
            condition->flags |= 0x100000;
        return true;
    }
    return false;
}
}   // namespace f4m_14050a8e0

// @f4 0x14050a940
// Script::GetSceneActiveFunction   tesscriptfunctions.cpp:19784
namespace f4m_14050a950 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: TESForm
class TESForm {
public:
    uint8_t pad00[0x14];
    uint32_t m_formID;                  // 14
};

// stand-in: BGSScene
class BGSScene : public TESForm {
};

// stand-in: what a condition function is evaluated on
struct ConditionCheckParams {
    void ConditionCheckParams_ctor(TESObjectREFR* subject);     // the constructor: subject reference, no target

    uint8_t data[0x70];
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool Script_GetSceneActiveConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);   // the condition

// src: string in the executable (console command table: IsScenePlaying)
bool Cmd_IsScenePlaying_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    BGSScene* scene = 0;
    if (Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &scene)) {
        ConditionCheckParams params;
        params.ConditionCheckParams_ctor(thisObj);
        const uint32_t sceneID = scene ? scene->m_formID : 0;
        return Script_GetSceneActiveConditionFunction(params, (void*)(uintptr_t)sceneID, 0, result);
    }
    return false;
}
}   // namespace f4m_14050a950

// @f4 0x14050a9f0
// Script::GetSceneActionCompletedFunction   tesscriptfunctions.cpp:19815
namespace f4m_14050aa00 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;

// stand-in: TESForm (only the form id is used here)
class TESForm {
public:
    void* m_vtable;                     // 00
    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;                  // 14
};

class BGSScene : public TESForm {};

// stand-in: what a condition function is evaluated on
struct ConditionCheckParams {
    void ConditionCheckParams_ctor(TESObjectREFR* subject);     // the constructor: subject reference, no target

    uint8_t data[0x70];
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool Script_GetSceneActionCompletedConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);  // the condition

// src: string in the executable (console command table: IsSceneActionComplete)
bool Cmd_IsSceneActionComplete_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    BGSScene* scene = 0;
    uint32_t actionIndex = 0;
    if (Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &scene,
            &actionIndex)) {
        ConditionCheckParams params;
        params.ConditionCheckParams_ctor(thisObj);
        return Script_GetSceneActionCompletedConditionFunction(params, (void*)(uintptr_t)(scene ? scene->m_formID : 0), (void*)(uintptr_t)actionIndex, result);
    }
    return false;
}
}   // namespace f4m_14050aa00

// @f4 0x14050add0
// Script::IsLocAliasLoadedFunction   tesscriptfunctions.cpp:20098
namespace f4m_14050ade0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The IsLocationAliasLoaded condition, evaluated into result with the parsed arguments as its parameters.
bool Script_IsLocAliasLoadedConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsLocationAliasLoaded", opcode 0x1272; this is the command's execute function, named the way the
// modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (QuestAlias) and evaluates IsLocationAliasLoaded on the calling reference with them.
bool Cmd_IsLocationAliasLoaded_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                       TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                       ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t first = 0xFFFFFFFF;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        ConditionCheckParams params;
        params.ConditionCheckParams_ctor(refObject);
        return Script_IsLocAliasLoadedConditionFunction(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), NULL, result);
    }
    return false;
}
}   // namespace f4m_14050ade0

// @f4 0x14050af90
// Script::GetLocAliasClearedFunction   tesscriptfunctions.cpp:20166
namespace f4m_14050afa0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetLocationAliasCleared condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetLocAliasClearedConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetLocationAliasCleared", opcode 0x1256; this is the command's execute function, named the way the
// modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (QuestAlias) and evaluates GetLocationAliasCleared on the calling reference with them.
bool Cmd_GetLocationAliasCleared_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                         TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                         ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t first = 0xFFFFFFFF;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        ConditionCheckParams params;
        params.ConditionCheckParams_ctor(refObject);
        return Script_GetLocAliasClearedConditionFunction(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), NULL, result);
    }
    return false;
}
}   // namespace f4m_14050afa0

// @f4 0x14050b0e0
// Script::GetLocAliasRefTypeDeadCountFunction   tesscriptfunctions.cpp:19927
namespace f4m_14050b0f0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetLocationAliasRefTypeDeadCount condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetLocAliasRefTypeDeadCountConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetLocationAliasRefTypeDeadCount", opcode 0x1258; this is the command's execute function, named the
// way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (QuestAlias, RefType) and evaluates GetLocationAliasRefTypeDeadCount on the calling reference
// with them.
bool Cmd_GetLocationAliasRefTypeDeadCount_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t first = 0xFFFFFFFF;
    TESForm* second = NULL;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first, &second)) {
        ConditionCheckParams params;
        params.ConditionCheckParams_ctor(refObject);
        return Script_GetLocAliasRefTypeDeadCountConditionFunction(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), second, result);
    }
    return false;
}
}   // namespace f4m_14050b0f0

// @f4 0x14050b190
// Script::GetLocAliasRefTypeAliveCountFunction   tesscriptfunctions.cpp:19995
namespace f4m_14050b1a0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetLocationAliasRefTypeDeadCount condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetLocAliasRefTypeAliveCountConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetLocationAliasRefTypeDeadCount", opcode 0x1258; this is the command's execute function, named the
// way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (QuestAlias, RefType) and evaluates GetLocationAliasRefTypeDeadCount on the calling reference
// with them.
bool Script_GetLocAliasRefTypeAliveCountFunction(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t first = 0xFFFFFFFF;
    TESForm* second = NULL;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first, &second)) {
        ConditionCheckParams params;
        params.ConditionCheckParams_ctor(refObject);
        return Script_GetLocAliasRefTypeAliveCountConditionFunction(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), second, result);
    }
    return false;
}
}   // namespace f4m_14050b1a0

// @f4 0x14050b240
// Script::ForceRefIntoAliasFunction   tesscriptfunctions.cpp:20275
namespace f4m_14050b250 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;
class QueuedPromoteQuestTask;

struct QUEST_DATA
{
    float fQuestDelayTime;  // 0x0
    unsigned short usFlags; // 0x4, bit 0 = running, bit 7 = stopping
    char cPriority;         // 0x6
    char eType;             // 0x7
};

// Only the members this function reads are named.
class TESQuest
{
public:
    void ForceRefIntoAlias(unsigned int auiAliasID, TESObjectREFR* apRef);

    bool IsRunning() const { return (data.usFlags & 1) != 0; }
    bool IsStopping() const { return ((data.usFlags >> 7) & 1) != 0; }

    uint8_t unk000[0xf0];
    QUEST_DATA data;                       // 0x0f0
    unsigned int uiEventID;                // 0x0f8
    uint8_t unk0fc[0x2d0 - 0xfc];
    QueuedPromoteQuestTask* spPromoteTask; // 0x2d0, set while the quest waits to be promoted
};

// The quest whose script is running on this thread. The published symbols do not name it.
extern __declspec(thread) TESQuest* Script_pScopeQuest;

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset,
                                TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                ScriptLocals* apScriptLocals, ...);
    static bool ForceRefIntoAliasFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                          TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                          ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// Console and script function ForceRefIntoAlias: puts the calling reference into an alias of the quest that owns the
// running script. The quest has to be running, not stopping and not waiting for promotion.
// src: PC_PDB_2019 0x14050b250
bool Script::ForceRefIntoAliasFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                       TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                       ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    bool bResult = false;
    unsigned int uialiasID = 0xffffffff;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals,
                        &uialiasID))
    {
        bResult = true;
        TESQuest* pQuest = Script_pScopeQuest;
        if (pQuest && pQuest->IsRunning() && !pQuest->IsStopping() && !pQuest->spPromoteTask && apRefObject)
        {
            pQuest->ForceRefIntoAlias(uialiasID, apRefObject);
        }
    }
    return bResult;
}
}   // namespace f4m_14050b250

// @f4 0x14050b300
// Script::ForceLocIntoAliasFunction   tesscriptfunctions.cpp:20313
namespace f4m_14050b310 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;
class QueuedPromoteQuestTask;
class BGSLocation;

struct QUEST_DATA
{
    float fQuestDelayTime;  // 0x0
    unsigned short usFlags; // 0x4, bit 0 = running, bit 7 = stopping
    char cPriority;         // 0x6
    char eType;             // 0x7
};

// Only the members this function reads are named.
class TESQuest
{
public:
    void ForceRefIntoAlias(unsigned int auiAliasID, TESObjectREFR* apRef);
    void ForceLocIntoAlias(unsigned int auiAliasID, BGSLocation* apLocation);

    bool IsRunning() const { return (data.usFlags & 1) != 0; }
    bool IsStopping() const { return ((data.usFlags >> 7) & 1) != 0; }

    uint8_t unk000[0xf0];
    QUEST_DATA data;                       // 0x0f0
    unsigned int uiEventID;                // 0x0f8
    uint8_t unk0fc[0x2d0 - 0xfc];
    QueuedPromoteQuestTask* spPromoteTask; // 0x2d0, set while the quest waits to be promoted
};

// The quest whose script is running on this thread. The published symbols do not name it.
extern __declspec(thread) TESQuest* Script_pScopeQuest;

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset,
                                TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                ScriptLocals* apScriptLocals, ...);
    static bool ForceLocIntoAliasFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                          TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                          ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// Console and script function ForceLocIntoAlias: puts a location into an alias of the quest that owns the running
// script. The quest has to be running, not stopping and not waiting for promotion.
// src: PC_PDB_2019 0x14050b310
bool Script::ForceLocIntoAliasFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                       TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                       ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    bool bResult = false;
    BGSLocation* pLocation = 0;
    unsigned int uialiasID = 0xffffffff;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals,
                        &pLocation, &uialiasID))
    {
        bResult = true;
        TESQuest* pQuest = Script_pScopeQuest;
        if (pQuest && pQuest->IsRunning() && !pQuest->IsStopping() && !pQuest->spPromoteTask && pLocation)
        {
            pQuest->ForceLocIntoAlias(uialiasID, pLocation);
        }
    }
    return bResult;
}
}   // namespace f4m_14050b310

// @f4 0x14050b3d0
// Script::ClearAliasFunction   tesscriptfunctions.cpp:20352
namespace f4m_14050b3e0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: BGSBaseAlias (only the flags are used here)
struct BGSBaseAlias {
    bool IsOptional() const { return (m_flags >> 1) & 1; }

    uint8_t pad00[0x1c];
    uint32_t m_flags;                   // 1c
};

// stand-in: TESQuest
class TESQuest {
public:
    bool IsRunning() const { return (m_flags & 1) != 0; }
    bool IsStopping() const { return (m_flags >> 7) & 1; }

    BGSBaseAlias* TESQuest_GetRefAlias(int32_t aliasID);   // the alias with this ID
    void TESQuest_ClearRefAlias(BGSBaseAlias* alias);        // clears what the alias holds

    uint8_t pad00[0xf4];
    uint16_t m_flags;                   // f4
    uint8_t pad0f6[0x2d0 - 0xf6];
    void* m_startupEvent;               // 2d0 (set while the quest is still starting up)
};

extern __declspec(thread) TESQuest* Script_pScopeQuest;  // the quest whose script runs on this thread

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: EmptyRefAlias)
bool Cmd_EmptyRefAlias_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    int32_t aliasID = -1;
    if (Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &aliasID)) {
        TESQuest* quest = Script_pScopeQuest;
        if (quest && quest->IsRunning() && !quest->IsStopping() && !quest->m_startupEvent) {
            BGSBaseAlias* alias = quest->TESQuest_GetRefAlias(aliasID);
            if (alias->IsOptional())
                quest->TESQuest_ClearRefAlias(alias);
        }
        return true;
    }
    return false;
}
}   // namespace f4m_14050b3e0

// @f4 0x14050b8f0
// Script::FastTravelFunction   tesscriptfunctions.cpp:20572
namespace f4m_14050b900 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);  // parses the command's parameters

// stand-in: ObjectRefHandle (a handle to a reference)
struct ObjectRefHandle {
    ObjectRefHandle() : m_handle(0) {}
    ObjectRefHandle(const ObjectRefHandle& other) : m_handle(other.m_handle) {}

    uint32_t m_handle;                  // 00
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    ObjectRefHandle TESObjectREFR_GetHandle();    // the reference's handle
};

// stand-in: PlayerCharacter
class PlayerCharacter : public TESObjectREFR {
public:
    void PlayerCharacter_QueueFastTravel(const ObjectRefHandle& marker, bool arg2);  // fast travels to a map marker
};

extern PlayerCharacter* pPlayer;              // the player

// src: string in the executable (console command table: FastTravel)
bool Cmd_FastTravel_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESObjectREFR* marker = 0;
    if (Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &marker)) {
        if (marker) {
            PlayerCharacter* player = pPlayer;
            player->PlayerCharacter_QueueFastTravel(marker->TESObjectREFR_GetHandle(), true);
            return true;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_14050b900

// @f4 0x14050bcc0
// Script::IsWardStateFunction   tesscriptfunctions.cpp:19429
namespace f4m_14050bcd0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The IsWardState condition, evaluated into result with the parsed arguments as its parameters.
bool Script_IsWardStateConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsWardState" (reference function), opcode 0x125a; this is the command's execute function, named the
// way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Ward State) and evaluates IsWardState on the calling reference with them.
bool Cmd_IsWardState_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                             TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                             uint32_t& offset)
{
    uint32_t first = 0xFFFFFFFF;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        ConditionCheckParams params;
        params.ConditionCheckParams_ctor(refObject);
        return Script_IsWardStateConditionFunction(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), NULL, result);
    }
    return false;
}
}   // namespace f4m_14050bcd0

// @f4 0x14050be00
// Script::SetCrimeGoldFunction   tesscriptfunctions.cpp:21158
namespace f4m_14050be10 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

class Actor;
class PlayerCharacter;
class TESFaction;

extern PlayerCharacter* pPlayer;  // the player

// The reference as an actor (form type 0x41), or NULL.
inline Actor* AsActor(TESObjectREFR* ref)
{
    return reinterpret_cast<const uint8_t*>(ref)[0x1A] == 0x41 ? reinterpret_cast<Actor*>(ref) : NULL;
}

// The player's virtual functions up to slot 217 (vtable offset 0x6C8); the earlier slots are not used here.
class PlayerCharacterVirtuals217 {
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
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual void Unk140();
    virtual void Unk141();
    virtual void Unk142();
    virtual void Unk143();
    virtual void Unk144();
    virtual void Unk145();
    virtual void Unk146();
    virtual void Unk147();
    virtual void Unk148();
    virtual void Unk149();
    virtual void Unk150();
    virtual void Unk151();
    virtual void Unk152();
    virtual void Unk153();
    virtual void Unk154();
    virtual void Unk155();
    virtual void Unk156();
    virtual void Unk157();
    virtual void Unk158();
    virtual void Unk159();
    virtual void Unk160();
    virtual void Unk161();
    virtual void Unk162();
    virtual void Unk163();
    virtual void Unk164();
    virtual void Unk165();
    virtual void Unk166();
    virtual void Unk167();
    virtual void Unk168();
    virtual void Unk169();
    virtual void Unk170();
    virtual void Unk171();
    virtual void Unk172();
    virtual void Unk173();
    virtual void Unk174();
    virtual void Unk175();
    virtual void Unk176();
    virtual void Unk177();
    virtual void Unk178();
    virtual void Unk179();
    virtual void Unk180();
    virtual void Unk181();
    virtual void Unk182();
    virtual void Unk183();
    virtual void Unk184();
    virtual void Unk185();
    virtual void Unk186();
    virtual void Unk187();
    virtual void Unk188();
    virtual void Unk189();
    virtual void Unk190();
    virtual void Unk191();
    virtual void Unk192();
    virtual void Unk193();
    virtual void Unk194();
    virtual void Unk195();
    virtual void Unk196();
    virtual void Unk197();
    virtual void Unk198();
    virtual void Unk199();
    virtual void Unk200();
    virtual void Unk201();
    virtual void Unk202();
    virtual void Unk203();
    virtual void Unk204();
    virtual void Unk205();
    virtual void Unk206();
    virtual void Unk207();
    virtual void Unk208();
    virtual void Unk209();
    virtual void Unk210();
    virtual void Unk211();
    virtual void Unk212();
    virtual void Unk213();
    virtual void SetCrimeGold(TESFaction* faction, bool violent, uint32_t amount);  // 214
    virtual void ModCrimeGold(TESFaction* faction, bool violent, int32_t amount);   // 215
    virtual void Unk216();
    virtual uint32_t GetCrimeGold(TESFaction* faction);                             // 217
};

// A form's full-name component; slot 8 (vtable offset 0x40) returns the name.
class TESFullNameVirtuals8 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual const char* GetFullName();  // 8
};

TESFaction* Actor_GetCrimeTrackingFaction(Actor* actor);  // the actor's crime faction

// src: STRING "SetCrimeGold" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Sets the player's (non-violent) crime gold with the given faction, or with the calling actor's crime faction, and
// reports the new amount when console echo is on.
bool Cmd_SetCrimeGold_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                              TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                              ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    if (refObject) {
        Actor* actor = AsActor(refObject);
        if (actor) {
            TESFaction* faction = NULL;
            uint32_t gold = 0;
            if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &gold,
                              &faction)) {
                if (!faction) {
                    faction = Actor_GetCrimeTrackingFaction(actor);
                    if (!faction) {
                        return true;
                    }
                }
                reinterpret_cast<PlayerCharacterVirtuals217*>(pPlayer)->SetCrimeGold(faction, false, gold);
                if (Script_m_bSystemOutput) {
                    TESFullNameVirtuals8* name = reinterpret_cast<TESFullNameVirtuals8*>(reinterpret_cast<char*>(faction) + 0x20);
                    ConsoleLog* console = DAT_1458e0ae0;
                    const uint32_t current = reinterpret_cast<PlayerCharacterVirtuals217*>(pPlayer)->GetCrimeGold(faction);
                    console->ConsoleLog_PrintLine("Actor Crime Gold for faction %s has been set to %u ", name->GetFullName(), current);
                    return true;
                }
            }
        }
        return true;
    }
    return true;
}
}   // namespace f4m_14050be10

// @f4 0x14050bf50
// Script::ModCrimeGoldFunction   tesscriptfunctions.cpp:21105
namespace f4m_14050bf60 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

class Actor;
class PlayerCharacter;
class TESFaction;

extern PlayerCharacter* pPlayer;  // the player

// The reference as an actor (form type 0x41), or NULL.
inline Actor* AsActor(TESObjectREFR* ref)
{
    return reinterpret_cast<const uint8_t*>(ref)[0x1A] == 0x41 ? reinterpret_cast<Actor*>(ref) : NULL;
}

// The player's virtual functions up to slot 217 (vtable offset 0x6C8); the earlier slots are not used here.
class PlayerCharacterVirtuals217 {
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
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual void Unk140();
    virtual void Unk141();
    virtual void Unk142();
    virtual void Unk143();
    virtual void Unk144();
    virtual void Unk145();
    virtual void Unk146();
    virtual void Unk147();
    virtual void Unk148();
    virtual void Unk149();
    virtual void Unk150();
    virtual void Unk151();
    virtual void Unk152();
    virtual void Unk153();
    virtual void Unk154();
    virtual void Unk155();
    virtual void Unk156();
    virtual void Unk157();
    virtual void Unk158();
    virtual void Unk159();
    virtual void Unk160();
    virtual void Unk161();
    virtual void Unk162();
    virtual void Unk163();
    virtual void Unk164();
    virtual void Unk165();
    virtual void Unk166();
    virtual void Unk167();
    virtual void Unk168();
    virtual void Unk169();
    virtual void Unk170();
    virtual void Unk171();
    virtual void Unk172();
    virtual void Unk173();
    virtual void Unk174();
    virtual void Unk175();
    virtual void Unk176();
    virtual void Unk177();
    virtual void Unk178();
    virtual void Unk179();
    virtual void Unk180();
    virtual void Unk181();
    virtual void Unk182();
    virtual void Unk183();
    virtual void Unk184();
    virtual void Unk185();
    virtual void Unk186();
    virtual void Unk187();
    virtual void Unk188();
    virtual void Unk189();
    virtual void Unk190();
    virtual void Unk191();
    virtual void Unk192();
    virtual void Unk193();
    virtual void Unk194();
    virtual void Unk195();
    virtual void Unk196();
    virtual void Unk197();
    virtual void Unk198();
    virtual void Unk199();
    virtual void Unk200();
    virtual void Unk201();
    virtual void Unk202();
    virtual void Unk203();
    virtual void Unk204();
    virtual void Unk205();
    virtual void Unk206();
    virtual void Unk207();
    virtual void Unk208();
    virtual void Unk209();
    virtual void Unk210();
    virtual void Unk211();
    virtual void Unk212();
    virtual void Unk213();
    virtual void SetCrimeGold(TESFaction* faction, bool violent, uint32_t amount);  // 214
    virtual void ModCrimeGold(TESFaction* faction, bool violent, int32_t amount);   // 215
    virtual void Unk216();
    virtual uint32_t GetCrimeGold(TESFaction* faction);                             // 217
};

// A form's full-name component; slot 8 (vtable offset 0x40) returns the name.
class TESFullNameVirtuals8 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual const char* GetFullName();  // 8
};

TESFaction* Actor_GetCrimeTrackingFaction(Actor* actor);  // the actor's crime faction

// src: STRING "ModCrimeGold" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Changes the player's crime gold (violent when the second argument is positive) with the given faction, or with the
// calling actor's crime faction, and reports the new amount when console echo is on.
bool Cmd_ModCrimeGold_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                              TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                              ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    if (refObject) {
        Actor* actor = AsActor(refObject);
        if (actor) {
            TESFaction* faction = NULL;
            int32_t amount = 0;
            int32_t violent = 0;
            if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &amount,
                              &violent, &faction)) {
                if (!faction) {
                    faction = Actor_GetCrimeTrackingFaction(actor);
                    if (!faction) {
                        return true;
                    }
                }
                bool isViolent = false;
                if (violent > 0) {
                    isViolent = true;
                }
                reinterpret_cast<PlayerCharacterVirtuals217*>(pPlayer)->ModCrimeGold(faction, isViolent, amount);
                if (Script_m_bSystemOutput) {
                    TESFullNameVirtuals8* name = reinterpret_cast<TESFullNameVirtuals8*>(reinterpret_cast<char*>(faction) + 0x20);
                    ConsoleLog* console = DAT_1458e0ae0;
                    const uint32_t current = reinterpret_cast<PlayerCharacterVirtuals217*>(pPlayer)->GetCrimeGold(faction);
                    console->ConsoleLog_PrintLine("Actor Crime Gold for faction %s has been modified to %u ", name->GetFullName(), current);
                    return true;
                }
            }
        }
        return true;
    }
    return true;
}
}   // namespace f4m_14050bf60

// @f4 0x14050c0c0
// Script::PayFineFunction   tesscriptfunctions.cpp:21207
namespace f4m_14050c0d0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class Actor;
class TESFaction;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    TESFaction* Actor_GetCrimeTrackingFaction();        // the actor's crime faction
};

// stand-in: PlayerCharacter
class PlayerCharacter {
public:
    virtual void vf000(); virtual void vf008(); virtual void vf010(); virtual void vf018();
    virtual void vf020(); virtual void vf028(); virtual void vf030(); virtual void vf038();
    virtual void vf040(); virtual void vf048(); virtual void vf050(); virtual void vf058();
    virtual void vf060(); virtual void vf068(); virtual void vf070(); virtual void vf078();
    virtual void vf080(); virtual void vf088(); virtual void vf090(); virtual void vf098();
    virtual void vf0A0(); virtual void vf0A8(); virtual void vf0B0(); virtual void vf0B8();
    virtual void vf0C0(); virtual void vf0C8(); virtual void vf0D0(); virtual void vf0D8();
    virtual void vf0E0(); virtual void vf0E8(); virtual void vf0F0(); virtual void vf0F8();
    virtual void vf100(); virtual void vf108(); virtual void vf110(); virtual void vf118();
    virtual void vf120(); virtual void vf128(); virtual void vf130(); virtual void vf138();
    virtual void vf140(); virtual void vf148(); virtual void vf150(); virtual void vf158();
    virtual void vf160(); virtual void vf168(); virtual void vf170(); virtual void vf178();
    virtual void vf180(); virtual void vf188(); virtual void vf190(); virtual void vf198();
    virtual void vf1A0(); virtual void vf1A8(); virtual void vf1B0(); virtual void vf1B8();
    virtual void vf1C0(); virtual void vf1C8(); virtual void vf1D0(); virtual void vf1D8();
    virtual void vf1E0(); virtual void vf1E8(); virtual void vf1F0(); virtual void vf1F8();
    virtual void vf200(); virtual void vf208(); virtual void vf210(); virtual void vf218();
    virtual void vf220(); virtual void vf228(); virtual void vf230(); virtual void vf238();
    virtual void vf240(); virtual void vf248(); virtual void vf250(); virtual void vf258();
    virtual void vf260(); virtual void vf268(); virtual void vf270(); virtual void vf278();
    virtual void vf280(); virtual void vf288(); virtual void vf290(); virtual void vf298();
    virtual void vf2A0(); virtual void vf2A8(); virtual void vf2B0(); virtual void vf2B8();
    virtual void vf2C0(); virtual void vf2C8(); virtual void vf2D0(); virtual void vf2D8();
    virtual void vf2E0(); virtual void vf2E8(); virtual void vf2F0(); virtual void vf2F8();
    virtual void vf300(); virtual void vf308(); virtual void vf310(); virtual void vf318();
    virtual void vf320(); virtual void vf328(); virtual void vf330(); virtual void vf338();
    virtual void vf340(); virtual void vf348(); virtual void vf350(); virtual void vf358();
    virtual void vf360(); virtual void vf368(); virtual void vf370(); virtual void vf378();
    virtual void vf380(); virtual void vf388(); virtual void vf390(); virtual void vf398();
    virtual void vf3A0(); virtual void vf3A8(); virtual void vf3B0(); virtual void vf3B8();
    virtual void vf3C0(); virtual void vf3C8(); virtual void vf3D0(); virtual void vf3D8();
    virtual void vf3E0(); virtual void vf3E8(); virtual void vf3F0(); virtual void vf3F8();
    virtual void vf400(); virtual void vf408(); virtual void vf410(); virtual void vf418();
    virtual void vf420(); virtual void vf428(); virtual void vf430(); virtual void vf438();
    virtual void vf440(); virtual void vf448(); virtual void vf450(); virtual void vf458();
    virtual void vf460(); virtual void vf468(); virtual void vf470(); virtual void vf478();
    virtual void vf480(); virtual void vf488(); virtual void vf490(); virtual void vf498();
    virtual void vf4A0(); virtual void vf4A8(); virtual void vf4B0(); virtual void vf4B8();
    virtual void vf4C0(); virtual void vf4C8(); virtual void vf4D0(); virtual void vf4D8();
    virtual void vf4E0(); virtual void vf4E8(); virtual void vf4F0(); virtual void vf4F8();
    virtual void vf500(); virtual void vf508(); virtual void vf510(); virtual void vf518();
    virtual void vf520(); virtual void vf528(); virtual void vf530(); virtual void vf538();
    virtual void vf540(); virtual void vf548(); virtual void vf550(); virtual void vf558();
    virtual void vf560(); virtual void vf568(); virtual void vf570(); virtual void vf578();
    virtual void vf580(); virtual void vf588(); virtual void vf590(); virtual void vf598();
    virtual void vf5A0(); virtual void vf5A8(); virtual void vf5B0(); virtual void vf5B8();
    virtual void vf5C0(); virtual void vf5C8(); virtual void vf5D0(); virtual void vf5D8();
    virtual void vf5E0(); virtual void vf5E8(); virtual void vf5F0(); virtual void vf5F8();
    virtual void vf600(); virtual void vf608(); virtual void vf610(); virtual void vf618();
    virtual void vf620(); virtual void vf628(); virtual void vf630(); virtual void vf638();
    virtual void vf640(); virtual void vf648(); virtual void vf650(); virtual void vf658();
    virtual void vf660(); virtual void vf668(); virtual void vf670(); virtual void vf678();
    virtual void vf680(); virtual void vf688(); virtual void vf690(); virtual void vf698();
    virtual void vf6A0(); virtual void vf6A8(); virtual void vf6B0(); virtual void vf6B8();
    virtual void vf6C0(); virtual void vf6C8(); virtual void vf6D0(); virtual void vf6D8();
    virtual void PayFine(TESFaction* faction, bool goToJail, bool removeStolenItems);
};

extern PlayerCharacter* pPlayer;  // the player

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: PayCrimeGold)
bool Cmd_PayCrimeGold_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    if (thisObj) {
        Actor* actor = thisObj->AsActor();
        if (actor) {
            TESFaction* faction = 0;
            uint32_t removeStolenItems = 0;
            uint32_t goToJail = 1;
            Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals,
                &removeStolenItems, &goToJail, &faction);
            if (!faction) {
                faction = actor->Actor_GetCrimeTrackingFaction();
                if (!faction)
                    return true;
            }
            pPlayer->PayFine(faction, goToJail > 0, removeStolenItems > 0);
        }
        return true;
    }
    return true;
}
}   // namespace f4m_14050c0d0

// @f4 0x14050c1a0
// Script::GoToJailFunction   tesscriptfunctions.cpp:21247
namespace f4m_14050c1b0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class Actor;
class TESFaction;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    TESFaction* Actor_GetCrimeTrackingFaction();        // the actor's crime faction
};

// stand-in: PlayerCharacter
class PlayerCharacter {
public:
    virtual void vf000(); virtual void vf008(); virtual void vf010(); virtual void vf018();
    virtual void vf020(); virtual void vf028(); virtual void vf030(); virtual void vf038();
    virtual void vf040(); virtual void vf048(); virtual void vf050(); virtual void vf058();
    virtual void vf060(); virtual void vf068(); virtual void vf070(); virtual void vf078();
    virtual void vf080(); virtual void vf088(); virtual void vf090(); virtual void vf098();
    virtual void vf0A0(); virtual void vf0A8(); virtual void vf0B0(); virtual void vf0B8();
    virtual void vf0C0(); virtual void vf0C8(); virtual void vf0D0(); virtual void vf0D8();
    virtual void vf0E0(); virtual void vf0E8(); virtual void vf0F0(); virtual void vf0F8();
    virtual void vf100(); virtual void vf108(); virtual void vf110(); virtual void vf118();
    virtual void vf120(); virtual void vf128(); virtual void vf130(); virtual void vf138();
    virtual void vf140(); virtual void vf148(); virtual void vf150(); virtual void vf158();
    virtual void vf160(); virtual void vf168(); virtual void vf170(); virtual void vf178();
    virtual void vf180(); virtual void vf188(); virtual void vf190(); virtual void vf198();
    virtual void vf1A0(); virtual void vf1A8(); virtual void vf1B0(); virtual void vf1B8();
    virtual void vf1C0(); virtual void vf1C8(); virtual void vf1D0(); virtual void vf1D8();
    virtual void vf1E0(); virtual void vf1E8(); virtual void vf1F0(); virtual void vf1F8();
    virtual void vf200(); virtual void vf208(); virtual void vf210(); virtual void vf218();
    virtual void vf220(); virtual void vf228(); virtual void vf230(); virtual void vf238();
    virtual void vf240(); virtual void vf248(); virtual void vf250(); virtual void vf258();
    virtual void vf260(); virtual void vf268(); virtual void vf270(); virtual void vf278();
    virtual void vf280(); virtual void vf288(); virtual void vf290(); virtual void vf298();
    virtual void vf2A0(); virtual void vf2A8(); virtual void vf2B0(); virtual void vf2B8();
    virtual void vf2C0(); virtual void vf2C8(); virtual void vf2D0(); virtual void vf2D8();
    virtual void vf2E0(); virtual void vf2E8(); virtual void vf2F0(); virtual void vf2F8();
    virtual void vf300(); virtual void vf308(); virtual void vf310(); virtual void vf318();
    virtual void vf320(); virtual void vf328(); virtual void vf330(); virtual void vf338();
    virtual void vf340(); virtual void vf348(); virtual void vf350(); virtual void vf358();
    virtual void vf360(); virtual void vf368(); virtual void vf370(); virtual void vf378();
    virtual void vf380(); virtual void vf388(); virtual void vf390(); virtual void vf398();
    virtual void vf3A0(); virtual void vf3A8(); virtual void vf3B0(); virtual void vf3B8();
    virtual void vf3C0(); virtual void vf3C8(); virtual void vf3D0(); virtual void vf3D8();
    virtual void vf3E0(); virtual void vf3E8(); virtual void vf3F0(); virtual void vf3F8();
    virtual void vf400(); virtual void vf408(); virtual void vf410(); virtual void vf418();
    virtual void vf420(); virtual void vf428(); virtual void vf430(); virtual void vf438();
    virtual void vf440(); virtual void vf448(); virtual void vf450(); virtual void vf458();
    virtual void vf460(); virtual void vf468(); virtual void vf470(); virtual void vf478();
    virtual void vf480(); virtual void vf488(); virtual void vf490(); virtual void vf498();
    virtual void vf4A0(); virtual void vf4A8(); virtual void vf4B0(); virtual void vf4B8();
    virtual void vf4C0(); virtual void vf4C8(); virtual void vf4D0(); virtual void vf4D8();
    virtual void vf4E0(); virtual void vf4E8(); virtual void vf4F0(); virtual void vf4F8();
    virtual void vf500(); virtual void vf508(); virtual void vf510(); virtual void vf518();
    virtual void vf520(); virtual void vf528(); virtual void vf530(); virtual void vf538();
    virtual void vf540(); virtual void vf548(); virtual void vf550(); virtual void vf558();
    virtual void vf560(); virtual void vf568(); virtual void vf570(); virtual void vf578();
    virtual void vf580(); virtual void vf588(); virtual void vf590(); virtual void vf598();
    virtual void vf5A0(); virtual void vf5A8(); virtual void vf5B0(); virtual void vf5B8();
    virtual void vf5C0(); virtual void vf5C8(); virtual void vf5D0(); virtual void vf5D8();
    virtual void vf5E0(); virtual void vf5E8(); virtual void vf5F0(); virtual void vf5F8();
    virtual void vf600(); virtual void vf608(); virtual void vf610(); virtual void vf618();
    virtual void vf620(); virtual void vf628(); virtual void vf630(); virtual void vf638();
    virtual void vf640(); virtual void vf648(); virtual void vf650(); virtual void vf658();
    virtual void vf660(); virtual void vf668(); virtual void vf670(); virtual void vf678();
    virtual void vf680(); virtual void vf688(); virtual void vf690(); virtual void vf698();
    virtual void vf6A0(); virtual void vf6A8(); virtual void vf6B0(); virtual void vf6B8();
    virtual void vf6C0(); virtual void vf6C8();
    virtual void GoToJail(TESFaction* faction, bool removeInventory, bool realJail);
};

extern PlayerCharacter* pPlayer;  // the player

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: GoToJail)
bool Cmd_GoToJail_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    if (thisObj) {
        Actor* actor = thisObj->AsActor();
        if (actor) {
            TESFaction* faction = 0;
            uint32_t keepInventory = 0;
            uint32_t skipPrison = 0;
            Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals,
                &faction, &keepInventory, &skipPrison);
            if (!faction)
                faction = actor->Actor_GetCrimeTrackingFaction();
            pPlayer->GoToJail(faction, keepInventory <= 0, skipPrison <= 0);
            return true;
        }
        return true;
    }
    return true;
}
}   // namespace f4m_14050c1b0

// @f4 0x14050c520
// Script::GetPathingTargetOffsetFunction   tesscriptfunctions.cpp:21506
namespace f4m_14050c530 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetPathingTargetOffset condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetPathingTargetOffsetConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetPathingTargetOffset" (reference function), opcode 0x126b; this is the command's execute function,
// named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Axis) and evaluates GetPathingTargetOffset on the calling reference with them.
bool Cmd_GetPathingTargetOffset_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                        TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                        ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char first;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        ConditionCheckParams params;
        params.ConditionCheckParams_ctor(refObject);
        return Script_GetPathingTargetOffsetConditionFunction(params, reinterpret_cast<void*>(static_cast<intptr_t>(first)), NULL, result);
    }
    return false;
}
}   // namespace f4m_14050c530

// @f4 0x14050c5b0
// Script::GetPathingTargetAngleOffsetFunction   tesscriptfunctions.cpp:21543
namespace f4m_14050c5c0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetPathingTargetAngleOffset condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetPathingTargetAngleOffsetConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetPathingTargetAngleOffset" (reference function), opcode 0x126c; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Axis) and evaluates GetPathingTargetAngleOffset on the calling reference with them.
bool Cmd_GetPathingTargetAngleOffset_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                             TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                             ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char first;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        ConditionCheckParams params;
        params.ConditionCheckParams_ctor(refObject);
        return Script_GetPathingTargetAngleOffsetConditionFunction(params, reinterpret_cast<void*>(static_cast<intptr_t>(first)), NULL, result);
    }
    return false;
}
}   // namespace f4m_14050c5c0

// @f4 0x14050c6c0
// Script::GetPathingTargetSpeedAngleFunction   tesscriptfunctions.cpp:21614
namespace f4m_14050c6d0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetPathingTargetSpeedAngle condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetPathingTargetSpeedAngleConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetPathingTargetSpeedAngle" (reference function), opcode 0x126e; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Axis) and evaluates GetPathingTargetSpeedAngle on the calling reference with them.
bool Cmd_GetPathingTargetSpeedAngle_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                            TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                            ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char first;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        ConditionCheckParams params;
        params.ConditionCheckParams_ctor(refObject);
        return Script_GetPathingTargetSpeedAngleConditionFunction(params, reinterpret_cast<void*>(static_cast<intptr_t>(first)), NULL, result);
    }
    return false;
}
}   // namespace f4m_14050c6d0

// @f4 0x14050c7d0
// Script::GetPathingCurrentSpeedAngleFunction   tesscriptfunctions.cpp:21684
namespace f4m_14050c7e0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetPathingCurrentSpeedAngle condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetPathingCurrentSpeedAngleConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetPathingCurrentSpeedAngle" (reference function), opcode 0x12ac; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Axis) and evaluates GetPathingCurrentSpeedAngle on the calling reference with them.
bool Cmd_GetPathingCurrentSpeedAngle_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                             TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                             ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char first;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        ConditionCheckParams params;
        params.ConditionCheckParams_ctor(refObject);
        return Script_GetPathingCurrentSpeedAngleConditionFunction(params, reinterpret_cast<void*>(static_cast<intptr_t>(first)), NULL, result);
    }
    return false;
}
}   // namespace f4m_14050c7e0

// @f4 0x14050c8a0
// Script::DualCastSpellFunction   tesscriptfunctions.cpp:10078
namespace f4m_14050c8b0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class Actor;
class MagicItem;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    void Actor_InterruptCast(int32_t arg);    // clears the casting state
    void Actor_SetSelectedSpell(int32_t source, MagicItem* spell);  // selects the spell for a hand
    void Actor_DualCastSpell(TESObjectREFR* target);  // starts the dual cast at the target
};

extern Actor* TESObjectREFR_pPlayerRefr;            // the player actor

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: DualCast)
bool Cmd_DualCast_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    Actor* actor = thisObj->AsActor();
    if (actor && actor != TESObjectREFR_pPlayerRefr) {
        MagicItem* spell = 0;
        TESObjectREFR* target = 0;
        int32_t unused = 0;
        if (Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &spell,
                &unused, &target)) {
            actor->Actor_InterruptCast(0);
            actor->Actor_SetSelectedSpell(0, spell);
            actor->Actor_SetSelectedSpell(1, spell);
            actor->Actor_DualCastSpell(target);
            return true;
        }
        return false;
    }
    return true;
}
}   // namespace f4m_14050c8b0

// @f4 0x14050c970
// Script::IsDualCastingFunction   tesscriptfunctions.cpp:10019
namespace f4m_14050c980 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The IsDualCasting condition, evaluated into result.
bool Script_IsDualCastingConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsDualCasting", opcode 0x1273; this is the command's execute function, named the way the modding
// community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsDualCasting on the calling reference (with the script locals as its parameter), says on the console
// whether the actor is dual casting when echo is on, and returns the answer.
bool Cmd_IsDualCasting_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(refObject);
    bool dualCasting = Script_IsDualCastingConditionFunction(params, scriptLocals, NULL, result);
    if (Script_m_bSystemOutput) {
        DAT_1458e0ae0->ConsoleLog_PrintLine("Actor %s dual casting.", dualCasting ? "is" : "is not");
    }
    return dualCasting;
}
}   // namespace f4m_14050c980

// @f4 0x14050ca80
// Script::CameraShakeFunction   tesscriptfunctions.cpp:22010
namespace f4m_14050ca90 {
struct SCRIPT_PARAMETER;
class ScriptLocals;
class TESObjectREFR;

// stand-in: OBJ_REFR (angle, then location, 16-byte slots)
struct OBJ_REFR {
    NiPoint3 angle;      // +0x0
    float unk0c;         // +0xc
    NiPoint3 location;   // +0x10
    float unk1c;         // +0x1c
    void* pObjectReference;  // +0x20
};

// stand-in: TESObjectREFR (only data is used here)
class TESObjectREFR {
public:
    uint8_t unk00;       // +0x0
    uint8_t unk1;
    uint8_t unk2;
    uint8_t unk3;
    uint32_t unk4;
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    OBJ_REFR data;       // +0xc0
};

extern TESObjectREFR* pPlayer;  // the player
extern float DAT_142c4b1a0;  // default shake strength
extern float DAT_142c48d60;  // 1.0f

void ShakeCamera(float afStrength, const NiPoint3& arPos, float afDuration, float afFrequency);

class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset,
        TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool CameraShakeFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
        TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x14050ca90
bool Script::CameraShakeFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    float fstrength = DAT_142c4b1a0;
    float fduration = 0.0f;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals,
            &fstrength, &fduration)) {
        if (!(fstrength >= 0.0f))
            fstrength = 0.0f;
        else if (fstrength > DAT_142c48d60)
            fstrength = DAT_142c48d60;

        NiPoint3 shakepos;
        if (apRefObject) {
            shakepos.x = apRefObject->data.location.x;
            shakepos.y = apRefObject->data.location.y;
            shakepos.z = apRefObject->data.location.z;
        } else {
            shakepos.x = pPlayer->data.location.x;
            shakepos.y = pPlayer->data.location.y;
            shakepos.z = pPlayer->data.location.z;
        }
        ShakeCamera(fstrength, shakepos, fduration, DAT_142c48d60);
        return true;
    }
    return false;
}
}   // namespace f4m_14050ca90

// @f4 0x14050cfd0
// Script::SetAllowFlyingFunction   tesscriptfunctions.cpp:22208
namespace f4m_14050cfe0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

class Actor;
class PlayerCharacter;
class TESObjectCELL;
class TESObjectREFR;

extern PlayerCharacter* pPlayer;  // the player

// The reference as an actor (form type 0x41), or NULL.
inline Actor* AsActor(TESObjectREFR* ref)
{
    return reinterpret_cast<const uint8_t*>(ref)[0x1A] == 0x41 ? reinterpret_cast<Actor*>(ref) : NULL;
}

// A 32-bit member of an object.
inline uint32_t& U32At(void* object, uint32_t offset)
{
    return *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + offset);
}

// Whether bit 11 (0x800) of a form's flags at +0x10 is set.
inline bool HasFormFlag800(void* form)
{
    return (U32At(form, 0x10) >> 11) & 1;
}

bool Actor_IsInActiveCombat(Actor* actor);                       // whether the actor is dead
TESObjectCELL* TESObjectREFR_GetWorldSpace(void* ref);                // the reference's parent cell
// Finds a landing marker for the actor near a position.
void* Actor_FindClosestLandingZone(Actor* actor, void* position, bool unk1, bool unk2);
// Starts the actor's landing at a marker (or by a procedural search when the marker is NULL).
void Actor_InitiateLandingPackage(Actor* actor, void* marker, bool proceduralSearch, uint32_t unk1, bool unk2, bool unk3);

// src: STRING "SetAllowFlying" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Allows (nonzero) or forbids the calling actor to fly (bit 0x100 of the flags at +0x134). When flying is forbidden
// while a live, loaded actor shares the player's cell, it first starts a landing at a marker near the player, or by a
// procedural search when the second argument allows it.
bool Cmd_SetAllowFlying_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t allow = 0;
    uint32_t allowProceduralSearch = 0;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &allow,
                      &allowProceduralSearch) && refObject) {
        Actor* actor = AsActor(refObject);
        if (actor) {
            if (allow > 0) {
                U32At(actor, 0x134) |= 0x100;
                if (Script_m_bSystemOutput) {
                    DAT_1458e0ae0->ConsoleLog_PrintLine("Actor is allowed to fly ");
                }
            } else {
                const uint32_t lifeState = (U32At(actor, 0x130) >> 14) & 7;
                if (lifeState != 0 && lifeState != 5 && !HasFormFlag800(actor) && !Actor_IsInActiveCombat(actor)) {
                    TESObjectCELL* cell = TESObjectREFR_GetWorldSpace(actor);
                    if (cell && cell == TESObjectREFR_GetWorldSpace(pPlayer)) {
                        void* marker = Actor_FindClosestLandingZone(actor, reinterpret_cast<char*>(pPlayer) + 0xD0, true, true);
                        const bool proceduralSearch = allowProceduralSearch > 0;
                        if (marker || proceduralSearch) {
                            Actor_InitiateLandingPackage(actor, marker, proceduralSearch, 0, false, false);
                        } else {
                            DAT_1458e0ae0->ConsoleLog_PrintLine("SetAllowFlying failed to initiate a landing request because no landing markers were found and a procedural search was not specified.");
                        }
                    }
                }
                U32At(actor, 0x134) &= ~0x100u;
                if (Script_m_bSystemOutput) {
                    DAT_1458e0ae0->ConsoleLog_PrintLine("Actor is not allowed to fly ");
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_14050cfe0

// @f4 0x14050d220
// Script::GetBribeAmountFunction   tesscriptfunctions.cpp:22307
namespace f4m_14050d230 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint32_t Actor_CalculateBribeAmount();           // the gold it takes to bribe the actor
};

const char* TESFullName_GetFullName(TESObjectREFR* ref);     // the name of a reference for console output

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetBribeAmount)
bool Cmd_GetBribeAmount_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    if (thisObj) {
        Actor* actor = thisObj->AsActor();
        if (actor) {
            result = (float)actor->Actor_CalculateBribeAmount();
            if (Script_m_bSystemOutput) {
                ConsoleLog* log = DAT_1458e0ae0;
                log->ConsoleLog_PrintLine("%s costs %0.2f to bribe", TESFullName_GetFullName(thisObj), result);
            }
        }
    }
    return true;
}
}   // namespace f4m_14050d230

// @f4 0x14050d3d0
// Script::ClearArrestStateFunction   tesscriptfunctions.cpp:22442
namespace f4m_14050d3e0 {
// Script_ClearArrestStateFunction: when the target reference is an actor whose AI process reports ready, resets
// that process, resets the actor and hands it to the manager. Always reports success.

class Actor;

class AIProcess
{
public:
    bool AIProcess_GetArrested();
    void AIProcess_SetArrested(int a_unk);
};

class TESObjectREFR
{
public:
    Actor* AsActor()
    {
        return formType == 0x41 ? reinterpret_cast<Actor*>(this) : 0;
    }

    unsigned char pad00[0x1a];
    unsigned char formType;
};

class Actor : public TESObjectREFR
{
public:
    void Actor_EvaluatePackage(int a_unk1, int a_unk2);

    unsigned char pad01b[0x2e5];
    AIProcess* currentProcess;
};

class ActorManager
{
public:
    void ProcessLists_StopCombatandAlarmonActor(Actor* a_actor, bool a_flag);
};

extern ActorManager* DAT_1458cee98;

bool Script_ClearArrestStateFunction(void* a_param1, void* a_param2, TESObjectREFR* a_ref)
{
    if (a_ref) {
        Actor* actor = a_ref->AsActor();
        if (actor) {
            AIProcess* process = actor->currentProcess;
            if (process && process->AIProcess_GetArrested()) {
                process->AIProcess_SetArrested(0);
                actor->Actor_EvaluatePackage(0, 0);
                DAT_1458cee98->ProcessLists_StopCombatandAlarmonActor(actor, true);
            }
        }
    }
    return true;
}
}   // namespace f4m_14050d3e0

// @f4 0x14050d460
// Script::SetActorHorseFunction   tesscriptfunctions.cpp:22480
namespace f4m_14050d470 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: ObjectRefHandle (a handle to a reference)
struct ObjectRefHandle {
    ObjectRefHandle() {}
    ObjectRefHandle(const ObjectRefHandle& other) : m_handle(other.m_handle) {}
    bool operator==(const ObjectRefHandle& other) const { return m_handle == other.m_handle; }

    ObjectRefHandle* BSPointerHandleManagerInterface_GetHandle(TESObjectREFR* ref);   // makes the handle of a reference

    uint32_t m_handle;                  // 00
};

// stand-in: the movement controller of an actor
struct ActorMover {
    void ExtraDataList_SetHorse(const ObjectRefHandle& horse);   // sets the horse the actor rides
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint8_t pad1b[0x100 - 0x1b];
    ActorMover* m_mover;                // 100
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetHorseActor)
bool Cmd_SetHorseActor_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESObjectREFR* horse = 0;
    Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &horse);
    if (thisObj) {
        Actor* actor = thisObj->AsActor();
        if (actor && horse) {
            Actor* horseActor = horse->AsActor();
            if (horseActor) {
                ActorMover* mover = actor->m_mover;
                ObjectRefHandle handle;
                mover->ExtraDataList_SetHorse(*handle.BSPointerHandleManagerInterface_GetHandle(horse));
                return true;
            }
        }
        return true;
    }
    return true;
}
}   // namespace f4m_14050d470

// @f4 0x14050d780
// Script::StopReferenceEffect   tesscriptfunctions.cpp:12891
namespace f4m_14050d790 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

class PlayerCharacter;
class BGSReferenceEffect;
class ProcessLists;

extern PlayerCharacter* pPlayer;  // the player
extern ProcessLists* DAT_1458cee98;     // the process lists, which play effect shaders and art on references

void ProcessLists_FinishModelEffect(ProcessLists* manager, TESObjectREFR* target, void* effectShader);  // stops an effect shader on a reference
void ProcessLists_FinishShaderEffect(ProcessLists* manager, TESObjectREFR* target, void* artObject);     // stops an art object on a reference
const char* TESObjectREFR_GetBaseFullName(TESObjectREFR* ref);                                 // a reference's display name, or NULL

// The base form class's virtual functions up to GetFormEditorID (slot 58, vtable offset 0x1D0); the earlier slots are
// not used here.
class TESFormVirtuals58 {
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
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual const char* GetFormEditorID();  // 58
};

// src: STRING "StopReferenceEffect" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Stops a reference effect's shader (+0x20) and art object (+0x28) on the calling reference (or the player) and, when
// console echo is on, reports it by the effect's editor ID.
bool Cmd_StopReferenceEffect_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                     TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                     ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    BGSReferenceEffect* effect = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &effect)) {
        return false;
    }
    if (!refObject) {
        refObject = reinterpret_cast<TESObjectREFR*>(pPlayer);
    }
    if (effect) {
        void* effectShader = *reinterpret_cast<void**>(reinterpret_cast<char*>(effect) + 0x20);
        void* artObject = *reinterpret_cast<void**>(reinterpret_cast<char*>(effect) + 0x28);
        if (effectShader) {
            ProcessLists_FinishModelEffect(DAT_1458cee98, refObject, effectShader);
        }
        if (artObject) {
            ProcessLists_FinishShaderEffect(DAT_1458cee98, refObject, artObject);
        }
        if (Script_m_bSystemOutput) {
            if (TESObjectREFR_GetBaseFullName(refObject)) {
                ConsoleLog* console = DAT_1458e0ae0;
                console->ConsoleLog_PrintLine("Visual effect %s has been removed from %s",
                                       reinterpret_cast<TESFormVirtuals58*>(effect)->GetFormEditorID(), TESObjectREFR_GetBaseFullName(refObject));
            } else {
                ConsoleLog* console = DAT_1458e0ae0;
                console->ConsoleLog_PrintLine("Visual effect %s has been removed from reference",
                                       reinterpret_cast<TESFormVirtuals58*>(effect)->GetFormEditorID());
            }
        }
    }
    return true;
}
}   // namespace f4m_14050d790

// @f4 0x14050d8d0
// Script::PlayShaderParticleGeometry   tesscriptfunctions.cpp:22516
namespace f4m_14050d8e0 {
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class BGSShaderParticleGeometryData : public TESForm {
};

void BSTempEffectSPG_FadeInSPG(BGSShaderParticleGeometryData* data, float seconds);  // plays the shader particle geometry effect

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "PlayShaderParticleGeometry" (short name "pspg"), opcode 0x129c; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Plays the given shader particle geometry over the given time; other form types are ignored.
bool Cmd_PlayShaderParticleGeometry_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                            TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                            ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* form = NULL;
    float seconds = 0.0f;
    Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &form, &seconds);
    if (form && form->cFormType == 0x3B) {
        BSTempEffectSPG_FadeInSPG(static_cast<BGSShaderParticleGeometryData*>(form), seconds);
    }
    return true;
}
}   // namespace f4m_14050d8e0

// @f4 0x14050d950
// Script::StopShaderParticleGeometry   tesscriptfunctions.cpp:22551
namespace f4m_14050d960 {
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class BGSShaderParticleGeometryData : public TESForm {
};

void BSTempEffectSPG_FadeOutSPG(BGSShaderParticleGeometryData* data, float seconds);  // stops the shader particle geometry effect

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "StopShaderParticleGeometry" (short name "sspg"), opcode 0x129d; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Stops the given shader particle geometry over the given time; other form types are ignored.
bool Cmd_StopShaderParticleGeometry_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                            TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                            ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* form = NULL;
    float seconds = 0.0f;
    Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &form, &seconds);
    if (form && form->cFormType == 0x3B) {
        BSTempEffectSPG_FadeOutSPG(static_cast<BGSShaderParticleGeometryData*>(form), seconds);
    }
    return true;
}
}   // namespace f4m_14050d960

// @f4 0x14050da70
// Script::GetCombatStateFunction   tesscriptfunctions.cpp:22639
namespace f4m_14050da80 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The GetCombatState condition, evaluated into result.
bool Script_GetCombatStateConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetCombatState" (reference function), opcode 0x1143; this is the command's execute function, named
// the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates GetCombatState on the calling reference, prints the result when console echo is on, and returns its status.
bool Cmd_GetCombatState_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(refObject);
    bool evaluated = Script_GetCombatStateConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        DAT_1458e0ae0->ConsoleLog_PrintLine("The actor's combat state: %0.2f", result);
    }
    return evaluated;
}
}   // namespace f4m_14050da80

// @f4 0x14050db00
// Script::IsAttackingFunction   tesscriptfunctions.cpp:22666
namespace f4m_14050db10 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The IsAttacking condition, evaluated into result.
bool Script_IsAttackingConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsAttacking", opcode 0x12a0; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsAttacking on the calling reference and, when console echo is on, prints the result; returns the condition's status.
bool Cmd_IsAttacking_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                             TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                             uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(refObject);
    bool evaluated = Script_IsAttackingConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        DAT_1458e0ae0->ConsoleLog_PrintLine("IsAttacking >> %0.2f", result);
    }
    return evaluated;
}
}   // namespace f4m_14050db10

// @f4 0x14050db90
// Script::IsPowerAttackingFunction   tesscriptfunctions.cpp:22693
namespace f4m_14050dba0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The IsPowerAttacking condition, evaluated into result.
bool Script_IsPowerAttackingConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsPowerAttacking", opcode 0x12a1; this is the command's execute function, named the way the modding
// community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsPowerAttacking on the calling reference and, when console echo is on, prints the result; returns the condition's status.
bool Cmd_IsPowerAttacking_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(refObject);
    bool evaluated = Script_IsPowerAttackingConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        DAT_1458e0ae0->ConsoleLog_PrintLine("IsPowerAttacking >> %0.2f", result);
    }
    return evaluated;
}
}   // namespace f4m_14050dba0

// @f4 0x14050dc20
// Script::IsMeleeAttackingFunction   tesscriptfunctions.cpp:22720
namespace f4m_14050dc30 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The IsMeleeAttacking condition, evaluated into result.
bool Script_IsMeleeAttackingConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsMeleeAttacking", opcode 0x131b; this is the command's execute function, named the way the modding
// community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsMeleeAttacking on the calling reference and, when console echo is on, prints the result; returns the condition's status.
bool Cmd_IsMeleeAttacking_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(refObject);
    bool evaluated = Script_IsMeleeAttackingConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        DAT_1458e0ae0->ConsoleLog_PrintLine("IsMeleeAttacking >> %0.2f", result);
    }
    return evaluated;
}
}   // namespace f4m_14050dc30

// @f4 0x14050dcb0
// Script::IsLastHostileActorFunction   tesscriptfunctions.cpp:22748
namespace f4m_14050dcc0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The IsLastHostileActor condition, evaluated into result.
bool Script_IsLastHostileActorConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsLastHostileActor", opcode 0x12a2; this is the command's execute function, named the way the modding
// community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsLastHostileActor on the calling reference and, when console echo is on, prints the result; returns the condition's status.
bool Cmd_IsLastHostileActor_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                    TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                    ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(refObject);
    bool evaluated = Script_IsLastHostileActorConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        DAT_1458e0ae0->ConsoleLog_PrintLine("IsLastHostileActor >> %0.2f", result);
    }
    return evaluated;
}
}   // namespace f4m_14050dcc0

// @f4 0x14050dd40
// Script::ShouldAttackKillFunction   tesscriptfunctions.cpp:22775
namespace f4m_14050dd50 {
class TESObjectREFR;
class Actor;

// src: PDB 1.10.155
struct ConditionCheckParams
{
    TESObjectREFR* pActionRef;
    TESObjectREFR* pTargetRef;
    const void* pScopeQuest;
    const void* pScopeEvent;
    void* pScopeActor;
    const void* pRunningPackageData;
    void* pObjectTemplateItem;
    const void* pExtraForms[5];
    uint32_t uiExtraFormCount;
    bool bOutDispFailure;

    explicit ConditionCheckParams(TESObjectREFR* apSubject);
};

// src: PDB 1.10.155
class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParamInfo, const char* apScriptData,
        uint32_t& arOpcodeOffset, TESObjectREFR* apThisObj, TESObjectREFR* apContainingObj,
        Script* apScriptObj, ScriptLocals* apLocals, ...);
    static bool ShouldAttackKillConditionFunction(ConditionCheckParams& arParams, void* apTarget,
        void* apUnk, float& arResult);
    static bool ShouldAttackKillFunction(const SCRIPT_PARAMETER* apParamInfo, const char* apScriptData,
        TESObjectREFR* apThisObj, TESObjectREFR* apContainingObj, Script* apScriptObj,
        ScriptLocals* apLocals, float& arResult, uint32_t& arOpcodeOffset);
};

// ConsoleLog singleton.
extern ConsoleLog* DAT_1458e0ae0;

// Per-thread switch that mirrors condition results to the console.
extern __declspec(thread) char Script_m_bSystemOutput;

// src: PC_PDB_2019 0x14050dd50
bool Script::ShouldAttackKillFunction(const SCRIPT_PARAMETER* apParamInfo, const char* apScriptData,
    TESObjectREFR* apThisObj, TESObjectREFR* apContainingObj, Script* apScriptObj,
    ScriptLocals* apLocals, float& arResult, uint32_t& arOpcodeOffset)
{
    Actor* ptarget = nullptr;
    bool result = ParseParameters(apParamInfo, apScriptData, arOpcodeOffset, apThisObj,
        apContainingObj, apScriptObj, apLocals, &ptarget);
    if (!result)
        return result;

    ConditionCheckParams kdata(apThisObj);
    result = ShouldAttackKillConditionFunction(kdata, ptarget, nullptr, arResult);
    if (Script_m_bSystemOutput != 0)
    {
        DAT_1458e0ae0->PrintLine("ShouldAttackKill >> %0.2f", (double)arResult);
        return result;
    }
    return result;
}
}   // namespace f4m_14050dd50

// @f4 0x14050e110
// Script::PlayImpactEffectFunction   tesscriptfunctions.cpp:22901
namespace f4m_14050e120 {
class BGSImpactManager;
class ConsoleLog;
class NiPoint3A;
class Script;
class ScriptLocals;
class TESObjectCELL;
class TESObjectREFR;
class bhkWorld;
struct SCRIPT_PARAMETER;

class TESObjectCELL {
public:
  bhkWorld *GetHavokWorld();
};
class BGSImpactManager {
public:
  bool PlayImpactEffect(class TESObjectREFR *apRefObject, char const *apString,
                        char const *apNodeString,
                        class NiPoint3A const &aPickDir, float afPickLength,
                        bool abApplyNodeRotation, bool abUseNodeLocalRotation);
};
class ConsoleLog {
public:
  void PrintLine(const char *, ...);
};
class TESObjectREFR {
public:
  char formAndReferenceData[0xb8];
  TESObjectCELL *parentCell;
};
class __declspec(align(16)) NiPoint3A {
public:
  float x, y, z;
};
extern NiPoint3 WorldUpS;
extern float DAT_142c4b1dc;
extern const char DAT_142c9b9e0[];
extern BGSImpactManager *DAT_1459da120;
extern ConsoleLog *DAT_1458e0ae0;
extern __declspec(thread) bool Script_m_bSystemOutput;
class Script {
public:
  static bool ParseParameters(const SCRIPT_PARAMETER *params,
                              const char *compiled, unsigned &offset,
                              TESObjectREFR *reference,
                              TESObjectREFR *container, Script *script,
                              ScriptLocals *locals, ...);
  static bool PlayImpactEffectFunction(
      const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
      TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
      ScriptLocals *apScriptLocals, float &arReturnValue, unsigned &arOffset);
};

// src: PC_PDB_2019 0x14050e120
bool Script::PlayImpactEffectFunction(
    const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
    TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
    ScriptLocals *apScriptLocals, float &arReturnValue, unsigned &arOffset) {
  char pstring[260];
  char pnodeString[128] = "";
  NiPoint3 pickDir = {-WorldUpS.x, -WorldUpS.y, -WorldUpS.z};
  float fpickLength = DAT_142c4b1dc;
  unsigned uiapplyNodeRotation = 0, uiuseNodeLocalRotation = 0;
  bool result;
  if (ParseParameters(apParameters, apCompiledParams, arOffset, apRefObject,
                      apContainer, apScript, apScriptLocals, pstring,
                      pnodeString, &pickDir.x, &pickDir.y, &pickDir.z,
                      &fpickLength, &uiapplyNodeRotation,
                      &uiuseNodeLocalRotation)) {
    if (apRefObject && apRefObject->parentCell &&
        apRefObject->parentCell->GetHavokWorld()) {
      NiPoint3A dir = {pickDir.x, pickDir.y, pickDir.z};
      const bool applyRotation = uiapplyNodeRotation != 0;
      const bool localRotation = uiuseNodeLocalRotation != 0;
      result = DAT_1459da120->PlayImpactEffect(apRefObject, pstring,
                                               pnodeString, dir, fpickLength,
                                               applyRotation, localRotation);
      if (!result && Script_m_bSystemOutput)
        DAT_1458e0ae0->PrintLine("Unable to play the impact effect.");
    } else {
      result = false;
      if (Script_m_bSystemOutput)
        DAT_1458e0ae0->PrintLine(DAT_142c9b9e0);
    }
  } else {
    result = false;
    if (Script_m_bSystemOutput)
      DAT_1458e0ae0->PrintLine("Failed to extract the parameters.");
  }
  return result;
}
}   // namespace f4m_14050e120

// @f4 0x14050e370
// Script::SendStealAlarmFunction   tesscriptfunctions.cpp:22958
namespace f4m_14050e380 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

class ExtraDataList;
class TESForm;

// Shared, reference-counted instance data of an object (count at +8); the last release deletes it.
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();

    volatile long refCount;  // 08
};

// An object together with its instance data, holding a reference on the data.
class BGSObjectInstance {
public:
    BGSObjectInstance* BGSObjectInstance_ctor(TESForm* object, TBO_InstanceData* instanceData);  // constructor

    TESForm* object;                  // 00
    TBO_InstanceData* instanceData;   // 08
};

// Drops one reference on instance data, deleting it with the last one.
inline void ReleaseInstanceData(TBO_InstanceData* instanceData)
{
    if (instanceData && _InterlockedDecrement(&instanceData->refCount) == 0) {
        delete instanceData;
    }
}

TBO_InstanceData* ExtraDataList_GetInstanceData(ExtraDataList* extraList);  // the reference's instance data
int16_t ExtraDataList_GetCount(ExtraDataList* extraList);            // the reference's item count
// Raises a steal alarm against the thief for an item reference.
void Actor_StealAlarm(TESObjectREFR* thief, TESObjectREFR* item, BGSObjectInstance* instance, int32_t count, uint32_t unk1,
                   void* unk2, bool unk3);

// src: STRING "SendStealAlarm" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Raises a steal alarm for the calling item reference against the given actor. It returns whether the argument parsed,
// but goes on either way.
bool Cmd_SendStealAlarm_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    bool parsed = true;
    TESObjectREFR* thief = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &thief)) {
        parsed = false;
    }
    if (refObject && thief) {
        ExtraDataList* extraList = *reinterpret_cast<ExtraDataList**>(reinterpret_cast<char*>(refObject) + 0x100);
        TESForm* baseObject = *reinterpret_cast<TESForm**>(reinterpret_cast<char*>(refObject) + 0xE0);
        BGSObjectInstance instance;
        instance.BGSObjectInstance_ctor(baseObject, ExtraDataList_GetInstanceData(extraList));
        Actor_StealAlarm(thief, refObject, &instance,
                      ExtraDataList_GetCount(*reinterpret_cast<ExtraDataList**>(reinterpret_cast<char*>(refObject) + 0x100)), 0,
                      NULL, true);
        if (Script_m_bSystemOutput) {
            DAT_1458e0ae0->ConsoleLog_PrintLine("steal alarm sent ");
        }
        ReleaseInstanceData(instance.instanceData);
    }
    return parsed;
}
}   // namespace f4m_14050e380

// @f4 0x14050e4a0
// Script::GetActivationHeightFunction   tesscriptfunctions.cpp:22992
namespace f4m_14050e4b0 {
struct FUN_14050e4b0_Form {
    char unknown0[0x1a];
    uint8_t formType;
};

struct FUN_14050e4b0_Query {
    char data[0x70];
};

void ConditionCheckParams_ctor(FUN_14050e4b0_Query* query, FUN_14050e4b0_Form* reference);
bool Script_GetActivationHeightConditionFunction(FUN_14050e4b0_Query* query, int first, int second, float* result);
void ConsoleLog_PrintLine(void* console, const char* format, ...);

extern void* DAT_1458e0ae0;
extern __declspec(thread) bool Script_m_bSystemOutput;

// GetActivationHeight: measures the reference's activation height into the result and echoes it when console echo is on.
bool Script_GetActivationHeightFunction(void* machine, uint32_t stackId, FUN_14050e4b0_Form* form, void* unused, void* unused2, void* unused3, float* result)
{
    bool found = false;
    if (form) {
        FUN_14050e4b0_Form* reference = form->formType == 0x41 ? form : 0;
        if (reference) {
            FUN_14050e4b0_Query query;
            ConditionCheckParams_ctor(&query, form);
            found = Script_GetActivationHeightConditionFunction(&query, 0, 0, result);
            if (Script_m_bSystemOutput) {
                ConsoleLog_PrintLine(DAT_1458e0ae0, "GetActivationHeight >> %0.2f", (double)*result);
            }
        }
    }
    return found;
}
}   // namespace f4m_14050e4b0

// @f4 0x14050e560
// Script::KnockAreaEffectFunction   tesscriptfunctions.cpp:23022
namespace f4m_14050e570 {
// src: PC_PDB_2019 0x14050e570
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;

class Script
{
public:
    static bool KnockAreaEffectFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                        TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                        ScriptLocals* apScriptLocals, float& arReturnValue, unsigned int& arOffset);

    // src: PC_PDB_2019 0x1404e37d0
    static bool ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, unsigned int& offset,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* scriptLocals, ...);
};

// src: PC_PDB_2019 0x140d1ae30
class BGSImpactManager
{
public:
    void KnockAreaEffect(TESObjectREFR* reference, float magnitude, float radius);
};

// src: PC_PDB_2019 0x141262e90
class ConsoleLog
{
public:
    void PrintLine(const char* format, ...);
};

extern BGSImpactManager* DAT_1459da120;  // src: PC_PDB_2019 singleton pointer
extern ConsoleLog* DAT_1458e0ae0;        // src: PC_PDB_2019 singleton pointer

// src: reasoned name from the per-thread console logging condition
extern __declspec(thread) bool Script_m_bSystemOutput;

// src: PC_PDB_2019 0x14050e570
bool Script::KnockAreaEffectFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                     TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                     ScriptLocals* apScriptLocals, float&, unsigned int& arOffset)
{
    float fmagnitude = 0.0f;
    float fradius = 0.0f;
    // Q14: Start from the success status and record each failure before reporting it.
    bool succeeded = true;
    if (ParseParameters(apParameters, apCompiledParams, arOffset, apRefObject, apContainer, apScript,
                        apScriptLocals, &fmagnitude, &fradius)) {
        if (apRefObject) {
            DAT_1459da120->KnockAreaEffect(apRefObject, fmagnitude, fradius);
        } else {
            succeeded = false;
            if (Script_m_bSystemOutput) {
                DAT_1458e0ae0->PrintLine("Unable to find the reference.");
            }
        }
    } else {
        succeeded = false;
        if (Script_m_bSystemOutput) {
            DAT_1458e0ae0->PrintLine("Failed to extract the parameters.");
        }
    }
    return succeeded;
}
}   // namespace f4m_14050e570

// @f4 0x14050e880
// Script::IsCloserToAThanBFunction   tesscriptfunctions.cpp:23590
namespace f4m_14050e890 {
struct QueryResult {
    uint8_t unk00[0x70];
};

bool Script_ParseParameters(void* a, void* b, void* h, void* c, void* d, void* e, void* f, void** first, void** second);
void ConditionCheckParams_ctor(QueryResult* result, void* c);
bool Script_IsCloserToAThanBConditionFunction(QueryResult* result, void* first, void* second, void* g);

// Runs the query unless the quick check handles it.
bool Script_IsCloserToAThanBFunction(void* a, void* b, void* c, void* d, void* e, void* f, void* g, void* h) {
    void* first;
    void* second;
    if (!Script_ParseParameters(a, b, h, c, d, e, f, &first, &second)) {
        QueryResult result;
        ConditionCheckParams_ctor(&result, c);
        return Script_IsCloserToAThanBConditionFunction(&result, first, second, g);
    }
    return false;
}
}   // namespace f4m_14050e890

// @f4 0x14050e920
// Script::LevelMinusPCLevelFunction   tesscriptfunctions.cpp:23622
namespace f4m_14050e930 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The LevelMinusPCLevel condition, evaluated into result.
bool Script_LevelMinusPCLevelConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "LevelMinusPCLevel", opcode 0x1242; this is the command's execute function, named the way the modding
// community
// names command handlers (Cmd_<command>_Execute).
// Evaluates LevelMinusPCLevel on the calling reference and, when console echo is on, prints the result; returns the condition's status.
bool Cmd_LevelMinusPCLevel_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(refObject);
    bool evaluated = Script_LevelMinusPCLevelConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        DAT_1458e0ae0->ConsoleLog_PrintLine("LevelMinusPCLevel >> %0.2f", result);
    }
    return evaluated;
}
}   // namespace f4m_14050e930

// @f4 0x14050e9b0
// Script::IsProtectedFunction   tesscriptfunctions.cpp:23724
namespace f4m_14050e9c0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The IsProtected condition, evaluated into result.
bool Script_IsProtectedConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsProtected", opcode 0x11dc; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsProtected on the calling reference and, when console echo is on, prints the result.
bool Cmd_IsProtected_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                             TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                             uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(refObject);
    Script_IsProtectedConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        DAT_1458e0ae0->ConsoleLog_PrintLine("IsProtected >> %0.2f", result);
    }
    return true;
}
}   // namespace f4m_14050e9c0

// @f4 0x14050ec10
// Script::MountActorFunction   tesscriptfunctions.cpp:24385
namespace f4m_14050ec20 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

class Actor;

bool Actor_InitiateMountPackage(Actor* rider, Actor* mount);  // puts the rider on the mount; false when that fails

// The reference as an actor (form type 0x41), or NULL.
inline Actor* AsActor(TESObjectREFR* ref)
{
    return reinterpret_cast<const uint8_t*>(ref)[0x1A] == 0x41 ? reinterpret_cast<Actor*>(ref) : NULL;
}

// Whether an actor can carry a rider: bit 1 of its flags at +0x43C.
inline bool CanBeMounted(const Actor* actor)
{
    return (*reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(actor) + 0x43C) >> 1) & 1;
}

// src: STRING "MountActor" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Mounts the calling actor on the actor given as the argument, when that actor can be mounted (bit 1 of the flags at
// +0x43C), and reports on the console why it could not.
bool Cmd_MountActor_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                            TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                            ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    bool mounted = true;
    TESObjectREFR* target = NULL;
    Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &target);
    if (refObject && target && refObject != target) {
        Actor* rider = AsActor(refObject);
        Actor* mount = AsActor(target);
        if (rider && mount) {
            if (CanBeMounted(mount)) {
                mounted = Actor_InitiateMountPackage(rider, mount);
            } else if (Script_m_bSystemOutput) {
                DAT_1458e0ae0->ConsoleLog_PrintLine("The target does not support mounting.");
            }
        } else if (Script_m_bSystemOutput) {
            DAT_1458e0ae0->ConsoleLog_PrintLine("Two actors are required.");
        }
    } else if (Script_m_bSystemOutput) {
        DAT_1458e0ae0->ConsoleLog_PrintLine("Two actors are required.");
    }
    if (Script_m_bSystemOutput && !mounted) {
        DAT_1458e0ae0->ConsoleLog_PrintLine("The actor mount failed.");
    }
    return mounted;
}
}   // namespace f4m_14050ec20

// @f4 0x14050ed60
// Script::DismountActorFunction   tesscriptfunctions.cpp:24442
namespace f4m_14050ed70 {
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class TESFaction;

class Actor : public TESObjectREFR {
public:
    void Actor_SetCrimeTrackingFaction(TESFaction* faction);         // sets the actor's crime faction
    void Actor_SetCommandState(bool commandable, bool unk);  // sets whether the actor accepts commands
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes command results to the console

bool Actor_IsOnMount(Actor* actor);  // whether the actor is mounted
bool Actor_InitiateDismountPackage(Actor* actor);  // dismounts the actor

// src: STRING "DismountActor" (reference function), opcode 0x12dd; this is the command's execute function, named the
// way the modding community names command handlers (Cmd_<command>_Execute).
// Dismounts the calling actor; with console echo on, explains why nothing happened or that the dismount failed.
bool Cmd_DismountActor_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                               TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                               uint32_t& offset)
{
    bool succeeded = true;
    Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals);
    if (refObject) {
        Actor* actor = refObject->cFormType == 0x41 ? static_cast<Actor*>(refObject) : NULL;
        if (actor) {
            if (Actor_IsOnMount(actor)) {
                succeeded = Actor_InitiateDismountPackage(actor);
            } else if (Script_m_bSystemOutput) {
                DAT_1458e0ae0->ConsoleLog_PrintLine("The actor is not mounted.");
            }
        } else if (Script_m_bSystemOutput) {
            DAT_1458e0ae0->ConsoleLog_PrintLine("The reference must be an actor.");
        }
    } else if (Script_m_bSystemOutput) {
        DAT_1458e0ae0->ConsoleLog_PrintLine("A reference is required.");
    }
    if (Script_m_bSystemOutput && !succeeded) {
        DAT_1458e0ae0->ConsoleLog_PrintLine("The actor dismount failed.");
    }
    return succeeded;
}
}   // namespace f4m_14050ed70

// @f4 0x14050f3a0
// Script::GetSceneActionPercentFunction   tesscriptfunctions.cpp:25198
namespace f4m_14050f3b0 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;

// stand-in: TESForm (only the form id is used here)
class TESForm {
public:
    void* m_vtable;                     // 00
    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;                  // 14
};

class BGSScene : public TESForm {};

// stand-in: what a condition function is evaluated on
struct ConditionCheckParams {
    void ConditionCheckParams_ctor(TESObjectREFR* subject);     // the constructor: subject reference, no target

    uint8_t data[0x70];
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool Script_GetSceneActionPercentConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);  // the condition

// src: string in the executable (console command table: GetSceneActionPercent)
bool Cmd_GetSceneActionPercent_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    BGSScene* scene = 0;
    uint32_t actionIndex = 0;
    if (Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &scene,
            &actionIndex)) {
        ConditionCheckParams params;
        params.ConditionCheckParams_ctor(thisObj);
        return Script_GetSceneActionPercentConditionFunction(params, (void*)(uintptr_t)(scene ? scene->m_formID : 0), (void*)(uintptr_t)actionIndex, result);
    }
    return false;
}
}   // namespace f4m_14050f3b0

// @f4 0x14050fb90
// Script::TanFunction   tesscriptfunctions.cpp:16948
namespace f4m_14050fba0 {
struct SCRIPT_PARAMETER; // src: PDB 1.10.155
struct TESObjectREFR; // src: PDB 1.10.155
struct Script; // src: PDB 1.10.155
struct ScriptLocals; // src: PDB 1.10.155

bool __fastcall Script_ParseParameters(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
    unsigned int *auiOffset, TESObjectREFR *apRefObject, TESObjectREFR *apContainer,
    Script *apScript, ScriptLocals *apScriptLocals, float *afValue, int *barc);
float __fastcall atanf(float farg);
float __fastcall tanf(float farg);
extern float RAD_TO_DEG;
extern float DEG_TO_RAD;

bool __fastcall Script_TanFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
    TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
    ScriptLocals *apScriptLocals, float *afReturnValue, unsigned int *auiOffset)
{
    int barc = 0;
    float farg = 0.0f;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer,
                       apScript, apScriptLocals, &farg, &barc))
        return false;
    if (barc != 0)
        *afReturnValue = atanf(farg) * RAD_TO_DEG;
    else
        *afReturnValue = tanf(DEG_TO_RAD * farg);
    return true;
}
}   // namespace f4m_14050fba0

// @f4 0x1405106f0
// Script::GetInCurrentLocAliasFunction   tesscriptfunctions.cpp:18466
namespace f4m_140510700 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetInCurrentLocationAlias condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetInCurrentLocAliasConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetInCurrentLocationAlias" (reference function), opcode 0x1168; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (QuestAlias) and evaluates GetInCurrentLocationAlias on the calling reference with them.
bool Cmd_GetInCurrentLocationAlias_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                           TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                           ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t first = 0xFFFFFFFF;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(refObject);
    return Script_GetInCurrentLocAliasConditionFunction(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), NULL, result);
}
}   // namespace f4m_140510700

// @f4 0x140510780
// Script::GetIsAliasRefFunction   tesscriptfunctions.cpp:18398
namespace f4m_140510790 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetIsAliasRef condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetIsAliasRefConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetIsAliasRef" (reference function), opcode 0x1236; this is the command's execute function, named the
// way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (QuestAlias) and evaluates GetIsAliasRef on the calling reference with them.
bool Cmd_GetIsAliasRef_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t first = 0xFFFFFFFF;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(refObject);
    return Script_GetIsAliasRefConditionFunction(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), NULL, result);
}
}   // namespace f4m_140510790

// @f4 0x140510810
// Script::GetInAliasLocFunction   tesscriptfunctions.cpp:18432
namespace f4m_140510820 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetIsEditorLocationAlias condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetInAliasLocConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetIsEditorLocationAlias" (reference function), opcode 0x1237; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (QuestAlias) and evaluates GetIsEditorLocationAlias on the calling reference with them.
bool Cmd_GetIsEditorLocationAlias_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                          TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                          ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t first = 0xFFFFFFFF;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(refObject);
    return Script_GetInAliasLocConditionFunction(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), NULL, result);
}
}   // namespace f4m_140510820

// @f4 0x140510940
// Script::IsInSameLocAsRefAliasFunction   tesscriptfunctions.cpp:18535
namespace f4m_140510950 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The HasSameEditorLocationAsRefAlias condition, evaluated into result with the parsed arguments as its parameters.
bool Script_IsInSameLocAsRefAliasConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "HasSameEditorLocationAsRefAlias" (reference function), opcode 0x10b5; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (QuestAlias, optional Keyword) and evaluates HasSameEditorLocationAsRefAlias on the calling
// reference with them.
bool Cmd_HasSameEditorLocationAsRefAlias_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                                 TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                                 ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t first = 0;
    TESForm* second = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first, &second)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(refObject);
    return Script_IsInSameLocAsRefAliasConditionFunction(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), second, result);
}
}   // namespace f4m_140510950

// @f4 0x140510a80
// Script::IsInSameCurrLocAsRefAliasFunction   tesscriptfunctions.cpp:18605
namespace f4m_140510a90 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The IsInSameCurrentLocationAsRefAlias condition, evaluated into result with the parsed arguments as its parameters.
bool Script_IsInSameCurrLocAsRefAliasConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsInSameCurrentLocationAsRefAlias" (reference function), opcode 0x125c; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (QuestAlias, optional Keyword) and evaluates IsInSameCurrentLocationAsRefAlias on the calling
// reference with them.
bool Cmd_IsInSameCurrentLocationAsRefAlias_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t first = 0;
    TESForm* second = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first, &second)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(refObject);
    return Script_IsInSameCurrLocAsRefAliasConditionFunction(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), second, result);
}
}   // namespace f4m_140510a90

// @f4 0x140510b20
// Script::LocAliasIsLocationFunction   tesscriptfunctions.cpp:18889
namespace f4m_140510b30 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class BGSLocation;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The LocationAliasIsLocation condition, evaluated into result with the parsed arguments as its parameters.
bool Script_LocAliasIsLocationConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "LocationAliasIsLocation", opcode 0x125d; this is the command's execute function, named the way the
// modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (QuestAlias, Location) and evaluates LocationAliasIsLocation on the calling reference with them.
bool Cmd_LocationAliasIsLocation_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                         TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                         ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t first = 0;
    BGSLocation* second = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first, &second)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(refObject);
    return Script_LocAliasIsLocationConditionFunction(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), second, result);
}
}   // namespace f4m_140510b30

// @f4 0x140510e40
// Script::GetKeywordDataForLocAliasFunction   tesscriptfunctions.cpp:19048
namespace f4m_140510e50 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetKeywordDataForAlias condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetKeywordDataForLocAliasConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetKeywordDataForAlias", opcode 0x1260; this is the command's execute function, named the way the
// modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (QuestAlias, Keyword) and evaluates GetKeywordDataForAlias on the calling reference with them.
bool Cmd_GetKeywordDataForAlias_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                        TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                        ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t first = 0;
    TESForm* second = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first, &second)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(refObject);
    return Script_GetKeywordDataForLocAliasConditionFunction(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), second, result);
}
}   // namespace f4m_140510e50

// @f4 0x140510fa0
// Script::LocAliasHasKeywordFunction   tesscriptfunctions.cpp:18640
namespace f4m_140510fb0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The LocationAliasHasKeyword condition, evaluated into result with the parsed arguments as its parameters.
bool Script_LocAliasHasKeywordConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "LocationAliasHasKeyword", opcode 0x1262; this is the command's execute function, named the way the
// modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (QuestAlias, Keyword) and evaluates LocationAliasHasKeyword on the calling reference with them.
bool Cmd_LocationAliasHasKeyword_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                         TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                         ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t first = 0;
    TESForm* second = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first, &second)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(refObject);
    return Script_LocAliasHasKeywordConditionFunction(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), second, result);
}
}   // namespace f4m_140510fb0

// @f4 0x140511040
// Script::IsFurnitureEntryTypeFunction   tesscriptfunctions.cpp:18679
namespace f4m_140511050 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;

// stand-in: what a condition function is evaluated on
struct ConditionCheckParams {
    void ConditionCheckParams_ctor(TESObjectREFR* subject);     // the constructor: subject reference, no target
    void ConditionCheckParams_ctor_2();                           // the constructor: no subject or target

    uint8_t data[0x70];
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool Script_IsFurnitureEntryTypeConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);   // the condition (IsFurnitureEntryType)

// src: string in the executable (console command table: IsFurnitureEntryType)
bool Cmd_IsFurnitureEntryType_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    uint32_t type = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &type))
        return false;
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(thisObj);
    return Script_IsFurnitureEntryTypeConditionFunction(params, (void*)(uintptr_t)type, 0, result);
}
}   // namespace f4m_140511050

// @f4 0x1405110d0
// Script::IsFurnitureExitTypeFunction   tesscriptfunctions.cpp:18718
namespace f4m_1405110e0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The IsFurnitureExitType condition, evaluated into result with the parsed arguments as its parameters.
bool Script_IsFurnitureExitTypeConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsFurnitureExitType" (reference function), opcode 0x127d; this is the command's execute function,
// named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Furniture Entry Type) and evaluates IsFurnitureExitType on the calling reference with them.
bool Cmd_IsFurnitureExitType_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                     TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                     ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t first = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(refObject);
    return Script_IsFurnitureExitTypeConditionFunction(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), NULL, result);
}
}   // namespace f4m_1405110e0

// @f4 0x140511490
// Script::GetIsNullPackageDataFunction   tesscriptfunctions.cpp:21359
namespace f4m_1405114a0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The IsNullPackageData condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetIsNullPackageDataConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsNullPackageData" (reference function), opcode 0x1263; this is the command's execute function, named
// the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (PackageData (Possibly Null)) and evaluates IsNullPackageData on the calling reference with them.
bool Cmd_IsNullPackageData_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint8_t first = 0xFF;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(refObject);
    return Script_GetIsNullPackageDataConditionFunction(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), NULL, result);
}
}   // namespace f4m_1405114a0

// @f4 0x140511520
// Script::GetNumericPackageDataFunction   tesscriptfunctions.cpp:21397
namespace f4m_140511530 {
struct QueryContext;
struct QuerySource;
struct QuerySubject;
struct QueryArgA;
struct QueryArgB;
struct QueryArgC;
struct QueryTarget;
struct QueryFilter;

// Description built from the subject and passed on with the query's level.
struct SubjectDescription
{
    uint64_t fields[0xe];
};

bool Script_ParseParameters(QueryContext* context, QuerySource* source, QueryFilter* filter, QuerySubject* subject,
                   QueryArgA* argA, QueryArgB* argB, QueryArgC* argC, uint8_t* level);
void ConditionCheckParams_ctor(SubjectDescription* description, QuerySubject* subject);
bool Script_GetNumericPackageDataConditionFunction(SubjectDescription* description, uint32_t level, int flags, QueryTarget* target);

// Runs the query and, when it succeeds, reports the subject with the level it found.
bool Script_GetNumericPackageDataFunction(QueryContext* context, QuerySource* source, QuerySubject* subject, QueryArgA* argA,
                   QueryArgB* argB, QueryArgC* argC, QueryTarget* target, QueryFilter* filter)
{
    uint8_t level = 0xff;
    if (!Script_ParseParameters(context, source, filter, subject, argA, argB, argC, &level))
        return false;
    SubjectDescription description;
    ConditionCheckParams_ctor(&description, subject);
    return Script_GetNumericPackageDataConditionFunction(&description, level, 0, target);
}
}   // namespace f4m_140511530

// @f4 0x1405115b0
// Script::GetWithinPackageLocationFunction   tesscriptfunctions.cpp:21435
namespace f4m_1405115c0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetWithinPackageLocation condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetWithinPackageLocationConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetWithinPackageLocation" (reference function), opcode 0x1145; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (PackageData (Location)) and evaluates GetWithinPackageLocation on the calling reference with
// them.
bool Cmd_GetWithinPackageLocation_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                          TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                          ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint8_t first = 0xFF;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(refObject);
    return Script_GetWithinPackageLocationConditionFunction(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), NULL, result);
}
}   // namespace f4m_1405115c0

// @f4 0x140511640
// Script::AddFormToFormListFunction   tesscriptfunctions.cpp:23135
namespace f4m_140511650 {
class TESObjectREFR;
class Script;
class ScriptLocals;
class TESForm;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

void BGSListForm_AddScriptAddedForm(TESForm* formList, TESForm* form);  // adds a form to a form list (as a script addition)

// The base form class's virtual functions up to GetFormEditorID (slot 58, vtable offset 0x1D0); the earlier slots are
// not used here.
class TESFormVirtuals58 {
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
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual const char* GetFormEditorID();  // 58
};

// src: STRING "AddFormToFormList" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Adds a form to a form list (form type 0x5E); any other list form is reported on the console by editor ID.
bool Cmd_AddFormToFormList_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* formList = NULL;
    TESForm* form = NULL;
    result = 0.0f;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &formList,
                       &form)) {
        return false;
    }
    if (form && formList) {
        if (reinterpret_cast<const uint8_t*>(formList)[0x1A] == 0x5E) {
            BGSListForm_AddScriptAddedForm(formList, form);
            if (Script_m_bSystemOutput) {
                DAT_1458e0ae0->ConsoleLog_PrintLine("Form added.");
                return true;
            }
        } else if (Script_m_bSystemOutput) {
            ConsoleLog* console = DAT_1458e0ae0;
            console->ConsoleLog_PrintLine("Form %s is not a form list.", reinterpret_cast<TESFormVirtuals58*>(formList)->GetFormEditorID());
        }
    }
    return true;
}
}   // namespace f4m_140511650

// @f4 0x140511760
// Script::RevertFormListFunction   tesscriptfunctions.cpp:23180
namespace f4m_140511770 {
class TESObjectREFR;
class Script;
class ScriptLocals;
class TESForm;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

void BGSListForm_RemoveAllScriptAddedForms(TESForm* formList);  // drops the script-added entries of a form list

// The base form class's virtual functions up to GetFormEditorID (slot 58, vtable offset 0x1D0); the earlier slots are
// not used here.
class TESFormVirtuals58 {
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
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual const char* GetFormEditorID();  // 58
};

// src: STRING "RevertFormList" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Removes the entries that scripts added to the given form list. Form type 0x5E is the form list type; any other form
// is reported on the console by editor ID.
bool Cmd_RevertFormList_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* form = NULL;
    result = 0.0f;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &form)) {
        return false;
    }
    if (form) {
        const uint8_t formType = reinterpret_cast<const uint8_t*>(form)[0x1A];
        if (formType == 0x5E) {
            BGSListForm_RemoveAllScriptAddedForms(form);
            if (Script_m_bSystemOutput) {
                DAT_1458e0ae0->ConsoleLog_PrintLine("Formlist script changes removed.");
                return true;
            }
        } else if (Script_m_bSystemOutput) {
            ConsoleLog* console = DAT_1458e0ae0;
            console->ConsoleLog_PrintLine("Form %s is not a form list.", reinterpret_cast<TESFormVirtuals58*>(form)->GetFormEditorID());
        }
    }
    return true;
}
}   // namespace f4m_140511770

// @f4 0x140511870
// Script::AddFormToLeveledListFunction   tesscriptfunctions.cpp:23223
namespace f4m_140511880 {
class TESObjectREFR;
class Script;
class ScriptLocals;
class TESForm;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

class TESLeveledList;

TESLeveledList* TESLeveledList_GetFormAsLeveledList(TESForm* form);  // the form's leveled list part, or NULL when it has none
void TESLeveledList_RemoveAllScriptAddedLeveledObjects(TESLeveledList* list);      // drops the script-added entries of a leveled list
// Adds a form to a leveled list at a level with a count.
void TESLeveledList_AddScriptAddedLeveledObject(TESLeveledList* list, TESForm* listForm, uint16_t level, uint16_t count, TESForm* form);

// The leveled list part's virtual functions up to slot 11 (vtable offset 0x58); the earlier slots are not used here.
class TESLeveledListVirtuals11 {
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
    virtual void Unk10();
    virtual bool CanHoldFormType(uint8_t formType);  // 11
};

// One entry of the form type table: the type's name first.
struct FormTypeInfo {
    const char* name;  // 00
    void* unk08;       // 08
    void* unk10;       // 10
};

extern FormTypeInfo DAT_1436d67d8[];  // the form types, indexed by type

// The base form class's virtual functions up to GetFormEditorID (slot 58, vtable offset 0x1D0); the earlier slots are
// not used here.
class TESFormVirtuals58 {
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
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual const char* GetFormEditorID();  // 58
};

// src: STRING "AddFormToLeveledList" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Adds a form to a leveled list at the given level with the given count (nonzero), when the list can hold forms of
// that type; problems are reported on the console.
bool Cmd_AddFormToLeveledList_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                      TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                      ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* listForm = NULL;
    TESForm* form = NULL;
    uint32_t level = 0;
    uint32_t count = 0;
    result = 0.0f;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &listForm,
                       &form, &level, &count)) {
        return false;
    }
    if (listForm && form && count) {
        TESLeveledList* list = TESLeveledList_GetFormAsLeveledList(listForm);
        if (list) {
            if (reinterpret_cast<TESLeveledListVirtuals11*>(list)->CanHoldFormType(reinterpret_cast<const uint8_t*>(form)[0x1A])) {
                TESLeveledList_AddScriptAddedLeveledObject(list, listForm, static_cast<uint16_t>(level), static_cast<uint16_t>(count), form);
                if (Script_m_bSystemOutput) {
                    DAT_1458e0ae0->ConsoleLog_PrintLine("Form added.");
                    return true;
                }
            } else if (Script_m_bSystemOutput) {
                const char* typeName = DAT_1436d67d8[reinterpret_cast<const uint8_t*>(form)[0x1A]].name;
                ConsoleLog* console = DAT_1458e0ae0;
                console->ConsoleLog_PrintLine("Leveled list %s cannot hold forms of type %s.",
                                       reinterpret_cast<TESFormVirtuals58*>(listForm)->GetFormEditorID(), typeName);
            }
        } else if (Script_m_bSystemOutput) {
            ConsoleLog* console = DAT_1458e0ae0;
            console->ConsoleLog_PrintLine("Form %s is not a leveled list.", reinterpret_cast<TESFormVirtuals58*>(listForm)->GetFormEditorID());
        }
        return true;
    }
    return true;
}
}   // namespace f4m_140511880

// @f4 0x140511aa0
// Script::RevertLeveledListFunction   tesscriptfunctions.cpp:23281
namespace f4m_140511ab0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
class TESForm;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

class TESLeveledList;

TESLeveledList* TESLeveledList_GetFormAsLeveledList(TESForm* form);  // the form's leveled list part, or NULL when it has none
void TESLeveledList_RemoveAllScriptAddedLeveledObjects(TESLeveledList* list);      // drops the script-added entries of a leveled list

// The base form class's virtual functions up to GetFormEditorID (slot 58, vtable offset 0x1D0); the earlier slots are
// not used here.
class TESFormVirtuals58 {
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
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual const char* GetFormEditorID();  // 58
};

// src: STRING "RevertLeveledList" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Removes the entries that scripts added to the given leveled list; any other form is reported on the console by
// editor ID.
bool Cmd_RevertLeveledList_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* form = NULL;
    result = 0.0f;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &form)) {
        return false;
    }
    if (form) {
        TESLeveledList* list = TESLeveledList_GetFormAsLeveledList(form);
        if (list) {
            TESLeveledList_RemoveAllScriptAddedLeveledObjects(list);
            if (Script_m_bSystemOutput) {
                DAT_1458e0ae0->ConsoleLog_PrintLine("Leveld list script changes removed.");
                return true;
            }
        } else if (Script_m_bSystemOutput) {
            ConsoleLog* console = DAT_1458e0ae0;
            console->ConsoleLog_PrintLine("Form %s is not a leveled list.", reinterpret_cast<TESFormVirtuals58*>(form)->GetFormEditorID());
        }
    }
    return true;
}
}   // namespace f4m_140511ab0

// @f4 0x140511de0
// Script::HasBoundWeaponEquippedFunction   tesscriptfunctions.cpp:23982
namespace f4m_140511df0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The HasBoundWeaponEquipped condition, evaluated into result with the parsed arguments as its parameters.
bool Script_HasBoundWeaponEquippedConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "HasBoundWeaponEquipped" (reference function), opcode 0x12c2; this is the command's execute function,
// named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Casting Source) and evaluates HasBoundWeaponEquipped on the calling reference with them.
bool Cmd_HasBoundWeaponEquipped_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                        TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                        ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t first = 0xFFFFFFFF;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        ConditionCheckParams params;
        params.ConditionCheckParams_ctor(refObject);
        return Script_HasBoundWeaponEquippedConditionFunction(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), NULL, result);
    }
    return false;
}
}   // namespace f4m_140511df0

// @f4 0x140512060
// Script::SavePCFaceFunction   tesscriptfunctions.cpp:24298
namespace f4m_140512070 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SavePCFace" (short name "spf"), opcode 0x12c8; this is the command's execute function.
// Reads its file name argument; this build does nothing further with it.
bool Script_SavePCFaceFunction(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    char fileName[512];
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, fileName)) {
        return false;
    }
    return true;
}
}   // namespace f4m_140512070

// @f4 0x140512f00
// <lambda_0d7cd8edc09b3f499ff0af1d6bdb1988>::operator()   tesscriptfunctions.cpp:919
namespace f4m_140512f10 {
bool ActorUtils_ShouldRedressForObject(void*, void*);

int lambda_0d7cd8ed_op_call(void** apArg1, void** apArg2)
{
    bool equal = ActorUtils_ShouldRedressForObject(*(void**)*apArg1, *apArg2);
    return !equal;
}
}   // namespace f4m_140512f10

// @f4 0x140512fb0
// SetRBMass   tesscriptfunctions.cpp:13396
namespace f4m_140512fc0 {
extern "C" void* bhkNPCollisionObject_GetBodyId(void* self, void* out);
extern "C" bool bhkNPCollisionObject_IsTrigger(void* self);
extern "C" void bhkNPCollisionObject_SetMass(void* self, float value);

extern "C" void SetRBMass_f(void* self, void* arg)
{
    if (self == nullptr) {
        return;
    }
    void* out;
    void* result = bhkNPCollisionObject_GetBodyId(self, &out);
    if (*static_cast<int*>(result) != 0x7fffffff) {
        if (!bhkNPCollisionObject_IsTrigger(self)) {
            float value = *reinterpret_cast<float*>(static_cast<uint8_t*>(arg) + 0x10);
            bhkNPCollisionObject_SetMass(self, value);
        }
    }
}
}   // namespace f4m_140512fc0

// @f4 0x140513030
// <lambda_1262c53edfe1cb97c63dbd896e929fff>::operator()   tesscriptfunctions.cpp:14347
namespace f4m_140513040 {
extern "C" void BGSInventoryEquipSlots_ForEachEquipSlotIndex(void* a, void* b);

struct Arg_140513040 {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint8_t unk12[0x12];
    uint16_t unk24;
};

extern "C" int lambda_1262c53e_op_call(void* self, Arg_140513040* arg)
{
    struct {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
    } local;
    uint32_t flags;
    uint64_t a = *reinterpret_cast<uint64_t*>(self);
    uint64_t b = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 8);
    local.unk08 = reinterpret_cast<uint64_t>(arg);
    local.unk00 = a;
    local.unk10 = b;
    flags = arg->unk24 & 7;
    BGSInventoryEquipSlots_ForEachEquipSlotIndex(&flags, &local);
    return 1;
}
}   // namespace f4m_140513040

// @f4 0x1405130a0
// <lambda_37e8730314e8c53474384e35292a2573>::operator()   tesscriptfunctions.cpp:14350
namespace f4m_1405130b0 {
struct RefObj {
    virtual void Release(uint32_t flag);
    uint32_t refCount;
};

struct Param {
    uint32_t value;
};

struct Form;
struct Handle;
Form* BGSEquipType_GetEquipSlot(const Handle* h, uint32_t idx) throw();

struct Handle {
    void* data;
    RefObj* ref;
    ~Handle() throw() {
        RefObj* p = ref;
        if (p) {
            if (_InterlockedDecrement((long*)&p->refCount) == 0) {
                p->Release(1);
            }
        }
    }
};

struct SubB {
    void* pad0;
    void* pad8;
    void* pad10;
    void* item;
};

struct SubA {
    void* ptr;
};

struct Context {
    SubA* a;
    SubB* b;
    char* buf;
};

struct Form {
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
    virtual const char* GetName();
};

void* ExtraDataList_GetInstanceData(void*) throw();
Handle BGSObjectInstance_ctor(void* a, void* b) throw();

int lambda_37e87303_op_call(Context* ctx, Param idx)
{
    void* item = ctx->b->item;
    void* ptr = ctx->a->ptr;
    Form* form = BGSEquipType_GetEquipSlot(&BGSObjectInstance_ctor(ptr, ExtraDataList_GetInstanceData(item)), idx.value);
    if (form) {
        strcat_s(ctx->buf, 0x104, " - Worn: ");
        strcat_s(ctx->buf, 0x104, form->GetName());
    } else {
        strcat_s(ctx->buf, 0x104, " - Worn");
    }
    return 1;
}
}   // namespace f4m_1405130b0

// @f4 0x140513180
// <lambda_be15c2aecbf01d6b7268097e082144ed>::operator()   tesscriptfunctions.cpp:17196
namespace f4m_140513190 {
struct TESQuest;

// src: PDB 1.10.155
struct QUEST_STAGE_DATA
{
    uint16_t usIndex;
    uint8_t ucFlags;
};

// src: PDB 1.10.155
struct TESQuestStage
{
    char pad00[0x18];
    QUEST_STAGE_DATA m_Data;
};

// src: PDB 1.10.155
struct BSStringT
{
    char* m_data;
    uint16_t m_dataLen;
    uint16_t m_bufLen;

    const char* Get() const
    {
        return m_data ? m_data : "";
    }
};

extern "C" {
    extern const char DAT_142c4bde0[];  // "%u"
    extern const char DAT_142c9b448[];  // "(done)\t"
    extern const char DAT_142c9b450[];  // "(current)\t"
    extern const char DAT_142c9b460[];  // "(not set)\t"
    extern void* DAT_1458e0ae0;         // ConsoleLog*

    void* TESQuestStage_GetStageItemAt(TESQuestStage* stage, uint32_t index);
    bool BSStringT_Set(BSStringT* str, const char* src, uint32_t maxLen);
    uint32_t TESQuest_GetCurrentStage(TESQuest* quest);
    int BSsprintf(char* buffer, size_t maxLen, const char* format, ...);
    BSStringT* BSStringT_op_add(BSStringT* str, const char* append);
    void ConsoleLog_PrintLine(void* consoleLog, const char* text);
}

// src: PC_PDB_2019 0x140513190
struct Lambda_140513190
{
    BSStringT* line;
    char (*buf)[260];
    TESQuest* pquest;

    int lambda_be15c2ae_op_call(TESQuestStage* apStage);
};

// src: PC_PDB_2019 0x140513190
int Lambda_140513190::lambda_be15c2ae_op_call(TESQuestStage* apStage)
{
    TESQuestStage_GetStageItemAt(apStage, 0);
    uint32_t index = 0;
    do
    {
        BSStringT_Set(line, "", 0);

        if ((apStage->m_Data.ucFlags & 1) != 0)
        {
            BSStringT_Set(line, DAT_142c9b448, 0);
        }
        else
        {
            uint32_t stage = apStage->m_Data.usIndex;
            if (TESQuest_GetCurrentStage(pquest) == stage)
            {
                BSStringT_Set(line, DAT_142c9b450, 0);
            }
            else
            {
                BSStringT_Set(line, DAT_142c9b460, 0);
            }
        }

        BSsprintf(*buf, sizeof(*buf), DAT_142c4bde0, apStage->m_Data.usIndex);
        BSStringT_op_add(line, *buf);

        const char* text = line->Get();
        ConsoleLog_PrintLine(DAT_1458e0ae0, text);

        ++index;
    } while (TESQuestStage_GetStageItemAt(apStage, index) != nullptr);

    return 1;
}
}   // namespace f4m_140513190

// @f4 0x1405133f0
// <lambda_93f22c741ffd5ac729066e663cb101d5>::operator()   tesscriptfunctions.cpp:23943
namespace f4m_140513400 {
// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton

// src: modding community (BGSQuestObjective: index at +0x1c, state at +0x1f)
class BGSQuestObjective {
public:
    const char* BGSLocalizedString_QString() const;  // the display text, without a leading "<ID=...>" tag

    bool IsCompleted() const { return state == 2 || state == 3; }
    bool IsDisplayed() const { return state == 1 || state == 5; }

    char unk00[0x1c];
    uint16_t index;  // 1c
    uint8_t unk1e;   // 1e
    uint8_t state;   // 1f  1 displayed, 2/3 completed, 5 displayed after failing
};

// src: reasoned name. A visitor that lists a quest's objectives on the console.
class PrintObjectiveVisitor {
public:
    uint32_t lambda_93f22c74_op_call(BGSQuestObjective* objective);
};

// Prints "<index> <text> <state>" for the objective and asks for the next one.
uint32_t PrintObjectiveVisitor::lambda_93f22c74_op_call(BGSQuestObjective* objective)
{
    const char* stateName;
    if (objective->IsCompleted()) {
        stateName = "COMPLETED";
    } else {
        stateName = objective->IsDisplayed() ? "DISPLAYED" : "DORMANT";
    }
    DAT_1458e0ae0->ConsoleLog_PrintLine("%u %s %s", objective->index, objective->BGSLocalizedString_QString(), stateName);
    return 1;
}
}   // namespace f4m_140513400

// @f4 0x140513470
// <lambda_93f22c741ffd5ac729066e663cb101d5>::<helper_func_cdecl>   tesscriptfunctions.cpp:23946
namespace f4m_140513480 {
// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton

// src: modding community (BGSQuestObjective: index at +0x1c, state at +0x1f)
class BGSQuestObjective {
public:
    const char* BGSLocalizedString_QString() const;  // the display text, without a leading "<ID=...>" tag

    bool IsCompleted() const { return state == 2 || state == 3; }
    bool IsDisplayed() const { return state == 1 || state == 5; }

    char unk00[0x1c];
    uint16_t index;  // 1c
    uint8_t unk1e;   // 1e
    uint8_t state;   // 1f  1 displayed, 2/3 completed, 5 displayed after failing
};

// src: reasoned name. Lists one quest objective on the console, as the visitor at 0x140513400 does.
uint32_t lambda_93f22c74(BGSQuestObjective* objective)
{
    const char* stateName;
    if (objective->IsCompleted()) {
        stateName = "COMPLETED";
    } else {
        stateName = objective->IsDisplayed() ? "DISPLAYED" : "DORMANT";
    }
    const char* text = objective->BGSLocalizedString_QString();
    DAT_1458e0ae0->ConsoleLog_PrintLine("%u %s %s", objective->index, text, stateName);
    return 1;
}
}   // namespace f4m_140513480

// @f4 0x140513bd0
// <lambda_79ff84d73deba77be1a4d5f54b43c6ec>::operator()   tesobjectrefr.h:1015
namespace f4m_140513be0 {
class TESBoundObject;

// One stack of an inventory item.  src: modding community (BGSInventoryItem::Stack layout)
struct InventoryStack {
    uint64_t unk00;
    uint64_t unk08;
    InventoryStack* nextStack;
    uint64_t unk18;
    uint32_t count;
    uint32_t flags;
};

// An object in an inventory with its stacks.  src: modding community
struct BGSInventoryItem {
    bool BGSInventoryItem_IsEquipped(uint32_t unk) const;
    uint16_t BGSInventoryItem_SumStackCounts() const;

    TESBoundObject* object;
    InventoryStack* stackData;
};

// An object and how many of it there are.
struct ObjectCount {
    uint32_t count;
    TESBoundObject* object;
};

// What is looked for and what was learnt about it.
struct ObjectQuery {
    TESBoundObject* object;
    bool found;
    bool unk09;
    uint16_t unk0A;
};

// Fills an inventory item from an object count and notes whether it is the object that is looked for.
struct FillItemAndCheck {
    uint32_t lambda_79ff84d7_op_call(const ObjectCount* source) const;

    // Makes the item hold the counted object; an item always holds at least one.
    static void Fill(BGSInventoryItem& item, const ObjectCount& source)
    {
        uint32_t count = source.count;
        item.object = source.object;
        if (item.stackData) {
            item.stackData->count = count < 1 ? 1 : count;
        }
    }

    // Notes what the query wants to know when the item holds the object that is looked for; answers 0 then, else 1.
    static uint32_t Check(const BGSInventoryItem& item, ObjectQuery& query)
    {
        uint32_t result = 1;
        if (item.object == query.object) {
            query.found = true;
            query.unk09 = item.BGSInventoryItem_IsEquipped(0);
            query.unk0A = item.BGSInventoryItem_SumStackCounts();
            result = 0;
        }
        return result;
    }

    BGSInventoryItem* item;
    ObjectQuery* query;
};

// Returns 1 to go on and 0 once the object that is looked for has been filled in.
uint32_t FillItemAndCheck::lambda_79ff84d7_op_call(const ObjectCount* source) const
{
    uint32_t result = 1;
    if (source) {
        Fill(*item, *source);
        result = Check(*item, *query);
    }
    return result;
}
}   // namespace f4m_140513be0

// @f4 0x140513f10
// BSTArray<CALCED_OBJECT,BSScrapArrayAllocator>::ForEach<<lambda_0d7cd8edc09b3f499ff0af1d6bdb1988> >   bstarray.h:700
namespace f4m_140513f20 {
class TestTarget;

// src: reasoned name. One 0x58-byte entry; the walk only looks at its first field.
struct WideEntry {
    void* key;                 // 00
    char unk08[0x58 - 0x08];   // 08
};

// src: reasoned name. The object the entries are tested against.
class TestTarget {
public:
    bool ActorUtils_ShouldRedressForObject(void* key);  // whether the target accepts the key
};

// src: reasoned name. A visitor holding a pointer to the target pointer.
struct RejectKeyVisitor {
    TestTarget** target;  // 00
};

// src: reasoned name. A scrap-allocator array of wide entries (block at +8, count at +0x18).
class WideEntryArray {
public:
    uint32_t BSTArray_ForEach_2(RejectKeyVisitor& visitor);

    void* heap;         // 00
    WideEntry* data;    // 08
    uint32_t capacity;  // 10
    uint32_t pad14;     // 14
    uint32_t size;      // 18
};

// Walks the entries while the target rejects their keys; returns 0 at the first key it accepts, 1 otherwise.
uint32_t WideEntryArray::BSTArray_ForEach_2(RejectKeyVisitor& visitor)
{
    WideEntry* it = size == 0 ? 0 : data;
    WideEntry* end = size == 0 ? 0 : data + size;
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = !(*visitor.target)->ActorUtils_ShouldRedressForObject(it->key);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140513f20

// @f4 0x140513fa0
// BSTArray<BGSQuestObjective *,BSTArrayHeapAllocator>::ForEach<<lambda_93f22c741ffd5ac729066e663cb101d5> >   bstarray.h:712
namespace f4m_140513fb0 {
// src: PC_PDB_2019 (localized string accessor)
class BGSLocalizedString {
public:
    const char* QString() const;

private:
    BSFixedString text;
};

class TESQuest;
struct TESQuestTarget;

// src: PC_PDB_2019 (class name); fields named for the objective data they hold
class BGSQuestObjective {
public:
    // src: reasoned from the console labels for these objective states
    enum State {
        Displayed = 1,
        Completed = 2,
        CompletedAndDisplayed = 3,
        FailedAndDisplayed = 5
    };

    BGSLocalizedString displayText;
    TESQuest* ownerQuest;
    TESQuestTarget** targets;
    uint32_t targetCount;
    uint16_t index;
    uint8_t flags;
    uint8_t state;
};

// src: PC_PDB_2019 (console logging method)
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);
};

// src: PC_PDB_2019 (console singleton)
extern ConsoleLog* DAT_1458e0ae0;

namespace BSContainer {
    // src: PC_PDB_2019 (result type); enumerator named for traversal behavior
    enum ForEachResult { Continue = 1 };
}

// src: PC_PDB_2019 (const iterator type used by BSTArray)
template <class T>
class BSTArrayConstIterator {
public:
    static BSTArrayConstIterator Begin(const BSTArray<T, BSTArrayHeapAllocator>& array)
    {
        if (array.size == 0)
            return BSTArrayConstIterator();

        BSTArrayConstIterator begin = { static_cast<const T*>(array.data) };
        return begin;
    }

    const T* item;
};

// src: PC_PDB_2019 0x140513fb0
BSContainer::ForEachResult BSTArray_ForEach(
    const BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator>& objectives)
{
    typedef BSTArrayConstIterator<BGSQuestObjective*> Iterator;
    Iterator current = Iterator::Begin(objectives);
    BGSQuestObjective* const* end;
    if (objectives.size == 0)
        end = nullptr;
    else
        end = static_cast<BGSQuestObjective* const*>(objectives.data) + objectives.size;

    for (; current.item != end; ++current.item) {
        const BGSQuestObjective* objective = *current.item;
        const uint8_t state = objective->state;
        const char* status;
        // Q14: Compare the two adjacent completed states as a byte range.
        if (static_cast<uint8_t>(state - BGSQuestObjective::Completed) <=
            BGSQuestObjective::CompletedAndDisplayed - BGSQuestObjective::Completed)
            status = "COMPLETED";
        else
            status = state == BGSQuestObjective::Displayed || state == BGSQuestObjective::FailedAndDisplayed
                ? "DISPLAYED"
                : "DORMANT";

        const char* text = objective->displayText.QString();
        DAT_1458e0ae0->PrintLine("%u %s %s", static_cast<unsigned int>(objective->index), text, status);
    }
    return BSContainer::Continue;
}
}   // namespace f4m_140513fb0

// @f4 0x1405140f0
// BSTArray<TESQuestStage *,BSTArrayHeapAllocator>::ForEach<<lambda_be15c2aecbf01d6b7268097e082144ed> >   bstarray.h:712
namespace f4m_140514100 {
struct Item;
struct Context;

uint32_t lambda_be15c2ae_op_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_4(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = lambda_be15c2ae_op_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140514100

// @f4 0x140514220
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<GatherDataFunctor>   bstarray.h:688
namespace f4m_140514230 {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<const T> begin() const { return BSTArrayIterator<const T>(size == 0 ? 0 : static_cast<const T*>(this->data)); }
    BSTArrayIterator<const T> end() const { return BSTArrayIterator<const T>(size == 0 ? 0 : static_cast<const T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const;
};

class TESBoundObject;
class ExtraDataList;

// src: PC_PDB_2019 (class and member names).  Reasoned layout of a stack.
class BGSInventoryItem {
public:
    class Stack {
    public:
        enum {
            kFlag_EquippedMask = 7
        };

        uint8_t unk00[0x10];
        Stack* pNextStack;
        ExtraDataList* pExtra;
        unsigned int uiCount;
        uint8_t cFlags;
    };

    unsigned int SumStackCounts() const;

    TESBoundObject* pObject;
    Stack* pStackData;
};

// BGSInventoryItem::IsEquipped (bound in the shared symbol map under another name)
bool BGSInventoryItem_IsEquipped(const BGSInventoryItem* apItem, unsigned int auiStack);

// src: PC_PDB_2019 (class and field names)
class GatherDataFunctor {
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
    {
        BSContainer::ForEachResult result = BSContainer::Continue;
        if (arItem.pObject == pObj) {
            bHasObject = true;
            bObjectIsEquipped = BGSInventoryItem_IsEquipped(&arItem, 0);
            usCount = static_cast<unsigned short>(arItem.SumStackCounts());
            result = BSContainer::Stop;
        }
        return result;
    }

    TESBoundObject* pObj;
    bool bHasObject;
    bool bObjectIsEquipped;
    unsigned short usCount;
};

// src: PC_PDB_2019 0x140514230
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    auto current = begin();
    const auto last = end();
    while (current != last) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
        ++current;
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach(GatherDataFunctor&) const;
}   // namespace f4m_140514230

// @f4 0x140514500
// TESContainer::ForEachContainerObject<<lambda_79ff84d73deba77be1a4d5f54b43c6ec> >   tescontainer.h:183
namespace f4m_140514510 {
struct BoundObject;
struct ExtraDataList;

struct InventoryStack
{
    const void* methods;
    uint32_t referenceCount;
    InventoryStack* next;
    ExtraDataList* extra;
    uint32_t count;
};

struct InventoryItem
{
    BoundObject* object;
    InventoryStack* stack;

    void Set(BoundObject* baseObject, uint32_t count)
    {
        object = baseObject;
        if (stack)
            stack->count = count < 1 ? 1 : count;
    }
};

struct SavedInventoryEntry
{
    uint32_t count;
    BoundObject* object;
};

struct InventoryArray
{
    void* allocator;
    SavedInventoryEntry** entries;
    uint32_t size;
};

struct MatchingItem
{
    BoundObject* object;
    bool found;
    bool equipped;
    uint16_t count;
};

bool BGSInventoryItem_IsEquipped(const InventoryItem* item, uint32_t stackIndex);
uint32_t BGSInventoryItem_SumStackCounts(const InventoryItem* item);

enum VisitResult
{
    Stop,
    Continue
};

struct InventoryVisitor
{
    InventoryItem* item;
    MatchingItem* match;

    VisitResult VisitEntry(BoundObject* object, uint32_t count)
    {
        item->Set(object, count);
        MatchingItem* result = match;
        InventoryItem* current = item;
        VisitResult status = Continue;
        if (current->object == result->object)
        {
            result->found = true;
            result->equipped = BGSInventoryItem_IsEquipped(current, 0);
            result->count = static_cast<uint16_t>(BGSInventoryItem_SumStackCounts(current));
            status = Stop;
        }
        return status;
    }

    VisitResult Visit(const SavedInventoryEntry* entry)
    {
        VisitResult status = Continue;
        if (entry)
            status = VisitEntry(entry->object, entry->count);
        return status;
    }
};

VisitResult TESContainer_ForEachContainerObject(const InventoryArray* inventory, InventoryVisitor* visitor)
{
    VisitResult result = Continue;
    for (uint32_t index = 0; index < inventory->size; ++index)
    {
        SavedInventoryEntry* entry = inventory->entries[index];
        result = visitor->Visit(entry);
        if (result != Continue)
            index = inventory->size;
    }
    return result;
}
}   // namespace f4m_140514510

// @f4 0x1405145d0
// TESContainer::ForEachContainerObject<<lambda_d01d8ca1b9adada47b50e1731bda438c> >   tescontainer.h:183
namespace f4m_1405145e0 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t TESObjectREFR_FindLeveledItemObjectFunctor_op_call(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = TESObjectREFR_FindLeveledItemObjectFunctor_op_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_2(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_1405145e0

// @f4 0x140514940
// BGSListForm::ForEachInList<`anonymous namespace'::AddToContainerFunctor>   bgslistform.h:64
namespace f4m_140514950 {
// src: modding community (TESForm; only the virtual table up to slot 0x2e is modelled)
class TESForm {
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
    virtual bool PassesCollectTest() const;  // slot 0x2e (reasoned name: the visitor keeps the forms it accepts)
};

class FormReceiver;

// Hands one form to the receiver (count, no flags, no extra data).
void TESLeveledList_AddCalcedObject(FormReceiver* receiver, TESForm* form, uint32_t count, bool flag, void* extra, void* owner);

// src: reasoned name. Where the accepted forms go, and how many of each.
struct AddFormsRequest {
    FormReceiver* receiver;  // 00
    uint32_t count;          // 08
};

// A BSTArray of form pointers.
class FormList : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    TESForm** Items() const { return static_cast<TESForm**>(data); }
};

// src: reasoned name. An object with a form list at +0x20.
class FormListOwner {
public:
    void BGSListForm_ForEachInList_2(AddFormsRequest& request);

    char unk00[0x20];
    FormList forms;  // 20
};

// Hands every form of the list that passes the slot 0x2e test to the receiver.
void FormListOwner::BGSListForm_ForEachInList_2(AddFormsRequest& request)
{
    TESForm** it = forms.size == 0 ? 0 : forms.Items();
    TESForm** end = forms.size == 0 ? 0 : forms.Items() + forms.size;
    for (; it != end; ++it) {
        TESForm* form = *it;
        if (form->PassesCollectTest()) {
            TESLeveledList_AddCalcedObject(request.receiver, form, request.count, false, 0, 0);
        }
    }
}
}   // namespace f4m_140514950

// @f4 0x1405149e0
// BGSListForm::ForEachInList<`anonymous namespace'::AddToRemoveAFunctor>   bgslistform.h:64
namespace f4m_1405149f0 {
struct Form;
typedef bool (*FormPredicate)(const Form* form);

struct Form
{
    const FormPredicate* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadState;
    uint8_t formType;

    bool IsAccepted() const { return vtable[46](this); }
};

struct FormArrayStorage
{
    Form** entries;
    uint32_t capacity;
};

struct FormArray
{
    FormArrayStorage storage;
    uint32_t count;

    Form** GetIterator(uint32_t index, uint32_t available) const
    {
        Form** iterator = 0;
        if (available)
            iterator = storage.entries + index;
        return iterator;
    }
};

struct FormList
{
    Form form;
    FormArray forms;
};

struct FormCollector
{
    FormArray* accepted;
};

struct ArrayAllocatorFunctor
{
    const void* vtable;
    FormArray* array;
};

extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

uint32_t BSTArrayBase_AddUninitialized(uint32_t* count, ArrayAllocatorFunctor* allocator, uint32_t capacity, uint32_t entrySize);

inline void AppendForm(FormArray* array, Form* form)
{
    ArrayAllocatorFunctor allocator = { DAT_142c4a948, array };
    const uint32_t index = BSTArrayBase_AddUninitialized(&array->count, &allocator, array->storage.capacity, sizeof(Form*));
    allocator.vtable = DAT_142c496c8;
    if (index != UINT32_MAX)
    {
        Form** entry = array->storage.entries + index;
        if (entry)
            *entry = form;
    }
}

void BGSListForm_ForEachInList_3(const FormList* list, FormCollector* collector)
{
    const uint32_t count = list->forms.count;
    Form** iterator = list->forms.GetIterator(0, count);
    Form** end = list->forms.GetIterator(count, count);
    for (; iterator != end; ++iterator)
    {
        Form* form = *iterator;
        if (form->IsAccepted())
            AppendForm(collector->accepted, form);
    }
}
}   // namespace f4m_1405149f0

// @f4 0x140514cb0
// BGSBodyPartData::ForEachPart<<lambda_96553d8845f23cd978e199757f6c8327> >   bgsbodypartdata.h:87
namespace f4m_140514cc0 {
class SlotHandler;

// src: reasoned name. One filled slot: its owner key at +0x100 and a flag byte at +0x114.
struct SlotData {
    char unk000[0x100];
    void* owner;        // 100
    char unk108[0xc];
    uint8_t flags;      // 114  0x20: the slot wants the handler
};

// src: reasoned name. Called for each matching slot.
class SlotHandler {
public:
    void Actor_OnCrippleLimb(SlotData* slot);
};

// src: reasoned name. An object with 26 slot pointers at +0x58.
class SlotOwner {
public:
    void BGSBodyPartData_ForEachPart(void* owner, SlotHandler** const& handler);

    char unk00[0x58];
    SlotData* slots[26];  // 58
};

// Hands each slot that belongs to owner and has flag 0x20 set to the handler.
void SlotOwner::BGSBodyPartData_ForEachPart(void* owner, SlotHandler** const& handler)
{
    for (int i = 0; i < 26; ++i) {
        SlotData* slot = slots[i];
        if (slot && slot->owner == owner && (slot->flags & 0x20)) {
            (*handler)->Actor_OnCrippleLimb(slot);
        }
    }
}
}   // namespace f4m_140514cc0

// @f4 0x140514fd0
// BSVisit::TraverseScenegraphNPCollision<<lambda_059e7a10a9d638696e79db9fd7cfff3a> >   bsnodevisitation.h:241
namespace f4m_140514fe0 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_059e7a10_op_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_059e7a10_op_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140514fe0

// @f4 0x140515650
// BSNavmeshInfoPathBase<BSScrapArrayAllocator>::~BSNavmeshInfoPathBase<BSScrapArrayAllocator>
namespace f4m_140515660 {
extern "C" void BSTArray_dtor(void* self);
extern "C" void BSScrapArrayAllocator_Deallocate(void* self);
extern "C" void BSTArrayBase_dtor(void* self);

struct FUN_140515660_Struct
{
    uint64_t unk00;
    void* unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
};

extern "C" void BSNavmeshInfoPathBase_dtor(FUN_140515660_Struct* self)
{
    BSTArray_dtor(reinterpret_cast<uint8_t*>(self) + 0x20);
    if (self->unk08 != nullptr) {
        BSScrapArrayAllocator_Deallocate(self);
        self->unk18 = 0;
    }
    BSTArrayBase_dtor(&self->unk18);
}
}   // namespace f4m_140515660

// @f4 0x140515690
// BSScrapArray<BGSHeadPart *>::~BSScrapArray<BGSHeadPart *>
namespace f4m_1405156a0 {
struct BGSHeadPart;  // BGSHeadPart
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BGSHeadPart*, BSScrapArrayAllocator>
struct BGSHeadPartPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BGSHeadPartPtrArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_1405156a0

// @f4 0x1405156c0
// BSScrapArray<TESNPC *>::~BSScrapArray<TESNPC *>
namespace f4m_1405156d0 {
struct TESNPC;  // TESNPC
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<TESNPC*, BSScrapArrayAllocator>
struct TESNPCPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_2();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESNPCPtrArrayScrap::BSScrapArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_1405156d0

// @f4 0x140515890
// BSTSmallArray<TESFaction *,128>::~BSTSmallArray<TESFaction *,128>
namespace f4m_1405158a0 {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0x3f8];
    uint32_t value;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* value);

void BSTSmallArray_dtor(Object* object)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(object);
        object->value = 0;
    }
    BSTArrayBase_dtor(&object->value);
}
}   // namespace f4m_1405158a0

// @f4 0x1405159f0
// BSScrapNavmeshInfoPath::~BSScrapNavmeshInfoPath
namespace f4m_140515a00 {
extern "C" void BSTArray_dtor(void* self);
extern "C" void BSScrapArrayAllocator_Deallocate(void* self);
extern "C" void BSTArrayBase_dtor(void* self);

struct FUN_140515660_Struct
{
    uint64_t unk00;
    void* unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
};

extern "C" void BSScrapNavmeshInfoPath_dtor(FUN_140515660_Struct* self)
{
    BSTArray_dtor(reinterpret_cast<uint8_t*>(self) + 0x20);
    if (self->unk08 != nullptr) {
        BSScrapArrayAllocator_Deallocate(self);
        self->unk18 = 0;
    }
    BSTArrayBase_dtor(&self->unk18);
}
}   // namespace f4m_140515a00

// @f4 0x140515a40
// DisplayInventoryFunctor::~DisplayInventoryFunctor
namespace f4m_140515a50 {
class ScrapHeap;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name. Owns one block from the engine heap.
class HeapBlockHolder {
public:
    void DisplayInventoryFunctor_dtor();

    void* block;  // 00
};

// Returns the block to the heap and forgets it.
void HeapBlockHolder::DisplayInventoryFunctor_dtor()
{
    void* toFree = block;
    if (toFree) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(toFree, false);
        block = 0;
    }
}
}   // namespace f4m_140515a50

// @f4 0x140515ab0
// `anonymous namespace'::ModifyMapMarkerFunctor::~ModifyMapMarkerFunctor
namespace f4m_140515ac0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void ModifyMapMarkerFunctor_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::ModifyMapMarkerFunctor_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140515ac0

// @f4 0x140515ae0
// RequestIdleFunctor::~RequestIdleFunctor
namespace f4m_140515af0 {
extern "C" void BSFixedString_dtor(void* self);

struct RefCounted_140515af0 {
    virtual void Release(uint32_t flags);
    uint32_t refCount;
};

struct Obj_140515af0 {
    uint64_t unk00;
    void* str08;
    RefCounted_140515af0* ref10;
};

extern "C" void RequestIdleFunctor_dtor(Obj_140515af0* self)
{
    RefCounted_140515af0* ref = self->ref10;
    if (ref != nullptr) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&ref->refCount)) == 0) {
            ref->Release(1);
        }
    }
    BSFixedString_dtor(&self->str08);
    BSFixedString_dtor(self);
}
}   // namespace f4m_140515af0

// @f4 0x140515e20
// `anonymous namespace'::AddToRemoveAFunctor::operator()   tesscriptfunctions.cpp:944
namespace f4m_140515e30 {
// src: modding community (TESForm; only the virtual table up to slot 0x2e is modelled)
class TESForm {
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
    virtual bool PassesCollectTest() const;  // slot 0x2e (reasoned name: the visitor keeps the forms it accepts)
};

// src: reasoned name. A BSTArray of form pointers on the engine heap.
class FormArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
};

// src: reasoned name. A visitor that collects the forms passing the slot 0x2e test into an array.
class CollectFormsVisitor {
public:
    uint32_t AddToRemoveAFunctor_op_call(TESForm* form);

    FormArray* forms;  // 00
};

// Appends the form when it passes the test; always asks for the next form.
uint32_t CollectFormsVisitor::AddToRemoveAFunctor_op_call(TESForm* form)
{
    if (form->PassesCollectTest()) {
        FormArray* array = forms;
        uint32_t index = array->AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(array), array->capacity,
                                                 sizeof(TESForm*));
        if (index != static_cast<uint32_t>(-1)) {
            new (&static_cast<TESForm**>(array->data)[index]) TESForm*(form);
        }
    }
    return 1;
}
}   // namespace f4m_140515e30

// @f4 0x140516350
// DisplayInventoryFunctor::operator()   tesscriptfunctions.cpp:14315
namespace f4m_140516360 {
namespace BSContainer {
enum ForEachResult { Stop, Continue };
}

class ExtraDataList;
class BSExtraData;
BSExtraData* GetOutfitItemExtraData(const ExtraDataList*);

class DynamicMemoryManagementPol;
template <class Char, int Size, class Policy> class BSStringT {
public:
    bool Set(const Char*, uint64_t);
};
class BSString : public BSStringT<char, -1, DynamicMemoryManagementPol> {};
int FormatBSString(BSString*, const char*, ...);

class TESForm {
public:
    static TESForm* GetFormByNumericID(uint32_t);

    struct Dispatch {
        void* precedingSlots[58];
        const char* (*GetName)(TESForm*);
    };
    Dispatch* dispatch;
    uint64_t formState;
    uint32_t formFlags;
    uint32_t formID;
};

class ExtraOutfitItem {
public:
    unsigned char extraData[0x18];
    uint32_t outfitID;
};

extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];
extern void BSFixedString_ctor(BSFixedString*, const char*);
extern void QEmptyString_2_destroy_empty();
extern "C" int atexit(void (*callback)());

class DisplayInventoryFunctor {
public:
    BSContainer::ForEachResult operator()(const ExtraDataList& arExtra);

private:
    BSString OutfitString;
};

// src: PC_PDB_2019 0x140516360
BSContainer::ForEachResult DisplayInventoryFunctor::operator()(const ExtraDataList& arExtra)
{
    const ExtraOutfitItem* extra =
        reinterpret_cast<const ExtraOutfitItem*>(GetOutfitItemExtraData(&arExtra));
    uint32_t flags = DAT_1458d4178;
    if ((flags & 1) == 0) {
        DAT_1458d4178 = flags | 1;
        BSFixedString_ctor(&DAT_1458d4170, DAT_142c4bb83);
        atexit(QEmptyString_2_destroy_empty);
    }
    const char* empty = DAT_1458d4170.QString();
    OutfitString.Set(empty, 0);
    if (extra) {
        TESForm* outfit = TESForm::GetFormByNumericID(extra->outfitID);
        if (outfit) {
            TESForm::Dispatch* dispatch = outfit->dispatch;
            uint32_t id = outfit->formID;
            const char* name = dispatch->GetName(outfit);
            FormatBSString(&OutfitString, " - Outfit '%s (%08X)'", name, id);
            return BSContainer::Continue;
        }
        FormatBSString(&OutfitString, " - Outfit 'MISSING (%08X)'", extra->outfitID);
    }
    return BSContainer::Continue;
}
}   // namespace f4m_140516360

// @f4 0x140516830
// std::_Func_impl<std::_Callable_obj<<lambda_fad6a62dfe7fdb293fc18fb1b8f8cdfb>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::`sca
namespace f4m_140516840 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c9bd48;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c9bd48;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140516840

// @f4 0x1405168d0
// `anonymous namespace'::GraphVarTypeQuery::`scalar deleting destructor'
namespace f4m_1405168e0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSAnimGraphVisit_BShkbVisitor_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* GraphVarTypeQuery_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BSAnimGraphVisit_BShkbVisitor_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405168e0

// @f4 0x140516d60
// SettingCollectionList<Setting>::GetPtr   setting.h:829
namespace f4m_140516d70 {
// src: reasoned name. An entry found by its name, which it keeps at +0x10.
struct NamedEntry {
    char unk00[0x10];
    const char* name;  // 10
};

// src: modding community (BSSimpleList: an inline head node; an empty list has no item and no next node)
struct NamedEntryNode {
    NamedEntry* item;      // 00
    NamedEntryNode* next;  // 08
};

// src: reasoned name. An owner with a list of named entries at +0x118.
class NamedEntryOwner {
public:
    NamedEntry* SettingCollectionList_GetPtr(const char* name);

    char unk000[0x118];
    NamedEntryNode entries;  // 118
};

// Returns the entry whose name equals name (case-insensitive), or null.
NamedEntry* NamedEntryOwner::SettingCollectionList_GetPtr(const char* name)
{
    NamedEntry* found = 0;
    if (name) {
        for (NamedEntryNode* node = &entries; node && (node->next || node->item); node = node->next) {
            NamedEntry* entry = node->item;
            if (_stricmp(entry->name, name) == 0) {
                found = entry;
                break;
            }
        }
    }
    return found;
}
}   // namespace f4m_140516d70

// @f4 0x1405172e0
// `anonymous namespace'::GraphVarTypeQuery::Visit   tesscriptfunctions.cpp:17766
namespace f4m_1405172f0 {
typedef int (*Callback)(__int64, __int64);
extern __int64 imp_stricmp;

int GraphVarTypeQuery_Visit(__int64 obj, __int64 obj2)
{
    __int64 ptr;
    __int64 ptr2;
    unsigned int cursor;
    __int64 index;
    __int64 cursor2;
    if (obj2 != 0) {
        ptr = *(__int64*)((char*)obj2 + 0xc8);
        if (ptr != 0) {
            ptr2 = *(__int64*)((char*)ptr + 0x68);
            if (ptr2 != 0) {
                cursor = 0;
                if (*(int*)((char*)ptr2 + 0x38) > (int)cursor) {
                    index = cursor;
                    cursor2 = cursor;
                    again:
                    if (*(int*)((char*)obj + 0x18) == -1) {
                        if ((unsigned int)((Callback)imp_stricmp)(*(__int64*)((char*)cursor2 + *(__int64*)((char*)ptr2 + 0x30)) & -2, *(__int64*)((char*)obj + 0x20)) == 0) {
                            *(int*)((char*)obj + 0x18) = (unsigned int)*((char*)*(__int64*)((char*)*(__int64*)((char*)obj2 + 0xc8) + 0x20) + index + 4);
                        }
                        ++cursor;
                        cursor2 += 8;
                        index += 6;
                        if ((int)cursor < *(int*)((char*)ptr2 + 0x38)) goto again;
                    }
                    return 1;
                }
                return 1;
            }
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_1405172f0

// @f4 0x1405173d0
// std::_Func_impl<std::_Callable_obj<<lambda_fad6a62dfe7fdb293fc18fb1b8f8cdfb>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Cop   functional:239
namespace f4m_1405173e0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_fad6a62d...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* DAT_142c9bd88;   // the _Func_impl vtable
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdafad6a62d
{
};

struct Lambdafad6a62dFuncImpl
{
    template <class Other>
    Lambdafad6a62dFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&DAT_142c9bd88), callee(func), allocator(al)
    {
    }
    Lambdafad6a62dFuncImpl* _Copy(void* where);

    const void* vftable;
    Lambdafad6a62d callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambdafad6a62dFuncImpl* Lambdafad6a62dFuncImpl::_Copy(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambdafad6a62dFuncImpl(callee);
    return static_cast<Lambdafad6a62dFuncImpl*>(where);
}
}   // namespace f4m_1405173e0

// @f4 0x140517440
// std::_Func_impl<std::_Callable_obj<<lambda_fad6a62dfe7fdb293fc18fb1b8f8cdfb>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Del   functional:239
namespace f4m_140517450 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_fad6a62d...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdafad6a62dFuncImpl
{
    virtual Lambdafad6a62dFuncImpl* _Copy(void* where) = 0;
    virtual Lambdafad6a62dFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdafad6a62dFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdafad6a62dFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_140517450

// @f4 0x1405174a0
// std::_Func_impl<std::_Callable_obj<<lambda_fad6a62dfe7fdb293fc18fb1b8f8cdfb>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Do_   functional:239
namespace f4m_1405174b0 {
void BSFixedString_op_shift_left(void*, const char*);

void std_Func_impl_Do_call(void* apArg1, void* apArg2)
{
    BSFixedString_op_shift_left(apArg2, "console");
}
}   // namespace f4m_1405174b0

// @f4 0x1405174b0
// std::_Callable_base<<lambda_fad6a62dfe7fdb293fc18fb1b8f8cdfb>,0>::_Get   xrefwrap:326
namespace f4m_1405174c0 {
// Returns the object itself.
void* std_Callable_base_Get(void* self) { return self; }
}   // namespace f4m_1405174c0

// @f4 0x1405174c0
// std::_Callable_base<<lambda_fad6a62dfe7fdb293fc18fb1b8f8cdfb>,0>::_Get   xrefwrap:321
namespace f4m_1405174d0 {
// Returns the object itself.
void* std_Callable_base_Get_2(void* self) { return self; }
}   // namespace f4m_1405174d0

// @f4 0x1405174d0
// std::_Func_impl<std::_Callable_obj<<lambda_fad6a62dfe7fdb293fc18fb1b8f8cdfb>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Get   functional:239
namespace f4m_1405174e0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1405174e0

// @f4 0x1405174f0
// std::_Func_impl<std::_Callable_obj<<lambda_fad6a62dfe7fdb293fc18fb1b8f8cdfb>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Mov   functional:239
namespace f4m_140517500 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_fad6a62d...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 1: _Move (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* DAT_142c9bd88;   // the _Func_impl vtable
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdafad6a62d
{
};

struct Lambdafad6a62dFuncImpl
{
    template <class Other>
    Lambdafad6a62dFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&DAT_142c9bd88), callee(func), allocator(al)
    {
    }
    Lambdafad6a62dFuncImpl* _Move(void* where);

    const void* vftable;
    Lambdafad6a62d callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambdafad6a62dFuncImpl* Lambdafad6a62dFuncImpl::_Move(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambdafad6a62dFuncImpl(callee);
    return static_cast<Lambdafad6a62dFuncImpl*>(where);
}
}   // namespace f4m_140517500

// @f4 0x1405175b0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_fad6a62dfe7fdb293fc18fb1b8f8cdfb>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil   bstscrapstlallocator.h:105
namespace f4m_1405175c0 {
// The game's heap manager and its per-thread scrap heap; only the calls used here are declared.
class ScrapHeap {
public:
    void* ScrapHeap_Allocate(size_t size, uint32_t alignment);  // ScrapHeap::Allocate (public modding-community name)
    void ScrapHeap_Deallocate(void* block);  // ScrapHeap::Deallocate (public modding-community name)
};

class MemoryManager {
public:
    ScrapHeap* MemoryManager_GetThreadScrapHeap();  // MemoryManager::GetThreadScrapHeap (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: public modding-community name. The allocator behind scrap-heap arrays; this instance serves arrays
// of 16-byte elements, and its deallocate twin follows it.
class BSScrapArrayAllocator {
public:
    void* BSTThreadScrapSTLAllocator_allocate(size_t count);  // BSScrapArrayAllocator::Allocate
};

// Takes room for count 16-byte elements, 8-byte aligned, from the calling thread's scrap heap.
void* BSScrapArrayAllocator::BSTThreadScrapSTLAllocator_allocate(size_t count)
{
    size_t size = count * 16;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.MemoryManager_GetThreadScrapHeap()->ScrapHeap_Allocate(size, 8);
}
}   // namespace f4m_1405175c0

// @f4 0x140517720
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_fad6a62dfe7fdb293fc18fb1b8f8cdfb>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil   bstscrapstlallocator.h:114
namespace f4m_140517730 {
// The game's heap manager and its per-thread scrap heap; only the calls used here are declared.
class ScrapHeap {
public:
    void ScrapHeap_Deallocate(void* block);  // ScrapHeap::Deallocate (public modding-community name)
};

class MemoryManager {
public:
    ScrapHeap* MemoryManager_GetThreadScrapHeap();  // MemoryManager::GetThreadScrapHeap (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: public modding-community name. The allocator behind scrap-heap arrays; its allocate twin sits just
// before this function and requests count * 16 bytes from the same scrap heap.
class BSScrapArrayAllocator {
public:
    void BSTThreadScrapSTLAllocator_deallocate(void* block);  // BSScrapArrayAllocator::Deallocate
};

// Returns an array buffer to the calling thread's scrap heap.
void BSScrapArrayAllocator::BSTThreadScrapSTLAllocator_deallocate(void* block)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    DAT_1438cc980.MemoryManager_GetThreadScrapHeap()->ScrapHeap_Deallocate(block);
}
}   // namespace f4m_140517730

// @f4 0x1429d19d0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstscattertable.h:163
namespace f4m_1429d19e0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_1429d19e0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_1429d19e0

// @f4 0x1429d1a70
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429d1a80 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_1429d1a80

// @f4 0x1429d1a80
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429d1a90 {
void destroy_MaxKeyValue_7();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_7()
{
    atexit_f(destroy_MaxKeyValue_7);
}
}   // namespace f4m_1429d1a90

// @f4 0x1429d1a90
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429d1aa0 {
void destroy_MaxKeyValue_8();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_8()
{
    atexit_f(destroy_MaxKeyValue_8);
}
}   // namespace f4m_1429d1aa0

// @f4 0x1429d1b60
// ScriptUtil::`dynamic initializer for 'LastCreatedReferenceArray''   tesscriptfunctions.cpp:357
namespace f4m_1429d1b70 {
extern unsigned char ScriptUtil_LastCreatedReferenceArray[];
extern unsigned char DAT_1459da0d0[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void ScriptUtil_destroy_LastCreatedReferenceArray();

void ScriptUtil_init_LastCreatedReferenceArray()
{
    BSTArrayHeapAllocator_ctor(ScriptUtil_LastCreatedReferenceArray);
    BSTArrayBase_ctor(DAT_1459da0d0);
    atexit_f(ScriptUtil_destroy_LastCreatedReferenceArray);
}
}   // namespace f4m_1429d1b70

// @f4 0x1429d1c30
// ScriptUtil::`dynamic initializer for 'pEnableLayer''   tesscriptfunctions.cpp:362
namespace f4m_1429d1c40 {
void ScriptUtil_destroy_pEnableLayer();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void ScriptUtil_init_pEnableLayer()
{
    atexit_f(ScriptUtil_destroy_pEnableLayer);
}
}   // namespace f4m_1429d1c40

// @f4 0x142b6c740
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b6c750 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b6c750

// @f4 0x142b6c750
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b6c760 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b6c760

// @f4 0x142b6c760
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142b6c770 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b6c770

// @f4 0x142b6c780
// ScriptUtil::`dynamic atexit destructor for 'LastCreatedReferenceArray''
namespace f4m_142b6c790 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray ScriptUtil_LastCreatedReferenceArray;
void BSTArray_DestructItems_2(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void ScriptUtil_destroy_LastCreatedReferenceArray()
{
    if (ScriptUtil_LastCreatedReferenceArray.heap.data) {
        BSTArray_DestructItems_2(&ScriptUtil_LastCreatedReferenceArray, 0, ScriptUtil_LastCreatedReferenceArray.base.size);
        ScriptUtil_LastCreatedReferenceArray.heap.Deallocate();
        ScriptUtil_LastCreatedReferenceArray.base.size = 0;
    }
    BSTArrayBase_dtor(&ScriptUtil_LastCreatedReferenceArray.base);
    BSTArrayHeapAllocator_dtor(&ScriptUtil_LastCreatedReferenceArray.heap);
}
}   // namespace f4m_142b6c790

// @f4 0x142b6c7e0
// ScriptUtil::`dynamic atexit destructor for 'pEnableLayer''
namespace f4m_142b6c7f0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* ScriptUtil_pEnableLayer;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
uint32_t BSInputEnableLayer_DecRef(void*);

void ScriptUtil_destroy_pEnableLayer()
{
    void* value = ScriptUtil_pEnableLayer;
    if (value != 0) {
        if (BSInputEnableLayer_DecRef(value) == 0) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, value, 0);
        }
    }
}
}   // namespace f4m_142b6c7f0

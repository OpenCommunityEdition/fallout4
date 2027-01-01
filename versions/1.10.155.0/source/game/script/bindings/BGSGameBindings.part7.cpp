// @f4 0x1413c22b0
// GameScript::BindGameToScript   bgsgamebindings.cpp:1205
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

class Actor;
class BSFixedString;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised
extern __declspec(thread) int32_t etMemContextS; // allocation context of the current thread

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
MemoryManager* MemoryManager_Instance();
void* AllocateDefaultAlignedBytes(size_t size);

inline void* operator new(size_t, void* where) { return where; }
inline void operator delete(void*, void*) {}

inline void* AllocA(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}
inline void* AllocH(size_t size) { return AllocateDefaultAlignedBytes(size); }
inline void* AllocM(size_t size)
{
    MemoryManager* manager = MemoryManager_Instance();
    return manager->Allocate(size, 0, false);
}

// Saves the thread's allocation context on entry and puts it back on exit.
struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

// Reference-counted description of a script object type.
struct ObjectType
{
    virtual ~ObjectType();
    long references;
};

inline void ReleaseObjectType(ObjectType* type)
{
    if (type && _InterlockedDecrement(&type->references) == 0)
        delete type;
}

// Type descriptor of a script value: a primitive kind, or a pointer to a complex type.
struct ScriptType
{
    enum Kind
    {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInteger = 3,
        kFloat = 4,
        kBoolean = 5
    };

    struct Primitive
    {
        uint32_t kind;
        uint32_t detail;
    };

    union
    {
        uint64_t encoding;
        Primitive primitive;
    };

    ScriptType() : encoding(0) {}
    ScriptType(Kind kind) : encoding(0) { primitive.kind = kind; }
    ScriptType& operator=(const ScriptType& other)
    {
        encoding = other.encoding;
        return *this;
    }
};

struct ScriptParameter
{
    const char* name;
    ScriptType type;
};

typedef void (*NativeCallback)();

struct IFunction
{
    virtual void Unused();
};

struct VirtualMachine
{
    virtual void Method00();
    virtual void Method01();
    virtual void Method02();
    virtual void Method03();
    virtual void Method04();
    virtual void Method05();
    virtual void Method06();
    virtual void Method07();
    virtual void Method08();
    virtual bool GetObjectType(uint32_t formType, ObjectType*& type);
    virtual void Method10();
    virtual void Method11();
    virtual void Method12();
    virtual void Method13();
    virtual void Method14();
    virtual void Method15();
    virtual void Method16();
    virtual void Method17();
    virtual void Method18();
    virtual void Method19();
    virtual void Method20();
    virtual void Method21();
    virtual void Method22();
    virtual void Method23();
    virtual void Method24();
    virtual void Method25();
    virtual void Method26();
    virtual void BindNativeMethod(IFunction* function);
    virtual void Method28();
    virtual void SetCallableFromTasklets(const char* scriptClass, const char* name, bool callable);
};

ScriptType BSScript_TypeInfo_ctor(ObjectType*& type, bool constant);
ScriptType BSScript_ArrayWrapper_QTypeInfo(VirtualMachine* machine);

namespace BSScript
{
    struct StaticFunctionTag;
    template <class T> class ArrayWrapper;

    template <class T> struct TypeOf;
    template <> struct TypeOf<void> { static ScriptType Get(VirtualMachine*&) { return ScriptType(ScriptType::kNone); } };
    template <> struct TypeOf<const BSFixedString&> { static ScriptType Get(VirtualMachine*&) { return ScriptType(ScriptType::kString); } };
    template <> struct TypeOf<BSFixedString> { static ScriptType Get(VirtualMachine*&) { return ScriptType(ScriptType::kString); } };
    template <> struct TypeOf<int32_t> { static ScriptType Get(VirtualMachine*&) { return ScriptType(ScriptType::kInteger); } };
    template <> struct TypeOf<uint32_t> { static ScriptType Get(VirtualMachine*&) { return ScriptType(ScriptType::kInteger); } };
    template <> struct TypeOf<float> { static ScriptType Get(VirtualMachine*&) { return ScriptType(ScriptType::kFloat); } };
    template <> struct TypeOf<bool> { static ScriptType Get(VirtualMachine*&) { return ScriptType(ScriptType::kBoolean); } };
    template <> struct TypeOf<ArrayWrapper<Actor*> > { static ScriptType Get(VirtualMachine*& machine) { return BSScript_ArrayWrapper_QTypeInfo(machine); } };

    struct NoReturnType {};

    // Stand-in for BSScript::NF_util::NativeFunctionBase; its constructor is the function named in the class name.
    class NativeFunctionBase_FUN_14270da50 : public IFunction
    {
    public:
        NativeFunctionBase_FUN_14270da50(const char* name, const char* scriptClass, bool isStatic, uint32_t parameterCount);

        uint32_t references;
        const char* name;
        const char* scriptClass;
        const char* stateName;
        ScriptType returnType;
        ScriptParameter* parameters;
        uint16_t parameterCount;
        uint16_t parameterCapacity;
        uint32_t parameterFlags;
        bool isStatic;
        bool isCallableFromTasklets;
        bool isLatent;
        uint32_t userFlags;
        const char* documentation;
    };
    typedef NativeFunctionBase_FUN_14270da50 NativeFunctionBase;

    template <class Tag, class R> class NativeFunction0 : public NativeFunctionBase
    {
    public:
        NativeFunction0(const char* name, const char* scriptClass, NativeCallback function, VirtualMachine*& machine)
            : NativeFunctionBase(name, scriptClass, true, 0), callback(function)
        {
            AllocationContext context;
            context.Enter(0x12);
            returnType = TypeOf<R>::Get(machine);
            context.Leave();
        }
        NativeFunction0(const char* name, const char* scriptClass, NativeCallback function, NoReturnType)
            : NativeFunctionBase(name, scriptClass, true, 0), callback(function)
        {
        }
        virtual void Unused();
        NativeCallback callback;
    };

    template <class Tag, class R, class A> class NativeFunction1 : public NativeFunctionBase
    {
    public:
        NativeFunction1(const char* name, const char* scriptClass, NativeCallback function, VirtualMachine*& machine)
            : NativeFunctionBase(name, scriptClass, true, 1), callback(function)
        {
            AllocationContext context;
            context.Enter(0x12);
            returnType = TypeOf<R>::Get(machine);
            parameters[0].type = TypeOf<A>::Get(machine);
            context.Leave();
        }
        virtual void Unused();
        NativeCallback callback;
    };

    template <class Tag, class R, class A, class B> class NativeFunction2 : public NativeFunctionBase
    {
    public:
        NativeFunction2(const char* name, const char* scriptClass, NativeCallback function, VirtualMachine*& machine)
            : NativeFunctionBase(name, scriptClass, true, 2), callback(function)
        {
            AllocationContext context;
            context.Enter(0x12);
            returnType = TypeOf<R>::Get(machine);
            parameters[0].type = TypeOf<A>::Get(machine);
            parameters[1].type = TypeOf<B>::Get(machine);
            context.Leave();
        }
        virtual void Unused();
        NativeCallback callback;
    };

    template <class Tag, class R, class A, class B, class C> class NativeFunction3 : public NativeFunctionBase
    {
    public:
        NativeFunction3(const char* name, const char* scriptClass, NativeCallback function, VirtualMachine*& machine)
            : NativeFunctionBase(name, scriptClass, true, 3), callback(function)
        {
            AllocationContext context;
            context.Enter(0x12);
            returnType = TypeOf<R>::Get(machine);
            parameters[0].type = TypeOf<A>::Get(machine);
            parameters[1].type = TypeOf<B>::Get(machine);
            parameters[2].type = TypeOf<C>::Get(machine);
            context.Leave();
        }
        virtual void Unused();
        NativeCallback callback;
    };

    // Stand-in for the six-parameter native function class; its constructor is the function named in the class name.
    class NativeFunction6_FUN_1413c94e0 : public NativeFunctionBase
    {
    public:
        NativeFunction6_FUN_1413c94e0(const char* name, const char* scriptClass, NativeCallback function, VirtualMachine*& machine);
        NativeCallback callback;
    };

    template <class Tag, class R, class A, class B, class C, class D, class E, class F>
    class NativeLatentFunction6 : public NativeFunction6_FUN_1413c94e0
    {
    public:
        NativeLatentFunction6(const char* name, const char* scriptClass, NativeCallback function, VirtualMachine*& machine)
            : NativeFunction6_FUN_1413c94e0(name, scriptClass, function, machine)
        {
            returnType = TypeOf<R>::Get(machine);
            isLatent = true;
        }
        virtual void Unused();
    };
}

using namespace BSScript;

void GameScript_st_Game_AddAchievement();
void GameScript_st_Game_AddPerkPoints();
void GameScript_st_Game_AdvanceSkill();
void f_2_st_Game_ClearTempEffects_Game_ClearTempEffects();
void f_3_st_Game_ClearPrison_Game_ClearPrison();
void f_4_st_Game_EnablePipboyHDRMask_Game_EnablePipboyHDRMask();
void GameScript_st_Game_Error();
void GameScript_st_Game_FadeOutGame();
void GameScript_st_Game_FastTravel();
void GameScript_st_Game_FindClosestReferenceOfType();
void GameScript_st_Game_FindClosestReferenceOfAnyTypeInList();
void GameScript_st_Game_FindRandomReferenceOfType();
void GameScript_st_Game_FindRandomReferenceOfAnyTypeInList();
void GameScript_st_Game_FindClosestActor();
void GameScript_st_Game_FindRandomActor();
void f_5_st_Game_ForceDisableSSRGodraysDirLight_Game_ForceDisableSSRGodraysDirLight();
void f_6_st_Game_ForceThirdPerson_Game_ForceThirdPerson();
void f_7_st_Game_ForceFirstPerson_Game_ForceFirstPerson();
void GameScript_st_Game_ShowFirstPersonGeometry();
void GameScript_st_Game_ShowAllMapMarkers();
void f_8_st_Game_GetDifficulty_Game_GetDifficulty();
void f_9_st_Game_GetForm_Game_GetForm();
void GameScript_st_Game_GetFormFromFile();
void GameScript_st_Game_GetGameSettingFloat();
void GameScript_st_Game_GetGameSettingInt();
void GameScript_st_Game_GetGameSettingString();
void GameScript_st_Game_GetPlayer();
void GameScript_st_Game_GetPlayerFollowers();
void GameScript_st_Game_GetPlayerGrabbedRef();
void f_10_st_Game_GetPlayerRadioFrequency_Game_GetPlayerRadioFrequency();
void GameScript_st_Game_GetPlayersLastRiddenHorse();
void GameScript_st_Game_GetRealHoursPassed();
void GameScript_st_Game_GetXPForLevel();
void GameScript_st_Game_IncrementSkill();
void GameScript_st_Game_IncrementStat();
void f_11_st_Game_InitializeMarkerDistances_Game_InitializeMarkerDistances();
void GameScript_st_Game_IsActivateControlsEnabled();
void GameScript_st_Game_IsCamSwitchControlsEnabled();
void GameScript_st_Game_IsFastTravelControlsEnabled();
void GameScript_st_Game_IsFastTravelEnabled();
void GameScript_st_Game_IsFavoritesControlsEnabled();
void GameScript_st_Game_IsFightingControlsEnabled();
void GameScript_st_Game_IsJournalControlsEnabled();
void GameScript_st_Game_IsJumpingControlsEnabled();
void GameScript_st_Game_IsLookingControlsEnabled();
void GameScript_st_Game_IsMenuControlsEnabled();
void GameScript_st_Game_IsMovementControlsEnabled();
void f_12_st_Game_IsPlayerInRadioRange_Game_IsPlayerInRadioRange();
void f_13_st_Game_IsPlayerListening_Game_IsPlayerListening();
void f_14_st_Game_IsPlayerRadioOn_Game_IsPlayerRadioOn();
void GameScript_st_Game_IsPluginInstalled();
void GameScript_st_Game_IsSneakingControlsEnabled();
void GameScript_st_Game_IsVATSControlsEnabled();
void f_15_st_Game_IsVATSPlaybackActive_Game_IsVATSPlaybackActive();
void GameScript_st_Game_PassTime();
void GameScript_latentST_Game_PlayBink();
void f_16_st_Game_PrecacheCharGen_Game_PrecacheCharGen();
void f_17_st_Game_PrecacheCharGenClear_Game_PrecacheCharGenClear();
void GameScript_st_Game_QueryStat();
void GameScript_st_Game_QuitToMainMenu();
void GameScript_st_Game_RequestAutosave();
void GameScript_st_Game_RequestModel();
void GameScript_st_Game_RequestSave();
void GameScript_st_Game_RewardPlayerXP();
void f_18_st_Game_ServeTime_Game_ServeTime();
void f_19_st_Game_SetCameraTarget_Game_SetCameraTarget();
void f_20_st_Game_SetCharGenHUDMode_Game_SetCharGenHUDMode();
void f_21_st_Game_SetInChargen_Game_SetInChargen();
void f_22_st_Game_ShowPerkVaultBoyOnHUD_Game_ShowPerkVaultBoyOnHUD();
void f_23_st_Game_SetInsideMemoryHUDMode_Game_SetInsideMemoryHUDMode();
void f_24_st_Game_SetPlayerAIDriven_Game_SetPlayerAIDriven();
void f_25_st_Game_SetPlayerOnElevator_Game_SetPlayerOnElevator();
void f_26_st_Game_SetPlayerRadioFrequency_Game_SetPlayerRadioFrequency();
void f_27_st_Game_SetPlayerReportCrime_Game_SetPlayerReportCrime();
void GameScript_st_Game_SetSittingRotation();
void GameScript_st_Game_ShakeCamera();
void GameScript_st_Game_ShakeController();
void f_28_st_Game_ShowFatigueWarningOnHUD_Game_ShowFatigueWarningOnHUD();
void f_29_st_Game_ShowTitleSequenceMenu_Game_ShowTitleSequenceMenu();
void f_30_st_Game_HideTitleSequenceMenu_Game_HideTitleSequenceMenu();
void f_31_st_Game_StartTitleSequence_Game_StartTitleSequence();
void f_32_st_Game_ShowPipboyBootSequence_Game_ShowPipboyBootSequence();
void f_33_st_Game_ShowPipboyPlugin_Game_ShowPipboyPlugin();
void f_34_st_Game_ShowRaceMenu_Game_ShowRaceMenu();
void f_35_st_Game_ShowSPECIALMenu_Game_ShowSPECIALMenu();
void f_36_st_Game_ShowTrainingMenu_Game_ShowTrainingMenu();
void f_37_st_Game_TriggerScreenBlood_Game_TriggerScreenBlood();
void GameScript_st_Game_PlayEventCamera();
void f_38_st_Game_StartDialogueCameraOrCenterOnTarget_Game_StartDialogueCameraOrCenterOnTarget();
void f_39_st_Game_StopDialogueCamera_Game_StopDialogueCamera();
void f_40_st_Game_TurnPlayerRadioOn_Game_TurnPlayerRadioOn();
void f_41_st_Game_UsingGamepad_Game_UsingGamepad();
void GameScript_st_Game_Warning();
void GameScript_st_Game_GetAggressionAV();
void GameScript_st_Game_GetConfidenceAV();
void GameScript_st_Game_GetSuspiciousAV();
void GameScript_st_Game_GetHealthAV();
void GameScript_st_Game_GetStrengthAV();
void GameScript_st_Game_GetPerceptionAV();
void GameScript_st_Game_GetEnduranceAV();
void GameScript_st_Game_GetCharismaAV();
void GameScript_st_Game_GetIntelligenceAV();
void GameScript_st_Game_GetAgilityAV();
void GameScript_st_Game_GetLuckAV();
IFunction* BSScript_NativeFunction5_ctor(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* BSScript_NativeFunction1_ctor(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* BSScript_NativeFunction5_ctor_2(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* BSScript_NativeFunction5_ctor_3(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* BSScript_NativeFunction4_ctor(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* BSScript_NativeFunction1_ctor_2(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* BSScript_NativeFunction2_ctor(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* BSScript_NativeFunction0_ctor(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* BSScript_NativeFunction0_ctor_2(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* BSScript_NativeFunction2_ctor_2(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* BSScript_NativeFunction1_ctor_3(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* BSScript_NativeFunction1_ctor_4(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* BSScript_NativeFunction1_ctor_5(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* BSScript_NativeFunction1_ctor_6(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* BSScript_NativeFunction1_ctor_7(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* BSScript_NativeFunction2_ctor_3(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* BSScript_NativeFunction1_ctor_8(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* BSScript_NativeFunction3_ctor(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* BSScript_NativeFunction2_ctor_4(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* BSScript_NativeFunction1_ctor_9(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* BSScript_NativeFunction1_ctor_10(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* BSScript_NativeFunction3_ctor_2(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* BSScript_NativeFunction3_ctor_3(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* BSScript_NativeFunction0_ctor_3(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* BSScript_NativeFunction5_ctor_4(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* BSScript_NativeFunction2_ctor_5(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* BSScript_NativeFunction2_ctor_6(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* BSScript_NativeFunction0_ctor_4(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* BSScript_NativeFunction0_ctor_5(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
typedef IFunction* (*FunctionConstructor)(void*, const char*, const char*, NativeCallback, VirtualMachine*&);

inline IFunction* Make(void* memory, FunctionConstructor construct, const char* name, const char* scriptClass,
                       NativeCallback function, VirtualMachine*& machine)
{
    return memory ? construct(memory, name, scriptClass, function, machine) : 0;
}

void GameScript_BindGameToScript(VirtualMachine*& machine)
{
    AllocationContext context;
    context.Enter(0x17);
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction1<StaticFunctionTag, void, int32_t>("AddAchievement", "Game", GameScript_st_Game_AddAchievement, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction1<StaticFunctionTag, void, int32_t>("AddPerkPoints", "Game", GameScript_st_Game_AddPerkPoints, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction2<StaticFunctionTag, void, const BSFixedString&, float>("AdvanceSkill", "Game", GameScript_st_Game_AdvanceSkill, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, void>("ClearTempEffects", "Game", f_2_st_Game_ClearTempEffects_Game_ClearTempEffects, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, void>("ClearPrison", "Game", f_3_st_Game_ClearPrison_Game_ClearPrison, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction1<StaticFunctionTag, void, bool>("EnablePipboyHDRMask", "Game", f_4_st_Game_EnablePipboyHDRMask_Game_EnablePipboyHDRMask, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction1<StaticFunctionTag, void, const BSFixedString&>("Error", "Game", GameScript_st_Game_Error, machine));
    machine->BindNativeMethod(Make(AllocA(0x58), BSScript_NativeFunction5_ctor, "FadeOutGame", "Game", GameScript_st_Game_FadeOutGame, machine));
    machine->BindNativeMethod(Make(AllocA(0x58), BSScript_NativeFunction1_ctor, "FastTravel", "Game", GameScript_st_Game_FastTravel, machine));
    machine->BindNativeMethod(Make(AllocA(0x58), BSScript_NativeFunction5_ctor_2, "FindClosestReferenceOfType", "Game", GameScript_st_Game_FindClosestReferenceOfType, machine));
    machine->BindNativeMethod(Make(AllocA(0x58), BSScript_NativeFunction5_ctor_3, "FindClosestReferenceOfAnyTypeInList", "Game", GameScript_st_Game_FindClosestReferenceOfAnyTypeInList, machine));
    machine->BindNativeMethod(Make(AllocA(0x58), BSScript_NativeFunction5_ctor_2, "FindRandomReferenceOfType", "Game", GameScript_st_Game_FindRandomReferenceOfType, machine));
    machine->BindNativeMethod(Make(AllocA(0x58), BSScript_NativeFunction5_ctor_3, "FindRandomReferenceOfAnyTypeInList", "Game", GameScript_st_Game_FindRandomReferenceOfAnyTypeInList, machine));
    machine->BindNativeMethod(Make(AllocA(0x58), BSScript_NativeFunction4_ctor, "FindClosestActor", "Game", GameScript_st_Game_FindClosestActor, machine));
    machine->BindNativeMethod(Make(AllocA(0x58), BSScript_NativeFunction4_ctor, "FindRandomActor", "Game", GameScript_st_Game_FindRandomActor, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction3<StaticFunctionTag, void, bool, bool, bool>("ForceDisableSSRGodraysDirLight", "Game", f_5_st_Game_ForceDisableSSRGodraysDirLight_Game_ForceDisableSSRGodraysDirLight, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, void>("ForceThirdPerson", "Game", f_6_st_Game_ForceThirdPerson_Game_ForceThirdPerson, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, void>("ForceFirstPerson", "Game", f_7_st_Game_ForceFirstPerson_Game_ForceFirstPerson, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction1<StaticFunctionTag, void, bool>("ShowFirstPersonGeometry", "Game", GameScript_st_Game_ShowFirstPersonGeometry, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, void>("ShowAllMapMarkers", "Game", GameScript_st_Game_ShowAllMapMarkers, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, int32_t>("GetDifficulty", "Game", f_8_st_Game_GetDifficulty_Game_GetDifficulty, machine));
    machine->BindNativeMethod(Make(AllocA(0x58), BSScript_NativeFunction1_ctor_2, "GetForm", "Game", f_9_st_Game_GetForm_Game_GetForm, machine));
    machine->SetCallableFromTasklets("Game", "GetForm", true);
    machine->BindNativeMethod(Make(AllocA(0x58), BSScript_NativeFunction2_ctor, "GetFormFromFile", "Game", GameScript_st_Game_GetFormFromFile, machine));
    machine->SetCallableFromTasklets("Game", "GetFormFromFile", true);
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction1<StaticFunctionTag, float, const BSFixedString&>("GetGameSettingFloat", "Game", GameScript_st_Game_GetGameSettingFloat, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction1<StaticFunctionTag, int32_t, const BSFixedString&>("GetGameSettingInt", "Game", GameScript_st_Game_GetGameSettingInt, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction1<StaticFunctionTag, BSFixedString, const BSFixedString&>("GetGameSettingString", "Game", GameScript_st_Game_GetGameSettingString, machine));
    {
        ObjectType* playerType;
        NativeFunction0<StaticFunctionTag, Actor*>* player;
        void* memory = AllocA(0x58);
        if (memory) {
            player = new (memory) NativeFunction0<StaticFunctionTag, Actor*>("GetPlayer", "Game", GameScript_st_Game_GetPlayer, NoReturnType());
            AllocationContext typeContext;
            typeContext.Enter(0x12);
            playerType = 0;
            ScriptType playerResult = machine->GetObjectType(0x41, playerType) ? BSScript_TypeInfo_ctor(playerType, false) : ScriptType(ScriptType::kObject);
            ReleaseObjectType(playerType);
            player->returnType = playerResult;
            typeContext.Leave();
        } else {
            player = 0;
        }
        machine->BindNativeMethod(player);
    }
    machine->SetCallableFromTasklets("Game", "GetPlayer", true);
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, ArrayWrapper<Actor*>>("GetPlayerFollowers", "Game", GameScript_st_Game_GetPlayerFollowers, machine));
    machine->BindNativeMethod(Make(AllocA(0x58), BSScript_NativeFunction0_ctor, "GetPlayerGrabbedRef", "Game", GameScript_st_Game_GetPlayerGrabbedRef, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, float>("GetPlayerRadioFrequency", "Game", f_10_st_Game_GetPlayerRadioFrequency_Game_GetPlayerRadioFrequency, machine));
    machine->BindNativeMethod(Make(AllocA(0x58), BSScript_NativeFunction0_ctor_2, "GetPlayersLastRiddenHorse", "Game", GameScript_st_Game_GetPlayersLastRiddenHorse, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, float>("GetRealHoursPassed", "Game", GameScript_st_Game_GetRealHoursPassed, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction1<StaticFunctionTag, uint32_t, uint32_t>("GetXPForLevel", "Game", GameScript_st_Game_GetXPForLevel, machine));
    machine->SetCallableFromTasklets("Game", "GetXPForLevel", true);
    machine->BindNativeMethod(Make(AllocA(0x58), BSScript_NativeFunction2_ctor_2, "IncrementSkill", "Game", GameScript_st_Game_IncrementSkill, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction2<StaticFunctionTag, void, const BSFixedString&, int32_t>("IncrementStat", "Game", GameScript_st_Game_IncrementStat, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, void>("InitializeMarkerDistances", "Game", f_11_st_Game_InitializeMarkerDistances_Game_InitializeMarkerDistances, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, bool>("IsActivateControlsEnabled", "Game", GameScript_st_Game_IsActivateControlsEnabled, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, bool>("IsCamSwitchControlsEnabled", "Game", GameScript_st_Game_IsCamSwitchControlsEnabled, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, bool>("IsFastTravelControlsEnabled", "Game", GameScript_st_Game_IsFastTravelControlsEnabled, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, bool>("IsFastTravelEnabled", "Game", GameScript_st_Game_IsFastTravelEnabled, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, bool>("IsFavoritesControlsEnabled", "Game", GameScript_st_Game_IsFavoritesControlsEnabled, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, bool>("IsFightingControlsEnabled", "Game", GameScript_st_Game_IsFightingControlsEnabled, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, bool>("IsJournalControlsEnabled", "Game", GameScript_st_Game_IsJournalControlsEnabled, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, bool>("IsJumpingControlsEnabled", "Game", GameScript_st_Game_IsJumpingControlsEnabled, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, bool>("IsLookingControlsEnabled", "Game", GameScript_st_Game_IsLookingControlsEnabled, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, bool>("IsMenuControlsEnabled", "Game", GameScript_st_Game_IsMenuControlsEnabled, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, bool>("IsMovementControlsEnabled", "Game", GameScript_st_Game_IsMovementControlsEnabled, machine));
    machine->BindNativeMethod(Make(AllocA(0x58), BSScript_NativeFunction1_ctor_3, "IsPlayerInRadioRange", "Game", f_12_st_Game_IsPlayerInRadioRange_Game_IsPlayerInRadioRange, machine));
    machine->BindNativeMethod(Make(AllocA(0x58), BSScript_NativeFunction1_ctor_3, "IsPlayerListening", "Game", f_13_st_Game_IsPlayerListening_Game_IsPlayerListening, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, bool>("IsPlayerRadioOn", "Game", f_14_st_Game_IsPlayerRadioOn_Game_IsPlayerRadioOn, machine));
    machine->BindNativeMethod(Make(AllocA(0x58), BSScript_NativeFunction1_ctor_4, "IsPluginInstalled", "Game", GameScript_st_Game_IsPluginInstalled, machine));
    machine->SetCallableFromTasklets("Game", "IsPluginInstalled", true);
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, bool>("IsSneakingControlsEnabled", "Game", GameScript_st_Game_IsSneakingControlsEnabled, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, bool>("IsVATSControlsEnabled", "Game", GameScript_st_Game_IsVATSControlsEnabled, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, bool>("IsVATSPlaybackActive", "Game", f_15_st_Game_IsVATSPlaybackActive_Game_IsVATSPlaybackActive, machine));
    machine->BindNativeMethod(Make(AllocA(0x58), BSScript_NativeFunction1_ctor_5, "PassTime", "Game", GameScript_st_Game_PassTime, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeLatentFunction6<StaticFunctionTag, void, const BSFixedString&, bool, bool, bool, bool, bool>("PlayBink", "Game", GameScript_latentST_Game_PlayBink, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, void>("PrecacheCharGen", "Game", f_16_st_Game_PrecacheCharGen_Game_PrecacheCharGen, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, void>("PrecacheCharGenClear", "Game", f_17_st_Game_PrecacheCharGenClear_Game_PrecacheCharGenClear, machine));
    machine->BindNativeMethod(Make(AllocA(0x58), BSScript_NativeFunction1_ctor_6, "QueryStat", "Game", GameScript_st_Game_QueryStat, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, void>("QuitToMainMenu", "Game", GameScript_st_Game_QuitToMainMenu, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, void>("RequestAutosave", "Game", GameScript_st_Game_RequestAutosave, machine));
    machine->BindNativeMethod(Make(AllocA(0x58), BSScript_NativeFunction1_ctor_7, "RequestModel", "Game", GameScript_st_Game_RequestModel, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, void>("RequestSave", "Game", GameScript_st_Game_RequestSave, machine));
    machine->BindNativeMethod(Make(AllocA(0x58), BSScript_NativeFunction2_ctor_3, "RewardPlayerXP", "Game", GameScript_st_Game_RewardPlayerXP, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, void>("ServeTime", "Game", f_18_st_Game_ServeTime_Game_ServeTime, machine));
    machine->BindNativeMethod(Make(AllocA(0x58), BSScript_NativeFunction1_ctor_8, "SetCameraTarget", "Game", f_19_st_Game_SetCameraTarget_Game_SetCameraTarget, machine));
    machine->BindNativeMethod(Make(AllocA(0x58), BSScript_NativeFunction1_ctor_5, "SetCharGenHUDMode", "Game", f_20_st_Game_SetCharGenHUDMode_Game_SetCharGenHUDMode, machine));
    machine->BindNativeMethod(Make(AllocA(0x58), BSScript_NativeFunction3_ctor, "SetInChargen", "Game", f_21_st_Game_SetInChargen_Game_SetInChargen, machine));
    machine->BindNativeMethod(Make(AllocA(0x58), BSScript_NativeFunction2_ctor_4, "ShowPerkVaultBoyOnHUD", "Game", f_22_st_Game_ShowPerkVaultBoyOnHUD_Game_ShowPerkVaultBoyOnHUD, machine));
    machine->SetCallableFromTasklets("Game", "ShowPerkVaultBoyOnHUD", true);
    machine->BindNativeMethod(Make(AllocA(0x58), BSScript_NativeFunction1_ctor_9, "SetInsideMemoryHUDMode", "Game", f_23_st_Game_SetInsideMemoryHUDMode_Game_SetInsideMemoryHUDMode, machine));
    machine->BindNativeMethod(Make(AllocA(0x58), BSScript_NativeFunction1_ctor_9, "SetPlayerAIDriven", "Game", f_24_st_Game_SetPlayerAIDriven_Game_SetPlayerAIDriven, machine));
    machine->BindNativeMethod(Make(AllocM(0x58), BSScript_NativeFunction1_ctor_9, "SetPlayerOnElevator", "Game", f_25_st_Game_SetPlayerOnElevator_Game_SetPlayerOnElevator, machine));
    machine->BindNativeMethod(Make(AllocM(0x58), BSScript_NativeFunction1_ctor_10, "SetPlayerRadioFrequency", "Game", f_26_st_Game_SetPlayerRadioFrequency_Game_SetPlayerRadioFrequency, machine));
    machine->BindNativeMethod(Make(AllocM(0x58), BSScript_NativeFunction1_ctor_9, "SetPlayerReportCrime", "Game", f_27_st_Game_SetPlayerReportCrime_Game_SetPlayerReportCrime, machine));
    machine->BindNativeMethod(Make(AllocM(0x58), BSScript_NativeFunction1_ctor_10, "SetSittingRotation", "Game", GameScript_st_Game_SetSittingRotation, machine));
    machine->BindNativeMethod(Make(AllocM(0x58), BSScript_NativeFunction3_ctor_2, "ShakeCamera", "Game", GameScript_st_Game_ShakeCamera, machine));
    machine->BindNativeMethod(Make(AllocM(0x58), BSScript_NativeFunction3_ctor_3, "ShakeController", "Game", GameScript_st_Game_ShakeController, machine));
    machine->BindNativeMethod(new (AllocM(0x58)) NativeFunction0<StaticFunctionTag, void>("ShowFatigueWarningOnHUD", "Game", f_28_st_Game_ShowFatigueWarningOnHUD_Game_ShowFatigueWarningOnHUD, machine));
    machine->BindNativeMethod(new (AllocH(0x58)) NativeFunction0<StaticFunctionTag, void>("ShowTitleSequenceMenu", "Game", f_29_st_Game_ShowTitleSequenceMenu_Game_ShowTitleSequenceMenu, machine));
    machine->BindNativeMethod(Make(AllocH(0x58), BSScript_NativeFunction0_ctor_3, "HideTitleSequenceMenu", "Game", f_30_st_Game_HideTitleSequenceMenu_Game_HideTitleSequenceMenu, machine));
    machine->BindNativeMethod(Make(AllocH(0x58), BSScript_NativeFunction1_ctor_7, "StartTitleSequence", "Game", f_31_st_Game_StartTitleSequence_Game_StartTitleSequence, machine));
    machine->BindNativeMethod(Make(AllocH(0x58), BSScript_NativeFunction1_ctor_7, "ShowPipboyBootSequence", "Game", f_32_st_Game_ShowPipboyBootSequence_Game_ShowPipboyBootSequence, machine));
    machine->BindNativeMethod(Make(AllocH(0x58), BSScript_NativeFunction0_ctor_3, "ShowPipboyPlugin", "Game", f_33_st_Game_ShowPipboyPlugin_Game_ShowPipboyPlugin, machine));
    machine->BindNativeMethod(Make(AllocH(0x58), BSScript_NativeFunction5_ctor_4, "ShowRaceMenu", "Game", f_34_st_Game_ShowRaceMenu_Game_ShowRaceMenu, machine));
    machine->BindNativeMethod(Make(AllocH(0x58), BSScript_NativeFunction0_ctor_3, "ShowSPECIALMenu", "Game", f_35_st_Game_ShowSPECIALMenu_Game_ShowSPECIALMenu, machine));
    machine->BindNativeMethod(Make(AllocH(0x58), BSScript_NativeFunction1_ctor_8, "ShowTrainingMenu", "Game", f_36_st_Game_ShowTrainingMenu_Game_ShowTrainingMenu, machine));
    machine->BindNativeMethod(Make(AllocH(0x58), BSScript_NativeFunction1_ctor_5, "TriggerScreenBlood", "Game", f_37_st_Game_TriggerScreenBlood_Game_TriggerScreenBlood, machine));
    machine->BindNativeMethod(Make(AllocH(0x58), BSScript_NativeFunction2_ctor_5, "PlayEventCamera", "Game", GameScript_st_Game_PlayEventCamera, machine));
    machine->BindNativeMethod(Make(AllocH(0x58), BSScript_NativeFunction1_ctor, "StartDialogueCameraOrCenterOnTarget", "Game", f_38_st_Game_StartDialogueCameraOrCenterOnTarget_Game_StartDialogueCameraOrCenterOnTarget, machine));
    machine->BindNativeMethod(Make(AllocH(0x58), BSScript_NativeFunction2_ctor_6, "StopDialogueCamera", "Game", f_39_st_Game_StopDialogueCamera_Game_StopDialogueCamera, machine));
    machine->BindNativeMethod(Make(AllocH(0x58), BSScript_NativeFunction1_ctor_9, "TurnPlayerRadioOn", "Game", f_40_st_Game_TurnPlayerRadioOn_Game_TurnPlayerRadioOn, machine));
    machine->BindNativeMethod(Make(AllocH(0x58), BSScript_NativeFunction0_ctor_4, "UsingGamepad", "Game", f_41_st_Game_UsingGamepad_Game_UsingGamepad, machine));
    machine->BindNativeMethod(Make(AllocH(0x58), BSScript_NativeFunction1_ctor_7, "Warning", "Game", GameScript_st_Game_Warning, machine));
    machine->BindNativeMethod(Make(AllocH(0x58), BSScript_NativeFunction0_ctor_5, "GetAggressionAV", "Game", GameScript_st_Game_GetAggressionAV, machine));
    machine->SetCallableFromTasklets("Game", "GetAggressionAV", true);
    machine->BindNativeMethod(Make(AllocH(0x58), BSScript_NativeFunction0_ctor_5, "GetConfidenceAV", "Game", GameScript_st_Game_GetConfidenceAV, machine));
    machine->SetCallableFromTasklets("Game", "GetConfidenceAV", true);
    machine->BindNativeMethod(Make(AllocH(0x58), BSScript_NativeFunction0_ctor_5, "GetSuspiciousAV", "Game", GameScript_st_Game_GetSuspiciousAV, machine));
    machine->SetCallableFromTasklets("Game", "GetSuspiciousAV", true);
    machine->BindNativeMethod(Make(AllocH(0x58), BSScript_NativeFunction0_ctor_5, "GetHealthAV", "Game", GameScript_st_Game_GetHealthAV, machine));
    machine->SetCallableFromTasklets("Game", "GetHealthAV", true);
    machine->BindNativeMethod(Make(AllocH(0x58), BSScript_NativeFunction0_ctor_5, "GetStrengthAV", "Game", GameScript_st_Game_GetStrengthAV, machine));
    machine->SetCallableFromTasklets("Game", "GetStrengthAV", true);
    machine->BindNativeMethod(Make(AllocH(0x58), BSScript_NativeFunction0_ctor_5, "GetPerceptionAV", "Game", GameScript_st_Game_GetPerceptionAV, machine));
    machine->SetCallableFromTasklets("Game", "GetPerceptionAV", true);
    machine->BindNativeMethod(Make(AllocH(0x58), BSScript_NativeFunction0_ctor_5, "GetEnduranceAV", "Game", GameScript_st_Game_GetEnduranceAV, machine));
    machine->SetCallableFromTasklets("Game", "GetEnduranceAV", true);
    machine->BindNativeMethod(Make(AllocH(0x58), BSScript_NativeFunction0_ctor_5, "GetCharismaAV", "Game", GameScript_st_Game_GetCharismaAV, machine));
    machine->SetCallableFromTasklets("Game", "GetCharismaAV", true);
    machine->BindNativeMethod(Make(AllocH(0x58), BSScript_NativeFunction0_ctor_5, "GetIntelligenceAV", "Game", GameScript_st_Game_GetIntelligenceAV, machine));
    machine->SetCallableFromTasklets("Game", "GetIntelligenceAV", true);
    machine->BindNativeMethod(Make(AllocH(0x58), BSScript_NativeFunction0_ctor_5, "GetAgilityAV", "Game", GameScript_st_Game_GetAgilityAV, machine));
    machine->SetCallableFromTasklets("Game", "GetAgilityAV", true);
    machine->BindNativeMethod(Make(AllocH(0x58), BSScript_NativeFunction0_ctor_5, "GetLuckAV", "Game", GameScript_st_Game_GetLuckAV, machine));
    machine->SetCallableFromTasklets("Game", "GetLuckAV", true);
    context.Leave();
}

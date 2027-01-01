#include "f4_common.h"
#include <math.h>

// @f4 0x1404f0f80
// Script::SetActorValueFunction   tesscriptfunctions.cpp:23899
namespace f4m_1404f0f90 {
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

    uint8_t pad08[0x16c - 0x08];
    uint32_t m_avFlags;                 // 16c (bit 2: takes one of a fixed set of whole values)
    uint8_t pad170[0x178 - 0x170];
    uint32_t m_numEnumValues;           // 178
};

// stand-in: ActorValueOwner
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual void vf08(); virtual void vf10(); virtual void vf18();
    virtual void vf20(); virtual void vf28(); virtual void vf30(); virtual void vf38();
    virtual void vf40();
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

// src: string in the executable (console command table: SetValue)
bool Cmd_SetValue_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    ActorValueInfo* info = 0;
    float value = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &info, &value))
        return false;

    if (thisObj && info) {
        if (info->IsEnumeration() && (value != (float)(int)value || value >= (float)info->m_numEnumValues)) {
            if (Script_m_bSystemOutput) {
                ConsoleLog* log = DAT_1458e0ae0;
                log->ConsoleLog_PrintLine("%s - attempt made to set illegal value (%.2f).", info->GetFormEditorID(), value);
            }
            return true;
        }
        thisObj->m_actorValueOwner.SetActorValue(*info, value);
    }
    return true;
}
}   // namespace f4m_1404f0f90

// @f4 0x1404f4680
// Script::ModScaleFunction   tesscriptfunctions.cpp:3738
namespace f4m_1404f4690 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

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
    virtual void vf148(bool arg);       // updates the reference after its 3D changed

    float TESObjectREFR_GetScale();              // the scale of the reference
    void TESObjectREFR_SetScale(float scale);    // sets the scale of the reference
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: ModScale)
bool Cmd_ModScale_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    float scale = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &scale))
        return false;
    if (thisObj) {
        scale += thisObj->TESObjectREFR_GetScale();
        if (scale > 2.0f)
            scale = 2.0f;
        else if (scale < 0.5f)
            scale = 0.5f;
        thisObj->TESObjectREFR_SetScale(scale);
        thisObj->vf148(true);
    }
    return true;
}
}   // namespace f4m_1404f4690

// @f4 0x1404f55e0
// Script::FadeSFXFunction   tesscriptfunctions.cpp:4138
namespace f4m_1404f55f0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: the sound category the effects fade through
struct BSISoundCategory {
};

// stand-in: a fader of a sound category
struct SoundCategoryFader {
    void BSSoundCategoryHandle_ctor(BSISoundCategory* category);         // sets the fader up for a category
    void BSSoundCategoryHandle_Pause(uint32_t volume, int64_t milliseconds);  // fades the category to a volume

    uint64_t m_data;                    // 00
};

// stand-in: the owner of the sound effect category
struct SFXCategoryOwner {
    uint8_t pad00[0x30];
    BSISoundCategory m_category;        // 30
};

// stand-in: the audio settings
struct AudioSettings {
    uint8_t pad000[0x618];
    SFXCategoryOwner* m_sfx;            // 618
};

AudioSettings* BSTSingletonImplicit_QInstance();         // the audio settings singleton
extern const float DAT_142c4b1c0;       // 60.0f

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: FadeSFX)
bool Cmd_FadeSFX_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    float fadeTime = 1.0f;
    if (Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &fadeTime)) {
        SFXCategoryOwner* sfx = BSTSingletonImplicit_QInstance()->m_sfx;
        if (sfx) {
            if (fadeTime > 60.0f)
                fadeTime = 60.0f;
            else if (fadeTime < 0.0f)
                fadeTime = 0.0f;
            SoundCategoryFader fader;
            fader.BSSoundCategoryHandle_ctor(&sfx->m_category);
            fader.BSSoundCategoryHandle_Pause(0, (int64_t)(fadeTime * 1000.0f));
        }
    }
    return true;
}
}   // namespace f4m_1404f55f0

// @f4 0x1404fda60
// Script::AddFlamesFunction   tesscriptfunctions.cpp:9580
namespace f4m_1404fda70 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class NiNode;
class NiCamera;

// stand-in: NiUpdateData
struct NiUpdateData {
    float m_time;                       // 00
    NiCamera* m_camera;                 // 08
    uint64_t m_flags;                   // 10
    uint32_t m_renderObjects;           // 18
};

// stand-in: NiAVObject (virtuals up to the node cast)
class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void vf008(); virtual void vf010(); virtual void vf018();
    virtual NiNode* IsNode();           // 20
};

// stand-in: NiNode
class NiNode : public NiAVObject {
public:
    void NiAVObject_Update(NiUpdateData& data);     // updates the node
};

bool TESObjectREFR_AddAddonNodes(NiNode* root);       // adds flame effects under a node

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
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: AddFlames)
bool Cmd_AddFlames_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    if (thisObj && thisObj->GetCurrent3D()) {
        NiAVObject* obj = thisObj->GetCurrent3D();
        NiNode* node = 0;
        if (obj)
            node = obj->IsNode();
        result = TESObjectREFR_AddAddonNodes(node);
        if (node && result != 0.0f) {
            NiUpdateData data;
            data.m_time = 0;
            data.m_camera = 0;
            data.m_flags = 1;
            data.m_renderObjects = 0;
            node->NiAVObject_Update(data);
        }
        if (Script_m_bSystemOutput)
            DAT_1458e0ae0->ConsoleLog_PrintLine("AddFlames >> %0.2f", result);
    }
    return true;
}
}   // namespace f4m_1404fda70

// @f4 0x140503cf0
// Script::GetIgnoreFriendlyHitsFunction   tesscriptfunctions.cpp:13491
namespace f4m_140503d00 {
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
bool Script_GetIgnoreFriendlyHitsConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);   // the condition (GetIgnoreFriendlyHits)

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetIgnoreFriendlyHits)
bool Cmd_GetIgnoreFriendlyHits_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(thisObj);
    const bool ok = Script_GetIgnoreFriendlyHitsConditionFunction(params, 0, 0, result);
    if (Script_m_bSystemOutput)
        DAT_1458e0ae0->ConsoleLog_PrintLine("%s", result != 0.0f ? "Actor ignores friendly hits" : "Actor counts friendly hits");
    return ok;
}
}   // namespace f4m_140503d00

// @f4 0x140503eb0
// Script::SetActorRefractionFunction   tesscriptfunctions.cpp:13553
namespace f4m_140503ec0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);  // parses the command's parameters

class ActorValueInfo;

// stand-in: ActorValueOwner (the actor value interface of an actor)
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float vf008(ActorValueInfo* value);     // 08: the current value
};

// stand-in: the actor value list
class ActorValueList {
public:
    uint8_t pad00[0x108];
    ActorValueInfo* m_chameleon;        // 108
};

ActorValueList* BSTSingletonImplicit_QInstance_2();        // the actor value list
float MagicSystem_GetInvisibilityMaxRefraction();                  // a refraction setting
float MagicSystem_GetInvisibilityMinRefraction();                  // a refraction setting

// stand-in: AIProcess
class AIProcess {
public:
    void AIProcess_SetScriptRefractionPower(float refraction);   // stores the refraction value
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
    virtual void vf740(bool enable, float refraction);  // 740: sets the refraction shader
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
    virtual void vf7d8();               // 7d8: clears the refraction shader
    virtual void vf7e0(float alpha);    // 7e0

    const char* TESObjectREFR_GetBaseFullName();        // the reference's name

    uint8_t pad08[0x58 - 0x08];
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    ActorValueOwner m_actorValueOwner;  // 58
    uint8_t pad60[0x300 - 0x60];
    AIProcess* m_currentProcess;        // 300
};

// stand-in: PlayerCharacter
class PlayerCharacter : public Actor {
};

extern PlayerCharacter* pPlayer;              // the player

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: SetActorRefraction)
bool Cmd_SetActorRefraction_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    float refraction = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &refraction))
        return false;
    if (!thisObj)
        thisObj = pPlayer;
    const float capped = refraction < 10.0f ? refraction : 10.0f;
    refraction = capped > 0.0f ? capped : 0.0f;
    Actor* actor = dynamic_cast<Actor*>(thisObj);
    if (actor && actor->m_currentProcess) {
        actor->m_currentProcess->AIProcess_SetScriptRefractionPower(refraction);
        ActorValueInfo* value = BSTSingletonImplicit_QInstance_2()->m_chameleon;
        float chameleon = actor->m_actorValueOwner.vf008(value);
        const float floored = chameleon < 0.0f ? 0.0f : chameleon;
        chameleon = floored > 1.0f ? 1.0f : floored;
        if (chameleon > 0.0f && actor == pPlayer) {
            actor->vf7e0(1.0f);
            const float high = MagicSystem_GetInvisibilityMaxRefraction();
            const float low = MagicSystem_GetInvisibilityMinRefraction();
            actor->vf740(true, (1.0f - chameleon * 0.01f) * (high - low) + low);
        } else if (refraction > 0.0f) {
            actor->vf740(true, refraction);
        } else {
            actor->vf740(false, 0.0f);
            actor->vf7d8();
        }
        if (Script_m_bSystemOutput) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->ConsoleLog_PrintLine("%s refraction has been set to %f", thisObj->TESObjectREFR_GetBaseFullName(), refraction);
        }
    }
    return true;
}
}   // namespace f4m_140503ec0

// @f4 0x140507b00
// Script::GetLeveledEncounterValueFunction   tesscriptfunctions.cpp:20731
namespace f4m_140507b10 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: TESObjectREFR (only the level query is used here)
class TESObjectREFR {
public:
    uint16_t TESObjectREFR_GetCalcLevel(bool adjusted);  // the level of the reference
};

float ExtraLevCreaModifier_GetMultiplier(uint32_t difficulty);           // the encounter value multiplier of a difficulty

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: GetLeveledEncounterValue)
bool Cmd_GetLeveledEncounterValue_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    result = 0;
    uint32_t difficulty = 4;
    bool parsed = false;
    if (Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &difficulty)) {
        parsed = true;
        if (thisObj) {
            result = thisObj->TESObjectREFR_GetCalcLevel(false);
            result = floorf(ExtraLevCreaModifier_GetMultiplier(difficulty) * result);
            if (result < 1.0f)
                result = 1.0f;
            if (Script_m_bSystemOutput)
                DAT_1458e0ae0->ConsoleLog_PrintLine("GetLeveledEncounterValue >> %0.2f", result);
        }
    }
    return parsed;
}
}   // namespace f4m_140507b10

// @f4 0x14050d520
// Script::IsSmallBumpFunction   tesscriptfunctions.cpp:22585
namespace f4m_14050d530 {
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

// The IsSmallBump condition, evaluated into result.
bool Script_IsSmallBumpConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsSmallBump", opcode 0x1112; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates the condition on the calling reference, prints True/False when console echo is on, and returns its status.
bool Cmd_IsSmallBump_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                             TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                             uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(refObject);
    bool evaluated = Script_IsSmallBumpConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        const char* answer = "True";
        if (result == 0.0f) {
            answer = "False";
        }
        DAT_1458e0ae0->ConsoleLog_PrintLine("Small Bump is: %s", answer);
    }
    return evaluated;
}
}   // namespace f4m_14050d530

// @f4 0x14050d9d0
// Script::IsRotatingFunction   tesscriptfunctions.cpp:22612
namespace f4m_14050d9e0 {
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

// The IsRotating condition, evaluated into result.
bool Script_IsRotatingConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsRotating", opcode 0x1051; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates the condition on the calling reference, prints True/False when console echo is on, and returns its status.
bool Cmd_IsRotating_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                            TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                            uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(refObject);
    bool evaluated = Script_IsRotatingConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        const char* answer = "True";
        if (result == 0.0f) {
            answer = "False";
        }
        DAT_1458e0ae0->ConsoleLog_PrintLine("The actor is rotating: %s", answer);
    }
    return evaluated;
}
}   // namespace f4m_14050d9e0

// @f4 0x14050f840
// Script::IsInWaterFunction   tesscriptfunctions.cpp:25670
namespace f4m_14050f850 {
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

// The IsInWater condition: 1.0 when the subject is in water.
bool Script_IsInWaterConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsInWater" (help "Returns if an actor is in water or not."), opcode 0x1321; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Evaluates the condition on the calling reference, prints the answer and returns the condition's status.
bool Cmd_IsInWater_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                           TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                           uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(refObject);
    bool evaluated = Script_IsInWaterConditionFunction(params, NULL, NULL, result);
    const char* answer = "false";
    if (result != 0.0f) {
        answer = "true";
    }
    DAT_1458e0ae0->ConsoleLog_PrintLine("IsInWater: %s", answer);
    return evaluated;
}
}   // namespace f4m_14050f850

// @f4 0x14050f8c0
// Script::IsUnderWaterFunction   tesscriptfunctions.cpp:25684
namespace f4m_14050f8d0 {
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

// The IsUnderWater condition: 1.0 when the subject is under water.
bool Script_IsUnderWaterConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsUnderWater" (help "Returns if an actor is under water or not."), opcode 0x1323; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Evaluates the condition on the calling reference, prints the answer and returns the condition's status.
bool Cmd_IsUnderWater_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                              TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                              ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor(refObject);
    bool evaluated = Script_IsUnderWaterConditionFunction(params, NULL, NULL, result);
    const char* answer = "false";
    if (result != 0.0f) {
        answer = "true";
    }
    DAT_1458e0ae0->ConsoleLog_PrintLine("IsUnderWater: %s", answer);
    return evaluated;
}
}   // namespace f4m_14050f8d0

// @f4 0x14050f9d0
// Script::SinFunction   tesscriptfunctions.cpp:16886
namespace f4m_14050f9e0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

class TESObjectREFR;

extern float RAD_TO_DEG;             // degrees per radian
extern float DEG_TO_RAD;             // radians per degree

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: Sin)
bool Cmd_Sin_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    float value = 0;
    int32_t arcSine = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &value,
            &arcSine))
        return false;
    if (arcSine) {
        float clamped = value;
        if (clamped < -1.0f)
            clamped = -1.0f;
        else if (clamped > 1.0f)
            clamped = 1.0f;
        result = asinf(clamped) * RAD_TO_DEG;
        return true;
    }
    result = sinf(value * DEG_TO_RAD);
    return true;
}
}   // namespace f4m_14050f9e0

// @f4 0x14050fab0
// Script::CosFunction   tesscriptfunctions.cpp:16917
namespace f4m_14050fac0 {
bool Script_ParseParameters(void* a, void* b, void* h, void* c, void* d, void* e, void* f, float* value, int32_t* isAngle);

extern float DAT_142c4b1f0;
extern float DAT_142c48d60;
extern float RAD_TO_DEG;
extern float DEG_TO_RAD;

// Runs the lookup and converts its result: an angle cosine back to degrees, or degrees to a cosine.
bool Script_CosFunction(void* a, void* b, void* c, void* d, void* e, void* f, float* result, void* h) {
    float value = 0.0f;
    int32_t isAngle = 0;
    if (!Script_ParseParameters(a, b, h, c, d, e, f, &value, &isAngle)) {
        return false;
    }
    if (isAngle) {
        float clamped = value;
        if (clamped < DAT_142c4b1f0) {
            clamped = DAT_142c4b1f0;
        } else if (clamped > DAT_142c48d60) {
            clamped = DAT_142c48d60;
        }
        *result = acosf(clamped) * RAD_TO_DEG;
    } else {
        *result = cosf(DEG_TO_RAD * value);
    }
    return true;
}
}   // namespace f4m_14050fac0

// @f4 0x14050fc50
// Script::SqrtFunction   tesscriptfunctions.cpp:16973
namespace f4m_14050fc60 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "Sqrt", opcode 0x121c; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Returns the square root of its float argument as the command result.
bool Cmd_Sqrt_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                      TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                      uint32_t& offset)
{
    float value = 0.0f;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &value)) {
        return false;
    }
    result = sqrtf(value);
    return true;
}
}   // namespace f4m_14050fc60

// @f4 0x14050fcd0
// Script::LogFunction   tesscriptfunctions.cpp:16993
namespace f4m_14050fce0 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: Log)
bool Cmd_Log_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    float value = 0;
    float base = 2.7182817f;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &value, &base))
        return false;

    if (base == 1.0f)
        result = 0;
    else
        result = logf(value) / logf(base);
    return true;
}
}   // namespace f4m_14050fce0

// @f4 0x14050fdb0
// Script::AbsFunction   tesscriptfunctions.cpp:17017
namespace f4m_14050fdc0 {
struct SCRIPT_PARAMETER; // src: PDB 1.10.155
struct TESObjectREFR; // src: PDB 1.10.155
struct Script; // src: PDB 1.10.155
struct ScriptLocals; // src: PDB 1.10.155

bool __fastcall Script_ParseParameters(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
    unsigned int *auiOffset, TESObjectREFR *apRefObject, TESObjectREFR *apContainer,
    Script *apScript, ScriptLocals *apScriptLocals, float *afValue);

// Script::AbsFunction  // src: PDB 1.10.155
bool __fastcall Script_AbsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
    TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
    ScriptLocals *apScriptLocals, float *afReturnValue, unsigned int *auiOffset)
{
    float farg = 0.0f;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer,
                       apScript, apScriptLocals, &farg))
        return false;
    *afReturnValue = (float)fabs((double)farg);
    return true;
}
}   // namespace f4m_14050fdc0

// @f4 0x140514ab0
// BGSListForm::ForEachInList<`anonymous namespace'::CheckFlagFunctor>   bgslistform.h:64
namespace f4m_140514ac0 {
// addr: 0x140514ac0
// src: PC_PDB_2019 0x140514ac0
// src: public symbol name BGSListForm::ForEachInList<CheckFlagFunctor>

class TESForm_140514ac0
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual bool Slot46(); // boolean type query; exact name unknown
};

class ScriptLocals_140514ac0
{
public:
    // CheckActionFlag
    bool ScriptLocals_CheckActionFlag(TESForm_140514ac0* apForm, unsigned int aiFlag);
};

// Sets the result to one when the form has the action flag in the script locals.
struct CheckFlagFunctor_140514ac0
{
    void* pScript;          // 0x00
    ScriptLocals_140514ac0* pLocals;  // 0x08
    float* pResult;         // 0x10

    bool operator()(TESForm_140514ac0* apForm)
    {
        TESForm_140514ac0* pObject = apForm->Slot46() ? apForm : 0;
        ScriptLocals_140514ac0* pLoc = pLocals;
        float* pRes = pResult;
        *pRes = 0.0f;
        if (pScript && pLoc && pLoc->ScriptLocals_CheckActionFlag(pObject, 0x100))
            *pRes = 1.0f;
        return *pResult == 0.0f;
    }
};

// A form holding a list of other forms.
class BGSListForm_140514ac0
{
public:
    uint8_t pad00[0x20];
    TESForm_140514ac0** pForms;       // 0x20 array data
    uint32_t uiCapacity;    // 0x28
    uint32_t pad2C;
    uint32_t uiSize;        // 0x30

    // Forward iterator over the form pointers.
    struct Iter_140514ac0
    {
        TESForm_140514ac0** p;
        Iter_140514ac0() : p(0) {}
        Iter_140514ac0(TESForm_140514ac0** ap) : p(ap) {}
        bool operator!=(const Iter_140514ac0& o) const { return p != o.p; }
        Iter_140514ac0& operator++() { ++p; return *this; }
        TESForm_140514ac0* operator*() const { return *p; }
    };
    Iter_140514ac0 begin()
    {
        TESForm_140514ac0** p = 0;
        if (uiSize)
            p = pForms;
        return Iter_140514ac0(p);
    }
    Iter_140514ac0 end() { return Iter_140514ac0(!uiSize ? 0 : pForms + uiSize); }

    void BGSListForm_ForEachInList(CheckFlagFunctor_140514ac0& arFunc);
};

void BGSListForm_140514ac0::BGSListForm_ForEachInList(CheckFlagFunctor_140514ac0& arFunc)
{
    Iter_140514ac0 kIter = begin();
    Iter_140514ac0 kEnd = end();
    for (; kIter != kEnd; ++kIter)
    {
        if (!arFunc(*kIter))
            break;
    }
}
}   // namespace f4m_140514ac0

// @f4 0x140515eb0
// `anonymous namespace'::CheckFlagFunctor::operator()   tesscriptfunctions.cpp:8414
namespace f4m_140515ec0 {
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

class FormQuery;

// src: reasoned name. Asks the query whether it holds the form; 0x100 is the query mode the game passes here.
bool ScriptLocals_CheckActionFlag(FormQuery* query, TESForm* form, uint32_t mode);

// src: reasoned name. A visitor that looks for the first form the query holds and reports it as 1.0.
class FindQueriedFormVisitor {
public:
    uint32_t CheckFlagFunctor_op_call(TESForm* form);

    void* enabled;     // 00
    FormQuery* query;  // 08
    float* result;     // 10
};

// Sets the result to 1.0 when the query holds the form (forms failing the slot 0x2e test are passed as null),
// else 0.0; stops the walk once something was found.
uint32_t FindQueriedFormVisitor::CheckFlagFunctor_op_call(TESForm* form)
{
    TESForm* candidate = form->PassesCollectTest() ? form : 0;
    FormQuery* target = query;
    void* active = enabled;
    float* out = result;
    *out = 0.0f;
    if (active && target && ScriptLocals_CheckActionFlag(target, candidate, 0x100)) {
        *out = 1.0f;
    }
    if (*result != 0.0f) {
        return 0;
    }
    return 1;
}
}   // namespace f4m_140515ec0

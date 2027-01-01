#include "f4_common.h"
#include <new>
#include "Actor.h"
#include "TESObjectREFR.h"
#include <stdint.h>
#include "TESForm.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "SCRIPT_PARAMETER.h"
#include "ScriptLocals.h"
#include "BSFixedString.h"
#include <type_traits>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <intrin.h>
#include "Setting.h"
#include "BSExtraData.h"
#include <float.h>
#include "BSTArray.h"
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include <functional>
#include <memory>
#include "BSScrapArray.h"
#include <atomic>
#include <xutility>
#include "NiObject.h"
#include <stdarg.h>
#include <stddef.h>
#include <emmintrin.h>
#include <algorithm>
#include <vector>

// @f4 0x140517a80
// Script::ToggleHeapTrackingFunction   tesscriptfunctions_console.cpp:2250
namespace f4m_140517a90 {
// Always true (a trivial override).
bool Script_ToggleHeapTrackingFunction()
{
    return true;
}
}   // namespace f4m_140517a90

// @f4 0x140517a90
// Script::TogglePoolTrackingFunction   tesscriptfunctions_console.cpp:2272
namespace f4m_140517aa0 {
// Always true (a trivial override).
bool Script_TogglePoolTrackingFunction()
{
    return true;
}
}   // namespace f4m_140517aa0

// @f4 0x140517aa0
// Script::RumbleManager   tesscriptfunctions_console.cpp:2294
namespace f4m_140517ab0 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;

namespace Rumble
{
enum RUMBLE_TYPE { RUMBLE_LEFT = 0, RUMBLE_RIGHT = 1 };
void AddDiscreteRumble(RUMBLE_TYPE type, float strength, float time) throw();
}

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* params, const char* compiled, unsigned int& offset,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* locals, ...) throw();

    // src: PC_PDB_2019 0x140517ab0
    static bool RumbleManager(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                              TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                              ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

bool Script::RumbleManager(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                           TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                           ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    float fleftStrength = 0.0f;
    float frightStrength = 0.0f;
    float fleftTime = 0.0f;
    float frightTime = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
                         apScriptLocals, &fleftStrength, &frightStrength, &fleftTime, &frightTime))
        return false;
    Rumble::AddDiscreteRumble(Rumble::RUMBLE_RIGHT, fleftStrength, frightStrength);
    Rumble::AddDiscreteRumble(Rumble::RUMBLE_LEFT, fleftTime, frightTime);
    return true;
}
}   // namespace f4m_140517ab0

// @f4 0x140517b60
// Script::InstallMemoryTracker   tesscriptfunctions_console.cpp:2320
namespace f4m_140517b70 {
// Always true (a trivial override).
bool Script_InstallMemoryTracker()
{
    return true;
}
}   // namespace f4m_140517b70

// @f4 0x140517b70
// Script::UninstallMemoryTracker   tesscriptfunctions_console.cpp:2355
namespace f4m_140517b80 {
// Always true (a trivial override).
bool Script_UninstallMemoryTracker()
{
    return true;
}
}   // namespace f4m_140517b80

// @f4 0x140517b80
// Script::CheckMemory   tesscriptfunctions_console.cpp:2374
namespace f4m_140517b90 {
// Always true (a trivial override).
bool Script_CheckMemory()
{
    return true;
}
}   // namespace f4m_140517b90

// @f4 0x140517b90
// Script::SetStackDepth   tesscriptfunctions_console.cpp:6042
namespace f4m_140517ba0 {
// Always true (a trivial override).
bool Script_SetStackDepth()
{
    return true;
}
}   // namespace f4m_140517ba0

// @f4 0x140517ba0
// Script::PlayerSpellBook   tesscriptfunctions_console.cpp:11100
namespace f4m_140517bb0 {
struct Form_140517bb0;

struct FormVtbl_140517bb0
{
    void* pad[0x67];
    uint32_t (*GetStatus)(Form_140517bb0* self);       // 0x338
};

struct Form_140517bb0
{
    FormVtbl_140517bb0* vtbl;

    uint32_t GetStatus() { return vtbl->GetStatus(this); }
};

struct FormList_140517bb0
{
    char pad00[0x2c0];
    Form_140517bb0** data;      // 0x2c0
    char pad2c8[8];
    uint32_t size;              // 0x2d0

    Form_140517bb0** begin() { return size == 0 ? 0 : data; }
    Form_140517bb0** end() { return size == 0 ? 0 : data + size; }
};

extern FormList_140517bb0* DAT_1458cf080;
extern void* pPlayer_f;
extern void* DAT_1458e0ae0;

bool Actor_AddSpell(void* player, Form_140517bb0* form);
void ConsoleLog_PrintLine(void* console, const char* fmt, uint32_t value);

bool Script_PlayerSpellBook()
{
    uint32_t added = 0;
    FormList_140517bb0* list = DAT_1458cf080;
    Form_140517bb0** it = list->begin();
    Form_140517bb0** last = list->end();
    for (; it != last; ++it)
    {
        Form_140517bb0* form = *it;
        if (form)
        {
            uint32_t status = form->GetStatus();
            if ((status & ~3u) == 0 && status != 1 && Actor_AddSpell(pPlayer_f, form))
                ++added;
        }
    }
    ConsoleLog_PrintLine(DAT_1458e0ae0, "%u spells added to Player Character", added);
    return true;
}
}   // namespace f4m_140517bb0

// @f4 0x140517c60
// Script::ToggleConversationStatsFunction   tesscriptfunctions_console.cpp:9479
namespace f4m_140517c70 {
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
extern bool TESTopic_bShowConversationStats;         // whether the conversation statistics overlay is shown

// src: STRING "ToggleConversations" (short name "TCONV", help "Toggle conversation stats"), opcode 0x161;
// this is the command's execute function.
// Shows or hides the conversation statistics and reports the new state on the console.
bool Script_ToggleConversationStatsFunction(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    TESTopic_bShowConversationStats = !TESTopic_bShowConversationStats;
    DAT_1458e0ae0->ConsoleLog_PrintLine("Conversation stats %s", TESTopic_bShowConversationStats ? "shown." : "hidden.");
    return true;
}
}   // namespace f4m_140517c70

// @f4 0x140517cb0
// Script::ToggleFullHelp   tesscriptfunctions_console.cpp:2982
namespace f4m_140517cc0 {
// Always true (a trivial override).
bool Script_ToggleFullHelp()
{
    return true;
}
}   // namespace f4m_140517cc0

// @f4 0x140517cc0
// Script::ToggleCombatStatsFunction   tesscriptfunctions_console.cpp:2388
namespace f4m_140517cd0 {
extern void* DAT_1458e0ae0;
extern const char DAT_142c9c660[];
void ConsoleLog_PrintLine(void*, const char*);

bool Script_ToggleCombatStatsFunction()
{
    ConsoleLog_PrintLine(DAT_1458e0ae0, DAT_142c9c660);
    return true;
}
}   // namespace f4m_140517cd0

// @f4 0x140517cf0
// Script::ToggleMagicStatsFunction   tesscriptfunctions_console.cpp:2997
namespace f4m_140517d00 {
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

bool MagicSystem_GetShowMagicStats();            // whether the magic statistics overlay is shown
void MagicSystem_SetShowMagicStats(bool value);  // sets it

// src: STRING "ToggleMagicStats" (short name "TMS"), opcode 0x11a; this is the command's execute function.
// Shows or hides the magic statistics and reports the new state on the console.
bool Script_ToggleMagicStatsFunction(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    MagicSystem_SetShowMagicStats(!MagicSystem_GetShowMagicStats());
    ConsoleLog* console = DAT_1458e0ae0;
    console->ConsoleLog_PrintLine("Magic stats %s", MagicSystem_GetShowMagicStats() ? "shown." : "hidden.");
    return true;
}
}   // namespace f4m_140517d00

// @f4 0x140517d50
// Script::ToggleGodModeFunction   tesscriptfunctions_console.cpp:9671
namespace f4m_140517d60 {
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

bool PlayerCharacter_IsGodMode();            // whether god mode is on
void PlayerCharacter_SetGodMode(bool value);  // sets it

// src: STRING "ToggleGodMode" (short name "TGM", help "Toggle God mode"), opcode 0x15d; this is the command's execute function.
// Turns god mode on or off and reports the new state on the console.
bool Script_ToggleGodModeFunction(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    PlayerCharacter_SetGodMode(!PlayerCharacter_IsGodMode());
    ConsoleLog* console = DAT_1458e0ae0;
    console->ConsoleLog_PrintLine("God Mode %s", PlayerCharacter_IsGodMode() ? "enabled." : "disabled.");
    return true;
}
}   // namespace f4m_140517d60

// @f4 0x140517db0
// Script::ToggleImmortalModeFunction   tesscriptfunctions_console.cpp:9685
namespace f4m_140517dc0 {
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

bool PlayerCharacter_IsImmortal();            // whether immortal mode is on
void PlayerCharacter_SetImmortal(bool value);  // sets it

// src: STRING "ToggleImmortalMode" (short name "TIM", help "Toggle Immortal mode"), opcode 0x24c; this is the command's execute function.
// Turns immortal mode on or off and reports the new state on the console.
bool Script_ToggleImmortalModeFunction(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    PlayerCharacter_SetImmortal(!PlayerCharacter_IsImmortal());
    ConsoleLog* console = DAT_1458e0ae0;
    console->ConsoleLog_PrintLine("Immortal Mode %s", PlayerCharacter_IsImmortal() ? "enabled." : "disabled.");
    return true;
}
}   // namespace f4m_140517dc0

// @f4 0x140517e10
// Script::ToggleCollisionGeometryFunction   tesscriptfunctions_console.cpp:3013
namespace f4m_140517e20 {
// Always true (a trivial override).
bool Script_ToggleCollisionGeometryFunction()
{
    return true;
}
}   // namespace f4m_140517e20

// @f4 0x140517e20
// Script::ToggleCharControllerShapeFunction   tesscriptfunctions_console.cpp:3076
namespace f4m_140517e30 {
class ActorMode140517e30
{
public:
    char unk000[0x354];
    uint32_t mode;  // 354
};

ActorMode140517e30* Actor_GetCharController(Actor* actor);
void bhkCharacterController_SetShapeType(ActorMode140517e30* target, uint32_t mode);

// src: reasoned name (toggles the reference actor's mode between 0 and 1, leaving other modes as they are)
bool ToggleActorMode(void* context, void* arguments, TESObjectREFR* ref)
{
    if (ref) {
        Actor* actor = dynamic_cast<Actor*>(ref);
        if (actor) {
            ActorMode140517e30* target = Actor_GetCharController(actor);
            if (target) {
                uint32_t mode = target->mode;
                if (mode == 0)
                    mode = 1;
                else if (mode == 1)
                    mode = 0;
                bhkCharacterController_SetShapeType(target, mode);
            }
        }
    }
    return true;
}
}   // namespace f4m_140517e30

// @f4 0x140517eb0
// Script::ToggleMaterialGeometryFunction   tesscriptfunctions_console.cpp:3031
namespace f4m_140517ec0 {
// Always true (a trivial override).
bool Script_ToggleMaterialGeometryFunction()
{
    return true;
}
}   // namespace f4m_140517ec0

// @f4 0x140517ec0
// Script::ToggleStairsGeometryFunction   tesscriptfunctions_console.cpp:3046
namespace f4m_140517ed0 {
// Always true (a trivial override).
bool Script_ToggleStairsGeometryFunction()
{
    return true;
}
}   // namespace f4m_140517ed0

// @f4 0x140517ed0
// Script::ToggleHiResHeightfieldGeometryFunction   tesscriptfunctions_console.cpp:3061
namespace f4m_140517ee0 {
// Always true (a trivial override).
bool Script_ToggleHiResHeightfieldGeometryFunction()
{
    return true;
}
}   // namespace f4m_140517ee0

// @f4 0x140517ee0
// Script::SaveWorldFunction   tesscriptfunctions_console.cpp:9494
namespace f4m_140517ef0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// src: reasoned name (public name of the game's world manager singleton).
class TES {
public:
    void TES_SaveWorld(const char* fileName);  // saves the current Havok world to a file
};

extern TES* tes_f;  // the world manager

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SaveWorld" (help "Save hkWorld <filename>"), opcode 0x17b; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Saves the current Havok world under the given file name.
bool Cmd_SaveWorld_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                           TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                           uint32_t& offset)
{
    char fileName[512];
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, fileName)) {
        return false;
    }
    tes_f->TES_SaveWorld(fileName);
    return true;
}
}   // namespace f4m_140517ef0

// @f4 0x140517f50
// Script::ToggleBordersFunction   tesscriptfunctions_console.cpp:3108
namespace f4m_140517f60 {
// src: PC_PDB_2019 0x140517f60
// Script::ToggleBordersFunction (Shared/TESForms/Gameplay/TESScriptFunctions_Console.cpp): the "tb" console
// command. It flips the land-border flag, tells the world about the new state and prints the result.

// The engine keeps the "echo console command results" switch in a thread-local byte (its .tls offset is 0x830).
extern "C" __declspec(thread) bool g_146a8c830;

// Land borders are on or off for everybody; the console command prints which way it went.
extern bool bBordersOn;

// The singleton of the TES (world) manager and of the console log.
class TES;
extern TES* tes_f;
class ConsoleLog;
extern ConsoleLog* DAT_1458e0ae0;

class TESObjectREFR;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The world manager: the console command asks it to show or hide the land borders.
class TES {
public:
    uint8_t unk00[0x58];
    void* pUnk58;   // 0x58

    void ShowLandBorders(bool abShow);
};

// The console log takes printf-style lines from the console commands.
class ConsoleLog {
public:
    void PrintLine(const char* apFormat, ...);
};

class Script {
public:
    static bool ToggleBordersFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                      TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                      ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

bool Script::ToggleBordersFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                   TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                   ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    bool bShow = bBordersOn ^ 1;
    TES* pTES = tes_f;
    if (pTES->pUnk58)
    {
        bBordersOn = bShow;
    }
    else
    {
        bBordersOn = bShow;
        pTES->ShowLandBorders(bShow);
    }

    if (g_146a8c830)
        DAT_1458e0ae0->PrintLine("Borders -> %s", bBordersOn ? "On" : "Off");

    return true;
}
}   // namespace f4m_140517f60

// @f4 0x140517fe0
// Script::ToggleMenusFunction   tesscriptfunctions_console.cpp:2402
namespace f4m_140517ff0 {
uint64_t Interface3D_Renderer_DisableAll(bool);
uint64_t ConsoleLog_PrintLine(uint64_t, uint64_t, uint64_t);

extern uint64_t DAT_1458d0898;
extern __declspec(thread) uint8_t Script_m_bSystemOutput;
extern unsigned char DAT_142c9a4a0[];
extern unsigned char DAT_142c9a4a4[];
extern unsigned char DAT_142c9c6a0[];
extern uint64_t DAT_1458e0ae0;

uint8_t Script_ToggleMenusFunction()
{
    const uint64_t value41 = DAT_1458d0898;
    const uint8_t value111 = *reinterpret_cast<const uint8_t*>(value41 + 0x248);
    *reinterpret_cast<uint8_t*>(value41 + 0x248) = static_cast<uint8_t>(value111 == 0);
    const uint64_t value271 = DAT_1458d0898;
    const uint8_t value341 = *reinterpret_cast<const uint8_t*>(value271 + 0x248);
    Interface3D_Renderer_DisableAll(value341 == 0);
    const uint8_t value731 = Script_m_bSystemOutput;
    if (!(value731 == 0)) {
        const uint64_t value791 = DAT_1458d0898;
        const uint8_t value1001 = *reinterpret_cast<const uint8_t*>(value791 + 0x248);
        const uint64_t value1181 = DAT_1458e0ae0;
        ConsoleLog_PrintLine(value1181, reinterpret_cast<uintptr_t>(DAT_142c9c6a0), (value1001 != 0) ? reinterpret_cast<uintptr_t>(DAT_142c9a4a0) : reinterpret_cast<uintptr_t>(DAT_142c9a4a4));
    }
    return 1;
}
}   // namespace f4m_140517ff0

// @f4 0x140518070
// Script::ToggleSafeZoneFunction   tesscriptfunctions_console.cpp:2433
namespace f4m_140518080 {
// Always true (a trivial override).
bool Script_ToggleSafeZoneFunction()
{
    return true;
}
}   // namespace f4m_140518080

// @f4 0x140518080
// Script::ToggleSkyFunction   tesscriptfunctions_console.cpp:2451
namespace f4m_140518090 {
class BGSLocalizedString {
    const char* pData;
};

class TESFullName {
public:
    virtual ~TESFullName();
    BGSLocalizedString cFullName;
};

class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    // Flag accessor names are inferred.
    bool ShowsSky() const { return (sCellFlags >> 7) & 1; }
    bool UsesExteriorLighting() const { return (sCellFlags >> 8) & 1; }

    unsigned short sCellFlags;
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};
namespace BSResource { namespace Archive2 { struct StreamOpenedEvent; } }
struct PositionPlayerEvent;
class GridDistantArray;
class GridCellArray;
class NiNode;
class NiDirectionalLight;
class NiFogProperty;

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>,
            public BSTEventSink<PositionPlayerEvent> {
public:
    void SetAtmosphere(TESObjectCELL* apCell);

    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
};
extern TES* tes_f;

class Sky {
public:
    // Mode enumerator names inferred from the interior cell flags.
    enum SKY_MODE { None, Interior, InteriorSky, Full };
    static Sky* GetInstance();
    void SetMode(SKY_MODE aeMode);

    virtual ~Sky();
    // Partial layout: the members before 0x36C are placeholders (meaning unknown).
    uint64_t uiUnknown8, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28, uiUnknown30;
    uint64_t uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58, uiUnknown60;
    uint64_t uiUnknown68, uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88, uiUnknown90;
    uint64_t uiUnknown98, uiUnknownA0, uiUnknownA8, uiUnknownB0, uiUnknownB8, uiUnknownC0;
    uint64_t uiUnknownC8, uiUnknownD0, uiUnknownD8, uiUnknownE0, uiUnknownE8, uiUnknownF0;
    uint64_t uiUnknownF8, uiUnknown100, uiUnknown108, uiUnknown110, uiUnknown118, uiUnknown120;
    uint64_t uiUnknown128, uiUnknown130, uiUnknown138, uiUnknown140, uiUnknown148, uiUnknown150;
    uint64_t uiUnknown158, uiUnknown160, uiUnknown168, uiUnknown170, uiUnknown178, uiUnknown180;
    uint64_t uiUnknown188, uiUnknown190, uiUnknown198, uiUnknown1A0, uiUnknown1A8, uiUnknown1B0;
    uint64_t uiUnknown1B8, uiUnknown1C0, uiUnknown1C8, uiUnknown1D0, uiUnknown1D8, uiUnknown1E0;
    uint64_t uiUnknown1E8, uiUnknown1F0, uiUnknown1F8, uiUnknown200, uiUnknown208, uiUnknown210;
    uint64_t uiUnknown218, uiUnknown220, uiUnknown228, uiUnknown230, uiUnknown238, uiUnknown240;
    uint64_t uiUnknown248, uiUnknown250, uiUnknown258, uiUnknown260, uiUnknown268, uiUnknown270;
    uint64_t uiUnknown278, uiUnknown280, uiUnknown288, uiUnknown290, uiUnknown298, uiUnknown2A0;
    uint64_t uiUnknown2A8, uiUnknown2B0, uiUnknown2B8, uiUnknown2C0, uiUnknown2C8, uiUnknown2D0;
    uint64_t uiUnknown2D8, uiUnknown2E0, uiUnknown2E8, uiUnknown2F0, uiUnknown2F8, uiUnknown300;
    uint64_t uiUnknown308, uiUnknown310, uiUnknown318, uiUnknown320, uiUnknown328, uiUnknown330;
    uint64_t uiUnknown338, uiUnknown340, uiUnknown348, uiUnknown350, uiUnknown358, uiUnknown360;
    uint32_t uiUnknown368;  // meaning unknown
    // SetMode stores its argument here (name is a guess).
    SKY_MODE eMode;
};

class ConsoleLog {
public:
    void PrintLine(const char* apFormat, ...);
};
extern ConsoleLog* DAT_1458e0ae0;
extern __declspec(thread) bool Script_m_bSystemOutput;

struct SCRIPT_PARAMETER;
class ScriptLocals;
class TESObjectREFR;

class Script {
public:
    static bool ToggleSkyFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
        TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
        ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x140518090
bool Script::ToggleSkyFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
    TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
    ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    Sky::SKY_MODE mode;
    if (Sky::GetInstance()->eMode == Sky::None) {
        TESObjectCELL* cell = tes_f->pInteriorCell;
        mode = Sky::Full;
        if (cell) {
            if (!cell->ShowsSky())
                mode = Sky::Interior;
            else if (!cell->UsesExteriorLighting())
                mode = Sky::InteriorSky;
        }
        Sky::GetInstance()->SetMode(mode);
        tes_f->SetAtmosphere(cell);
    } else {
        mode = Sky::None;
        Sky::GetInstance()->SetMode(mode);
    }

    if (Script_m_bSystemOutput)
        DAT_1458e0ae0->PrintLine("Sky -> %s", mode == Sky::None ? "Off" : "On");
    return true;
}
}   // namespace f4m_140518090

// @f4 0x140518160
// Script::ToggleCollisionFunction   tesscriptfunctions_console.cpp:2490
namespace f4m_140518170 {
uint64_t TES_ToggleCollision(uint64_t);
uint64_t ConsoleLog_PrintLine(uint64_t, uint64_t, uint64_t);
uint64_t TESObjectREFR_GetNoCollision(uint64_t);
uint64_t TESObjectREFR_SetNoCollision(uint64_t, bool);

extern uint64_t tes_f;
extern __declspec(thread) uint8_t Script_m_bSystemOutput;
extern uint8_t TES_bCollisionDisable;
extern uint64_t DAT_1458e0ae0;
extern unsigned char DAT_142c9a4a4[];
extern unsigned char DAT_142c9a4a0[];
extern unsigned char DAT_142c9c6c0[];

uint8_t Script_ToggleCollisionFunction(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (!(arg3 == 0)) {
        const uint64_t callResult171 = TESObjectREFR_GetNoCollision(arg3);
        TESObjectREFR_SetNoCollision(arg3, static_cast<uint8_t>(callResult171) == 0);
    } else {
        const uint64_t value431 = tes_f;
        TES_ToggleCollision(value431);
        const uint8_t value791 = Script_m_bSystemOutput;
        if (!(value791 == 0)) {
            const uint8_t value851 = TES_bCollisionDisable;
            const uint64_t value921 = DAT_1458e0ae0;
            ConsoleLog_PrintLine(value921, reinterpret_cast<uintptr_t>(DAT_142c9c6c0), (value851 != 0) ? reinterpret_cast<uintptr_t>(DAT_142c9a4a4) : reinterpret_cast<uintptr_t>(DAT_142c9a4a0));
        }
    }
    return 1;
}
}   // namespace f4m_140518170

// @f4 0x1405181f0
// Script::ToggleWireframeFunction   tesscriptfunctions_console.cpp:2521
namespace f4m_140518200 {
// A reference.  src: RTTI
class TESObjectREFR;
// A console command parameter.  src: modding community (Buffout 4 PDB)
struct SCRIPT_PARAMETER;
// The local variables of a running script.  src: modding community (Buffout 4 PDB)
class ScriptLocals;

// The console's output.  src: modding community (Buffout 4 PDB)
class ConsoleLog {
public:
    // ConsoleLog::PrintLine  // src: modding community (Buffout 4 PDB)
    void ConsoleLog_PrintLine(const char* format, ...);
};

// The console's output.  src: reasoned
extern ConsoleLog* DAT_1458e0ae0;
// Whether the console prints the results of its commands on this thread.  src: reasoned
extern __declspec(thread) bool Script_m_bSystemOutput;
// The words the console prints for a switch that is on and off.  src: reasoned
extern const char DAT_142c9a4a0[];
extern const char DAT_142c9a4a4[];

// A console script.  src: RTTI
class Script {
public:
    // Script::ToggleWireframeFunction  // src: modding community (Buffout 4 PDB)
    static bool ToggleWireframeFunction(SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* thisObject,
                       TESObjectREFR* containingObject, Script* script, ScriptLocals* locals, float& result,
                       uint32_t& offset);
};

// The renderer's debug switches.  src: reasoned
struct RendererDebug {
    uint8_t pad000[0x226];
    bool wireframe;         // src: reasoned (+0x226)
    bool wireframeChanged;  // src: reasoned (+0x227)
};

// The renderer's debug switches.  src: reasoned
extern RendererDebug* BSShaderManager_St;

// The console command that turns wireframe drawing on or off.
bool Script::ToggleWireframeFunction(SCRIPT_PARAMETER*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, float&, uint32_t&)
{
    RendererDebug* renderer = BSShaderManager_St;
    renderer->wireframeChanged = false;
    renderer->wireframe = !renderer->wireframe;
    if (Script_m_bSystemOutput) {
        DAT_1458e0ae0->ConsoleLog_PrintLine("Wireframe -> %s", !renderer->wireframe ? DAT_142c9a4a4 : DAT_142c9a4a0);
    }
    return true;
}
}   // namespace f4m_140518200

// @f4 0x140518270
// Script::ToggleDebugTextFunction   tesscriptfunctions_console.cpp:2602
namespace f4m_140518280 {
// Always true (a trivial override).
bool Script_ToggleDebugTextFunction()
{
    return true;
}
}   // namespace f4m_140518280

// @f4 0x140518280
// Script::ToggleEventLogFunction   tesscriptfunctions_console.cpp:2619
namespace f4m_140518290 {
// Always true (a trivial override).
bool Script_ToggleEventLogFunction()
{
    return true;
}
}   // namespace f4m_140518290

// @f4 0x140518290
// Script::SetDebugTextFunction   tesscriptfunctions_console.cpp:2636
namespace f4m_1405182a0 {
// Always true (a trivial override).
bool Script_SetDebugTextFunction()
{
    return true;
}
}   // namespace f4m_1405182a0

// @f4 0x1405182a0
// Script::GetDebugTextFunction   tesscriptfunctions_console.cpp:2676
namespace f4m_1405182b0 {
// Always true (a trivial override).
bool Script_GetDebugTextFunction()
{
    return true;
}
}   // namespace f4m_1405182b0

// @f4 0x1405182b0
// Script::RunMemoryPass   tesscriptfunctions_console.cpp:2800
namespace f4m_1405182c0 {
// Always true (a trivial override).
bool Script_RunMemoryPass()
{
    return true;
}
}   // namespace f4m_1405182c0

// @f4 0x1405182c0
// Script::ToggleLiteBriteFunction   tesscriptfunctions_console.cpp:2577
namespace f4m_1405182d0 {
extern uint8_t DAT_146721bc5;

uint8_t Script_ToggleLiteBriteFunction()
{
    const uint8_t value1 = DAT_146721bc5;
    DAT_146721bc5 = static_cast<uint8_t>(value1 == 0);
    return 1;
}
}   // namespace f4m_1405182d0

// @f4 0x1405182e0
// Script::ShowScenegraphFunction   tesscriptfunctions_console.cpp:2832
namespace f4m_1405182f0 {
// Always true (a trivial override).
bool Script_ShowScenegraphFunction()
{
    return true;
}
}   // namespace f4m_1405182f0

// @f4 0x1405182f0
// Script::ShowFullScenegraphFunction   tesscriptfunctions_console.cpp:2945
namespace f4m_140518300 {
// Always true (a trivial override).
bool Script_ShowFullScenegraphFunction()
{
    return true;
}
}   // namespace f4m_140518300

// @f4 0x140518300
// Script::ToggleLODLandFunction   tesscriptfunctions_console.cpp:3553
namespace f4m_140518310 {
class NiNode;
class NiTimeController;
class NiExtraData;
class NiCollisionObject;
class NiRTTI;
class NiStream;
class NiCloningProcess;
class NiObjectGroup;
class NiViewerStringsArray;
class NiUpdateData;
class NiCullingProcess;
class NiAVObject;
class BSFlattenedBoneTree;
class BSFlattenedBoneRef;

class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& arPoint)
    {
        Set(arPoint.x, arPoint.y, arPoint.z, arPoint.w);
        return *this;
    }
    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }
    float x, y, z, w;  // src: reasoned (NiPoint3's x, y, z plus w)
};

class NiMatrix3
{
public:
    NiMatrix3() {}
    NiMatrix3(const NiMatrix3& arMat)
    {
        _mm_store_ps(&m_pEntry[0].x, _mm_load_ps(&arMat.m_pEntry[0].x));
        _mm_store_ps(&m_pEntry[1].x, _mm_load_ps(&arMat.m_pEntry[1].x));
        _mm_store_ps(&m_pEntry[2].x, _mm_load_ps(&arMat.m_pEntry[2].x));
    }
    NiMatrix3& operator=(const NiMatrix3& arMat)
    {
        for (int i = 0; i < 3; ++i)
            m_pEntry[i] = arMat.m_pEntry[i];
        return *this;
    }

    NiPoint4 m_pEntry[3];  // src: reasoned (Gamebryo NiMatrix3 rows)

};

class NiTransform
{
public:
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

class NiBound
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual void* IsSwitchNode();
    virtual void* IsFadeNode();
    virtual void* IsMultiBoundNode();
    virtual void* IsGeometry();
    virtual void* IsTriShape();
    virtual void* IsDynamicTriShape();
    virtual void* IsSegmentedTriShape();
    virtual void* IsSubIndexTriShape();
    virtual void* IsEffect();
    virtual void* IsLight();
    virtual void* IsNiCamera();
    virtual void* IsBoneNode();
    virtual void* IsParticleSystem();
    virtual void* IsLODNode();
    virtual void* IsBSLODTriShape();
    virtual void* IsFlattenedBoneTree();
    virtual void* IsShaderProperty();
    virtual void* IsAlphaProperty();
    virtual void* IsVertexDesc();
    virtual void* IsWaterObject();
    virtual NiObject* CreateClone(NiCloningProcess& arCloning);
    virtual void LoadBinary(NiStream& arStream);
    virtual void LinkObject(NiStream& arStream);
    virtual bool RegisterStreamables(NiStream& arStream);
    virtual void SaveBinary(NiStream& arStream);
    virtual bool IsEqual(NiObject* apObject);
    virtual void ProcessClone(NiCloningProcess& arCloning);
    virtual void PostLinkObject(NiStream& arStream);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual uint32_t GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup* apGroup);
    virtual void* IsControllerManager();
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiTimeController* m_spControllers;
    NiExtraData** m_ppkExtra;
};

class NiAVObject : public NiObjectNET
{
public:
    virtual void UpdateControllers(NiUpdateData& arData);
    virtual void PerformOp(void* apOp);
    virtual void AttachProperty(void* apProperty);
    virtual void SetMaterialNeedsUpdate(bool abNeedsUpdate);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool abFlag);
    virtual void SetSelectiveUpdateFlags(bool& arSelectiveUpdate, bool abSelectiveUpdateTransforms, bool& arRigid);
    virtual void SetSelectiveUpdatePropertyControllers(bool abFlag);
    virtual void SetAppCulled(bool abAppCulled);
    virtual NiAVObject* GetObjectByName(const BSFixedString& arName);

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiCollisionObject* m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    uint8_t eMultType;
    uint8_t cMeshLODFadingLevel;
    uint8_t ucCurrentMeshLODLevel;
    uint8_t ucPreviousMeshLODLevel;
};

class NiCamera : public NiAVObject
{
};

class BSSceneGraph
{
public:
    std::aligned_storage<0x140, 8>::type sceneGraphData;  // src: reasoned (scene graph members preceding the camera)
    NiCamera* spCamera;
};

class TESObjectREFR;
class TESWorldSpace;
class TES;
class PlayerCharacter
{
public:
    std::aligned_storage<0x8b0, 8>::type playerData;  // src: reasoned (player members preceding the cached worldspace)
    TESWorldSpace* pCachedWorldSpace;  // src: reasoned (fallback worldspace of the player)
};

class TES
{
public:
    TESWorldSpace* GetWorldSpace() const;
};

class BGSTerrainManager
{
public:
    struct CullState
    {
        bool bCullRoot;       // src: reasoned (set by "all")
        bool bCullLand;
        bool bCullTrees;
        bool bCullObjects;
        bool bCullInstanced;
    };

    enum UPDATE_TYPE
    {
        UPDATE_TYPE_0,
        UPDATE_TYPE_1,
        UPDATE_TYPE_2  // src: reasoned (value used for a forced update)
    };

    void SetCullState(const CullState& arState);
    void Update(const NiPoint3& arPos, const UPDATE_TYPE& arType, bool abFlag);

    std::aligned_storage<0x35, 1>::type terrainData;  // src: reasoned (terrain manager members preceding the cull state)
    CullState kActiveCullState;   // src: reasoned
    bool bHasActiveCullState;     // src: reasoned
};

class TESWorldSpace
{
public:
    BGSTerrainManager* GetTerrainManager(bool abCreate);
};

class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};


extern TES* tes_f;
extern PlayerCharacter* pPlayer_f;
extern const char* DAT_14374d8c8;
extern ConsoleLog* DAT_1458e0ae0;
extern NiAVObject* BGSTerrainManager_spWaterNode;
extern BSSceneGraph* Main_spWorldRoot;
extern const char DAT_142c9ca10[];

void BGSTerrainManager_RestoreCullState(BGSTerrainManager* apManager);
TESWorldSpace* TESForm_GetFormByEditorID(const char* apEditorID);

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
        unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
        ScriptLocals* apScriptLocals, ...);
    static bool ToggleLODLandFunction(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams,
        TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
        ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x140518310
bool Script::ToggleLODLandFunction(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams,
    TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
    ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    char param2[512];
    char param1[512];
    char param0[512];
    char input[512];
    param2[0] = 0;
    param1[0] = 0;
    param0[0] = 0;
    input[0] = 0;

    if (apParameters && !ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer,
            apScript, apScriptLocals, input, param0, param1, param2))
    {
        return false;
    }

    TESWorldSpace* pWorld = tes_f->GetWorldSpace();
    if (!pWorld)
    {
        pWorld = pPlayer_f->pCachedWorldSpace;
        if (!pWorld)
        {
            pWorld = TESForm_GetFormByEditorID(DAT_14374d8c8);
        }
    }
    BGSTerrainManager* pManager = 0;
    if (pWorld)
    {
        pManager = pWorld->GetTerrainManager(false);
    }
    if (!pManager)
    {
        return true;
    }
    {
        bool bToggleWater = pManager->bHasActiveCullState;
        if (bToggleWater)
        {
            if (&pManager->kActiveCullState)
            {
                DAT_1458e0ae0->PrintLine("Re-enabling LOD.");
                BGSTerrainManager_RestoreCullState(pManager);
                goto finished;
            }
            bToggleWater = false;
        }
        else
        {
            bToggleWater = false;
        }
        {
            BGSTerrainManager::CullState cs;
            cs.bCullRoot = false;
            cs.bCullLand = false;
            cs.bCullTrees = false;
            cs.bCullObjects = false;
            cs.bCullInstanced = false;

            if (!input[0] || !strcmp(input, "all"))
            {
                DAT_1458e0ae0->PrintLine("Toggling all LOD.");
                bToggleWater = true;
                cs.bCullRoot = true;
            }
            if (!strcmp(input, "water"))
            {
                DAT_1458e0ae0->PrintLine("Toggling water.");
                bToggleWater = true;
            }
            if (!strcmp(input, "land"))
            {
                DAT_1458e0ae0->PrintLine("Toggling land.");
                cs.bCullLand = true;
            }
            if (!strcmp(input, "trees"))
            {
                DAT_1458e0ae0->PrintLine("Toggling trees.");
                cs.bCullTrees = true;
            }
            if (!strcmp(input, "objects") || !strcmp(input, "buildings"))
            {
                DAT_1458e0ae0->PrintLine("Toggling objects.");
                cs.bCullObjects = true;
            }
            if (!strcmp(input, "inst"))
            {
                DAT_1458e0ae0->PrintLine("Toggling instanced LOD.");
                cs.bCullInstanced = true;
            }

            if (!bToggleWater && !cs.bCullLand && !cs.bCullObjects && !cs.bCullTrees && !cs.bCullInstanced &&
                !cs.bCullRoot)
            {
                DAT_1458e0ae0->PrintLine(DAT_142c9ca10);
            }
            else
            {
                if (BGSTerrainManager_spWaterNode && bToggleWater)
                {
                    BGSTerrainManager_spWaterNode->SetAppCulled(!(BGSTerrainManager_spWaterNode->m_uFlags & 1));
                }
                pManager->SetCullState(cs);
                BGSTerrainManager::UPDATE_TYPE eType = BGSTerrainManager::UPDATE_TYPE_2;
                pManager->Update(Main_spWorldRoot->spCamera->m_kWorld.translate, eType, false);
            }
        }
    }
finished:
    return true;
}
}   // namespace f4m_140518310

// @f4 0x140518e00
// Script::CharacterLight   tesscriptfunctions_console.cpp:3996
namespace f4m_140518e10 {
struct LightingReference;
struct LightingNode;

struct LightingRefVTable {
    void* formSlots[58];
    const char* (*getEditorID)(LightingReference*);
    void* referenceSlots[80];
    LightingNode* (*get3DForView)(LightingReference*, bool firstPerson);
    LightingNode* (*get3D)(LightingReference*);
};

struct LightingReference {
    LightingRefVTable* methods;
    unsigned char referenceState[0xd8];
    LightingReference* baseObject;
};

struct LightingConsole {
    void ConsoleLog_PrintLine(const char* format, ...);
};

extern LightingConsole* DAT_1458e0ae0;
extern LightingReference* pPlayer_f;
extern bool DAT_146721bd0;
extern float DAT_146721f40;
extern float DAT_146721f44;
extern bool Script_ParseParameters(void*, void*, unsigned int*, LightingReference*, void*, void*, void*, ...);
extern void BSShaderProperty_SetFlagRecurse(LightingNode*, unsigned int, bool, bool, unsigned int);

bool Script_CharacterLight(void* params, void* scriptData, LightingReference* subject, void* containingRef,
                   void* script, void* locals, double* result, unsigned int* offset)
{
    char command[512], amount[512], thirdArg[512], fourthArg[512];
    command[0] = amount[0] = thirdArg[0] = fourthArg[0] = 0;
    if (params && !Script_ParseParameters(params, scriptData, offset, subject, containingRef, script, locals,
                                 command, amount, thirdArg, fourthArg))
        return false;
    if (!params || !command[0]) {
        DAT_1458e0ae0->ConsoleLog_PrintLine("cl - character light. usage:");
        DAT_1458e0ae0->ConsoleLog_PrintLine(" cl [on|off|toggle] - enable/disable globally (currently %s)", DAT_146721bd0 ? "ON" : "OFF");
        DAT_1458e0ae0->ConsoleLog_PrintLine(" cl apply - apply character lighting to selected ref");
        DAT_1458e0ae0->ConsoleLog_PrintLine(" cl remove - remove character lighting from selected ref");
        DAT_1458e0ae0->ConsoleLog_PrintLine(" cl rim <amount> - alter rim brightness (currently %f)", DAT_146721f40);
        DAT_1458e0ae0->ConsoleLog_PrintLine(" cl fill <amount> - alter fill brightness (currently %f)", DAT_146721f44);
        DAT_1458e0ae0->ConsoleLog_PrintLine(" cl [fpon|fpoff] - enable/disable on player first person geometry");
    } else if (strcmp(command, "toggle") == 0) {
        DAT_146721bd0 = !DAT_146721bd0;
        DAT_1458e0ae0->ConsoleLog_PrintLine("Character lighting is now %s.", DAT_146721bd0 ? "ON" : "OFF");
    } else if (strcmp(command, "on") == 0) {
        DAT_146721bd0 = true;
        DAT_1458e0ae0->ConsoleLog_PrintLine("Character lighting is now ON.");
    } else if (strcmp(command, "off") == 0) {
        DAT_146721bd0 = false;
        DAT_1458e0ae0->ConsoleLog_PrintLine("Character lighting is now OFF.");
    } else if (strcmp(command, "apply") == 0) {
        if (subject && subject->methods->get3D(subject)) {
            BSShaderProperty_SetFlagRecurse(subject->methods->get3D(subject), 28, true, false, 54);
            LightingConsole* console = DAT_1458e0ae0;
            console->ConsoleLog_PrintLine("Added character lighting to %s (%s).",
                    subject->methods->getEditorID(subject), subject->baseObject->methods->getEditorID(subject->baseObject));
        } else {
            DAT_1458e0ae0->ConsoleLog_PrintLine("Nothing selected.");
        }
    } else if (strcmp(command, "remove") == 0) {
        if (subject && subject->methods->get3D(subject)) {
            BSShaderProperty_SetFlagRecurse(subject->methods->get3D(subject), 28, false, false, 54);
            LightingConsole* console = DAT_1458e0ae0;
            console->ConsoleLog_PrintLine("Removed character lighting from %s (%s).",
                    subject->methods->getEditorID(subject), subject->baseObject->methods->getEditorID(subject->baseObject));
        } else {
            DAT_1458e0ae0->ConsoleLog_PrintLine("Nothing selected.");
        }
    } else if (strcmp(command, "rim") == 0) {
        float previous = DAT_146721f40;
        DAT_146721f40 = static_cast<float>(atof(amount));
        DAT_1458e0ae0->ConsoleLog_PrintLine("Changed character light RIM strength from %f to %f", previous, DAT_146721f40);
    } else if (strcmp(command, "fill") == 0) {
        float previous = DAT_146721f44;
        DAT_146721f44 = static_cast<float>(atof(amount));
        DAT_1458e0ae0->ConsoleLog_PrintLine("Changed character light FILL strength from %f to %f", previous, DAT_146721f44);
    } else if (strcmp(command, "fpon") == 0) {
        BSShaderProperty_SetFlagRecurse(pPlayer_f->methods->get3DForView(pPlayer_f, true), 28, true, false, 54);
        DAT_1458e0ae0->ConsoleLog_PrintLine("Character light ENABLED on player first person.");
    } else if (strcmp(command, "fpoff") == 0) {
        BSShaderProperty_SetFlagRecurse(pPlayer_f->methods->get3DForView(pPlayer_f, true), 28, false, false, 54);
        DAT_1458e0ae0->ConsoleLog_PrintLine("Character light DISABLED on player first person.");
    }
    return true;
}
}   // namespace f4m_140518e10

// @f4 0x1405195b0
// Script::VatsTarget   tesscriptfunctions_console.cpp:4241
namespace f4m_1405195c0 {
struct SCRIPT_PARAMETER;
class ScriptLocals;
class NiAVObject;

// src: PC_PDB_2019 0x1405195c0
class TESObjectREFR {
public:
    NiAVObject* Get3D() const
    {
        // src: reasoned from the virtual dispatch for the reference's 3D.
        const size_t get3DSlot = 140;
        typedef NiAVObject* (*Get3DFunction)(const TESObjectREFR*);
        return reinterpret_cast<Get3DFunction>(virtualFunctions[get3DSlot])(this);
    }

private:
    typedef void (*VirtualFunction)();
    const VirtualFunction* virtualFunctions;
};

// src: PC_PDB_2019 0x1404e37d0
class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER*, const char*, unsigned int&,
                                TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, ...);
    static bool VatsTarget(const SCRIPT_PARAMETER*, const char*, TESObjectREFR*, TESObjectREFR*,
                           Script*, ScriptLocals*, float&, unsigned int&);
};

extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

// src: PC_PDB_2019 0x141b0f2e0
class MemoryManager {
public:
    void Deallocate(void* memory, bool aligned);
    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);
};

extern void* AllocateDefaultAlignedBytes(size_t size);

// src: PC_PDB_2019 0x1401e7d70
class VatsEffectTarget {
public:
    ~VatsEffectTarget();
    void HighlightPart(unsigned int segment);
    void HighlightPart(unsigned int segment, unsigned int subsegment);

    // src: reasoned from the intrusive ownership operations.
    long refCount;
};

extern "C" VatsEffectTarget* VatsEffectTarget_ctor(void* storage, NiAVObject* object);

// src: PC_PDB_2019 0x1401e83e0
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    explicit BSTSmartPointer(T* object) : object(object)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }

    void Release()
    {
        T* target = object;
        if (target && _InterlockedDecrement(&target->refCount) == 0) {
            target->~T();
            MemoryManager::GetSingleton()->Deallocate(target, false);
        }
    }

    T* operator->() const { return object; }

private:
    T* object;
};

// src: PC_PDB_2019 0x1401e83e0
class VatsEffectControl {
public:
    static void ClearTargets();
    static void Disable(bool);
    static void Enable(bool, bool);
    static void AddTarget(const BSTSmartPointer<VatsEffectTarget>&);
};

// src: PC_PDB_2019 0x141262e90
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);
};

extern "C" ConsoleLog* DAT_1458e0ae0;

// src: PC_PDB_2019 0x1405195c0
bool Script::VatsTarget(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                        TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                        ScriptLocals* apScriptLocals, float&, unsigned int& auiOffset)
{
    char input[512];
    input[0] = '\0';
    if (apParameters && !ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
                                         apContainer, apScript, apScriptLocals, input))
        return false;

    if (strcmp(input, "disable") == 0) {
        VatsEffectControl::ClearTargets();
        VatsEffectControl::Disable(true);
        return true;
    }

    if (apRefObject) {
        NiAVObject* object = apRefObject->Get3D();
        if (object) {
            // src: reasoned from the target allocator's object size.
            const size_t targetSize = 0xa8;
            if (strcmp(input, "on") == 0 ||
                strcmp(input, "") == 0) {
                void* storage = AllocateDefaultAlignedBytes(targetSize);
                BSTSmartPointer<VatsEffectTarget> sptarget(
                    storage ? VatsEffectTarget_ctor(storage, object) : nullptr);
                VatsEffectControl::AddTarget(sptarget);
                VatsEffectControl::Enable(true, false);
                sptarget.Release();
            } else if (strcmp(input, "off") == 0) {
                VatsEffectControl::Disable(true);
                return true;
            } else if (isdigit(static_cast<unsigned char>(input[0]))) {
                VatsEffectControl::ClearTargets();
                void* storage = AllocateDefaultAlignedBytes(targetSize);
                BSTSmartPointer<VatsEffectTarget> sptarget(
                    storage ? VatsEffectTarget_ctor(storage, object) : nullptr);
                char* separator = strchr(input, '.');
                if (separator) {
                    *separator = '\n';
                    unsigned int segment = static_cast<unsigned int>(atoi(input));
                    unsigned int subsegment = static_cast<unsigned int>(atoi(separator + 1));
                    sptarget->HighlightPart(segment, subsegment);
                    DAT_1458e0ae0->PrintLine("Highlighting segment %u, subsegment %u.", segment,
                                           subsegment);
                } else {
                    unsigned int segment = static_cast<unsigned int>(atoi(input));
                    sptarget->HighlightPart(segment);
                    DAT_1458e0ae0->PrintLine("Highlighting segment %u.", segment);
                }
                VatsEffectControl::AddTarget(sptarget);
                VatsEffectControl::Enable(true, false);
                sptarget.Release();
            } else {
                DAT_1458e0ae0->PrintLine("Unknown vats target command.");
            }
        } else {
            DAT_1458e0ae0->PrintLine("Could not get 3D.");
        }
    } else {
        DAT_1458e0ae0->PrintLine("Pick a ref first.");
    }
    return true;
}
}   // namespace f4m_1405195c0

// @f4 0x1405198d0
// Script::ToggleAO   tesscriptfunctions_console.cpp:4320
namespace f4m_1405198e0 {
// Console command that controls screen-space ambient occlusion: "on", "off", "default",
// "debug", "blur" or a lighting strength, followed by optional radius and blur sigma.
// Prints the current settings when the effect is active.

struct ScriptParameter;
struct ScriptData;
struct ObjectReference;
struct Script;
struct ScriptLocals;
struct ConsoleLog;

struct AmbientOcclusionShader {
    virtual void EffectOperation0();
    virtual void EffectOperation1();
    virtual void EffectOperation2();
    virtual void EffectOperation3();
    virtual void EffectOperation4();
    virtual void EffectOperation5();
    virtual void EffectOperation6();
    virtual void EffectOperation7();
    virtual bool IsActive();
    bool enabled;   // 08
};

struct ShaderState {
    uint8_t effectSlots[0x228];
    AmbientOcclusionShader* ambientOcclusion;   // 228
};

struct ShaderManager {
    void* vtable;          // 00
    void* renderer;        // 08
    void* shaderTable;     // 10
    ShaderState* state;   // 18
};

extern ShaderManager* ImageSpaceManager_pInstance;
extern ConsoleLog* DAT_1458e0ae0;
extern const char DAT_142c9d030[];   // usage text

extern bool ImageSpaceEffectAmbientOcclusion_bBlurEnabled;    // blur pass enabled
extern float DAT_1438c98b8;   // default lighting strength
extern float DAT_1438c98d0;   // default radius
extern float DAT_1438c98e8;   // default blur sigma
extern float ImageSpaceEffectAmbientOcclusion_fLightingStrength;   // lighting strength
extern float ImageSpaceEffectAmbientOcclusion_fRadius;   // radius
extern float ImageSpaceEffectAmbientOcclusion_fBlurSigma;   // blur sigma

bool Script_ParseParameters(const ScriptParameter* parameters, const ScriptData* data, uint32_t* offset, ObjectReference* object,
                   ObjectReference* container, Script* script, ScriptLocals* locals, ...);
bool Interface3D_Renderer_Offscreen_QDebugMode();
void Interface3D_Renderer_Offscreen_SetDebugMode(bool enable, int32_t unused, int32_t channel);
void ConsoleLog_PrintLine(ConsoleLog* log, const char* format, ...);
bool ImageSpaceEffectAmbientOcclusion_SetBlurSigma(float sigma);

bool Script_ToggleAO(const ScriptParameter* parameters, const ScriptData* data, ObjectReference* object,
                   ObjectReference* container, Script* script, ScriptLocals* locals, double* result, uint32_t* offset)
{
    char mode[512];
    char radius[512];
    char sigma[512];
    char strength[512];
    sigma[0] = 0;
    radius[0] = 0;
    strength[0] = 0;
    mode[0] = 0;
    if (parameters && !Script_ParseParameters(parameters, data, offset, object, container, script, locals, mode, strength, radius, sigma))
        return false;

    AmbientOcclusionShader* shader = ImageSpaceManager_pInstance->state->ambientOcclusion;
    if (strcmp(mode, "") == 0) {
        ConsoleLog_PrintLine(DAT_1458e0ae0, DAT_142c9d030);
    } else {
        if (strcmp(mode, "on") == 0) {
            shader->enabled = true;
            ConsoleLog_PrintLine(DAT_1458e0ae0, "SSAO is now ON.");
        } else if (strcmp(mode, "off") == 0) {
            shader->enabled = false;
            ConsoleLog_PrintLine(DAT_1458e0ae0, "SSAO is now OFF.");
        } else if (strcmp(mode, "default") == 0) {
            ImageSpaceEffectAmbientOcclusion_fLightingStrength = DAT_1438c98b8;
            ImageSpaceEffectAmbientOcclusion_fRadius = DAT_1438c98d0;
            ImageSpaceEffectAmbientOcclusion_SetBlurSigma(DAT_1438c98e8);
        } else if (strcmp(mode, "debug") == 0) {
            Interface3D_Renderer_Offscreen_SetDebugMode(!Interface3D_Renderer_Offscreen_QDebugMode(), 0, 0x25);
        } else if (strcmp(mode, "blur") == 0) {
            ImageSpaceEffectAmbientOcclusion_bBlurEnabled = !ImageSpaceEffectAmbientOcclusion_bBlurEnabled;
        } else {
            ImageSpaceEffectAmbientOcclusion_fLightingStrength = static_cast<float>(atof(mode));
        }
        if (strcmp(radius, "") != 0)
            ImageSpaceEffectAmbientOcclusion_fRadius = static_cast<float>(atof(radius));
        if (strcmp(sigma, "") != 0) {
            float value = static_cast<float>(atof(sigma));
            if (!ImageSpaceEffectAmbientOcclusion_SetBlurSigma(value))
                ConsoleLog_PrintLine(DAT_1458e0ae0, "Blur sigma of %f is too high; reverting to %f.", value, ImageSpaceEffectAmbientOcclusion_fBlurSigma);
        }
    }
    if (shader->IsActive())
        ConsoleLog_PrintLine(DAT_1458e0ae0, "Lighting Strength = %f, Radius = %f, Sigma = %f", ImageSpaceEffectAmbientOcclusion_fLightingStrength, ImageSpaceEffectAmbientOcclusion_fRadius, ImageSpaceEffectAmbientOcclusion_fBlurSigma);
    return true;
}
}   // namespace f4m_1405198e0

// @f4 0x140519c20
// Script::ToggleSAO   tesscriptfunctions_console.cpp:4393
namespace f4m_140519c30 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;

class ConsoleLog {
public:
    void PrintLine(const char* apFormat, ...);
};

class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset,
                                TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                ScriptLocals* apScriptLocals, ...);
    static bool ToggleSAO(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
                          TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue,
                          unsigned int& auiOffset);
};

class ImageSpaceEffect {
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual bool IsActive();

    bool bActive;
};

class ImageSpaceEffectScalableAmbientObscuranceCS : public ImageSpaceEffect {
public:
    void ToggleSAO();
    void ActivateDownsample2X();
    void ActivateFullResolution();
};

class ImageSpaceManager {
public:
    unsigned char Pad00[0x18];
    ImageSpaceEffect** ppEffects;
};

namespace Interface3D {
class Renderer {
public:
    static bool Offscreen_QDebugMode();
    static void Offscreen_SetDebugMode(bool abEnable, bool abSecondary, unsigned int auiMode);
};
}

extern ConsoleLog* DAT_1458e0ae0;
extern ImageSpaceManager* ImageSpaceManager_pInstance;
extern bool ImageSpaceEffectScalableAmbientObscuranceCS_UseAsync;
extern bool ImageSpaceEffectScalableAmbientObscuranceCS_IsDownscaled;
extern float ImageSpaceEffectScalableAmbientObscurance_fRadius;
extern float ImageSpaceEffectScalableAmbientObscurance_fBias;
extern float ImageSpaceEffectScalableAmbientObscurance_fIntensity;

// src: PC_PDB_2019 0x140519c30
bool Script::ToggleSAO(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
                       TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue,
                       unsigned int& auiOffset)
{
    char param1[512];
    char input[512];
    char param0[512];
    char param2[512];
    param0[0] = param1[0] = param2[0] = input[0] = '\0';
    if (apParameters && !ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
                                         apScriptLocals, param0, param1, param2, input))
        return false;

    ImageSpaceManager* pManager = ImageSpaceManager_pInstance;
    ImageSpaceEffect* pSAO = pManager->ppEffects[70];
    ImageSpaceEffectScalableAmbientObscuranceCS* pSAOCS =
        static_cast<ImageSpaceEffectScalableAmbientObscuranceCS*>(pManager->ppEffects[71]);
    if (!strcmp(param0, "")) {
        DAT_1458e0ae0->PrintLine("\nsao - Scalable ambient obscurance settings\nsao [on | off]\nsao default\nsao z\nsao raw\nsao final\nsao [Radius] [Bias] [Intensity]");
    } else {
        if (!strcmp(param0, "on")) {
            pSAOCS->ToggleSAO();
            DAT_1458e0ae0->PrintLine("SAO CS is now ON.");
        } else if (!strcmp(param0, "off")) {
            pSAO->bActive = false;
            pSAOCS->ToggleSAO();
            DAT_1458e0ae0->PrintLine("SAO is now OFF.");
        } else if (!strcmp(param0, "async")) {
            ImageSpaceEffectScalableAmbientObscuranceCS_UseAsync = !ImageSpaceEffectScalableAmbientObscuranceCS_UseAsync;
            if (ImageSpaceEffectScalableAmbientObscuranceCS_UseAsync)
                DAT_1458e0ae0->PrintLine("SSAO is now async.");
            else
                DAT_1458e0ae0->PrintLine("SSAO is now direct");
        } else if (!strcmp(param0, "cs")) {
            bool bActive = pSAOCS->IsActive();
            pSAO->bActive = bActive;
            pSAOCS->bActive = !bActive;
            DAT_1458e0ae0->PrintLine("SAO CS is now %s.", bActive ? "off" : "on");
        } else if (!strcmp(param0, "z")) {
            Interface3D::Renderer::Offscreen_SetDebugMode(!Interface3D::Renderer::Offscreen_QDebugMode(), false, 0x28);
        } else if (!strcmp(param0, "z1")) {
            Interface3D::Renderer::Offscreen_SetDebugMode(!Interface3D::Renderer::Offscreen_QDebugMode(), false, 0x2a);
        } else if (!strcmp(param0, "z2")) {
            Interface3D::Renderer::Offscreen_SetDebugMode(!Interface3D::Renderer::Offscreen_QDebugMode(), false, 0x2b);
        } else if (!strcmp(param0, "z3")) {
            Interface3D::Renderer::Offscreen_SetDebugMode(!Interface3D::Renderer::Offscreen_QDebugMode(), false, 0x2c);
        } else if (!strcmp(param0, "raw")) {
            if (!ImageSpaceEffectScalableAmbientObscuranceCS_IsDownscaled)
                Interface3D::Renderer::Offscreen_SetDebugMode(!Interface3D::Renderer::Offscreen_QDebugMode(), false, 0x34);
            else
                Interface3D::Renderer::Offscreen_SetDebugMode(!Interface3D::Renderer::Offscreen_QDebugMode(), false, 0x37);
        } else if (!strcmp(param0, "final")) {
            if (!ImageSpaceEffectScalableAmbientObscuranceCS_IsDownscaled)
                Interface3D::Renderer::Offscreen_SetDebugMode(!Interface3D::Renderer::Offscreen_QDebugMode(), false, 0x25);
            else
                Interface3D::Renderer::Offscreen_SetDebugMode(!Interface3D::Renderer::Offscreen_QDebugMode(), false, 0x27);
        } else if (!strcmp(param0, "downscaled")) {
            ImageSpaceEffectScalableAmbientObscuranceCS_IsDownscaled = !ImageSpaceEffectScalableAmbientObscuranceCS_IsDownscaled;
            if (ImageSpaceEffectScalableAmbientObscuranceCS_IsDownscaled) {
                static_cast<ImageSpaceEffectScalableAmbientObscuranceCS*>(pManager->ppEffects[71])->ActivateDownsample2X();
                DAT_1458e0ae0->PrintLine("Downscale on");
            } else {
                static_cast<ImageSpaceEffectScalableAmbientObscuranceCS*>(pManager->ppEffects[71])->ActivateFullResolution();
                DAT_1458e0ae0->PrintLine("Downscale off");
            }
        } else if (!strcmp(param0, "intensity") && strcmp(param1, "")) {
            ImageSpaceEffectScalableAmbientObscurance_fIntensity = (float)atof(param2);
        } else {
            ImageSpaceEffectScalableAmbientObscurance_fRadius = (float)atof(param0);
        }
        if (strcmp(param1, ""))
            ImageSpaceEffectScalableAmbientObscurance_fBias = (float)atof(param1);
        if (strcmp(param2, ""))
            ImageSpaceEffectScalableAmbientObscurance_fIntensity = (float)atof(param2);
    }
    if (pSAO->IsActive())
        DAT_1458e0ae0->PrintLine("SAO activated.\n Radius = %f, Bias = %f, Intensity = %f", ImageSpaceEffectScalableAmbientObscurance_fRadius, ImageSpaceEffectScalableAmbientObscurance_fBias, ImageSpaceEffectScalableAmbientObscurance_fIntensity);
    return true;
}
}   // namespace f4m_140519c30

// @f4 0x14051a1a0
// Script::ToggleMB   tesscriptfunctions_console.cpp:4537
namespace f4m_14051a1b0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The FXAA effect's settings; only its on/off switch is used here.
struct FXAAEffect {
    uint64_t unk00;
    bool enabled;  // 08
};

// The renderer's effect table; the FXAA effect sits at +0x88.
struct RenderEffects {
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
    FXAAEffect* fxaa;  // 88
};

// The part of the image-space manager this command touches.
struct ImageSpaceRenderer {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    RenderEffects* effects;  // 18
};

extern ImageSpaceRenderer* ImageSpaceManager_pInstance;  // the image-space manager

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

extern float ImageSpaceEffectMotionBlur_fThreshold;  // the motion blur threshold

// src: STRING "ToggleMotionBlur" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Turns motion blur (the switch of the effect at +0x50 of the image-space manager's effect table) on or off, or sets
// its threshold; without an argument prints the usage.
bool Cmd_ToggleMotionBlur_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char option[512];
    char value[512];
    char extra1[512];
    char extra2[512];
    extra2[0] = 0;
    extra1[0] = 0;
    value[0] = 0;
    option[0] = 0;
    if (parameters && !Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals,
                                     option, value, extra1, extra2)) {
        return false;
    }
    FXAAEffect* motionBlur = reinterpret_cast<FXAAEffect*>(ImageSpaceManager_pInstance->effects->unk50);
    if (!_stricmp(option, "")) {
        DAT_1458e0ae0->ConsoleLog_PrintLine("\nmb - Motion blur settings:\nmb [on | off]\n");
        return true;
    }
    if (!_stricmp(option, "on")) {
        motionBlur->enabled = true;
        DAT_1458e0ae0->ConsoleLog_PrintLine("Motion blur is now ON.");
        return true;
    }
    if (!_stricmp(option, "off")) {
        motionBlur->enabled = false;
        DAT_1458e0ae0->ConsoleLog_PrintLine("Motion blur is now OFF.");
        return true;
    }
    if (!_stricmp(option, "Threshold")) {
        const float threshold = static_cast<float>(atof(value));
        ImageSpaceEffectMotionBlur_fThreshold = threshold;
        DAT_1458e0ae0->ConsoleLog_PrintLine("Threshold: %f.", threshold);
    }
    return true;
}
}   // namespace f4m_14051a1b0

// @f4 0x14051a370
// Script::ToggleSSR   tesscriptfunctions_console.cpp:4949
namespace f4m_14051a380 {
extern bool DAT_146721bd1;
extern bool DAT_1438c4d00;
extern unsigned char bScreenSpaceReflections;
extern void* ImageSpaceManager_pInstance;
extern void* DAT_1458e0ae0;
extern const char DAT_142c9cab0[];
extern const char DAT_142c9cab4[];
extern void SettingHandlerMap_SettingUpdated(void* setting);
extern void BSShaderManager_ClearAllRenderPasses();
extern void ConsoleLog_PrintLine(void* console, const char* format, ...);
// src: executable string Screen Space Reflections are %s identifies the console toggle.
bool ToggleScreenSpaceReflections()
{
    DAT_146721bd1 = !DAT_146721bd1;
    if (!DAT_1438c4d00 && DAT_146721bd1) {
        DAT_1438c4d00 = true;
        SettingHandlerMap_SettingUpdated(&bScreenSpaceReflections);
    }
    char* renderer = *reinterpret_cast<char**>(static_cast<char*>(ImageSpaceManager_pInstance) + 0x18);
    char* effect = *reinterpret_cast<char**>(renderer + 0x238);
    if (effect) {
        *(effect + 0x120) = DAT_146721bd1;
        int enabled = DAT_146721bd1 || *(effect + 0x121) ? 1 : 0;
        *(effect + 8) = static_cast<char>(enabled);
    }
    BSShaderManager_ClearAllRenderPasses();
    ConsoleLog_PrintLine(DAT_1458e0ae0, "Screen Space Reflections are %s",
        DAT_146721bd1 ? DAT_142c9cab0 : DAT_142c9cab4);
    return true;
}
}   // namespace f4m_14051a380

// @f4 0x14051a430
// Script::ToggleSSSSS   tesscriptfunctions_console.cpp:4978
namespace f4m_14051a440 {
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

extern bool DAT_146721bd2;  // whether screen-space subsurface scattering is enabled

void BSShaderManager_ClearAllRenderPasses();  // applies the subsurface scattering state to the renderer

// src: STRING "ToggleScreenSpaceSubsurfaceScattering" (short name "TSSS"), opcode 0x131; this is the command's
// execute function.
// Turns screen-space subsurface scattering on or off, applies it and reports it on the console.
bool Script_ToggleSSSSS(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    DAT_146721bd2 = !DAT_146721bd2;
    BSShaderManager_ClearAllRenderPasses();
    DAT_1458e0ae0->ConsoleLog_PrintLine("Screen Space Subsurface Scattering is %s", DAT_146721bd2 ? "ON" : "OFF");
    return true;
}
}   // namespace f4m_14051a440

// @f4 0x14051a480
// Script::ToggleFXAA   tesscriptfunctions_console.cpp:5013
namespace f4m_14051a490 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The FXAA effect's settings; only its on/off switch is used here.
struct FXAAEffect {
    uint64_t unk00;
    bool enabled;  // 08
};

// The renderer's effect table; the FXAA effect sits at +0x88.
struct RenderEffects {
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
    FXAAEffect* fxaa;  // 88
};

// The part of the image-space manager this command touches.
struct ImageSpaceRenderer {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    RenderEffects* effects;  // 18
};

extern ImageSpaceRenderer* ImageSpaceManager_pInstance;  // the image-space manager

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "ToggleFXAA" (short name "FXAA"), opcode 0x132; this is the command's execute function, named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Turns FXAA on or off according to its first argument ("on" or "off") and reports the change on the console.
bool Cmd_ToggleFXAA_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                            TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                            uint32_t& offset)
{
    char fourth[512];
    char third[512];
    char second[512];
    char first[512];
    fourth[0] = 0;
    third[0] = 0;
    second[0] = 0;
    first[0] = 0;
    if (parameters &&
        !Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, first, second,
                       third, fourth)) {
        return false;
    }
    FXAAEffect* fxaa = ImageSpaceManager_pInstance->effects->fxaa;
    if (_strnicmp(first, "on", 2) == 0) {
        fxaa->enabled = true;
        DAT_1458e0ae0->ConsoleLog_PrintLine("FXAA is now ON.");
    } else if (_strnicmp(first, "off", 3) == 0) {
        fxaa->enabled = false;
        DAT_1458e0ae0->ConsoleLog_PrintLine("FXAA is now OFF.");
    }
    return true;
}
}   // namespace f4m_14051a490

// @f4 0x14051a5b0
// Script::ToggleTAA   tesscriptfunctions_console.cpp:5044
namespace f4m_14051a5c0 {
struct Console {
    void ConsoleLog_PrintLine(const char* format, ...);
};
extern Console* DAT_1458e0ae0;
extern bool Script_ParseParameters(void* params, void* data, unsigned* offset, void* subject,
                          void* containingRef, void* script, void* locals, ...);

struct TemporalSetting {
    const char* name;
    const char* alias;
    float* value;
};
extern const TemporalSetting fp_f[5];
extern int DAT_146541f98;

bool Script_ToggleTAA(void* params, void* data, void* subject, void* containingRef,
                   void* script, void* locals, double* result, unsigned* offset)
{
    char command[512], second[512], third[512], fourth[512];
    command[0] = second[0] = third[0] = fourth[0] = 0;
    if (params && !Script_ParseParameters(params, data, offset, subject, containingRef, script, locals,
                                 command, second, third, fourth))
        return false;

    if (!strcmp(command, "")) {
        DAT_1458e0ae0->ConsoleLog_PrintLine("Temporal Anti Aliasing is %s .", DAT_146541f98 == 1 ? "ON" : "OFF");
        for (int i = 0; i < 5; ++i) {
            DAT_1458e0ae0->ConsoleLog_PrintLine("%s (%s) = %f", fp_f[i].name, fp_f[i].alias, *fp_f[i].value);
        }
    } else if (!_strnicmp(command, "on", 2)) {
        DAT_146541f98 = 1;
        DAT_1458e0ae0->ConsoleLog_PrintLine("Temporal Anti Aliasing is now NEW.");
    } else if (!_strnicmp(command, "off", 3)) {
        DAT_146541f98 = 0;
        DAT_1458e0ae0->ConsoleLog_PrintLine("Temporal Anti Aliasing is now OFF.");
    } else {
        for (int i = 0; i < 5; ++i) {
            if (!_stricmp(command, fp_f[i].alias)) {
                    *fp_f[i].value = static_cast<float>(atof(second));
                DAT_1458e0ae0->ConsoleLog_PrintLine("SET %s (%s) = %f", fp_f[i].name, fp_f[i].alias, *fp_f[i].value);
                break;
            }
        }
    }
    return true;
}
}   // namespace f4m_14051a5c0

// @f4 0x14051a820
// Script::ToggleHDRCS   tesscriptfunctions_console.cpp:5113
namespace f4m_14051a830 {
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

// A boolean render setting: slot 8 (vtable offset 0x40) reads it, the byte at +8 holds it.
class RenderBoolSettingVirtuals8 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual bool GetValue();  // 8

    bool value;  // 08
};

// The FXAA effect's settings; only its on/off switch is used here.
struct FXAAEffect {
    uint64_t unk00;
    bool enabled;  // 08
};

// The renderer's effect table; the FXAA effect sits at +0x88.
struct RenderEffects {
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
    FXAAEffect* fxaa;  // 88
};

// The part of the image-space manager this command touches.
struct ImageSpaceRenderer {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    RenderEffects* effects;  // 18
};

extern ImageSpaceRenderer* ImageSpaceManager_pInstance;  // the image-space manager

// src: STRING "ToggleHDRCS" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Without an argument reports whether HDR in the compute shader is on; "on" or "off" (any case) switches between the compute
// shader (effect +0x20) and pixel shader (effect +0x18) HDR settings.
bool Cmd_ToggleHDRCS_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                             TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                             ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char option[512];
    char extra1[512];
    char extra2[512];
    char extra3[512];
    extra3[0] = 0;
    extra2[0] = 0;
    extra1[0] = 0;
    option[0] = 0;
    if (parameters && !Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals,
                                     option, extra1, extra2, extra3)) {
        return false;
    }
    if (!strcmp(option, "")) {
        RenderBoolSettingVirtuals8* computeShaderHDR = reinterpret_cast<RenderBoolSettingVirtuals8*>(ImageSpaceManager_pInstance->effects->unk20);
        ConsoleLog* console = DAT_1458e0ae0;
        console->ConsoleLog_PrintLine("HDR in CS %s .\n", computeShaderHDR->GetValue() ? "on" : "off");
    }
    if (!_strnicmp(option, "on", 2)) {
        reinterpret_cast<RenderBoolSettingVirtuals8*>(ImageSpaceManager_pInstance->effects->unk20)->value = true;
        reinterpret_cast<RenderBoolSettingVirtuals8*>(ImageSpaceManager_pInstance->effects->unk18)->value = false;
        DAT_1458e0ae0->ConsoleLog_PrintLine("HDR in CS is now ON (HDR PS in OFF).");
    } else if (!_strnicmp(option, "off", 3)) {
        reinterpret_cast<RenderBoolSettingVirtuals8*>(ImageSpaceManager_pInstance->effects->unk20)->value = false;
        reinterpret_cast<RenderBoolSettingVirtuals8*>(ImageSpaceManager_pInstance->effects->unk18)->value = true;
        DAT_1458e0ae0->ConsoleLog_PrintLine("HDR in CS is now OFF (HDR PS in ON).");
    }
    return true;
}
}   // namespace f4m_14051a830

// @f4 0x14051a9d0
// Script::ViewGBuffer   tesscriptfunctions_console.cpp:4582
namespace f4m_14051a9e0 {
extern const char DAT_142c9d418[3]; // mv
extern const char DAT_142c9d48c[3]; // ao

struct Console {
    void ConsoleLog_PrintLine(const char* format, ...);
};
extern Console* DAT_1458e0ae0;
extern bool Script_ParseParameters(void* params, void* data, unsigned* offset, void* subject,
                          void* containingRef, void* script, void* locals, ...);
extern bool Interface3D_Renderer_Offscreen_QDebugMode();
extern void Interface3D_Renderer_Offscreen_SetDebugMode(bool enabled, unsigned view, unsigned texture);

// src: STRING "ViewGBuffer" command descriptor
bool Cmd_ViewGBuffer_Execute(void* params, void* data, void* subject, void* containingRef,
                   void* script, void* locals, double* result, unsigned* offset)
{
    char texture[512], second[512], third[512], fourth[512];
    texture[0] = second[0] = third[0] = fourth[0] = 0;
    if (params && !Script_ParseParameters(params, data, offset, subject, containingRef, script, locals,
                                 texture, second, third, fourth))
        return false;

    if (!strcmp(texture, "")) {
        if (Interface3D_Renderer_Offscreen_QDebugMode()) {
            Interface3D_Renderer_Offscreen_SetDebugMode(false, 0, 0);
            DAT_1458e0ae0->ConsoleLog_PrintLine("\nGbuffer mode disabled");
        } else {
            DAT_1458e0ae0->ConsoleLog_PrintLine("\nView GBuffer textures\ngbuffer albedo \ngbuffer normal\ngbuffer ambient \ngbuffer emit \ngbuffer mv(Motion Vectors)");
        }
    } else if (!strcmp(texture, "albedo")) {
        Interface3D_Renderer_Offscreen_SetDebugMode(!Interface3D_Renderer_Offscreen_QDebugMode(), 0, 26);
    } else if (!strcmp(texture, "normal")) {
        Interface3D_Renderer_Offscreen_SetDebugMode(!Interface3D_Renderer_Offscreen_QDebugMode(), 0, 27);
    } else if (!strcmp(texture, "envmap")) {
        Interface3D_Renderer_Offscreen_SetDebugMode(!Interface3D_Renderer_Offscreen_QDebugMode(), 0, 29);
    } else if (!strcmp(texture, "ambient")) {
        Interface3D_Renderer_Offscreen_SetDebugMode(!Interface3D_Renderer_Offscreen_QDebugMode(), 0, 30);
    } else if (!strcmp(texture, "emit")) {
        Interface3D_Renderer_Offscreen_SetDebugMode(!Interface3D_Renderer_Offscreen_QDebugMode(), 0, 31);
    } else if (texture[0] == DAT_142c9d418[0] && texture[1] == DAT_142c9d418[1] &&
               texture[2] == DAT_142c9d418[2]) {
        Interface3D_Renderer_Offscreen_SetDebugMode(!Interface3D_Renderer_Offscreen_QDebugMode(), 0, 32);
    } else if (!strcmp(texture, "ldepth")) {
        Interface3D_Renderer_Offscreen_SetDebugMode(!Interface3D_Renderer_Offscreen_QDebugMode(), 0, 41);
    } else if (!strcmp(texture, "ssrnphit")) {
        Interface3D_Renderer_Offscreen_SetDebugMode(!Interface3D_Renderer_Offscreen_QDebugMode(), 0, 4);
    } else if (!strcmp(texture, "ssrcolor")) {
        Interface3D_Renderer_Offscreen_SetDebugMode(!Interface3D_Renderer_Offscreen_QDebugMode(), 0, 5);
    } else if (!strcmp(texture, "ssrblur")) {
        Interface3D_Renderer_Offscreen_SetDebugMode(!Interface3D_Renderer_Offscreen_QDebugMode(), 0, 7);
    } else if (!strcmp(texture, "ssrdepth")) {
        Interface3D_Renderer_Offscreen_SetDebugMode(!Interface3D_Renderer_Offscreen_QDebugMode(), 0, 8);
    } else if (!strcmp(texture, "diff")) {
        Interface3D_Renderer_Offscreen_SetDebugMode(!Interface3D_Renderer_Offscreen_QDebugMode(), 0, 33);
    } else if (!strcmp(texture, "spec")) {
        Interface3D_Renderer_Offscreen_SetDebugMode(!Interface3D_Renderer_Offscreen_QDebugMode(), 0, 34);
    } else if (!strcmp(texture, "tilediff")) {
        Interface3D_Renderer_Offscreen_SetDebugMode(!Interface3D_Renderer_Offscreen_QDebugMode(), 0, 35);
    } else if (!strcmp(texture, "tilespec")) {
        Interface3D_Renderer_Offscreen_SetDebugMode(!Interface3D_Renderer_Offscreen_QDebugMode(), 0, 36);
    } else if (texture[0] == DAT_142c9d48c[0] && texture[1] == DAT_142c9d48c[1] &&
               texture[2] == DAT_142c9d48c[2]) {
        Interface3D_Renderer_Offscreen_SetDebugMode(!Interface3D_Renderer_Offscreen_QDebugMode(), 0, 37);
    } else if (!strcmp(texture, "ao2x")) {
        Interface3D_Renderer_Offscreen_SetDebugMode(!Interface3D_Renderer_Offscreen_QDebugMode(), 0, 39);
    } else if (!strcmp(texture, "clocal")) {
        Interface3D_Renderer_Offscreen_SetDebugMode(!Interface3D_Renderer_Offscreen_QDebugMode(), 0, 20);
    } else if (!strcmp(texture, "fogofwar")) {
        Interface3D_Renderer_Offscreen_SetDebugMode(!Interface3D_Renderer_Offscreen_QDebugMode(), 0, 22);
    } else if (!strcmp(texture, "cfogofwar")) {
        Interface3D_Renderer_Offscreen_SetDebugMode(!Interface3D_Renderer_Offscreen_QDebugMode(), 0, 23);
    } else if (!strcmp(texture, "clocalnorm")) {
        Interface3D_Renderer_Offscreen_SetDebugMode(!Interface3D_Renderer_Offscreen_QDebugMode(), 0, 21);
    } else if (!strcmp(texture, "local")) {
        Interface3D_Renderer_Offscreen_SetDebugMode(!Interface3D_Renderer_Offscreen_QDebugMode(), 0, 19);
    } else if (!strcmp(texture, "taa")) {
        Interface3D_Renderer_Offscreen_SetDebugMode(!Interface3D_Renderer_Offscreen_QDebugMode(), 0, 58);
    }
    return true;
}
}   // namespace f4m_14051a9e0

// @f4 0x14051afc0
// Script::ToggleCombinedWeapon   tesscriptfunctions_console.cpp:5200
namespace f4m_14051afd0 {
// Always true (a trivial override).
bool Script_ToggleCombinedWeapon()
{
    return true;
}
}   // namespace f4m_14051afd0

// @f4 0x14051afd0
// Script::ToggleMeshCombinerGPU   tesscriptfunctions_console.cpp:5244
namespace f4m_14051afe0 {
// Always true (a trivial override).
bool Script_ToggleMeshCombinerGPU()
{
    return true;
}
}   // namespace f4m_14051afe0

// @f4 0x14051afe0
// Script::ToggleWeaponCombination   tesscriptfunctions_console.cpp:5284
namespace f4m_14051aff0 {
// Always true (a trivial override).
bool Script_ToggleWeaponCombination()
{
    return true;
}
}   // namespace f4m_14051aff0

// @f4 0x14051aff0
// Script::ToggleWeaponCombinationBounds   tesscriptfunctions_console.cpp:5264
namespace f4m_14051b000 {
// Always true (a trivial override).
bool Script_ToggleWeaponCombinationBounds()
{
    return true;
}
}   // namespace f4m_14051b000

// @f4 0x14051b000
// Script::SetThreadsMeshCombiner   tesscriptfunctions_console.cpp:5304
namespace f4m_14051b010 {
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

extern uint32_t BSMeshCombinerComputeShader_Threads2ExponentS;  // exponent of the mesh combiner's threads-per-group count

void BSMeshCombinerComputeShader_SetThreadsPerGroup(int32_t exponent);  // sets the exponent

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetThreadsNumMeshCombiner" (short name "trdmc"), opcode 0x13a; this is the command's execute function,
// named the way the modding community names command handlers (Cmd_<command>_Execute).
// Sets the mesh combiner's threads-per-group exponent (positive values only) and reports the resulting count.
bool Cmd_SetThreadsNumMeshCombiner_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                           TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                           ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t exponent = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &exponent)) {
        return false;
    }
    const char* message;
    if (exponent > 0) {
        BSMeshCombinerComputeShader_SetThreadsPerGroup(exponent);
        message = "\n Threads/group number is now %u";
    } else {
        message = "\n Threads/group number exponent must be a positive value. Threads/group number is still %u";
    }
    DAT_1458e0ae0->ConsoleLog_PrintLine(message, 1u << BSMeshCombinerComputeShader_Threads2ExponentS);
    return true;
}
}   // namespace f4m_14051b010

// @f4 0x14051b0a0
// Script::CombineObject   tesscriptfunctions_console.cpp:5334
namespace f4m_14051b0b0 {
// Always true (a trivial override).
bool Script_CombineObject()
{
    return true;
}
}   // namespace f4m_14051b0b0

// @f4 0x14051b0b0
// Script::ToggleHandsCulled   tesscriptfunctions_console.cpp:5401
namespace f4m_14051b0c0 {
// Always true (a trivial override).
bool Script_ToggleHandsCulled()
{
    return true;
}
}   // namespace f4m_14051b0c0

// @f4 0x14051b0c0
// Script::ToggleBokeh   tesscriptfunctions_console.cpp:4708
namespace f4m_14051b0d0 {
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

// One INI setting: its value and its "name:section" key.
class Setting {
public:
    virtual ~Setting();

    union Value {
        bool b;
        float f;
        int32_t i;
        uint32_t u;
        const char* s;
    };
    Value value;       // 08
    const char* name;  // 10
};

extern Setting bScreenSpaceBokeh_f;  // "bScreenSpaceBokeh:ImageSpace"

void SettingHandlerMap_SettingUpdated(Setting* changed);  // called after an image-space setting changes

// src: STRING "ToggleBokehDof" (short name "BOK"), opcode 0x13d; this is the command's execute function.
// Flips the screen-space bokeh depth-of-field setting, applies it and reports it on the console.
bool Script_ToggleBokeh(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    bScreenSpaceBokeh_f.value.b = !bScreenSpaceBokeh_f.value.b;
    SettingHandlerMap_SettingUpdated(&bScreenSpaceBokeh_f);
    DAT_1458e0ae0->ConsoleLog_PrintLine("Bokeh Depth Of Field is %s", bScreenSpaceBokeh_f.value.b ? "ON" : "OFF");
    return true;
}
}   // namespace f4m_14051b0d0

// @f4 0x14051b120
// Script::ToggleLensFlare   tesscriptfunctions_console.cpp:4727
namespace f4m_14051b130 {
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

// One INI setting: its value and its "name:section" key.
class Setting {
public:
    virtual ~Setting();

    union Value {
        bool b;
        float f;
        int32_t i;
        uint32_t u;
        const char* s;
    };
    Value value;       // 08
    const char* name;  // 10
};

extern Setting bLensFlare_f;  // "bLensFlare:ImageSpace"

void SettingHandlerMap_SettingUpdated(Setting* changed);  // called after an image-space setting changes

// src: STRING "ToggleLensFlare" (short name "LF"), opcode 0x13e; this is the command's execute function.
// Flips the lens flare setting, applies it and reports it on the console.
bool Script_ToggleLensFlare(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    bLensFlare_f.value.b = !bLensFlare_f.value.b;
    SettingHandlerMap_SettingUpdated(&bLensFlare_f);
    DAT_1458e0ae0->ConsoleLog_PrintLine("Lens Flare is %s", bLensFlare_f.value.b ? "ON" : "OFF");
    return true;
}
}   // namespace f4m_14051b130

// @f4 0x14051b180
// Script::SetSSRIntensity   tesscriptfunctions_console.cpp:4746
namespace f4m_14051b190 {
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

// One INI setting: its value and its "name:section" key.
class Setting {
public:
    virtual ~Setting();

    union Value {
        bool b;
        float f;
        int32_t i;
        uint32_t u;
        const char* s;
    };
    Value value;       // 08
    const char* name;  // 10
};

extern Setting fSSLRIntensity_f;  // "fSSLRIntensity:SSLR"

void SettingHandlerMap_SettingUpdated(Setting* changed);  // called after an image-space setting changes

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetSSRIntensity" (short name "ssri", help "Set overall intensity of Screen Space Reflections :
// default 1.0"), opcode 0x2cc; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Sets fSSLRIntensity:SSLR to its float argument, applies it and reports the new value on the console.
bool Cmd_SetSSRIntensity_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                 TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                 ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    float value = 0.0f;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &value)) {
        return false;
    }
    fSSLRIntensity_f.value.f = value;
    SettingHandlerMap_SettingUpdated(&fSSLRIntensity_f);
    DAT_1458e0ae0->ConsoleLog_PrintLine("Setting SSR Intensity to %0.4f", value);
    return true;
}
}   // namespace f4m_14051b190

// @f4 0x14051b220
// Script::SetSSRBlendingPower   tesscriptfunctions_console.cpp:4771
namespace f4m_14051b230 {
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

// One INI setting: its value and its "name:section" key.
class Setting {
public:
    virtual ~Setting();

    union Value {
        bool b;
        float f;
        int32_t i;
        uint32_t u;
        const char* s;
    };
    Value value;       // 08
    const char* name;  // 10
};

extern Setting fSSLRBlendingPower_f;  // "fSSLRBlendingPower:SSLR"

void SettingHandlerMap_SettingUpdated(Setting* changed);  // called after an image-space setting changes

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetSSRBlendingPower" (short name "ssrbp", help "Set blending power of Screen Space Reflections :
// default 1.0"), opcode 0x2cd; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Sets fSSLRBlendingPower:SSLR to its float argument, applies it and reports the new value on the console.
bool Cmd_SetSSRBlendingPower_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                     TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                     ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    float value = 0.0f;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &value)) {
        return false;
    }
    fSSLRBlendingPower_f.value.f = value;
    SettingHandlerMap_SettingUpdated(&fSSLRBlendingPower_f);
    DAT_1458e0ae0->ConsoleLog_PrintLine("Setting SSR Blending Power to %0.4f", value);
    return true;
}
}   // namespace f4m_14051b230

// @f4 0x14051b2c0
// Script::SetSSRAngleThreshold   tesscriptfunctions_console.cpp:4796
namespace f4m_14051b2d0 {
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

// One INI setting: its value and its "name:section" key.
class Setting {
public:
    virtual ~Setting();

    union Value {
        bool b;
        float f;
        int32_t i;
        uint32_t u;
        const char* s;
    };
    Value value;       // 08
    const char* name;  // 10
};

extern Setting fSSLRAngleThreshold_f;  // "fSSLRAngleThreshold:SSLR"

void SettingHandlerMap_SettingUpdated(Setting* changed);  // called after an image-space setting changes

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetSSRAngleThreshold" (short name "ssrat", help "Set angle threshold of Screen Space Reflections :
// default 0.2"), opcode 0x2ce; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Sets fSSLRAngleThreshold:SSLR to its float argument, applies it and reports the new value on the console.
bool Cmd_SetSSRAngleThreshold_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                      TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                      ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    float value = 0.0f;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &value)) {
        return false;
    }
    fSSLRAngleThreshold_f.value.f = value;
    SettingHandlerMap_SettingUpdated(&fSSLRAngleThreshold_f);
    DAT_1458e0ae0->ConsoleLog_PrintLine("Setting SSR Angle Threshold to %0.4f", value);
    return true;
}
}   // namespace f4m_14051b2d0

// @f4 0x14051b360
// Script::SetSSREdgeFadeFactor   tesscriptfunctions_console.cpp:4896
namespace f4m_14051b370 {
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

// One INI setting: its value and its "name:section" key.
class Setting {
public:
    virtual ~Setting();

    union Value {
        bool b;
        float f;
        int32_t i;
        uint32_t u;
        const char* s;
    };
    Value value;       // 08
    const char* name;  // 10
};

extern Setting fSSLREdgeFadeFactor_f;  // "fSSLREdgeFadeFactor:SSLR"

void SettingHandlerMap_SettingUpdated(Setting* changed);  // called after an image-space setting changes

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetSSREdgeFadeFactor" (short name "ssreff", help "Set edge fade factor of Screen Space Reflections :
// default 0.2"), opcode 0x2cf; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Sets fSSLREdgeFadeFactor:SSLR to its float argument, applies it and reports the new value on the console.
bool Cmd_SetSSREdgeFadeFactor_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                      TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                      ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    float value = 0.0f;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &value)) {
        return false;
    }
    fSSLREdgeFadeFactor_f.value.f = value;
    SettingHandlerMap_SettingUpdated(&fSSLREdgeFadeFactor_f);
    DAT_1458e0ae0->ConsoleLog_PrintLine("Setting SSR Edge Fade Factor to %0.4f", value);
    return true;
}
}   // namespace f4m_14051b370

// @f4 0x14051b400
// Script::SetSSRVerticalBlurPower   tesscriptfunctions_console.cpp:4922
namespace f4m_14051b410 {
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

// One INI setting: its value and its "name:section" key.
class Setting {
public:
    virtual ~Setting();

    union Value {
        bool b;
        float f;
        int32_t i;
        uint32_t u;
        const char* s;
    };
    Value value;       // 08
    const char* name;  // 10
};

extern Setting fSSLRVerticalBlurPower_f;  // "fSSLRVerticalBlurPower:SSLR"

void SettingHandlerMap_SettingUpdated(Setting* changed);  // called after an image-space setting changes

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetSSRVerticalBlurPower" (short name "ssrvbp", help "Set vertical blur power of Screen Space
// Reflections : default 50"), opcode 0x2d0; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Sets fSSLRVerticalBlurPower:SSLR to its float argument, applies it and reports the new value on the console.
bool Cmd_SetSSRVerticalBlurPower_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                         TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                         ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    float value = 0.0f;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &value)) {
        return false;
    }
    fSSLRVerticalBlurPower_f.value.f = value;
    SettingHandlerMap_SettingUpdated(&fSSLRVerticalBlurPower_f);
    DAT_1458e0ae0->ConsoleLog_PrintLine("Setting SSR Vertical Blur Power to %f", value);
    return true;
}
}   // namespace f4m_14051b410

// @f4 0x14051b4a0
// Script::SetSSRVerticalAlignmentPower   tesscriptfunctions_console.cpp:4821
namespace f4m_14051b4b0 {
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

// One INI setting: its value and its "name:section" key.
class Setting {
public:
    virtual ~Setting();

    union Value {
        bool b;
        float f;
        int32_t i;
        uint32_t u;
        const char* s;
    };
    Value value;       // 08
    const char* name;  // 10
};

extern Setting fSSLRVerticalAlignmentPower_f;  // "fSSLRVerticalAlignmentPower:SSLR"

void SettingHandlerMap_SettingUpdated(Setting* changed);  // called after an image-space setting changes

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetSSRVerticalAlignmentPower" (short name "ssrvap", help "Set vertical alignemnt power of Screen
// Space Reflections : default 2"), opcode 0x2d1; this is the command's execute function, named the way the modding
// community
// names command handlers (Cmd_<command>_Execute).
// Sets fSSLRVerticalAlignmentPower:SSLR to its float argument, applies it and reports the new value on the console.
bool Cmd_SetSSRVerticalAlignmentPower_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                              TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                              ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    float value = 0.0f;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &value)) {
        return false;
    }
    fSSLRVerticalAlignmentPower_f.value.f = value;
    SettingHandlerMap_SettingUpdated(&fSSLRVerticalAlignmentPower_f);
    DAT_1458e0ae0->ConsoleLog_PrintLine("Setting SSR Vertical Alignment Power to %0.4f", value);
    return true;
}
}   // namespace f4m_14051b4b0

// @f4 0x14051b540
// Script::SetSSRVerticalStretchingPower   tesscriptfunctions_console.cpp:4846
namespace f4m_14051b550 {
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

// One INI setting: its value and its "name:section" key.
class Setting {
public:
    virtual ~Setting();

    union Value {
        bool b;
        float f;
        int32_t i;
        uint32_t u;
        const char* s;
    };
    Value value;       // 08
    const char* name;  // 10
};

extern Setting fSSLRVerticalStretchingPower_f;  // "fSSLRVerticalStretchingPower:SSLR"

void SettingHandlerMap_SettingUpdated(Setting* changed);  // called after an image-space setting changes

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetSSRVerticalStretchingPower" (short name "ssrvsp", help "Set vertical streching power of Screen
// Space Reflections(0.0 ~ 1.0) : default 0"), opcode 0x2d2; this is the command's execute function, named the way
// the modding community
// names command handlers (Cmd_<command>_Execute).
// Sets fSSLRVerticalStretchingPower:SSLR to its float argument, applies it and reports the new value on the console.
bool Cmd_SetSSRVerticalStretchingPower_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    float value = 0.0f;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &value)) {
        return false;
    }
    fSSLRVerticalStretchingPower_f.value.f = value;
    SettingHandlerMap_SettingUpdated(&fSSLRVerticalStretchingPower_f);
    DAT_1458e0ae0->ConsoleLog_PrintLine("Setting SSR Vertical Stretching Power to %0.4f", value);
    return true;
}
}   // namespace f4m_14051b550

// @f4 0x14051b5e0
// Script::SetSSRRayStepScale   tesscriptfunctions_console.cpp:4871
namespace f4m_14051b5f0 {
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

// One INI setting: its value and its "name:section" key.
class Setting {
public:
    virtual ~Setting();

    union Value {
        bool b;
        float f;
        int32_t i;
        uint32_t u;
        const char* s;
    };
    Value value;       // 08
    const char* name;  // 10
};

extern Setting fSSLRRayStepScale_f;  // "fSSLRRayStepScale:SSLR"

void SettingHandlerMap_SettingUpdated(Setting* changed);  // called after an image-space setting changes

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetSSRRayStepScale" (short name "ssrrss", help "Set ray step scale of Screen Space Reflections :
// default 8"), opcode 0x2d3; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Sets fSSLRRayStepScale:SSLR to its float argument, applies it and reports the new value on the console.
bool Cmd_SetSSRRayStepScale_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                    TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                    ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    float value = 0.0f;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &value)) {
        return false;
    }
    fSSLRRayStepScale_f.value.f = value;
    SettingHandlerMap_SettingUpdated(&fSSLRRayStepScale_f);
    DAT_1458e0ae0->ConsoleLog_PrintLine("Setting SSR ray step scale to %0.4f", value);
    return true;
}
}   // namespace f4m_14051b5f0

// @f4 0x14051b680
// Script::ToggleZPrepass   tesscriptfunctions_console.cpp:4997
namespace f4m_14051b690 {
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

// One INI setting: its value and its "name:section" key.
class Setting {
public:
    virtual ~Setting();

    union Value {
        bool b;
        float f;
        int32_t i;
        uint32_t u;
        const char* s;
    };
    Value value;       // 08
    const char* name;  // 10
};

extern Setting bZPrePass_f;  // "bZPrePass:Display"

void SettingHandlerMap_SettingUpdated(Setting* changed);  // called after an image-space setting changes
void BSShaderManager_ClearAllRenderPasses();                  // pushes the changed render state to the renderer

// src: STRING "ToggleZPrepass" (short name "zpp", help "Toggle Z Prepass : default false"), opcode 0x2d4; this is the command's execute function.
// Flips the depth prepass setting, applies it and reports it on the console.
bool Script_ToggleZPrepass(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    bZPrePass_f.value.b = !bZPrePass_f.value.b;
    SettingHandlerMap_SettingUpdated(&bZPrePass_f);
    BSShaderManager_ClearAllRenderPasses();
    DAT_1458e0ae0->ConsoleLog_PrintLine("ZPrepass is %s", bZPrePass_f.value.b ? "ON" : "OFF");
    return true;
}
}   // namespace f4m_14051b690

// @f4 0x14051b6e0
// Script::ToggleSunbeams   tesscriptfunctions_console.cpp:3894
namespace f4m_14051b6f0 {
extern "C" uint8_t ImageSpaceEffectSunbeams_bEnabled;

bool Script_ParseParameters(void* a1, void* a2, void* a8, void* a3, void* a4, void* a5, void* a6, char* b4, char* b2, char* b1, char* b3);

bool Script_ToggleSunbeams(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7, void* a8) {
    char buf1[512];
    char buf2[512];
    char buf3[512];
    char buf4[512];
    buf3[0] = 0;
    buf1[0] = 0;
    buf2[0] = 0;
    buf4[0] = 0;
    if (!a1 || Script_ParseParameters(a1, a2, a8, a3, a4, a5, a6, buf4, buf2, buf1, buf3)) {
        ImageSpaceEffectSunbeams_bEnabled = (ImageSpaceEffectSunbeams_bEnabled == 0);
        return true;
    }
    return false;
}
}   // namespace f4m_14051b6f0

// @f4 0x14051b7a0
// Script::RenderLocalMap   tesscriptfunctions_console.cpp:3503
namespace f4m_14051b7b0 {
struct LocalMapCamera
{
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

    void LocalMapCamera_SetMinFrustum(float minimumHeight, float maximumHeight);
    void LocalMapCamera_SetExtents(const NiPoint3* minimum, const NiPoint3* maximum);
    void LocalMapCamera_Reset();
    void LocalMapCamera_SetInitialPosition(const void* rotation);
    void LocalMapCamera_SetZRotation(float angle);
};

struct LocalMapRenderer
{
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
    LocalMapCamera camera;

    void LocalMapRenderer_ctor(bool forceRender);
    void LocalMapRenderer_SetupFogOfWar();
    void LocalMapRenderer_Render(bool forceRender);
    void LocalMapRenderer_dtor();
};


bool Script_ParseParameters(void* paramInfo, void* scriptData, void* opcodeOffset, void* thisObject, void* containingObject, void* script, void* locals, ...);
void nsPipboy_LocalMap_GetLoadedAreaExtents(NiPoint3* maximum, NiPoint3* minimum);
float TESObjectCELL_GetNorthRotation(void* cell);
void BSGraphics_Renderer_Lock(void* renderer);
void BSGraphics_Renderer_Begin(void* renderer, uint32_t flags);
void BSGraphics_Renderer_End(void* renderer);
void BSGraphics_Renderer_Unlock(void* renderer);
void BSGraphics_RenderTargetManager_SaveRenderTargetToFile(void* writer, uint32_t target, const char* fileName, uint32_t format, bool raw);
void ConsoleLog_PrintLine(void* console, const char* format, ...);

struct LocalMapPlayer
{
    void** vtable;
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
    void* parentCell;
    uint64_t unkC0;
    uint64_t unkC8;
    float rotation[3];
};

extern LocalMapPlayer* pPlayer_f;
extern float DAT_143781378;
extern uint8_t BSGraphics_gRenderer;
extern uint8_t BSGraphics_gRenderTargetManager;
extern void* DAT_1458e0ae0;

// Console command: renders the local map around the player and writes the pre-effect images to disk.
bool Script_RenderLocalMap(void* paramInfo, void* scriptData, void* thisObject, void* containingObject, void* script, void* locals, void* result, void* opcodeOffset)
{
    char arguments[4][0x200];
    arguments[3][0] = 0;
    arguments[0][0] = 0;
    arguments[2][0] = 0;
    arguments[1][0] = 0;
    if (paramInfo && !Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObject, containingObject, script, locals, arguments[1], arguments[2], arguments[0], arguments[3]))
        return false;

    LocalMapRenderer renderer;
    renderer.LocalMapRenderer_ctor(false);
    float height = DAT_143781378;
    renderer.camera.LocalMapCamera_SetMinFrustum(height, height * 0.5625F);
    NiPoint3 minimum;
    NiPoint3 maximum;
    nsPipboy_LocalMap_GetLoadedAreaExtents(&maximum, &minimum);
    renderer.camera.LocalMapCamera_SetExtents(&minimum, &maximum);
    renderer.LocalMapRenderer_SetupFogOfWar();
    renderer.camera.LocalMapCamera_Reset();
    renderer.camera.LocalMapCamera_SetInitialPosition(pPlayer_f->rotation);
    renderer.camera.LocalMapCamera_SetExtents(&minimum, &maximum);
    if (pPlayer_f->parentCell)
        renderer.camera.LocalMapCamera_SetZRotation(-TESObjectCELL_GetNorthRotation(pPlayer_f->parentCell));
    BSGraphics_Renderer_Lock(&BSGraphics_gRenderer);
    BSGraphics_Renderer_Begin(&BSGraphics_gRenderer, 0);
    renderer.LocalMapRenderer_Render(false);
    BSGraphics_RenderTargetManager_SaveRenderTargetToFile(&BSGraphics_gRenderTargetManager, 0x13, "LocalMap-PreFX-NoAlpha.tga", 2, false);
    BSGraphics_RenderTargetManager_SaveRenderTargetToFile(&BSGraphics_gRenderTargetManager, 0x13, "LocalMap-PreFX-Raw.tga", 2, true);
    BSGraphics_Renderer_End(&BSGraphics_gRenderer);
    BSGraphics_Renderer_Unlock(&BSGraphics_gRenderer);
    ConsoleLog_PrintLine(DAT_1458e0ae0, "Rendered local map images to LocalMap-*.tga.");
    renderer.LocalMapRenderer_dtor();
    return true;
}
}   // namespace f4m_14051b7b0

// @f4 0x14051b9b0
// Script::SetLODObjectDistanceFunction   tesscriptfunctions_console.cpp:5154
namespace f4m_14051b9c0 {
struct TES;
struct TESWorldSpace;
struct BGSTerrainManager;
struct PlayerCamera;

extern TES* tes_f;
extern SettingT<INIPrefSettingCollection> fBlockLevel0Distance;
extern SettingT<INIPrefSettingCollection> fBlockLevel1Distance;
extern SettingT<INIPrefSettingCollection> fBlockMaximumDistance;
extern float DAT_1437498b8;
extern float DAT_1437498d0;
extern float DAT_143749900;
extern PlayerCamera* DAT_1458ceb28;
extern uint8_t* Main_spWorldRoot;
extern void* DAT_1458e0ae0;

bool Script_ParseParameters(const void*, const char*, unsigned int&, TESObjectREFR*, TESObjectREFR*, void*, void*, ...);
TESWorldSpace* TES_GetWorldSpace(const TES*);
BGSTerrainManager* TESWorldSpace_GetTerrainManager(TESWorldSpace*, bool);
void SettingHandlerMap_SettingUpdated(const Setting&);
unsigned char PlayerCamera_QCameraEquals(PlayerCamera*, int);
void BGSTerrainManager_Update(BGSTerrainManager*, const NiPoint3&, const int&, bool);
void ConsoleLog_PrintLine(void*, const char*, ...);

bool Script_SetLODObjectDistanceFunction(const void* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, void* apScript, void* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    float f0 = 0.0f;
    float f1 = 0.0f;
    float f2 = 0.0f;
    float f3 = 0.0f;

    if (apParameters && !Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &f0, &f1, &f2, &f3))
        return false;

    BGSTerrainManager* terrain = 0;
    if (TES_GetWorldSpace(tes_f))
        terrain = TESWorldSpace_GetTerrainManager(TES_GetWorldSpace(tes_f), false);

    if (!terrain)
        return true;

    DAT_1437498b8 = f0;
    SettingHandlerMap_SettingUpdated(fBlockLevel0Distance);
    DAT_1437498d0 = f1;
    SettingHandlerMap_SettingUpdated(fBlockLevel1Distance);
    DAT_143749900 = f3;
    SettingHandlerMap_SettingUpdated(fBlockMaximumDistance);
    PlayerCamera_QCameraEquals(DAT_1458ceb28, 3);
    int updateType = 2;
    BGSTerrainManager_Update(terrain, *(NiPoint3*)(*(uint8_t**)(Main_spWorldRoot + 0x140) + 0xa0), updateType, false);
    ConsoleLog_PrintLine(DAT_1458e0ae0, "Changed LOD object distance.");
    return true;
}
}   // namespace f4m_14051b9c0

// @f4 0x14051c3d0
// Script::ToggleNavMeshFunction   tesscriptfunctions_console.cpp:6452
namespace f4m_14051c3e0 {
// Always true (a trivial override).
bool Script_ToggleNavMeshFunction()
{
    return true;
}
}   // namespace f4m_14051c3e0

// @f4 0x14051c3e0
// Script::TogglePathlinesFunction   tesscriptfunctions_console.cpp:6582
namespace f4m_14051c3f0 {
// Always true (a trivial override).
bool Script_TogglePathlinesFunction()
{
    return true;
}
}   // namespace f4m_14051c3f0

// @f4 0x14051c3f0
// Script::PathToRefFunction   tesscriptfunctions_console.cpp:13306
namespace f4m_14051c400 {
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

void Actor_SetPathfindingGoal(Actor* actor, TESObjectREFR* target, float radius, bool unk);  // starts pathing to the target
void Actor_StopMoving(Actor* actor, float unk);                                       // stops forced pathing

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "PathToRef" (short name "PTR", help "Force actor to path to reference.", reference function), opcode
// 0x1ff; this is the command's execute function, named the way the modding community names command handlers
// (Cmd_<command>_Execute).
// Makes the calling actor path to the target reference, or stops it when no target is given.
bool Cmd_PathToRef_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                           TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                           uint32_t& offset)
{
    TESObjectREFR* target = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &target)) {
        return false;
    }
    Actor* actor = refObject->cFormType == 0x41 ? static_cast<Actor*>(refObject) : NULL;
    if (actor) {
        if (target) {
            Actor_SetPathfindingGoal(static_cast<Actor*>(refObject), target, -1.0f, false);
        } else {
            Actor_StopMoving(static_cast<Actor*>(refObject), 3.0f);
        }
    }
    return true;
}
}   // namespace f4m_14051c400

// @f4 0x14051c4a0
// Script::StartAIControlledRobotTest   tesscriptfunctions_console.cpp:13341
namespace f4m_14051c4b0 {
// Always true (a trivial override).
bool Script_StartAIControlledRobotTest()
{
    return true;
}
}   // namespace f4m_14051c4b0

// @f4 0x14051c4b0
// Script::SetFaceTargetFunction   tesscriptfunctions_console.cpp:13368
namespace f4m_14051c4c0 {
struct FacingPoint {
  float x, y, z;
  FacingPoint() {}
  FacingPoint(const FacingPoint &p) : x(p.x), y(p.y), z(p.z) {}
};
struct FacingReference {
  char formFields[0x1a];
  unsigned char type;
  char objectFields[0xb5];
  FacingPoint position;
  char actorFields[0x54];
  unsigned movementFlags;
  bool isMoving() const {
    unsigned state = (movementFlags >> 14) & 7;
    return state != 0 && state != 5;
  }
};
struct FacingRequest {
  unsigned mode;
  FacingPoint position;
  float roll;
  float yaw, pitch;
  FacingRequest(unsigned state, const FacingPoint &pos, float h, float v)
      : mode(state), position(pos), roll(0.f), yaw(h), pitch(v) {}
};
struct FacingInterface {
  virtual void reserved0() = 0;
  virtual void reserved1() = 0;
  virtual void apply(const FacingRequest &request) = 0;
};
struct MovementController {
  virtual ~MovementController();
  virtual void reserved1() = 0;
  virtual void reserved2() = 0;
  virtual FacingInterface *query(const void *) = 0;
  long references;
};
struct MovementOwner {
  MovementController *ptr;
  MovementOwner(const MovementOwner &other) : ptr(0) {
    if (other.ptr) {
      ptr = other.ptr;
      _InterlockedIncrement(&other.ptr->references);
    }
  }
  MovementController *get() const { return ptr; }
  void release() {
    if (ptr && _InterlockedDecrement(&ptr->references) == 0)
      delete ptr;
  }
};
extern MovementOwner *Actor_QMovementControllerNPC(FacingReference *);
extern bool Script_ParseParameters(void *, void *, void *, FacingReference *, void *,
                          void *, void *, ...);
extern void *DAT_1458e0ae0;
extern void ConsoleLog_PrintLine(void *, const char *, ...);
extern const char DAT_142c9efc8[], DAT_142c9f008[];
extern char IMovementSetState_TypeString;
extern FacingPoint NiPoint3_INFINITY_POINT3;
extern float DEG_TO_RAD;
// src: SetFaceTarget console diagnostics
bool SetFaceTarget_Execute(void *params, void *data, FacingReference *self,
                           void *containing, void *script, void *locals,
                           double *result, void *offset) {
  FacingReference *target = 0;
  FacingReference *actor = self->type == 65 ? self : 0;
  if (actor) {
    float yaw = 0, pitch = 0;
    if (Script_ParseParameters(params, data, offset, self, containing, script, locals,
                      &target, &yaw, &pitch)) {
      MovementOwner owned(*Actor_QMovementControllerNPC(self));
      MovementController *controller = owned.get();
      if (controller) {
        FacingInterface *facing = controller->query(&IMovementSetState_TypeString);
        if (facing) {
          if (target) {
            FacingRequest request(self->isMoving() ? 3u : 2u, target->position,
                                  yaw * DEG_TO_RAD, pitch * DEG_TO_RAD);
            facing->apply(request);
          } else {
            FacingRequest request(0, NiPoint3_INFINITY_POINT3, FLT_MAX, FLT_MAX);
            facing->apply(request);
          }
        } else
          ConsoleLog_PrintLine(DAT_1458e0ae0, DAT_142c9efc8);
        owned.release();
      } else
        ConsoleLog_PrintLine(DAT_1458e0ae0, DAT_142c9f008);
    } else
      ConsoleLog_PrintLine(DAT_1458e0ae0,
                    "SetFaceTarget - Could not parse parameters");
  } else
    ConsoleLog_PrintLine(DAT_1458e0ae0, "SetFaceTarget - Must be called on an actor");
  return true;
}
}   // namespace f4m_14051c4c0

// @f4 0x14051c9a0
// Script::PickLastRefFunction   tesscriptfunctions_console.cpp:6720
namespace f4m_14051c9b0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x14];
    int m14; // +0x14
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void* vf58();
    uint8_t pad8[0xc];
    int m14; // +0x14
    uint8_t pad18[0x8];
    unsigned char m20; // +0x20
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern __declspec(thread) unsigned char Script_m_bSystemOutput;
extern __declspec(thread) void* Script_pScopeRef;
extern int DAT_1459da0d0;
extern unsigned char BSUntypedPointerHandle_hNull[];
extern void* DAT_1458e0ae0;
extern void* ScriptUtil_LastCreatedReferenceArray;
void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
void* TESObjectREFR_GetHandle(void*, void*);
void* Script_PutNumericIDInFloat(void*, void*);
void* Console_SetTargetREFR(void*);
void* ConsoleLog_PrintLine(void*, const char*, void*, int);

bool Script_PickLastRefFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue)
{
    int tmp;
    void* tmp2;
    unsigned char tmp3[4];
    int tmp4;
    Object* value2;
    if (DAT_1459da0d0 != 0)
    {
        value2 = (Object*)((uint8_t*)ScriptUtil_LastCreatedReferenceArray + ((unsigned __int64)(unsigned int)(DAT_1459da0d0 - 1)) * 4);
    }
    else
    {
        value2 = (Object*)BSUntypedPointerHandle_hNull;
    }
    tmp = value2->m0;
    tmp2 = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&tmp, &tmp2);
    Object3* value9 = (Object3*)tmp2;
    if (tmp2 != 0)
    {
        Script_pScopeRef = tmp2;
        Object2* value5 = (Object2*)tmp2;
        void* result2 = TESObjectREFR_GetHandle(tmp2, tmp3);
        Console_SetTargetREFR(result2);
        tmp4 = value5->m14;
        Script_PutNumericIDInFloat(&tmp4, afReturnValue);
        value9 = (Object3*)value5;
    }
    int value15 = 0;
    if (Script_m_bSystemOutput != 0)
    {
        void* value12;
        int value13;
        if (value9 != 0)
        {
            int value10 = value9->m14;
            void* result5 = value9->vf58();
            value12 = result5;
            value13 = value10;
        }
        else
        {
            value12 = "Not Found";
            value13 = 0;
        }
        ConsoleLog_PrintLine(DAT_1458e0ae0, "PickLastRef: %s (%08X)", value12, value13);
        value15 = value13;
    }
    if (value9 != 0)
    {
        Object4* sub = (Object4*)&value9->m20;
        long result7 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result7 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
    }
    return true;
}
}   // namespace f4m_14051c9b0

// @f4 0x14051d010
// Script::GetSelectedRefFunction   tesscriptfunctions_console.cpp:6872
namespace f4m_14051d020 {
// src: PC_PDB_2019 TESForm (the members this function uses)
class TESForm {
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual const char* Unk1d0();

    uint32_t GetFormID() const { return iFormID; }

    void* sourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// src: PC_PDB_2019 TESObjectREFR
class TESObjectREFR : public TESForm {
};

// The console's text log.  src: f4decomp_symbols.json (ConsoleLog::PrintLine)
class ConsoleLog {
public:
    static ConsoleLog* GetSingleton();
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* DAT_1458e0ae0;

inline ConsoleLog* ConsoleLog::GetSingleton()
{
    return DAT_1458e0ae0;
}

// Whether script and condition functions print their results to the console (per thread).
extern __declspec(thread) bool Script_m_bSystemOutput;

struct SCRIPT_PARAMETER;
class ScriptLocals;

// A script.  src: PC_PDB_2019 Script
class Script {
public:
    // Script::GetNumericIDFromFloat.  src: PC_PDB_2019 0x1404e4400
    static void Script_PutNumericIDInFloat(uint32_t& aiID, const float& adVal);
    static bool GetSelectedRefFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

// src: PC_PDB_2019 0x14051d020
bool Script::GetSelectedRefFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    uint32_t uiID = apRefObject ? apRefObject->GetFormID() : 0;
    Script_PutNumericIDInFloat(uiID, afReturnValue);
    if (Script_m_bSystemOutput) {
        ConsoleLog::GetSingleton()->PrintLine("GetSelectedRef: %s (%08X)", apRefObject ? apRefObject->Unk1d0() : "None", apRefObject ? apRefObject->GetFormID() : 0);
    }
    return true;
}
}   // namespace f4m_14051d020

// @f4 0x14051d0b0
// Script::IsLastRefFunction   tesscriptfunctions_console.cpp:6900
namespace f4m_14051d0c0 {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFileArray;
class TESForm : public BaseFormComponent {
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    uint32_t refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    uint32_t GetRefCount() const { return refCount & 0x3ff; }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

class HandleManager;
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    bool operator==(const BSUntypedPointerHandle& other) const { return bits == other.bits; }

private:
    uint32_t bits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle {
public:
    bool operator==(const BSPointerHandle& other) const { return handle == other.handle; }

private:
    Handle handle;
};
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T*);
    static BSPointerHandle<T> GetHandle(T* ref);
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Find(const T& value) const {
        uint32_t result = static_cast<uint32_t>(-1);
        for (uint32_t i = 0; i < size && result == static_cast<uint32_t>(-1); ++i) {
            if (static_cast<const T*>(this->data)[i] == value)
                result = i;
        }
        return result;
    }
};

extern ObjectRefHandle BSUntypedPointerHandle_hNull;
extern BSTArray<ObjectRefHandle> ScriptUtil_LastCreatedReferenceArray;

template <> inline ObjectRefHandle BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(TESObjectREFR* ref) {
    if (ref && !ref->GetRefCount())
        return BSUntypedPointerHandle_hNull;
    const ObjectRefHandle created = CreateHandle(ref);
    return created;
}

struct SCRIPT_PARAMETER;
class ScriptLocals;
class Script : public TESForm {
public:
    static bool IsLastRefFunction(const SCRIPT_PARAMETER*, const char*, TESObjectREFR*, TESObjectREFR*,
                                  Script*, ScriptLocals*, float&, unsigned int&);
};

// src: PC_PDB_2019 0x14051d0c0
bool Script::IsLastRefFunction(const SCRIPT_PARAMETER*, const char*, TESObjectREFR* ref, TESObjectREFR*,
                               Script*, ScriptLocals*, float& result, unsigned int&) {
    typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> Handles;
    const bool found = ScriptUtil_LastCreatedReferenceArray.Find(Handles::GetHandle(ref)) != UINT32_MAX;
    result = static_cast<float>(found);
    return true;
}
}   // namespace f4m_14051d0c0

// @f4 0x14051d130
// Script::SetLightingPassesFunction   tesscriptfunctions_console.cpp:7293
namespace f4m_14051d140 {
// Always true (a trivial override).
bool Script_SetLightingPassesFunction()
{
    return true;
}
}   // namespace f4m_14051d140

// @f4 0x14051d140
// Script::ToggleGrassUpdateFunction   tesscriptfunctions_console.cpp:7863
namespace f4m_14051d150 {
// Always true (a trivial override).
bool Script_ToggleGrassUpdateFunction()
{
    return true;
}
}   // namespace f4m_14051d150

// @f4 0x14051d150
// Script::SetFogDepthFunction   tesscriptfunctions_console.cpp:7960
namespace f4m_14051d160 {
struct ScriptParameter;
struct ObjectReference;
struct Script;
struct ScriptEventList;

struct DisplayOffset
{
    uint64_t unidentified00;
    uint64_t unidentified08;
    uint64_t unidentified10;
    uint64_t unidentified18;
    uint64_t unidentified20;
    uint64_t unidentified28;
    uint64_t unidentified30;
    uint64_t unidentified38;
    uint64_t unidentified40;
    float horizontal;
    float vertical;
};

struct DisplayController
{
    uint64_t unidentified00;
    uint64_t unidentified08;
    uint64_t unidentified10;
    uint64_t unidentified18;
    uint64_t unidentified20;
    uint64_t unidentified28;
    bool centered;
};

struct DisplayContext
{
    uint64_t unidentified00;
    uint64_t unidentified08;
    uint64_t unidentified10;
    uint64_t unidentified18;
    uint64_t unidentified20;
    uint64_t unidentified28;
    uint64_t unidentified30;
    uint64_t unidentified38;
    uint64_t unidentified40;
    uint64_t unidentified48;
    uint64_t unidentified50;
    uint64_t unidentified58;
    uint64_t unidentified60;
    uint64_t unidentified68;
    DisplayController* controller;
};

struct DisplayManager
{
    uint64_t unidentified00;
    uint64_t unidentified08;
    uint64_t unidentified10;
    uint64_t unidentified18;
    uint64_t unidentified20;
    uint64_t unidentified28;
    uint64_t unidentified30;
    uint64_t unidentified38;
    uint64_t unidentified40;
    uint64_t unidentified48;
    uint64_t unidentified50;
    uint64_t unidentified58;
    uint64_t unidentified60;
    uint64_t unidentified68;
    uint64_t unidentified70;
    uint64_t unidentified78;
    uint64_t unidentified80;
    uint64_t unidentified88;
    uint64_t unidentified90;
    DisplayContext* context;
};

extern DisplayManager* tes_f;
extern bool Atmosphere_bOverrideFogDistance;

bool Script_ParseParameters(const ScriptParameter* parameters, const uint8_t* bytecode,
    uint32_t* offset, ObjectReference* subject, ObjectReference* owner, Script* script,
    ScriptEventList* events, ...);
DisplayOffset* Atmosphere_GetFog(DisplayController* controller);

bool Script_SetFogDepthFunction(const ScriptParameter* parameters, const uint8_t* bytecode,
    ObjectReference* subject, ObjectReference* owner, Script* script,
    ScriptEventList* events, double* result, uint32_t* offset)
{
    int32_t vertical;
    int32_t horizontal;
    horizontal = 0;
    vertical = 0;
    if (!Script_ParseParameters(parameters, bytecode, offset, subject, owner, script, events,
        &horizontal, &vertical))
    {
        return false;
    }

    DisplayOffset* displayOffset = Atmosphere_GetFog(tes_f->context->controller);
    if (displayOffset)
    {
        const bool centered = horizontal == 0 && vertical == 0;
        Atmosphere_bOverrideFogDistance = !centered;
        tes_f->context->controller->centered = centered;
        const float x = static_cast<float>(horizontal);
        const float y = static_cast<float>(vertical);
        displayOffset->horizontal = x;
        displayOffset->vertical = y;
    }
    return true;
}
}   // namespace f4m_14051d160

// @f4 0x14051d390
// Script::ToggleShadowVolumesFunction   tesscriptfunctions_console.cpp:7878
namespace f4m_14051d3a0 {
// Always true (a trivial override).
bool Script_ToggleShadowVolumesFunction()
{
    return true;
}
}   // namespace f4m_14051d3a0

// @f4 0x14051d3a0
// Script::SetForceWetness   tesscriptfunctions_console.cpp:7889
namespace f4m_14051d3b0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetForceWetness" (short name "SFW", help "float, set force wetness"), opcode 0x14d; this is the command's execute function.
// Reads its wetness argument; this build does nothing further with it.
bool Script_SetForceWetness(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    float wetness;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &wetness)) {
        return false;
    }
    return true;
}
}   // namespace f4m_14051d3b0

// @f4 0x14051d3f0
// Script::SetWorldWetnessLevel   tesscriptfunctions_console.cpp:7915
namespace f4m_14051d400 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: Sky (only the debug weather overrides are used here)
struct Sky {
    uint8_t pad000[0x2f8];
    float m_wetnessLevel;               // 2f8
    float m_rainLevel;                  // 2fc
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

extern Sky* BSShaderManager_St;                          // the sky singleton
extern bool DAT_1438c79a8;                          // wetness rendering enabled

// src: string in the executable (console command table: SetWetnessLevel)
bool Cmd_SetWetnessLevel_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    float wetness;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &wetness))
        return false;
    BSShaderManager_St->m_wetnessLevel = DAT_1438c79a8 ? wetness : 0.0f;
    return true;
}
}   // namespace f4m_14051d400

// @f4 0x14051d470
// Script::SetWorldRainLevel   tesscriptfunctions_console.cpp:7936
namespace f4m_14051d480 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: Sky (only the debug weather overrides are used here)
struct Sky {
    uint8_t pad000[0x2f8];
    float m_wetnessLevel;               // 2f8
    float m_rainLevel;                  // 2fc
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

extern Sky* BSShaderManager_St;                          // the sky singleton

// src: string in the executable (console command table: SetRainLevel)
bool Cmd_SetRainLevel_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    float rain;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &rain))
        return false;
    BSShaderManager_St->m_rainLevel = rain;
    return true;
}
}   // namespace f4m_14051d480

// @f4 0x14051d4e0
// Script::SetImageSpaceGlowParamFunction   tesscriptfunctions_console.cpp:8031
namespace f4m_14051d4f0 {
// Always true (a trivial override).
bool Script_SetImageSpaceGlowParamFunction()
{
    return true;
}
}   // namespace f4m_14051d4f0

// @f4 0x14051da60
// Script::HairTint   tesscriptfunctions_console.cpp:8286
namespace f4m_14051da70 {
// Always true (a trivial override).
bool Script_HairTint()
{
    return true;
}
}   // namespace f4m_14051da70

// @f4 0x14051da70
// Script::ToggleAiDetection   tesscriptfunctions_console.cpp:5621
namespace f4m_14051da80 {
// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForRead() throw();
    void UnlockRead() throw();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (ActorKnowledge)
class ActorKnowledge
{
public:
    void ClearDetectionState() throw();
};

// An actor's knowledge entry of its process.
struct KnowledgeEntry
{
    unsigned int hActor;
    ActorKnowledge* pKnowledge;
};

// src: PC_PDB_2019 (AIProcess, 232 bytes)
class AIProcess
{
public:
    BSReadWriteLock* AIProcess_QKnowledgeLock() const throw();                       // AIProcess::QKnowledgeArray (its lock)
    const BSTArray<KnowledgeEntry>* AIProcess_QKnowledgeArray() const throw();        // AIProcess::QKnowledgeArray

    void* pMiddleLow;
    void* pMiddleHigh;
    void* pHigh;
};

// src: PC_PDB_2019 (Actor: the current process at 0x300)
class Actor
{
public:
    char cData[0x300];
    AIProcess* pCurrentProcess;   // 0x300
};

// Clears the detection state of every high process actor.  src: PC_PDB_2019 (ClearDetectionStatesFunctor)
struct ClearDetectionStatesFunctor
{
};

// src: PC_PDB_2019 (ProcessLists: the run-detection switch at 0x30)
class ProcessLists
{
public:
    template <class F>
    void ForHighProcessArray(F& arFunctor) const throw();

    char cData[0x30];
    bool bRunDetection;   // 0x30
};

// src: PC_PDB_2019 (ConsoleLog)
class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...) throw();
};

struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;

// src: PC_PDB_2019 (Script)
class Script
{
public:
    static bool ToggleAiDetection(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

extern __declspec(thread) bool Script_m_bSystemOutput;   // the console's condition output is on
extern ConsoleLog* DAT_1458e0ae0;               // the console log
extern ProcessLists* DAT_1458cee98;             // the process lists
extern Actor* pPlayer_f;                    // the player
extern const char DAT_142c9d990[];              // "AI Detection is  %s"
extern const char DAT_142c9a4a0[];              // "On"
extern const char DAT_142c9a4a4[];              // "Off"

// Turns AI detection on or off; turning it off clears every detection state, the player's own knowledge included.
// src: PC_PDB_2019 0x14051da80
bool Script::ToggleAiDetection(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    DAT_1458cee98->bRunDetection = !DAT_1458cee98->bRunDetection;
    if (!DAT_1458cee98->bRunDetection)
    {
        ClearDetectionStatesFunctor kFunctor;
        DAT_1458cee98->ForHighProcessArray(kFunctor);

        AIProcess* pProcess = pPlayer_f->pCurrentProcess;
        if (pProcess->pHigh)
        {
            BSAutoReadLock kLock(*pProcess->AIProcess_QKnowledgeLock());
            const BSTArray<KnowledgeEntry>* pKnowledge = pProcess->AIProcess_QKnowledgeArray();
            for (BSTArray<KnowledgeEntry>::const_iterator it = pKnowledge->begin(), itEnd = pKnowledge->end(); it != itEnd; ++it)
                (*it).pKnowledge->ClearDetectionState();
        }
    }
    if (Script_m_bSystemOutput)
        DAT_1458e0ae0->PrintLine(DAT_142c9d990, DAT_1458cee98->bRunDetection ? DAT_142c9a4a0 : DAT_142c9a4a4);
    return true;
}
}   // namespace f4m_14051da80

// @f4 0x14051db90
// Script::ToggleAI   tesscriptfunctions_console.cpp:5648
namespace f4m_14051dba0 {
struct SCRIPT_PARAMETER;
class ScriptLocals;

class TESForm {
public:
  virtual ~TESForm();
};
class TESObjectREFR : public TESForm {
public:
  const char *GetBaseFullName() const throw();
};
class Actor : public TESObjectREFR {
public:
  char pad[0x2d0 - 8];
  unsigned int uiBoolBits;
  bool QProcessMe() const throw() { return (uiBoolBits >> 1) & 1; }
  void SetProcessMe(bool abFlags, bool abStopVoice) throw();
  void StopMoving(float afDecelerationMult) throw();
};

class ProcessLists {
public:
  char pad[0x214];
  bool bProcessAI;
  void ToggleAI() throw();
};

class ConsoleLog {
public:
  void PrintLine(const char *apFormat, ...) throw();
};

extern ProcessLists *DAT_1458cee98;
extern ConsoleLog *DAT_1458e0ae0;
extern __declspec(thread) bool Script_m_bSystemOutput;
static inline ConsoleLog *GetConsole() { return DAT_1458e0ae0; }

class Script : public TESForm {
public:
  static bool ParseParameters(const SCRIPT_PARAMETER *, const char *, unsigned int &, TESObjectREFR *,
                              TESObjectREFR *, Script *, ScriptLocals *, ...) throw();
  static bool ToggleAI(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                       TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                       ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
};

// src: PC_PDB_2019 0x14051dba0
bool Script::ToggleAI(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                      TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                      ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
  Actor *pActor = 0;
  if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
                       apScriptLocals, &pActor))
    return false;
  if (!pActor)
    pActor = dynamic_cast<Actor *>(apRefObject);
  if (pActor) {
    pActor->SetProcessMe(!pActor->QProcessMe(), false);
    pActor->StopMoving(1.0f);
    if (Script_m_bSystemOutput)
      GetConsole()->PrintLine("%s processing is  %s", pActor->GetBaseFullName(),
                               pActor->QProcessMe() ? "On" : "Off");
  } else {
    DAT_1458cee98->ToggleAI();
    if (Script_m_bSystemOutput)
      GetConsole()->PrintLine("All AI Processing is  %s", DAT_1458cee98->bProcessAI ? "On" : "Off");
  }
  return true;
}
}   // namespace f4m_14051dba0

// @f4 0x14051dd30
// Script::ToggleMovement   tesscriptfunctions_console.cpp:5693
namespace f4m_14051dd40 {
struct MovementProc { char pad[0x215]; char flag; };
extern MovementProc* DAT_1458cee98;
extern void* DAT_1458e0ae0;
extern const char DAT_142c9a4a0[];
extern const char DAT_142c9a4a4[];
extern const char DAT_142c9d9c8[];
extern __declspec(thread) char Script_m_bSystemOutput;

void ProcessLists_ToggleMovement(MovementProc* p) throw();
void ConsoleLog_PrintLine(void* console, const char* fmt, const char* arg) throw();

bool Script_ToggleMovement()
{
    ProcessLists_ToggleMovement(DAT_1458cee98);
    if (Script_m_bSystemOutput) {
        const char* s = DAT_1458cee98->flag ? DAT_142c9a4a0 : DAT_142c9a4a4;
        ConsoleLog_PrintLine(DAT_1458e0ae0, DAT_142c9d9c8, s);
    }
    return true;
}
}   // namespace f4m_14051dd40

// @f4 0x14051dda0
// Script::ToggleAnimations   tesscriptfunctions_console.cpp:5718
namespace f4m_14051ddb0 {
uint64_t ProcessLists_ToggleAnimation(uint64_t);
uint64_t ConsoleLog_PrintLine(uint64_t, uint64_t, uint64_t);

extern uint64_t DAT_1458cee98;
extern __declspec(thread) uint8_t Script_m_bSystemOutput;
extern unsigned char DAT_142c9a4a0[];
extern unsigned char DAT_142c9a4a4[];
extern unsigned char DAT_142c9d9e8[];
extern uint64_t DAT_1458e0ae0;

uint8_t Script_ToggleAnimations()
{
    const uint64_t value41 = DAT_1458cee98;
    ProcessLists_ToggleAnimation(value41);
    const uint8_t value401 = Script_m_bSystemOutput;
    if (!(value401 == 0)) {
        const uint64_t value461 = DAT_1458cee98;
        const uint8_t value671 = *reinterpret_cast<const uint8_t*>(value461 + 0x216);
        const uint64_t value851 = DAT_1458e0ae0;
        ConsoleLog_PrintLine(value851, reinterpret_cast<uintptr_t>(DAT_142c9d9e8), (value671 != 0) ? reinterpret_cast<uintptr_t>(DAT_142c9a4a0) : reinterpret_cast<uintptr_t>(DAT_142c9a4a4));
    }
    return 1;
}
}   // namespace f4m_14051ddb0

// @f4 0x14051de10
// Script::ShowHeadTrackTarget   tesscriptfunctions_console.cpp:6068
namespace f4m_14051de20 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : kHandle(arHandle.kHandle) {}

    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class Script;
class TESObjectREFR;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// src: PC_PDB_2019 (ExtraDataList::GetHeadTrackTargetExtra)
class ExtraDataList
{
public:
    BSPointerHandle<TESObjectREFR> GetHeadTrackTargetExtra() const throw();
};

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes: its BSHandleRefObject at 0x20, the extra data at 0x100)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();

    __declspec(noalias) const char* GetBaseFullName() const throw();
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData08[0x20 - 8];
    BSHandleRefObject kHandleRefObject;   // 0x20
    char cReferenceData[0x100 - 0x30];
    ExtraDataList* pExtraList;            // 0x100: spExtraList
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
};

__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer(const BSPointerHandle<TESObjectREFR>& arHandle, NiPointer<TESObjectREFR>& arspRefr) throw();   // BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer

// A reference looked up from its handle, held for the scope.
class ObjectRefPtr : public NiPointer<TESObjectREFR>
{
public:
    explicit ObjectRefPtr(const BSPointerHandle<TESObjectREFR>& ahRef) { BSPointerHandleManagerInterface_GetSmartPointer(ahRef, *this); }
};

// src: PC_PDB_2019 (ConsoleLog::PrintLine)
class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...) throw();
};

extern ConsoleLog* DAT_1458e0ae0;                 // the console log
extern __declspec(thread) bool Script_m_bSystemOutput;     // the thread's script runs from the console

// src: PC_PDB_2019 (Script)
class Script
{
public:
    static bool ShowHeadTrackTarget(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// Reports in the console what the actor's head is tracking.
// src: PC_PDB_2019 0x14051de20
bool Script::ShowHeadTrackTarget(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    Actor* pActor = dynamic_cast<Actor*>(apRefObject);
    if (pActor)
    {
        ObjectRefPtr spTarget(pActor->pExtraList->GetHeadTrackTargetExtra());
        if (Script_m_bSystemOutput)
        {
            if (spTarget)
            {
                ConsoleLog* pLog = DAT_1458e0ae0;
                pLog->PrintLine("%s set to look at %s", pActor->GetBaseFullName(), spTarget->GetBaseFullName());
            }
            else
            {
                ConsoleLog* pLog = DAT_1458e0ae0;
                pLog->PrintLine("%s set to not look at anyone", pActor->GetBaseFullName());
            }
        }
    }
    return true;
}
}   // namespace f4m_14051de20

// @f4 0x14051df40
// Script::ToggleHighProcess   tesscriptfunctions_console.cpp:6096
namespace f4m_14051df50 {
// A reference.  src: RTTI
class TESObjectREFR;
// A console command parameter.  src: modding community (Buffout 4 PDB)
struct SCRIPT_PARAMETER;
// The local variables of a running script.  src: modding community (Buffout 4 PDB)
class ScriptLocals;

// The console's output.  src: modding community (Buffout 4 PDB)
class ConsoleLog {
public:
    // ConsoleLog::PrintLine  // src: modding community (Buffout 4 PDB)
    void ConsoleLog_PrintLine(const char* format, ...);
};

// The console's output.  src: reasoned
extern ConsoleLog* DAT_1458e0ae0;
// Whether the console prints the results of its commands on this thread.  src: reasoned
extern __declspec(thread) bool Script_m_bSystemOutput;
// The words the console prints for a switch that is on and off.  src: reasoned
extern const char DAT_142c9a4a0[];
extern const char DAT_142c9a4a4[];

// A console script.  src: RTTI
class Script {
public:
    // Script::ToggleHighProcess  // src: modding community (Buffout 4 PDB)
    static bool ToggleHighProcess(SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* thisObject,
                       TESObjectREFR* containingObject, Script* script, ScriptLocals* locals, float& result,
                       uint32_t& offset);
};

// The lists of actors by how much they are processed.  src: modding community (Buffout 4 PDB)
class ProcessLists {
public:
    // ProcessLists::TurnOffMovementinHigh  // src: modding community (Buffout 4 PDB)
    void ProcessLists_TurnOffMovementinHigh();

    uint8_t pad000[0x32];
    bool runHighProcess;  // src: reasoned (+0x32)
};

// The process lists.  src: reasoned
extern ProcessLists* DAT_1458cee98;

// The console command that turns the AI of the actors in high process on or off.
bool Script::ToggleHighProcess(SCRIPT_PARAMETER*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, float&, uint32_t&)
{
    DAT_1458cee98->runHighProcess = !DAT_1458cee98->runHighProcess;
    if (Script_m_bSystemOutput) {
        DAT_1458e0ae0->ConsoleLog_PrintLine("AI Processing for actors in high is  %s",
                                     DAT_1458cee98->runHighProcess ? DAT_142c9a4a0 : DAT_142c9a4a4);
    }
    if (!DAT_1458cee98->runHighProcess) {
        DAT_1458cee98->ProcessLists_TurnOffMovementinHigh();
    }
    return true;
}
}   // namespace f4m_14051df50

// @f4 0x14051dfd0
// Script::ToggleLowProcess   tesscriptfunctions_console.cpp:6113
namespace f4m_14051dfe0 {
extern __declspec(thread) bool Script_m_bSystemOutput;

struct Settings_14051dfe0
{
    char pad0[0x33];
    bool enabled;       // 0x33
};

extern Settings_14051dfe0* DAT_1458cee98;
extern void* DAT_1458e0ae0;
extern const char DAT_142c9a4a0[];
extern const char DAT_142c9a4a4[];

void ConsoleLog_PrintLine(void* console, const char* format, const char* arg);

bool Script_ToggleLowProcess()
{
    DAT_1458cee98->enabled = !DAT_1458cee98->enabled;
    if (Script_m_bSystemOutput)
        ConsoleLog_PrintLine(DAT_1458e0ae0, "AI Processing for actors in Low is  %s", DAT_1458cee98->enabled ? DAT_142c9a4a0 : DAT_142c9a4a4);
    return true;
}
}   // namespace f4m_14051dfe0

// @f4 0x14051e040
// Script::ToggleMiddleLowProcess   tesscriptfunctions_console.cpp:6129
namespace f4m_14051e050 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: ProcessLists (only the AI processing switches are used here)
struct ProcessLists {
    uint8_t pad00[0x34];
    bool m_runMiddleHighProcess;        // 34
    bool m_runMiddleLowProcess;         // 35
    bool m_runSchedules;                // 36
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ProcessLists* DAT_1458cee98;                 // the process lists singleton
extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: ToggleMiddleLowProcess)
bool Cmd_ToggleMiddleLowProcess_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    DAT_1458cee98->m_runMiddleLowProcess = !DAT_1458cee98->m_runMiddleLowProcess;
    if (Script_m_bSystemOutput)
        DAT_1458e0ae0->ConsoleLog_PrintLine("AI Processing for actors in Middle Low is  %s", DAT_1458cee98->m_runMiddleLowProcess ? "On" : "Off");
    return true;
}
}   // namespace f4m_14051e050

// @f4 0x14051e0b0
// Script::ToggleMiddleHighProcess   tesscriptfunctions_console.cpp:6144
namespace f4m_14051e0c0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: ProcessLists (only the AI processing switches are used here)
struct ProcessLists {
    uint8_t pad00[0x34];
    bool m_runMiddleHighProcess;        // 34
    bool m_runMiddleLowProcess;         // 35
    bool m_runSchedules;                // 36
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ProcessLists* DAT_1458cee98;                 // the process lists singleton
extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: ToggleMiddleHighProcess)
bool Cmd_ToggleMiddleHighProcess_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    DAT_1458cee98->m_runMiddleHighProcess = !DAT_1458cee98->m_runMiddleHighProcess;
    if (Script_m_bSystemOutput)
        DAT_1458e0ae0->ConsoleLog_PrintLine("AI Processing for actors in Middle High is  %s", DAT_1458cee98->m_runMiddleHighProcess ? "On" : "Off");
    return true;
}
}   // namespace f4m_14051e0c0

// @f4 0x14051e120
// Script::ToggleAISchedules   tesscriptfunctions_console.cpp:6159
namespace f4m_14051e130 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: ProcessLists (only the AI processing switches are used here)
struct ProcessLists {
    uint8_t pad00[0x34];
    bool m_runMiddleHighProcess;        // 34
    bool m_runMiddleLowProcess;         // 35
    bool m_runSchedules;                // 36
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ProcessLists* DAT_1458cee98;                 // the process lists singleton
extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: ToggleAiSchedules)
bool Cmd_ToggleAiSchedules_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    DAT_1458cee98->m_runSchedules = !DAT_1458cee98->m_runSchedules;
    if (Script_m_bSystemOutput)
        DAT_1458e0ae0->ConsoleLog_PrintLine("AI Processing of Actor's Editor Schedules is  %s", DAT_1458cee98->m_runSchedules ? "On" : "Off");
    return true;
}
}   // namespace f4m_14051e130

// @f4 0x14051e190
// Script::SpeakSoundFunction   tesscriptfunctions_console.cpp:6175
namespace f4m_14051e1a0 {
class SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;

// src: PDB 1.10.155
struct BSSoundHandle
{
    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};

// src: PDB 1.10.155
struct FixedStringBuffer260
{
    char text[260];
    unsigned int pad;
    const char* pString;
    unsigned int length;
    unsigned int maxLength;
};

// src: PC_PDB_2019 0x14051e1a0
class Script
{
public:
    static bool SpeakSoundFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                   TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                   ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

extern const char DAT_142c4bb83[];
extern const char DAT_142c57b00[];  // "%s"
extern const char DAT_142c9db78[];  // "The NPC will speak the sound now."
extern "C" unsigned char DAT_1436cb328[];
extern "C" unsigned char DAT_1436cc750[];
extern "C" void* DAT_1458e0ae0;
extern __declspec(thread) char Script_m_bSystemOutput;

extern bool Script_ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                          unsigned int* auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
                          Script* apScript, ScriptLocals* apScriptLocals, char* input);
extern int BSStringT_SPrintF(void* buffer, const char* format, ...);
extern "C" void* RTDynamicCast(void* object, int vfDelta, void* sourceType, void* targetType, int flags);
extern "C" int Actor_GetCurrentProcessType(Actor* actor);
extern "C" float Actor_SpeakSoundFunction(Actor* actor, const char* soundName, BSSoundHandle& handle,
                               void* keyword, int iArg, bool bArg1, void* soundOutput,
                               bool bArg2, bool bArg3, bool bArg4);
extern "C" void AIProcess_SetGreetingFlag(void* process, bool value);
extern "C" void AIProcess_SetSoundDelay(void* process, float delay);
extern "C" void ConsoleLog_PrintLine(void* console, const char* text, ...);

bool Script::SpeakSoundFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    BSSoundHandle handle;
    handle.iSoundID = 0xFFFFFFFF;
    handle.bAssumeSuccess = false;
    handle.eState = 0;

    FixedStringBuffer260 filename;
    filename.pString = nullptr;
    filename.length = 0;

    char input[512];
    char wavFileName[512];

    if (!Script_ParseParameters(apParameters, apCompiledParams, &auiOffset, apRefObject, apContainer, apScript,
                       apScriptLocals, input))
        return false;

    strcpy_s(wavFileName, 0x200, input);

    if (apRefObject == nullptr)
        return false;

    Actor* actor = (Actor*)RTDynamicCast(apRefObject, 0, DAT_1436cb328, DAT_1436cc750, 0);
    if (actor == nullptr || actor->pCurrentProcess == nullptr)
        return false;

    if (Actor_GetCurrentProcessType(actor) != 0)
        return false;

    BSStringT_SPrintF(&filename, DAT_142c57b00, input);

    const char* soundName = filename.pString != nullptr ? filename.pString : DAT_142c4bb83;
    float delay = Actor_SpeakSoundFunction(actor, soundName, handle, nullptr, 0, false, nullptr, false, true, false);

    AIProcess_SetGreetingFlag(actor->pCurrentProcess, true);
    AIProcess_SetSoundDelay(actor->pCurrentProcess, delay);

    if (Script_m_bSystemOutput != 0)
        ConsoleLog_PrintLine(DAT_1458e0ae0, DAT_142c9db78);

    return true;
}
}   // namespace f4m_14051e1a0

// @f4 0x14051e360
// Script::ToggleScriptsFunction   tesscriptfunctions_console.cpp:9699
namespace f4m_14051e370 {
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

// src: reasoned name. The script virtual machine; both calls below take its lock at +0x5f8 and use the
// processing flag at +0x600.
class ScriptVirtualMachine {
public:
    bool GameVM_IsFrozen();            // reads its processing flag under its lock
    void GameVM_Freeze(bool value);  // sets it under its lock
};

extern ScriptVirtualMachine* DAT_1458d3308;  // the script virtual machine

bool Script_GetProcessScripts();            // whether script processing is enabled
void Script_SetProcessScripts(bool value);  // sets it

// src: STRING "ToggleScripts" (short name "TSCR", help "Turn Script processing on/off"), opcode 0x160; this is
// the command's execute function.
// Turns script processing on or off, mirrors the change in the script virtual machine and reports it.
bool Script_ToggleScriptsFunction(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    Script_SetProcessScripts(!Script_GetProcessScripts());
    ScriptVirtualMachine* vm = DAT_1458d3308;
    vm->GameVM_Freeze(!vm->GameVM_IsFrozen());
    ConsoleLog* console = DAT_1458e0ae0;
    console->ConsoleLog_PrintLine("Script processing %s", Script_GetProcessScripts() ? "enabled." : "disabled.");
    return true;
}
}   // namespace f4m_14051e370

// @f4 0x14051e3d0
// Script::ToggleGrassFunction   tesscriptfunctions_console.cpp:9714
namespace f4m_14051e3e0 {
// An intrusive smart pointer.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// One row of a rotation matrix (padded to 16 bytes).
struct Unknown14051e3e0MatrixRow {
    float x;
    float y;
    float z;
    float w;
};

// src: PC_PDB_2019 NiMatrix3
struct NiMatrix3 {
    Unknown14051e3e0MatrixRow entry0;
    Unknown14051e3e0MatrixRow entry1;
    Unknown14051e3e0MatrixRow entry2;
};

// src: PC_PDB_2019 NiTransform
struct NiTransform {
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// src: PC_PDB_2019 NiBound
struct NiBound {
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiNode;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;

// src: PC_PDB_2019 NiObject
class NiObject {
public:
    virtual ~NiObject();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168(bool abCulled);

    uint32_t m_uiRefCount;
};

// src: PC_PDB_2019 NiObjectNET
class NiObjectNET : public NiObject {
public:
    const char* m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

// src: PC_PDB_2019 NiAVObject
class NiAVObject : public NiObjectNET {
public:
    bool GetAppCulled() const { return (m_uFlags & 1) != 0; }

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
};

// src: PC_PDB_2019 NiNode
class NiNode : public NiAVObject {
};

// BSTHashMap<uint64_t, GrassType*> (not used here).
struct Unknown14051e3e0GrassTypeMap {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

// BSTArray<NiPointer<BSInstanceTriShape>, BSTArrayHeapAllocator> (not used here).
class Unknown14051e3e0AttachQueue : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: PC_PDB_2019 BGSGrassManager (the members this function uses)
class BGSGrassManager {
public:
    static BGSGrassManager* GetSingleton();
    void SetEnabled(bool abEnabled);

    bool bSingletonBase;
    bool bSavingData;
    Unknown14051e3e0GrassTypeMap GrassTypeMap;
    uint32_t GrassTypeMapLock;
    uint32_t AttachQueueLock;
    Unknown14051e3e0AttachQueue AttachQueue;
    float fGrassRadius;
    NiPointer<NiNode> spGrassNode;
};

extern BGSGrassManager* DAT_1458d0a98;

inline BGSGrassManager* BGSGrassManager::GetSingleton()
{
    return DAT_1458d0a98;
}

// src: PC_PDB_2019 TES
class TES {
public:
    static TES* GetSingleton();
    void LoadAllGrass();
    void RemoveAllGrass();
};

extern TES* tes_f;

inline TES* TES::GetSingleton()
{
    return tes_f;
}

// The console's text log.  src: f4decomp_symbols.json (ConsoleLog::PrintLine)
class ConsoleLog {
public:
    static ConsoleLog* GetSingleton();
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* DAT_1458e0ae0;

inline ConsoleLog* ConsoleLog::GetSingleton()
{
    return DAT_1458e0ae0;
}

struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;

// A script.  src: PC_PDB_2019 Script
class Script {
public:
    static bool ToggleGrassFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

// src: PC_PDB_2019 0x14051e3e0
bool Script::ToggleGrassFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    BGSGrassManager* pManager = BGSGrassManager::GetSingleton();
    NiNode* pGrassNode = pManager->spGrassNode;
    if (pGrassNode) {
        bool bHide = !pGrassNode->GetAppCulled();
        pManager->SetEnabled(!bHide);
        pGrassNode->Unk168(bHide);
        if (bHide) {
            TES::GetSingleton()->RemoveAllGrass();
        } else {
            TES::GetSingleton()->LoadAllGrass();
        }
        ConsoleLog::GetSingleton()->PrintLine("Grass Display %s", !bHide ? "Enabled." : "Disabled.");
    }
    return true;
}
}   // namespace f4m_14051e3e0

// @f4 0x14051e6d0
// Script::ToggleEmotionsFunction   tesscriptfunctions_console.cpp:9914
namespace f4m_14051e6e0 {
extern char* DAT_1458d0880;
extern void* DAT_1458e0ae0;

void ConsoleLog_PrintLine(void* log, const char* format, ...);

// The face generator's "use emotions" switch (BSFaceGenManager singleton, byte at 0x34a4).
inline bool& UseFacialEmotions()
{
    return *reinterpret_cast<bool*>(DAT_1458d0880 + 0x34a4);
}

// Toggles NPC facial emotions and reports the new state on the console.
// src: New Vegas twin (Cmd_ToggleEmotions_Execute, 0x005b7420)
bool Cmd_ToggleEmotions_Execute()
{
    UseFacialEmotions() = !UseFacialEmotions();
    ConsoleLog_PrintLine(DAT_1458e0ae0, "NPC Facial Emotions %s", UseFacialEmotions() ? "Enabled." : "Disabled.");
    return true;
}
}   // namespace f4m_14051e6e0

// @f4 0x14051e730
// Script::TestCode   tesscriptfunctions_console.cpp:9198
namespace f4m_14051e740 {
// Always true (a trivial override).
bool Script_TestCode()
{
    return true;
}
}   // namespace f4m_14051e740

// @f4 0x14051e740
// Script::TestDegradeFunction   tesscriptfunctions_console.cpp:9423
namespace f4m_14051e750 {
// Always true (a trivial override).
bool Script_TestDegradeFunction()
{
    return true;
}
}   // namespace f4m_14051e750

// @f4 0x14051e750
// Script::PrintAILists   tesscriptfunctions_console.cpp:11129
namespace f4m_14051e760 {
// Always true (a trivial override).
bool Script_PrintAILists()
{
    return true;
}
}   // namespace f4m_14051e760

// @f4 0x14051e760
// Script::PrintNPCDialog   tesscriptfunctions_console.cpp:11143
namespace f4m_14051e770 {
extern void* DAT_1458cee98;

void ProcessLists_PrintActorsInDialog(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool Script_PrintNPCDialog(void* context, void* const& item)
{
    ProcessLists_PrintActorsInDialog(DAT_1458cee98, item);
    return true;
}
}   // namespace f4m_14051e770

// @f4 0x14051e780
// Script::CenterOnCellFunction   tesscriptfunctions_console.cpp:6914
namespace f4m_14051e790 {
struct ScriptCommand;
struct ScriptTarget;
struct Script;
struct ScriptLocals;
struct ScriptOutput;
struct Actor;

struct CommandBuffer
{
    char inlineText[512];
    char* text;
    uint16_t length;
    uint16_t capacity;
};

struct Console
{
    virtual void SetExecuting(bool executing) = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void Execute(const char* text) = 0;
};

extern Actor* pPlayer_f;

bool Script_ParseParameters(const ScriptCommand* command, const uint8_t* data, uint32_t* offset,
                  ScriptTarget* target, ScriptTarget* caller, Script* script, ScriptLocals* locals,
                  char* destination);
void PlayerCharacter_CenterOnCell(Actor* actor, const char* destination, bool immediate);
Console* Console_GetVMBridge(bool create);
void BSStringT_Set(CommandBuffer* buffer, const char* text, size_t length);
void BSStringT_op_add(CommandBuffer* buffer, const char* text);

bool Script_CenterOnCellFunction(const ScriptCommand* command, const uint8_t* data, ScriptTarget* target,
                  ScriptTarget* caller, Script* script, ScriptLocals* locals, ScriptOutput* output, uint32_t* offset)
{
    char destination[512] = { 0 };
    if (!Script_ParseParameters(command, data, offset, target, caller, script, locals, destination))
        return false;

    if (destination[0] && destination[1])
    {
        PlayerCharacter_CenterOnCell(pPlayer_f, destination, false);
    }
    else
    {
        Console* console = Console_GetVMBridge(true);
        if (console)
        {
            CommandBuffer buffer;
            buffer.text = 0;
            buffer.length = 0;
            buffer.capacity = 0;
            BSStringT_Set(&buffer, "go(\"", 0);
            BSStringT_op_add(&buffer, destination);
            BSStringT_op_add(&buffer, "\")");
            console->SetExecuting(true);
            const char* commandText = "";
            if (buffer.text)
                commandText = buffer.text;
            console->Execute(commandText);
            console->SetExecuting(false);
        }
    }
    return true;
}
}   // namespace f4m_14051e790

// @f4 0x14051e8e0
// Script::CenterOnExteriorFunction   tesscriptfunctions_console.cpp:6956
namespace f4m_14051e8f0 {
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
class TESDataHandler;
class TESWorldSpace;
class TESObjectCELL;

extern PlayerCharacter* pPlayer_f;  // the player
extern TES* tes_f;              // the world/cell manager
extern TESDataHandler* DAT_1458cf080;   // the data handler

TESWorldSpace* TES_GetWorldSpace(TES* tes);                                        // the current worldspace
TESWorldSpace* TESDataHandler_GetFormOfTypeAtIndex(TESDataHandler* dataHandler, uint8_t formType, uint32_t index);  // a form of a type
void TES_CancelMasterFileLoads(TES* tes);                                                  // locks the loaded cells
void TES_ResumeMasterFileLoads(TES* tes);                                                  // unlocks them
TESObjectCELL* TESWorldSpace_GetCellFromKey(TESWorldSpace* world, int32_t key);               // a loaded cell by packed coordinates
TESObjectCELL* TESWorldSpace_LoadCell(TESWorldSpace* world, int32_t x, int32_t y);      // a cached cell by coordinates
// Finds or creates the exterior cell at the coordinates of a worldspace.
TESObjectCELL* TESDataHandler_NewCell(TESDataHandler* dataHandler, void* unk, int32_t x, int32_t y, TESWorldSpace* world);
void PlayerCharacter_CenterOnCell(PlayerCharacter* player, void* unk, TESObjectCELL* cell);   // moves the player to a cell

// src: STRING "CenterOnExterior" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Moves the player to the exterior cell at the given coordinates of the current worldspace (or the first worldspace,
// form type 0x4A, when there is none).
bool Cmd_CenterOnExterior_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t x = 0;
    int32_t y = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &x, &y)) {
        return false;
    }
    TESWorldSpace* world = TES_GetWorldSpace(tes_f);
    if (!world) {
        world = TESDataHandler_GetFormOfTypeAtIndex(DAT_1458cf080, 0x4A, 0);
        if (!world) {
            return false;
        }
    }
    TES_CancelMasterFileLoads(tes_f);
    TESObjectCELL* cell = TESWorldSpace_GetCellFromKey(world, (static_cast<int16_t>(x) << 16) | static_cast<uint16_t>(y));
    if (!cell) {
        cell = TESWorldSpace_LoadCell(world, x, y);
        if (!cell) {
            cell = TESDataHandler_NewCell(DAT_1458cf080, NULL, x, y, world);
        }
    }
    TES_ResumeMasterFileLoads(tes_f);
    if (cell) {
        PlayerCharacter_CenterOnCell(pPlayer_f, NULL, cell);
    }
    return true;
}
}   // namespace f4m_14051e8f0

// @f4 0x14051ea20
// Script::CenterOnWorldFunction   tesscriptfunctions_console.cpp:7006
namespace f4m_14051ea30 {
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class TESWorldSpace : public TESForm {
public:
    TESObjectCELL* TESWorldSpace_GetCellFromKey(uint32_t cellKey);         // a loaded cell by packed coordinates
    TESObjectCELL* TESWorldSpace_LoadCell(int32_t x, int32_t y);     // a cell by coordinates
};

// src: reasoned name (public name of the game's world manager singleton).
class TES {
public:
    void TES_CancelMasterFileLoads();                      // locks the cell grid
    void TES_ResumeMasterFileLoads();                      // unlocks it
    void TES_SaveWorld(const char* fileName);  // saves the current Havok world to a file
};

// The game's form data handler; it can create a cell of a worldspace.
class TESDataHandler {
public:
    TESObjectCELL* TESDataHandler_NewCell(void* unk, int32_t x, int32_t y, TESWorldSpace* world);
};

class PlayerCharacter {
public:
    void PlayerCharacter_CenterOnCell(void* unk, TESObjectCELL* cell);  // moves the player to the cell
};

extern TES* tes_f;              // the world manager
extern TESDataHandler* DAT_1458cf080;   // the data handler
extern PlayerCharacter* pPlayer_f;  // the player

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "CenterOnWorld" (short name "COW", help "[COW worldname -10 5]"), opcode 0x168; this is the command's
// execute function, named the way the modding community names command handlers (Cmd_<command>_Execute).
// Moves the player to cell (x, y) of the given worldspace, creating the cell when it is not loaded.
bool Cmd_CenterOnWorld_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                               TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                               uint32_t& offset)
{
    TESWorldSpace* world = NULL;
    int32_t x = 0;
    int32_t y = 0;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &world, &x, &y) &&
        world && world->cFormType == 0x4A) {
        tes_f->TES_CancelMasterFileLoads();
        TESObjectCELL* cell = world->TESWorldSpace_GetCellFromKey((static_cast<int16_t>(x) << 16) | static_cast<uint16_t>(y));
        if (!cell) {
            cell = world->TESWorldSpace_LoadCell(x, y);
            if (!cell) {
                cell = DAT_1458cf080->TESDataHandler_NewCell(NULL, x, y, world);
            }
        }
        tes_f->TES_ResumeMasterFileLoads();
        if (cell) {
            pPlayer_f->PlayerCharacter_CenterOnCell(NULL, cell);
        }
        return true;
    }
    return false;
}
}   // namespace f4m_14051ea30

// @f4 0x14051eb50
// Script::ShowRenderPasses   tesscriptfunctions_console.cpp:11008
namespace f4m_14051eb60 {
// Always true (a trivial override).
bool Script_ShowRenderPasses()
{
    return true;
}
}   // namespace f4m_14051eb60

// @f4 0x14051eb60
// Script::FreezeRendererAccumulation   tesscriptfunctions_console.cpp:11019
namespace f4m_14051eb70 {
extern void* DAT_1458e0ae0;
extern const char DAT_142c9ea18[];
void ConsoleLog_PrintLine(void*, const char*);

bool Script_FreezeRendererAccumulation()
{
    ConsoleLog_PrintLine(DAT_1458e0ae0, DAT_142c9ea18);
    return true;
}
}   // namespace f4m_14051eb70

// @f4 0x14051eb90
// Script::ToggleOcclusion   tesscriptfunctions_console.cpp:11031
namespace f4m_14051eba0 {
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
extern bool BSShaderManager_bOcclusionQuery;         // whether geometry occlusion queries are enabled

// src: STRING "ToggleOcclusion" (short name "tocc", help "toggle occlusion query for geometry"), opcode 0x185;
// this is the command's execute function.
// Turns occlusion queries for geometry on or off and reports the new state on the console.
bool Script_ToggleOcclusion(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    BSShaderManager_bOcclusionQuery = !BSShaderManager_bOcclusionQuery;
    DAT_1458e0ae0->ConsoleLog_PrintLine("Occlusion Query : %s", BSShaderManager_bOcclusionQuery ? "on" : "off");
    return true;
}
}   // namespace f4m_14051eba0

// @f4 0x14051ebe0
// Script::OutputMemContexts   tesscriptfunctions_console.cpp:11047
namespace f4m_14051ebf0 {
extern void* DAT_1458e0ae0;
extern const char DAT_142c9ea50[];
void ConsoleLog_PrintLine(void*, const char*);

bool Script_OutputMemContexts()
{
    ConsoleLog_PrintLine(DAT_1458e0ae0, DAT_142c9ea50);
    return true;
}
}   // namespace f4m_14051ebf0

// @f4 0x14051ec10
// Script::ResetMemContexts   tesscriptfunctions_console.cpp:11062
namespace f4m_14051ec20 {
extern void* DAT_1458e0ae0;
extern const char DAT_142c9eab0[];
void ConsoleLog_PrintLine(void*, const char*);

bool Script_ResetMemContexts()
{
    ConsoleLog_PrintLine(DAT_1458e0ae0, DAT_142c9eab0);
    return true;
}
}   // namespace f4m_14051ec20

// @f4 0x14051f4a0
// Script::OutputMemStatsFullWalk   tesscriptfunctions_console.cpp:10049
namespace f4m_14051f4b0 {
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

class MemoryManager;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void MemoryManagerFile_ctor(void* report, const char* fileName);                 // opens a memory statistics report file
void MemoryManager_OutputDebugInfo(MemoryManager* manager, void* report, bool unk);     // writes the heap statistics to a report
void MemoryManagerFile_dtor(void* report);                                       // closes the report

// src: STRING "OutputMemStats" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Writes the heap manager's statistics to the given file (default "OutputMemStats.mhd").
bool Cmd_OutputMemStats_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char fileName[512] = "";
    strncpy_s(fileName, sizeof(fileName), "OutputMemStats.mhd", sizeof(fileName) - 1);
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, fileName)) {
        strncpy_s(fileName, sizeof(fileName), "OutputMemStats.mhd", sizeof(fileName) - 1);
    }
    void* report[4];
    MemoryManagerFile_ctor(report, fileName);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_OutputDebugInfo(&DAT_1438cc980, report, true);
    MemoryManagerFile_dtor(report);
    return true;
}
}   // namespace f4m_14051f4b0

// @f4 0x14051f5c0
// Script::SetMemCheckPoint   tesscriptfunctions_console.cpp:10071
namespace f4m_14051f5d0 {
// Always true (a trivial override).
bool Script_SetMemCheckPoint()
{
    return true;
}
}   // namespace f4m_14051f5d0

// @f4 0x14051f5d0
// Script::GetMemCheckPoint   tesscriptfunctions_console.cpp:10101
namespace f4m_14051f5e0 {
// Always true (a trivial override).
bool Script_GetMemCheckPoint()
{
    return true;
}
}   // namespace f4m_14051f5e0

// @f4 0x14051f5e0
// Script::IncMemCheckPoint   tesscriptfunctions_console.cpp:10124
namespace f4m_14051f5f0 {
// Always true (a trivial override).
bool Script_IncMemCheckPoint()
{
    return true;
}
}   // namespace f4m_14051f5f0

// @f4 0x14051f5f0
// Script::OutputAllocations   tesscriptfunctions_console.cpp:10164
namespace f4m_14051f600 {
// Always true (a trivial override).
bool Script_OutputAllocations()
{
    return true;
}
}   // namespace f4m_14051f600

// @f4 0x14051f600
// Script::RunCompaction   tesscriptfunctions_console.cpp:16508
namespace f4m_14051f610 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void MemoryManager_CleanPools(void*);
void MemoryManager_CleanCompactingStore(void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void bhkWorld_GarbageCollectHavokMemory();

bool Script_RunCompaction()
{
    bhkWorld_GarbageCollectHavokMemory();
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_CleanCompactingStore(DAT_1438cc980, 0);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_CleanPools(DAT_1438cc980);
    return true;
}
}   // namespace f4m_14051f610

// @f4 0x14051f670
// Script::ToggleAnimatorCam   tesscriptfunctions_console.cpp:16524
namespace f4m_14051f680 {
extern void* DAT_1458ceb28;

void PlayerCamera_ToggleAnimatorMode(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool Script_ToggleAnimatorCam(void* context, void* const& item)
{
    PlayerCamera_ToggleAnimatorMode(DAT_1458ceb28, item);
    return true;
}
}   // namespace f4m_14051f680

// @f4 0x14051f690
// Script::SetSubgraphToDebug   tesscriptfunctions_console.cpp:16546
namespace f4m_14051f6a0 {
// Always true (a trivial override).
bool Script_SetSubgraphToDebug()
{
    return true;
}
}   // namespace f4m_14051f6a0

// @f4 0x14051f6a0
// Script::HavokVDBCapture   tesscriptfunctions_console.cpp:16598
namespace f4m_14051f6b0 {
// Always true (a trivial override).
bool Script_HavokVDBCapture()
{
    return true;
}
}   // namespace f4m_14051f6b0

// @f4 0x14051f6b0
// Script::PlaySyncAnim   tesscriptfunctions_console.cpp:16706
namespace f4m_14051f6c0 {
// src: PC_PDB_2019 0x14051f6c0  static bool Script::PlaySyncAnim(...)


void BSFixedString_ctor(BSFixedString* str);
BSFixedString* BSFixedString_ctor_2(BSFixedString* str, const char* text);
void BSFixedString_dtor(BSFixedString* str);
BSFixedString* BSFixedString_op_assign(BSFixedString* self, const BSFixedString* other);
uint32_t BSFixedString_QLength(const BSFixedString* str);
const char* BSFixedString_QString(const BSFixedString* str);

// One-member holders for the text and id locals of the two console reports (idioms/10: held in a struct,
// they are coloured before the scratch temporaries, which then take rax as the game does).
struct TextBox_14051f6c0 {
    const char* p;
};

struct IdBox_14051f6c0 {
    uint32_t v;
};

struct ActionInputData_14051f6c0 {
    float value;                     
};

// TESActionData as far as this function touches it (0x60 bytes; the game's base ActionInput has the first fields).
struct ActionInput_14051f6c0 {
    void* vptr;                                   // 0x00
    TESObjectREFR* ref;                           // 0x08
    TESObjectREFR* targetRef;                     // 0x10
    uint64_t unk18;                               // 0x18
    uint64_t unk20;                               // 0x20
    BSFixedString animName;                       // 0x28
    BSFixedString eventName;                      // 0x30
    uint32_t unk38;                               // 0x38
    uint32_t unk3c;                               // 0x3c
    __m128i unk40;                                // 0x40
    uint32_t unk50;                               // 0x50
    uint32_t unk54;                               // 0x54
    uint32_t flags;                               // 0x58
    uint32_t unk5c;                               // 0x5c
};

extern TESObjectREFR* pPlayer_f;
extern void* DAT_1459d7608;
extern void* DAT_1458e0ae0;
extern const char DAT_142c9f830[];
extern const char DAT_142c9f8b0[];
extern const char DAT_142c9f930[];
extern uint8_t DAT_142c4a2a8[];
extern uint8_t DAT_142c4a270[];

bool Script_ParseParameters(const void* params, const char* name, uint32_t& count,
                   TESObjectREFR* refA, TESObjectREFR* refB, void* script, void* locals, ...);
void ActionInput_ctor(ActionInput_14051f6c0* self, int priority, TESObjectREFR* ref,
                   void* action, TESObjectREFR* targetRef, ActionInputData_14051f6c0 data);
bool BGSSynchronizedAnimationManager_InspectAction(void* manager, ActionInput_14051f6c0* input);
void ActionInput_SetRef(ActionInput_14051f6c0* input, TESObjectREFR* ref);
void ActionInput_SetTargetRef(ActionInput_14051f6c0* input, TESObjectREFR* ref);
bool BGSSynchronizedAnimationManager_IsSynchronizedEvent(void* manager, TESObjectREFR* ref, const BSFixedString& str);
void ConsoleLog_PrintLine(void* logger, const char* format, ...);
bool TESActionData_DoIt(ActionInput_14051f6c0* input);
void ActionInput_dtor(ActionInput_14051f6c0* input);

bool Script_PlaySyncAnim(const void* params, const char* scriptName,
                   TESObjectREFR* refA, TESObjectREFR* refB,
                   void* script, void* locals, float& outFloat, uint32_t& outCount)
{
    bool result;
    ActionInputData_14051f6c0 inputData;
    char animEvent[0x200];
    TESObjectREFR* extracted = 0;
    ActionInput_14051f6c0 input;
    BSFixedString tempName;

    if (!refA ||
        !Script_ParseParameters(params, scriptName, outCount, refA, refB, script, locals,
                       animEvent, &extracted))
        return false;

    inputData.value = 0.0f;
    ActionInput_ctor(&input, 0, extracted ? extracted : pPlayer_f, 0, refA, inputData);

    BSFixedString_ctor(&input.animName);
    BSFixedString_ctor(&input.eventName);
    input.unk40 = _mm_castps_si128(_mm_setzero_ps());
    input.vptr = DAT_142c4a2a8;
    input.unk38 = 0;
    input.unk50 = 0;
    input.flags = 0;
    BSFixedString_op_assign(&input.animName, BSFixedString_ctor_2(&tempName, animEvent));
    BSFixedString_dtor(&tempName);
    input.flags = 2;
    BGSSynchronizedAnimationManager_InspectAction(DAT_1459d7608, &input);

    if (BSFixedString_QLength(&input.eventName) == 0)
    {
        TESObjectREFR* held = input.ref;
        if (held)
            held->IncRefCount();

        ActionInput_SetRef(&input, input.targetRef);
        ActionInput_SetTargetRef(&input, held);
        BGSSynchronizedAnimationManager_InspectAction(DAT_1459d7608, &input);

        if (BSFixedString_QLength(&input.eventName) == 0)
        {
            ActionInput_SetTargetRef(&input, input.ref);
            ActionInput_SetRef(&input, held);
        }

        if (held)
            held->DecRefCount();
    }

    if (BSFixedString_QLength(&input.eventName) == 0)
    {
        result = false;
        if (BGSSynchronizedAnimationManager_IsSynchronizedEvent(DAT_1459d7608, input.ref, input.animName) || !input.ref)
        {
            TESObjectREFR* ref = input.targetRef;
            if (ref)
            {
                TextBox_14051f6c0 text = { BSFixedString_QString(&input.animName) };
                void* logger = DAT_1458e0ae0;
                IdBox_14051f6c0 id = { input.targetRef->iFormID };
                const char* name = ref->GetFormEditorID();
                ConsoleLog_PrintLine(logger, DAT_142c9f8b0, name, id.v, text.p);
            }
        }
        else
        {
            TESObjectREFR* ref = input.ref;
            TextBox_14051f6c0 text = { BSFixedString_QString(&input.animName) };
            void* logger = DAT_1458e0ae0;
            IdBox_14051f6c0 id = { input.ref->iFormID };
            const char* name = ref->GetFormEditorID();
            ConsoleLog_PrintLine(logger, DAT_142c9f830, name, id.v, text.p);
        }
    }
    else
    {
        result = TESActionData_DoIt(&input);
        if (!result)
            ConsoleLog_PrintLine(DAT_1458e0ae0, DAT_142c9f930);
    }

    input.vptr = DAT_142c4a270;
    BSFixedString_dtor(&input.eventName);
    BSFixedString_dtor(&input.animName);
    ActionInput_dtor(&input);
    return result;
}
}   // namespace f4m_14051f6c0

// @f4 0x14051f9c0
// Script::AddWatchAddress   tesscriptfunctions_console.cpp:10205
namespace f4m_14051f9d0 {
// Always true (a trivial override).
bool Script_AddWatchAddress()
{
    return true;
}
}   // namespace f4m_14051f9d0

// @f4 0x14051f9d0
// Script::RemoveWatchAddress   tesscriptfunctions_console.cpp:10230
namespace f4m_14051f9e0 {
// Always true (a trivial override).
bool Script_RemoveWatchAddress()
{
    return true;
}
}   // namespace f4m_14051f9e0

// @f4 0x14051f9e0
// Script::OutputTextureUseMap   tesscriptfunctions_console.cpp:9995
namespace f4m_14051f9f0 {
// Always true (a trivial override).
bool Script_OutputTextureUseMap()
{
    return true;
}
}   // namespace f4m_14051f9f0

// @f4 0x14051f9f0
// Script::OutputArchiveProfile   tesscriptfunctions_console.cpp:10253
namespace f4m_14051fa00 {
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

bool ArchiveManager_OutputProfileStats(const char* fileName);  // writes the archive profile to a file; false when profiling is off

// src: STRING "OutputArchiveProfile" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Writes the archive profile to the given file (default "ArchiveProfile.txt", ".txt" appended when missing).
bool Cmd_OutputArchiveProfile_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                      TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                      ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char fileName[512];
    strcpy_s(fileName, sizeof(fileName), "ArchiveProfile.txt");
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, fileName)) {
        strcpy_s(fileName, sizeof(fileName), "ArchiveProfile.txt");
    }
    if (!strstr(fileName, ".txt")) {
        strcat_s(fileName, sizeof(fileName), ".txt");
    }
    if (ArchiveManager_OutputProfileStats(fileName)) {
        DAT_1458e0ae0->ConsoleLog_PrintLine("Outputting Archive profile to file %s", fileName);
    } else {
        DAT_1458e0ae0->ConsoleLog_PrintLine("Archive profiling is not enabled");
    }
    return true;
}
}   // namespace f4m_14051fa00

// @f4 0x14051fb10
// Script::QuitGame   tesscriptfunctions_console.cpp:10442
namespace f4m_14051fb20 {
uint64_t ConsoleLog_PrintLine(uint64_t, uint64_t);

extern uint64_t DAT_1458e0ae0;
extern unsigned char DAT_142c9e92c[];
extern uint64_t appMain;

uint8_t Script_QuitGame()
{
    const uint64_t value1 = DAT_1458e0ae0;
    ConsoleLog_PrintLine(value1, reinterpret_cast<uintptr_t>(DAT_142c9e92c));
    const uint64_t value3 = appMain;
    *reinterpret_cast<uint8_t*>(value3 + 0x24) = 1;
    return 1;
}
}   // namespace f4m_14051fb20

// @f4 0x14051fb40
// Script::Screenshot   tesscriptfunctions_console.cpp:10457
namespace f4m_14051fb50 {
extern void* DAT_1458d0ad8;
extern void* DAT_1458e0ae0;

void ConsoleLog_PrintLine(void*, const char*);
void MenuControls_QueueScreenshot(void*);

bool Script_Screenshot()
{
    ConsoleLog_PrintLine(DAT_1458e0ae0, "Taking screenshot.");
    MenuControls_QueueScreenshot(DAT_1458d0ad8);
    return true;
}
}   // namespace f4m_14051fb50

// @f4 0x14051fb70
// Script::SaveIniFiles   tesscriptfunctions_console.cpp:10281
namespace f4m_14051fb80 {
template <class T>
struct SettingTAccess : SettingT<T> {
    static T* Get() {
        SettingT<T>::InitCollection();
        return SettingT<T>::pCollection;
    }
};

struct CollectionAccess : SettingCollection<Setting> {
    void DoWrite(const char* file) {
        if (file) {
            if (file != pSettingFile) {
                strcpy_s(pSettingFile, 260, file);
            }
        } else {
            pSettingFile[0] = 0;
        }
        if (Open(true)) {
            WriteSettings();
            Close();
        }
    }
};

bool Script_SaveIniFiles() {
    ((CollectionAccess*)(SettingCollection<Setting>*)SettingTAccess<INISettingCollection>::Get())->DoWrite(
        SettingTAccess<INISettingCollection>::Get()->pSettingFile);
    ((CollectionAccess*)(SettingCollection<Setting>*)SettingTAccess<INIPrefSettingCollection>::Get())->DoWrite(
        SettingTAccess<INIPrefSettingCollection>::Get()->pSettingFile);
    return true;
}
}   // namespace f4m_14051fb80

// @f4 0x14051fc40
// Script::DPageSnapshot   tesscriptfunctions_console.cpp:10309
namespace f4m_14051fc50 {
// Always true (a trivial override).
bool Script_DPageSnapshot()
{
    return true;
}
}   // namespace f4m_14051fc50

// @f4 0x14051fc50
// Script::OutputFixedStringTable   tesscriptfunctions_console.cpp:10328
namespace f4m_14051fc60 {
// Always true (a trivial override).
bool Script_OutputFixedStringTable()
{
    return true;
}
}   // namespace f4m_14051fc60

// @f4 0x14051fc60
// Script::RevertWorld   tesscriptfunctions_console.cpp:9971
namespace f4m_14051fc70 {
extern void* pSaveLoadGame;

void BGSSaveLoadGame_RevertCurrentChanges(void*, int, int);

bool Script_RevertWorld()
{
    BGSSaveLoadGame_RevertCurrentChanges(pSaveLoadGame, 0, 0);
    return true;
}
}   // namespace f4m_14051fc70

// @f4 0x14051fc90
// Script::ToggleDetectionStats   tesscriptfunctions_console.cpp:2539
namespace f4m_14051fca0 {
// src: PC_PDB_2019 0x14051fca0

struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;

template <unsigned int INDEX_BITS, unsigned int FLAG_BITS>
class BSUntypedPointerHandle
{
public:
	unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class HandleManager;

template <class T, class Manager>
struct BSPointerHandleManagerInterface
{
	static BSPointerHandle<T> CreateHandle(T* apRef);
};

class Actor
{
public:
	unsigned char pad00[0x28];
	unsigned int uiRefCount;   // 28

	unsigned int QRefCount() const { return uiRefCount & 0x3FF; }
};

struct DetectionDebugData
{
	unsigned char pad00[0x2C];
	BSPointerHandle<Actor> hStatsActor;   // 2C
	bool bPrintStats;                     // 30
	bool bShowStats;                      // 31
};

class ConsoleLog
{
public:
	void PrintLine(const char* apFormat, ...);
};

extern DetectionDebugData* DAT_1458cee98;
extern Actor* pPlayer_f;
extern BSPointerHandle<Actor> BSUntypedPointerHandle_hNull;
extern ConsoleLog* DAT_1458e0ae0;
extern const char DAT_142c9a4a0[];
extern const char DAT_142c9a4a4[];
extern __declspec(thread) bool Script_m_bSystemOutput;

class Script
{
public:
	static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
	static bool Script_ToggleDetectionStats(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

inline BSPointerHandle<Actor> GetActorHandle(Actor* apActor)
{
	if (apActor && apActor->QRefCount() == 0)
		return BSUntypedPointerHandle_hNull;
	return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(apActor);
}

bool Script::Script_ToggleDetectionStats(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
	DAT_1458cee98->bShowStats = !DAT_1458cee98->bShowStats;
	Actor* pactor = 0;
	if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pactor))
		return false;
	if (!pactor)
		pactor = pPlayer_f;
	DAT_1458cee98->hStatsActor = GetActorHandle(pactor);
	if (Script_m_bSystemOutput)
		DAT_1458e0ae0->PrintLine("AI Detection stats printing is  %s", DAT_1458cee98->bShowStats ? DAT_142c9a4a0 : DAT_142c9a4a4);
	return true;
}
}   // namespace f4m_14051fca0

// @f4 0x14051fda0
// Script::SetTargetRefraction   tesscriptfunctions_console.cpp:3133
namespace f4m_14051fdb0 {
struct SCRIPT_PARAMETER;  // src: PDB 1.10.155

extern "C" unsigned char DAT_1436cb328[];   // RTTI type descriptor of the reference's class
extern "C" unsigned char DAT_1436cc750[];   // RTTI type descriptor of the actor class
extern "C" const char DAT_142c9b0d0[];      // "%s refraction has been set to %f"
extern "C" void* DAT_1458e0ae0;             // g_console
extern "C" void* pPlayer_f;             // pPlayer.m_pObject
extern __declspec(thread) unsigned char Script_m_bSystemOutput;  // console output enabled

typedef void* (__fastcall* Get3DFn)(void* pObject);
typedef void (__fastcall* SetRefractionFn)(void* pObject, bool bOn, float amount);

// Runtime helper behind dynamic_cast: object, vtable delta, source and target
// type descriptors, reference flag.
extern "C" void* RTDynamicCast(void* pObject, int iVfDelta, void* pSrcType, void* pTgtType, int bIsReference);
extern "C" bool Script_ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                              unsigned int* auiOffset, void* apRefObject, void* apContainer,
                              void* apScript, void* apScriptLocals, float* afReturnValue);
extern "C" const char* TESObjectREFR_GetBaseFullName(void* apRefObject);
extern "C" void ConsoleLog_PrintLine(void* pConsole, const char* pFormat, ...);
extern "C" void BSLightingShaderProperty_SetRefractionRecurse(void* pObject, bool bFlag, float amount, bool bRecurse);

// Script::SetTargetRefraction  // src: PDB 1.10.155
bool Script_SetTargetRefraction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                   void* apRefObject, void* apContainer, void* apScript,
                   void* apScriptLocals, float* afReturnValue, unsigned int* auiOffset)
{
    void* pNode;
    float famount[4];
    void* pObject = apRefObject;

    famount[0] = 0.0f;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, pObject, apContainer,
                       apScript, apScriptLocals, famount))
        return false;

    float amount = famount[0];
    if (pObject == nullptr)
        pObject = pPlayer_f;

    // Clamp the parsed strength into [0, 1].
    if (!(amount >= 1.0f))
    {
        if (!(amount > 0.0f))
            amount = 0.0f;
    }
    else
    {
        amount = 1.0f;
    }

    famount[0] = amount;
    bool bOn = amount > 0.0f;

    // The reference itself carries the refraction when it is an actor.
    void* pActor = RTDynamicCast(pObject, 0, DAT_1436cb328, DAT_1436cc750, 0);
    if (pActor != nullptr)
    {
        ((SetRefractionFn)(*(void***)pActor)[0x740 / 8])(pActor, bOn, famount[0]);
    }
    else if (pObject != nullptr)
    {
        // Otherwise walk the reference's shader property tree.
        void** pVtable = *(void***)pObject;
        pNode = ((Get3DFn)pVtable[0x460 / 8])(pObject);
        if (pNode != nullptr)
        {
            BSLightingShaderProperty_SetRefractionRecurse(pNode, false, 0.0f, false);
            BSLightingShaderProperty_SetRefractionRecurse(pNode, false, 0.0f, true);
            BSLightingShaderProperty_SetRefractionRecurse(pNode, bOn, famount[0], false);
        }
    }

    if (Script_m_bSystemOutput != 0 && pObject != nullptr)
    {
        void* pConsole = DAT_1458e0ae0;
        ConsoleLog_PrintLine(pConsole, DAT_142c9b0d0, TESObjectREFR_GetBaseFullName(pObject), famount[0]);
    }

    return true;
}
}   // namespace f4m_14051fdb0

// @f4 0x14051ff50
// Script::SetTargetFalloff   tesscriptfunctions_console.cpp:3222
namespace f4m_14051ff60 {
struct CommandParameter;
struct ObjectReference;
struct Script;
struct ScriptLocals;
struct Console;

struct AxisScales
{
    float x;
    float y;
    float z;
    float uniform;

    void Multiply(float direction)
    {
        x *= direction;
        y *= direction;
        z *= direction;
        uniform *= direction;
    }
};

extern AxisScales NiColorA_WHITE;
extern Console* DAT_1458e0ae0;
extern __declspec(thread) bool Script_m_bSystemOutput;

bool Script_ParseParameters(const CommandParameter* parameters, const void* scriptData,
    uint32_t* opcodeOffset, ObjectReference* reference, ObjectReference* container,
    Script* script, ScriptLocals* locals, ...);
void ConsoleLog_PrintLine(Console* console, const char* message, ...);

bool Script_SetTargetFalloff(const CommandParameter* parameters, const void* scriptData,
    ObjectReference* reference, ObjectReference* container, Script* script,
    ScriptLocals* locals, double* result, uint32_t* opcodeOffset)
{
    if (reference)
    {
        AxisScales scales = NiColorA_WHITE;
        scales.Multiply(-1.0f);
        if (!Script_ParseParameters(parameters, scriptData, opcodeOffset,
                reference, container, script, locals, &scales.x, &scales.y, &scales.z, &scales.uniform))
            return false;
    }
    else if (Script_m_bSystemOutput)
    {
        ConsoleLog_PrintLine(DAT_1458e0ae0, "No Reference Selected");
    }
    return true;
}
}   // namespace f4m_14051ff60

// @f4 0x140520050
// Script::SetTargetDOF   tesscriptfunctions_console.cpp:3281
namespace f4m_140520060 {
uint64_t ConsoleLog_PrintLine(uint64_t, uint64_t);

extern __declspec(thread) uint8_t Script_m_bSystemOutput;
extern uint64_t DAT_1458e0ae0;
extern unsigned char DAT_142c9c760[];

uint8_t Script_SetTargetDOF()
{
    const uint8_t value281 = Script_m_bSystemOutput;
    if (!(value281 == 0)) {
        const uint64_t value341 = DAT_1458e0ae0;
        ConsoleLog_PrintLine(value341, reinterpret_cast<uintptr_t>(DAT_142c9c760));
    }
    return 1;
}
}   // namespace f4m_140520060

// @f4 0x1405200a0
// Script::ToggleFullScreenMotionBlur   tesscriptfunctions_console.cpp:3297
namespace f4m_1405200b0 {
// Always true (a trivial override).
bool Script_ToggleFullScreenMotionBlur()
{
    return true;
}
}   // namespace f4m_1405200b0

// @f4 0x1405200b0
// Script::SetTrilinearThreshold   tesscriptfunctions_console.cpp:3313
namespace f4m_1405200c0 {
extern __declspec(thread) bool Script_m_bSystemOutput;
extern void* DAT_1458e0ae0;

void ConsoleLog_PrintLine(void* log, const char* format, ...);
bool Script_ParseParameters(void* a, void* b, void* c, void* d, void* e, void* f, void* g, float* h);

bool Script_SetTrilinearThreshold(void* a, void* b, void* c, void* d, void* e, void* f, void* g, void* h)
{
    float value = 0.0f;
    bool result = Script_ParseParameters(a, b, h, c, d, e, f, &value);
    if (!result) {
        return result;
    }
    if (Script_m_bSystemOutput) {
        ConsoleLog_PrintLine(DAT_1458e0ae0, "This function not supported");
    }
    return true;
}
}   // namespace f4m_1405200c0

// @f4 0x140520140
// Script::SetVelFunction   tesscriptfunctions_console.cpp:3426
namespace f4m_140520150 {
class NiAVObject;

// src: PC_PDB_2019 NiPoint3
class NiPoint3 {
public:
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}

    float x;
    float y;
    float z;
};

// src: PC_PDB_2019 TESObjectREFR (the virtual function this function calls)
class TESObjectREFR {
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual void Unk1d0();
    virtual void Unk1d8();
    virtual void Unk1e0();
    virtual void Unk1e8();
    virtual void Unk1f0();
    virtual void Unk1f8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2a0();
    virtual void Unk2a8();
    virtual void Unk2b0();
    virtual void Unk2b8();
    virtual void Unk2c0();
    virtual void Unk2c8();
    virtual void Unk2d0();
    virtual void Unk2d8();
    virtual void Unk2e0();
    virtual void Unk2e8();
    virtual void Unk2f0();
    virtual void Unk2f8();
    virtual void Unk300();
    virtual void Unk308();
    virtual void Unk310();
    virtual void Unk318();
    virtual void Unk320();
    virtual void Unk328();
    virtual void Unk330();
    virtual void Unk338();
    virtual void Unk340();
    virtual void Unk348();
    virtual void Unk350();
    virtual void Unk358();
    virtual void Unk360();
    virtual void Unk368();
    virtual void Unk370();
    virtual void Unk378();
    virtual void Unk380();
    virtual void Unk388();
    virtual void Unk390();
    virtual void Unk398();
    virtual void Unk3a0();
    virtual void Unk3a8();
    virtual void Unk3b0();
    virtual void Unk3b8();
    virtual void Unk3c0();
    virtual void Unk3c8();
    virtual void Unk3d0();
    virtual void Unk3d8();
    virtual void Unk3e0();
    virtual void Unk3e8();
    virtual void Unk3f0();
    virtual void Unk3f8();
    virtual void Unk400();
    virtual void Unk408();
    virtual void Unk410();
    virtual void Unk418();
    virtual void Unk420();
    virtual void Unk428();
    virtual void Unk430();
    virtual void Unk438();
    virtual void Unk440();
    virtual void Unk448();
    virtual void Unk450();
    virtual void Unk458();
    virtual NiAVObject* Unk460() const;
};

// src: PC_PDB_2019 bhkUtilFunctions, f4decomp_symbols.json
namespace bhkUtilFunctions {
void AddVelocity(NiAVObject* apObject, const NiPoint3& arVelocity, bool abRecurse);
}

struct SCRIPT_PARAMETER;
class ScriptLocals;

// A script.  src: PC_PDB_2019 Script, f4decomp_symbols.json
class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, uint32_t& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool SetVelFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

// src: PC_PDB_2019 0x140520150
bool Script::SetVelFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    char cAxis;
    float fPos = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &cAxis, &fPos)) {
        return false;
    }
    if (apRefObject) {
        NiPoint3 pos(0.0f, 0.0f, 0.0f);
        switch (cAxis) {
        case 'X':
            pos.x = fPos;
            break;
        case 'Y':
            pos.y = fPos;
            break;
        case 'Z':
            pos.z = fPos;
            break;
        }
        bhkUtilFunctions::AddVelocity(apRefObject->Unk460(), pos, true);
    }
    return true;
}
}   // namespace f4m_140520150

// @f4 0x140520490
// Script::ToggleRefractionDebug   tesscriptfunctions_console.cpp:2564
namespace f4m_1405204a0 {
extern bool BSShaderAccumulator_bShowRefractionDebugTexture; // a debug toggle

// Reasoned: a console command that flips the toggle.
bool Script_ToggleRefractionDebug()
{
    BSShaderAccumulator_bShowRefractionDebugTexture = !BSShaderAccumulator_bShowRefractionDebugTexture;
    return true;
}
}   // namespace f4m_1405204a0

// @f4 0x1405204b0
// Script::ToggleCombatAI   tesscriptfunctions_console.cpp:5733
namespace f4m_1405204c0 {
struct ConsoleLogger;

extern bool CombatController_bProcessCombat;
extern __declspec(thread) bool Script_m_bSystemOutput;
extern ConsoleLogger* DAT_1458e0ae0;

void ConsoleLog_PrintLine(ConsoleLogger* logger, const char* format, ...);

bool Script_ToggleCombatAI()
{
    CombatController_bProcessCombat = !CombatController_bProcessCombat;
    if (Script_m_bSystemOutput)
    {
        ConsoleLog_PrintLine(DAT_1458e0ae0, "All Combat AI processing is %s",
                      CombatController_bProcessCombat ? "On" : "Off");
    }
    return true;
}
}   // namespace f4m_1405204c0

// @f4 0x140520520
// Script::ToggleGamePause   tesscriptfunctions_console.cpp:5813
namespace f4m_140520530 {
struct FUN_140520530_State
{
    uint8_t unk00[0x2a];
    bool    flag; // 0x2a
};

extern FUN_140520530_State* appMain;

// Reasoned: a console command that flips a flag of the global state.
bool Script_ToggleGamePause()
{
    FUN_140520530_State* state = appMain;
    state->flag = !state->flag;
    return true;
}
}   // namespace f4m_140520530

// @f4 0x140520540
// Script::StepOneFrame   tesscriptfunctions_console.cpp:5829
namespace f4m_140520550 {
extern uint64_t appMain;

uint8_t Script_StepOneFrame()
{
    const uint64_t value1 = appMain;
    *reinterpret_cast<uint8_t*>(value1 + 0x2b) = 1;
    const uint64_t value3 = appMain;
    *reinterpret_cast<uint8_t*>(value3 + 0x2a) = 0;
    return 1;
}
}   // namespace f4m_140520550

// @f4 0x140520560
// Script::ToggleFlyCam   tesscriptfunctions_console.cpp:5842
namespace f4m_140520570 {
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

class PlayerCamera;

extern bool DAT_1459da130;            // whether the FX camera is active
extern char* appMain;           // an object whose byte at +0x2A is cleared by mode 99
extern PlayerCamera* DAT_1458ceb28;   // the player camera
extern bool bcameraPreviouslyEnabled;            // a camera flag saved before entering the fly camera
extern void* DAT_1459da210;           // the input layer toggled with the fly camera

// The camera's virtual functions up to slot 2 (vtable offset 0x10); the earlier slots are not used here.
class PlayerCameraVirtuals2 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02(bool unk);  // 2
};

bool PlayerCamera_QCameraEquals(PlayerCamera* camera, uint32_t state);   // whether the camera is in a state
void PlayerCamera_ToggleFreeCameraMode(PlayerCamera* camera, bool unk);         // toggles the fly camera
void ControlMap_PushInputContext(void* layer, uint32_t flags);            // enables input for a layer
void ControlMap_PopInputContext(void* layer, uint32_t flags);            // disables input for a layer

// src: STRING "ToggleFlyCam" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Toggles the free-flying camera (camera state 3), refusing while the FX camera is active. Mode 99 only clears a flag;
// modes 4, 6 and 41 do nothing.
bool Cmd_ToggleFlyCam_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                              TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                              ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t mode = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &mode)) {
        return false;
    }
    if (DAT_1459da130) {
        DAT_1458e0ae0->ConsoleLog_PrintLine("Exit FX cam (tfxc) before using fly cam.");
        return false;
    }
    if (mode == 99) {
        appMain[0x2A] = 0;
        return true;
    }
    switch (mode) {
    case 4:
    case 6:
    case 41:
        return true;
    }
    if (!PlayerCamera_QCameraEquals(DAT_1458ceb28, 3)) {
        bcameraPreviouslyEnabled = reinterpret_cast<bool*>(DAT_1458ceb28)[0x30];
    }
    PlayerCamera_ToggleFreeCameraMode(DAT_1458ceb28, mode == 1 || mode == 2 || mode == 5);
    const bool flying = PlayerCamera_QCameraEquals(DAT_1458ceb28, 3);
    reinterpret_cast<PlayerCameraVirtuals2*>(DAT_1458ceb28)->Unk02(flying || bcameraPreviouslyEnabled);
    if (flying) {
        ControlMap_PushInputContext(DAT_1459da210, 10);
    } else {
        ControlMap_PopInputContext(DAT_1459da210, 10);
    }
    return true;
}
}   // namespace f4m_140520570

// @f4 0x1405206c0
// Script::ToggleFXCam   tesscriptfunctions_console.cpp:5773
namespace f4m_1405206d0 {
// Parses the command's arguments into the supplied outputs.  src: reasoned name
extern "C" bool Script_ParseParameters(void* pArgs, void* pStream, void* pCursor,
                              void* pOut0, void* pOut1, void* pOut2, void* pOut3);

// The water-shader object whose byte at +0x30 is saved and restored.
// src: reasoned name
struct WaterShader {
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10(uint8_t ucValue);
};

// The FX camera state.  src: reasoned name
extern "C" uint8_t DAT_1459da130;
// The saved water-shader value.  src: reasoned name
extern "C" uint8_t DAT_1459da131;
// The water-shader object.  src: reasoned name
extern "C" WaterShader* DAT_1458ceb28;
// The shader-define manager.  src: reasoned name
extern "C" void* DAT_1459da210;
// The water shader settings block.  src: reasoned name
extern "C" float appTimer[];
// The modifier value used when the effect is disabled.  src: reasoned name
extern "C" float DAT_142c48d60;
// The delta time applied after the change.  src: reasoned name
extern "C" float DAT_145b5b6d0;

// Switches the shader define on.  src: reasoned name
extern "C" void ControlMap_PushInputContext(void* pManager, int32_t iDefine);
// Switches the shader define off.  src: reasoned name
extern "C" void ControlMap_PopInputContext(void* pManager, int32_t iDefine);
// Applies a setting change to the shader manager.  src: reasoned name
extern "C" void PlayerCamera_ToggleFreeCameraMode(WaterShader* pShader, uint8_t ucFlag);

// Sets the water shader strength and pushes it to the renderer.
// src: reasoned name
extern "C" void BSTimer_SetGlobalTimeMultiplier(float* pSettings, float fValue, bool bApply);
// Advances the renderer by the given delta time.  src: reasoned name
extern "C" void bhkWorld_SetDeltaTime(float fDelta, int32_t iArg, int32_t iArg2);

// ModWaterShader (mws): toggles the water shader settings.
// src: console command table ("ModWaterShader", "Modifies water shader settings")
bool Script_ToggleFXCam(void* pArgs, void* pStream, void* pOut0, void* pOut1,
                   void* pOut2, void* pOut3, void* pUnused, void* pCursor)
{
    if (!Script_ParseParameters(pArgs, pStream, pCursor, pOut0, pOut1, pOut2, pOut3))
        return false;

    DAT_1459da130 = (DAT_1459da130 == 0);
    PlayerCamera_ToggleFreeCameraMode(DAT_1458ceb28, 0);

    if (DAT_1459da130 != 0)
    {
        ControlMap_PushInputContext(DAT_1459da210, 0x0a);
        DAT_1459da131 = ((uint8_t*)DAT_1458ceb28)[0x30];
        DAT_1458ceb28->Unknown10(1);
    }
    else
    {
        ControlMap_PopInputContext(DAT_1459da210, 0x0a);
        DAT_1458ceb28->Unknown10(DAT_1459da131);
    }

    BSTimer_SetGlobalTimeMultiplier(appTimer, DAT_1459da130 != 0 ? 0.0f : DAT_142c48d60, true);
    bhkWorld_SetDeltaTime(DAT_145b5b6d0, 0, 0);

    return true;
}
}   // namespace f4m_1405206d0

// @f4 0x1405207a0
// Script::ToggleMapCamera   tesscriptfunctions_console.cpp:16635
namespace f4m_1405207b0 {
// Always true (a trivial override).
bool Script_ToggleMapCamera()
{
    return true;
}
}   // namespace f4m_1405207b0

// @f4 0x1405207b0
// Script::TogglePathingInfoFunction   tesscriptfunctions_console.cpp:6608
namespace f4m_1405207c0 {
// Always true (a trivial override).
bool Script_TogglePathingInfoFunction()
{
    return true;
}
}   // namespace f4m_1405207c0

// @f4 0x1405207c0
// Script::ToggleNavmeshInfos   tesscriptfunctions_console.cpp:16668
namespace f4m_1405207d0 {
// Always true (a trivial override).
bool Script_ToggleNavmeshInfos()
{
    return true;
}
}   // namespace f4m_1405207d0

// @f4 0x1405207d0
// Script::SetFreeCameraSpeedMult   tesscriptfunctions_console.cpp:15035
namespace f4m_1405207e0 {
struct ScriptParameter;
struct ObjectReference;
struct Script;
struct ScriptLocals;

struct FloatSetting
{
    const void* dispatch;
    float value;
    const char* name;
};

extern FloatSetting fFreeCameraTranslationSpeed_G;
extern FloatSetting fFreeCameraRotationSpeed_G;

bool Script_ParseParameters(const ScriptParameter* parameters, const uint8_t* bytecode, uint32_t* offset,
                   ObjectReference* subject, ObjectReference* container, Script* script,
                   ScriptLocals* locals, ...);
void SettingHandlerMap_SettingUpdated(FloatSetting* setting);

bool Script_SetFreeCameraSpeedMult(const ScriptParameter* parameters, const uint8_t* bytecode,
                   ObjectReference* subject, ObjectReference* container, Script* script,
                   ScriptLocals* locals, double* result, uint32_t* offset)
{
    float secondValue = fFreeCameraRotationSpeed_G.value;
    float firstValue;
    bool extracted = Script_ParseParameters(parameters, bytecode, offset, subject, container, script, locals,
                                  &firstValue, &secondValue);
    if (!extracted)
        return extracted;

    fFreeCameraTranslationSpeed_G.value = firstValue;
    SettingHandlerMap_SettingUpdated(&fFreeCameraTranslationSpeed_G);
    fFreeCameraRotationSpeed_G.value = secondValue;
    SettingHandlerMap_SettingUpdated(&fFreeCameraRotationSpeed_G);
    return true;
}
}   // namespace f4m_1405207e0

// @f4 0x140520870
// Script::ToggleTestLight   tesscriptfunctions_console.cpp:5419
namespace f4m_140520880 {
// src: PC_PDB_2019 0x140520880
// Script::ToggleTestLight -- shared console command that toggles a test light.

struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;
class NiCamera;

class ShadowSceneNode {
public:
    void EnableTestLight(unsigned int, NiCamera*, float, float);
};

extern "C" {
    extern char Main_spWorldRoot[];
    extern char BSShaderManager_St[];
}

namespace Script_ParseParameters {
    struct Params { int a; };
}

class Script {
public:
    static bool ParseParameters(SCRIPT_PARAMETER const*, char const*, unsigned int&,
        TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, ...);
    static bool ToggleTestLight(SCRIPT_PARAMETER const*, char const*,
        TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, float&, unsigned int&);
};

bool Script::ToggleTestLight(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams,
    TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
    ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    unsigned int uiindex = 0;
    float fradius = -1.0f;
    float fmagnitude = -1.0f;

    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
        apContainer, apScript, apScriptLocals, &uiindex, &fradius, &fmagnitude))
        return false;

    ShadowSceneNode* node = *(ShadowSceneNode**)BSShaderManager_St;
    void* scene = *(void**)Main_spWorldRoot;
    NiCamera* camera = *(NiCamera**)((char*)scene + 0x140);
    node->EnableTestLight(uiindex, camera, fradius, fmagnitude);
    return true;
}
}   // namespace f4m_140520880

// @f4 0x140520920
// Script::ToggleMultibound   tesscriptfunctions_console.cpp:5442
namespace f4m_140520930 {
// Always true (a trivial override).
bool Script_ToggleMultibound()
{
    return true;
}
}   // namespace f4m_140520930

// @f4 0x140520ca0
// Script::SetGlobalRadialBlur   tesscriptfunctions_console.cpp:5572
namespace f4m_140520cb0 {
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
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes command results to the console

// A running image-space modifier instance; only its flags are touched here.
struct NiPoint2 {
    float x;
    float y;

    NiPoint2(float initialX, float initialY) : x(initialX), y(initialY) {}
};

struct ImageSpaceModifierInstance {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t flags;  // 24
};

void ImageSpaceModifierInstance_Stop(ImageSpaceModifierInstance* instance);  // stops a modifier instance

// Starts a radial blur modifier instance.
ImageSpaceModifierInstance* ImageSpaceModifierInstanceRB_Trigger(float strength, float rampUp, float start, float rampDown, float downStart,
                                          const NiPoint2& center, float unk);

extern ImageSpaceModifierInstance* pmod;  // the radial blur started from the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetGlobalRadialBlur" (short name "sgrb", help "Set parameters for the global radial blur"), opcode
// 0x1d4; this is the command's execute function, named the way the modding community names command handlers
// (Cmd_<command>_Execute).
// Replaces the console's global radial blur with one built from the five arguments, centred on the screen (0.5, 0.5).
bool Cmd_SetGlobalRadialBlur_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                     TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                     ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    if (pmod) {
        ImageSpaceModifierInstance_Stop(pmod);
        pmod = NULL;
    }
    float strength;
    float rampUp;
    float start;
    float rampDown;
    float downStart;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &strength,
                       &rampUp, &start, &rampDown, &downStart)) {
        if (Script_m_bSystemOutput) {
            DAT_1458e0ae0->ConsoleLog_PrintLine("SetGlobalRadialBlur strength rampup start rampdown downstart");
        }
        return false;
    }
    pmod = ImageSpaceModifierInstanceRB_Trigger(strength, rampUp, start, rampDown, downStart, NiPoint2(0.5f, 0.5f), 0.0f);
    if (pmod) {
        pmod->flags |= 1;
    }
    return true;
}
}   // namespace f4m_140520cb0

// @f4 0x140520e00
// Script::ToggleBoundVisGeometry   tesscriptfunctions_console.cpp:5523
namespace f4m_140520e10 {
// Always true (a trivial override).
bool Script_ToggleBoundVisGeometry()
{
    return true;
}
}   // namespace f4m_140520e10

// @f4 0x140520e10
// Script::ToggleEOFImageSpace   tesscriptfunctions_console.cpp:5556
namespace f4m_140520e20 {
extern bool ImageSpaceManager_bEOFEnabled; // a debug toggle

// Reasoned: a console command that flips the toggle.
bool Script_ToggleEOFImageSpace()
{
    ImageSpaceManager_bEOFEnabled = !ImageSpaceManager_bEOFEnabled;
    return true;
}
}   // namespace f4m_140520e20

// @f4 0x1405211d0
// Script::ExportPerfTrackingData   tesscriptfunctions_console.cpp:2713
namespace f4m_1405211e0 {
// Always true (a trivial override).
bool Script_ExportPerfTrackingData()
{
    return true;
}
}   // namespace f4m_1405211e0

// @f4 0x140521400
// Script::GetActorValueInfoFunction   tesscriptfunctions_console.cpp:7055
namespace f4m_140521410 {
// GetValueInfo console command: prints how an actor value of the selected reference is made up (current and base
// value, base value components, modifiers and, for the player, the level-up value).

class TESForm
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
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual const char* GetFullName(); // 1D0

    void* sourceFiles;        // 08
    uint32_t flags;           // 10
    uint32_t formID;          // 14
    uint16_t inGameFormFlags; // 18
    uint8_t formType;         // 1A
};

class ActorValueInfo : public TESForm
{
};

// The interface through which a form's actor values are read.
class ActorValueOwner
{
public:
    enum Modifier
    {
        kModifier_Permanent = 0,
        kModifier_Temporary = 1,
        kModifier_Damage = 2,
    };

    virtual void Unk_00();
    virtual float GetActorValue(ActorValueInfo* info);          // 08
    virtual float GetPermanentActorValue(ActorValueInfo* info); // 10
    virtual float GetBaseActorValue(ActorValueInfo* info);      // 18
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual float GetModifier(int modifier, ActorValueInfo* info); // 38
};

class BSHandleRefObject
{
public:
    virtual void Unk_00();

    volatile long refCount; // 08
};

class BSTEventSinkActiveGraph { public: virtual void Unk_00(); };
class BSTEventSinkAnimationGraph { public: virtual void Unk_00(); };
class BSTEventSinkInventoryList { public: virtual void Unk_00(); };
class IAnimationGraphManagerHolder { public: virtual void Unk_00(); };
class IKeywordFormBase { public: virtual void Unk_00(); };

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,            // 20
                      public BSTEventSinkActiveGraph,      // 30
                      public BSTEventSinkAnimationGraph,   // 38
                      public BSTEventSinkInventoryList,    // 40
                      public IAnimationGraphManagerHolder, // 48
                      public IKeywordFormBase,             // 50
                      public ActorValueOwner               // 58
{
};

class Actor : public TESObjectREFR
{
};

// The fields of an actor base form ahead of its actor values.
class TESActorBaseFields
{
public:
    virtual void Unk_00();

    void* unk28[0x21]; // 028
};

// An actor's base form (its actor values start at +0x130).
class BaseValueSource : public TESForm,
                        public TESActorBaseFields, // 020
                        public ActorValueOwner     // 130
{
};

class ConsoleLog;

enum
{
    kFormType_ACHR = 0x41,
};

extern ConsoleLog* DAT_1458e0ae0;
extern __declspec(thread) bool Script_m_bSystemOutput;
extern Actor* TESObjectREFR_pPlayerRefr;            // the player
extern TESObjectREFR* pPlayer_f;    // holds the level-up values
extern const char DAT_142c4bb83[];      // ""
extern const char DAT_142c9dfd0[];      // "...Modifiers: Temp: %.2f Perm: %.2f Damage: %.2f"

bool Script_ParseParameters(void* paramInfo, void* scriptData, uint32_t* opcodeOffset, TESObjectREFR* thisObj,
                   void* containingObj, void* scriptObj, void* locals, ...);
const char* TESObjectREFR_GetBaseFullName(Actor* actor);
BaseValueSource* Actor_GetActorBase(Actor* actor);
bool ActorValueInfo_GetDerivedActorValue(ActorValueInfo* info, ActorValueOwner* owner, float* value);
bool Actor_IsAutoCalc(Actor* actor);
void ConsoleLog_PrintLine(ConsoleLog* log, const char* format, ...);

bool Script_GetActorValueInfoFunction(void* paramInfo, void* scriptData, TESObjectREFR* thisObj, void* containingObj, void* scriptObj,
                   void* locals, double* result, uint32_t* opcodeOffset)
{
    ActorValueInfo* info = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &info))
        return false;

    Actor* actor = 0;
    if (thisObj && thisObj->formType == kFormType_ACHR)
        actor = static_cast<Actor*>(thisObj);

    if (Script_m_bSystemOutput && thisObj && info) {
        if (actor) {
            float computedBase = actor->GetBaseActorValue(info);
            ConsoleLog* log = DAT_1458e0ae0;
            ConsoleLog_PrintLine(log, "GetValueInfo: %s on %s", info->GetFullName(), TESObjectREFR_GetBaseFullName(actor));
            log = DAT_1458e0ae0;
            ConsoleLog_PrintLine(log, "...Current Value: %.2f Computed Base: %.2f ", actor->GetActorValue(info),
                          computedBase);

            float referenceBase = Actor_GetActorBase(actor)->GetActorValue(info);
            float derived = 0.0f;
            bool hasDerived = ActorValueInfo_GetDerivedActorValue(info, actor, &derived);
            ConsoleLog_PrintLine(DAT_1458e0ae0, "...Base Value components:");
            log = DAT_1458e0ae0;
            ConsoleLog_PrintLine(log, "......Reference Base Value: %.2f %s", referenceBase,
                          Actor_IsAutoCalc(actor) ? "(auto-calculated)" : DAT_142c4bb83);
            if (hasDerived)
                ConsoleLog_PrintLine(DAT_1458e0ae0, "......Derived Value: %.2f %s", derived,
                              actor == TESObjectREFR_pPlayerRefr || Actor_IsAutoCalc(actor) ? DAT_142c4bb83 : "(Ignored)");

            log = DAT_1458e0ae0;
            ConsoleLog_PrintLine(log, DAT_142c9dfd0, actor->GetModifier(ActorValueOwner::kModifier_Temporary, info),
                          actor->GetModifier(ActorValueOwner::kModifier_Permanent, info),
                          actor->GetModifier(ActorValueOwner::kModifier_Damage, info));
            if (actor == TESObjectREFR_pPlayerRefr) {
                log = DAT_1458e0ae0;
                ConsoleLog_PrintLine(log, "...Level-up Value: %.2f", pPlayer_f->GetPermanentActorValue(info));
            }
        } else {
            ActorValueOwner* owner = thisObj;
            float computedBase = owner->GetBaseActorValue(info);
            uint32_t formID = thisObj->formID;
            ConsoleLog* log = DAT_1458e0ae0;
            ConsoleLog_PrintLine(log, "GetValueInfo: %s on %s (%08x)", info->GetFullName(), thisObj->GetFullName(),
                          formID);
            log = DAT_1458e0ae0;
            ConsoleLog_PrintLine(log, "...Current Value: %.2f Computed Base: %.2f ", owner->GetActorValue(info),
                          computedBase);
            log = DAT_1458e0ae0;
            ConsoleLog_PrintLine(log, DAT_142c9dfd0, owner->GetModifier(ActorValueOwner::kModifier_Temporary, info),
                          owner->GetModifier(ActorValueOwner::kModifier_Permanent, info),
                          owner->GetModifier(ActorValueOwner::kModifier_Damage, info));
        }
    }
    return true;
}
}   // namespace f4m_140521410

// @f4 0x140521dc0
// Script::ShowQuestsFunction   tesscriptfunctions_console.cpp:2161
namespace f4m_140521dd0 {
// A BSTArray of pointers, walked from the first item to the last.  src: modding community (CommonLibF4); layout src:
// shared header
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(data); }
    T** end() { return empty() ? 0 : static_cast<T**>(data) + size; }
};

// A form.  src: RTTI
class TESForm;
// A reference.  src: RTTI
class TESObjectREFR;
// A console command parameter.  src: modding community (Buffout 4 PDB)
struct SCRIPT_PARAMETER;
// The local variables of a running script.  src: modding community (Buffout 4 PDB)
class ScriptLocals;

// Prints one quest (a function of an unnamed namespace); 0 stops the walk.  src: modding community (Buffout 4 PDB)
int32_t ShowQuestsFunctor_f(TESForm* quest);

// Holds every form the game loaded.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct TESDataHandler {
    uint8_t pad000[0x7e8];  // src: reasoned (the quests start at +0x7e8)
    PointerArray<TESForm> quests;
};

// The data handler.  src: reasoned
extern TESDataHandler* DAT_1458cf080;

// A console script.  src: RTTI
class Script {
public:
    // Script::ShowQuestsFunction  // src: modding community (Buffout 4 PDB)
    static bool ShowQuestsFunction(SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* thisObject,
                                   TESObjectREFR* containingObject, Script* script, ScriptLocals* locals, float& result,
                                   uint32_t& offset);
};

// The console command that lists the quests.
bool Script::ShowQuestsFunction(SCRIPT_PARAMETER*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*,
                                float&, uint32_t&)
{
    for (TESForm* quest : DAT_1458cf080->quests) {
        if (quest && !ShowQuestsFunctor_f(quest)) {
            break;
        }
    }
    return true;
}
}   // namespace f4m_140521dd0

// @f4 0x1405222d0
// Script::ShowQuestAliasesFunction   tesscriptfunctions_console.cpp:2175
namespace f4m_1405222e0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class TESQuest {
public:
    void TESQuest_OutputAliases();  // shows its aliases on the console
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "ShowQuestAliases" (help "Show quest aliases. [ShowQuestAliases QuestID]"), opcode 0x105; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Reads its quest argument and, when one is given, shows its aliases on the console.
bool Cmd_ShowQuestAliases_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESQuest* quest = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &quest)) {
        return false;
    }
    if (quest) {
        quest->TESQuest_OutputAliases();
    }
    return true;
}
}   // namespace f4m_1405222e0

// @f4 0x140522340
// Script::SetQuestAliasesFunction   tesscriptfunctions_console.cpp:2199
namespace f4m_140522350 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;
class BGSStoryEvent;
class PeriodicUpdateTimer;

class ConsoleLog
{
public:
    void PrintLine(const char* format, ...);

};

extern ConsoleLog* DAT_1458e0ae0;
extern const char DAT_142c9c630[];     // "succeeded"
extern const char DAT_142c9c63c[];     // "failed"
extern const char DAT_142c9c648[];     // "SetQuestAliases '%s' %s"

class TESQuest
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
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual void Unk0e();
    virtual void Unk0f();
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
    virtual void Unk1a();
    virtual void Unk1b();
    virtual void Unk1c();
    virtual void Unk1d();
    virtual void Unk1e();
    virtual void Unk1f();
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
    virtual void Unk2a();
    virtual void Unk2b();
    virtual void Unk2c();
    virtual void Unk2d();
    virtual void Unk2e();
    virtual void Unk2f();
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
    virtual const char* GetEditorID();

    bool FillAliases(const BGSStoryEvent* event, PeriodicUpdateTimer* timer, bool* out);
};

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* params, const char* compiled, unsigned int& offset,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* locals, ...);

    // src: PC_PDB_2019 0x140522350
    static bool SetQuestAliasesFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                        TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                        ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

bool Script::SetQuestAliasesFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                     TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                     ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    TESQuest* pquest = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
                         apScriptLocals, &pquest))
        return false;
    if (pquest)
    {
        bool ok = pquest->FillAliases(0, 0, 0);
        ConsoleLog* console = DAT_1458e0ae0;
        console->PrintLine(DAT_142c9c648, pquest->GetEditorID(), ok ? DAT_142c9c630 : DAT_142c9c63c);
    }
    return true;
}
}   // namespace f4m_140522350

// @f4 0x140522410
// Script::ClearQuestAliasesFunction   tesscriptfunctions_console.cpp:2226
namespace f4m_140522420 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class TESQuest {
public:
    void TESQuest_ClearAliases();  // clears its aliases
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "ClearQuestAliases" (help "Clears quest aliases. [ClearQuestAliases QuestID]"), opcode 0x109; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Reads its quest argument and, when one is given, clears its aliases.
bool Cmd_ClearQuestAliases_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESQuest* quest = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &quest)) {
        return false;
    }
    if (quest) {
        quest->TESQuest_ClearAliases();
    }
    return true;
}
}   // namespace f4m_140522420

// @f4 0x140522480
// Script::PlayExplosionFunction   tesscriptfunctions_console.cpp:12207
namespace f4m_140522490 {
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

// The reference class's virtual functions up to slot 41 (vtable offset 0x148); the earlier slots are not used here.
class TESObjectREFRVirtuals41 {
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
    virtual void Update3D(bool unk);  // 41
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

// An animation sequence's virtual functions up to slot 40 (vtable offset 0x140); the earlier slots are not used here.
class NiControllerSequenceVirtuals40 {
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
    virtual void Deactivate(float easeOut, bool transition);  // 40
};

extern void* FixedStrings_strSpecialIdle_AreaEffect;            // the "explosion" sequence name string
extern const char* animGroupInfo[];    // the animation group names, indexed by group

NiControllerManagerSequences* NiControllerManager_GetNiControllerManager(void* node);                            // the node's controller manager
NiControllerSequenceState* NiControllerManager_GetSequenceByName(NiControllerManagerSequences* manager, void* name);  // a sequence by name
const char* BSFixedString_QString(void* string);                                           // a string's text
// Activates a sequence.
void NiControllerSequence_Activate(NiControllerSequenceState* sequence, uint32_t unk1, bool unk2, float weight, float easeIn,
                   void* unk3, bool unk4);

// src: STRING "PlayExplosion" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Plays the explosion sequence of the calling reference's 3D: every other sequence whose name is not the first
// animation group's is deactivated, the explosion sequence is activated from the start, and the reference's 3D is
// updated.
bool Cmd_PlayExplosion_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    if (refObject) {
        NiAVObject* root = reinterpret_cast<TESObjectREFRVirtuals140*>(refObject)->Get3D();
        if (root) {
            void* node = reinterpret_cast<NiObjectVirtuals4*>(root)->AsNode();
            if (node && *reinterpret_cast<void**>(static_cast<char*>(node) + 0x18)) {
                NiControllerManagerSequences* manager = NiControllerManager_GetNiControllerManager(node);
                if (manager) {
                    NiControllerSequenceState* explosion = NiControllerManager_GetSequenceByName(manager, &FixedStrings_strSpecialIdle_AreaEffect);
                    if (explosion) {
                        for (uint32_t i = 0; i < manager->count; ++i) {
                            NiControllerSequenceState* sequence = manager->sequences[i];
                            if (_stricmp(BSFixedString_QString(reinterpret_cast<char*>(sequence) + 0x10), animGroupInfo[0])) {
                                reinterpret_cast<NiControllerSequenceVirtuals40*>(sequence)->Deactivate(0.0f, false);
                            }
                        }
                        NiControllerSequence_Activate(explosion, 0, false, 1.0f, 0.0f, NULL, false);
                        *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(explosion) + 0x6C) = 0xFF7FFFFF;  // -FLT_MAX
                        *reinterpret_cast<uint16_t*>(reinterpret_cast<char*>(manager) + 0x10) |= 8;
                    }
                }
            }
        }
        reinterpret_cast<TESObjectREFRVirtuals41*>(refObject)->Update3D(true);
    }
    return true;
}
}   // namespace f4m_140522490

// @f4 0x1405225f0
// Script::ShowAnimFunction   tesscriptfunctions_console.cpp:7126
namespace f4m_140522600 {
// Always true (a trivial override).
bool Script_ShowAnimFunction()
{
    return true;
}
}   // namespace f4m_140522600

// @f4 0x140522600
// Script::Show1stPersonFunction   tesscriptfunctions_console.cpp:7175
namespace f4m_140522610 {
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
class PlayerCamera;

extern PlayerCharacter* pPlayer_f;  // the player
extern PlayerCamera* DAT_1458ceb28;   // the player camera

// A scene object's virtual functions up to slot 45 (vtable offset 0x168); its flags word is at +0x108 (bit 0: culled).
class NiAVObjectVirtuals45 {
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
    virtual void SetAppCulled(bool culled);  // 45
};

// The player's virtual functions up to slot 142 (vtable offset 0x470); the earlier slots are not used here.
class PlayerCharacterVirtuals142 {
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
    virtual NiAVObjectVirtuals45* Get3D(bool firstPerson);  // 139
    virtual void Unk140();
    virtual void Unk141();
    virtual bool IsInFirstPerson();                          // 142
};

void PlayerCamera_Force1stPerson(PlayerCamera* camera);  // returns the camera to normal first person
void PlayerCamera_Force3rdPerson(PlayerCamera* camera);  // shows the first person model in the third person camera

// Whether a scene object is culled (bit 0 of its flags at +0x108).
inline bool IsCulled(const NiAVObjectVirtuals45* object)
{
    return (*reinterpret_cast<const uint8_t*>(reinterpret_cast<const char*>(object) + 0x108) & 1) != 0;
}

// The player as its virtuals class.
inline PlayerCharacterVirtuals142* Player()
{
    return reinterpret_cast<PlayerCharacterVirtuals142*>(pPlayer_f);
}

// src: STRING "Show1stPerson" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Cycles how the player is shown: in the third person camera it shows the first person model; in first person it
// goes from normal first person to showing both models to normal third person.
bool Cmd_Show1stPerson_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    if (Player()->IsInFirstPerson()) {
        if (IsCulled(Player()->Get3D(false))) {
            PlayerCamera_Force1stPerson(DAT_1458ceb28);
            if (Script_m_bSystemOutput) {
                DAT_1458e0ae0->ConsoleLog_PrintLine("Normal 1st person mode.");
            }
            return true;
        }
        if (!IsCulled(Player()->Get3D(true))) {
            Player()->Get3D(true)->SetAppCulled(true);
            if (Script_m_bSystemOutput) {
                DAT_1458e0ae0->ConsoleLog_PrintLine("Normal 3rd person mode.");
            }
        } else {
            Player()->Get3D(true)->SetAppCulled(false);
            if (Script_m_bSystemOutput) {
                DAT_1458e0ae0->ConsoleLog_PrintLine("Showing 1st and 3rd person models.");
            }
        }
        return true;
    }
    PlayerCamera_Force3rdPerson(DAT_1458ceb28);
    if (Script_m_bSystemOutput) {
        DAT_1458e0ae0->ConsoleLog_PrintLine("Showing 1st person model in 3rd person camera.");
    }
    return true;
}
}   // namespace f4m_140522610

// @f4 0x140522ac0
// Script::SaveGame_Script   tesscriptfunctions_console.cpp:8297
namespace f4m_140522ad0 {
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

// The platform save-data service; it knows whether a profile and storage device are selected.
class SaveDataService {
public:
    bool UISaveLoadManager_PerformSaveValidityChecks(void* unk1, void* unk2);  // whether saving is possible right now
};

// src: public modding-community class name. Writes and reads save games.
class BGSSaveLoadManager {
public:
    void BGSSaveLoadManager_BufferSceneScreenShot();                                                                // prepares a save
    void BGSSaveLoadManager_SaveGame(const char* fileName, int32_t unk, uint32_t flags, bool unk2);  // queues the save
};

extern SaveDataService* DAT_1459da208;       // the save-data service
extern BGSSaveLoadManager* pSaveLoadManager;    // the save/load manager

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SaveGame" (short name "save", help "SaveGame <filename>"), opcode 0x174; this is the command's execute
// function, named the way the modding community names command handlers (Cmd_<command>_Execute).
// Saves the game under the given name; the four optional integers become bits 0-3 of the save flags.
bool Cmd_SaveGame_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                          TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                          uint32_t& offset)
{
    char fileName[512];
    uint32_t bit0 = 0;
    uint32_t bit1 = 0;
    uint32_t bit2 = 0;
    uint32_t bit3 = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, fileName, &bit0,
                       &bit1, &bit2, &bit3)) {
        return false;
    }
    if (DAT_1459da208->UISaveLoadManager_PerformSaveValidityChecks(NULL, NULL)) {
        pSaveLoadManager->BGSSaveLoadManager_BufferSceneScreenShot();
        pSaveLoadManager->BGSSaveLoadManager_SaveGame(fileName, -1, ((bit3 * 2 | bit2) * 2 | bit1) * 2 | bit0, true);
        return true;
    }
    DAT_1458e0ae0->ConsoleLog_PrintLine("Save profile / device not selected.  Sign in / select device and try again.");
    return true;
}
}   // namespace f4m_140522ad0

// @f4 0x140522bd0
// Script::LoadGame_Script   tesscriptfunctions_console.cpp:8332
namespace f4m_140522be0 {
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

// The platform save-data service; it knows whether a profile and storage device are selected.
class SaveDataService {
public:
    bool UISaveLoadManager_PerformSaveValidityChecks(void* unk1, void* unk2);  // whether saving is possible right now
};

// src: public modding-community class name. Writes and reads save games.
class BGSSaveLoadManager {
public:
    void BGSSaveLoadManager_BufferSceneScreenShot();                                                                // prepares a save
    void BGSSaveLoadManager_SaveGame(const char* fileName, int32_t unk, uint32_t flags, bool unk2);  // queues the save
    void BGSSaveLoadManager_LoadGame(const char* fileName, int32_t unk, uint32_t flags, bool unk2,
                       bool unk3);  // queues the load
};

extern SaveDataService* DAT_1459da208;       // the save-data service
extern BGSSaveLoadManager* pSaveLoadManager;    // the save/load manager
extern bool Main_bGameSystemsShouldUpdate;                   // set while a console-requested load is pending

void Main_DoBeforeNewOrLoad();  // prepares the game for loading

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "LoadGame" (short name "load", help "LoadGame <filename>"), opcode 0x175; this is the command's execute
// function, named the way the modding community names command handlers (Cmd_<command>_Execute).
// Loads the named save; the four optional integers become bits 0-3 of the load flags.
bool Cmd_LoadGame_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                          TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                          uint32_t& offset)
{
    char fileName[512];
    uint32_t bit0 = 0;
    uint32_t bit1 = 0;
    uint32_t bit2 = 0;
    uint32_t bit3 = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, fileName, &bit0,
                       &bit1, &bit2, &bit3)) {
        return false;
    }
    if (DAT_1459da208->UISaveLoadManager_PerformSaveValidityChecks(NULL, NULL)) {
        Main_DoBeforeNewOrLoad();
        Main_bGameSystemsShouldUpdate = true;
        pSaveLoadManager->BGSSaveLoadManager_LoadGame(fileName, -1, ((bit3 * 2 | bit2) * 2 | bit1) * 2 | bit0, true, false);
        return true;
    }
    DAT_1458e0ae0->ConsoleLog_PrintLine("Save profile / device not selected.  Sign in / select device and try again.");
    return true;
}
}   // namespace f4m_140522be0

// @f4 0x140522d30
// Script::SetDisplayPlayerID   tesscriptfunctions_console.cpp:24949
namespace f4m_140522d40 {
class BGSSaveLoadManager;
class BSFixedString;
class ConsoleLog;
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;
bool Script_SetDisplayPlayerID(uint8_t *a1,char *a2,uint8_t *a3, uint8_t *a4,uint8_t *a5,uint8_t *a6,float *a7, uint32_t *a8);
class BGSSaveLoadManager {
public:
    void GetDisplayPlayerName(unsigned __int64, BSFixedString &) const;
    void ChangeDisplayPlayerID(unsigned __int64);
};
class BSFixedString {
public:
    char const * QString() const;
};
class ConsoleLog {
public:
    void PrintLine(char const *, ...);
};
class Script {
public:
    static bool ParseParameters(SCRIPT_PARAMETER const *, char const *, unsigned int &, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, ...);
};

extern uint8_t * DAT_1458e0ae0;
extern uint8_t * pSaveLoadManager;

uint8_t BSFixedString_ctor(uint8_t *);
void BSFixedString_dtor(uint8_t *);

bool Script_SetDisplayPlayerID(uint8_t *a1,char *a2,uint8_t *a3, uint8_t *a4,uint8_t *a5,uint8_t *a6,float *a7, uint32_t *a8)
{
    bool v1;
    uint32_t v2;
    char *v3;
    uint64_t home_8;
    char *s218 [2];
    char s208 [512];

    s208[0] = '\0';
    if (a1 != (uint8_t *)0x0) {
        v1 = Script::ParseParameters((SCRIPT_PARAMETER const *)(a1), (char const *)(a2), *(unsigned int *)(a8), (TESObjectREFR *)(a3), (TESObjectREFR *)(a4), (Script *)(a5), (ScriptLocals *)(a6), s208);
        if (!v1) {
            return false;
        }
    }
    s218[0] = (char *)0x0;
    v2 = (uint32_t)(_strtoui64(s208,s218,0x10));
    ((BGSSaveLoadManager *)(pSaveLoadManager))->ChangeDisplayPlayerID(v2 & 0xffffffff);
    if ((int)v2 != 0) {
        BSFixedString_ctor((uint8_t *)(&home_8));
        ((BGSSaveLoadManager *)(pSaveLoadManager))->GetDisplayPlayerName(v2 & 0xffffffff, *(BSFixedString *)((uint8_t *)(&home_8)));
        v3 = ((char *)(((BSFixedString *)((uint8_t *)(&home_8)))->QString()));
        ((ConsoleLog *)(DAT_1458e0ae0))->PrintLine((char const *)("SaveGame list filtered for player ID %08X ('%s')"), v2 & 0xffffffff, v3);
        BSFixedString_dtor((uint8_t *)(&home_8));
    }
    else {
        ((ConsoleLog *)(DAT_1458e0ae0))->PrintLine((char const *)("SaveGame list displaying ALL."));
    }
    return true;
}
}   // namespace f4m_140522d40

// @f4 0x140522e60
// Script::ExportBetaComment   tesscriptfunctions_console.cpp:8368
namespace f4m_140522e70 {
// Always true (a trivial override).
bool Script_ExportBetaComment()
{
    return true;
}
}   // namespace f4m_140522e70

// @f4 0x140522e70
// Script::ExportGameComment   tesscriptfunctions_console.cpp:8408
namespace f4m_140522e80 {
// Always true (a trivial override).
bool Script_ExportGameComment()
{
    return true;
}
}   // namespace f4m_140522e80

// @f4 0x140523020
// Script::ToggleTrees   tesscriptfunctions_console.cpp:8534
namespace f4m_140523030 {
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

// src: reasoned name. Holds whether trees are drawn; the setter stores the flag at +1.
class TreeManager {
public:
    void BSTreeManager_SetTreesEnabled(bool visible);  // sets treesVisible

    bool enabled;  // 00
    bool treesVisible;  // 01
};

extern TreeManager* DAT_1458d0890;  // the tree manager

// src: STRING "ToggleTrees" (short name "TT", help "Turn trees on/off"), opcode 0x15b; this is the command's execute function,
// named the way the modding community names command handlers (Cmd_<command>_Execute).
// Shows or culls every tree and reports the new state on the console.
bool Cmd_ToggleTrees_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                             TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                             uint32_t& offset)
{
    DAT_1458d0890->BSTreeManager_SetTreesEnabled(!DAT_1458d0890->treesVisible);
    DAT_1458e0ae0->ConsoleLog_PrintLine("All trees are now %s.", DAT_1458d0890->treesVisible ? "NOT CULLED" : "CULLED");
    return true;
}
}   // namespace f4m_140523030

// @f4 0x140523200
// Script::ReloadShaders   tesscriptfunctions_console.cpp:8620
namespace f4m_140523210 {
struct ScriptParameters;
struct ObjectReference;
struct Script;
struct ScriptLocals;
struct Shader {
    virtual void Method0();
    virtual void Method1();
    virtual void Method2();
    virtual void Method3();
    virtual void Method4();
    virtual void Method5();
    virtual void Method6();
    virtual void Method7();
    virtual void Method8();
    virtual void Method9();
    virtual void Method10();
    virtual void Reload(bool reportErrors);
    char shaderState[0x110];
};
struct ImageEffect { const void* dispatch; };
struct ImageShader : Shader, ImageEffect {};
struct ImageManager {
    char state[0x18];
    ImageEffect** effects;
};
struct Console;
extern ImageManager* ImageSpaceManager_pInstance;
extern Console* DAT_1458e0ae0;
typedef void (*ErrorReporter)(const char*);
extern ErrorReporter BSShaderManager_pShaderErrorCallback;
void ConsoleShaderError_f(const char*);
Shader* BSShaderManager_GetShader(unsigned type);
void BSShaderManager_ReloadShaders(bool reportErrors);
void ImageSpaceManager_ReloadShaders(ImageManager*);
void BSSystemFileStreamer_UncacheAll(bool enable);
void ConsoleLog_PrintLine(Console*, const char* format, ...);
bool Script_ParseParameters(const ScriptParameters*, const uint8_t*, unsigned* cursor, ObjectReference* subject,
                   ObjectReference* source, Script* script, ScriptLocals* locals, char* name);
void BSDFDecals_Compute_ReloadShaders();
void BSDismemberCompute_ReloadShaders();
void BSSkinnedDecalCompute_ReloadShaders();
void BSShadowDirectionalLight_Compute_ReloadShaders();
void BSDFTiledLighting_ReloadShaders();
void BSMeshCombinerComputeShader_ReloadShaders();

bool Script_ReloadShaders(const ScriptParameters* parameters, const uint8_t* bytecode, ObjectReference* subject,
    ObjectReference* source, Script* script, ScriptLocals* locals, double* result, unsigned* cursor)
{
    char name[512] = {0};
    if (!Script_ParseParameters(parameters, bytecode, cursor, subject, source, script, locals, name))
        return true;
    BSSystemFileStreamer_UncacheAll(true);
    if (name[0]) {
        Shader* shader;
        if (_strnicmp("lighting", name, 4) == 0) {
            shader = BSShaderManager_GetShader(8);
        }
        else if (_strnicmp("effect", name, 4) == 0) {
            shader = BSShaderManager_GetShader(0);
        }
        else if (_strnicmp("utility", name, 4) == 0) {
            shader = BSShaderManager_GetShader(1);
        }
        else if (_strnicmp("water", name, 4) == 0) {
            shader = BSShaderManager_GetShader(10);
        }
        else if (_strnicmp("bloodsplatter", name, 4) == 0) {
            shader = BSShaderManager_GetShader(9);
        }
        else if (_strnicmp("distanttree", name, 4) == 0) {
            shader = BSShaderManager_GetShader(2);
        }
        else if (_strnicmp("particle", name, 4) == 0) {
            shader = BSShaderManager_GetShader(3);
        }
        else if (_strnicmp("sky", name, 3) == 0) {
            shader = BSShaderManager_GetShader(7);
        }
        else if (_strnicmp("lmap", name, 4) == 0) {
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[152])->Reload(false);
            return true;
        }
        else if (_strnicmp("imagespace", name, 4) == 0) {
            ImageSpaceManager_ReloadShaders(ImageSpaceManager_pInstance);
            return true;
        }
        else if (_strnicmp("sao", name, 4) == 0) {
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[176])->Reload(false);
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[177])->Reload(false);
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[178])->Reload(false);
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[179])->Reload(false);
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[180])->Reload(false);
            return true;
        }
        else if (_strnicmp("saocs", name, 4) == 0) {
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[184])->Reload(false);
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[182])->Reload(false);
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[183])->Reload(false);
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[186])->Reload(false);
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[187])->Reload(false);
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[188])->Reload(false);
            return true;
        }
        else if (_strnicmp("mb", name, 4) == 0) {
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[189])->Reload(false);
            return true;
        }
        else if (_strnicmp("taa", name, 4) == 0) {
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[190])->Reload(false);
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[191])->Reload(false);
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[192])->Reload(false);
            return true;
        }
        else if (_strnicmp("ssr", name, 4) == 0) {
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[195])->Reload(false);
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[196])->Reload(false);
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[184])->Reload(false);
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[185])->Reload(false);
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[197])->Reload(false);
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[198])->Reload(false);
            return true;
        }
        else if (_strnicmp("udr", name, 4) == 0) {
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[204])->Reload(false);
            return true;
        }
        else if (_strnicmp("hdr", name, 4) == 0) {
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[99])->Reload(false);
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[100])->Reload(false);
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[102])->Reload(false);
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[106])->Reload(false);
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[105])->Reload(false);
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[104])->Reload(false);
            return true;
        }
        else if (_strnicmp("dfp", name, 3) == 0) {
            shader = BSShaderManager_GetShader(4);
        }
        else if (_strnicmp("dfl", name, 3) == 0) {
            shader = BSShaderManager_GetShader(5);
        }
        else if (_strnicmp("dfc", name, 3) == 0) {
            shader = BSShaderManager_GetShader(6);
        }
        else if (_strnicmp("dfdecal", name, 7) == 0) {
            BSDFDecals_Compute_ReloadShaders();
            return true;
        }
        else if (_strnicmp("dismem", name, 6) == 0) {
            BSDismemberCompute_ReloadShaders();
            return true;
        }
        else if (_strnicmp("decalcs", name, 6) == 0) {
            BSSkinnedDecalCompute_ReloadShaders();
            return true;
        }
        else if (_strnicmp("shc", name, 3) == 0) {
            BSShadowDirectionalLight_Compute_ReloadShaders();
            return true;
        }
        else if (_strnicmp("dftl", name, 4) == 0) {
            BSDFTiledLighting_ReloadShaders();
            return true;
        }
        else if (_strnicmp("mccs", name, 4) == 0) {
            BSMeshCombinerComputeShader_ReloadShaders();
            return true;
        }
        else if (_strnicmp("fc", name, 2) == 0) {
            shader = BSShaderManager_GetShader(11);
        }
        else {
            ConsoleLog_PrintLine(DAT_1458e0ae0, "Supported shaders (only first 4 chars are significant):");
            ConsoleLog_PrintLine(DAT_1458e0ae0, "lighting, effect, utility, water, bloodsplatter, grass, distanttree, particle, sky, imagespace, shcompute, dfp, dfl, dfc, shc, dftl");
            return true;
        }
        if (shader) {
            ErrorReporter previous = BSShaderManager_pShaderErrorCallback;
            BSShaderManager_pShaderErrorCallback = ConsoleShaderError_f;
            shader->Reload(true);
            BSShaderManager_pShaderErrorCallback = previous;
        }
    } else {
        ErrorReporter previous = BSShaderManager_pShaderErrorCallback;
        BSShaderManager_pShaderErrorCallback = ConsoleShaderError_f;
        BSShaderManager_ReloadShaders(true);
        BSShaderManager_pShaderErrorCallback = previous;
    }
    return true;
}
}   // namespace f4m_140523210

// @f4 0x140523b70
// Script::ReloadFXP   tesscriptfunctions_console.cpp:8813
namespace f4m_140523b80 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

void BSSystemFileStreamer_UncacheAll(bool unk);       // reloads the archive list
void BSShaderManager_ReloadShaders_2(const char* path);  // reloads one fxp archive

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "ReloadFXP" (short name "RFXP", help "Reload a single fxp archive"), opcode 0x15f; this is the command's
// execute function, named the way the modding community names command handlers (Cmd_<command>_Execute).
// Reloads the archive list and, when a path is given, that fxp archive.
bool Cmd_ReloadFXP_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                           TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                           uint32_t& offset)
{
    char path[512] = "";
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, path)) {
        BSSystemFileStreamer_UncacheAll(true);
        if (path[0]) {
            BSShaderManager_ReloadShaders_2(path);
        }
    }
    return true;
}
}   // namespace f4m_140523b80

// @f4 0x1405245a0
// Script::DumpSoundMap   tesscriptfunctions_console.cpp:9133
namespace f4m_1405245b0 {
// Always true (a trivial override).
bool Script_DumpSoundMap()
{
    return true;
}
}   // namespace f4m_1405245b0

// @f4 0x1405245b0
// Script::IgnoreRenderPass   tesscriptfunctions_console.cpp:6021
namespace f4m_1405245c0 {
// Always true (a trivial override).
bool Script_IgnoreRenderPass()
{
    return true;
}
}   // namespace f4m_1405245c0

// @f4 0x1405247a0
// Script::StartTrackPlayerPath   tesscriptfunctions_console.cpp:17622
namespace f4m_1405247b0 {
// Always true (a trivial override).
bool Script_StartTrackPlayerPath()
{
    return true;
}
}   // namespace f4m_1405247b0

// @f4 0x1405247b0
// Script::StopTrackPlayerPath   tesscriptfunctions_console.cpp:17653
namespace f4m_1405247c0 {
// Always true (a trivial override).
bool Script_StopTrackPlayerPath()
{
    return true;
}
}   // namespace f4m_1405247c0

// @f4 0x1405247c0
// Script::CheckPlayerPath   tesscriptfunctions_console.cpp:17686
namespace f4m_1405247d0 {
// Always true (a trivial override).
bool Script_CheckPlayerPath()
{
    return true;
}
}   // namespace f4m_1405247d0

// @f4 0x1405247d0
// Script::TestAllCellsFunction   tesscriptfunctions_console.cpp:9740
namespace f4m_1405247e0 {
// Always true (a trivial override).
bool Script_TestAllCellsFunction()
{
    return true;
}
}   // namespace f4m_1405247e0

// @f4 0x1405247e0
// Script::RenderTestCellFunction   tesscriptfunctions_console.cpp:9832
namespace f4m_1405247f0 {
extern "C" void* pPlayer_f;
extern "C" void* DAT_1458e0ae0;
extern "C" char DAT_142c9e7f0;
extern "C" void TESObjectCELL_RenderTestCell(void* self, uint32_t a, uint32_t b);
extern "C" void ConsoleLog_PrintLine(void* self, const char* msg);

extern "C" bool Script_RenderTestCellFunction()
{
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(pPlayer_f) + 0xb8);
    if (p != nullptr) {
        TESObjectCELL_RenderTestCell(p, 0, 0);
        ConsoleLog_PrintLine(DAT_1458e0ae0, &DAT_142c9e7f0);
        return true;
    }
    ConsoleLog_PrintLine(DAT_1458e0ae0, "RenderTestCell failed: no cell");
    return true;
}
}   // namespace f4m_1405247f0

// @f4 0x140524840
// Script::RenderTestHereFunction   tesscriptfunctions_console.cpp:9852
namespace f4m_140524850 {
// src: PC_PDB_2019 NiPoint3
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}

    float x;
    float y;
    float z;
};

// One row of a rotation matrix (padded to 16 bytes).
struct Unknown140524850MatrixRow {
    float x;
    float y;
    float z;
    float w;
};

// src: PC_PDB_2019 NiMatrix3
struct NiMatrix3 {
    Unknown140524850MatrixRow entry0;
    Unknown140524850MatrixRow entry1;
    Unknown140524850MatrixRow entry2;
};

// src: PC_PDB_2019 NiTransform
struct NiTransform {
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiNode;

// src: PC_PDB_2019 NiAVObject (the members this function reads)
class NiAVObject {
public:
    virtual ~NiAVObject();

    uint32_t m_uiRefCount;
    const char* m_kName;
    void* m_spControllers;
    void* pExtra;
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

class TESObjectCELL;

// src: PC_PDB_2019 TESForm
class TESForm {
public:
    void* sourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// The parent cell at 0xb8.  src: PC_PDB_2019 TESObjectREFR
class TESObjectREFR : public TESForm {
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual void Unk1d0();
    virtual void Unk1d8();
    virtual void Unk1e0();
    virtual void Unk1e8();
    virtual void Unk1f0();
    virtual void Unk1f8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2a0();
    virtual void Unk2a8();
    virtual void Unk2b0();
    virtual void Unk2b8();
    virtual void Unk2c0();
    virtual void Unk2c8();
    virtual void Unk2d0();
    virtual void Unk2d8();
    virtual void Unk2e0();
    virtual void Unk2e8();
    virtual void Unk2f0();
    virtual void Unk2f8();
    virtual void Unk300();
    virtual void Unk308();
    virtual void Unk310();
    virtual void Unk318();
    virtual void Unk320();
    virtual void Unk328();
    virtual void Unk330();
    virtual void Unk338();
    virtual void Unk340();
    virtual void Unk348();
    virtual void Unk350();
    virtual void Unk358();
    virtual void Unk360();
    virtual void Unk368();
    virtual void Unk370();
    virtual void Unk378();
    virtual void Unk380();
    virtual void Unk388();
    virtual void Unk390();
    virtual void Unk398();
    virtual void Unk3a0();
    virtual void Unk3a8();
    virtual void Unk3b0();
    virtual void Unk3b8();
    virtual void Unk3c0();
    virtual void Unk3c8();
    virtual void Unk3d0();
    virtual void Unk3d8();
    virtual void Unk3e0();
    virtual void Unk3e8();
    virtual void Unk3f0();
    virtual void Unk3f8();
    virtual void Unk400();
    virtual void Unk408();
    virtual void Unk410();
    virtual void Unk418();
    virtual void Unk420();
    virtual void Unk428();
    virtual void Unk430();
    virtual void Unk438();
    virtual void Unk440();
    virtual void Unk448();
    virtual void Unk450();
    virtual void Unk458();
    virtual NiAVObject* Unk460();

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
    TESObjectCELL* parentCell;
};

// src: f4decomp_symbols.json (TESObjectCELL::RenderTestCell)
class TESObjectCELL {
public:
    struct RENDER_TEST_DATA;

    static void RenderTestCell(TESObjectCELL* apCell, RENDER_TEST_DATA* apTestData, NiPoint3* apTestCoord);
};

// The player.
extern TESObjectREFR* pPlayer_f;

// The console's text log.  src: f4decomp_symbols.json (ConsoleLog::PrintLine)
class ConsoleLog {
public:
    static ConsoleLog* GetSingleton();
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* DAT_1458e0ae0;

inline ConsoleLog* ConsoleLog::GetSingleton()
{
    return DAT_1458e0ae0;
}

struct SCRIPT_PARAMETER;
class ScriptLocals;

// A script.  src: PC_PDB_2019 Script
class Script {
public:
    static bool RenderTestHereFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

// src: PC_PDB_2019 0x140524850
bool Script::RenderTestHereFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    if (pPlayer_f->parentCell) {
        NiPoint3 playerloc = pPlayer_f->Unk460()->m_kWorld.m_Translate;
        TESObjectCELL::RenderTestCell(pPlayer_f->parentCell, nullptr, &playerloc);
        ConsoleLog::GetSingleton()->PrintLine("RenderTestCell complete. Check warnings file for more info.");
    } else {
        ConsoleLog::GetSingleton()->PrintLine("RenderTestCell failed: no cell");
    }
    return true;
}
}   // namespace f4m_140524850

// @f4 0x1405248e0
// Script::SetCinematicParamFunction   tesscriptfunctions_console.cpp:11157
namespace f4m_1405248f0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The cinematic part of the active image-space settings; three of its values are set here.
struct ImageSpaceCinematic {
    float unk00;
    float unk04;
    float unk08;
    float unk0C;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
    float unk20;
    float value24;
    float value28;
    float value2C;
};

// src: reasoned name. The image-space manager; it hands out the current cinematic settings.
class ImageSpaceManager {
public:
    ImageSpaceCinematic* ImageSpaceManager_GetConsoleBaseData();  // the current cinematic settings
};

extern ImageSpaceManager* ImageSpaceManager_pInstance;  // the image-space manager

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetCinematicParam" (short name "SCP", help "Sets various values for the imagespace cinematics"), opcode
// 0x194; this is the command's execute function, named the way the modding community names command handlers
// (Cmd_<command>_Execute).
// Writes its three float arguments into the current cinematic image-space settings.
bool Cmd_SetCinematicParam_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    float second = 0.0f;
    float first = 0.0f;
    float third = 0.0f;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first, &second, &third)) {
        return false;
    }
    ImageSpaceCinematic* cinematic = ImageSpaceManager_pInstance->ImageSpaceManager_GetConsoleBaseData();
    cinematic->value28 = second;
    cinematic->value24 = first;
    cinematic->value2C = third;
    return true;
}
}   // namespace f4m_1405248f0

// @f4 0x140524990
// Script::SetTintParamFunction   tesscriptfunctions_console.cpp:11186
namespace f4m_1405249a0 {
class TESObjectREFR;

// src: PC_PDB_2019 ImageSpaceBaseData
struct ImageSpaceBaseData {
    float fHDRDataA[9];
    float fCinematicDataA[3];
    float fTintDataA[4];
    float fDOFDataA[6];
};

// src: PC_PDB_2019 ImageSpaceManager, f4decomp_symbols.json
class ImageSpaceManager {
public:
    ImageSpaceBaseData* GetConsoleBaseData();
};

extern ImageSpaceManager* ImageSpaceManager_pInstance;

// The console's text log.  src: f4decomp_symbols.json (ConsoleLog::PrintLine)
class ConsoleLog {
public:
    static ConsoleLog* GetSingleton();
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* DAT_1458e0ae0;

inline ConsoleLog* ConsoleLog::GetSingleton()
{
    return DAT_1458e0ae0;
}

struct SCRIPT_PARAMETER;
class ScriptLocals;

// A script.  src: PC_PDB_2019 Script, f4decomp_symbols.json
class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, uint32_t& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool SetTintParamFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

// src: PC_PDB_2019 0x1405249a0
bool Script::SetTintParamFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    float fr = 0.0f;
    float fg = 0.0f;
    float fb = 0.0f;
    float fa = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &fr, &fg, &fb, &fa)) {
        ConsoleLog::GetSingleton()->PrintLine("params: R G B A");
        return false;
    }
    ImageSpaceBaseData* pData = ImageSpaceManager_pInstance->GetConsoleBaseData();
    pData->fTintDataA[1] = fr;
    pData->fTintDataA[2] = fg;
    pData->fTintDataA[3] = fb;
    pData->fTintDataA[0] = fa;
    return true;
}
}   // namespace f4m_1405249a0

// @f4 0x140524a70
// Script::SetHDRParamFunction   tesscriptfunctions_console.cpp:11217
namespace f4m_140524a80 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The cinematic part of the active image-space settings; three of its values are set here.
struct ImageSpaceCinematic {
    float unk00;
    float unk04;
    float unk08;
    float unk0C;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
    float unk20;
    float value24;
    float value28;
    float value2C;
};

// src: reasoned name. The image-space manager; it hands out the current cinematic settings.
class ImageSpaceManager {
public:
    ImageSpaceCinematic* ImageSpaceManager_GetConsoleBaseData();  // the current cinematic settings
};

extern ImageSpaceManager* ImageSpaceManager_pInstance;  // the image-space manager

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetHDRParam" (short name "SHP", help "Sets various values for the HDR shader"), opcode 0x196; this is
// the command's execute function, named the way the modding community names command handlers (Cmd_<command>_Execute).
// Writes its nine float arguments into the current image-space settings block.
bool Cmd_SetHDRParam_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                             TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                             uint32_t& offset)
{
    float arg6 = 0.0f;
    float arg7 = 0.0f;
    float arg4 = 0.0f;
    float arg5 = 0.0f;
    float arg1 = 0.0f;
    float arg2 = 0.0f;
    float arg3 = 0.0f;
    float arg8 = 0.0f;
    float arg9 = 0.0f;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &arg1, &arg2,
                       &arg3, &arg4, &arg5, &arg6, &arg7, &arg8, &arg9)) {
        return false;
    }
    ImageSpaceCinematic* settings = ImageSpaceManager_pInstance->ImageSpaceManager_GetConsoleBaseData();
    settings->unk10 = arg6;
    settings->unk14 = arg7;
    settings->unk08 = arg4;
    settings->unk0C = arg5;
    settings->unk00 = arg1;
    settings->unk04 = arg3;
    settings->unk18 = arg8;
    settings->unk1C = arg9;
    settings->unk20 = arg2;
    return true;
}
}   // namespace f4m_140524a80

// @f4 0x140524bb0
// Script::PrintHDRParamFunction   tesscriptfunctions_console.cpp:11257
namespace f4m_140524bc0 {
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

// HDR, cinematic and tint values of an image space; the field names come from the strings this command prints.
struct ImageSpaceBaseData {
    float eyeAdaptSpeed;       // 00
    float bloomRadius;         // 04
    float bloomThreshold;      // 08
    float bloomScale;          // 0C
    float targetLuminanceMin;  // 10
    float targetLuminanceMax;  // 14
    float sunlightScale;       // 18
    float skyScale;            // 1C
    float eyeAdaptStrength;    // 20
    float saturation;          // 24
    float brightness;          // 28
    float contrast;            // 2C
    float tintAmount;          // 30
    float tintRed;             // 34
    float tintGreen;           // 38
    float tintBlue;            // 3C
};

// The part of the image-space manager this command reads.
struct ImageSpaceManagerState {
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
    ImageSpaceBaseData* baseData;      // 60
    ImageSpaceBaseData* overrideData;  // 68
};

extern ImageSpaceManagerState* ImageSpaceManager_pInstance;  // the image-space manager

// src: STRING "PrintHDRParam" (short name "PHP", help "Prints current HDR settings."), opcode 0x199; this is the
// command's execute function, named the way the modding community names command handlers (Cmd_<command>_Execute).
// Prints the active image-space values (the override when one is set) on the console.
bool Cmd_PrintHDRParam_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                               TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                               uint32_t& offset)
{
    const ImageSpaceBaseData* data =
        ImageSpaceManager_pInstance->overrideData ? ImageSpaceManager_pInstance->overrideData : ImageSpaceManager_pInstance->baseData;
    DAT_1458e0ae0->ConsoleLog_PrintLine("*HDR*  Eye Adapt Speed: %f    Eye Adapt Strength: %f", data->eyeAdaptSpeed,
                                 data->eyeAdaptStrength);
    DAT_1458e0ae0->ConsoleLog_PrintLine("     Bloom Radius: %f    Bloom Threshold: %f   Bloom Scale: %f", data->bloomRadius,
                                 data->bloomThreshold, data->bloomScale);
    DAT_1458e0ae0->ConsoleLog_PrintLine("     Target Luminance: %f %f", data->targetLuminanceMin, data->targetLuminanceMax);
    DAT_1458e0ae0->ConsoleLog_PrintLine("     Sunlight Scale: %f    Sky Scale: %f", data->sunlightScale, data->skyScale);
    DAT_1458e0ae0->ConsoleLog_PrintLine("*Cinematic*  Saturation: %f   Brightness: %f   Contrast: %f", data->saturation,
                                 data->brightness, data->contrast);
    DAT_1458e0ae0->ConsoleLog_PrintLine("*Tint*  R: %f   G: %f   B: %f   Amount: %f", data->tintRed, data->tintGreen,
                                 data->tintBlue, data->tintAmount);
    return true;
}
}   // namespace f4m_140524bc0

// @f4 0x140524d30
// Script::ToggleHDRDebugFunction   tesscriptfunctions_console.cpp:11279
namespace f4m_140524d40 {
// Always true (a trivial override).
bool Script_ToggleHDRDebugFunction()
{
    return true;
}
}   // namespace f4m_140524d40

// @f4 0x140524d40
// Script::ShowRefPositionFunction   tesscriptfunctions_console.cpp:11298
namespace f4m_140524d50 {
// Always true (a trivial override).
bool Script_ShowRefPositionFunction()
{
    return true;
}
}   // namespace f4m_140524d50

// @f4 0x140524d50
// Script::ShowPivotFunction   tesscriptfunctions_console.cpp:11320
namespace f4m_140524d60 {
// Always true (a trivial override).
bool Script_ShowPivotFunction()
{
    return true;
}
}   // namespace f4m_140524d60

// @f4 0x140524d60
// Script::ForceEnablePlayerControls   tesscriptfunctions_console.cpp:18911
namespace f4m_140524d70 {
struct ScriptParameters;
struct Script;
struct ScriptState;
struct ObjectReference;
struct ControlMap;

bool Script_ParseParameters(const ScriptParameters* parameters, const uint8_t* bytecode, uint32_t* offset,
    ObjectReference* subject, ObjectReference* caller, Script* script, ScriptState* state, ...);
void BSInputEnableManager_ForceUserEventEnabled(ControlMap* controls, uint32_t mask, bool enabled);
void BSInputEnableManager_ForceOtherEventEnabled(ControlMap* controls, uint32_t mask, bool enabled);
extern ControlMap* DAT_1458d0780;

bool Script_ForceEnablePlayerControls(const ScriptParameters* parameters, const uint8_t* bytecode, ObjectReference* subject,
    ObjectReference* caller, Script* script, ScriptState* state, double* result, uint32_t* offset)
{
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
    uint32_t running = 1;

    if (!Script_ParseParameters(parameters, bytecode, offset, subject, caller, script, state,
        &movement, &fighting, &cameraSwitch, &looking, &sneaking, &menu,
        &activate, &journalTabs, &vats, &favorites, &running))
    {
        return false;
    }

    uint32_t inputMask = 0;
    uint32_t secondaryMask = 0;
    if (movement) inputMask |= 0x401;
    if (fighting) inputMask |= 0x40;
    if (looking) inputMask |= 0x02;
    if (sneaking) inputMask |= 0x80;
    if (menu) inputMask |= 0x100;

    if (cameraSwitch) secondaryMask |= 0x08;
    if (journalTabs) secondaryMask |= 0x01;
    if (activate) secondaryMask |= 0x02;
    if (vats) secondaryMask |= 0x10;
    if (favorites) secondaryMask |= 0x20;
    if (running) secondaryMask |= 0x100;

    if (inputMask)
    {
        BSInputEnableManager_ForceUserEventEnabled(DAT_1458d0780, inputMask, true);
    }
    if (secondaryMask)
    {
        BSInputEnableManager_ForceOtherEventEnabled(DAT_1458d0780, secondaryMask, true);
    }
    return true;
}
}   // namespace f4m_140524d70

// @f4 0x140524f00
// Script::ResetForceEnabledPlayerControls   tesscriptfunctions_console.cpp:18968
namespace f4m_140524f10 {
extern void* DAT_1458d0780;

void BSInputEnableManager_ClearForcedState(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool Script_ResetForceEnabledPlayerControls(void* context, void* const& item)
{
    BSInputEnableManager_ClearForcedState(DAT_1458d0780, item);
    return true;
}
}   // namespace f4m_140524f10

// @f4 0x140524f20
// Script::PlayVATSCamerasFunction   tesscriptfunctions_console.cpp:12364
namespace f4m_140524f30 {
// src: PC_PDB_2019 0x140524f30

struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;
class BGSCameraPath;

// A loaded form: its type code sits at +0x1a.
struct Form140524f30 {
    uint8_t unk00[0x1a];
    uint8_t formType;
};

class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
                                Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool PlayVATSCamerasFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                        TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                        ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

class VATS {
public:
    void SetForceCameraPath(BGSCameraPath* apPath);
};

class ConsoleLog {
public:
    void PrintLine(const char* apFormat, ...);
};

extern VATS* DAT_1458e2a30;
extern ConsoleLog* DAT_1458e0ae0;
extern __declspec(thread) bool Script_m_bSystemOutput;

Form140524f30* TESForm_GetFormByEditorID(const char* apEditorID);

// Queues the named camera path for the next VATS playback and reports it on the console.
bool Script::PlayVATSCamerasFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                     TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                     ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    char name[0x200];
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
                         apScriptLocals, name))
        return false;

    Form140524f30* form = TESForm_GetFormByEditorID(name);
    BGSCameraPath* path = (form && form->formType == 0x64) ? (BGSCameraPath*)form : 0;
    DAT_1458e2a30->SetForceCameraPath(path);
    if (Script_m_bSystemOutput) {
        if (path)
            DAT_1458e0ae0->PrintLine("PlayVATSCameras '%s' queued for next VATS playback.", name);
        else
            DAT_1458e0ae0->PrintLine("PlayVATSCameras '%s' not found.", name);
    }
    return true;
}
}   // namespace f4m_140524f30

// @f4 0x140525000
// Script::ShowQuestLogFunction   tesscriptfunctions_console.cpp:9588
namespace f4m_140525010 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;
class TESQuestStageItem;
class TESQuest;

class QuestName;
struct QuestNameMethods { char pad[0x40]; const char* (*get)(QuestName*); };
class QuestName { public: QuestNameMethods* methods; };
class TESQuest { public: char pad[0x28]; QuestName name; static void GetQuestLog(BSSimpleList<TESQuestStageItem*>*, TESQuest*, bool, bool, bool); };
class TESQuestStageItem { public: char pad[0x18]; TESQuest* quest; const char* GetLogEntry(const TESQuest*) const; };
class ConsoleLog { public: void PrintLine(const char*, ...); };
extern ConsoleLog* DAT_1458e0ae0;
extern const char DAT_142c9e720[], DAT_142c57b00[];
extern "C" void BSSimpleList_dtor(BSSimpleList<TESQuestStageItem*>*);
class Script { public:
    static bool ParseParameters(const SCRIPT_PARAMETER*, const char*, unsigned&, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, ...);
    static bool ShowQuestLogFunction(const SCRIPT_PARAMETER*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, float&, unsigned&);
};
// src: PC_PDB_2019 0x140525010
bool Script::ShowQuestLogFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float&, unsigned& auiOffset)
{
    int iShowCompleted = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iShowCompleted)) return false;
    BSSimpleList<TESQuestStageItem*> questLog;
    questLog.m_item = 0;
    questLog.m_pkNext = 0;
    TESQuest::GetQuestLog(&questLog, 0, iShowCompleted != 0, false, false);
    BSSimpleList<TESQuestStageItem*>* pNode = &questLog;
    while (pNode && pNode->m_item)
    {
        TESQuestStageItem* pItem = pNode->m_item;
        pNode = pNode->m_pkNext;
        TESQuest* pQuest = pItem->quest;
        char message[260] = {};
        strncpy_s(message, pItem->GetLogEntry(pQuest), sizeof(message) - 1);
        DAT_1458e0ae0->PrintLine(DAT_142c9e720);
        ConsoleLog* pC = DAT_1458e0ae0;
        pC->PrintLine(DAT_142c57b00, pItem->quest->name.methods->get(&pItem->quest->name));
        DAT_1458e0ae0->PrintLine(DAT_142c57b00, message);
    }
    BSSimpleList_dtor(&questLog);
    return true;
}
}   // namespace f4m_140525010

// @f4 0x140525170
// Script::ShowFullQuestLogFunction   tesscriptfunctions_console.cpp:9630
namespace f4m_140525180 {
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

// The full-name component of a form (its virtual GetFullName is slot 8, vtable offset 0x40).
class ShowFullQuestLogFullName {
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

// One quest log entry: its quest at +0x18.
struct ShowFullQuestLogEntry {
    char unk00[0x18];  // 00
    TESQuest* quest;   // 18
};

// A singly linked list of log entries (an item and the next node).
struct ShowFullQuestLogNode {
    ShowFullQuestLogEntry* item;  // 00
    ShowFullQuestLogNode* next;   // 08
};

// Fills the list with a quest's log entries.
void TESQuest_GetQuestLog(ShowFullQuestLogNode* list, TESQuest* quest, void* unk1, void* unk2, bool unk3);
const char* TESQuestStageItem_GetLogEntry(ShowFullQuestLogEntry* entry, TESQuest* quest);  // an entry's log text
void BSSimpleList_dtor(ShowFullQuestLogNode* list);                              // frees the list's nodes

// The quest's full-name component (+0x28).
inline ShowFullQuestLogFullName* QuestFullNameOf(TESQuest* quest)
{
    return reinterpret_cast<ShowFullQuestLogFullName*>(reinterpret_cast<char*>(quest) + 0x28);
}

// src: STRING "ShowFullQuestLog" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Prints every log entry of a quest: a separator line, the quest's name and the entry's text.
bool Cmd_ShowFullQuestLog_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESQuest* quest = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &quest)) {
        return false;
    }
    ShowFullQuestLogNode list;
    list.item = NULL;
    list.next = NULL;
    TESQuest_GetQuestLog(&list, quest, NULL, NULL, false);
    for (ShowFullQuestLogNode* node = &list; node && node->item; ) {
        ShowFullQuestLogEntry* entry = node->item;
        node = node->next;
        TESQuest* owner = entry->quest;
        char text[260] = {};
        strncpy_s(text, TESQuestStageItem_GetLogEntry(entry, owner), 259);
        DAT_1458e0ae0->ConsoleLog_PrintLine("------------------------------------------------");
        ConsoleLog* console = DAT_1458e0ae0;
        console->ConsoleLog_PrintLine("%s", QuestFullNameOf(entry->quest)->GetFullName());
        DAT_1458e0ae0->ConsoleLog_PrintLine("%s", text);
    }
    BSSimpleList_dtor(&list);
    return true;
}
}   // namespace f4m_140525180

// @f4 0x1405252e0
// Script::ShowQuestTargetsFunction   tesscriptfunctions_console.cpp:9572
namespace f4m_1405252f0 {
class TESQuest;
class QuestTargetArray;
class TESObjectREFR;
struct SCRIPT_PARAMETER;

// One slot of the quest-target scatter table: the quest key, its target array and the next slot in the chain.
struct BSTScatterTableEntry
{
    TESQuest* pKey;              // 0x00
    QuestTargetArray* pValue;    // 0x08
    BSTScatterTableEntry* pNext; // 0x10
};

// Tests whether a scatter-table slot is empty.
static inline bool IsEmpty(const BSTScatterTableEntry* cur, const BSTScatterTableEntry* end)
{
    return cur < end && cur->pNext == nullptr;
}

// Spin lock guarding the player's quest target table.  src: PDB 1.10.155
struct GuardLock
{
    unsigned int uiOwningThread; // 0x00
    volatile long uiLockCount;   // 0x04
};

struct PlayerCharacter;

extern "C" void BSSpinLock_Lock(GuardLock* apLock, const char* apId); // BSSpinLock::Lock  // src: PDB 1.10.155
extern "C" int ShowQuestTargetsFunctor_op_call(struct ShowQuestTargetsFunctor* apSelf, TESQuest** apKey, QuestTargetArray* apValue); // ShowQuestTargetsFunctor::operator()  // src: PDB 1.10.155
extern "C" PlayerCharacter* pPlayer_f;                            // pPlayer  // src: PDB 1.10.155

struct ShowQuestTargetsFunctor
{
    char unused[1];

    int operator()(BSTScatterTableEntry* entry)
    {
        return ShowQuestTargetsFunctor_op_call(this, &entry->pKey, entry->pValue);
    }
};

// BSTHashMap<TESQuest *, QuestTargetArray *>: open-addressed table with chaining.
struct QuestTargetsMap
{
    char pad0[4];
    unsigned int uiSize;               // 0x04
    unsigned int uiFree;               // 0x08
    unsigned int uiLastFree;           // 0x0C
    BSTScatterTableEntry* pTerminator; // 0x10
    char pad18[8];
    BSTScatterTableEntry* pTable; // 0x20

    BSTScatterTableEntry* End() const
    {
        if (pTable)
            return pTable + uiSize;
        return nullptr;
    }

    __forceinline void ForEach(ShowQuestTargetsFunctor& show)
    {
        BSTScatterTableEntry* slots = pTable;
        BSTScatterTableEntry* current = nullptr;
        BSTScatterTableEntry* limit = nullptr;
        if (slots)
        {
            current = slots;
            limit = slots + uiSize;
            while (IsEmpty(current, limit))
                ++current;
        }
        BSTScatterTableEntry* end = End();

        int result = 1;
        while (current != end && result == 1)
        {
            result = show(current);
            do
                ++current;
            while (current < limit && current->pNext == nullptr);
        }
    }
};

struct PlayerCharacter
{
    char pad0[0x630];
    GuardLock QuestTargetLock; // 0x630
    char pad638[0x7f8 - 0x638];
    QuestTargetsMap QuestTargets; // 0x7F8
};

// Holds the lock across the enumeration.  src: PDB 1.10.155
struct QuestTargetAccess
{
    GuardLock* lock;

    void Enter(GuardLock& target)
    {
        lock = &target;
        BSSpinLock_Lock(lock, nullptr);
    }

    void Leave()
    {
        if (lock != nullptr)
        {
            long lockCount = lock->uiLockCount;
            if (lockCount - 1 == 0)
            {
                lock->uiOwningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange(&lock->uiLockCount, 0, lockCount);
            }
            else
            {
                _InterlockedDecrement(&lock->uiLockCount);
            }
        }
    }
};

// Enumerates the player's active quest targets and draws their markers.
bool Script_ShowQuestTargetsFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                   TESObjectREFR* apRefObject, TESObjectREFR* apContainer)
{
    PlayerCharacter* player = pPlayer_f;
    QuestTargetAccess access;
    access.Enter(player->QuestTargetLock);

    ShowQuestTargetsFunctor showFunc;
    player->QuestTargets.ForEach(showFunc);

    access.Leave();
    return true;
}
}   // namespace f4m_1405252f0

// @f4 0x1405253e0
// Script::MoveToQuestTargetFunction   tesscriptfunctions_console.cpp:10965
namespace f4m_1405253f0 {
class HandleRefObject
{
public:
	virtual ~HandleRefObject();
	virtual void DeleteThis();

	void DecRefHandle()
	{
		if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
			DeleteThis();
	}

	long refCount;
};

struct TargetRef
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	HandleRefObject handle;
};

extern uint32_t BSUntypedPointerHandle_hNull;

struct RefHandle
{
	RefHandle() : value(BSUntypedPointerHandle_hNull) {}
	RefHandle(const RefHandle& other) : value(other.value) {}

	uint32_t value;
};

struct TargetLink
{
	void* first;
};

struct TargetItem
{
	uint8_t unk00[0x20];
	TargetLink* links;
	uint8_t unk28[0x8];
	uint32_t linkCount;
};

struct TargetList
{
	TargetItem** items;
	uint64_t capacity;
	uint32_t count;
};

extern void* pPlayer_f;
extern void* DAT_1458e0ae0;
extern const char DAT_142c9e9c8[];

bool Script_ParseParameters(void* paramInfo, void* scriptData, void* opcodeOffset, void* thisObj, void* containingObj,
	void* script, void* locals, void** reference, int32_t* index);
bool PlayerCharacter_GetQuestTargetArray(void* manager, void** reference, TargetList** targets);
RefHandle* TESQuestTarget_REF_DATA_GetReference(void* link, void* storage, bool create);
void BSPointerHandleManagerInterface_GetSmartPointer(RefHandle* handle, TargetRef** target);
void Script_MoveToFunctionBase(void* manager, TargetRef* target, float x, float y, float z);
void ConsoleLog_PrintLine(void* console, const char* format, ...);

// Console command: applies the manager's action to the reference's current target with the given index.
bool Script_MoveToQuestTargetFunction(void* paramInfo, void* scriptData, void* thisObj, void* containingObj, void* script, void* locals,
	void* result, void* opcodeOffset)
{
	int32_t index = 1;
	void* reference = NULL;
	if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, script, locals, &reference, &index))
		return false;
	if (!reference)
		return true;
	TargetList* targets;
	if (!PlayerCharacter_GetQuestTargetArray(pPlayer_f, &reference, &targets) || !targets || !targets->count)
	{
		ConsoleLog_PrintLine(DAT_1458e0ae0, "No current targets");
		return true;
	}
	uint32_t count = targets->count;
	if (index <= 0 || index > static_cast<int32_t>(count))
	{
		ConsoleLog_PrintLine(DAT_1458e0ae0, DAT_142c9e9c8, count);
		return true;
	}
	TargetItem* item = targets->items[static_cast<uint32_t>(index - 1)];
	uint32_t storage;
	RefHandle handle = (item->linkCount > 0 && item->links->first) ? *TESQuestTarget_REF_DATA_GetReference(item->links->first, &storage, true)
		: RefHandle();
	TargetRef* target = NULL;
	BSPointerHandleManagerInterface_GetSmartPointer(&handle, &target);
	TargetRef* object = target;
	if (!object)
		return true;
	Script_MoveToFunctionBase(pPlayer_f, object, 0.0f, 0.0f, 0.0f);
	object->handle.DecRefHandle();
	return true;
}
}   // namespace f4m_1405253f0

// @f4 0x140525590
// Script::ShowSPECIALMenu   tesscriptfunctions_console.cpp:12940
namespace f4m_1405255a0 {
extern void* DAT_1458d0ac8;

void* InterfaceStrings_QSPECIALMenu();
void UIMessageQueue_AddMessage(void*, void*, int);

bool Script_ShowSPECIALMenu()
{
    void* value = DAT_1458d0ac8;
    UIMessageQueue_AddMessage(value, InterfaceStrings_QSPECIALMenu(), 1);
    return true;
}
}   // namespace f4m_1405255a0

// @f4 0x1405255d0
// Script::ReloadCurrentClimate   tesscriptfunctions_console.cpp:9928
namespace f4m_1405255e0 {
typedef void (*StoredCallback1)(uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t);
uint64_t Sky_GetInstance();
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESFile_GetThreadSafeFile(uint64_t, uint64_t);
void TESFile_OpenTES(uint64_t, uint64_t, uint64_t);
void TESFile_FindForm(uint64_t, uint64_t);
void Sky_SetCurrentClimate(uint64_t, uint64_t, uint8_t);

uint8_t Script_ReloadCurrentClimate(void)

{
  int64_t *value1;
  int64_t value2;
  uint64_t value3;
  
  value2 = Sky_GetInstance();
  value1 = *(int64_t **)(value2 + 0x40);
  value2 = TESForm_GetFile((uint64_t)(value1),(uint32_t)(0xffffffff));
  if (value2 != 0) {
    value3 = TESFile_GetThreadSafeFile((uint64_t)(value2),(uint64_t)(0x4000));
    TESFile_OpenTES((uint64_t)(value3),(uint64_t)(0),(uint64_t)(0));
    TESFile_FindForm((uint64_t)(value3),(uint64_t)(value1));
    (*reinterpret_cast<const StoredCallback1*>((*value1 + 0x40)))((uint64_t)(value1));
    (*reinterpret_cast<const StoredCallback2*>((*value1 + 0x48)))((uint64_t)(value1), (uint64_t)(value3));
    value3 = Sky_GetInstance();
    Sky_SetCurrentClimate((uint64_t)(value3),(uint64_t)(value1),(uint8_t)(1));
  }
  return 1;
}
}   // namespace f4m_1405255e0

// @f4 0x140525660
// Script::ReloadCurrentWeather   tesscriptfunctions_console.cpp:9950
namespace f4m_140525670 {
typedef void (*StoredCallback1)(uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t);
uint64_t Sky_GetInstance();
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESFile_GetThreadSafeFile(uint64_t, uint64_t);
void TESFile_OpenTES(uint64_t, uint64_t, uint64_t);
void TESFile_FindForm(uint64_t, uint64_t);

uint8_t Script_ReloadCurrentWeather(void)

{
  int64_t *value1;
  int64_t value2;
  uint64_t value3;
  
  value2 = Sky_GetInstance();
  value1 = *(int64_t **)(value2 + 0x48);
  value2 = TESForm_GetFile((uint64_t)(value1),(uint32_t)(0xffffffff));
  if (value2 != 0) {
    value3 = TESFile_GetThreadSafeFile((uint64_t)(value2),(uint64_t)(0x4000));
    TESFile_OpenTES((uint64_t)(value3),(uint64_t)(0),(uint64_t)(0));
    TESFile_FindForm((uint64_t)(value3),(uint64_t)(value1));
    (*reinterpret_cast<const StoredCallback1*>((*value1 + 0x40)))((uint64_t)(value1));
    (*reinterpret_cast<const StoredCallback2*>((*value1 + 0x48)))((uint64_t)(value1), (uint64_t)(value3));
  }
  return 1;
}
}   // namespace f4m_140525670

// @f4 0x1405256e0
// Script::TestSeenData   tesscriptfunctions_console.cpp:10659
namespace f4m_1405256f0 {
// Always true (a trivial override).
bool Script_TestSeenData()
{
    return true;
}
}   // namespace f4m_1405256f0

// @f4 0x1405256f0
// Script::TestLocalMap   tesscriptfunctions_console.cpp:10713
namespace f4m_140525700 {
// Always true (a trivial override).
bool Script_TestLocalMap()
{
    return true;
}
}   // namespace f4m_140525700

// @f4 0x140525700
// Script::SetInChargenFunction   tesscriptfunctions_console.cpp:12435
namespace f4m_140525710 {
struct SCRIPT_PARAMETER;
class ScriptLocals;
class TESObjectREFR;

// The player.  src: PC_PDB_2019 PlayerCharacter (byCharGenFlag at 0xcf2)
class PlayerCharacter {
public:
    enum {
        CHARGEN_WAITING_DISABLED = 1,
        CHARGEN_ACTIVATION_MESSAGE = 2,
        CHARGEN_SAVING_DISABLED = 4
    };

    void SetCharGenFlags(bool abWaitingDisabled, bool abActivationMessageEnabled, bool abSavingDisabled)
    {
        if (abWaitingDisabled) {
            byCharGenFlag |= CHARGEN_WAITING_DISABLED;
        } else {
            byCharGenFlag &= ~CHARGEN_WAITING_DISABLED;
        }
        if (abActivationMessageEnabled) {
            byCharGenFlag |= CHARGEN_ACTIVATION_MESSAGE;
        } else {
            byCharGenFlag &= ~CHARGEN_ACTIVATION_MESSAGE;
        }
        if (abSavingDisabled) {
            byCharGenFlag |= CHARGEN_SAVING_DISABLED;
        } else {
            byCharGenFlag &= ~CHARGEN_SAVING_DISABLED;
        }
    }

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
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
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
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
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
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4a0;
    uint64_t unk4a8;
    uint64_t unk4b0;
    uint64_t unk4b8;
    uint64_t unk4c0;
    uint64_t unk4c8;
    uint64_t unk4d0;
    uint64_t unk4d8;
    uint64_t unk4e0;
    uint64_t unk4e8;
    uint64_t unk4f0;
    uint64_t unk4f8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5a0;
    uint64_t unk5a8;
    uint64_t unk5b0;
    uint64_t unk5b8;
    uint64_t unk5c0;
    uint64_t unk5c8;
    uint64_t unk5d0;
    uint64_t unk5d8;
    uint64_t unk5e0;
    uint64_t unk5e8;
    uint64_t unk5f0;
    uint64_t unk5f8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6a0;
    uint64_t unk6a8;
    uint64_t unk6b0;
    uint64_t unk6b8;
    uint64_t unk6c0;
    uint64_t unk6c8;
    uint64_t unk6d0;
    uint64_t unk6d8;
    uint64_t unk6e0;
    uint64_t unk6e8;
    uint64_t unk6f0;
    uint64_t unk6f8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t unk738;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t unk750;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t unk768;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t unk780;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t unk798;
    uint64_t unk7a0;
    uint64_t unk7a8;
    uint64_t unk7b0;
    uint64_t unk7b8;
    uint64_t unk7c0;
    uint64_t unk7c8;
    uint64_t unk7d0;
    uint64_t unk7d8;
    uint64_t unk7e0;
    uint64_t unk7e8;
    uint64_t unk7f0;
    uint64_t unk7f8;
    uint64_t unk800;
    uint64_t unk808;
    uint64_t unk810;
    uint64_t unk818;
    uint64_t unk820;
    uint64_t unk828;
    uint64_t unk830;
    uint64_t unk838;
    uint64_t unk840;
    uint64_t unk848;
    uint64_t unk850;
    uint64_t unk858;
    uint64_t unk860;
    uint64_t unk868;
    uint64_t unk870;
    uint64_t unk878;
    uint64_t unk880;
    uint64_t unk888;
    uint64_t unk890;
    uint64_t unk898;
    uint64_t unk8a0;
    uint64_t unk8a8;
    uint64_t unk8b0;
    uint64_t unk8b8;
    uint64_t unk8c0;
    uint64_t unk8c8;
    uint64_t unk8d0;
    uint64_t unk8d8;
    uint64_t unk8e0;
    uint64_t unk8e8;
    uint64_t unk8f0;
    uint64_t unk8f8;
    uint64_t unk900;
    uint64_t unk908;
    uint64_t unk910;
    uint64_t unk918;
    uint64_t unk920;
    uint64_t unk928;
    uint64_t unk930;
    uint64_t unk938;
    uint64_t unk940;
    uint64_t unk948;
    uint64_t unk950;
    uint64_t unk958;
    uint64_t unk960;
    uint64_t unk968;
    uint64_t unk970;
    uint64_t unk978;
    uint64_t unk980;
    uint64_t unk988;
    uint64_t unk990;
    uint64_t unk998;
    uint64_t unk9a0;
    uint64_t unk9a8;
    uint64_t unk9b0;
    uint64_t unk9b8;
    uint64_t unk9c0;
    uint64_t unk9c8;
    uint64_t unk9d0;
    uint64_t unk9d8;
    uint64_t unk9e0;
    uint64_t unk9e8;
    uint64_t unk9f0;
    uint64_t unk9f8;
    uint64_t unka00;
    uint64_t unka08;
    uint64_t unka10;
    uint64_t unka18;
    uint64_t unka20;
    uint64_t unka28;
    uint64_t unka30;
    uint64_t unka38;
    uint64_t unka40;
    uint64_t unka48;
    uint64_t unka50;
    uint64_t unka58;
    uint64_t unka60;
    uint64_t unka68;
    uint64_t unka70;
    uint64_t unka78;
    uint64_t unka80;
    uint64_t unka88;
    uint64_t unka90;
    uint64_t unka98;
    uint64_t unkaa0;
    uint64_t unkaa8;
    uint64_t unkab0;
    uint64_t unkab8;
    uint64_t unkac0;
    uint64_t unkac8;
    uint64_t unkad0;
    uint64_t unkad8;
    uint64_t unkae0;
    uint64_t unkae8;
    uint64_t unkaf0;
    uint64_t unkaf8;
    uint64_t unkb00;
    uint64_t unkb08;
    uint64_t unkb10;
    uint64_t unkb18;
    uint64_t unkb20;
    uint64_t unkb28;
    uint64_t unkb30;
    uint64_t unkb38;
    uint64_t unkb40;
    uint64_t unkb48;
    uint64_t unkb50;
    uint64_t unkb58;
    uint64_t unkb60;
    uint64_t unkb68;
    uint64_t unkb70;
    uint64_t unkb78;
    uint64_t unkb80;
    uint64_t unkb88;
    uint64_t unkb90;
    uint64_t unkb98;
    uint64_t unkba0;
    uint64_t unkba8;
    uint64_t unkbb0;
    uint64_t unkbb8;
    uint64_t unkbc0;
    uint64_t unkbc8;
    uint64_t unkbd0;
    uint64_t unkbd8;
    uint64_t unkbe0;
    uint64_t unkbe8;
    uint64_t unkbf0;
    uint64_t unkbf8;
    uint64_t unkc00;
    uint64_t unkc08;
    uint64_t unkc10;
    uint64_t unkc18;
    uint64_t unkc20;
    uint64_t unkc28;
    uint64_t unkc30;
    uint64_t unkc38;
    uint64_t unkc40;
    uint64_t unkc48;
    uint64_t unkc50;
    uint64_t unkc58;
    uint64_t unkc60;
    uint64_t unkc68;
    uint64_t unkc70;
    uint64_t unkc78;
    uint64_t unkc80;
    uint64_t unkc88;
    uint64_t unkc90;
    uint64_t unkc98;
    uint64_t unkca0;
    uint64_t unkca8;
    uint64_t unkcb0;
    uint64_t unkcb8;
    uint64_t unkcc0;
    uint64_t unkcc8;
    uint64_t unkcd0;
    uint64_t unkcd8;
    uint64_t unkce0;
    uint64_t unkce8;
    char cMurder;
    uint8_t _PerkCount;
    uint8_t byCharGenFlag;
};

extern PlayerCharacter* pPlayer_f;

// A script.  src: PC_PDB_2019 Script, f4decomp_symbols.json
class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, uint32_t& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool SetInChargenFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

// src: PC_PDB_2019 0x140525710
bool Script::SetInChargenFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    int32_t iwaitingDisabled = 0;
    int32_t iactivationMessageEnabled = 0;
    int32_t isavingDisabled = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iwaitingDisabled, &iactivationMessageEnabled, &isavingDisabled)) {
        return false;
    }
    pPlayer_f->SetCharGenFlags(iwaitingDisabled != 0, iactivationMessageEnabled != 0, isavingDisabled != 0);
    return true;
}
}   // namespace f4m_140525710

// @f4 0x1405257c0
// Script::ToggleWaterSystem   tesscriptfunctions_console.cpp:11382
namespace f4m_1405257d0 {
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

// src: reasoned name (public modding-community class name). The water system; only its enabled flag is
// needed here.
class TESWaterSystem {
public:
    bool TESWaterSystem_EnableWaterSystem();                              // turns the water system on
    bool TESWaterSystem_DisableWaterSystem(bool unk1, bool unk2);  // turns the water system off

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
    bool enabled;  // A8
};

extern TESWaterSystem* DAT_1458d0ab0;  // the water system

// src: STRING "ToggleWaterSystem" (short name "TWS", help "Toggles the water system"), opcode 0x1a5; this is the
// command's execute function, named the way the modding community names command handlers
// (Cmd_<command>_Execute).
// Turns the water system off when it is on and on when it is off, saying which on the console.
bool Cmd_ToggleWaterSystem_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    if (DAT_1458d0ab0->enabled) {
        DAT_1458e0ae0->ConsoleLog_PrintLine("Water System Off");
        return DAT_1458d0ab0->TESWaterSystem_DisableWaterSystem(true, false);
    }
    DAT_1458e0ae0->ConsoleLog_PrintLine("Water System On");
    return DAT_1458d0ab0->TESWaterSystem_EnableWaterSystem();
}
}   // namespace f4m_1405257d0

// @f4 0x140525820
// Script::ToggleWaterRadius   tesscriptfunctions_console.cpp:11406
namespace f4m_140525830 {
extern uint64_t DAT_1458d0ab0;

uint8_t Script_ToggleWaterRadius()
{
    const uint64_t value1 = DAT_1458d0ab0;
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0xa8);
    if (value2 == 0) {
        return 1;
    }
    *reinterpret_cast<uint8_t*>(value1 + 0xbd) = 1;
    return 1;
}
}   // namespace f4m_140525830

// @f4 0x140525840
// Script::ModifyWaterShader   tesscriptfunctions_console.cpp:11423
namespace f4m_140525850 {
// Always true (a trivial override).
bool Script_ModifyWaterShader()
{
    return true;
}
}   // namespace f4m_140525850

// @f4 0x140525850
// Script::ModifyWaterColor   tesscriptfunctions_console.cpp:11750
namespace f4m_140525860 {
// Always true (a trivial override).
bool Script_ModifyWaterColor()
{
    return true;
}
}   // namespace f4m_140525860

// @f4 0x140525860
// Script::ShowWhoDetectsPlayer   tesscriptfunctions_console.cpp:11116
namespace f4m_140525870 {
// Always true (a trivial override).
bool Script_ShowWhoDetectsPlayer()
{
    return true;
}
}   // namespace f4m_140525870

// @f4 0x140525870
// Script::RunCellTest   tesscriptfunctions_console.cpp:11988
namespace f4m_140525880 {
struct ScriptParameter;
struct Script;
struct ScriptLocals;
struct ObjectReference;
struct GameState;

extern GameState* tes_f;

bool Script_ParseParameters(const ScriptParameter* parameters, const uint8_t* bytecode,
                  uint32_t* cursor, ObjectReference* subject, ObjectReference* target,
                  Script* script, ScriptLocals* locals, ...);
void TES_RunCellTest(GameState* state, uint32_t commandValue);

bool Script_RunCellTest(const ScriptParameter* parameters, const uint8_t* bytecode,
                   ObjectReference* subject, ObjectReference* target, Script* script,
                   ScriptLocals* locals, float* result, uint32_t* cursor)
{
    uint32_t commandValue = 0;
    if (!Script_ParseParameters(parameters, bytecode, cursor, subject, target, script, locals,
                        &commandValue))
        return false;

    TES_RunCellTest(tes_f, commandValue);
    return true;
}
}   // namespace f4m_140525880

// @f4 0x1405258e0
// Script::StartAllQuests   tesscriptfunctions_console.cpp:12028
namespace f4m_1405258f0 {
// A BSTArray of pointers, walked from the first item to the last.  src: modding community (CommonLibF4); layout src:
// shared header
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(data); }
    T** end() { return empty() ? 0 : static_cast<T**>(data) + size; }
};

// A form.  src: RTTI
class TESForm;
// A reference.  src: RTTI
class TESObjectREFR;
// A console command parameter.  src: modding community (Buffout 4 PDB)
struct SCRIPT_PARAMETER;
// The local variables of a running script.  src: modding community (Buffout 4 PDB)
class ScriptLocals;

// The console's output.  src: modding community (Buffout 4 PDB)
class ConsoleLog {
public:
    // ConsoleLog::PrintLine  // src: modding community (Buffout 4 PDB)
    void ConsoleLog_PrintLine(const char* format, ...);
};

// The console's output.  src: reasoned
extern ConsoleLog* DAT_1458e0ae0;

// Holds every form the game loaded.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct TESDataHandler {
    uint8_t pad000[0x7e8];  // src: reasoned (the quests start at 0x7e8)
    PointerArray<TESForm> forms;
};

// The data handler.  src: reasoned
extern TESDataHandler* DAT_1458cf080;

// A console script.  src: RTTI
class Script {
public:
    // Script::StartAllQuests  // src: modding community (Buffout 4 PDB)
    static bool StartAllQuests(SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* thisObject,
                       TESObjectREFR* containingObject, Script* script, ScriptLocals* locals, float& result,
                       uint32_t& offset);
};

// Starts one quest (a function of an unnamed namespace); 0 stops the walk.  src: modding community (Buffout 4 PDB)
int32_t StartQuestsFunctor_f(TESForm* quest);

// Whether the console prints the results of its commands on this thread.  src: reasoned
extern __declspec(thread) bool Script_m_bSystemOutput;

// The console command that starts every quest.
bool Script::StartAllQuests(SCRIPT_PARAMETER*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*,
                            float&, uint32_t&)
{
    for (TESForm* quest : DAT_1458cf080->forms) {
        if (quest && !StartQuestsFunctor_f(quest)) {
            break;
        }
    }
    if (Script_m_bSystemOutput) {
        DAT_1458e0ae0->ConsoleLog_PrintLine("All Quests Enabled.");
    }
    return true;
}
}   // namespace f4m_1405258f0

// @f4 0x140525970
// Script::CompleteAllQuestStages   tesscriptfunctions_console.cpp:12067
namespace f4m_140525980 {
struct ScriptArray {
    void** base;
    uint8_t pad[8];
    uint32_t count;
    uint32_t capacity;
};

struct ScriptOwner {
    uint8_t pad0[0x7e8];
    ScriptArray scripts;
};

struct ScriptRef {
    void* vtbl;
    void* field08;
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
};

extern __declspec(thread) bool Script_m_bSystemOutput;
extern ScriptOwner* DAT_1458cf080;
extern void* DAT_1458e0ae0;

bool Script_GetProcessScripts();
void Script_SetProcessScripts(bool enable);
int CompleteAllQuestStagesFunctor_f(void* script);
void ConsoleLog_PrintLine(void* log, const char* format, ...);

bool Script_CompleteAllQuestStages(void* a, void* b, void* c)
{
    bool saved = Script_GetProcessScripts();
    Script_SetProcessScripts(false);
    ScriptArray* arr = &DAT_1458cf080->scripts;
    void** it = 0;
    if (arr->count)
        it = arr->base;
    void** end = 0;
    if (arr->count)
        end = arr->base + arr->count;
    for (; it != end; ++it) {
        if (*it) {
            if (!CompleteAllQuestStagesFunctor_f(*it))
                break;
        }
    }
    Script_SetProcessScripts(saved);
    if (Script_m_bSystemOutput)
        ConsoleLog_PrintLine(DAT_1458e0ae0, "All Quest Stages Completed.");
    return true;
}
}   // namespace f4m_140525980

// @f4 0x140525a30
// Script::ToggleFogOfWar   tesscriptfunctions_console.cpp:11811
namespace f4m_140525a40 {
extern bool LocalMapRenderer_bFogOfWarEnabled;
extern __declspec(thread) bool Script_m_bSystemOutput;
extern void* DAT_1458e0ae0;

void ConsoleLog_PrintLine(void* log, const char* format, ...);

// Toggles the map's fog of war and, when console output is on for this thread, reports the new state.
// src: New Vegas twin (Script_ToggleFogOfWar, 0x005d4510)
bool Script_ToggleFogOfWar()
{
    LocalMapRenderer_bFogOfWarEnabled = !LocalMapRenderer_bFogOfWarEnabled;
    if (Script_m_bSystemOutput) {
        ConsoleLog_PrintLine(DAT_1458e0ae0, "Fog of war - %s.", !LocalMapRenderer_bFogOfWarEnabled ? "DISABLED" : "ENABLED");
    }
    return true;
}
}   // namespace f4m_140525a40

// @f4 0x140525aa0
// Script::OutputLocalMapPictures   tesscriptfunctions_console.cpp:11829
namespace f4m_140525ab0 {
// Always true (a trivial override).
bool Script_OutputLocalMapPictures()
{
    return true;
}
}   // namespace f4m_140525ab0

// @f4 0x140525ab0
// Script::SetGamma   tesscriptfunctions_console.cpp:11851
namespace f4m_140525ac0 {
// Always true (a trivial override).
bool Script_SetGamma()
{
    return true;
}
}   // namespace f4m_140525ac0

// @f4 0x140525ac0
// Script::WasteMemory   tesscriptfunctions_console.cpp:11931
namespace f4m_140525ad0 {
struct ScriptParameter;
struct Script;
struct ScriptLocals;
struct ScriptReference;

uint8_t Script_ParseParameters(const ScriptParameter* parameters, const uint8_t* bytecode,
                      uint32_t* offset, ScriptReference* callingReference,
                      ScriptReference* containingReference, Script* script,
                      ScriptLocals* locals, ...);

bool Script_WasteMemory(const ScriptParameter* parameters, const uint8_t* bytecode,
                   ScriptReference* callingReference, ScriptReference* containingReference,
                   Script* script, ScriptLocals* locals, void* result, uint32_t* offset)
{
    float argument = 0.0f;
    return Script_ParseParameters(parameters, bytecode, offset, callingReference,
                         containingReference, script, locals, &argument) != 0;
}
}   // namespace f4m_140525ad0

// @f4 0x140525b20
// Script::ClearAdaptedLight   tesscriptfunctions_console.cpp:11974
namespace f4m_140525b30 {
// src: reasoned name

void ImageSpaceEffectHDR_ClearAdaptedLight();

bool Script_ClearAdaptedLight()
{
    ImageSpaceEffectHDR_ClearAdaptedLight();
    return 1;
}
}   // namespace f4m_140525b30

// @f4 0x140525b40
// Script::ToggleCastShadows   tesscriptfunctions_console.cpp:12093
namespace f4m_140525b50 {
// Always true (a trivial override).
bool Script_ToggleCastShadows()
{
    return true;
}
}   // namespace f4m_140525b50

// @f4 0x140525b50
// Script::SetHUDGlowConstants   tesscriptfunctions_console.cpp:8097
namespace f4m_140525b60 {
// Always true (a trivial override).
bool Script_SetHUDGlowConstants()
{
    return true;
}
}   // namespace f4m_140525b60

// @f4 0x140525b60
// Script::SetTreeMipmapBias   tesscriptfunctions_console.cpp:8124
namespace f4m_140525b70 {
// Always true (a trivial override).
bool Script_SetTreeMipmapBias()
{
    return true;
}
}   // namespace f4m_140525b70

// @f4 0x140525b70
// Script::ForceCloseFile   tesscriptfunctions_console.cpp:8136
namespace f4m_140525b80 {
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

extern void* DAT_1458cf080;  // the manager that owns open script files

void* TESDataHandler_GetListFile(void* manager, const char* fileName);  // finds an open file by name
void TESFile_CloseTES(void* file, bool unk);                  // closes the file

// src: STRING "CloseFile" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Closes the open file with the given name; the manager's byte at +0x100D is set while it closes.
bool Cmd_CloseFile_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                           TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                           ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char fileName[512];
    fileName[0] = '\0';
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, fileName)) {
        return false;
    }
    if (fileName[0]) {
        void* file = TESDataHandler_GetListFile(DAT_1458cf080, fileName);
        if (file) {
            static_cast<uint8_t*>(DAT_1458cf080)[0x100D] = 1;
            TESFile_CloseTES(file, false);
            static_cast<uint8_t*>(DAT_1458cf080)[0x100D] = 0;
            if (Script_m_bSystemOutput) {
                DAT_1458e0ae0->ConsoleLog_PrintLine("Closed file '%s'.", fileName);
                return true;
            }
        } else if (Script_m_bSystemOutput) {
            DAT_1458e0ae0->ConsoleLog_PrintLine("ERR: Could not find file '%s'.", fileName);
            return true;
        }
    } else if (Script_m_bSystemOutput) {
        DAT_1458e0ae0->ConsoleLog_PrintLine("ERR: No Filename.");
    }
    return true;
}
}   // namespace f4m_140525b80

// @f4 0x140525cd0
// Script::SetDepthOfField   tesscriptfunctions_console.cpp:11876
namespace f4m_140525ce0 {
extern void* DAT_1458e0ae0;
extern __declspec(thread) bool Script_m_bSystemOutput;

void ConsoleLog_PrintLine(void*, const char*);
bool Script_ParseParameters(void*, void*, void*, void*, void*, void*, void*, void*);

bool Script_SetDepthOfField(void* a, void* b, void* c, void* d, void* e, void* f, void* g, void* h)
{
    float value = 0.0f;
    if (!Script_ParseParameters(a, b, h, c, d, e, f, &value))
    {
        return false;
    }
    if (Script_m_bSystemOutput)
    {
        ConsoleLog_PrintLine(DAT_1458e0ae0, "Depth of field is not currently configurable.");
    }
    return true;
}
}   // namespace f4m_140525ce0

// @f4 0x140525d60
// Script::SetDepthOfFieldRange   tesscriptfunctions_console.cpp:11903
namespace f4m_140525d70 {
// src: F03 script extraction reference; target diagnostic Mesh LOD level override.
extern bool Script_ParseParameters(void*,void*,unsigned*,void*,void*,void*,void*,...);extern __declspec(thread) unsigned char Script_m_bSystemOutput;extern unsigned char BSShaderManager_ucCurrentMeshLODLevel;extern void* DAT_1458e0ae0;void ConsoleLog_PrintLine(void*,const char*,...);
bool Script_SetDepthOfFieldRange(void* params,void* data,void* object,void* containing,void* script,void* events,double* result,unsigned* offset){float value=0;if(!Script_ParseParameters(params,data,offset,object,containing,script,events,&value))return false;BSShaderManager_ucCurrentMeshLODLevel=(unsigned char)value;if(Script_m_bSystemOutput)ConsoleLog_PrintLine(DAT_1458e0ae0,"Mesh LOD level override set to %u",BSShaderManager_ucCurrentMeshLODLevel);return true;}
}   // namespace f4m_140525d70

// @f4 0x140525e00
// Script::DebugCombatFunction   tesscriptfunctions_console.cpp:12161
namespace f4m_140525e10 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* a_paramInfo, const char* a_scriptData, uint32_t& a_opcodeOffset,
                                TESObjectREFR* a_thisObj, TESObjectREFR* a_containingObj, Script* a_scriptObj,
                                ScriptLocals* a_locals, ...);
    static bool DebugCombatFunction(const SCRIPT_PARAMETER* a_paramInfo, const char* a_scriptData,
                                    TESObjectREFR* a_thisObj, TESObjectREFR* a_containingObj, Script* a_scriptObj,
                                    ScriptLocals* a_locals, float& a_result, uint32_t& a_opcodeOffset);
};

// src: reasoned name
struct UnkDebugOutput
{
    uint64_t unk00;  // 00
};

extern UnkDebugOutput* DAT_1459da200;
extern UnkDebugOutput DAT_1459da260;

// src: PC_PDB_2019 0x140525e10
bool Script::DebugCombatFunction(const SCRIPT_PARAMETER* a_paramInfo, const char* a_scriptData,
                                 TESObjectREFR* a_thisObj, TESObjectREFR* a_containingObj, Script* a_scriptObj,
                                 ScriptLocals* a_locals, float& a_result, uint32_t& a_opcodeOffset)
{
    char args[10][512] = {};
    if (!ParseParameters(a_paramInfo, a_scriptData, a_opcodeOffset, a_thisObj, a_containingObj, a_scriptObj,
                         a_locals, args[0], args[1], args[2], args[3], args[4], args[5], args[6], args[7], args[8],
                         args[9])) {
        return false;
    }

    char text[512] = "";
    for (auto& entry : args) {
        const char* arg = entry;
        strcat_s(text, (arg && text[0]) ? " " : "");
        strcat_s(text, arg ? arg : "");
    }

    UnkDebugOutput* output = DAT_1459da200;
    if (!output) {
        output = &DAT_1459da260;
    }
    DAT_1459da200 = output;
    return true;
}
}   // namespace f4m_140525e10

// @f4 0x140525fd0
// Script::ToggleCombatDebugFunction   tesscriptfunctions_console.cpp:12125
namespace f4m_140525fe0 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;

// A script.  src: PC_PDB_2019 Script, f4decomp_symbols.json
class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, uint32_t& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool ToggleCombatDebugFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

// An empty string.
extern const char DAT_142c4bb83[];

// The combat debug display, a singleton kept in a static buffer.
class Unknown140525fe0CombatDebug {
public:
    static Unknown140525fe0CombatDebug* GetSingleton();
};

extern Unknown140525fe0CombatDebug* DAT_1459da200;
extern Unknown140525fe0CombatDebug DAT_1459da260;

inline Unknown140525fe0CombatDebug* Unknown140525fe0CombatDebug::GetSingleton()
{
    if (!DAT_1459da200) {
        DAT_1459da200 = &DAT_1459da260;
    }
    return DAT_1459da200;
}

// src: PC_PDB_2019 0x140525fe0
bool Script::ToggleCombatDebugFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    char buffer[512];
    strcpy(buffer, DAT_142c4bb83);
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, buffer)) {
        return false;
    }
    Unknown140525fe0CombatDebug* pdebug = Unknown140525fe0CombatDebug::GetSingleton();
    return true;
}
}   // namespace f4m_140525fe0

// @f4 0x140526250
// Script::ResetPerformanceTimers   tesscriptfunctions_console.cpp:12193
namespace f4m_140526260 {
// Always true (a trivial override).
bool Script_ResetPerformanceTimers()
{
    return true;
}
}   // namespace f4m_140526260

// @f4 0x140526260
// Script::ToggleDecalDebug   tesscriptfunctions_console.cpp:13096
namespace f4m_140526270 {
// Always true (a trivial override).
bool Script_ToggleDecalDebug()
{
    return true;
}
}   // namespace f4m_140526270

// @f4 0x140526270
// Script::ToggleDecalRendering   tesscriptfunctions_console.cpp:13249
namespace f4m_140526280 {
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

// src: reasoned name. Render-wide switches; only the decal switch at +0xc4 is used here.
struct RenderSwitches {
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
    uint32_t unkC0;
    bool decalsEnabled;  // C4
};

RenderSwitches* DrawWorld_QWorldAccum();  // the render switches

// src: STRING "ToggleDecalRendering" (short name "TDR", help "Toggle decal rendering"), opcode 0x1cc; this is the command's execute function,
// named the way the modding community names command handlers (Cmd_<command>_Execute).
// Turns decal rendering off when it is on and on when it is off, saying which on the console.
bool Cmd_ToggleDecalRendering_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                      TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                      ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    if (DrawWorld_QWorldAccum()->decalsEnabled) {
        DAT_1458e0ae0->ConsoleLog_PrintLine("Decal Rendering Off");
        DrawWorld_QWorldAccum()->decalsEnabled = false;
    } else {
        DAT_1458e0ae0->ConsoleLog_PrintLine("Decal Rendering On");
        DrawWorld_QWorldAccum()->decalsEnabled = true;
    }
    return true;
}
}   // namespace f4m_140526280

// @f4 0x1405262d0
// Script::SetImageSpaceModifiersEnable   tesscriptfunctions_console.cpp:13276
namespace f4m_1405262e0 {
extern bool TESImageSpaceModifier_bEnable;
bool Script_ParseParameters(void* a, void* b, void* c, void* d, void* e, void* f, void* g, int* state);

bool Script_SetImageSpaceModifiersEnable(void* a, void* b, void* c, void* d, void* e, void* f, void* g, void* h)
{
    int state = -1;
    if (!Script_ParseParameters(a, b, h, c, d, e, f, &state))
        return false;
    if (state == 0)
        TESImageSpaceModifier_bEnable = false;
    else if (state == 1)
        TESImageSpaceModifier_bEnable = true;
    return true;
}
}   // namespace f4m_1405262e0

// @f4 0x140526360
// Script::TogglePrimitivesFunction   tesscriptfunctions_console.cpp:2420
namespace f4m_140526370 {
// Always true (a trivial override).
bool Script_TogglePrimitivesFunction()
{
    return true;
}
}   // namespace f4m_140526370

// @f4 0x140526370
// Script::ClearScreenBlood   tesscriptfunctions_console.cpp:12271
namespace f4m_140526380 {
// src: reasoned name

void ScreenSplatter_Clear();

bool Script_ClearScreenBlood()
{
    ScreenSplatter_Clear();
    return 1;
}
}   // namespace f4m_140526380

// @f4 0x140526390
// Script::ResetDialogueFlags   tesscriptfunctions_console.cpp:12307
namespace f4m_1405263a0 {
extern unsigned char DAT_142c9ed30[];

class TESObjectREFR;

struct MobDialogueFlagResetter {
    void* vtable;
    uint32_t flags;
};

struct ResetDialogueFlagsParam {
    const void* data[3];
};

extern void* DAT_1458cee98;
extern void* pPlayer_f;
extern char* DAT_1458cf080;
extern "C" void ProcessLists_IterateMobs(void* list, MobDialogueFlagResetter* functor);
extern "C" void PlayerCharacter_ResetPlayerGreetFlag(void* player);
extern "C" int32_t ClearSayOnceFlagFunctor_f(TESObjectREFR* ref);

static inline TESObjectREFR** RefArrayBegin(BSTArrayHeapAllocator* allocator, uint32_t* count)
{
    if (*count == 0)
        return 0;
    return static_cast<TESObjectREFR**>(allocator->data);
}

static inline TESObjectREFR** RefArrayEnd(BSTArrayHeapAllocator* allocator, uint32_t* count)
{
    if (*count == 0)
        return 0;
    return static_cast<TESObjectREFR**>(allocator->data) + *count;
}

bool Script_ResetDialogueFlags(ResetDialogueFlagsParam* param, const char* scriptData, TESObjectREFR* apRefObject,
                   TESObjectREFR* apContainer, void* apScript, void* apScriptLocals, float& afReturnValue,
                   uint32_t& auiOffset)
{
    {
        MobDialogueFlagResetter resetter;
        resetter.vtable = &DAT_142c9ed30;
        resetter.flags = 0;
        ProcessLists_IterateMobs(DAT_1458cee98, &resetter);
    }
    PlayerCharacter_ResetPlayerGreetFlag(pPlayer_f);

    BSTArrayHeapAllocator* allocator = reinterpret_cast<BSTArrayHeapAllocator*>(DAT_1458cf080 + 0x7b8);
    uint32_t* count = reinterpret_cast<uint32_t*>(DAT_1458cf080 + 0x7c8);
    TESObjectREFR** it = RefArrayBegin(allocator, count);
    TESObjectREFR** last = RefArrayEnd(allocator, count);
    for (; it != last; ++it) {
        if (*it && ClearSayOnceFlagFunctor_f(*it) == 0)
            break;
    }
    return true;
}
}   // namespace f4m_1405263a0

// @f4 0x140526420
// Script::SetRaceFunction   tesscriptfunctions_console.cpp:16913
namespace f4m_140526430 {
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
class TESForm;
class TESRace;

extern PlayerCharacter* pPlayer_f;  // the player
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;    // a reference whose greeting goes through the dialogue manager

// The reference as an actor (form type 0x41), or NULL.
inline Actor* AsActor(TESObjectREFR* ref)
{
    return reinterpret_cast<const uint8_t*>(ref)[0x1A] == 0x41 ? reinterpret_cast<Actor*>(ref) : NULL;
}

// Whether a form is a race (form type 0x11).
inline bool IsRace(const TESForm* form)
{
    return reinterpret_cast<const uint8_t*>(form)[0x1A] == 0x11;
}

// The form as a race, or NULL.
inline TESRace* AsRace(TESForm* form)
{
    return IsRace(form) ? reinterpret_cast<TESRace*>(form) : NULL;
}

TESForm* TESForm_GetFormByEditorID(const char* editorID);                                    // looks a form up by editor ID
void Actor_SwitchRace(Actor* actor, TESRace* race, bool isSpecialRef, bool unk);   // changes the actor's race
void Actor_Reset3D(Actor* actor, void* unk1, bool unk2, bool unk3, uint32_t unk4);  // refreshes the actor

// src: STRING "SetRace" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Changes the calling actor's (or the player's) race to the race with the given editor ID, trying the name with
// "Race" appended when the name alone is not a race.
bool Cmd_SetRace_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                         TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                         ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char raceName[512];
    raceName[0] = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, raceName)) {
        return false;
    }
    if (!refObject) {
        refObject = reinterpret_cast<TESObjectREFR*>(pPlayer_f);
    }
    if (refObject) {
        Actor* actor = AsActor(refObject);
        if (actor) {
            void* baseObject = *reinterpret_cast<void**>(reinterpret_cast<char*>(actor) + 0xE0);
            TESRace* currentRace = baseObject ? *reinterpret_cast<TESRace**>(static_cast<char*>(baseObject) + 0x1B8) : NULL;
            TESForm* form = TESForm_GetFormByEditorID(raceName);
            if (!form || !IsRace(form)) {
                strcat_s(raceName, sizeof(raceName), "Race");
                form = TESForm_GetFormByEditorID(raceName);
            }
            TESRace* race = form ? AsRace(form) : NULL;
            if (currentRace != race) {
                Actor_SwitchRace(actor, race, reinterpret_cast<TESObjectREFR*>(actor) == TESObjectREFR_pPlayerRefr, true);
                Actor_Reset3D(actor, NULL, false, true, 0);
                return true;
            }
            ConsoleLog* console = DAT_1458e0ae0;
            if (form) {
                console->ConsoleLog_PrintLine("SetRace not called with a race form name.");
                return true;
            }
            console->ConsoleLog_PrintLine("SetRace could not find a matching form.");
            return true;
        }
    }
    DAT_1458e0ae0->ConsoleLog_PrintLine("SetRace requires an actor to function.");
    return true;
}
}   // namespace f4m_140526430

// @f4 0x1405265a0
// Script::ToggleActorMover   tesscriptfunctions_console.cpp:5750
namespace f4m_1405265b0 {
// Always true (a trivial override).
bool Script_ToggleActorMover()
{
    return true;
}
}   // namespace f4m_1405265b0

// @f4 0x1405265b0
// Script::EnableRumbleFunction   tesscriptfunctions_console.cpp:16568
namespace f4m_1405265c0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

void Rumble_SetRumble(bool enable);  // turns controller rumble on or off

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "EnableRumble", opcode 0x24e; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Turns controller rumble on (nonzero) or off (zero).
bool Cmd_EnableRumble_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                              TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                              ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t enable = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &enable)) {
        return false;
    }
    Rumble_SetRumble(enable != 0);
    return true;
}
}   // namespace f4m_1405265c0

// @f4 0x140526620
// Script::ToggleDepthBiasFunction   tesscriptfunctions_console.cpp:12349
namespace f4m_140526630 {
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

extern bool BSShaderManager_bUseDepthBias;  // whether decals are drawn with depth bias

// src: STRING "ToggleDepthBias" (short name "tdb", help "toggles depth bias for decals on or off"), opcode 0x1e4; this is the command's execute function.
// Turns depth bias for decals on or off and reports the new state on the console.
bool Script_ToggleDepthBiasFunction(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    BSShaderManager_bUseDepthBias = !BSShaderManager_bUseDepthBias;
    DAT_1458e0ae0->ConsoleLog_PrintLine("Depth Bias is now %s!", BSShaderManager_bUseDepthBias ? "ON" : "OFF");
    return true;
}
}   // namespace f4m_140526630

// @f4 0x140526670
// Script::ToggleSPURenderBatchFunction   tesscriptfunctions_console.cpp:12487
namespace f4m_140526680 {
// Always true (a trivial override).
bool Script_ToggleSPURenderBatchFunction()
{
    return true;
}
}   // namespace f4m_140526680

// @f4 0x140526680
// Script::ToggleSPUTransformUpdateFunction   tesscriptfunctions_console.cpp:12501
namespace f4m_140526690 {
// Always true (a trivial override).
bool Script_ToggleSPUTransformUpdateFunction()
{
    return true;
}
}   // namespace f4m_140526690

// @f4 0x140526690
// Script::ToggleSPUCullingFunction   tesscriptfunctions_console.cpp:12520
namespace f4m_1405266a0 {
// Always true (a trivial override).
bool Script_ToggleSPUCullingFunction()
{
    return true;
}
}   // namespace f4m_1405266a0

// @f4 0x1405266a0
// Script::ForceRSXCrashFunction   tesscriptfunctions_console.cpp:12682
namespace f4m_1405266b0 {
// Always true (a trivial override).
bool Script_ForceRSXCrashFunction()
{
    return true;
}
}   // namespace f4m_1405266b0

// @f4 0x140526990
// Script::SetEmitterParticleMax   tesscriptfunctions_console.cpp:12706
namespace f4m_1405269a0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

extern uint16_t NiPSysEmitterCtlr_sLimitParticlesS;  // particle limit of a non-master particle system emitter

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetEmitterParticleMax" (help "Sets the maximum number of particles emitted by a non-master particle system emitter"), opcode 0x1ea; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Sets the particle limit; values that do not fit 16 bits are rejected.
bool Cmd_SetEmitterParticleMax_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                       TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                       ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t maxParticles = 0;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &maxParticles) && maxParticles <= 0xFFFF) {
        NiPSysEmitterCtlr_sLimitParticlesS = static_cast<uint16_t>(maxParticles);
        return true;
    }
    return false;
}
}   // namespace f4m_1405269a0

// @f4 0x140526a00
// Script::SetMPSParticleMax   tesscriptfunctions_console.cpp:12733
namespace f4m_140526a10 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

extern uint16_t BSPSysMultiTargetEmitterCtlr_usMaxParticlesPerEmitterS;  // particle limit of a master particle system emitter set

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetMPSParticleMax" (help "Sets the maximum number of particles emitted by master particle system emitter set"), opcode 0x1eb; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Sets the particle limit; values that do not fit 16 bits are rejected.
bool Cmd_SetMPSParticleMax_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t maxParticles = 0;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &maxParticles) && maxParticles <= 0xFFFF) {
        BSPSysMultiTargetEmitterCtlr_usMaxParticlesPerEmitterS = static_cast<uint16_t>(maxParticles);
        return true;
    }
    return false;
}
}   // namespace f4m_140526a10

// @f4 0x140526a70
// Script::SetTaskThreadSleepFunction   tesscriptfunctions_console.cpp:12756
namespace f4m_140526a80 {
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

extern int32_t BSTaskThread_sPauseSleepValue;  // BSTaskThread::sPauseSleepValue, in milliseconds (-1 disables it)

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetTaskThreadSleep" (help "Sets the task thread sleep value (-1 to disable)."), opcode 0x1ec; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Sets BSTaskThread::sPauseSleepValue and reports the new value on the console.
bool Cmd_SetTaskThreadSleep_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                    TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                    ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t milliseconds = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &milliseconds)) {
        return false;
    }
    BSTaskThread_sPauseSleepValue = milliseconds;
    DAT_1458e0ae0->ConsoleLog_PrintLine("BSTaskThread::sPauseSleepValue set to %d ms", milliseconds);
    return true;
}
}   // namespace f4m_140526a80

// @f4 0x140526af0
// Script::SetTaskThreadUpdateSleepFunction   tesscriptfunctions_console.cpp:12782
namespace f4m_140526b00 {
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

extern int32_t BSTaskThread_sUpdateSleepValue;  // BSTaskThread::sUpdateSleepValue, in milliseconds (-1 disables it)

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetTaskThreadUpdateSleep" (help "Sets the task thread update sleep value (-1 to disable)."), opcode 0x1ed; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Sets BSTaskThread::sUpdateSleepValue and reports the new value on the console.
bool Cmd_SetTaskThreadUpdateSleep_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                          TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                          ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t milliseconds = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &milliseconds)) {
        return false;
    }
    BSTaskThread_sUpdateSleepValue = milliseconds;
    DAT_1458e0ae0->ConsoleLog_PrintLine("BSTaskThread::sUpdateSleepValue set to %d ms", milliseconds);
    return true;
}
}   // namespace f4m_140526b00

// @f4 0x140526b70
// Script::CreateSaveDataFunction   tesscriptfunctions_console.cpp:12808
namespace f4m_140526b80 {
// Always true (a trivial override).
bool Script_CreateSaveDataFunction()
{
    return true;
}
}   // namespace f4m_140526b80

// @f4 0x140526b80
// Script::CreateGameDataFunction   tesscriptfunctions_console.cpp:12853
namespace f4m_140526b90 {
// Always true (a trivial override).
bool Script_CreateGameDataFunction()
{
    return true;
}
}   // namespace f4m_140526b90

// @f4 0x140526b90
// Script::LoadFlashMovie   tesscriptfunctions_console.cpp:12896
namespace f4m_140526ba0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "LoadFlashMovie" (help "Loads a Flash movie for the GUI"), opcode 0x1f1; this is the command's execute function,
// named the way the modding community names command handlers (Cmd_<command>_Execute).
// Reads its movie path argument; this build does nothing further with it.
bool Cmd_LoadFlashMovie_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char moviePath[260];
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, moviePath)) {
        return false;
    }
    return true;
}
}   // namespace f4m_140526ba0

// @f4 0x140526c90
// Script::HideMenu   tesscriptfunctions_console.cpp:12954
namespace f4m_140526ca0 {
extern void* DAT_1458d0ac8;
uint8_t Script_ParseParameters(void*, void*, void*, void*, void*, void*, void*, void*, void*);
void* BSFixedString_ctor_2(void*, void*);
void* BSFixedString_dtor(void*);
void* UIMessageQueue_AddMessage(void*, void*, int);

bool Script_HideMenu(void* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5, void* apArg6, void* apArg7, void* apArg8)
{
    int tmp;
    unsigned char tmp2[272];
    unsigned char tmp3[8];
    tmp = 0;
    unsigned char result = Script_ParseParameters(apArg1, apArg2, apArg8, apArg3, apArg4, apArg5, apArg6, tmp2, &tmp);
    if (result == 0)
    {
        return 0;
    }
    int value6;
    void* value7;
    void* value8;
    if (1 == tmp) {
        void* value2 = DAT_1458d0ac8;
        void* result2 = BSFixedString_ctor_2(tmp3, tmp2);
        value7 = result2;
        value6 = 4;
        value8 = value2;
    } else {
        void* value4 = DAT_1458d0ac8;
        void* result3 = BSFixedString_ctor_2(tmp3, tmp2);
        value7 = result3;
        value6 = 3;
        value8 = value4;
    }
    UIMessageQueue_AddMessage(value8, value7, value6);
    BSFixedString_dtor(tmp3);
    return true;
}
}   // namespace f4m_140526ca0

// @f4 0x140526d60
// Script::RunConsoleBatch   tesscriptfunctions_console.cpp:13016
namespace f4m_140526d70 {
struct BinaryStream
{
    virtual void vf0(int);
    virtual bool vf1();
};

struct VMBridge
{
    virtual void vf0(bool);
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(const char*);
};

struct ConsoleData
{
    virtual void vf0(int);
    uint8_t pad8[0x10];
    int m18; // +0x18
    uint8_t pad1c[0xc];
    int m28; // +0x28
    uint8_t pad2c[0x4];
    BinaryStream* m30; // +0x30
};

struct ConsolePtr
{
    ConsoleData* p; // +0x0
};

struct Handle
{
    uint32_t iBits; // +0x0
};

extern int BSUntypedPointerHandle_hNull;
extern void* DAT_1458d0ac8;
extern void* DAT_1458e0ae0;

bool Script_ParseParameters(void*, void*, void*, void*, void*, void*, void*, void*);
BinaryStream* BinaryStreamWithRescan_f(const char*);
int __stdcall BSsprintf_f(char*, size_t, const char*, ...);
void ConsoleLog_PrintLine(void*, const char*, ...);
void Console_CreateConsoleMenu();
VMBridge* Console_GetVMBridge(bool);
void UIMessageDataFactory_CreateT(void*);
extern "C" void BSPointerHandleManagerInterface_CreateHandle(void*, void*);
const BSFixedString& InterfaceStrings_QConsole();
void UIMessageQueue_AddMessage_2(void*, const BSFixedString&, int, void*);

bool Script_RunConsoleBatch(void* apParameters, const char* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    char fileName[260];
    char fileName2[260];
    ConsolePtr pdata;
    Handle handle;

    fileName[0] = 0;
    memset(fileName + 1, 0, sizeof(fileName) - 1);
    if (!Script_ParseParameters(apParameters, (void*)apCompiledParams, &auiOffset, apRefObject, apContainer, apScript, apScriptLocals, fileName))
        return false;
    struct LengthHolder { size_t v; } length;
    length.v = strlen(fileName);
    if (length.v == 0 || fileName[0] == '*')
    {
        VMBridge* vmBridge = Console_GetVMBridge(true);
        if (vmBridge != 0)
        {
            vmBridge->vf0(true);
            vmBridge->vf4("pickbat()");
            vmBridge->vf0(false);
        }
        else
        {
            ConsoleLog_PrintLine(DAT_1458e0ae0, "You must enter a filename.");
        }
        goto tail_p2;
    }
    BinaryStream* stream = BinaryStreamWithRescan_f(fileName);
    if (stream != 0)
    {
        if (stream->vf1())
            goto process;
        stream->vf0(1);
    }
    if (length.v > 4 && _strnicmp(fileName + length.v - 4, ".txt", 4) == 0)
        goto format;
    strcat_s(fileName, sizeof(fileName) - 1 - length.v, ".txt");
    stream = BinaryStreamWithRescan_f(fileName);
    if (stream != 0)
    {
        if (stream->vf1())
            goto process;
        stream->vf0(1);
    }
format:
    BSsprintf_f(fileName2, sizeof(fileName2), "BatchFiles\\%s", fileName);
    stream = BinaryStreamWithRescan_f(fileName2);
process:
    if (stream != 0 && stream->vf1())
    {
        Console_CreateConsoleMenu();
        UIMessageDataFactory_CreateT(&pdata);
        ConsoleData* data = pdata.p;
        data->m30 = stream;
        int handleBits;
        if (apRefObject != 0 && (*(uint32_t*)((uint8_t*)apRefObject + 0x28) & 0x3ff) == 0)
        {
            handleBits = BSUntypedPointerHandle_hNull;
        }
        else
        {
            BSPointerHandleManagerInterface_CreateHandle(&handle, apRefObject);
            handleBits = (int)handle.iBits;
        }
        data->m28 = handleBits;
        data->m18 = 2;
        void* messageQueue = DAT_1458d0ac8;
        UIMessageQueue_AddMessage_2(messageQueue, InterfaceStrings_QConsole(), 0, &pdata);
        if (pdata.p != 0)
            pdata.p->vf0(1);
    }
    else
    {
        ConsoleLog_PrintLine(DAT_1458e0ae0, "Batch file could not be found/opened.");
        if (stream != 0)
            stream->vf0(1);
    }
    tail_p2:
    return true;
}
}   // namespace f4m_140526d70

// @f4 0x140527010
// Script::TestHandleManagerWarnAndKillSDM   tesscriptfunctions_console.cpp:13900
namespace f4m_140527020 {
// Always true (a trivial override).
bool Script_TestHandleManagerWarnAndKillSDM()
{
    return true;
}
}   // namespace f4m_140527020

// @f4 0x140527020
// Script::SetTreeTrunkFlexibility   tesscriptfunctions_console.cpp:13616
namespace f4m_140527030 {
class TESBoundObject { public: virtual ~TESBoundObject(); };
class TESObjectTREE:public TESBoundObject {};
struct ReferenceView {
void* field0;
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
TESBoundObject* base;};
extern void* DAT_1458d0890;
extern void BSTreeManager_SetTreeFlexibility(void*,TESObjectTREE*,float,unsigned);
extern bool Script_ParseParameters(void*,void*,unsigned*,ReferenceView*,void*,void*,void*,...);
// src: F03 command reference; target RTTI TESObjectTREE and TESBoundObject.
bool Script_SetTreeTrunkFlexibility(void* params,void* data,ReferenceView* object,void* containing,void* script,void* events,double* result,unsigned* offset){float value=0;if(!Script_ParseParameters(params,data,offset,object,containing,script,events,&value))return false;if(object){TESObjectTREE* tree=dynamic_cast<TESObjectTREE*>(object->base);if(tree)BSTreeManager_SetTreeFlexibility(DAT_1458d0890,tree,value,0);}return true;}
}   // namespace f4m_140527030

// @f4 0x1405270d0
// Script::SetTreeBranchFlexibility   tesscriptfunctions_console.cpp:13646
namespace f4m_1405270e0 {
class TESBoundObject { public: virtual ~TESBoundObject(); };
class TESObjectTREE:public TESBoundObject {};
struct ReferenceView {
void* field0;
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
TESBoundObject* base;};
extern void* DAT_1458d0890;
extern void BSTreeManager_SetTreeFlexibility(void*,TESObjectTREE*,float,unsigned);
extern bool Script_ParseParameters(void*,void*,unsigned*,ReferenceView*,void*,void*,void*,...);
// src: F03 command reference; target RTTI TESObjectTREE and TESBoundObject.
bool Script_SetTreeBranchFlexibility(void* params,void* data,ReferenceView* object,void* containing,void* script,void* events,double* result,unsigned* offset){float value=0;if(!Script_ParseParameters(params,data,offset,object,containing,script,events,&value))return false;if(object){TESObjectTREE* tree=dynamic_cast<TESObjectTREE*>(object->base);if(tree)BSTreeManager_SetTreeFlexibility(DAT_1458d0890,tree,value,1);}return true;}
}   // namespace f4m_1405270e0

// @f4 0x140527180
// Script::SetTreeBranchAnimationRange   tesscriptfunctions_console.cpp:13675
namespace f4m_140527190 {
// src: RTTI (type descriptors ??_R0?AVTESBoundObject@@@8 and ??_R0?AVTESObjectTREE@@@8)
class TESBoundObject
{
public:
    virtual ~TESBoundObject();
};

class TESObjectTREE : public TESBoundObject
{
};

struct Slots_140527190
{
    char pad[0x1e4];
    uint32_t start;     // 0x1e4
    uint32_t count;     // 0x1e8
    char pad2[0x218 - 0x1ec];
    uint32_t limit;     // 0x218
};

class Owner_140527190
{
public:
    virtual ~Owner_140527190();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual Slots_140527190* GetSlots();
    char pad[0xe0 - 8];
    TESBoundObject* bound;  // 0xe0
};

bool Script_ParseParameters(void* a, void* b, void* c, void* d, void* e, void* f, void* g, uint32_t* x, uint32_t* y);

bool Script_SetTreeBranchAnimationRange(void* a, void* b, Owner_140527190* owner, void* d, void* e, void* f, void* g, void* h)
{
    uint32_t second = 0;
    uint32_t first = 0;
    if (!Script_ParseParameters(a, b, h, owner, d, e, f, &second, &first))
        return false;
    if (owner)
    {
        TESObjectTREE* tree = dynamic_cast<TESObjectTREE*>(owner->bound);
        Slots_140527190* slots = owner->GetSlots();
        if (tree && slots)
        {
            if (second < slots->limit && first + second <= slots->limit)
            {
                slots->start = second;
                slots->count = first;
            }
            else
            {
                slots->start = 0;
                slots->count = slots->limit;
            }
        }
    }
    return true;
}
}   // namespace f4m_140527190

// @f4 0x140527280
// Script::SetTreeLeafFlexibility   tesscriptfunctions_console.cpp:13718
namespace f4m_140527290 {
struct ScriptParameters;
struct Script;
struct ScriptLocals;
struct TreeManager;

class TESBoundObject
{
public:
    virtual ~TESBoundObject();
};

class TESObjectTREE : public TESBoundObject
{
public:
    uint8_t modelData[0xf8];
    float minimumValue;
    float maximumValue;
};

struct TreeInstance
{
    uint8_t instanceData[0x1c4];
    float minimumValue;
    float maximumValue;
};

struct ObjectReference;
struct ReferenceDispatch
{
    void (*referenceMethods[140])();
    TreeInstance* (*getTreeInstance)(ObjectReference* reference);
};

struct ObjectReference
{
    const ReferenceDispatch* dispatch;
    uint8_t referenceData[0xd8];
    TESBoundObject* baseObject;
};

extern TreeManager* DAT_1458d0890;
bool Script_ParseParameters(const ScriptParameters* parameters, const uint8_t* bytecode, uint32_t* offset,
    ObjectReference* subject, ObjectReference* container, Script* script, ScriptLocals* locals, ...);
void BSTreeManager_SetTreeFlexibility(TreeManager* manager, TESObjectTREE* tree, float value, uint32_t setting);

bool Script_SetTreeLeafFlexibility(const ScriptParameters* parameters, const uint8_t* bytecode,
    ObjectReference* subject, ObjectReference* container, Script* script,
    ScriptLocals* locals, float*, uint32_t* offset)
{
    float value = 0.0f;
    const bool parsed = Script_ParseParameters(parameters, bytecode, offset, subject, container, script, locals, &value);
    if (!parsed)
        return parsed;

    if (subject)
    {
        TESObjectTREE* tree = dynamic_cast<TESObjectTREE*>(subject->baseObject);
        TreeInstance* instance = subject->dispatch->getTreeInstance(subject);
        if (tree)
        {
            BSTreeManager_SetTreeFlexibility(DAT_1458d0890, tree, value, 2);
            memcpy(&instance->minimumValue, &tree->minimumValue, sizeof(float));
            memcpy(&instance->maximumValue, &tree->maximumValue, sizeof(float));
        }
    }
    return true;
}
}   // namespace f4m_140527290

// @f4 0x140527360
// Script::SetTreeLeafAmplitude   tesscriptfunctions_console.cpp:13750
namespace f4m_140527370 {
struct Object3
{
    uint8_t pad0[0x1c4];
    float m1c4;
};

struct Object2
{
    uint8_t pad0[0x100];
    float m100;
};

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual Object3* vf140();
    uint8_t pad8[0xd8];
    void* me0;
};

extern char DAT_1436cecb8[];
extern char DAT_1436e5420[];
bool Script_ParseParameters(const void*, const char*, uint32_t&, Object*, Object*, void*, void*, ...);
extern "C" void* __RTDynamicCast(void*, long, void*, void*, int);

bool Script_SetTreeLeafAmplitude(const void* apParameters, const char* apCompiledParams, Object* apRefObject, Object* apContainer, void* apScript, void* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    float fvalue = 0.0f;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &fvalue))
    {
        return false;
    }
    if (apRefObject != nullptr)
    {
        Object2* result2 = (Object2*)__RTDynamicCast(apRefObject->me0, 0, DAT_1436cecb8, DAT_1436e5420, 0);
        Object3* result3 = apRefObject->vf140();
        if (result2 != nullptr && result3 != nullptr)
        {
            result2->m100 = fvalue;
            result3->m1c4 = fvalue;
        }
    }
    return true;
}
}   // namespace f4m_140527370

// @f4 0x140527430
// Script::SetTreeLeafFrequency   tesscriptfunctions_console.cpp:13784
namespace f4m_140527440 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class NiAVObject;

class TESBoundObject : public TESForm {};

class TESObjectTREE : public TESBoundObject {};

class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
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
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    virtual void Unk_48();
    virtual void Unk_49();
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void Unk_4F();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual void Unk_57();
    virtual void Unk_58();
    virtual void Unk_59();
    virtual void Unk_5A();
    virtual void Unk_5B();
    virtual void Unk_5C();
    virtual void Unk_5D();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void Unk_60();
    virtual void Unk_61();
    virtual void Unk_62();
    virtual void Unk_63();
    virtual void Unk_64();
    virtual void Unk_65();
    virtual void Unk_66();
    virtual void Unk_67();
    virtual void Unk_68();
    virtual void Unk_69();
    virtual void Unk_6A();
    virtual void Unk_6B();
    virtual void Unk_6C();
    virtual void Unk_6D();
    virtual void Unk_6E();
    virtual void Unk_6F();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void Unk_72();
    virtual void Unk_73();
    virtual void Unk_74();
    virtual void Unk_75();
    virtual void Unk_76();
    virtual void Unk_77();
    virtual void Unk_78();
    virtual void Unk_79();
    virtual void Unk_7A();
    virtual void Unk_7B();
    virtual void Unk_7C();
    virtual void Unk_7D();
    virtual void Unk_7E();
    virtual void Unk_7F();
    virtual void Unk_80();
    virtual void Unk_81();
    virtual void Unk_82();
    virtual void Unk_83();
    virtual void Unk_84();
    virtual void Unk_85();
    virtual void Unk_86();
    virtual void Unk_87();
    virtual void Unk_88();
    virtual void Unk_89();
    virtual void Unk_8A();
    virtual void Unk_8B();
    virtual NiAVObject* Unk_8C();

    TESBoundObject* GetBaseObject() const { return *reinterpret_cast<TESBoundObject* const*>(reinterpret_cast<const uint8_t*>(this) + 0xe0); }
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t* opcodeOffsetPtr, TESObjectREFR* thisObj,
                   TESObjectREFR* containingObj, Script* script, ScriptLocals* locals, ...);

// Sets the leaf frequency of the reference's tree form and of its loaded 3D.
bool Cmd_SetTreeLeafFrequency_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
                                      TESObjectREFR* containingObj, Script* script, ScriptLocals* locals, float& result,
                                      uint32_t& opcodeOffsetPtr)  // src: STRING "SetTreeLeafFrequency"
{
    float frequency = 0.0f;
    if (!Script_ParseParameters(paramInfo, scriptData, &opcodeOffsetPtr, thisObj, containingObj, script, locals, &frequency))
        return false;
    if (thisObj) {
        TESObjectTREE* tree = dynamic_cast<TESObjectTREE*>(thisObj->GetBaseObject());
        NiAVObject* node = thisObj->Unk_8C();
        if (tree && node) {
            *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(tree) + 0x104) = frequency;
            *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(node) + 0x1c8) = frequency;
        }
    }
    return true;
}
}   // namespace f4m_140527440

// @f4 0x140527500
// Script::SetTreeWindDirection   tesscriptfunctions_console.cpp:13818
namespace f4m_140527510 {
struct ScriptParameter;
struct ObjectReference;
struct Script;
struct ScriptEventList;

struct TreeTuningRange
{
    float minimum;
    float maximum;
};

struct TreeManager
{
    TreeTuningRange& TuningRange()
    {
        return *reinterpret_cast<TreeTuningRange*>(
            reinterpret_cast<unsigned char*>(this) + 0x70);
    }
};

extern TreeManager* DAT_1458d0890;

bool Script_ParseParameters(const ScriptParameter* parameters, const uint8_t* bytecode,
    uint32_t* opcodeOffset, ObjectReference* subject, ObjectReference* owner,
    Script* script, ScriptEventList* events, ...);

bool Script_SetTreeWindDirection(const ScriptParameter* parameters, const uint8_t* bytecode,
    ObjectReference* subject, ObjectReference* owner, Script* script,
    ScriptEventList* events, double*, uint32_t* opcodeOffset)
{
    float maximum;
    float minimum;
    minimum = 0.0f;
    maximum = 0.0f;

    const bool parsed = Script_ParseParameters(parameters, bytecode, opcodeOffset, subject,
        owner, script, events, &minimum, &maximum);
    if (!parsed)
        return parsed;

    TreeTuningRange range = {minimum, maximum};
    DAT_1458d0890->TuningRange() = range;
    return true;
}
}   // namespace f4m_140527510

// @f4 0x1405275a0
// Script::SetTreeWindMagnitude   tesscriptfunctions_console.cpp:13844
namespace f4m_1405275b0 {
struct ScriptParameter;
struct ObjectReference;
struct Script;
struct ScriptEventList;
struct TreeManager;

extern TreeManager* DAT_1458d0890;

bool Script_ParseParameters(const ScriptParameter* parameters, const uint8_t* bytecode,
    uint32_t* opcodeOffset, ObjectReference* subject, ObjectReference* owner,
    Script* script, ScriptEventList* events, ...);
void BSTreeManager_SetWindMagnitude(TreeManager* manager, float value);

bool Script_SetTreeWindMagnitude(const ScriptParameter* parameters, const uint8_t* bytecode,
    ObjectReference* subject, ObjectReference* owner, Script* script,
    ScriptEventList* events, double* result, uint32_t* opcodeOffset)
{
    float value = 0.0f;
    const bool parsed = Script_ParseParameters(parameters, bytecode, opcodeOffset, subject,
        owner, script, events, &value);
    if (!parsed)
        return parsed;

    BSTreeManager_SetWindMagnitude(DAT_1458d0890, value);
    return true;
}
}   // namespace f4m_1405275b0

// @f4 0x140527610
// Script::RegisterPrefix   tesscriptfunctions_console.cpp:13867
namespace f4m_140527620 {
extern char DAT_142c5bef8[];

bool Script_ParseParameters(void* context, void* source, void* data, void* tag,
                   void* arg5, void* arg6, void* arg7, char* output);
void BSResource_RegisterPrefix(char* destination, const char* suffix, uint32_t flags);

bool Script_RegisterPrefix(void* context, void* source, void* data, void* tag,
                   void* arg5, void* arg6, void* unused, void* data8)
{
    char path[0x200] = {0};

    bool succeeded = Script_ParseParameters(context, source, data8, data, tag, arg5, arg6, path);
    if (succeeded == true) {
        size_t length = strlen(path);
        if (length != 0 && length < 260) {
            if (path[length - 1] != '\\') {
                path[length] = '\\';
                path[length + 1] = '\0';
            }
            BSResource_RegisterPrefix(path, DAT_142c5bef8, 0);
        }
    }
    return succeeded;
}
}   // namespace f4m_140527620

// @f4 0x1405278c0
// Script::DisplayGraphVariable   tesscriptfunctions_console.cpp:14125
namespace f4m_1405278d0 {
// Always false (a trivial override).
bool Script_DisplayGraphVariable()
{
    return false;
}
}   // namespace f4m_1405278d0

// @f4 0x1405278d0
// Script::ToggleGUIOverlay   tesscriptfunctions_console.cpp:14170
namespace f4m_1405278e0 {
// Always true (a trivial override).
bool Script_ToggleGUIOverlay()
{
    return true;
}
}   // namespace f4m_1405278e0

// @f4 0x1405278e0
// Script::ToggleCellInfo   tesscriptfunctions_console.cpp:14235
namespace f4m_1405278f0 {
// Always true (a trivial override).
bool Script_ToggleCellInfo()
{
    return true;
}
}   // namespace f4m_1405278f0

// @f4 0x1405278f0
// Script::ToggleTextures   tesscriptfunctions_console.cpp:14250
namespace f4m_140527900 {
// Always true (a trivial override).
bool Script_ToggleTextures()
{
    return true;
}
}   // namespace f4m_140527900

// @f4 0x140527900
// Script::ToggleActorsOverlay   tesscriptfunctions_console.cpp:14265
namespace f4m_140527910 {
// Always true (a trivial override).
bool Script_ToggleActorsOverlay()
{
    return true;
}
}   // namespace f4m_140527910

// @f4 0x140527910
// Script::ToggleQuestOverlay   tesscriptfunctions_console.cpp:14280
namespace f4m_140527920 {
// Always true (a trivial override).
bool Script_ToggleQuestOverlay()
{
    return true;
}
}   // namespace f4m_140527920

// @f4 0x140527920
// Script::ToggleParticlesOverlay   tesscriptfunctions_console.cpp:14295
namespace f4m_140527930 {
// Always true (a trivial override).
bool Script_ToggleParticlesOverlay()
{
    return true;
}
}   // namespace f4m_140527930

// @f4 0x140527930
// Script::ToggleTiming   tesscriptfunctions_console.cpp:14310
namespace f4m_140527940 {
// Always true (a trivial override).
bool Script_ToggleTiming()
{
    return true;
}
}   // namespace f4m_140527940

// @f4 0x140527940
// Script::TogglePolygons   tesscriptfunctions_console.cpp:14325
namespace f4m_140527950 {
// Always true (a trivial override).
bool Script_TogglePolygons()
{
    return true;
}
}   // namespace f4m_140527950

// @f4 0x140527950
// Script::ToggleMemory   tesscriptfunctions_console.cpp:14340
namespace f4m_140527960 {
// Always true (a trivial override).
bool Script_ToggleMemory()
{
    return true;
}
}   // namespace f4m_140527960

// @f4 0x140527960
// Script::FileStreamerStats   tesscriptfunctions_console.cpp:14355
namespace f4m_140527970 {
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

// Reads the file streamer's cache counters: hits, misses, pinned hits and pinned misses.
void BSSystemFileStreamer_QueryHitMissStats(uint64_t* hits, uint64_t* misses, uint64_t* pinnedHits, uint64_t* pinnedMisses);

// src: STRING "FileStreamerStats" (short name "fsstats", help "File streamer stats"), opcode 0x22c; this is the
// command's execute function, named the way the modding community names command handlers (Cmd_<command>_Execute).
// Prints the file streamer's cache hit and miss counts.
bool Cmd_FileStreamerStats_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint64_t hits = 0;
    uint64_t misses = 0;
    uint64_t pinnedHits = 0;
    uint64_t pinnedMisses = 0;
    BSSystemFileStreamer_QueryHitMissStats(&hits, &misses, &pinnedHits, &pinnedMisses);
    DAT_1458e0ae0->ConsoleLog_PrintLine("Hit/Miss: %I64u/ %I64u", hits, misses);
    DAT_1458e0ae0->ConsoleLog_PrintLine("Pin Hit/Miss: %I64u/ %I64u", pinnedHits, pinnedMisses);
    return true;
}
}   // namespace f4m_140527970

// @f4 0x1405279e0
// Script::SetGraphicMemoryHysteresis   tesscriptfunctions_console.cpp:14439
namespace f4m_1405279f0 {
extern void* DAT_1458e0ae0;
extern const char DAT_142c9f3f8[];
void ConsoleLog_PrintLine(void*, const char*);

bool Script_SetGraphicMemoryHysteresis()
{
    ConsoleLog_PrintLine(DAT_1458e0ae0, DAT_142c9f3f8);
    return true;
}
}   // namespace f4m_1405279f0

// @f4 0x140527a10
// Script::AllocateGraphicMemory   tesscriptfunctions_console.cpp:14503
namespace f4m_140527a20 {
extern void* DAT_1458e0ae0;
extern const char DAT_142c9f3f8[];
void ConsoleLog_PrintLine(void*, const char*);

bool Script_AllocateGraphicMemory()
{
    ConsoleLog_PrintLine(DAT_1458e0ae0, DAT_142c9f3f8);
    return true;
}
}   // namespace f4m_140527a20

// @f4 0x140527a40
// Script::ToggleWarningsOverlay   tesscriptfunctions_console.cpp:14614
namespace f4m_140527a50 {
// Always true (a trivial override).
bool Script_ToggleWarningsOverlay()
{
    return true;
}
}   // namespace f4m_140527a50

// @f4 0x140527a50
// Script::ToggleControlsOverlay   tesscriptfunctions_console.cpp:14629
namespace f4m_140527a60 {
// Always true (a trivial override).
bool Script_ToggleControlsOverlay()
{
    return true;
}
}   // namespace f4m_140527a60

// @f4 0x140527a60
// Script::ModifyGUIOverlay   tesscriptfunctions_console.cpp:14639
namespace f4m_140527a70 {
// Always true (a trivial override).
bool Script_ModifyGUIOverlay()
{
    return true;
}
}   // namespace f4m_140527a70

// @f4 0x140527a70
// Script::AddCustomOverlay   tesscriptfunctions_console.cpp:14706
namespace f4m_140527a80 {
// Always true (a trivial override).
bool Script_AddCustomOverlay()
{
    return true;
}
}   // namespace f4m_140527a80

// @f4 0x140527a80
// Script::SetCustomOverlayForm   tesscriptfunctions_console.cpp:14767
namespace f4m_140527a90 {
// Always true (a trivial override).
bool Script_SetCustomOverlayForm()
{
    return true;
}
}   // namespace f4m_140527a90

// @f4 0x140527a90
// Script::CloseCustomOverlay   tesscriptfunctions_console.cpp:14816
namespace f4m_140527aa0 {
// Always true (a trivial override).
bool Script_CloseCustomOverlay()
{
    return true;
}
}   // namespace f4m_140527aa0

// @f4 0x140527aa0
// Script::SetActionCompleteConsoleFunction   tesscriptfunctions_console.cpp:14836
namespace f4m_140527ab0 {
// Always true (a trivial override).
bool Script_SetActionCompleteConsoleFunction()
{
    return true;
}
}   // namespace f4m_140527ab0

// @f4 0x140527ab0
// Script::SetConsoleScopeQuestConsoleFunction   tesscriptfunctions_console.cpp:14877
namespace f4m_140527ac0 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;
class TESQuest : public TESForm {};

extern __declspec(thread) bool Script_m_bSystemOutput;   // the calling thread's "console output enabled" flag

class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};
extern ConsoleLog* DAT_1458e0ae0;   // ConsoleLog::pinstanceS

class Console
{
public:
    static void SetScopeQuest(TESQuest* apQuest);
};

class Script : public TESForm
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool SetConsoleScopeQuestConsoleFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// Console command: makes the given quest (or none) the console's scope quest and reports it.
// src: PC_PDB_2019 0x140527ac0
bool Script::SetConsoleScopeQuestConsoleFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    bool bResult = false;
    TESQuest* pquest = 0;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pquest))
    {
        Console::SetScopeQuest(pquest);
        bResult = true;
        if (Script_m_bSystemOutput)
        {
            if (pquest)
            {
                ConsoleLog* pLog = DAT_1458e0ae0;
                uint32_t uiFormID = pquest->iFormID;
                pLog->PrintLine("Console Scope Quest >> %s (%08X)", pquest->GetFormEditorID(), uiFormID);
            }
            else
            {
                DAT_1458e0ae0->PrintLine("Console Scope Quest >> EMPTY");
            }
        }
    }
    return bResult;
}
}   // namespace f4m_140527ac0

// @f4 0x140527ba0
// Script::GetDistanceFromActorsPath   tesscriptfunctions_console.cpp:14919
namespace f4m_140527bb0 {
struct SCRIPT_PARAMETER;
class ScriptLocals;
class Actor;

class BSPathingLocation
{
public:
    BSPathingLocation();
    ~BSPathingLocation() throw();
    char pad00[0x38];
};

// The closest approach of a point to an actor's current path.
struct DistanceFromPointToPathInfo
{
    NiPoint3 kClosestPoint;
    float fDistance;
    float fPathLength;
    float fDistanceFromStart;
    float fDistanceToGoal;
};

class Actor : public TESObjectREFR
{
public:
    bool ComputeDistanceFromPathAndGoal(const BSPathingLocation& arLocation, DistanceFromPointToPathInfo& arInfo) const throw();
};

class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const TESObjectREFR* apRef) throw();
};

class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};

extern const NiPoint3 NiPoint3_INFINITY_POINT3;   // NiPoint3::ZERO
extern Pathing* DAT_1458cd038;         // Pathing::pinstanceS
extern ConsoleLog* DAT_1458e0ae0;      // ConsoleLog::pinstanceS
extern const char DAT_142c9f460[];     // "... %s (%08X) ... %s (%08X)" header line
extern const char DAT_142c9f4e8[];     // distance from start line
extern const char DAT_142c9f520[];     // distance to goal line
extern const char DAT_142c9f560[];     // "no path" line
extern const char DAT_142c9f5a8[];     // "not an actor" line
extern const char DAT_142c9f498[];     // DAT_142c9f498
extern const char DAT_142c9f4c0[];     // DAT_142c9f4c0
extern const char DAT_142c9f5e8[];     // DAT_142c9f5e8

class Script : public TESForm
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool GetDistanceFromActorsPath(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// Console command: prints how far the reference is from the target actor's current path, and where on the path.
// src: PC_PDB_2019 0x140527bb0
bool Script::GetDistanceFromActorsPath(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    TESObjectREFR* ptargetRef = 0;
    bool bResult = false;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &ptargetRef))
    {
        TESObjectREFR* pTarget = ptargetRef;
        Actor* pActor = 0;
        if (pTarget)
            pActor = pTarget->cFormType == 0x41 ? static_cast<Actor*>(pTarget) : 0;
        if (!pActor)
        {
            DAT_1458e0ae0->PrintLine(DAT_142c9f5a8);
        }
        else
        {
            DistanceFromPointToPathInfo info;
            info.kClosestPoint.x = NiPoint3_INFINITY_POINT3.x;
            info.kClosestPoint.y = NiPoint3_INFINITY_POINT3.y;
            info.kClosestPoint.z = NiPoint3_INFINITY_POINT3.z;
            info.fDistance = 3.4028234663852886e+38f;
            info.fPathLength = 3.4028234663852886e+38f;
            info.fDistanceFromStart = 3.4028234663852886e+38f;
            info.fDistanceToGoal = 3.4028234663852886e+38f;
            bool bFound = static_cast<Actor*>(pTarget)->ComputeDistanceFromPathAndGoal(DAT_1458cd038->MakePathingLocation(apRefObject), info);
            if (bFound)
            {
                ConsoleLog* pLog = DAT_1458e0ae0;
                unsigned int uiRefID = apRefObject->iFormID;
                unsigned int uiActorID = pTarget->iFormID;
                const char* pActorName = pTarget->GetFormEditorID();
                pLog->PrintLine(DAT_142c9f460, apRefObject->GetFormEditorID(), uiRefID, pActorName, uiActorID);
                DAT_1458e0ae0->PrintLine(DAT_142c9f498, (double)info.fDistance);
                DAT_1458e0ae0->PrintLine(DAT_142c9f4c0, (double)info.kClosestPoint.x, (double)info.kClosestPoint.y, (double)info.kClosestPoint.z);
                DAT_1458e0ae0->PrintLine(DAT_142c9f4e8, (double)info.fDistanceFromStart);
                DAT_1458e0ae0->PrintLine(DAT_142c9f520, (double)info.fDistanceToGoal);
                bResult = true;
            }
            else
            {
                ConsoleLog* pLog = DAT_1458e0ae0;
                pLog->PrintLine(DAT_142c9f560, pTarget->GetFormEditorID());
            }
        }
    }
    else
    {
        DAT_1458e0ae0->PrintLine(DAT_142c9f5e8);
    }
    return bResult;
}
}   // namespace f4m_140527bb0

// @f4 0x140527e50
// Script::ClearConsole   tesscriptfunctions_console.cpp:14990
namespace f4m_140527e60 {
// Always true (a trivial override).
bool Script_ClearConsole()
{
    return true;
}
}   // namespace f4m_140527e60

// @f4 0x140527e60
// Script::ToggleMarkers   tesscriptfunctions_console.cpp:15005
namespace f4m_140527e70 {
// Always true (a trivial override).
bool Script_ToggleMarkers()
{
    return true;
}
}   // namespace f4m_140527e70

// @f4 0x140527e70
// Script::KillAllProjectilesFunction   tesscriptfunctions_console.cpp:15020
namespace f4m_140527e80 {
// Always true (a trivial override).
bool Script_KillAllProjectilesFunction()
{
    return true;
}
}   // namespace f4m_140527e80

// @f4 0x140527e80
// Script::PlayTerrainEffect   tesscriptfunctions_console.cpp:15060
namespace f4m_140527e90 {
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

class MemoryManager;
class ProcessLists;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed
extern ProcessLists* DAT_1458cee98;  // the process lists, which play effect shaders and art on references

// A terrain effect as used here: slot 0 is its scalar deleting destructor, slot 58 (vtable offset 0x1D0) sets it up
// from a model name at a target.
class BSTerrainEffectVirtuals58 {
public:
    virtual void DeleteThis(uint32_t flags);  // 0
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
    virtual bool Initialize(const char* modelName, void* target, void* unk);  // 58
};

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // allocates from the heap
BSTerrainEffectVirtuals58* BSTerrainEffect_ctor(void* memory);                                    // constructs a terrain effect
void* TESObjectREFR_GetHandle(TESObjectREFR* ref, void* out);                                        // the reference's target data
void ProcessLists_AddTempEffect(ProcessLists* processLists, BSTerrainEffectVirtuals58* effect);         // starts a temporary effect

// src: STRING "PlayTerrainEffect" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Creates a terrain effect from the given model at the calling reference and starts it; returns whether the argument
// parsed.
bool Cmd_PlayTerrainEffect_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char modelName[512];
    const bool parsed = Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals,
                                      modelName);
    if (parsed) {
        if (refObject) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xB8, 0, false);
            BSTerrainEffectVirtuals58* effect = memory ? BSTerrainEffect_ctor(memory) : NULL;
            void* target;
            if (effect->Initialize(modelName, TESObjectREFR_GetHandle(refObject, &target), NULL)) {
                ProcessLists_AddTempEffect(DAT_1458cee98, effect);
            } else {
                effect->DeleteThis(1);
                DAT_1458e0ae0->ConsoleLog_PrintLine("Failed to initialize terrain effect (Incorrect model name? Use <model>.nif)");
            }
        } else {
            DAT_1458e0ae0->ConsoleLog_PrintLine("No reference selected to play terrain effect at.");
        }
    }
    return parsed;
}
}   // namespace f4m_140527e90

// @f4 0x140527fd0
// Script::SetFormKnown   tesscriptfunctions_console.cpp:16767
namespace f4m_140527fe0 {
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

class TESForm;

TESForm* TESForm_GetFormByNumericID(uint32_t formID);        // looks a form up by its id
TESForm* TESForm_GetFormByEditorID(const char* editorID);   // looks a form up by its editor id
void TESForm_SetKnownFlag(TESForm* form, bool known);  // sets the form's known flag

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetFormKnown" (help "Sets the known flag on a form"), opcode 0x253; this is the command's execute
// function, named the way the modding community names command handlers (Cmd_<command>_Execute).
// Marks the form, given by numeric id or editor id, as known or not known and reports it.
bool Cmd_SetFormKnown_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                              TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                              uint32_t& offset)
{
    char name[512] = "";
    int32_t known = 0;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, name, &known)) {
        uint32_t formID = 0;
        sscanf_s(name, "%u", &formID);
        TESForm* form = formID ? TESForm_GetFormByNumericID(formID) : TESForm_GetFormByEditorID(name);
        if (form) {
            TESForm_SetKnownFlag(form, known != 0);
            DAT_1458e0ae0->ConsoleLog_PrintLine("Form %s set to %s", name, !known ? "not known" : "known");
        } else {
            DAT_1458e0ae0->ConsoleLog_PrintLine("Form %s not found", name);
        }
    }
    return true;
}
}   // namespace f4m_140527fe0

// @f4 0x140528120
// Script::SetDebugQuest   tesscriptfunctions_console.cpp:16813
namespace f4m_140528130 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESQuest;


// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetDebugQuest" (help "Sets the quest to be the only one startable for its event type."), opcode 0x254; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Reads its quest, integer and state arguments; this build does nothing further with them.
bool Cmd_SetDebugQuest_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESQuest* quest = NULL;
    int32_t value = 0;
    int32_t state = 0;
    Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &quest, &value, &state);
    return true;
}
}   // namespace f4m_140528130

// @f4 0x140528190
// Script::SetQuestAliasLogging   tesscriptfunctions_console.cpp:16875
namespace f4m_1405281a0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESQuest;


// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetQuestAliasLogging" (short name "sqal", help "Turns alias logging on/off for a quest."), opcode 0x255; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Reads its quest and on/off arguments; this build does nothing further with them.
bool Cmd_SetQuestAliasLogging_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                      TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                      ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESQuest* quest = NULL;
    int32_t enable = 0;
    Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &quest, &enable);
    return true;
}
}   // namespace f4m_1405281a0

// @f4 0x1405281f0
// Script::ShowNodes   tesscriptfunctions_console.cpp:15104
namespace f4m_140528200 {
// Always true (a trivial override).
bool Script_ShowNodes()
{
    return true;
}
}   // namespace f4m_140528200

// @f4 0x140528200
// Script::ShowBones   tesscriptfunctions_console.cpp:15171
namespace f4m_140528210 {
// Always true (a trivial override).
bool Script_ShowBones()
{
    return true;
}
}   // namespace f4m_140528210

// @f4 0x140529070
// Script::SaveHavokSnapshot   tesscriptfunctions_console.cpp:15469
namespace f4m_140529080 {
// Always false (a trivial override).
bool Script_SaveHavokSnapshot()
{
    return false;
}
}   // namespace f4m_140529080

// @f4 0x140529080
// Script::SetNPCWeight   tesscriptfunctions_console.cpp:15526
namespace f4m_140529090 {
struct SCRIPT_PARAMETER;
class ScriptLocals;
class TESNPC;

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(const NiPoint3 &a) : x(a.x), y(a.y), z(a.z) {}
};

class Actor : public TESObjectREFR {
public:
  TESNPC *GetNPC() const throw();
  void Reset3D(bool abReloadAll, unsigned int auiAdditionalFlags, bool abQueueReset,
               unsigned int auiExcludeFlags) throw();
};

class TESNPC {
public:
  static const NiPoint3 &QDefaultMorphWeight() throw();
  static void ConvertFloatToMorphWeight(float afWeight, NiPoint3 &arkWeight) throw();
  void SetMorphWeight(const NiPoint3 &arkWeight) throw();
};

class ConsoleLog {
public:
  void PrintLine(const char *apFormat, ...) throw();
};
extern ConsoleLog *DAT_1458e0ae0;

namespace SettingHandlerMap {
void SettingUpdated(const Setting &arSetting) throw();
}

template <class Collection> struct SettingLookup : SettingT<Collection> {
  static Setting *Find(const char *key) {
    SettingT<Collection>::InitCollection();
    return SettingT<Collection>::pCollection->GetPtr(key);
  }
};

// The setting's bool value, read through an inline accessor as the game's Setting getter does.
static inline bool QBool(const Setting &arSetting) { return arSetting.uValue.b; }

class Script {
public:
  static bool ParseParameters(const SCRIPT_PARAMETER *, const char *, unsigned int &, TESObjectREFR *,
                              TESObjectREFR *, Script *, ScriptLocals *, ...) throw();
  static bool SetNPCWeight(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                           TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                           ScriptLocals *apScriptLocals, float &arfReturnValue, unsigned int &aruiOffset);
};

// src: PC_PDB_2019 0x140529090
bool Script::SetNPCWeight(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                          TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                          ScriptLocals *apScriptLocals, float &arfReturnValue, unsigned int &aruiOffset) {
  float fweight = 0.0f;
  if (ParseParameters(apParameters, apCompiledParams, aruiOffset, apRefObject, apContainer, apScript,
                       apScriptLocals, &fweight)) {
    Actor *pActor = apRefObject->cFormType == 0x41 ? static_cast<Actor *>(apRefObject) : 0;
    if (pActor) {
      TESNPC *pNPC = pActor->GetNPC();
      if (pNPC) {
        Setting *pSetting = SettingLookup<INISettingCollection>::Find("bUseFaceGenPreprocessedHeads:General");
        bool bOld = pSetting ? QBool(*pSetting) : false;
        if (pSetting) {
          pSetting->uValue.b = false;
          SettingHandlerMap::SettingUpdated(*pSetting);
        }
        NiPoint3 kweight = TESNPC::QDefaultMorphWeight();
        TESNPC::ConvertFloatToMorphWeight(fweight, kweight);
        pNPC->SetMorphWeight(kweight);
        pActor->Reset3D(true, 0, true, 0);
        if (pSetting) {
          pSetting->uValue.b = bOld;
          SettingHandlerMap::SettingUpdated(*pSetting);
        }
        return true;
      }
      return false;
    }
    return false;
  }
  DAT_1458e0ae0->PrintLine("Could not parse parameters");
  return false;
}
}   // namespace f4m_140529090

// @f4 0x140529220
// Script::ShowClosestLocationForSphere   tesscriptfunctions_console.cpp:15585
namespace f4m_140529230 {
// Always false (a trivial override).
bool Script_ShowClosestLocationForSphere()
{
    return false;
}
}   // namespace f4m_140529230

// @f4 0x140529230
// Script::PrintShaderMacros   tesscriptfunctions_console.cpp:15662
namespace f4m_140529240 {
// Always false (a trivial override).
bool Script_PrintShaderMacros()
{
    return false;
}
}   // namespace f4m_140529240

// @f4 0x140529240
// Script::ToggleAudioOverlay   tesscriptfunctions_console.cpp:15735
namespace f4m_140529250 {
// Always true (a trivial override).
bool Script_ToggleAudioOverlay()
{
    return true;
}
}   // namespace f4m_140529250

// @f4 0x140529250
// Script::TogglePapyrusLog   tesscriptfunctions_console.cpp:15876
namespace f4m_140529260 {
// Always true (a trivial override).
bool Script_TogglePapyrusLog()
{
    return true;
}
}   // namespace f4m_140529260

// @f4 0x140529260
// Script::DumpPapyrusStacks   tesscriptfunctions_console.cpp:15891
namespace f4m_140529270 {
extern void* DAT_1458d3308;

void GameVM_DumpRunningStacksToLog(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool Script_DumpPapyrusStacks(void* context, void* const& item)
{
    GameVM_DumpRunningStacksToLog(DAT_1458d3308, item);
    return true;
}
}   // namespace f4m_140529270

// @f4 0x140529280
// Script::DumpPapyrusTimers   tesscriptfunctions_console.cpp:15906
namespace f4m_140529290 {
extern void* DAT_1459da230;

void GameScript_TimerEventHandler_DumpTimerInfoToLog(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool Script_DumpPapyrusTimers(void* context, void* const& item)
{
    GameScript_TimerEventHandler_DumpTimerInfoToLog(DAT_1459da230, item);
    return true;
}
}   // namespace f4m_140529290

// @f4 0x1405292a0
// Script::DumpPapyrusLOSEvents   tesscriptfunctions_console.cpp:15921
namespace f4m_1405292b0 {
extern void* DAT_1459da228;

void GameScript_LOSEventHandler_DumpLOSInfoToLog(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool Script_DumpPapyrusLOSEvents(void* context, void* const& item)
{
    GameScript_LOSEventHandler_DumpLOSInfoToLog(DAT_1459da228, item);
    return true;
}
}   // namespace f4m_1405292b0

// @f4 0x1405292c0
// Script::DumpPapyrusDistanceEvents   tesscriptfunctions_console.cpp:15936
namespace f4m_1405292d0 {
extern void* DAT_1459da220;

void GameScript_DistanceEventHandler_DumpDistanceInfoToLog(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool Script_DumpPapyrusDistanceEvents(void* context, void* const& item)
{
    GameScript_DistanceEventHandler_DumpDistanceInfoToLog(DAT_1459da220, item);
    return true;
}
}   // namespace f4m_1405292d0

// @f4 0x1405292e0
// Script::DumpPapyrusPersistenceInfo   tesscriptfunctions_console.cpp:15960
namespace f4m_1405292f0 {
/* Console command handler: resolves an object argument (an input enable layer
   "IEL:<id>", a raw handle "RAW:<hex form id>", or a form name) to a Papyrus
   object handle and dumps its persistence info. */

struct TESObjectREFR; // src: PDB 1.10.155
struct Script; // src: PDB 1.10.155
struct ScriptLocals; // src: PDB 1.10.155
struct SCRIPT_PARAMETER; // src: PDB 1.10.155

struct TESForm;

// GameScript::HandlePolicy, embedded in the game VM at +0x1e0 // src: RTTI
class ScriptHandlePolicy
{
public:
    virtual ~ScriptHandlePolicy();
    virtual bool IsType(unsigned int auiType, unsigned __int64 aHandle);
    virtual bool IsHandleObjectAvailable(unsigned __int64 aHandle);
    virtual bool IsHandleLoaded(unsigned __int64 aHandle);
    virtual bool HandleIsType(unsigned int auiType, unsigned __int64 aHandle);
    virtual unsigned __int64 EmptyHandle();
    virtual unsigned __int64 GetInvalidHandle();
    virtual unsigned __int64 GetHandleForObject(unsigned int auiType, const void *apObject);
};

extern char *DAT_1458d3308; // game VM
extern __int64 DAT_1458e0ae0; // console log

char __fastcall Script_ParseParameters(const SCRIPT_PARAMETER *apParameters,
                             const char *apCompiledParams,
                             unsigned int *aOffset,
                             TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer,
                             Script *apScript,
                             ScriptLocals *apScriptLocals,
                             char *outBuffer);

unsigned __int64 __fastcall GameScript_HandlePolicy_GetHandleForInputEnableLayerID(int inputEnableLayerID);
unsigned __int64 __fastcall GameScript_HandlePolicy_GetHandleForFormID(unsigned __int64 aFormID);
void __fastcall GameVM_DumpPersistenceInformationToLog(char *pGameVM, unsigned __int64 handle);
void __fastcall ConsoleLog_PrintLine(__int64 pConsoleLog, const char *format, ...);
char __fastcall CalculateFormFromString_f(char *str, Script *apScript, ScriptLocals *apScriptLocals, char **outForm);
char *__fastcall BSstristr_f(const char *haystack, const char *needle);

char __fastcall Script_DumpPapyrusPersistenceInfo(const SCRIPT_PARAMETER *apParameters,
                             const char *apCompiledParams,
                             TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer,
                             Script *apScript,
                             ScriptLocals *apScriptLocals,
                             float *arReturnValue,
                             unsigned int *aOffset)
{
    char objectName[512] = { 0 };

    if (Script_ParseParameters(apParameters, apCompiledParams, aOffset, apRefObject, apContainer, apScript, apScriptLocals, objectName))
    {
        ScriptHandlePolicy *pPolicy = (ScriptHandlePolicy *)(DAT_1458d3308 + 0x1e0);
        unsigned __int64 handle = pPolicy->GetInvalidHandle();

        if (objectName[0] != 0 || apRefObject == 0)
        {
            if (BSstristr_f(objectName, "IEL:") == objectName)
            {
                handle = GameScript_HandlePolicy_GetHandleForInputEnableLayerID(atoi(&objectName[4]));
            }
            else
            {
                char *pForm = 0;
                if (BSstristr_f(objectName, "RAW:") == objectName)
                {
                    pForm = 0;
                    handle = GameScript_HandlePolicy_GetHandleForFormID((unsigned int)_strtoui64(&objectName[4], &pForm, 16));
                }
                else if (CalculateFormFromString_f(objectName, apScript, apScriptLocals, &pForm) && pForm != 0)
                {
                    handle = pPolicy->GetHandleForObject((unsigned char)pForm[0x1a], pForm);
                }
                else
                {
                    ConsoleLog_PrintLine(DAT_1458e0ae0, "Could not resolve %s to a form", objectName);
                }
            }
        }
        else
        {
            handle = pPolicy->GetHandleForObject(((unsigned char *)apRefObject)[0x1a], apRefObject);
        }

        GameVM_DumpPersistenceInformationToLog(DAT_1458d3308, handle);
    }

    return 1;
}
}   // namespace f4m_1405292f0

// @f4 0x1405294b0
// Script::DumpPapyrusEventRegistrations   tesscriptfunctions_console.cpp:16026
namespace f4m_1405294c0 {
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
class PapyrusProfiler;
class BGSBaseAlias;

extern void* DAT_1458d3308;

// Turns objects into Papyrus handles; slots 6 (vtable offset 0x30) and 7 (0x38) are the ones used.
class ObjectHandlePolicyVirtuals7 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual uint64_t EmptyHandle();                                                // 6
    virtual uint64_t GetHandleForObject(uint32_t formType, const TESForm* form);  // 7
};

// The Papyrus virtual machine as used here: reference-counted (count at +8), object handle policy at slot 51
// (vtable offset 0x198).
class VirtualMachineVirtuals51 {
public:
    virtual ~VirtualMachineVirtuals51();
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
    virtual ObjectHandlePolicyVirtuals7* GetObjectHandlePolicy();  // 51

    volatile long refCount;  // 08
};

void* BSFixedString_ctor_2(void* string, const char* text);  // makes a string from text; returns it
void BSFixedString_dtor(void* string);                     // destroys the string

// Resolves a name to a form, or an alias, in the script's context.
bool CalculateFormFromString_f(const char* name, Script* script, ScriptLocals* scriptLocals, TESForm** form);
bool CalculateAliasFromString_f(const char* name, Script* script, ScriptLocals* scriptLocals, BGSBaseAlias** alias);
void GameVM_DumpEventRegistrationsToLog(void* gameVM, uint64_t handle, void* eventName);  // prints an object's event registrations

// src: STRING "Could not resolve %s to a form or alias" (this handler's message); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Prints the Papyrus event registrations of a form or alias (given by name), optionally only for one event.
bool Cmd_DumpPapyrusEventRegistrations_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char objectName[512] = "";
    char eventText[512] = "";
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, objectName,
                      eventText)) {
        TESForm* form = NULL;
        BGSBaseAlias* alias = NULL;
        void* eventName;
        BSFixedString_ctor_2(&eventName, eventText);
        VirtualMachineVirtuals51* vm = NULL;
        VirtualMachineVirtuals51* shared = *reinterpret_cast<VirtualMachineVirtuals51**>(static_cast<char*>(DAT_1458d3308) + 0xB0);
        if (shared) {
            vm = shared;
            _InterlockedIncrement(&vm->refCount);
        }
        if (CalculateFormFromString_f(objectName, script, scriptLocals, &form)) {
            GameVM_DumpEventRegistrationsToLog(DAT_1458d3308, vm->GetObjectHandlePolicy()->GetHandleForObject(reinterpret_cast<const uint8_t*>(form)[0x1A], form),
                          &eventName);
        } else if (CalculateAliasFromString_f(objectName, script, scriptLocals, &alias)) {
            GameVM_DumpEventRegistrationsToLog(DAT_1458d3308, vm->GetObjectHandlePolicy()->GetHandleForObject(0xA0, reinterpret_cast<const TESForm*>(alias)),
                          &eventName);
        } else {
            DAT_1458e0ae0->ConsoleLog_PrintLine("Could not resolve %s to a form or alias", objectName);
        }
        BSFixedString_dtor(&eventName);
        if (vm && _InterlockedExchangeAdd(&vm->refCount, -1) - 1 == 0) {
            delete vm;
        }
    }
    return true;
}
}   // namespace f4m_1405294c0

// @f4 0x140529680
// Script::ToggleContextOverlay   tesscriptfunctions_console.cpp:16064
namespace f4m_140529690 {
// Always true (a trivial override).
bool Script_ToggleContextOverlay()
{
    return true;
}
}   // namespace f4m_140529690

// @f4 0x1405296b0
// Script::CreateGrassAt   tesscriptfunctions_console.cpp:16107
namespace f4m_1405296c0 {
// Always true (a trivial override).
bool Script_CreateGrassAt()
{
    return true;
}
}   // namespace f4m_1405296c0

// @f4 0x1405296c0
// Script::SetWarning   tesscriptfunctions_console.cpp:16118
namespace f4m_1405296d0 {
// Always true (a trivial override).
bool Script_SetWarning()
{
    return true;
}
}   // namespace f4m_1405296d0

// @f4 0x1405296d0
// Script::TestFadeNodes   tesscriptfunctions_console.cpp:16233
namespace f4m_1405296e0 {
// Always true (a trivial override).
bool Script_TestFadeNodes()
{
    return true;
}
}   // namespace f4m_1405296e0

// @f4 0x1405296e0
// Script::SoundCatMod   tesscriptfunctions_console.cpp:16444
namespace f4m_1405296f0 {
// Always false (a trivial override).
bool Script_SoundCatMod()
{
    return false;
}
}   // namespace f4m_1405296f0

// @f4 0x1405296f0
// Script::ShowLowMaxHeights   tesscriptfunctions_console.cpp:16261
namespace f4m_140529700 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "ShowLowMaxHeights" (short name "slmh"), opcode 0x240; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Reads its integer argument and its optional count (default 24); this build does nothing further with them.
bool Cmd_ShowLowMaxHeights_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t value = 0;
    int32_t count = 24;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &value, &count)) {
        return false;
    }
    return true;
}
}   // namespace f4m_140529700

// @f4 0x140529760
// Script::ShowHighMaxHeights   tesscriptfunctions_console.cpp:16322
namespace f4m_140529770 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "ShowHighMaxHeights" (short name "shmh"), opcode 0x241; this is the command's execute function, named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Reads its Integer argument; this build does nothing further with it.
bool Cmd_ShowHighMaxHeights_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                    TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                    ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t show = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &show)) {
        return false;
    }
    return true;
}
}   // namespace f4m_140529770

// @f4 0x1405297c0
// Script::EnableStoryManagerLoggingFunction   tesscriptfunctions_console.cpp:16366
namespace f4m_1405297d0 {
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

// One INI setting: its value and its "name:section" key.
class Setting {
public:
    virtual ~Setting();

    union Value {
        bool b;
        float f;
        int32_t i;
        uint32_t u;
        const char* s;
    };
    Value value;       // 08
    const char* name;  // 10
};

extern Setting bEnableStoryManagerLogging;  // whether story manager events are logged
extern Setting iStoryManagerLoggingEvent;  // which story event type is logged (-1: all of them)

void SettingHandlerMap_SettingUpdated(Setting* changed);  // called after a setting changes

void* BSTSingletonImplicit_QInstance();                                     // the story event manager
void* BGSStoryEventManager_GetEventData(void* manager, uint32_t index);        // one of its event types
const char* BGSRegisteredStoryEvent_QName(void* eventType);                // an event type's name

// The number of story event types (+0x10 of the manager).
inline uint32_t StoryEventTypeCount(void* manager)
{
    return *reinterpret_cast<uint32_t*>(static_cast<char*>(manager) + 0x10);
}

// src: STRING "%s script logging for all event types." (this handler's message); named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Turns story manager script logging on for one event type (named by a prefix of its name) or for all of them, or
// off again when it is already on for what was asked.
bool Cmd_EnableStoryManagerLogging_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                           TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                           ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char typeName[512];
    typeName[0] = 0;
    Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, typeName);
    int32_t type = -1;
    if (typeName[0]) {
        for (uint32_t i = 0; type == -1; ++i) {
            if (i >= StoryEventTypeCount(BSTSingletonImplicit_QInstance())) {
                if (type == -1) {
                    return false;
                }
                break;
            }
            void* eventType = BGSStoryEventManager_GetEventData(BSTSingletonImplicit_QInstance(), i);
            const size_t length = strlen(typeName);
            if (!_strnicmp(typeName, BGSRegisteredStoryEvent_QName(eventType), length)) {
                type = i;
            }
        }
    }
    if (bEnableStoryManagerLogging.value.b && (type == -1 || type == iStoryManagerLoggingEvent.value.i)) {
        bEnableStoryManagerLogging.value.b = false;
        SettingHandlerMap_SettingUpdated(&bEnableStoryManagerLogging);
    } else {
        iStoryManagerLoggingEvent.value.i = type;
        SettingHandlerMap_SettingUpdated(&iStoryManagerLoggingEvent);
        bEnableStoryManagerLogging.value.b = true;
        SettingHandlerMap_SettingUpdated(&bEnableStoryManagerLogging);
        if (type != -1) {
            void* eventType = BGSStoryEventManager_GetEventData(BSTSingletonImplicit_QInstance(), type);
            ConsoleLog* console = DAT_1458e0ae0;
            console->ConsoleLog_PrintLine("Enabled script logging for events of type %s.", BGSRegisteredStoryEvent_QName(eventType));
            return true;
        }
    }
    DAT_1458e0ae0->ConsoleLog_PrintLine("%s script logging for all event types.",
                                 bEnableStoryManagerLogging.value.b ? "Enabled" : "Disabled");
    return true;
}
}   // namespace f4m_1405297d0

// @f4 0x140529950
// Script::PrintQuestSceneInfoFunction   tesscriptfunctions_console.cpp:17343
namespace f4m_140529960 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESQuest;

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "PrintQuestSceneInfo" (short name "PrintS", help "Prints to the Quest Inf file the current state of scenes."), opcode 0x25f; this is the command's execute function,
// named the way the modding community names command handlers (Cmd_<command>_Execute).
// Reads its quest argument; this build does nothing further with it.
bool Cmd_PrintQuestSceneInfo_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                     TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                     ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESQuest* quest = NULL;
    Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &quest);
    return true;
}
}   // namespace f4m_140529960

// @f4 0x1405299b0
// Script::IsInvulnerableFunction   tesscriptfunctions_console.cpp:17431
namespace f4m_1405299c0 {
// Always true (a trivial override).
bool Script_IsInvulnerableFunction()
{
    return true;
}
}   // namespace f4m_1405299c0

// @f4 0x1405299c0
// Script::ToggleHUDOverlay   tesscriptfunctions_console.cpp:14560
namespace f4m_1405299d0 {
// Always true (a trivial override).
bool Script_ToggleHUDOverlay()
{
    return true;
}
}   // namespace f4m_1405299d0

// @f4 0x1405299d0
// Script::SetHUDOverlayMode   tesscriptfunctions_console.cpp:14577
namespace f4m_1405299e0 {
// Always true (a trivial override).
bool Script_SetHUDOverlayMode()
{
    return true;
}
}   // namespace f4m_1405299e0

// @f4 0x1405299e0
// Script::ToggleWeaponOverlay   tesscriptfunctions_console.cpp:14599
namespace f4m_1405299f0 {
// Always true (a trivial override).
bool Script_ToggleWeaponOverlay()
{
    return true;
}
}   // namespace f4m_1405299f0

// @f4 0x1405299f0
// Script::ToggleAnimationOverlay   tesscriptfunctions_console.cpp:17484
namespace f4m_140529a00 {
// Always true (a trivial override).
bool Script_ToggleAnimationOverlay()
{
    return true;
}
}   // namespace f4m_140529a00

// @f4 0x140529a00
// Script::ChangeAnimationArchetype   tesscriptfunctions_console.cpp:18332
namespace f4m_140529a10 {
struct SCRIPT_PARAMETER;
class ScriptLocals;

class BGSKeyword
{
public:
    unsigned char pad0[0x1a];
    unsigned char formType;
    enum KeywordType { kType7 = 7, kType15 = 15 };
    static unsigned short GetIndexForTypedKeyword(const BGSKeyword* apKeyword, KeywordType aeType);
};

class Actor;

class TESObjectREFR
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual const char* GetName() const;
    unsigned char pad8[0x12];
    unsigned char formType;
};

class Actor : public TESObjectREFR
{
};

class TESForm
{
public:
    unsigned char pad0[0x1a];
    unsigned char formType;
};

extern "C" TESForm* TESForm_GetFormByEditorID(const char* apEditorID);
extern "C" const char DAT_142c9ffe0[];
extern "C" const char DAT_142ca0020[];
extern "C" const char DAT_142ca0080[];

namespace ActorUtils
{
    bool ChangeAnimArchetype(Actor& arActor, const BGSKeyword* apKeyword);
}

class ConsoleLog
{
public:
    void PrintLine(const char* apFmt, ...);
};

extern "C" ConsoleLog* DAT_1458e0ae0;
extern "C" __declspec(thread) unsigned char Script_m_bSystemOutput;

inline BGSKeyword* AsKeyword(TESForm* apForm)
{
    if (apForm && apForm->formType == 4)
        return reinterpret_cast<BGSKeyword*>(apForm);
    return 0;
}

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParamInfo, const char* apScriptData, unsigned int& auiOpcodeOffset, TESObjectREFR* apThisObj, TESObjectREFR* apContainingObj, Script* apScriptObj, ScriptLocals* apLocals, ...);
    // src: PC_PDB_2019 0x140529a10
    static bool ChangeAnimationArchetype(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

bool Script::ChangeAnimationArchetype(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    bool bRes = false;
    char archetype[512];
    archetype[0] = '\0';

    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, archetype))
        return false;

    Actor* actor = apRefObject ? ((apRefObject->formType == 0x41) ? static_cast<Actor*>(apRefObject) : 0) : 0;
    if (actor)
    {
        BGSKeyword* kw = 0;
        bool bValid = true;
        if (strlen(archetype) != 0)
        {
            kw = AsKeyword(TESForm_GetFormByEditorID(archetype));
            bValid = (BGSKeyword::GetIndexForTypedKeyword(kw, BGSKeyword::kType7) != 0xffff ||
                      BGSKeyword::GetIndexForTypedKeyword(kw, BGSKeyword::kType15) != 0xffff);
        }

        if (bValid)
        {
            bRes = ActorUtils::ChangeAnimArchetype(*actor, kw);
        }

        if (Script_m_bSystemOutput)
        {
            if (bRes)
            {
                size_t len = strlen(archetype);
                ConsoleLog* pLog = DAT_1458e0ae0;
                pLog->PrintLine(DAT_142c9ffe0, actor->GetName(), len ? archetype : "NeutralAnims");
            }
            else
            {
                DAT_1458e0ae0->PrintLine(DAT_142ca0020, archetype);
            }
        }
    }
    else if (Script_m_bSystemOutput)
    {
        DAT_1458e0ae0->PrintLine(DAT_142ca0080);
    }

    return bRes;
}
}   // namespace f4m_140529a10

// @f4 0x140529c10
// Script::ChangeAnimationFlavor   tesscriptfunctions_console.cpp:18397
namespace f4m_140529c20 {
struct SCRIPT_PARAMETER;
class ScriptLocals;

class BGSKeyword
{
public:
    unsigned char pad0[0x1a];
    unsigned char formType;
    enum KeywordType { kType7 = 7, kType13 = 13, kType15 = 15 };
    static unsigned short GetIndexForTypedKeyword(const BGSKeyword* apKeyword, KeywordType aeType);
};

class Actor;

class TESObjectREFR
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual const char* GetName() const;
    unsigned char pad8[0x12];
    unsigned char formType;
};

class Actor : public TESObjectREFR
{
};

class TESForm
{
public:
    unsigned char pad0[0x1a];
    unsigned char formType;
};

extern "C" TESForm* TESForm_GetFormByEditorID(const char* apEditorID);
extern "C" const char DAT_142ca00c0[];   // "normal (i.e. no flavor)"
extern "C" const char DAT_142ca00d8[];   // "ChangeAnimFlavor: %s was changed to %s."
extern "C" const char DAT_142ca0100[];
extern "C" const char DAT_142ca0160[];

namespace ActorUtils
{
    bool ChangeAnimFlavor(Actor& arActor, const BGSKeyword* apKeyword);
}

class ConsoleLog
{
public:
    void PrintLine(const char* apFmt, ...);
};

extern "C" ConsoleLog* DAT_1458e0ae0;
extern "C" __declspec(thread) unsigned char Script_m_bSystemOutput;

inline BGSKeyword* AsKeyword(TESForm* apForm)
{
    if (apForm && apForm->formType == 4)
        return reinterpret_cast<BGSKeyword*>(apForm);
    return 0;
}

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParamInfo, const char* apScriptData, unsigned int& auiOpcodeOffset, TESObjectREFR* apThisObj, TESObjectREFR* apContainingObj, Script* apScriptObj, ScriptLocals* apLocals, ...);
    // src: PC_PDB_2019 0x140529c20
    static bool ChangeAnimationFlavor(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

bool Script::ChangeAnimationFlavor(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    bool bRes = false;
    char archetype[512];
    archetype[0] = '\0';

    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, archetype))
        return false;

    Actor* actor = apRefObject ? ((apRefObject->formType == 0x41) ? static_cast<Actor*>(apRefObject) : 0) : 0;
    if (actor)
    {
        BGSKeyword* kw = 0;
        bool bValid = true;
        if (strlen(archetype) != 0)
        {
            kw = AsKeyword(TESForm_GetFormByEditorID(archetype));
            bValid = BGSKeyword::GetIndexForTypedKeyword(kw, BGSKeyword::kType13) != 0xffff;
        }

        if (bValid)
        {
            bRes = ActorUtils::ChangeAnimFlavor(*actor, kw);
        }

        if (Script_m_bSystemOutput)
        {
            if (bRes)
            {
                size_t len = strlen(archetype);
                ConsoleLog* pLog = DAT_1458e0ae0;
                pLog->PrintLine(DAT_142ca00d8, actor->GetName(), len ? archetype : DAT_142ca00c0);
            }
            else
            {
                DAT_1458e0ae0->PrintLine(DAT_142ca0100, archetype);
            }
        }
    }
    else if (Script_m_bSystemOutput)
    {
        DAT_1458e0ae0->PrintLine(DAT_142ca0160);
    }

    return bRes;
}
}   // namespace f4m_140529c20

// @f4 0x140529e10
// Script::SetAngryWithPlayerFunction   tesscriptfunctions_console.cpp:18462
namespace f4m_140529e20 {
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

// A form's id (+0x14).
inline uint32_t FormIDOf(const void* form)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const char*>(form) + 0x14);
}

// The reference as an actor (form type 0x41), or NULL.
inline Actor* AsActor(TESObjectREFR* ref)
{
    return reinterpret_cast<const uint8_t*>(ref)[0x1A] == 0x41 ? reinterpret_cast<Actor*>(ref) : NULL;
}

void Actor_SetAngryAtPlayer(Actor* actor, bool angry);  // makes the actor angry (or not) at the player

// src: STRING "%s (%08X) is now %s at the player" (this handler's message); named the way the modding community names
// command handlers (Cmd_<command>_Execute).
// Makes the calling actor angry (non-zero) or not angry at the player and, when the console echoes, says so.
bool Cmd_SetAngryWithPlayer_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                    TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                    ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t angry = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &angry)) {
        return false;
    }
    Actor* actor = AsActor(refObject);
    if (actor) {
        Actor_SetAngryAtPlayer(actor, angry != 0);
        if (Script_m_bSystemOutput) {
            ConsoleLog* console = DAT_1458e0ae0;
            const uint32_t formID = FormIDOf(actor);
            const char* state = angry ? "angry" : "not angry";
            console->ConsoleLog_PrintLine("%s (%08X) is now %s at the player",
                                   reinterpret_cast<TESFormVirtuals58*>(actor)->GetFormEditorID(), formID, state);
        }
    }
    return true;
}
}   // namespace f4m_140529e20

// @f4 0x140529f20
// Script::ForceRepathFunction   tesscriptfunctions_console.cpp:18502
namespace f4m_140529f30 {
// src: PC_PDB_2019 TESForm (the members this function reads)
class TESForm {
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual const char* Unk1d0();

    uint32_t GetFormID() const { return iFormID; }

    void* sourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class Actor;

// src: PC_PDB_2019 TESObjectREFR
class TESObjectREFR : public TESForm {
public:
    Actor* AsActor();
};

// src: PC_PDB_2019 Actor
class Actor : public TESObjectREFR {
public:
    // IsPathing.  src: PC_PDB_2019 0x140daf800
    bool Actor_IsPathing() const;
    void ForceRepath();
};

inline Actor* TESObjectREFR::AsActor()
{
    return cFormType == 0x41 ? static_cast<Actor*>(this) : nullptr;
}

// The console's text log.  src: f4decomp_symbols.json (ConsoleLog::PrintLine)
class ConsoleLog {
public:
    static ConsoleLog* GetSingleton();
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* DAT_1458e0ae0;

inline ConsoleLog* ConsoleLog::GetSingleton()
{
    return DAT_1458e0ae0;
}

// Whether script and condition functions print their results to the console (per thread).
extern __declspec(thread) bool Script_m_bSystemOutput;

struct SCRIPT_PARAMETER;
class ScriptLocals;

// A script.  src: PC_PDB_2019 Script
class Script {
public:
    static bool ForceRepathFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

// src: PC_PDB_2019 0x140529f30
bool Script::ForceRepathFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    Actor* pActor = apRefObject->AsActor();
    if (pActor && pActor->Actor_IsPathing()) {
        pActor->ForceRepath();
        if (Script_m_bSystemOutput) {
            ConsoleLog::GetSingleton()->PrintLine("%s (%08X) has been forced to repath", pActor->Unk1d0(), pActor->GetFormID());
        }
    } else if (Script_m_bSystemOutput) {
        ConsoleLog::GetSingleton()->PrintLine("%s (%08X) is not pathing", apRefObject->Unk1d0(), apRefObject->GetFormID());
    }
    return true;
}
}   // namespace f4m_140529f30

// @f4 0x14052a010
// Script::ForcePathFailureFunction   tesscriptfunctions_console.cpp:18536
namespace f4m_14052a020 {
struct SCRIPT_PARAMETER;
class ScriptLocals;

class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* DAT_1458e0ae0;
extern __declspec(thread) bool Script_m_bSystemOutput;
extern char IMovementSetGoal_TypeString;

class IMovementInterface
{
public:
    virtual ~IMovementInterface();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void ForceFail();
};

class MovementControllerNPC
{
public:
    virtual ~MovementControllerNPC();
    virtual void v08();
    virtual void v10();
    virtual IMovementInterface* QueryInterface(const void* id);
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class P> class BSTSmartPointer
{
public:
    T* operator->() const { return pObj; }
    T* pObj;
};

class Actor;

class TESObjectREFR
{
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003();
    virtual void v004(); virtual void v005(); virtual void v006(); virtual void v007();
    virtual void v008(); virtual void v009(); virtual void v00a(); virtual void v00b();
    virtual void v00c(); virtual void v00d(); virtual void v00e(); virtual void v00f();
    virtual void v010(); virtual void v011(); virtual void v012(); virtual void v013();
    virtual void v014(); virtual void v015(); virtual void v016(); virtual void v017();
    virtual void v018(); virtual void v019(); virtual void v01a(); virtual void v01b();
    virtual void v01c(); virtual void v01d(); virtual void v01e(); virtual void v01f();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023();
    virtual void v024(); virtual void v025(); virtual void v026(); virtual void v027();
    virtual void v028(); virtual void v029(); virtual void v02a(); virtual void v02b();
    virtual void v02c(); virtual void v02d(); virtual void v02e(); virtual void v02f();
    virtual void v030(); virtual void v031(); virtual void v032(); virtual void v033();
    virtual void v034(); virtual void v035(); virtual void v036(); virtual void v037();
    virtual void v038(); virtual void v039();
    virtual const char* GetDisplayFullName();

    unsigned char pad08[0xc];
    unsigned int formID;
    unsigned char pad18[2];
    unsigned char formType;

    Actor* IsActor() { return formType == 0x41 ? (Actor*)this : 0; }
};

class Actor : public TESObjectREFR
{
public:
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;
    bool Actor_IsPathing();
};

class Script
{
public:
    static bool ForcePathFailureFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x14052a020
bool Script::ForcePathFailureFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    Actor* pActor = apRefObject->IsActor();
    if (pActor)
    {
        IMovementInterface* pPath = pActor->QMovementControllerNPC()->QueryInterface(&IMovementSetGoal_TypeString);
        if (pActor->Actor_IsPathing() && pPath)
        {
            pPath->ForceFail();
            if (Script_m_bSystemOutput)
                { unsigned int id = pActor->formID; ConsoleLog* pLog = DAT_1458e0ae0; pLog->PrintLine("Forcing %s (%08X)'s current path to fail", pActor->GetDisplayFullName(), id); }
            return true;
        }
    }
    if (Script_m_bSystemOutput)
        { unsigned int id = apRefObject->formID; ConsoleLog* pLog = DAT_1458e0ae0; pLog->PrintLine("%s (%08X) is not pathing", apRefObject->GetDisplayFullName(), id); }
    return true;
}
}   // namespace f4m_14052a020

// @f4 0x14052a200
// Script::TraceAnimationEventsFunction   tesscriptfunctions_console.cpp:18618
namespace f4m_14052a210 {
// src: PC_PDB_2019 TESForm (the members this function reads)
class TESForm {
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual const char* Unk1d0();

    uint32_t GetFormID() const { return iFormID; }

    void* sourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class Actor;

// src: PC_PDB_2019 TESObjectREFR
class TESObjectREFR : public TESForm {
public:
    Actor* AsActor();
};

// src: PC_PDB_2019 Actor
class Actor : public TESObjectREFR {
};

inline Actor* TESObjectREFR::AsActor()
{
    return cFormType == 0x41 ? static_cast<Actor*>(this) : nullptr;
}

// src: f4decomp_symbols.json (ActorMediator::SetEventTraceActorID)
class ActorMediator {
public:
    static void SetEventTraceActorID(uint32_t auiFormID);
};

// The console's text log.  src: f4decomp_symbols.json (ConsoleLog::PrintLine)
class ConsoleLog {
public:
    static ConsoleLog* GetSingleton();
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* DAT_1458e0ae0;

inline ConsoleLog* ConsoleLog::GetSingleton()
{
    return DAT_1458e0ae0;
}

// Whether script and condition functions print their results to the console (per thread).
extern __declspec(thread) bool Script_m_bSystemOutput;

struct SCRIPT_PARAMETER;
class ScriptLocals;

// A script.  src: PC_PDB_2019 Script
class Script {
public:
    static bool TraceAnimationEventsFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

// src: PC_PDB_2019 0x14052a210
bool Script::TraceAnimationEventsFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    Actor* pActor = apRefObject->AsActor();
    if (pActor) {
        ActorMediator::SetEventTraceActorID(pActor->iFormID);
        if (Script_m_bSystemOutput) {
            ConsoleLog::GetSingleton()->PrintLine("Tracing animation events for %s (%08X)", pActor->Unk1d0(), pActor->GetFormID());
        }
    }
    return true;
}
}   // namespace f4m_14052a210

// @f4 0x14052a290
// Script::ShowModsFunction   tesscriptfunctions_console.cpp:18766
namespace f4m_14052a2a0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "ShowMods" (short name "mods", help "Show all property mods on an object"), opcode 0x286; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Reads its optional name argument; this build does nothing further with it.
bool Cmd_ShowMods_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                          TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                          uint32_t& offset)
{
    char name[512];
    name[0] = '\0';
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, name)) {
        return false;
    }
    return true;
}
}   // namespace f4m_14052a2a0

// @f4 0x14052a510
// Script::ResetInputEnableLayer   tesscriptfunctions_console.cpp:18876
namespace f4m_14052a520 {
struct ScriptParameter;
struct ObjectReference;
struct Script;
struct ScriptEventList;
struct InputLayerManager;
struct Console;
struct MemoryManager;

struct InputLayer
{
    int32_t id;
};

extern InputLayerManager* DAT_1458d0780;
extern Console* DAT_1458e0ae0;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

bool Script_ParseParameters(const ScriptParameter* parameters, const uint8_t* bytecode,
    uint32_t* offset, ObjectReference* subject, ObjectReference* owner, Script* script,
    ScriptEventList* events, ...);
bool BSInputEnableManager_GetLayer(InputLayerManager* manager, int32_t id, InputLayer** layer);
void BSInputEnableManager_ResetLayer(InputLayerManager* manager, int32_t id);
uint32_t BSInputEnableLayer_DecRef(InputLayer* layer);
void ConsoleLog_PrintLine(Console* console, const char* format, ...);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

bool Script_ResetInputEnableLayer(const ScriptParameter* parameters, const uint8_t* bytecode,
    ObjectReference* subject, ObjectReference* owner, Script* script,
    ScriptEventList* events, float* result, uint32_t* offset)
{
    int32_t layerId = 0;
    if (!Script_ParseParameters(parameters, bytecode, offset, subject, owner, script, events, &layerId))
    {
        return false;
    }

    InputLayer* layer = 0;
    if (layerId >= 0 && BSInputEnableManager_GetLayer(DAT_1458d0780, layerId, &layer) && layer)
    {
        BSInputEnableManager_ResetLayer(DAT_1458d0780, layer->id);
        ConsoleLog_PrintLine(DAT_1458e0ae0, "Layer ID %d has been successfully reset", layerId);
    }
    else
    {
        ConsoleLog_PrintLine(DAT_1458e0ae0, "Layer ID %d is invalid or not in use", layerId);
    }

    InputLayer* acquiredLayer = layer;
    if (acquiredLayer && BSInputEnableLayer_DecRef(acquiredLayer) == 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, acquiredLayer, false);
    }
    return true;
}
}   // namespace f4m_14052a520

// @f4 0x14052a620
// Script::AttachModFunction   tesscriptfunctions_console.cpp:18991
namespace f4m_14052a630 {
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
class PlayerCharacter;
class ExtraDataList;
class BSExtraData;

extern PlayerCharacter* pPlayer_f;  // the player

BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);                // finds extra data of a type
void ExtraDataList_RemoveExtra(ExtraDataList* list, BSExtraData* extra, bool unk);        // removes extra data
void BGSObjectInstanceExtra_AttachModToReference(TESObjectREFR* ref, TESForm* mod, uint32_t attachIndex, uint32_t level);  // attaches an object mod

// src: STRING "AttachMod" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Attaches an object mod (form type 0x90) to the calling reference, or to the player when there is none. An attach
// index above 255 is reset to 1; -1 first removes the reference's object instance data (extra data type 0x35).
bool Cmd_AttachMod_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                           TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                           ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t level = 1;
    TESForm* mod = NULL;
    uint32_t attachIndex = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &mod,
                       &attachIndex, &level)) {
        return false;
    }
    TESObjectREFR* ref = refObject;
    if (!ref) {
        ref = reinterpret_cast<TESObjectREFR*>(pPlayer_f);
    }
    if (ref && *reinterpret_cast<void**>(reinterpret_cast<char*>(ref) + 0xE0) && mod) {
        ExtraDataList* extraList = *reinterpret_cast<ExtraDataList**>(reinterpret_cast<char*>(ref) + 0x100);
        BSExtraData* instanceData = ExtraDataList_GetExtraData(extraList, 0x35);
        TESForm* objectMod = mod;
        if (reinterpret_cast<const uint8_t*>(objectMod)[0x1A] == 0x90) {
            if (attachIndex > 0xFF) {
                if (attachIndex == 0xFFFFFFFF) {
                    if (instanceData) {
                        ExtraDataList_RemoveExtra(*reinterpret_cast<ExtraDataList**>(reinterpret_cast<char*>(ref) + 0x100), instanceData, true);
                    }
                } else {
                    DAT_1458e0ae0->ConsoleLog_PrintLine("Invalid attach index, defaulting to 1");
                }
                attachIndex = 1;
            }
            BGSObjectInstanceExtra_AttachModToReference(ref, objectMod, attachIndex, level);
        } else {
            DAT_1458e0ae0->ConsoleLog_PrintLine("Parameter must be object mod type");
        }
    }
    return true;
}
}   // namespace f4m_14052a630

// @f4 0x14052a770
// Script::RemoveModFunction   tesscriptfunctions_console.cpp:19056
namespace f4m_14052a780 {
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
class PlayerCharacter;
class ExtraDataList;
class BSExtraData;
class Actor;
class TES;
class TESObjectCELL;
class NiAVObject;

extern PlayerCharacter* pPlayer_f;  // the player
extern TES* tes_f;              // the world/cell manager
extern void* DAT_1458cee90;             // the manager that resets references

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

// The reference class's virtual functions up to slot 119 (vtable offset 0x3B8); the earlier slots are not used here.
class TESObjectREFRVirtuals119 {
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
    virtual void HandleChange(uint32_t change);  // 119
};

// The reference class's virtual functions up to slot 136 (vtable offset 0x440); the earlier slots are not used here.
class TESObjectREFRVirtuals136 {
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
    virtual void Reset3D(void* unk1, bool unk2);  // 136
};

// The reference as an actor (form type 0x41), or NULL.
inline Actor* AsActor(TESObjectREFR* ref)
{
    return reinterpret_cast<const uint8_t*>(ref)[0x1A] == 0x41 ? reinterpret_cast<Actor*>(ref) : NULL;
}

BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);                // finds extra data of a type
void BGSObjectInstanceExtra_RemoveMod(BSExtraData* instanceData, TESForm* mod, uint8_t unk);      // removes an object mod from instance data
void ExtraDataList_RemoveExtra_2(ExtraDataList* list, uint8_t type);                         // removes extra data of a type
void ExtraDataList_CreateInstanceData(ExtraDataList* list, void* baseObject, bool unk);           // rebuilds the instance data
bool TES_IsCellLoaded(TES* tes, TESObjectCELL* cell, bool unk);                   // whether the cell is loaded
bool ModelLoader_IsReferenceQueued(void* manager, TESObjectREFR* ref);                         // whether the reference is queued already
uint32_t TES_GetCellPriority(TES* tes, TESObjectCELL* cell, bool unk);               // the cell's load priority
void ModelLoader_QueueReference(void* manager, TESObjectREFR* ref, uint32_t unk1, uint32_t unk2);  // queues the reference for a reset

// The extra data list of a reference (+0x100).
inline ExtraDataList* ExtraListOf(TESObjectREFR* ref)
{
    return *reinterpret_cast<ExtraDataList**>(reinterpret_cast<char*>(ref) + 0x100);
}

// src: STRING "RemoveMod" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Removes an object mod (form type 0x90) from the calling reference (or the player) and refreshes it: actors are
// told about the change, other references get their 3D reset and, when loaded without 3D, are queued for a reset.
bool Cmd_RemoveMod_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                           TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                           ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* mod = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &mod)) {
        return false;
    }
    if (!refObject) {
        refObject = reinterpret_cast<TESObjectREFR*>(pPlayer_f);
        if (!refObject) {
            return true;
        }
    }
    {
        void* baseObject = *reinterpret_cast<void**>(reinterpret_cast<char*>(refObject) + 0xE0);
        if (baseObject && mod) {
            BSExtraData* instanceData = ExtraDataList_GetExtraData(ExtraListOf(refObject), 0x35);
            if (instanceData && reinterpret_cast<const uint8_t*>(mod)[0x1A] == 0x90) {
                BGSObjectInstanceExtra_RemoveMod(instanceData, mod, 0xFF);
                ExtraDataList_RemoveExtra_2(ExtraListOf(refObject), 0xBA);
                ExtraDataList_CreateInstanceData(ExtraListOf(refObject), baseObject, true);
                if (AsActor(refObject)) {
                    reinterpret_cast<TESObjectREFRVirtuals119*>(refObject)->HandleChange(0x37);
                    return true;
                }
                reinterpret_cast<TESObjectREFRVirtuals136*>(refObject)->Reset3D(NULL, true);
                *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(refObject) + 0x10) |= 0x8000000;
                TESObjectCELL* cell = *reinterpret_cast<TESObjectCELL**>(reinterpret_cast<char*>(refObject) + 0xB8);
                if (cell && TES_IsCellLoaded(tes_f, cell, false) &&
                    !reinterpret_cast<TESObjectREFRVirtuals140*>(refObject)->Get3D() && !ModelLoader_IsReferenceQueued(DAT_1458cee90, refObject)) {
                    void* resetManager = DAT_1458cee90;
                    ModelLoader_QueueReference(resetManager, refObject,
                                  TES_GetCellPriority(tes_f, *reinterpret_cast<TESObjectCELL**>(reinterpret_cast<char*>(refObject) + 0xB8), false), 0);
                    return true;
                }
            } else {
                DAT_1458e0ae0->ConsoleLog_PrintLine("Parameter must be object mod type");
            }
        }
    }
    return true;
}
}   // namespace f4m_14052a780

// @f4 0x14052a950
// Script::SpawnTemplatedObjectFunction   tesscriptfunctions_console.cpp:19126
namespace f4m_14052a960 {
// Always true (a trivial override).
bool Script_SpawnTemplatedObjectFunction()
{
    return true;
}
}   // namespace f4m_14052a960

// @f4 0x14052a960
// Script::SetOutfit   tesscriptfunctions_console.cpp:19188
namespace f4m_14052a970 {
struct ScriptOutfitForm {
    char pad00[0x1a];
    uint8_t formType;
};

struct ScriptOutfitNPC {
    char pad000[0x2b0];
    ScriptOutfitForm* defaultOutfit;
};

struct ScriptOutfitActor {
    char pad000[0x10];
    uint32_t formFlags;
    char pad014[0x6];
    uint8_t formType;
    char pad01b[0xe0 - 0x1b];
    ScriptOutfitNPC* baseNPC;
    char pad0e8[0x300 - 0xe8];
    void* inventoryList;

    bool IsDisabled() const { return ((formFlags >> 11) & 1) != 0; }
};

bool Script_ParseParameters(void* paramInfo, void* scriptData, uint32_t* opcodeOffset, ScriptOutfitActor* thisObj,
                   void* containingObj, void* scriptObj, void* locals, ScriptOutfitForm** outfit);
void TESObjectREFR_RemoveOutfitItems(ScriptOutfitActor* actor, ScriptOutfitForm* outfit);
void TESNPC_SetDefaultOutfit(ScriptOutfitNPC* npc, ScriptOutfitForm* outfit);
void TESObjectREFR_InitInventoryIfRequired(ScriptOutfitActor* actor, int arg);
void TESObjectREFR_AddWornOutfit(ScriptOutfitActor* actor, ScriptOutfitForm* outfit, bool equip);
void AIProcess_Set3DUpdateFlag(void* inventory, int flags);
void Actor_Reset3D(ScriptOutfitActor* actor, int arg0, int arg1, bool arg2, int arg3);

// src: STRING "SetOutfit" (console command table entry, "Change the default outfit for the actor")
bool SetOutfit_Execute(void* paramInfo, void* scriptData, ScriptOutfitActor* thisObj, void* containingObj, void* scriptObj,
                       void* locals, float* result, uint32_t* opcodeOffset)
{
    ScriptOutfitForm* outfit = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &outfit))
        return false;
    ScriptOutfitForm* newOutfit = outfit;
    ScriptOutfitActor* actor = thisObj->formType == 0x41 ? thisObj : 0;
    if (newOutfit && newOutfit->formType == 0x80 && actor) {
        ScriptOutfitNPC* npc = actor->baseNPC;
        TESObjectREFR_RemoveOutfitItems(actor, npc->defaultOutfit);
        TESNPC_SetDefaultOutfit(npc, newOutfit);
        TESObjectREFR_InitInventoryIfRequired(actor, 0);
        if (!actor->IsDisabled()) {
            TESObjectREFR_AddWornOutfit(actor, newOutfit, true);
            AIProcess_Set3DUpdateFlag(actor->inventoryList, 0x20);
            Actor_Reset3D(actor, 0, 0, true, 0);
        }
    }
    return true;
}
}   // namespace f4m_14052a970

// @f4 0x14052aa70
// Script::PassTime   tesscriptfunctions_console.cpp:19249
namespace f4m_14052aa80 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class PlayerCharacter {
public:
    void PlayerCharacter_PassTime(int32_t hours, bool unk);  // passes game time for the player
};

extern PlayerCharacter* pPlayer_f;  // the player


// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "PassTime", opcode 0x295; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Passes the given number of hours; zero or negative values do nothing.
bool Cmd_PassTime_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                          TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                          uint32_t& offset)
{
    int32_t hours = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &hours)) {
        return false;
    }
    if (hours > 0) {
        pPlayer_f->PlayerCharacter_PassTime(hours, false);
    }
    return true;
}
}   // namespace f4m_14052aa80

// @f4 0x14052aaf0
// Script::LinkLocations   tesscriptfunctions_console.cpp:19283
namespace f4m_14052ab00 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class BGSKeyword;

class BGSLocation {
public:
    void BGSLocation_AddLocationLink(BGSLocation* other, BGSKeyword* keyword);  // links two locations under a keyword
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "LinkLocations", opcode 0x296; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Links the two given locations under the given keyword.
bool Cmd_LinkLocations_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    BGSLocation* first = NULL;
    BGSLocation* second = NULL;
    BGSKeyword* keyword = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first, &second, &keyword)) {
        return false;
    }
    if (first && second && keyword) {
        first->BGSLocation_AddLocationLink(second, keyword);
    }
    return true;
}
}   // namespace f4m_14052ab00

// @f4 0x14052ad60
// Script::SetLinkedRef   tesscriptfunctions_console.cpp:19372
namespace f4m_14052ad70 {
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class BGSKeyword;

class TESObjectREFR {
public:
    void TESObjectREFR_SetLinkedRef(TESObjectREFR* target, BGSKeyword* keyword);  // sets the linked reference for a keyword
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetLinkedRef" (reference function), opcode 0x298; this is the command's execute function, named the
// way the modding community
// names command handlers (Cmd_<command>_Execute).
// Links the calling reference to the target reference under the optional keyword.
bool Cmd_SetLinkedRef_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                              TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                              ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* target = NULL;
    BGSKeyword* keyword = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &target, &keyword)) {
        return false;
    }
    if (refObject) {
        refObject->TESObjectREFR_SetLinkedRef(target, keyword);
    }
    return true;
}
}   // namespace f4m_14052ad70

// @f4 0x14052af80
// Script::SetDebugScene   tesscriptfunctions_console.cpp:19455
namespace f4m_14052af90 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class BGSScene;

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetSceneForDebug", opcode 0x29a; this is the command's execute function,
// named the way the modding community names command handlers (Cmd_<command>_Execute).
// Reads its scene argument; this build does nothing further with it.
bool Cmd_SetSceneForDebug_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    BGSScene* scene = NULL;
    Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &scene);
    return true;
}
}   // namespace f4m_14052af90

// @f4 0x14052afe0
// Script::PreloadExterior   tesscriptfunctions_console.cpp:9160
namespace f4m_14052aff0 {
struct SCRIPT_PARAMETER;
class ScriptLocals;
class TESWorldSpace;


class DoorTeleportData
{
public:
    const NiPoint3& GetTeleportPosition();
    TESWorldSpace* GetTeleportWorldSpace();
};

struct OBJ_REFR
{
    NiPoint3 angle;
    float fAnglePad;
    NiPoint3 location;
    float fLocationPad;
    void* pObjectReference;
};

class TESObjectREFR
{
public:
    DoorTeleportData* GetTeleport() const;
    TESWorldSpace* GetWorldspace();

    char pad0[0xc0];
    OBJ_REFR data;
};

class TES
{
public:
    void PreloadWorld(TESWorldSpace* pWorld, int iX, int iY, bool bImmediate);
};

extern TES* tes_f;

class Script
{
public:
    static bool PreloadExterior(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams,
                                TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

inline int GetCellCoord(float fValue)
{
    float fWhole = (float)(int)fValue;
    return (int)(fValue - fWhole >= 0.0f ? fWhole : fWhole - 1.0f) >> 12;
}

bool Script::PreloadExterior(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams,
                             TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                             ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    if (apRefObject)
    {
        TESWorldSpace* pWorld;
        int iX;
        int iY;
        DoorTeleportData* pTeleport = apRefObject->GetTeleport();
        if (pTeleport && (pWorld = pTeleport->GetTeleportWorldSpace()) != 0)
        {
            iX = GetCellCoord(pTeleport->GetTeleportPosition().x);
            iY = GetCellCoord(pTeleport->GetTeleportPosition().y);
        }
        else
        {
            pWorld = apRefObject->GetWorldspace();
            iX = GetCellCoord(apRefObject->data.location.x);
            iY = GetCellCoord(apRefObject->data.location.y);
        }
        if (pWorld)
            tes_f->PreloadWorld(pWorld, iX, iY, false);
    }
    return true;
}
}   // namespace f4m_14052aff0

// @f4 0x14052b130
// Script::TestPathFunction   tesscriptfunctions_console.cpp:19532
namespace f4m_14052b140 {
// Always true (a trivial override).
bool Script_TestPathFunction()
{
    return true;
}
}   // namespace f4m_14052b140

// @f4 0x14052b140
// Script::ToggleMTRFunction   tesscriptfunctions_console.cpp:20304
namespace f4m_14052b150 {
extern void* DAT_1458e0ae0;
extern const char DAT_142ca0418[];
void ConsoleLog_PrintLine(void*, const char*);

bool Script_ToggleMTRFunction()
{
    ConsoleLog_PrintLine(DAT_1458e0ae0, DAT_142ca0418);
    return true;
}
}   // namespace f4m_14052b150

// @f4 0x14052b170
// Script::DynamicResolution   tesscriptfunctions_console.cpp:20447
namespace f4m_14052b180 {
struct ScriptParameter;
struct Script;
struct ScriptLocals;
class TESObjectREFR;
struct Console;
bool Script_ParseParameters(const ScriptParameter*, const uint8_t*, uint32_t*, TESObjectREFR*,
                   TESObjectREFR*, Script*, ScriptLocals*, ...);
void ConsoleLog_PrintLine(Console*, const char* format, ...);
extern Console* DAT_1458e0ae0;
extern const char DAT_142c4bb83[];
extern float DAT_143850cb8, DAT_143850cbc, DAT_143850cc0, DAT_143850cc4;
extern float DAT_143850cc8, DAT_143850ccc, DAT_143850cd0;
extern bool DAT_143850cd4, DAT_143850cd5, DAT_143850cd6;
extern int DAT_143850cdc;

bool Script_DynamicResolution(const ScriptParameter* parameters, const uint8_t* bytecode,
                   TESObjectREFR* subject, TESObjectREFR* parent, Script* script,
                   ScriptLocals* locals, double*, uint32_t* offset)
{
    char option[512], value[512], third[512], fourth[512];
    option[0] = value[0] = third[0] = fourth[0] = 0;
    if (parameters) {
        const bool extracted = Script_ParseParameters(parameters, bytecode, offset, subject, parent,
                                            script, locals, option, value, third, fourth);
        if (!extracted) return extracted;
    }
    if (option[0] == DAT_142c4bb83[0]) {
        ConsoleLog_PrintLine(DAT_1458e0ae0, "Dynamic resolution is width: %.2f, height: %.2f .\n Decrease speed: %.4f, increase speed : %.4f .\n",
                      DAT_143850cb8, DAT_143850cbc, DAT_143850ccc, DAT_143850cc8);
    } else if (!_strnicmp(option, "width", 5)) {
        DAT_143850cc0 = static_cast<float>(atof(value));
        ConsoleLog_PrintLine(DAT_1458e0ae0, "Dynamic width is now : %f.", DAT_143850cc0);
    } else if (!_strnicmp(option, "height", 6)) {
        DAT_143850cc4 = static_cast<float>(atof(value));
        ConsoleLog_PrintLine(DAT_1458e0ae0, "Dynamic height is now : %f.", DAT_143850cc4);
    } else if (!_strnicmp(option, "freeze", 6)) {
        const bool previous = DAT_143850cd5;
        DAT_143850cd5 = !previous;
        ConsoleLog_PrintLine(DAT_1458e0ae0, "Resolution is now %s.", previous ? "dynamic" : "frozen");
    } else if (!_strnicmp(option, "incSpeed", 4)) {
        DAT_143850cc8 = static_cast<float>(atof(value));
        ConsoleLog_PrintLine(DAT_1458e0ae0, "Increase speed is now : %f.", DAT_143850cc8);
    } else if (!_strnicmp(option, "decSpeed", 4)) {
        DAT_143850ccc = static_cast<float>(atof(value));
        ConsoleLog_PrintLine(DAT_1458e0ae0, "Decrease speed is now : %f.", DAT_143850ccc);
    } else if (!_strnicmp(option, "increase", 4)) {
        DAT_143850cd4 = true;
        ConsoleLog_PrintLine(DAT_1458e0ae0, "The dynamic resolution will now increase.");
    } else if (!_strnicmp(option, "decrease", 4)) {
        DAT_143850cd4 = false;
        ConsoleLog_PrintLine(DAT_1458e0ae0, "The dynamic resolution will now decrease.");
    } else if (!_strnicmp(option, "delta", 4)) {
        DAT_143850cd0 = static_cast<float>(atof(value));
        ConsoleLog_PrintLine(DAT_1458e0ae0, "The delta for movement detection is now %f.", DAT_143850cd0);
    } else if (!_strnicmp(option, "move", 4)) {
        const bool previous = DAT_143850cd6;
        DAT_143850cd6 = !previous;
        ConsoleLog_PrintLine(DAT_1458e0ae0, "The resolution only increase when the player is moving: %s.", previous ? "false" : "true");
    } else if (!_strnicmp(option, "pause", 5)) {
        DAT_143850cdc = atoi(value);
        ConsoleLog_PrintLine(DAT_1458e0ae0, "The resolution will now increase every %i frames.", DAT_143850cdc);
    }
    return true;
}
}   // namespace f4m_14052b180

// @f4 0x14052b5e0
// Script::SetBookViewport   tesscriptfunctions_console.cpp:20388
namespace f4m_14052b5f0 {
struct ScriptParameter;
struct Script;
struct ScriptLocals;
struct ScriptReference;
struct Console;

extern float fFPBookViewportX1; // viewport left
extern float fFPBookViewportX2; // viewport right
extern float fFPBookViewportY1; // viewport top
extern float fFPBookViewportY2; // viewport bottom
extern Console* DAT_1458e0ae0;
extern bool bResizeBookViewportThisFrame; // viewport values changed

bool Script_ParseParameters(const ScriptParameter* parameters, const uint8_t* bytecode,
                   uint32_t* offset, ScriptReference* callingReference,
                   ScriptReference* containingReference, Script* script,
                   ScriptLocals* locals, ...);
void ConsoleLog_PrintLine(Console* console, const char* format, ...);

bool Script_SetBookViewport(const ScriptParameter* parameters, const uint8_t* bytecode,
                   ScriptReference* callingReference, ScriptReference* containingReference,
                   Script* script, ScriptLocals* locals, void* result, uint32_t* offset)
{
    if (!Script_ParseParameters(parameters, bytecode, offset, callingReference,
                        containingReference, script, locals, &fFPBookViewportX1,
                        &fFPBookViewportX2, &fFPBookViewportY1, &fFPBookViewportY2))
    {
        return false;
    }

    ConsoleLog_PrintLine(DAT_1458e0ae0, "Changed viewport values x1= %0.2f x2= %0.2f y1=%0.2f y2=%0.2f",
                  fFPBookViewportX1, fFPBookViewportX2, fFPBookViewportY1, fFPBookViewportY2);
    bResizeBookViewportThisFrame = true;
    return true;
}
}   // namespace f4m_14052b5f0

// @f4 0x14052b6c0
// Script::SetBookOffset   tesscriptfunctions_console.cpp:20413
namespace f4m_14052b6d0 {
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

extern uint32_t uiBookOffsetX;  // book text offset, x
extern uint32_t uiBookOffsetY;  // book text offset, y
extern bool bSetBookOffsetOverride;      // set once the book offset has been changed

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetBookOffset" (short name "setbookoffset", help "Set the text display offset on a book"), opcode
// 0x301; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Sets the book text offset from its optional x and y arguments and reports the values on the console.
bool Cmd_SetBookOffset_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &uiBookOffsetX, &uiBookOffsetY)) {
        return false;
    }
    bSetBookOffsetOverride = true;
    DAT_1458e0ae0->ConsoleLog_PrintLine("Changed Book offset values x=%u y=%u", uiBookOffsetX, uiBookOffsetY);
    return true;
}
}   // namespace f4m_14052b6d0

// @f4 0x14052b750
// Script::ToggleMTRDeferredLightsFunction   tesscriptfunctions_console.cpp:20546
namespace f4m_14052b760 {
extern const char DAT_142c9cab4[];
extern void* DAT_1458e0ae0;

void ConsoleLog_PrintLine(void*, const char*, const char*);

bool Script_ToggleMTRDeferredLightsFunction()
{
    ConsoleLog_PrintLine(DAT_1458e0ae0, "Multi-threaded Deferred Lights Rendering is %s", DAT_142c9cab4);
    return true;
}
}   // namespace f4m_14052b760

// @f4 0x14052b780
// Script::SetNumMTRJobsFunction   tesscriptfunctions_console.cpp:21598
namespace f4m_14052b790 {
extern void* DAT_1458e0ae0;
extern const char DAT_142ca0898[];
void ConsoleLog_PrintLine(void*, const char*);

bool Script_SetNumMTRJobsFunction()
{
    ConsoleLog_PrintLine(DAT_1458e0ae0, DAT_142ca0898);
    return true;
}
}   // namespace f4m_14052b790

// @f4 0x14052b7b0
// Script::SwitchSkeletonFunction   tesscriptfunctions_console.cpp:21636
namespace f4m_14052b7c0 {
struct Localm18;
struct Arg2;

struct Localm18
{
	unsigned int u0;
	char pad04[0xc];
};

struct Arg2
{
	char pad00[0x1a];
	unsigned char u1a;
};

unsigned char Script_ParseParameters(unsigned __int64, unsigned __int64, unsigned __int64, Arg2*, unsigned __int64, unsigned __int64, unsigned __int64, void*);
unsigned __int64 Actor_SetHasChargenSkeleton(Arg2*, unsigned char, unsigned char);

unsigned char Script_SwitchSkeletonFunction(unsigned __int64 auiArg0, unsigned __int64 auiArg1, Arg2* apArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, void*, unsigned __int64 auiArg7)
{
	Localm18 kLocalm18;
	kLocalm18.u0 = 0;
	unsigned char r0 = Script_ParseParameters(auiArg0, auiArg1, auiArg7, apArg2, auiArg3, auiArg4, auiArg5, &kLocalm18);
	unsigned __int64 v2;
	v2 = r0;
	if ((unsigned char)r0)
	{
	unsigned __int64 v1;
	v1 = r0;
	if (apArg2)
	{
	unsigned __int64 v0;
	v0 = r0;
	if ((apArg2->u1a == 0x41 ? apArg2 : 0))
	{
	unsigned __int64 r1 = Actor_SetHasChargenSkeleton(apArg2, kLocalm18.u0 > 0, 1);
	v0 = r1;
	}
	v1 = v0;
	}
	v2 = v1;
	}
	return 1;
}
}   // namespace f4m_14052b7c0

// @f4 0x14052b840
// Script::DumpPowerGridsFunction   tesscriptfunctions_console.cpp:21715
namespace f4m_14052b850 {
uint64_t ConsoleLog_PrintLine(uint64_t, uint64_t);
uint64_t Workshop_DumpPowerGrids(uint64_t);

extern uint64_t DAT_1458e0ae0;
extern unsigned char DAT_142ca0940[];

uint8_t Script_DumpPowerGridsFunction(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (arg3 == 0) {
        const uint64_t value1 = DAT_1458e0ae0;
        const uint64_t callResult1 = ConsoleLog_PrintLine(value1, reinterpret_cast<uintptr_t>(DAT_142ca0940));
        return 1;
    }
    const uint64_t callResult1 = Workshop_DumpPowerGrids(arg3);
    if (static_cast<uint8_t>(callResult1) != 0) {
        return 1;
    }
    const uint64_t value2 = DAT_1458e0ae0;
    ConsoleLog_PrintLine(value2, reinterpret_cast<uintptr_t>(DAT_142ca0940));
    return 1;
}
}   // namespace f4m_14052b850

// @f4 0x14052b880
// Script::SetBoneTintRegionFunction   tesscriptfunctions_console.cpp:21733
namespace f4m_14052b890 {
class ConsoleLog;
struct SCRIPT_PARAMETER;
enum SEX {};
class Script;
class ScriptLocals;
class TESActorBase;
class TESObjectREFR;
class TESRace;
namespace BGSCharacterMorph {
class FacialBoneRegion;
}
namespace BSFaceGenUtils { void AddBoneTint(TESObjectREFR *, int); }
bool Script_SetBoneTintRegionFunction(uint8_t *a1,char *a2,uint8_t *a3,uint8_t *a4, uint8_t *a5,uint8_t *a6,float *a7,uint32_t *a8);
class ConsoleLog {
public:
    void PrintLine(char const *, ...);
};
class Script {
public:
    static bool ParseParameters(SCRIPT_PARAMETER const *, char const *, unsigned int &, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, ...);
};
class TESActorBase {
public:
    SEX GetSex() const;
};
class TESRace {
public:
    BGSCharacterMorph::FacialBoneRegion * GetFacialBoneRegionByIndex(SEX, unsigned int) const;
};

extern uint8_t * DAT_1458e0ae0;
extern __declspec(thread) char Script_m_bSystemOutput;

bool Script_SetBoneTintRegionFunction(uint8_t *a1,char *a2,uint8_t *a3,uint8_t *a4, uint8_t *a5,uint8_t *a6,float *a7,uint32_t *a8)
{
    bool v1;
    uint32_t SVar2;
    uint8_t *self;
    uint8_t *v3;
    uint8_t *this_00;
    uint32_t home_18;

    if (a3 != (uint8_t *)0x0) {
        home_18 = 0x7fffffff;
        v1 = Script::ParseParameters((SCRIPT_PARAMETER const *)(a1), (char const *)(a2), *(unsigned int *)(a8), (TESObjectREFR *)(a3), (TESObjectREFR *)(a4), (Script *)(a5), (ScriptLocals *)(a6), &home_18);
        if (!v1) {
            return false;
        }
        self = (uint8_t *)(*(uint64_t (**)(uint8_t *))(*(int64_t *)a3 + 0x488))(a3);
        this_00 = *(uint8_t **)(a3 + 0xe0);
        if ((this_00 == (uint8_t *)0x0) || (this_00[0x1a] != (uint8_t)0x2d)) {
            this_00 = (uint8_t *)0x0;
        }
        if ((self != (uint8_t *)0x0) && (this_00 != (uint8_t *)0x0)) {
            SVar2 = ((uint32_t)(((TESActorBase *)(this_00))->GetSex()));
            v3 = ((uint8_t *)(((TESRace *)(self))->GetFacialBoneRegionByIndex((SEX)(SVar2), home_18)));
            if (v3 != (uint8_t *)0x0) {
                BSFaceGenUtils::AddBoneTint((TESObjectREFR *)(a3), *(int *)(v3 + 0x88));
                return true;
            }
        }
    }
    else {
        if (Script_m_bSystemOutput != '\0') {
            ((ConsoleLog *)(DAT_1458e0ae0))->PrintLine((char const *)("No Reference Selected"));
        }
    }
    return true;
}
}   // namespace f4m_14052b890

// @f4 0x14052b990
// Script::GetHelloorGreeting   tesscriptfunctions_console.cpp:21672
namespace f4m_14052b9a0 {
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
class TESTopicInfo;

extern PlayerCharacter* pPlayer_f;  // the player
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;    // a reference whose greeting goes through the dialogue manager
extern void* DAT_1458d0778;             // the dialogue manager

// Finds a dialogue topic info of a category/subtype for a speaker and target.
TESTopicInfo* BGSStoryTeller_GetRunningQuestTopicInfo(void* manager, uint32_t category, uint32_t subtype, PlayerCharacter* speaker,
                            TESObjectREFR* target, void* unk1, void* unk2, void* unk3);
TESTopicInfo* TESObjectREFR_GetTopicInfoForPlayerGreeting(TESObjectREFR* speaker);  // the speaker's hello/greeting
const char* TESObjectREFR_GetDisplayFullName(void* form);                // a form's display name

// A form's id (+0x14).
inline uint32_t FormIDOf(const void* form)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const char*>(form) + 0x14);
}

// src: STRING "GetHelloorGreeting" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Finds the calling reference's hello/greeting for the given actor and, when console echo is on, prints it.
bool Cmd_GetHelloorGreeting_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                    TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                    ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* actor = NULL;
    if (!refObject || !Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &actor)) {
        return false;
    }
    TESTopicInfo* greeting;
    if (refObject == TESObjectREFR_pPlayerRefr && actor) {
        greeting = BGSStoryTeller_GetRunningQuestTopicInfo(DAT_1458d0778, 7, 0x76, pPlayer_f, actor, NULL, NULL, NULL);
    } else {
        greeting = TESObjectREFR_GetTopicInfoForPlayerGreeting(refObject);
    }
    if (Script_m_bSystemOutput && actor) {
        if (greeting) {
            ConsoleLog* console = DAT_1458e0ae0;
            console->ConsoleLog_PrintLine("%s (%08X) has hello/greeting (%08x) for this actor  %s (%08X)",
                                         TESObjectREFR_GetDisplayFullName(refObject), FormIDOf(refObject), FormIDOf(greeting),
                                         TESObjectREFR_GetDisplayFullName(actor), FormIDOf(actor));
        } else {
            const uint32_t speakerID = FormIDOf(refObject);
            ConsoleLog* console = DAT_1458e0ae0;
            console->ConsoleLog_PrintLine("%s (%08X) has no hello/greeting for this actor  %s (%08X)",
                                   TESObjectREFR_GetDisplayFullName(refObject), speakerID, TESObjectREFR_GetDisplayFullName(actor), FormIDOf(actor));
        }
    }
    return true;
}
}   // namespace f4m_14052b9a0

// @f4 0x14052bb30
// Script::RefreshFunction   tesscriptfunctions_console.cpp:19884
namespace f4m_14052bb40 {
// Always true (a trivial override).
bool Script_RefreshFunction()
{
    return true;
}
}   // namespace f4m_14052bb40

// @f4 0x14052bb40
// Script::TestLoadingMenuFunction   tesscriptfunctions_console.cpp:20580
namespace f4m_14052bb50 {
// Always true (a trivial override).
bool Script_TestLoadingMenuFunction()
{
    return true;
}
}   // namespace f4m_14052bb50

// @f4 0x14052bb50
// Script::RecalcInstanceDataFunction   tesscriptfunctions_console.cpp:20605
namespace f4m_14052bb60 {
// Always true (a trivial override).
bool Script_RecalcInstanceDataFunction()
{
    return true;
}
}   // namespace f4m_14052bb60

// @f4 0x14052bb60
// Script::SetPyConsoleFunction   tesscriptfunctions_console.cpp:20651
namespace f4m_14052bb70 {
// Always true (a trivial override).
bool Script_SetPyConsoleFunction()
{
    return true;
}
}   // namespace f4m_14052bb70

// @f4 0x14052bb70
// Script::SetLuaConsoleFunction   tesscriptfunctions_console.cpp:20669
namespace f4m_14052bb80 {
// Always true (a trivial override).
bool Script_SetLuaConsoleFunction()
{
    return true;
}
}   // namespace f4m_14052bb80

// @f4 0x14052bb80
// Script::DismemberActor   tesscriptfunctions_console.cpp:20133
namespace f4m_14052bb90 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;

// Script::ExtractArgs (variadic: one output pointer per parameter)
bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset, TESObjectREFR* thisObj,
                   TESObjectREFR* containingObj, Script* script, ScriptLocals* locals, ...);

// Execute handler of the "DismemberActor" ("dismember") console command, parameters "Bone Name, SegmentID, Cut Offset".
// src: the command's name strings in the executable (its script-function table entry points here)
bool Cmd_DismemberActor_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
                                TESObjectREFR* containingObj, Script* script, ScriptLocals* locals, float& result,
                                uint32_t& opcodeOffset)
{
    char boneName[512] = { 0 };
    uint32_t segmentID = 0;
    float cutOffset = 0.0f;
    if (Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, script, locals, boneName, &segmentID, &cutOffset)) {
        return true;
    }
    return false;
}
}   // namespace f4m_14052bb90

// @f4 0x14052bc50
// Script::ToggleReferencePose   tesscriptfunctions_console.cpp:20263
namespace f4m_14052bc60 {
// Always true (a trivial override).
bool Script_ToggleReferencePose()
{
    return true;
}
}   // namespace f4m_14052bc60

// @f4 0x14052bc60
// Script::PlayEventCamera   tesscriptfunctions_console.cpp:21399
namespace f4m_14052bc70 {
uint64_t Script_ParseParameters(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t PlayerCamera_PlayDialogueCameraEventCam(uint64_t, uint64_t, uint64_t, uint64_t);

extern uint64_t DAT_1458ceb28;

uint8_t Script_PlayEventCamera(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6, uint64_t arg7, uint64_t arg8)
{
    uint64_t outputValue1;
    uint64_t outputValue2;
    outputValue1 = static_cast<uint64_t>(0);
    outputValue2 = static_cast<uint64_t>(0);
    const uint64_t callResult1 = Script_ParseParameters(arg1, arg2, arg8, arg3, arg4, arg5, arg6, reinterpret_cast<uintptr_t>(&outputValue1), reinterpret_cast<uintptr_t>(&outputValue2));
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        const uint64_t value4 = outputValue1;
        if (!(value4 == 0)) {
            const uint8_t value5 = *reinterpret_cast<const uint8_t*>(value4 + 0x1a);
            if (!(value5 != 0x63)) {
                const uint64_t value6 = outputValue2;
                const uint64_t value7 = DAT_1458ceb28;
                PlayerCamera_PlayDialogueCameraEventCam(value7, value4, value6, value6);
                return 1;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_14052bc70

// @f4 0x14052bcf0
// Script::HasSharedPowerGridFunction   tesscriptfunctions_console.cpp:20694
namespace f4m_14052bd00 {
struct Localm88;

struct Member10_Localm88
{
	char data[0x8];
};

struct Localm88
{
	unsigned __int64 u0;
	char pad08[0x8];
	Member10_Localm88 k10;
	char pad18[0x68];
};

unsigned char Script_ParseParameters(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, void*);
void ConditionCheckParams_ctor(void*, unsigned __int64);
unsigned char Script_HasSharedPowerGridConditionFunction(void*, unsigned __int64, unsigned int, unsigned __int64);

unsigned char Script_HasSharedPowerGridFunction(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, unsigned __int64 auiArg6, unsigned __int64 auiArg7)
{
	Localm88 kLocalm88;
	kLocalm88.u0 = 0;
	unsigned char r0 = Script_ParseParameters(auiArg0, auiArg1, auiArg7, auiArg2, auiArg3, auiArg4, auiArg5, &kLocalm88);
	if ((unsigned char)r0)
	{
	ConditionCheckParams_ctor(&kLocalm88.k10, auiArg2);
	unsigned char r2 = Script_HasSharedPowerGridConditionFunction(&kLocalm88.k10, kLocalm88.u0, 0, auiArg6);
	return (unsigned char)r2;
	}
	return 1;
}
}   // namespace f4m_14052bd00

// @f4 0x14052bd90
// Script::SetPersistLocFunction   tesscriptfunctions_console.cpp:19954
namespace f4m_14052bda0 {
// Always true (a trivial override).
bool Script_SetPersistLocFunction()
{
    return true;
}
}   // namespace f4m_14052bda0

// @f4 0x14052bda0
// Script::SetLocRefTypeFunction   tesscriptfunctions_console.cpp:19994
namespace f4m_14052bdb0 {
// Always true (a trivial override).
bool Script_SetLocRefTypeFunction()
{
    return true;
}
}   // namespace f4m_14052bdb0

// @f4 0x14052bdb0
// Script::ShowLocDataFunction   tesscriptfunctions_console.cpp:20035
namespace f4m_14052bdc0 {
// Always true (a trivial override).
bool Script_ShowLocDataFunction()
{
    return true;
}
}   // namespace f4m_14052bdc0

// @f4 0x14052bdc0
// Script::ReserveLocFunction   tesscriptfunctions_console.cpp:20096
namespace f4m_14052bdd0 {
// Always true (a trivial override).
bool Script_ReserveLocFunction()
{
    return true;
}
}   // namespace f4m_14052bdd0

// @f4 0x14052bdd0
// Script::UpdateAwakeSound   tesscriptfunctions_console.cpp:20719
namespace f4m_14052bde0 {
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

// The reference as an actor (form type 0x41), or NULL.
inline Actor* AsActor(TESObjectREFR* ref)
{
    return reinterpret_cast<const uint8_t*>(ref)[0x1A] == 0x41 ? reinterpret_cast<Actor*>(ref) : NULL;
}

void ActorSounds_UpdateAwakeSound(Actor* actor);                                  // updates the actor's awake sound
void ActorSounds_FadeAwakeSound(Actor* actor, float volume, uint16_t fadeTime); // fades it
void ActorSounds_PauseAwakeSound(Actor* actor);                                  // pauses it
void ActorSounds_StopAwakeSound(Actor* actor);                                  // stops it
void ActorSounds_ResumeAwakeSound(Actor* actor);                                  // resumes it

// src: STRING "UpdateAwakeSound" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Controls the calling actor's awake sound: no command updates it; "fade <volume> <time>", "pause", "stop" and
// "resume" do what they say; anything else lists the commands.
bool Cmd_UpdateAwakeSound_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char command[512] = "";
    char volumeText[512] = "";
    char timeText[512] = "";
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, command,
                      volumeText, timeText) && refObject) {
        Actor* actor = AsActor(refObject);
        if (actor) {
            if (!command[0]) {
                ActorSounds_UpdateAwakeSound(actor);
            } else if (_stricmp(command, "fade") == 0) {
                const float volume = static_cast<float>(atof(volumeText));
                const float clamped = volume > 1.0f ? 1.0f : (volume >= 0.0f ? volume : 0.0f);
                const uint16_t parsedTime = static_cast<uint16_t>(atoi(timeText));
                const uint16_t time = parsedTime > 0xFFFF ? 0xFFFF : parsedTime;
                ActorSounds_FadeAwakeSound(actor, clamped, time);
            } else if (_stricmp(command, "pause") == 0) {
                ActorSounds_PauseAwakeSound(actor);
            } else if (_stricmp(command, "stop") == 0) {
                ActorSounds_StopAwakeSound(actor);
            } else if (_stricmp(command, "resume") == 0) {
                ActorSounds_ResumeAwakeSound(actor);
            } else {
                DAT_1458e0ae0->ConsoleLog_PrintLine("Valid UAS commands: %s <float> <int>, %s, %s, %s", "fade", "pause", "stop", "resume");
            }
        }
    }
    return true;
}
}   // namespace f4m_14052bde0

// @f4 0x14052c010
// Script::PrintAudioDeviceInfo   tesscriptfunctions_console.cpp:20771
namespace f4m_14052c020 {
extern "C" void* BSAudioManager_QInstance();
extern "C" void* BSAudioManager_QPlatformInstance();
extern "C" void ConsoleLog_PrintLine(void* a, const char* b);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* DAT_1458e0ae0;
extern "C" char DAT_142c4bb83;
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Str_14052c020 {
    void* data;
    uint32_t size;
};

extern "C" bool Script_PrintAudioDeviceInfo()
{
    Str_14052c020 str;
    str.data = nullptr;
    str.size = 0;
    BSAudioManager_QInstance();
    void* rax = BSAudioManager_QPlatformInstance();
    void** vtbl = *reinterpret_cast<void***>(rax);
    reinterpret_cast<void(*)(void*, Str_14052c020*)>(vtbl[0xc])(rax, &str);
    void* p = str.data;
    void* rcx = DAT_1458e0ae0;
    const char* rdx = &DAT_142c4bb83;
    if (p != nullptr) {
        rdx = static_cast<const char*>(p);
    }
    ConsoleLog_PrintLine(rcx, rdx);
    void* rbx = str.data;
    if (rbx != nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, rbx, false);
    }
    return true;
}
}   // namespace f4m_14052c020

// @f4 0x14052c0a0
// Script::SetHarvestedFunction   tesscriptfunctions_console.cpp:20788
namespace f4m_14052c0b0 {
// src: PC_PDB_2019 TESForm (the members this function uses)
class TESForm {
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual const char* Unk1d0();

    uint32_t GetFormID() const { return iFormID; }

    void* sourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// src: PC_PDB_2019 TESObjectREFR
class TESObjectREFR : public TESForm {
};

// src: PC_PDB_2019 TESProduceForm, f4decomp_symbols.json
class TESProduceForm {
public:
    static bool SetHarvested(TESObjectREFR* apRef, bool abHarvested);
};

// The console's text log.  src: f4decomp_symbols.json (ConsoleLog::PrintLine)
class ConsoleLog {
public:
    static ConsoleLog* GetSingleton();
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* DAT_1458e0ae0;

inline ConsoleLog* ConsoleLog::GetSingleton()
{
    return DAT_1458e0ae0;
}

struct SCRIPT_PARAMETER;
class ScriptLocals;

// A script.  src: PC_PDB_2019 Script, f4decomp_symbols.json
class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, uint32_t& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool SetHarvestedFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

// src: PC_PDB_2019 0x14052c0b0
bool Script::SetHarvestedFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    int32_t iargument = 0;
    bool bResult = false;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iargument)) {
        bResult = TESProduceForm::SetHarvested(apRefObject, iargument != 0);
        if (!bResult) {
            ConsoleLog::GetSingleton()->PrintLine("SetHarvested: %s (%08X) is not a Produce form", apRefObject->Unk1d0(), apRefObject->GetFormID());
        }
    }
    return bResult;
}
}   // namespace f4m_14052c0b0

// @f4 0x14052c180
// Script::PauseSceneFunction   tesscriptfunctions_console.cpp:20814
namespace f4m_14052c190 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;
class ConsoleLog {
public:
    void PrintLine(const char* apFormat, ...);
};
extern ConsoleLog* DAT_1458e0ae0;   // ConsoleLog singleton
class BGSScene {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b(); virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b(); virtual void v1c(); virtual void v1d(); virtual void v1e(); virtual void v1f();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v2a(); virtual void v2b(); virtual void v2c(); virtual void v2d(); virtual void v2e(); virtual void v2f();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
    virtual void v38(); virtual void v39();
    virtual const char* GetFormEditorID() const;   // 1d0
    enum { kPaused = 4 };
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t uiFlags;   // 28
};
class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool PauseSceneFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x14052c190
bool Script::PauseSceneFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset) {
    BGSScene* pscene = 0;
    int iflag = 0;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pscene, &iflag)) {
        if (pscene) {
            if (iflag)
                pscene->uiFlags |= BGSScene::kPaused;
            else
                pscene->uiFlags &= ~BGSScene::kPaused;
            ConsoleLog* pLog = DAT_1458e0ae0;
            pLog->PrintLine("Scene '%s' is now %s.", pscene->GetFormEditorID(), iflag ? "paused" : "unpaused");
        }
        return true;
    }
    return false;
}
}   // namespace f4m_14052c190

// @f4 0x14052c570
// Script::CombineLoadedObjectsFunction   tesscriptfunctions_console.cpp:20934
namespace f4m_14052c580 {
// Always true (a trivial override).
bool Script_CombineLoadedObjectsFunction()
{
    return true;
}
}   // namespace f4m_14052c580

// @f4 0x14052c580
// Script::ShowCombinedObjectsFunction   tesscriptfunctions_console.cpp:21127
namespace f4m_14052c590 {
// Always true (a trivial override).
bool Script_ShowCombinedObjectsFunction()
{
    return true;
}
}   // namespace f4m_14052c590

// @f4 0x14052c590
// Script::ShowMeshLODFunction   tesscriptfunctions_console.cpp:21160
namespace f4m_14052c5a0 {
// Always true (a trivial override).
bool Script_ShowMeshLODFunction()
{
    return true;
}
}   // namespace f4m_14052c5a0

// @f4 0x14052c5a0
// Script::ForceKillSound   tesscriptfunctions_console.cpp:21256
namespace f4m_14052c5b0 {
// Script::ForceKillSound — stop one sound or all sounds after parsing script parameters. // src: PDB 1.10.155
bool Script_ParseParameters(void* apParameters, void* apCompiledParams, void* auiOffset, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* auSoundID);
void* BSAudioManager_QInstance();
void BSAudioManager_KillAll(void* apInstance, bool abImmediate, unsigned int auiWaitMs);
void BSAudioManager_NonForwardingRelease(void* apInstance, unsigned int auiSoundID, bool abForce);

bool ForceKillSound(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    unsigned int soundID[4];
    soundID[0] = 0;

    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, soundID))
        return false;

    if (soundID[0] == 0)
    {
        void* manager = BSAudioManager_QInstance();
        BSAudioManager_KillAll(manager, false, 1000u);
        return true;
    }
    void* manager = BSAudioManager_QInstance();
    BSAudioManager_NonForwardingRelease(manager, soundID[0], true);
    return true;
}
}   // namespace f4m_14052c5b0

// @f4 0x14052c7c0
// Script::FireAssertFunction   tesscriptfunctions_console.cpp:21325
namespace f4m_14052c7d0 {
struct SCRIPT_PARAMETER; // src: PDB 1.10.155
struct TESObjectREFR; // src: PDB 1.10.155
struct Script; // src: PDB 1.10.155
struct ScriptLocals; // src: PDB 1.10.155

// ParseParameters: src: PDB 1.10.155
char __fastcall Script_ParseParameters(
    const SCRIPT_PARAMETER* apParameters,
    const char* apCompiledParams,
    unsigned int* auiOffset,
    TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer,
    Script* apScript,
    ScriptLocals* apScriptLocals,
    char* assertText,
    int* ialsoCrash);

// memset_f (memset)
void* __fastcall memset_f(void* dest, int c, size_t count);

// Script::FireAssertFunction // src: PDB 1.10.155
char __fastcall Script_FireAssertFunction(
    const SCRIPT_PARAMETER* apParameters,
    const char* apCompiledParams,
    TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer,
    Script* apScript,
    ScriptLocals* apScriptLocals,
    float* afReturnValue,
    unsigned int* auiOffset)
{
    int ialsoCrash[1]; // [rsp+50h] [rbp-218h]
    char assertText[512]; // [rsp+60h] [rbp-208h]

    assertText[0] = 0;
    memset_f(&assertText[1], 0, 0x1FF);
    ialsoCrash[0] = 0;
    if (Script_ParseParameters(
            apParameters,
            apCompiledParams,
            auiOffset,
            apRefObject,
            apContainer,
            apScript,
            apScriptLocals,
            assertText,
            ialsoCrash)) {
        if (ialsoCrash[0] != 0) {
            int* pCrash = 0;
            *pCrash = 0;
        }
        return 1;
    }
    return 0;
}
}   // namespace f4m_14052c7d0

// @f4 0x14052c890
// Script::ForcePersistentFunction   tesscriptfunctions_console.cpp:21362
namespace f4m_14052c8a0 {
struct Console;
struct PersistenceManager;
struct ScriptParameter;
struct ExtraDataList;
struct ObjectReference;
struct Cell;
struct BaseObject;
struct LoadedReferenceData;
struct InventoryList;

struct EventSinkArray
{
    void** entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t size;
};

struct ActorValueEvents
{
    EventSinkArray sinks;
    EventSinkArray pendingAdds;
    EventSinkArray pendingRemovals;
    uint64_t lock;
    bool notifying;
};

struct __declspec(align(16)) AlignedPoint
{
    float x;
    float y;
    float z;
};

struct ReferencePlacement
{
    AlignedPoint rotation;
    AlignedPoint position;
    BaseObject* baseObject;
};

struct ObjectReference
{
    typedef void (*VirtualFunction)();
    typedef const char* (*GetEditorIdFunction)(const ObjectReference*);
    enum { kGetEditorId = 0x3a };

    VirtualFunction* formVtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t formType;
    void* handleVtable;
    uint32_t handleRefCount;
    void* graphInactiveSinkVtable;
    void* graphEventSinkVtable;
    void* inventorySinkVtable;
    void* animationGraphVtable;
    void* keywordVtable;
    void* actorValueOwnerVtable;
    ActorValueEvents actorValueEvents;
    Cell* parentCell;
    ReferencePlacement placement;
    LoadedReferenceData* loadedData;
    InventoryList* inventory;
    ExtraDataList* extraData;

    const char* GetEditorId() const
    {
        return reinterpret_cast<GetEditorIdFunction>(formVtable[kGetEditorId])(this);
    }
};

extern Console* DAT_1458e0ae0;
extern PersistenceManager* DAT_1458d0888;

bool ExtraDataList_IsPromotedRefOwner(ExtraDataList* extraData, ObjectReference* reference);
void BGSDynamicPersistenceManager_PromoteReference(PersistenceManager* manager, ObjectReference* reference, ObjectReference* owner);
void BGSDynamicPersistenceManager_DemoteReference(PersistenceManager* manager, ObjectReference* reference, ObjectReference* owner, bool forced);
void ConsoleLog_PrintLine(Console* console, const char* format, ...);

inline void PrintPersistenceChange(ObjectReference* reference, const char* format)
{
    uint32_t formId = reference->formId;
    Console* console = DAT_1458e0ae0;
    ConsoleLog_PrintLine(console, format, reference->GetEditorId(), formId);
}

bool Script_ForcePersistentFunction(const ScriptParameter* parameters, const uint8_t* bytecode, ObjectReference* reference)
{
    if (reference)
    {
        if (ExtraDataList_IsPromotedRefOwner(reference->extraData, reference))
        {
            BGSDynamicPersistenceManager_DemoteReference(DAT_1458d0888, reference, reference, false);
            PrintPersistenceChange(reference, "%s(%08X) is no longer forced to be persistent");
        }
        else
        {
            BGSDynamicPersistenceManager_PromoteReference(DAT_1458d0888, reference, reference);
            PrintPersistenceChange(reference, "%s(%08X) is now forced to be persistent");
        }
    }
    return false;
}
}   // namespace f4m_14052c8a0

// @f4 0x14052c940
// Script::ChangeStanceFunction   tesscriptfunctions_console.cpp:21437
namespace f4m_14052c950 {
// Always false (a trivial override).
bool Script_ChangeStanceFunction()
{
    return false;
}
}   // namespace f4m_14052c950

// @f4 0x14052c950
// Script::AuditionSoundDescriptor   tesscriptfunctions_console.cpp:15768
namespace f4m_14052c960 {
// Always true (a trivial override).
bool Script_AuditionSoundDescriptor()
{
    return true;
}
}   // namespace f4m_14052c960

// @f4 0x14052c960
// Script::PushSoundCategorySnapshot   tesscriptfunctions_console.cpp:21488
namespace f4m_14052c970 {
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

class BGSSoundCategorySnapshot : public TESForm {
};

void TESAudio_PushCategorySnapshot(BGSSoundCategorySnapshot* snapshot, float seconds);  // pushes a sound category snapshot
void TESAudio_RemoveCategorySnapshot(BGSSoundCategorySnapshot* snapshot);                 // removes a sound category snapshot

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "PushSoundCategorySnapshot" (short name "PSCS", help "Push the given Sound Category Snapshot to the
// stack."), opcode 0x2ba; this is the command's execute function, named the way the modding community names command
// handlers (Cmd_<command>_Execute).
// Pushes the given sound category snapshot over the given time (default 1 second); any other form is reported on the
// console and refused.
bool Cmd_PushSoundCategorySnapshot_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                           TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                           ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* form = NULL;
    float seconds = 1.0f;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &form, &seconds)) {
        if (form && form->cFormType == 0x98) {
            TESAudio_PushCategorySnapshot(static_cast<BGSSoundCategorySnapshot*>(form), seconds);
            return true;
        }
        DAT_1458e0ae0->ConsoleLog_PrintLine("Parameter must be a Sound Category Snapshot form.");
    }
    return false;
}
}   // namespace f4m_14052c970

// @f4 0x14052ca00
// Script::RemoveSoundCategorySnapshot   tesscriptfunctions_console.cpp:21518
namespace f4m_14052ca10 {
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

class BGSSoundCategorySnapshot : public TESForm {
};

void TESAudio_PushCategorySnapshot(BGSSoundCategorySnapshot* snapshot, float seconds);  // pushes a sound category snapshot
void TESAudio_RemoveCategorySnapshot(BGSSoundCategorySnapshot* snapshot);                 // removes a sound category snapshot

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "RemoveSoundCategorySnapshot" (short name "RSCS", help "Remove the given Sound Category Snapshot from the
// stack."), opcode 0x2bb; this is the command's execute function, named the way the modding community names command
// handlers (Cmd_<command>_Execute).
// Removes the given sound category snapshot; any other form is reported on the console and refused.
bool Cmd_RemoveSoundCategorySnapshot_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                             TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                             ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* form = NULL;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &form)) {
        if (form && form->cFormType == 0x98) {
            TESAudio_RemoveCategorySnapshot(static_cast<BGSSoundCategorySnapshot*>(form));
            return true;
        }
        DAT_1458e0ae0->ConsoleLog_PrintLine("Parameter must be a Sound Category Snapshot form.");
    }
    return false;
}
}   // namespace f4m_14052ca10

// @f4 0x14052ca90
// Script::BuildAnimationDataFunction   tesscriptfunctions_console.cpp:21556
namespace f4m_14052caa0 {
// Always false (a trivial override).
bool Script_BuildAnimationDataFunction()
{
    return false;
}
}   // namespace f4m_14052caa0

// @f4 0x14052caa0
// Script::CaptureNextFrameGPU   tesscriptfunctions_console.cpp:21811
namespace f4m_14052cab0 {
// Always true (a trivial override).
bool Script_CaptureNextFrameGPU()
{
    return true;
}
}   // namespace f4m_14052cab0

// @f4 0x14052cab0
// Script::TogglePreCulling   tesscriptfunctions_console.cpp:9215
namespace f4m_14052cac0 {
extern "C" bool BSPreCulledObjects_QWantEnabled();
extern "C" void BSPreCulledObjects_SetWantEnabled(bool value);
extern "C" bool BSPreCulledObjects_QTempDisabled();
extern "C" bool BSPreCulledObjects_QEnabled();
extern "C" void ConsoleLog_PrintLine(void* self, const char* fmt, ...);
extern "C" void* DAT_1458e0ae0;
extern "C" const char DAT_142c9e5d8[];

extern "C" bool Script_TogglePreCulling()
{
    bool v = BSPreCulledObjects_QWantEnabled();
    BSPreCulledObjects_SetWantEnabled(!v);
    if (BSPreCulledObjects_QWantEnabled() && BSPreCulledObjects_QTempDisabled()) {
        ConsoleLog_PrintLine(DAT_1458e0ae0, DAT_142c9e5d8);
        return true;
    }
    void* logger = DAT_1458e0ae0;
    const char* state = BSPreCulledObjects_QEnabled() ? "enabled" : "disabled";
    ConsoleLog_PrintLine(logger, "Pre-culling now %s.", state);
    return true;
}
}   // namespace f4m_14052cac0

// @f4 0x14052cb40
// Script::HideNonOccluders   tesscriptfunctions_console.cpp:9244
namespace f4m_14052cb50 {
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

class TES;
class PlayerCharacter;
class NiAVObject;

extern TES* tes_f;              // the world/cell manager
extern PlayerCharacter* pPlayer_f;  // the player

// An RGBA color.
struct HideNonOccludersColor {
    float r;  // 00
    float g;  // 04
    float b;  // 08
    float a;  // 0C
};

// What the inner callback works with: the mode and the two colors.
struct HideNonOccludersInner {
    uint32_t* mode;                 // 00
    HideNonOccludersColor* normal;  // 08
    HideNonOccludersColor* faded;   // 10
};

// What the outer callback works with: the occluder name and the inner capture.
struct HideNonOccludersOuter {
    void* name;                     // 00
    HideNonOccludersInner* inner;   // 08
};

// The scene array the cell keeps (+0x58: data, +0x68: count).
struct HideNonOccludersArray {
    NiAVObject** data;  // 00
    uint64_t unk08;     // 08
    uint32_t size;      // 10
};

void* BSFixedString_ctor_2(void* string, const char* text);  // makes a string from text; returns it
void BSFixedString_dtor(void* string);                     // destroys the string
void BSVisit_TraverseScenegraphAVObjects(NiAVObject* root, HideNonOccludersOuter* capture);  // walks a scene tree with the callback
char* TESObjectCELL_GetPortalGraph(void* cell);                      // the cell's loaded data

// A reference's parent cell (+0xB8).
inline void* ParentCellOf(const void* ref)
{
    return *reinterpret_cast<void* const*>(static_cast<const char*>(ref) + 0xB8);
}

// The first object of the array, or NULL when it is empty.
inline NiAVObject** BeginOf(HideNonOccludersArray* array)
{
    return array->size == 0 ? 0 : array->data;
}

// One past the last object of the array, or NULL when it is empty.
inline NiAVObject** EndOf(HideNonOccludersArray* array)
{
    return array->size == 0 ? 0 : array->data + array->size;
}

// src: STRING "HideNonOccluders" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Runs the non-occluder fade (objects not named "UTNT") over the world scene root and over every object of the
// player's cell, with the given mode.
bool Cmd_HideNonOccluders_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t mode = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &mode)) {
        return false;
    }
    HideNonOccludersColor faded = { 1.0f, 1.0f, 1.0f, 0.5f };
    HideNonOccludersColor normal = { 1.0f, 1.0f, 1.0f, 1.0f };
    void* name;
    BSFixedString_ctor_2(&name, "UTNT");
    HideNonOccludersInner inner = { &mode, &normal, &faded };
    HideNonOccludersOuter outer = { &name, &inner };
    BSVisit_TraverseScenegraphAVObjects(*reinterpret_cast<NiAVObject**>(reinterpret_cast<char*>(tes_f) + 0x20), &outer);
    HideNonOccludersArray* objects = reinterpret_cast<HideNonOccludersArray*>(TESObjectCELL_GetPortalGraph(ParentCellOf(pPlayer_f)) + 0x58);
    for (NiAVObject** it = BeginOf(objects), **end = EndOf(objects); it != end; ++it) {
        BSVisit_TraverseScenegraphAVObjects(*it, &outer);
    }
    BSFixedString_dtor(&name);
    return true;
}
}   // namespace f4m_14052cb50

// @f4 0x14052cca0
// Script::ToggleContextRollOptim   tesscriptfunctions_console.cpp:21830
namespace f4m_14052ccb0 {
extern bool BSGraphics_Renderer_bContextRollOptimEnabledS;
extern const char DAT_142ca0990[];
extern const char DAT_142ca09b8[];
extern void *DAT_1458e0ae0;
extern void ConsoleLog_PrintLine(void *console, const char *text);
// src: STRING Context roll optim; reasoned toggle and console confirmation.
bool ToggleContextRollOptimization() {
  BSGraphics_Renderer_bContextRollOptimEnabledS = !BSGraphics_Renderer_bContextRollOptimEnabledS;
  if (BSGraphics_Renderer_bContextRollOptimEnabledS)
    ConsoleLog_PrintLine(DAT_1458e0ae0, DAT_142ca0990);
  else
    ConsoleLog_PrintLine(DAT_1458e0ae0, DAT_142ca09b8);
  return true;
}
}   // namespace f4m_14052ccb0

// @f4 0x14052cce0
// Script::SendDialogueEventFunction   tesscriptfunctions_console.cpp:21780
namespace f4m_14052ccf0 {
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
class BGSLocation;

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

// The reference as an actor (form type 0x41), or NULL.
inline Actor* AsActor(TESObjectREFR* ref)
{
    return reinterpret_cast<const uint8_t*>(ref)[0x1A] == 0x41 ? reinterpret_cast<Actor*>(ref) : NULL;
}

extern uint32_t BGSDialogueEvent_uiIndex;  // the dialogue event type sent here

BGSLocation* TESObjectREFR_GetCurrentLocation(TESObjectREFR* ref);                                                 // the reference's current location
void BGSDialogueEvent_ctor(void* event, BGSLocation* location, TESObjectREFR* speaker, TESObjectREFR* target);  // builds a dialogue event
void* BSTSingletonImplicit_QInstance();                                                                          // the story event manager
void BGSStoryEventManager_AddEvent(void* manager, uint32_t eventType, void* event);                             // sends a story event

// src: STRING "SendDialogueEvent" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Sends a dialogue story event from the calling actor to the given target at the actor's current location and, when
// console echo is on, reports it by editor IDs.
bool Cmd_SendDialogueEvent_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* target = NULL;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &target) &&
        refObject && AsActor(refObject)) {
        void* event[3];
        BGSDialogueEvent_ctor(event, TESObjectREFR_GetCurrentLocation(refObject), refObject, target);
        BGSStoryEventManager_AddEvent(BSTSingletonImplicit_QInstance(), BGSDialogueEvent_uiIndex, event);
        if (Script_m_bSystemOutput && target) {
            const char* where = TESObjectREFR_GetCurrentLocation(refObject)
                                    ? reinterpret_cast<TESFormVirtuals58*>(TESObjectREFR_GetCurrentLocation(refObject))->GetFormEditorID()
                                    : "NONE";
            ConsoleLog* console = DAT_1458e0ae0;
            console->ConsoleLog_PrintLine("DialogueEvent in '%s' for '%s' and '%s'", where,
                                   reinterpret_cast<TESFormVirtuals58*>(refObject)->GetFormEditorID(),
                                   reinterpret_cast<TESFormVirtuals58*>(target)->GetFormEditorID());
        }
    }
    return true;
}
}   // namespace f4m_14052ccf0

// @f4 0x14052ce40
// Script::SetForceSpeechChallengeSucceedFunction   tesscriptfunctions_console.cpp:21865
namespace f4m_14052ce50 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: the owner of the speech challenge debug switches
struct SpeechChallengeSettings {
    uint8_t pad00[0x57];
    bool m_alwaysSucceed;               // 57
    bool m_alwaysFail;                  // 58
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

extern SpeechChallengeSettings* DAT_1458ceb30;
extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: SetForceSpeechChallengeAlwaysSucceed)
bool Cmd_SetForceSpeechChallengeAlwaysSucceed_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result,
    uint32_t& opcodeOffset)
{
    int32_t enable = 0;
    if (Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &enable)) {
        SpeechChallengeSettings* settings = DAT_1458ceb30;
        if (enable > 0) {
            settings->m_alwaysSucceed = true;
            settings->m_alwaysFail = false;
        } else {
            settings->m_alwaysSucceed = false;
        }
        if (Script_m_bSystemOutput)
            DAT_1458e0ae0->ConsoleLog_PrintLine("Speech Challange Always Succeed is %s", enable ? "On" : "Off");
    }
    return true;
}
}   // namespace f4m_14052ce50

// @f4 0x14052cf00
// Script::SetForceSpeechChallengeFailFunction   tesscriptfunctions_console.cpp:21897
namespace f4m_14052cf10 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: the owner of the speech challenge debug switches
struct SpeechChallengeSettings {
    uint8_t pad00[0x57];
    bool m_alwaysSucceed;               // 57
    bool m_alwaysFail;                  // 58
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

extern SpeechChallengeSettings* DAT_1458ceb30;
extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: SetForceSpeechChallengeAlwaysFail)
bool Cmd_SetForceSpeechChallengeAlwaysFail_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result,
    uint32_t& opcodeOffset)
{
    int32_t enable = 0;
    if (Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &enable)) {
        SpeechChallengeSettings* settings = DAT_1458ceb30;
        if (enable > 0) {
            settings->m_alwaysSucceed = false;
            settings->m_alwaysFail = true;
        } else {
            settings->m_alwaysFail = false;
        }
        if (Script_m_bSystemOutput)
            DAT_1458e0ae0->ConsoleLog_PrintLine("Speech Challange Always Fail is %s", enable ? "On" : "Off");
    }
    return true;
}
}   // namespace f4m_14052cf10

// @f4 0x14052cfc0
// Script::RunMaterialsAnalysis   tesscriptfunctions_console.cpp:21930
namespace f4m_14052cfd0 {
// Always true (a trivial override).
bool Script_RunMaterialsAnalysis()
{
    return true;
}
}   // namespace f4m_14052cfd0

// @f4 0x14052cfd0
// Script::CaptureMessages   tesscriptfunctions_console.cpp:21949
namespace f4m_14052cfe0 {
// Always true (a trivial override).
bool Script_CaptureMessages()
{
    return true;
}
}   // namespace f4m_14052cfe0

// @f4 0x14052cfe0
// Script::ToggleDynamicObjectQueryManagerFunction   tesscriptfunctions_console.cpp:24994
namespace f4m_14052cff0 {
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

bool BSDynamicObjectQueryManager_QEnabled();             // whether the dynamic object query manager is enabled
void BSDynamicObjectQueryManager_SetEnabled(bool enable);  // turns it on or off

// src: STRING "ToggleDOQM" (short name "tDOQM", help "Toggles the dynamic object query manager on or off"), opcode 0x2f9; this is the command's execute function.
// Turns the dynamic object query manager on or off and reports the new state on the console.
bool Script_ToggleDynamicObjectQueryManagerFunction(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    bool enable = !BSDynamicObjectQueryManager_QEnabled();
    BSDynamicObjectQueryManager_SetEnabled(enable);
    DAT_1458e0ae0->ConsoleLog_PrintLine("The dynamic object query manager is %s", enable ? "ON" : "OFF");
    return true;
}
}   // namespace f4m_14052cff0

// @f4 0x14052d030
// Script::ScrapAllFunction   tesscriptfunctions_console.cpp:24804
namespace f4m_14052d040 {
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

void Workshop_ScrapAll(uint32_t* scrapped, uint32_t* stored);  // scraps every eligible reference in the loaded area

// src: STRING "ScrapAll" (help "Scraps all eligible references in the loaded area."), opcode 0x2fa; this is the command's execute function.
// Scraps everything eligible nearby and reports how many references were scrapped and stored.
bool Script_ScrapAllFunction(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    uint32_t scrapped = 0;
    uint32_t stored = 0;
    Workshop_ScrapAll(&scrapped, &stored);
    DAT_1458e0ae0->ConsoleLog_PrintLine("References Scrapped: %u Stored: %u.", scrapped, stored);
    return true;
}
}   // namespace f4m_14052d040

// @f4 0x14052d080
// Script::GetBudgetCountsFunction   tesscriptfunctions_console.cpp:24776
namespace f4m_14052d090 {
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

void Workshop_GetLoadedCounts(uint32_t* draws, uint32_t* triangles);  // counts draws and triangles in the loaded area

// src: STRING "GetBudgetCounts" (help "Gets the counts of draws and triangles in the loaded area for Workshop budget definition."), opcode 0x2fb; this is the command's execute function.
// Reports the draw and triangle counts used to define workshop budgets.
bool Script_GetBudgetCountsFunction(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    uint32_t draws = 0;
    uint32_t triangles = 0;
    Workshop_GetLoadedCounts(&draws, &triangles);
    DAT_1458e0ae0->ConsoleLog_PrintLine("Draws: %u Triangles: %u", draws, triangles);
    return true;
}
}   // namespace f4m_14052d090

// @f4 0x14052d0d0
// Script::CalculateWorkshopBudgetFunction   tesscriptfunctions_console.cpp:24832
namespace f4m_14052d0e0 {
uint64_t Workshop_GetLoadedCounts(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t Workshop_ScrapAll(uint64_t, uint64_t);
uint64_t TaskQueueInterface_QueueGetWorkshopBudgetCounts(uint64_t, uint32_t, uint32_t, uint32_t, uint32_t);

extern uint64_t TaskQueueInterface_pInstance;

uint8_t Script_CalculateWorkshopBudgetFunction(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    uint32_t outputValue1;
    uint32_t outputValue2;
    uint32_t outputValue3;
    uint32_t outputValue4;
    outputValue4 = 0;
    outputValue3 = 0;
    Workshop_GetLoadedCounts(reinterpret_cast<uintptr_t>(&outputValue4), reinterpret_cast<uintptr_t>(&outputValue3), arg3, arg4);
    outputValue2 = 0;
    outputValue1 = 0;
    Workshop_ScrapAll(reinterpret_cast<uintptr_t>(&outputValue2), reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value7 = outputValue1;
    const uint32_t value8 = outputValue2;
    const uint32_t value9 = outputValue3;
    const uint32_t value10 = outputValue4;
    const uint64_t value11 = TaskQueueInterface_pInstance;
    TaskQueueInterface_QueueGetWorkshopBudgetCounts(value11, value10, value9, value8, value7);
    return 1;
}
}   // namespace f4m_14052d0e0

// @f4 0x14052d140
// Script::ToggleLookAtDebugFunction   tesscriptfunctions_console.cpp:25032
namespace f4m_14052d150 {
// Always true (a trivial override).
bool Script_ToggleLookAtDebugFunction()
{
    return true;
}
}   // namespace f4m_14052d150

// @f4 0x14052d150
// Script::ToggleMTAFunction   tesscriptfunctions_console.cpp:25148
namespace f4m_14052d160 {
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

bool BSMTAManager_QEnabled();             // whether multi-threaded accumulation is enabled
void BSMTAManager_SetEnabled(bool enable);  // turns it on or off

// src: STRING "ToggleMTA" (short name "tMTA", help "Toggles the multi-thread accumulation on or off"), opcode 0x302; this is the command's execute function.
// Turns multi-threaded accumulation on or off and reports the new state on the console.
bool Script_ToggleMTAFunction(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    bool enable = !BSMTAManager_QEnabled();
    BSMTAManager_SetEnabled(enable);
    DAT_1458e0ae0->ConsoleLog_PrintLine("Multi-threaded accumulation is %s", enable ? "ON" : "OFF");
    return true;
}
}   // namespace f4m_14052d160

// @f4 0x14052d1a0
// Script::SetVoiceTypeFunction   tesscriptfunctions_console.cpp:25185
namespace f4m_14052d1b0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESForm;
class ExtraDataList;

class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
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
    virtual void AddChange(uint32_t changeFlags);

    void* sourceFiles;          // 08
    uint32_t flags;             // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1A
    uint8_t unk1B[0x100 - 0x1B];
    ExtraDataList* extraList;   // 100
};


// Reads the command's parameters; the trailing arguments receive the parsed values.
bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t* opcodeOffsetPtr,
                   TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* script, ScriptLocals* locals, ...);
// Sets (or replaces) the voice type extra data on a reference's extra list.
void ExtraDataList_SetOverrideVoiceType(ExtraDataList* extraList, TESForm* voiceType);

// Console/script command "SetVoiceType" (short name "svt"): gives the actor a new voice type.
bool Cmd_SetVoiceType_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
                              TESObjectREFR* containingObj, Script* script, ScriptLocals* locals, float& result,
                              uint32_t& opcodeOffsetPtr)  // src: STRING "SetVoiceType"
{
    bool succeeded = true;
    if (thisObj)
    {
        TESObjectREFR* actor = thisObj->formType == 0x41 ? thisObj : 0;
        if (actor)
        {
            TESForm* voiceType = 0;
            succeeded = Script_ParseParameters(paramInfo, scriptData, &opcodeOffsetPtr, thisObj, containingObj, script, locals, &voiceType);
            if (succeeded)
            {
                ExtraDataList_SetOverrideVoiceType(actor->extraList, voiceType);
                actor->AddChange(0x80000000);
            }
        }
    }
    return succeeded;
}
}   // namespace f4m_14052d1b0

// @f4 0x14052d250
// Script::CommandedActivate   tesscriptfunctions_console.cpp:25224
namespace f4m_14052d260 {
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

extern PlayerCharacter* pPlayer_f;  // the player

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

// The reference as an actor (form type 0x41), or NULL.
inline Actor* AsActor(TESObjectREFR* ref)
{
    return reinterpret_cast<const uint8_t*>(ref)[0x1A] == 0x41 ? reinterpret_cast<Actor*>(ref) : NULL;
}

// A form's id (+0x14).
inline uint32_t FormIDOf(const void* form)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const char*>(form) + 0x14);
}

void* TESObjectREFR_GetExtraData(TESObjectREFR* ref, uint8_t type);                 // the reference's extra data of a type (0x21: ownership)
void Actor_SetCommandState(Actor* actor, bool commandable, bool unk);          // sets whether the actor accepts commands
void PlayerCharacter_SetCurrentCommandTarget(PlayerCharacter* player, TESObjectREFR* target);    // commands the player's follower to a target
void PlayerCharacter_EvaluateAndSetCommandTypeForTarget(PlayerCharacter* player, TESObjectREFR* target);    // and to activate it
void PlayerCharacter_SayCommand(PlayerCharacter* player);                           // issues the command
void PlayerCharacter_SetActorDoingPlayerCommand(PlayerCharacter* player, void* unk);                // ends command mode

// src: STRING "CommandedActivate" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Makes the calling actor commandable and orders it to activate the given reference, unless the reference has an
// owner the actor would need; result is 1 when the command was issued.
bool Cmd_CommandedActivate_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    result = 0.0f;
    TESObjectREFR* target = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &target)) {
        return false;
    }
    if (refObject && target) {
        Actor* actor = AsActor(refObject);
        if (actor) {
            if (TESObjectREFR_GetExtraData(target, 0x21)) {
                ConsoleLog* console = DAT_1458e0ae0;
                console->ConsoleLog_PrintLine("Commanded actor %s (%08x) cannot use %s (%08x) because they do not own it. Use ClearOwnership on it first",
                                       reinterpret_cast<TESFormVirtuals58*>(actor)->GetFormEditorID(), FormIDOf(actor),
                                       reinterpret_cast<TESFormVirtuals58*>(target)->GetFormEditorID(), FormIDOf(target));
                return true;
            }
            Actor_SetCommandState(actor, true, false);
            PlayerCharacter_SetCurrentCommandTarget(pPlayer_f, target);
            PlayerCharacter_EvaluateAndSetCommandTypeForTarget(pPlayer_f, target);
            PlayerCharacter_SayCommand(pPlayer_f);
            PlayerCharacter_SetActorDoingPlayerCommand(pPlayer_f, NULL);
            result = 1.0f;
        }
    }
    return true;
}
}   // namespace f4m_14052d260

// @f4 0x14052d3e0
// Script::StoreInWorkshopFunction   tesscriptfunctions_console.cpp:25284
namespace f4m_14052d3f0 {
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

// A form's id (+0x14).
inline uint32_t FormIDOf(const void* form)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const char*>(form) + 0x14);
}

bool Workshop_IsWorkshopActi(TESObjectREFR* ref);                                  // whether the reference is a workshop
void* Workshop_GetRecipe(uint32_t formID);                                     // the constructible recipe that makes a form
void Workshop_AddStoredItem(TESObjectREFR* workshop, TESForm* item, uint32_t count);  // adds items to the workshop storage

// src: STRING "StoreInWorkshop" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Stores a number of items (default 1) in the calling workshop, provided the item has a recipe, and reports it.
bool Cmd_StoreInWorkshop_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                 TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                 ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    result = 0.0f;
    TESForm* item = NULL;
    uint32_t count = 1;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &item, &count)) {
        return false;
    }
    if (refObject && Workshop_IsWorkshopActi(refObject) && item) {
        if (!Workshop_GetRecipe(FormIDOf(item))) {
            ConsoleLog* console = DAT_1458e0ae0;
            console->ConsoleLog_PrintLine("%08x(%s) has no recipe; cannot be stored.", FormIDOf(item),
                                   reinterpret_cast<TESFormVirtuals58*>(item)->GetFormEditorID());
            return false;
        }
        Workshop_AddStoredItem(refObject, item, count);
        const uint32_t workshopID = FormIDOf(refObject);
        ConsoleLog* console = DAT_1458e0ae0;
        console->ConsoleLog_PrintLine("%08x(%s) x %u stored in Workshop %08x(%s).", FormIDOf(item),
                               reinterpret_cast<TESFormVirtuals58*>(item)->GetFormEditorID(), count, workshopID,
                               reinterpret_cast<TESFormVirtuals58*>(refObject)->GetFormEditorID());
        return true;
    }
    DAT_1458e0ae0->ConsoleLog_PrintLine("StoreInWorkshop not provided a valid parameters.");
    return false;
}
}   // namespace f4m_14052d3f0

// @f4 0x14052d580
// Script::ExportInstanceNamingRulesFunction   tesscriptfunctions_console.cpp:25323
namespace f4m_14052d590 {
// src: reasoned name

void BGSInstanceNamingRules_Export();

bool Script_ExportInstanceNamingRulesFunction()
{
    BGSInstanceNamingRules_Export();
    return 1;
}
}   // namespace f4m_14052d590

// @f4 0x14052d5a0
// Script::GetOrbisModInfoFunction   tesscriptfunctions_console.cpp:25338
namespace f4m_14052d5b0 {
// Always true (a trivial override).
bool Script_GetOrbisModInfoFunction()
{
    return true;
}
}   // namespace f4m_14052d5b0

// @f4 0x14052d5b0
// Script::SetConsoleOutputFileFunction   tesscriptfunctions_console.cpp:12396
namespace f4m_14052d5c0 {
struct ScriptParameters;
struct Script;
struct ScriptLocals;
struct ObjectReference;
struct ScriptLog;

extern __declspec(thread) bool Script_m_bSystemOutput;
extern ScriptLog* DAT_1458e0ae0;

bool Script_ParseParameters(const ScriptParameters* parameters, const uint8_t* bytecode,
    uint32_t* offset, ObjectReference* subject, ObjectReference* container, Script* script,
    ScriptLocals* locals, ...);
void ConsoleLog_PrintLine(ScriptLog* log, const char* format, ...);

bool Script_SetConsoleOutputFileFunction(const ScriptParameters* parameters, const uint8_t* bytecode,
    ObjectReference* subject, ObjectReference* container, Script* script,
    ScriptLocals* locals, float* result, uint32_t* offset)
{
    char filename[260];
    const bool parsed = Script_ParseParameters(parameters, bytecode, offset, subject, container,
        script, locals, filename);
    if (!parsed)
        return parsed;

    if (filename[0] && filename[0] != '0')
    {
        if (Script_m_bSystemOutput)
            ConsoleLog_PrintLine(DAT_1458e0ae0, "SetConsoleOutputFilename >> '%s'", filename);
    }
    else
    {
        if (Script_m_bSystemOutput)
            ConsoleLog_PrintLine(DAT_1458e0ae0, "SetConsoleOutputFilename >> OUTPUT_DISABLED");
    }
    return true;
}
}   // namespace f4m_14052d5c0

// @f4 0x14052d690
// Script::ForceFileCacheFunction   tesscriptfunctions_console.cpp:12458
namespace f4m_14052d6a0 {
// Always true (a trivial override).
bool Script_ForceFileCacheFunction()
{
    return true;
}
}   // namespace f4m_14052d6a0

// @f4 0x14052d6a0
// Script::DumpNiUpdatesFunction   tesscriptfunctions_console.cpp:12472
namespace f4m_14052d6b0 {
// Always true (a trivial override).
bool Script_DumpNiUpdatesFunction()
{
    return true;
}
}   // namespace f4m_14052d6b0

// @f4 0x14052d6b0
// Script::PrecomputedLOSGenerationFunction   tesscriptfunctions_console.cpp:13916
namespace f4m_14052d6c0 {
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

extern void* DAT_1459da1f0;  // the precomputed line-of-sight debug target (set to the default below when empty)
extern void* DAT_1459da240;  // the default precomputed line-of-sight debug object

// src: STRING "PrecomputedLOSGeneration" in the console command table (its execute slot points here); named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Parses up to three words and joins the non-empty ones into one space-separated line (not used in this build), makes
// sure the debug target is set, and reports "Invalid command".
bool Cmd_PrecomputedLOSGeneration_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                          TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                          ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char words[3][512] = { "", "", "" };
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals,
                       words[0], words[1], words[2])) {
        return false;
    }
    char line[512] = "";
    for (uint32_t i = 0; i < 3; ++i) {
        if (words[i][0]) {
            if (line[0]) {
                strcat_s(line, sizeof(line), " ");
            }
            strcat_s(line, sizeof(line), words[i]);
        }
    }
    void* target = &DAT_1459da240;
    if (DAT_1459da1f0) {
        target = DAT_1459da1f0;
    }
    DAT_1459da1f0 = target;
    DAT_1458e0ae0->ConsoleLog_PrintLine("Invalid command");
    return true;
}
}   // namespace f4m_14052d6c0

// @f4 0x14052d860
// Script::PrecomputedLOSDebugFunction   tesscriptfunctions_console.cpp:13952
namespace f4m_14052d870 {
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

extern void* DAT_1459da1f0;  // the precomputed line-of-sight debug target

// src: STRING "PrecomputedLOSDebug" in the console command table (its execute slot points here); named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Parses up to three words and joins the non-empty ones into one space-separated line (not used in this build), and
// reports "Invalid command" when the precomputed line-of-sight debug target is set.
bool Cmd_PrecomputedLOSDebug_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                          TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                          ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char words[3][512] = { "", "", "" };
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals,
                       words[0], words[1], words[2])) {
        return false;
    }
    char line[512] = "";
    for (uint32_t i = 0; i < 3; ++i) {
        if (words[i][0]) {
            if (line[0]) {
                strcat_s(line, sizeof(line), " ");
            }
            strcat_s(line, sizeof(line), words[i]);
        }
    }
    if (DAT_1459da1f0) {
        DAT_1458e0ae0->ConsoleLog_PrintLine("Invalid command");
    }
    return true;
}
}   // namespace f4m_14052d870

// @f4 0x14052d9f0
// Script::GenerateCoverEdgesFunction   tesscriptfunctions_console.cpp:13994
namespace f4m_14052da00 {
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

extern void* DAT_1459da1f8;  // the cover edge debug target (set to the default below when empty)
extern void* DAT_1459da250;  // the default cover edge debug object

// src: STRING "GenerateCoverEdges" in the console command table (its execute slot points here); named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Parses up to three words and joins the non-empty ones into one space-separated line (not used in this build), makes
// sure the debug target is set, and reports "Invalid command".
bool Cmd_GenerateCoverEdges_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                          TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                          ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char words[3][512] = { "", "", "" };
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals,
                       words[0], words[1], words[2])) {
        return false;
    }
    char line[512] = "";
    for (uint32_t i = 0; i < 3; ++i) {
        if (words[i][0]) {
            if (line[0]) {
                strcat_s(line, sizeof(line), " ");
            }
            strcat_s(line, sizeof(line), words[i]);
        }
    }
    void* target = &DAT_1459da250;
    if (DAT_1459da1f8) {
        target = DAT_1459da1f8;
    }
    DAT_1459da1f8 = target;
    DAT_1458e0ae0->ConsoleLog_PrintLine("Invalid command");
    return true;
}
}   // namespace f4m_14052da00

// @f4 0x14052dba0
// Script::GenerateCoverDebugFunction   tesscriptfunctions_console.cpp:14031
namespace f4m_14052dbb0 {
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

extern void* DAT_1459da1f8;  // the cover edge debug target

// src: STRING "GenerateCoverDebug" in the console command table (its execute slot points here); named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Parses up to three words and joins the non-empty ones into one space-separated line (not used in this build), and
// reports "Invalid command" when the cover edge debug target is set.
bool Cmd_GenerateCoverDebug_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                          TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                          ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char words[3][512] = { "", "", "" };
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals,
                       words[0], words[1], words[2])) {
        return false;
    }
    char line[512] = "";
    for (uint32_t i = 0; i < 3; ++i) {
        if (words[i][0]) {
            if (line[0]) {
                strcat_s(line, sizeof(line), " ");
            }
            strcat_s(line, sizeof(line), words[i]);
        }
    }
    if (DAT_1459da1f8) {
        DAT_1458e0ae0->ConsoleLog_PrintLine("Invalid command");
    }
    return true;
}
}   // namespace f4m_14052dbb0

// @f4 0x14052dd30
// Script::SetPathSprinting   tesscriptfunctions_console.cpp:13431
namespace f4m_14052dd40 {
// The type byte of a form.  src: reasoned name
struct FormHead
{
    char pad0[0x1A];
    unsigned char m_ucType;  // +0x1A
};

// The engine log.  src: reasoned name
extern "C" void* DAT_1458e0ae0;

// Writes one line to the log.  src: reasoned name
extern "C" void ConsoleLog_PrintLine(void* aLog, const char* aMessage);

// Parses the parameters of the call.  src: reasoned name
extern "C" bool Script_ParseParameters(void* aFirst, unsigned int aStackId, void* aThird,
                              void* aActor, void* aArg0, void* aArg1, void* aArg2,
                              int* aOut);

// Returns the address of the actor's movement field.  src: reasoned name
extern "C" void** Actor_QMovementControllerNPC(void* aActor);

// Sets the sprinting flag on the movement controller.  src: reasoned name
extern "C" void MovementControllerNPC_SetSprinting(void* aMovement, bool aSprinting);

// Sets whether the actor's path is a sprint.
// src: reasoned name
bool Script_SetPathSprinting(void* aFirst, unsigned int aStackId, FormHead* aResult,
                   void* aArg0, void* aArg1, void* aArg2, void* aArg3,
                   void* aArg4)
{
    int sprinting = 0;
    FormHead* actor = (aResult->m_ucType == 0x41) ? aResult : NULL;
    const char* message;

    if (actor != NULL)
    {
        if (Script_ParseParameters(aFirst, aStackId, aArg4, aResult, aArg0, aArg1, aArg2, &sprinting))
        {
            if (*Actor_QMovementControllerNPC(aResult) != NULL)
            {
                MovementControllerNPC_SetSprinting(*Actor_QMovementControllerNPC(aResult), sprinting != 0);
                return true;
            }
            message = "SetPathSprinting - Actor has no movement controller";
        }
        else
        {
            message = "SetPathSprinting - Could not parse parameters";
        }
    }
    else
    {
        message = "SetPathSprinting - Must be called on an actor";
    }

    ConsoleLog_PrintLine(DAT_1458e0ae0, message);
    return true;
}
}   // namespace f4m_14052dd40

// @f4 0x14052ddf0
// Script::ToggleMotionDriven   tesscriptfunctions_console.cpp:13473
namespace f4m_14052de00 {
// src: PC_PDB_2019 0x14052de00

struct SCRIPT_PARAMETER {
    const char* pParamName;
    int eParamType;
    bool bOptional;
};

class Script;
class ScriptLocals;
class ConsoleLog;

class MotionSystem {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual bool unk20();
};

class MovementControllerNPC {
public:
    virtual void DeleteThis(int auiFlags);
    virtual void unk08();
    virtual void unk10();
    virtual MotionSystem* unk18(void* apArg);
    virtual bool unk20();

    long refCount;
};

struct ControllerHolder {
    MovementControllerNPC* m_pObject;
};

class Script {
public:
    static bool ToggleMotionDriven(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams,
                                   TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
                                   Script* apScript, ScriptLocals* apScriptLocals,
                                   float& arfReturnValue, unsigned int& aruiOffset);
};

extern ConsoleLog* DAT_1458e0ae0;
extern uint8_t IMovementMotionDrivenControl_TypeString;
extern const char DAT_142c9f140[];
extern const char DAT_142c9f180[];
extern const char DAT_142c9f1c0[];
extern const char DAT_142c9f1e8[];
extern const char DAT_142c9f218[];

extern "C" bool Script_ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                              unsigned int& aruiOffset, TESObjectREFR* apRefObject,
                              TESObjectREFR* apContainer, Script* apScript,
                              ScriptLocals* apScriptLocals, unsigned int* apuiMotionType);
extern "C" ControllerHolder* Actor_QMovementControllerNPC(TESObjectREFR* apRefObject);
extern "C" void ConsoleLog_PrintLine(ConsoleLog* apConsole, const char* apMessage);

bool Script::ToggleMotionDriven(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams,
                                TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
                                Script* apScript, ScriptLocals* apScriptLocals,
                                float& arfReturnValue, unsigned int& aruiOffset)
{
    unsigned int uiMotionType = 2;
    TESObjectREFR* pActor = (apRefObject->cFormType == 0x41) ? apRefObject : 0;

    if (pActor) {
        if (Script_ParseParameters(apParameters, apCompiledParams, aruiOffset, apRefObject, apContainer,
                          apScript, apScriptLocals, &uiMotionType)) {
            ControllerHolder* pHolder = Actor_QMovementControllerNPC(apRefObject);
            MovementControllerNPC* pController = pHolder->m_pObject;
            if (pHolder->m_pObject)
                _InterlockedIncrement(&pHolder->m_pObject->refCount);

            MotionSystem* pMotion = 0;
            if (pController)
                pMotion = pController->unk18(&IMovementMotionDrivenControl_TypeString);

            if (pMotion && uiMotionType <= 2) {
                if (uiMotionType == 1)
                    pMotion->unk10();
                else if (uiMotionType == 0)
                    pMotion->unk08();
                else if (uiMotionType == 2) {
                    if (pMotion->unk20())
                        pMotion->unk08();
                    else
                        pMotion->unk10();
                }

                if (pMotion->unk20())
                    ConsoleLog_PrintLine(DAT_1458e0ae0, DAT_142c9f140);
                else
                    ConsoleLog_PrintLine(DAT_1458e0ae0, DAT_142c9f180);
            } else {
                ConsoleLog_PrintLine(DAT_1458e0ae0, DAT_142c9f1c0);
            }

            if (pController && _InterlockedDecrement(&pController->refCount) == 0)
                pController->DeleteThis(1);
        } else {
            ConsoleLog_PrintLine(DAT_1458e0ae0, DAT_142c9f1e8);
        }
    } else {
        ConsoleLog_PrintLine(DAT_1458e0ae0, DAT_142c9f218);
    }
    return true;
}
}   // namespace f4m_14052de00

// @f4 0x14052df80
// Script::ToggleControlsDriven   tesscriptfunctions_console.cpp:13539
namespace f4m_14052df90 {
class Unknown14052df90Script;
class Unknown14052df90Locals;

// The reference the command runs on; formType at 0x1a (0x41 for an actor).
class Unknown14052df90Ref {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t unk1a;
};

// The movement controller; the class is not identified yet.
class Unknown140f28c40 {
public:
    void MovementControllerNPC_SetAIDriven();
    void MovementControllerNPC_SetControlsDriven();
    bool MovementControllerNPC_GetControlsDriven();
};

// A pointer to the movement controller; the class is not identified yet.
struct Unknown140dadbf0 {
    Unknown140f28c40* unk00;
};

Unknown140dadbf0* Actor_QMovementControllerNPC(Unknown14052df90Ref* actor);

bool Script_ParseParameters(const void* parameters, const char* data, uint32_t* offset, Unknown14052df90Ref* object,
                   Unknown14052df90Ref* container, Unknown14052df90Script* script, Unknown14052df90Locals* locals, ...);

// The console; the class is not identified yet.
class Unknown141262e90 {
public:
    void ConsoleLog_PrintLine(const char* format, ...);
};

extern Unknown141262e90* DAT_1458e0ae0;

class Unknown14124d2f0 {
public:
    void PlayerCamera_SetCameraTarget(Unknown14052df90Ref* actor);
};

extern Unknown14124d2f0* DAT_1458ceb28;
extern Unknown14052df90Ref* pPlayer_f;

// Console command ToggleControlsDriven: 0 or 1 sets the actor's movement controls-driven or AI-driven, 2 toggles it.
// src: strings
bool Script_ToggleControlsDriven(const void* parameters, const char* data, Unknown14052df90Ref* object, Unknown14052df90Ref* container,
                   Unknown14052df90Script* script, Unknown14052df90Locals* locals, double* result, uint32_t* offset)
{
    uint32_t mode = 2;
    Unknown14052df90Ref* actor = object->unk1a == 0x41 ? object : nullptr;
    if (actor) {
        if (Script_ParseParameters(parameters, data, offset, object, container, script, locals, &mode)) {
            if (Actor_QMovementControllerNPC(actor)->unk00) {
                if (mode <= 2) {
                    if (mode == 1) {
                        Actor_QMovementControllerNPC(actor)->unk00->MovementControllerNPC_SetControlsDriven();
                        DAT_1458ceb28->PlayerCamera_SetCameraTarget(actor);
                    } else if (mode == 0) {
                        Actor_QMovementControllerNPC(actor)->unk00->MovementControllerNPC_SetAIDriven();
                        DAT_1458ceb28->PlayerCamera_SetCameraTarget(pPlayer_f);
                    } else if (mode == 2) {
                        if (Actor_QMovementControllerNPC(actor)->unk00->MovementControllerNPC_GetControlsDriven()) {
                            Actor_QMovementControllerNPC(actor)->unk00->MovementControllerNPC_SetAIDriven();
                            DAT_1458ceb28->PlayerCamera_SetCameraTarget(pPlayer_f);
                        } else {
                            Actor_QMovementControllerNPC(actor)->unk00->MovementControllerNPC_SetControlsDriven();
                            DAT_1458ceb28->PlayerCamera_SetCameraTarget(actor);
                        }
                    }
                    if (Actor_QMovementControllerNPC(actor)->unk00->MovementControllerNPC_GetControlsDriven()) {
                        DAT_1458e0ae0->ConsoleLog_PrintLine("ToggleControlsDriven - actor movement is now controls-driven");
                    } else {
                        DAT_1458e0ae0->ConsoleLog_PrintLine("ToggleControlsDriven - actor movement is now AI-driven");
                    }
                } else {
                    DAT_1458e0ae0->ConsoleLog_PrintLine("ToggleControlsDriven - invalid parameters");
                }
            } else {
                DAT_1458e0ae0->ConsoleLog_PrintLine("ToggleControlsDriven - Actor has no movement controller");
            }
        } else {
            DAT_1458e0ae0->ConsoleLog_PrintLine("ToggleControlsDriven - Could not parse parameters");
        }
    } else {
        DAT_1458e0ae0->ConsoleLog_PrintLine("ToggleControlsDriven - Must be called on an actor");
    }
    return true;
}
}   // namespace f4m_14052df90

// @f4 0x14052e0e0
// Script::IsolateRenderingFunction   tesscriptfunctions_console.cpp:17508
namespace f4m_14052e0f0 {
struct SceneNode;
struct SceneReference;
struct SceneObject;

struct SceneReferenceDispatch {
    void (*otherMethods[140])();
    SceneObject* (*getObject)(SceneReference*);
};

struct SceneReference {
    const SceneReferenceDispatch* dispatch;
};

struct SceneObjectDispatch {
    void (*otherMethods[6])();
    SceneNode* (*getNode)(SceneObject*);
};

struct SceneObject {
    const SceneObjectDispatch* dispatch;
    uint8_t objectState[0x100];
    uint64_t flags : 32;

    bool IsPreviewable() const
    {
        return (static_cast<uint8_t>(flags >> 14) & 1) ? true : false;
    }
};

extern SceneNode* BSShaderProperty_pIsolateFadeNode;

bool Script_IsolateRenderingFunction(void*, void*, SceneReference* reference)
{
    if (reference) {
        SceneObject* object = reference->dispatch->getObject(reference);
        if (object && object->IsPreviewable()) {
            BSShaderProperty_pIsolateFadeNode = object->dispatch->getNode(object);
            if (BSShaderProperty_pIsolateFadeNode) {
                return true;
            }
        }
    }
    BSShaderProperty_pIsolateFadeNode = nullptr;
    return true;
}
}   // namespace f4m_14052e0f0

// @f4 0x14052e140
// Script::ToggleWaterCurrentGeometryFunction   tesscriptfunctions_console.cpp:17539
namespace f4m_14052e150 {
// Always true (a trivial override).
bool Script_ToggleWaterCurrentGeometryFunction()
{
    return true;
}
}   // namespace f4m_14052e150

// @f4 0x14052e150
// Script::ExportInventoryItemInfoFunction   tesscriptfunctions_console.cpp:17376
namespace f4m_14052e160 {
// Always true (a trivial override).
bool Script_ExportInventoryItemInfoFunction()
{
    return true;
}
}   // namespace f4m_14052e160

// @f4 0x14052e250
// Script::StopPapyrusScriptProfile   tesscriptfunctions_console.cpp:17061
namespace f4m_14052e260 {
void* memset_f(void* dest, int value, unsigned __int64 count) throw();

struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;

class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    ~BSFixedString() throw();
    const char* data;
};

namespace GameScript
{
class Profiler
{
public:
    void UnregisterScriptForProfile(const BSFixedString& arScriptName) throw();
};
}

class GameVM
{
public:
    GameScript::Profiler* GetProfiler();
};

class ConsoleLog
{
public:
    void PrintLine(const char* format, ...) throw();
};

extern GameVM* DAT_1458d3308;
extern ConsoleLog* DAT_1458e0ae0;
extern const char DAT_142c9fa88[];

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* params, const char* compiled, unsigned int& offset,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* locals, ...) throw();

    // src: PC_PDB_2019 0x14052e260
    static bool StopPapyrusScriptProfile(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                         TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                         ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

bool Script::StopPapyrusScriptProfile(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                      TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                      ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    char pscriptName[512];
    memset_f(pscriptName, 0, sizeof(pscriptName));
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
                         apScriptLocals, pscriptName))
        return false;
    GameScript::Profiler* profiler = DAT_1458d3308->GetProfiler();
    if (profiler)
    {
        profiler->UnregisterScriptForProfile(BSFixedString(pscriptName));
    }
    else
    {
        DAT_1458e0ae0->PrintLine(DAT_142c9fa88);
    }
    return true;
}
}   // namespace f4m_14052e260

// @f4 0x14052e340
// Script::StartPapyrusFormProfile   tesscriptfunctions_console.cpp:17091
namespace f4m_14052e350 {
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
class PapyrusProfiler;

extern void* DAT_1458d3308;

// Turns objects into Papyrus handles; slots 6 (vtable offset 0x30) and 7 (0x38) are the ones used.
class ObjectHandlePolicyVirtuals7 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual uint64_t EmptyHandle();                                                // 6
    virtual uint64_t GetHandleForObject(uint32_t formType, const TESForm* form);  // 7
};

// The Papyrus virtual machine as used here: reference-counted (count at +8), object handle policy at slot 51
// (vtable offset 0x198).
class VirtualMachineVirtuals51 {
public:
    virtual ~VirtualMachineVirtuals51();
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
    virtual ObjectHandlePolicyVirtuals7* GetObjectHandlePolicy();  // 51

    volatile long refCount;  // 08
};

PapyrusProfiler* GameVM_GetProfiler(void* gameVM);                    // the profiler, or NULL when profiling is off
void GameScript_Profiler_RegisterObjectForProfile(PapyrusProfiler* profiler, uint64_t handle);    // starts profiling an object

// src: STRING "StartPapyrusFormProfile" in the console command table (its execute slot points here); named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Starts Papyrus profiling for the given form, holding a reference on the virtual machine while it gets the handle.
bool Cmd_StartPapyrusFormProfile_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                         TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                         ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* form = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &form)) {
        return false;
    }
    if (form) {
        PapyrusProfiler* profiler = GameVM_GetProfiler(DAT_1458d3308);
        if (profiler) {
            VirtualMachineVirtuals51* vm = NULL;
            VirtualMachineVirtuals51* shared = *reinterpret_cast<VirtualMachineVirtuals51**>(static_cast<char*>(DAT_1458d3308) + 0xB0);
            if (shared) {
                vm = shared;
                _InterlockedIncrement(&vm->refCount);
            }
            GameScript_Profiler_RegisterObjectForProfile(profiler, vm->GetObjectHandlePolicy()->GetHandleForObject(reinterpret_cast<const uint8_t*>(form)[0x1A], form));
            if (_InterlockedExchangeAdd(&vm->refCount, -1) - 1 == 0) {
                delete vm;
            }
            return true;
        }
        DAT_1458e0ae0->ConsoleLog_PrintLine("Papyrus profiling is disabled - profile request ignored");
    } else {
        DAT_1458e0ae0->ConsoleLog_PrintLine("Can't profile a nullptr object");
    }
    return true;
}
}   // namespace f4m_14052e350

// @f4 0x14052e450
// Script::StopPapyrusFormProfile   tesscriptfunctions_console.cpp:17131
namespace f4m_14052e460 {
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
class PapyrusProfiler;

extern void* DAT_1458d3308;

// Turns objects into Papyrus handles; slots 6 (vtable offset 0x30) and 7 (0x38) are the ones used.
class ObjectHandlePolicyVirtuals7 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual uint64_t EmptyHandle();                                                // 6
    virtual uint64_t GetHandleForObject(uint32_t formType, const TESForm* form);  // 7
};

// The Papyrus virtual machine as used here: reference-counted (count at +8), object handle policy at slot 51
// (vtable offset 0x198).
class VirtualMachineVirtuals51 {
public:
    virtual ~VirtualMachineVirtuals51();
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
    virtual ObjectHandlePolicyVirtuals7* GetObjectHandlePolicy();  // 51

    volatile long refCount;  // 08
};

PapyrusProfiler* GameVM_GetProfiler(void* gameVM);                    // the profiler, or NULL when profiling is off
void GameScript_Profiler_UnregisterObjectForProfile(PapyrusProfiler* profiler, uint64_t handle);    // stops profiling an object

// src: STRING "StopPapyrusFormProfile" in the console command table (its execute slot points here); named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Stops Papyrus profiling for the given form, holding a reference on the virtual machine while it gets the handle.
bool Cmd_StopPapyrusFormProfile_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                         TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                         ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* form = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &form)) {
        return false;
    }
    if (form) {
        PapyrusProfiler* profiler = GameVM_GetProfiler(DAT_1458d3308);
        if (profiler) {
            VirtualMachineVirtuals51* vm = NULL;
            VirtualMachineVirtuals51* shared = *reinterpret_cast<VirtualMachineVirtuals51**>(static_cast<char*>(DAT_1458d3308) + 0xB0);
            if (shared) {
                vm = shared;
                _InterlockedIncrement(&vm->refCount);
            }
            GameScript_Profiler_UnregisterObjectForProfile(profiler, vm->GetObjectHandlePolicy()->GetHandleForObject(reinterpret_cast<const uint8_t*>(form)[0x1A], form));
            if (_InterlockedExchangeAdd(&vm->refCount, -1) - 1 == 0) {
                delete vm;
            }
            return true;
        }
        DAT_1458e0ae0->ConsoleLog_PrintLine("Papyrus profiling is disabled - profile request ignored");
    } else {
        DAT_1458e0ae0->ConsoleLog_PrintLine("Can't profile a nullptr object");
    }
    return true;
}
}   // namespace f4m_14052e460

// @f4 0x14052e8a0
// Script::TogglePapyrusGlobalProfiler   tesscriptfunctions_console.cpp:17272
namespace f4m_14052e8b0 {
struct ScriptProfiler;
struct ConsoleLog;

struct ScriptInterface
{
    virtual void Destroy(unsigned flags) throw();
    long referenceCount;
};

struct ScriptRuntime
{
    uint8_t state[0xb0];
    ScriptInterface* interface;
};

extern ScriptRuntime* DAT_1458d3308;
extern ConsoleLog* DAT_1458e0ae0;
extern const char DAT_142c9fa88[];

ScriptProfiler* GameVM_GetProfiler(ScriptRuntime* runtime);
bool GameScript_Profiler_IsGlobalProfiling(ScriptProfiler* profiler) throw();
void GameScript_Profiler_GlobalProfiling(ScriptProfiler* profiler, bool enabled) throw();
void ConsoleLog_PrintLine(ConsoleLog* log, const char* format, ...) throw();

struct ScriptInterfaceReference
{
    ScriptInterface* retained;

    explicit ScriptInterfaceReference(ScriptInterface* target) throw() : retained(0)
    {
        if (target)
        {
            retained = target;
            _InterlockedIncrement(&target->referenceCount);
        }
    }
    void Release() throw()
    {
        if (retained && _InterlockedDecrement(&retained->referenceCount) == 0)
            retained->Destroy(1);
    }
};

bool Script_TogglePapyrusGlobalProfiler()
{
    ScriptProfiler* profiler = GameVM_GetProfiler(DAT_1458d3308);
    if (profiler)
    {
        ScriptInterfaceReference reference(DAT_1458d3308->interface);

        const bool enabled = !GameScript_Profiler_IsGlobalProfiling(profiler);
        GameScript_Profiler_GlobalProfiling(profiler, enabled);
        ConsoleLog_PrintLine(DAT_1458e0ae0, "Papyrus global profiling >> %s",
            enabled ? "Started" : "Stopped");
        reference.Release();

    }
    else
    {
        ConsoleLog_PrintLine(DAT_1458e0ae0, DAT_142c9fa88);
    }
    return true;
}
}   // namespace f4m_14052e8b0

// @f4 0x14052e980
// Script::ReloadPapyrusScript   tesscriptfunctions_console.cpp:17305
namespace f4m_14052e990 {
struct ScriptReloadEntry {
    void* owner;
    void* value;
};

struct ScriptReloadState {
    uint32_t flags;
    uint32_t entryCount;
    uint32_t previousCount;
    uint32_t currentCount;
    void* descriptor;
    void* owner;
    ScriptReloadEntry* entries;
};

struct ScriptReloadContext {
    void* result;
    ScriptReloadState state;
};

extern void* DAT_1458e0ae0;
extern void* DAT_1458d3308;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern unsigned char DAT_1436f1284;
extern const char DAT_142c9fb60[];

bool Script_ParseParameters(void* manager, const char* name, void* setting, void* listener, void* context, void* options,
                   void* output, char* path);
void ConsoleLog_PrintLine(void* console, const char* format, ...);
void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool useAlignedAlloc);
void* BSFixedString_ctor_2(void* value, char* path);
void BSTScatterTableBase_SetAtImpl(ScriptReloadState* state, void* begin, void* end);
void BSFixedString_dtor(void* value);
void GameVM_ReloadScripts(void* manager, void* result, bool reload, uint32_t* succeeded, uint32_t* failed);
void BSTScatterTableBase_dtor(ScriptReloadState* state);

// Console command: reloads the named script and the scripts related to it, then prints how many reloaded.
bool Script_ReloadPapyrusScript(void* manager, const char* name, void* listener, void* context, void* options, void* output,
                   void* reserved, void* setting)
{
    char path[512];
    memset(path, 0, sizeof(path));
    if (!Script_ParseParameters(manager, name, setting, listener, context, options, output, path))
        return false;

    ConsoleLog_PrintLine(DAT_1458e0ae0, "Reloading %s and related scripts...", path);

    uint32_t succeeded = 0;
    uint32_t failed = 0;
    ScriptReloadContext reload;
    reload.state.entryCount = 1;
    reload.state.previousCount = 1;
    reload.state.currentCount = 1;
    reload.state.descriptor = &DAT_1436f1284;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    reload.state.entries = static_cast<ScriptReloadEntry*>(MemoryManager_Allocate(&DAT_1438cc980, 16, 0, false));
    if (reload.state.entries) {
        uint32_t remaining = reload.state.entryCount;
        if (remaining != 0) {
            void** value = &reload.state.entries->value;
            do {
                *value = 0;
                value += 2;
                --remaining;
            } while (remaining != 0);
        }
    }

    void* pathValue;
    void* value = BSFixedString_ctor_2(&pathValue, path);
    BSTScatterTableBase_SetAtImpl(&reload.state, value, value);
    BSFixedString_dtor(&pathValue);

    GameVM_ReloadScripts(DAT_1458d3308, &reload.result, true, &succeeded, &failed);
    if (failed != 0)
        ConsoleLog_PrintLine(DAT_1458e0ae0, DAT_142c9fb60, succeeded, failed);
    else
        ConsoleLog_PrintLine(DAT_1458e0ae0, "%u scripts successfully reloaded", succeeded);

    BSTScatterTableBase_dtor(&reload.state);
    return true;
}
}   // namespace f4m_14052e990

// @f4 0x14052eb50
// Script::ToggleCollisionMesh   tesscriptfunctions_console.cpp:17454
namespace f4m_14052eb60 {
// Always true (a trivial override).
bool Script_ToggleCollisionMesh()
{
    return true;
}
}   // namespace f4m_14052eb60

// @f4 0x14052eb60
// Script::ToggleHavokStepOverlay   tesscriptfunctions_console.cpp:17469
namespace f4m_14052eb70 {
// Always true (a trivial override).
bool Script_ToggleHavokStepOverlay()
{
    return true;
}
}   // namespace f4m_14052eb70

// @f4 0x14052eb70
// Script::ClearAchievement   tesscriptfunctions_console.cpp:14965
namespace f4m_14052eb80 {
// Always true (a trivial override).
bool Script_ClearAchievement()
{
    return true;
}
}   // namespace f4m_14052eb80

// @f4 0x14052eb80
// Script::ForceGameReset   tesscriptfunctions_console.cpp:17719
namespace f4m_14052eb90 {
struct FUN_14052eb90_State
{
    uint8_t unk00[0x25];
    bool    first;  // 0x25
    bool    second; // 0x26
};

extern FUN_14052eb90_State* appMain;

// Reasoned: a console/script command that sets two flags of the global state.
bool Script_ForceGameReset()
{
    FUN_14052eb90_State* state = appMain;
    state->first = true;
    state->second = true;
    return true;
}
}   // namespace f4m_14052eb90

// @f4 0x14052eba0
// Script::ForceCloseFiles   tesscriptfunctions_console.cpp:17743
namespace f4m_14052ebb0 {
extern void* DAT_1458cf080;

void TESDataHandler_CloseAllTES(void*, bool);

bool Script_ForceCloseFiles()
{
    TESDataHandler_CloseAllTES(DAT_1458cf080, true);
    return true;
}
}   // namespace f4m_14052ebb0

// @f4 0x14052ebc0
// Script::HotLoadPlugin   tesscriptfunctions_console.cpp:17769
namespace f4m_14052ebd0 {
struct ConditionParameters;
struct ObjectReference;
struct ConditionSource;
struct ConditionState;
struct ReferenceList;
struct TESDataHandler;

extern TESDataHandler* DAT_1458cf080;

bool Script_ParseParameters(const ConditionParameters* parameters, const uint8_t* script,
    uint32_t* cursor, ObjectReference* subject, ConditionSource* source,
    ConditionState* state, ReferenceList* references, char* pluginName);
void TESDataHandler_HotLoadPlugin(TESDataHandler* handler, const char* pluginName);
void TESDataHandler_CloseAllTES(TESDataHandler* handler, bool refresh);

bool Script_HotLoadPlugin(const ConditionParameters* parameters, const uint8_t* script,
    ObjectReference* subject, ConditionSource* source, ConditionState* state,
    ReferenceList* references, float*, uint32_t* cursor)
{
    char pluginName[512];
    if (Script_ParseParameters(parameters, script, cursor, subject, source, state, references, pluginName))
    {
        TESDataHandler_HotLoadPlugin(DAT_1458cf080, pluginName);
        TESDataHandler_CloseAllTES(DAT_1458cf080, true);
        return true;
    }
    return false;
}
}   // namespace f4m_14052ebd0

// @f4 0x14052ec40
// Script::GenerateBendableSpline   tesscriptfunctions_console.cpp:17807
namespace f4m_14052ec50 {
// NiPoint3::ZERO, the engine's shared origin  // src: PDB 1.10.155
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

class BSTextureSet;
class TESObjectREFR;
class Script;

struct NiColor
{
    float r;
    float g;
    float b;
};

class NiNode : public NiRefObject
{
public:
    unsigned char m_pad[0x130];
};

NiNode* NiNode_ctor(NiNode* apObject, unsigned int auiFlags);   // NiNode::NiNode

namespace BSProceduralGeometry
{
    namespace BendableSpline
    {
        struct GenerationParams
        {
            NiPoint3 StartPos;               // 0x00
            NiPoint3 EndPos;                 // 0x0c
            float fThickness;                // 0x18
            float fSegmentLength;            // 0x1c
            float fSegmentLengthMult;        // 0x20
            float fSlack;                    // 0x24
            float fFlexibility;              // 0x28
            float fWindSensibility;          // 0x2c
            bool bEndDetached;               // 0x30
            float fNumTiles;                 // 0x34
            NiColor Color;                   // 0x38
            unsigned __int16 usNumSlices;    // 0x44
            unsigned __int8 ucBendAxis;      // 0x46
            bool bScaleTextureCoords;        // 0x47
        };

        void CreateInstance(NiNode* apNode, GenerationParams const& aParams, BSTextureSet* apTextureSet, bool abUnused1, bool abUnused2);   // 0x141cd9200
    }
}

class Script
{
public:
    static bool ParseParameters(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams, unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);   // 0x1404e37d0
    static bool GenerateBendableSpline(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);   // src: PC_PDB_2019 0x14052ec50
};

bool Script::GenerateBendableSpline(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams,
                                    TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                    ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    float fthickness = 0.0f;
    float fslack = 0.0f;
    NiPoint3 startPos;
    startPos.x = NiPoint3_ZERO;
    startPos.y = DAT_145c08da4;
    startPos.z = DAT_145c08da8;
    NiPoint3 endPos;
    endPos.x = NiPoint3_ZERO;
    endPos.y = DAT_145c08da4;
    endPos.z = DAT_145c08da8;

    if (!Script::ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
                                 apScriptLocals, &startPos.x, &startPos.y, &startPos.z, &endPos.x, &endPos.y, &endPos.z,
                                 &fthickness, &fslack))
        return false;

    BSProceduralGeometry::BendableSpline::GenerationParams Params;
    Params.fSegmentLength = 0.0f;
    Params.fSegmentLengthMult = 1.0f;
    Params.fFlexibility = 0.0f;
    Params.fWindSensibility = 0.0f;
    Params.bEndDetached = false;
    Params.fNumTiles = 1.0f;
    Params.Color.r = 0.1f;
    Params.Color.g = 0.1f;
    Params.Color.b = 0.1f;
    Params.StartPos.x = startPos.x;
    Params.StartPos.y = startPos.y;
    Params.StartPos.z = startPos.z;
    Params.EndPos.x = endPos.x;
    Params.EndPos.y = endPos.y;
    Params.EndPos.z = endPos.z;
    Params.usNumSlices = 4;
    Params.ucBendAxis = 0xFF;
    Params.bScaleTextureCoords = true;
    Params.fThickness = fthickness;
    Params.fSlack = fslack;

    NiNode* pNode;
    NiNode* pMemory = (NiNode*)MemoryManager::Instance().Allocate(sizeof(NiNode), 0x10, true);
    if (pMemory)
    {
        pNode = NiNode_ctor(pMemory, 0);
        if (pNode)
            pNode->IncRefCount();
    }
    else
        pNode = nullptr;

    BSProceduralGeometry::BendableSpline::CreateInstance(pNode, Params, nullptr, false, false);

    if (pNode)
        pNode->DecRefCount();

    return true;
}
}   // namespace f4m_14052ec50

// @f4 0x14052f050
// Script::PushCameraFunction   tesscriptfunctions_console.cpp:17904
namespace f4m_14052f060 {
// Always true (a trivial override).
bool Script_PushCameraFunction()
{
    return true;
}
}   // namespace f4m_14052f060

// @f4 0x14052f060
// Script::MoveToEditorCameraFunction   tesscriptfunctions_console.cpp:17949
namespace f4m_14052f070 {
// Always true (a trivial override).
bool Script_MoveToEditorCameraFunction()
{
    return true;
}
}   // namespace f4m_14052f070

// @f4 0x14052f070
// Script::MoveToEditorSelectionFunction   tesscriptfunctions_console.cpp:17973
namespace f4m_14052f080 {
// Always true (a trivial override).
bool Script_MoveToEditorSelectionFunction()
{
    return true;
}
}   // namespace f4m_14052f080

// @f4 0x14052f080
// Script::DumpConditionFunctions   tesscriptfunctions_console.cpp:18120
namespace f4m_14052f090 {
// Always true (a trivial override).
bool Script_DumpConditionFunctions()
{
    return true;
}
}   // namespace f4m_14052f090

// @f4 0x14052f580
// Script::ForceDetectFunction   tesscriptfunctions_console.cpp:18291
namespace f4m_14052f590 {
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

// The reference as an actor (form type 0x41), or NULL.
inline Actor* AsActor(TESObjectREFR* ref)
{
    return reinterpret_cast<const uint8_t*>(ref)[0x1A] == 0x41 ? reinterpret_cast<Actor*>(ref) : NULL;
}

// A form's id (+0x14).
inline uint32_t FormIDOf(const void* form)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const char*>(form) + 0x14);
}

void Actor_ForceDetect(Actor* actor, Actor* target, bool withLineOfSight, float strength);  // forces the actor to detect the target

// src: STRING "ForceDetect" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Forces the calling actor to detect the given actor (with line of sight when the second argument is positive) and,
// when console echo is on, reports it.
bool Cmd_ForceDetect_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                             TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                             ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* target = NULL;
    int32_t withLineOfSight = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &target,
                       &withLineOfSight)) {
        return false;
    }
    Actor* actor = AsActor(refObject);
    Actor* targetActor = target ? AsActor(target) : NULL;
    if (actor && targetActor) {
        Actor_ForceDetect(actor, targetActor, withLineOfSight > 0, -1.0f);
        if (Script_m_bSystemOutput) {
            const uint32_t actorID = FormIDOf(actor);
            const uint32_t targetID = FormIDOf(targetActor);
            ConsoleLog* console = DAT_1458e0ae0;
            console->ConsoleLog_PrintLine("%s (%08X) forced to detect %s (%08X) %s",
                                   reinterpret_cast<TESFormVirtuals58*>(actor)->GetFormEditorID(), actorID,
                                   reinterpret_cast<TESFormVirtuals58*>(targetActor)->GetFormEditorID(), targetID,
                                   withLineOfSight > 0 ? "with LOS" : "");
        }
    }
    return true;
}
}   // namespace f4m_14052f590

// @f4 0x14052f700
// Script::RefreshGlobalTextureFunction   tesscriptfunctions_console.cpp:7261
namespace f4m_14052f710 {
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

extern void* DAT_1458d0800;  // the renderer's global texture state

void BSDFPrePassShader_FreeChargenBoneTintTextures();                              // begins a render-state change
void BSDFPrePassShader_InitChargenBoneTintTextures();                              // ends a render-state change
void BSResource_EntryBucketQueue_Process(void* queue, void** texture);   // queues a refresh of one texture slot

// src: STRING "RefreshGlobalTexture" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Refreshes the named global texture; only "CGSel" is supported, anything else lists the options.
bool Cmd_RefreshGlobalTexture_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                      TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                      ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char name[512] = "";
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, name)) {
        return false;
    }
    if (_stricmp(name, "CGSel") == 0) {
        BSDFPrePassShader_FreeChargenBoneTintTextures();
        void* texture = static_cast<char*>(DAT_1458d0800) + 0x100;
        void* queue = static_cast<char*>(texture) + 0x22600;
        for (int i = 0; i < 64; ++i) {
            BSResource_EntryBucketQueue_Process(queue, &texture);
        }
        BSDFPrePassShader_InitChargenBoneTintTextures();
    } else if (Script_m_bSystemOutput) {
        DAT_1458e0ae0->ConsoleLog_PrintLine("Options: CGSel");
    }
    return true;
}
}   // namespace f4m_14052f710

// @f4 0x14052f830
// Script::ToggleRainOcclusion   tesscriptfunctions_console.cpp:21995
namespace f4m_14052f840 {
// Always true (a trivial override).
bool Script_ToggleRainOcclusion()
{
    return true;
}
}   // namespace f4m_14052f840

// @f4 0x14052f840
// Script::SetGpuMemoryPriority   tesscriptfunctions_console.cpp:22022
namespace f4m_14052f850 {
// Always true (a trivial override).
bool Script_SetGpuMemoryPriority()
{
    return true;
}
}   // namespace f4m_14052f850

// @f4 0x14052f850
// Script::ToggleRainSplashes   tesscriptfunctions_console.cpp:22054
namespace f4m_14052f860 {
// Always true (a trivial override).
bool Script_ToggleRainSplashes()
{
    return true;
}
}   // namespace f4m_14052f860

// @f4 0x14052f860
// Script::CaptureMessage   tesscriptfunctions_console.cpp:22079
namespace f4m_14052f870 {
// Always true (a trivial override).
bool Script_CaptureMessage()
{
    return true;
}
}   // namespace f4m_14052f870

// @f4 0x14052f870
// Script::ToggleTrijuice   tesscriptfunctions_console.cpp:22125
namespace f4m_14052f880 {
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

extern int DAT_146541fa0;  // nonzero while trijuicing is enabled

// src: STRING "ToggleTrijuice" (short name "TJ"), opcode 0x2d9; this is the command's execute function.
// Turns trijuicing on or off and reports the new state on the console.
bool Script_ToggleTrijuice(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    DAT_146541fa0 = !DAT_146541fa0;
    DAT_1458e0ae0->ConsoleLog_PrintLine("Trijuicing is %s", DAT_146541fa0 ? "Enabled" : "Disabled");
    return true;
}
}   // namespace f4m_14052f880

// @f4 0x14052f8c0
// Script::SetPresentThreshold   tesscriptfunctions_console.cpp:22221
namespace f4m_14052f8d0 {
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

extern uint32_t DAT_146542028;  // percentage of scanlines covered before the swap threshold is hit

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetPresentThreshold" (short name "spt", help "Set percentage (0 - 100) of scanlines covered before swap threshold is hit: default 0 (always swap)"), opcode 0x2da; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Sets the present threshold percentage and reports it on the console.
bool Cmd_SetPresentThreshold_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                     TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                     ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t percent = 0;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &percent)) {
        DAT_146542028 = percent;
        DAT_1458e0ae0->ConsoleLog_PrintLine("Present threshold set to %u%%.", percent);
        return true;
    }
    return false;
}
}   // namespace f4m_14052f8d0

// @f4 0x14052f940
// Script::SetPresentInterval   tesscriptfunctions_console.cpp:22253
namespace f4m_14052f950 {
// Always false (a trivial override).
bool Script_SetPresentInterval()
{
    return false;
}
}   // namespace f4m_14052f950

// @f4 0x14052f950
// Script::BNetLoginFunction   tesscriptfunctions_console.cpp:22377
namespace f4m_14052f960 {
// Script_BNetLoginFunction: clears the 32-bit result given as the seventh argument and reports success.  src: reasoned name (placeholder kept)
bool Script_BNetLoginFunction(void* a, void* b, void* c, void* d, void* e, void* f, uint32_t* result)
{
    *result = 0;
    return true;
}
}   // namespace f4m_14052f960

// @f4 0x14052f970
// Script::BNetLoginSSOFunction   tesscriptfunctions_console.cpp:22446
namespace f4m_14052f980 {
// Reasoned: a script condition that is always 0 (its other arguments are not used).
bool Script_BNetLoginSSOFunction(void*, void*, void*, void*, void*, void*, float* result)
{
    *result = 0.0f;
    return true;
}
}   // namespace f4m_14052f980

// @f4 0x14052f990
// Script::BNetLogoutFunction   tesscriptfunctions_console.cpp:22530
namespace f4m_14052f9a0 {
// Always true (a trivial override).
bool Script_BNetLogoutFunction()
{
    return true;
}
}   // namespace f4m_14052f9a0

// @f4 0x14052f9a0
// Script::IsLoggedInFunction   tesscriptfunctions_console.cpp:22571
namespace f4m_14052f9b0 {
// Reasoned: a script condition that is always 0 (its other arguments are not used).
bool Script_IsLoggedInFunction(void*, void*, void*, void*, void*, void*, float* result)
{
    *result = 0.0f;
    return true;
}
}   // namespace f4m_14052f9b0

// @f4 0x14052f9c0
// Script::BNetCreateAccountFunction   tesscriptfunctions_console.cpp:22619
namespace f4m_14052f9d0 {
// Always true (a trivial override).
bool Script_BNetCreateAccountFunction()
{
    return true;
}
}   // namespace f4m_14052f9d0

// @f4 0x14052f9d0
// Script::BNetLinkAccountFunction   tesscriptfunctions_console.cpp:22702
namespace f4m_14052f9e0 {
// Always true (a trivial override).
bool Script_BNetLinkAccountFunction()
{
    return true;
}
}   // namespace f4m_14052f9e0

// @f4 0x14052f9e0
// Script::BNetUnlinkAccountFunction   tesscriptfunctions_console.cpp:22773
namespace f4m_14052f9f0 {
// Always true (a trivial override).
bool Script_BNetUnlinkAccountFunction()
{
    return true;
}
}   // namespace f4m_14052f9f0

// @f4 0x14052f9f0
// Script::RequestOTPFunction   tesscriptfunctions_console.cpp:22847
namespace f4m_14052fa00 {
// Always true (a trivial override).
bool Script_RequestOTPFunction()
{
    return true;
}
}   // namespace f4m_14052fa00

// @f4 0x14052fa00
// Script::VerifyOTPFunction   tesscriptfunctions_console.cpp:22896
namespace f4m_14052fa10 {
// Always true (a trivial override).
bool Script_VerifyOTPFunction()
{
    return true;
}
}   // namespace f4m_14052fa10

// @f4 0x14052fa10
// Script::GetLegalDocsFunction   tesscriptfunctions_console.cpp:22952
namespace f4m_14052fa20 {
// Always true (a trivial override).
bool Script_GetLegalDocsFunction()
{
    return true;
}
}   // namespace f4m_14052fa20

// @f4 0x14052fa20
// Script::AcceptLegalDocFunction   tesscriptfunctions_console.cpp:23032
namespace f4m_14052fa30 {
// Always true (a trivial override).
bool Script_AcceptLegalDocFunction()
{
    return true;
}
}   // namespace f4m_14052fa30

// @f4 0x14052fa30
// Script::SubscribeUGCFunction   tesscriptfunctions_console.cpp:23095
namespace f4m_14052fa40 {
// Always true (a trivial override).
bool Script_SubscribeUGCFunction()
{
    return true;
}
}   // namespace f4m_14052fa40

// @f4 0x14052fa40
// Script::UnsubscribeUGCFunction   tesscriptfunctions_console.cpp:23149
namespace f4m_14052fa50 {
// Always true (a trivial override).
bool Script_UnsubscribeUGCFunction()
{
    return true;
}
}   // namespace f4m_14052fa50

// @f4 0x14052fa50
// Script::GetSubscribedListFunction   tesscriptfunctions_console.cpp:23203
namespace f4m_14052fa60 {
// Always true (a trivial override).
bool Script_GetSubscribedListFunction()
{
    return true;
}
}   // namespace f4m_14052fa60

// @f4 0x14052fa60
// Script::FollowUGCFunction   tesscriptfunctions_console.cpp:23261
namespace f4m_14052fa70 {
// Always true (a trivial override).
bool Script_FollowUGCFunction()
{
    return true;
}
}   // namespace f4m_14052fa70

// @f4 0x14052fa70
// Script::UnfollowUGCFunction   tesscriptfunctions_console.cpp:23315
namespace f4m_14052fa80 {
// Always true (a trivial override).
bool Script_UnfollowUGCFunction()
{
    return true;
}
}   // namespace f4m_14052fa80

// @f4 0x14052fa80
// Script::GetFollowedListFunction   tesscriptfunctions_console.cpp:23369
namespace f4m_14052fa90 {
// Always true (a trivial override).
bool Script_GetFollowedListFunction()
{
    return true;
}
}   // namespace f4m_14052fa90

// @f4 0x14052fa90
// Script::GetUGCDetailsFunction   tesscriptfunctions_console.cpp:23427
namespace f4m_14052faa0 {
// Always true (a trivial override).
bool Script_GetUGCDetailsFunction()
{
    return true;
}
}   // namespace f4m_14052faa0

// @f4 0x14052faa0
// Script::DownloadUGCFunction   tesscriptfunctions_console.cpp:23489
namespace f4m_14052fab0 {
// Always true (a trivial override).
bool Script_DownloadUGCFunction()
{
    return true;
}
}   // namespace f4m_14052fab0

// @f4 0x140530b60
// Script::UpdateFlexSettings   tesscriptfunctions_console.cpp:24302
namespace f4m_140530b70 {
template <class T>
struct FlexSetting {
    void* vtable;
    T value;
    const char* name;
};

extern bool Script_ParseParameters(void*, void*, unsigned int*, void*, void*, void*, void*, ...);
extern void NVFlex_Reset();
extern void NVFlex_ToggleRecording(bool snapshot);
extern bool NVFlex_IsEnabled();
extern void SettingHandlerMap_SettingUpdated(void* setting);
extern void ConsoleLog_PrintLine(void* console, const char* format, ...);
extern void* DAT_1458e0ae0;
extern bool NVFlex_disabled;
extern bool NVFlex_drawParticles;
extern bool NVFlex_drawBounds;
extern bool NVFlex_drawCollision;
extern bool NVFlex_drawMeshes;
extern float NVFlex_adhesion;
extern float NVFlex_collisionDistance;
extern float NVFlex_damping;
extern float NVFlex_dissipation;
extern float NVFlex_frictionDynamic;
extern float NVFlex_frictionStatic;
extern float NVFlex_frictionParticle;
extern FlexSetting<int> NVFlex_iQuality;
extern FlexSetting<float> NVFlex_fKillRadius0;
extern FlexSetting<int> NVFlex_iMaxNeighbors0;
extern FlexSetting<int> NVFlex_iMaxParticles0;
extern FlexSetting<float> NVFlex_fKillRadius1;
extern FlexSetting<int> NVFlex_iMaxNeighbors1;
extern FlexSetting<int> NVFlex_iMaxParticles1;
extern FlexSetting<float> NVFlex_fKillRadius2;
extern FlexSetting<int> NVFlex_iMaxNeighbors2;
extern FlexSetting<int> NVFlex_iMaxParticles2;
extern float NVFlex_maxSpeed;
extern float NVFlex_radius;
extern float NVFlex_restitution;
extern float NVFlex_sleepThreshold;
extern float NVFlex_solidRestDistance;
extern bool NVFlex_screenShot;

bool Script_UpdateFlexSettings(void* params, void* scriptData, void* subject, void* containingRef,
                   void* script, void* locals, double* result, unsigned int* offset)
{
    char command[512] = "";
    float value = -1.0f;
    if (!Script_ParseParameters(params, scriptData, offset, subject, containingRef, script, locals, command, &value))
        return false;

    if (_stricmp(command, "off") == 0) {
        NVFlex_disabled = true;
        NVFlex_Reset();
        return true;
    }

    if (_stricmp(command, "on") == 0) {
        NVFlex_disabled = false;
        NVFlex_Reset();
        return true;
    }

    if (_stricmp(command, "reset") == 0) {
        NVFlex_Reset();
        return true;
    }

    if (_stricmp(command, "record") == 0) {
        NVFlex_ToggleRecording(false);
        return true;
    }

    if (_stricmp(command, "snapshot") == 0) {
        NVFlex_ToggleRecording(true);
        return true;
    }

    if (_stricmp(command, "drawParticles") == 0) {
        NVFlex_drawParticles = !NVFlex_drawParticles;
        return true;
    }

    if (_stricmp(command, "drawBounds") == 0) {
        NVFlex_drawBounds = !NVFlex_drawBounds;
        return true;
    }

    if (_stricmp(command, "drawCollision") == 0) {
        NVFlex_drawCollision = !NVFlex_drawCollision;
        return true;
    }

    if (_stricmp(command, "drawMeshes") == 0) {
        NVFlex_drawMeshes = !NVFlex_drawMeshes;
        return true;
    }

    if (_stricmp(command, "adhesion") == 0) {
        if (value >= 0.0f) {
            NVFlex_adhesion = value;
        } else {
            ConsoleLog_PrintLine(DAT_1458e0ae0, "  nvf adhesion %f", NVFlex_adhesion);
            ConsoleLog_PrintLine(DAT_1458e0ae0, "    sets how strongly particles stick to shapes");
        }
        return true;
    }

    if (_stricmp(command, "collDist") == 0) {
        if (value >= 0.0f) {
            NVFlex_collisionDistance = value;
        } else {
            ConsoleLog_PrintLine(DAT_1458e0ae0, "  nvf collDist %f", NVFlex_collisionDistance);
            ConsoleLog_PrintLine(DAT_1458e0ae0, "    sets the distance particles maintain against shapes");
        }
        return true;
    }

    if (_stricmp(command, "damping") == 0) {
        if (value >= 0.0f) {
            NVFlex_damping = value;
        } else {
            ConsoleLog_PrintLine(DAT_1458e0ae0, "  nvf damping %f", NVFlex_damping);
            ConsoleLog_PrintLine(DAT_1458e0ae0, "    sets a drag force applied opposite to the particle velocity");
        }
        return true;
    }

    if (_stricmp(command, "dissipation") == 0) {
        if (value >= 0.0f) {
            NVFlex_damping = value;
        } else {
            ConsoleLog_PrintLine(DAT_1458e0ae0, "  nvf dissipation %f", NVFlex_dissipation);
            ConsoleLog_PrintLine(DAT_1458e0ae0, "    damps particle velocity based on how many particle contacts it has");
        }
        return true;
    }

    if (_stricmp(command, "dynFric") == 0) {
        if (value >= 0.0f) {
            NVFlex_frictionDynamic = value;
        } else {
            ConsoleLog_PrintLine(DAT_1458e0ae0, "  nvf dynFric %f", NVFlex_frictionDynamic);
            ConsoleLog_PrintLine(DAT_1458e0ae0, "    Coefficient of friction used when colliding against shapes");
        }
        return true;
    }

    if (_stricmp(command, "statFric") == 0) {
        if (value >= 0.0f) {
            NVFlex_frictionStatic = value;
        } else {
            ConsoleLog_PrintLine(DAT_1458e0ae0, "  nvf statFric %f", NVFlex_frictionStatic);
            ConsoleLog_PrintLine(DAT_1458e0ae0, "    Coefficient of static friction used when colliding against shapes");
        }
        return true;
    }

    if (_stricmp(command, "partFric") == 0) {
        if (value >= 0.0f) {
            NVFlex_frictionParticle = value;
        } else {
            ConsoleLog_PrintLine(DAT_1458e0ae0, "  nvf partFric %f", NVFlex_frictionParticle);
            ConsoleLog_PrintLine(DAT_1458e0ae0, "    Coefficient of friction used when colliding particles");
        }
        return true;
    }

    if (_stricmp(command, "quality") == 0) {
        if (value >= 0.0f) {
            int level = static_cast<int>(value);
            if (level < 0)
                level = 0;
            else if (level > 2)
                level = 2;
            NVFlex_iQuality.value = level;
            SettingHandlerMap_SettingUpdated(&NVFlex_iQuality);
            NVFlex_Reset();
        } else {
            ConsoleLog_PrintLine(DAT_1458e0ae0, "  nvf quality %i", NVFlex_iQuality.value);
        }
        if (NVFlex_iQuality.value < 1)
            ConsoleLog_PrintLine(DAT_1458e0ae0, "  nvf killRadius/maxNeighbors/maxParticles %f %i %i", NVFlex_fKillRadius0.value, NVFlex_iMaxNeighbors0.value, NVFlex_iMaxParticles0.value);
        else if (NVFlex_iQuality.value == 1)
            ConsoleLog_PrintLine(DAT_1458e0ae0, "  nvf killRadius/maxNeighbors/maxParticles %f %i %i", NVFlex_fKillRadius1.value, NVFlex_iMaxNeighbors1.value, NVFlex_iMaxParticles1.value);
        else
            ConsoleLog_PrintLine(DAT_1458e0ae0, "  nvf killRadius/maxNeighbors/maxParticles %f %i %i", NVFlex_fKillRadius2.value, NVFlex_iMaxNeighbors2.value, NVFlex_iMaxParticles2.value);
        return true;
    }

    if (_stricmp(command, "killRadius0") == 0) {
        if (value >= 0.0f) {
            NVFlex_fKillRadius0.value = value;
            SettingHandlerMap_SettingUpdated(&NVFlex_fKillRadius0);
            if (NVFlex_iQuality.value == 0)
                NVFlex_Reset();
        }
        return true;
    }

    if (_stricmp(command, "killRadius1") == 0) {
        if (value >= 0.0f) {
            NVFlex_fKillRadius1.value = value;
            SettingHandlerMap_SettingUpdated(&NVFlex_fKillRadius1);
            if (NVFlex_iQuality.value == 1)
                NVFlex_Reset();
        }
        return true;
    }

    if (_stricmp(command, "killRadius2") == 0) {
        if (value >= 0.0f) {
            NVFlex_fKillRadius2.value = value;
            SettingHandlerMap_SettingUpdated(&NVFlex_fKillRadius2);
            if (NVFlex_iQuality.value == 2)
                NVFlex_Reset();
        }
        return true;
    }

    if (_stricmp(command, "maxNeighbors0") == 0) {
        if (value >= 0.0f) {
            NVFlex_iMaxNeighbors0.value = static_cast<int>(value);
            SettingHandlerMap_SettingUpdated(&NVFlex_iMaxNeighbors0);
            if (NVFlex_iQuality.value == 0)
                NVFlex_Reset();
        }
        return true;
    }

    if (_stricmp(command, "maxNeighbors1") == 0) {
        if (value >= 0.0f) {
            NVFlex_iMaxNeighbors1.value = static_cast<int>(value);
            SettingHandlerMap_SettingUpdated(&NVFlex_iMaxNeighbors1);
            if (NVFlex_iQuality.value == 1)
                NVFlex_Reset();
        }
        return true;
    }

    if (_stricmp(command, "maxNeighbors2") == 0) {
        if (value >= 0.0f) {
            NVFlex_iMaxNeighbors2.value = static_cast<int>(value);
            SettingHandlerMap_SettingUpdated(&NVFlex_iMaxNeighbors2);
            if (NVFlex_iQuality.value == 2)
                NVFlex_Reset();
        }
        return true;
    }

    if (_stricmp(command, "maxParticles0") == 0) {
        if (value >= 0.0f) {
            NVFlex_iMaxParticles0.value = static_cast<int>(value);
            SettingHandlerMap_SettingUpdated(&NVFlex_iMaxParticles0);
            if (NVFlex_iQuality.value == 0)
                NVFlex_Reset();
        }
        return true;
    }

    if (_stricmp(command, "maxParticles1") == 0) {
        if (value >= 0.0f) {
            NVFlex_iMaxParticles1.value = static_cast<int>(value);
            SettingHandlerMap_SettingUpdated(&NVFlex_iMaxParticles1);
            if (NVFlex_iQuality.value == 1)
                NVFlex_Reset();
        }
        return true;
    }

    if (_stricmp(command, "maxParticles2") == 0) {
        if (value >= 0.0f) {
            NVFlex_iMaxParticles2.value = static_cast<int>(value);
            SettingHandlerMap_SettingUpdated(&NVFlex_iMaxParticles2);
            if (NVFlex_iQuality.value == 2)
                NVFlex_Reset();
        }
        return true;
    }

    if (_stricmp(command, "maxSpeed") == 0) {
        if (value >= 0.0f) {
            NVFlex_maxSpeed = value;
        } else {
            ConsoleLog_PrintLine(DAT_1458e0ae0, "  nvf maxSpeed %f", NVFlex_maxSpeed);
            ConsoleLog_PrintLine(DAT_1458e0ae0, "    Particle velocity will be clamped to this magnitude at the end of each step");
        }
        return true;
    }

    if (_stricmp(command, "radius") == 0) {
        if (value >= 0.0f) {
            NVFlex_radius = value;
        } else {
            ConsoleLog_PrintLine(DAT_1458e0ae0, "  nvf radius %f", NVFlex_radius);
            ConsoleLog_PrintLine(DAT_1458e0ae0, "    The maximum interaction radius for particles");
        }
        return true;
    }

    if (_stricmp(command, "restitution") == 0) {
        if (value >= 0.0f) {
            NVFlex_restitution = value;
        } else {
            ConsoleLog_PrintLine(DAT_1458e0ae0, "  nvf restitution %f", NVFlex_restitution);
            ConsoleLog_PrintLine(DAT_1458e0ae0, "    bounce used when colliding against shapes, particle collisions are always inelastic");
        }
        return true;
    }

    if (_stricmp(command, "sleep") == 0) {
        if (value >= 0.0f) {
            NVFlex_sleepThreshold = value;
        } else {
            ConsoleLog_PrintLine(DAT_1458e0ae0, "  nvf sleep %f", NVFlex_sleepThreshold);
            ConsoleLog_PrintLine(DAT_1458e0ae0, "    Particles with a velocity magnitude < this threshold will be considered fixed");
        }
        return true;
    }

    if (_stricmp(command, "restDist") == 0) {
        if (value >= 0.0f) {
            NVFlex_solidRestDistance = value;
        } else {
            ConsoleLog_PrintLine(DAT_1458e0ae0, "  nvf restDist %f", NVFlex_solidRestDistance);
            ConsoleLog_PrintLine(DAT_1458e0ae0, "    the distance particles attempt to maintain from each other; clamped to (0... radius]");
        }
        return true;
    }

    if (_stricmp(command, "screenShot") == 0) {
        NVFlex_screenShot = !NVFlex_screenShot;
        if (NVFlex_screenShot)
            ConsoleLog_PrintLine(DAT_1458e0ae0, "Screen Capture for shooting stuff is ON!");
        else
            ConsoleLog_PrintLine(DAT_1458e0ae0, "Screen Capture for shooting stuff is OFF :(");
        return true;
    }

    if (_stricmp(command, "info") == 0) {
        ConsoleLog_PrintLine(DAT_1458e0ae0, "Flex Settings");
        if (!NVFlex_IsEnabled())
            ConsoleLog_PrintLine(DAT_1458e0ae0, "  [DISABLED]");
        ConsoleLog_PrintLine(DAT_1458e0ae0, "  screenShot %s", NVFlex_screenShot ? "on" : "off");
        ConsoleLog_PrintLine(DAT_1458e0ae0, "  adhesion = %.2f", NVFlex_adhesion);
        ConsoleLog_PrintLine(DAT_1458e0ae0, "  collDist = %.2f", NVFlex_collisionDistance);
        ConsoleLog_PrintLine(DAT_1458e0ae0, "  damping = %.2f", NVFlex_damping);
        ConsoleLog_PrintLine(DAT_1458e0ae0, "  dissipation = %.2f", NVFlex_dissipation);
        ConsoleLog_PrintLine(DAT_1458e0ae0, "  dynFric = %.2f", NVFlex_frictionDynamic);
        ConsoleLog_PrintLine(DAT_1458e0ae0, "  statFric = %.2f", NVFlex_frictionStatic);
        ConsoleLog_PrintLine(DAT_1458e0ae0, "  partFric = %.2f", NVFlex_frictionParticle);
        ConsoleLog_PrintLine(DAT_1458e0ae0, "  maxSpeed = %.2f", NVFlex_maxSpeed);
        ConsoleLog_PrintLine(DAT_1458e0ae0, "  radius = %.2f", NVFlex_radius);
        ConsoleLog_PrintLine(DAT_1458e0ae0, "  restitution = %.2f", NVFlex_restitution);
        ConsoleLog_PrintLine(DAT_1458e0ae0, "  sleep = %.2f", NVFlex_sleepThreshold);
        ConsoleLog_PrintLine(DAT_1458e0ae0, "  restDist = %.2f", NVFlex_solidRestDistance);
        return true;
    }

    ConsoleLog_PrintLine(DAT_1458e0ae0, "  nvf <off|on>");
    ConsoleLog_PrintLine(DAT_1458e0ae0, "  screenShot toggle");
    ConsoleLog_PrintLine(DAT_1458e0ae0, "  record toggle");
    ConsoleLog_PrintLine(DAT_1458e0ae0, "  reset");
    ConsoleLog_PrintLine(DAT_1458e0ae0, "  adhesion <J/m^2>");
    ConsoleLog_PrintLine(DAT_1458e0ae0, "  collDist <m>");
    ConsoleLog_PrintLine(DAT_1458e0ae0, "  damping <scale>");
    ConsoleLog_PrintLine(DAT_1458e0ae0, "  dissipation <scale>");
    ConsoleLog_PrintLine(DAT_1458e0ae0, "  dynFric <ratio>");
    ConsoleLog_PrintLine(DAT_1458e0ae0, "  statFric <ratio>");
    ConsoleLog_PrintLine(DAT_1458e0ae0, "  partFric <ratio>");
    ConsoleLog_PrintLine(DAT_1458e0ae0, "  maxSpeed <m/s>");
    ConsoleLog_PrintLine(DAT_1458e0ae0, "  radius <m>");
    ConsoleLog_PrintLine(DAT_1458e0ae0, "  restitution <scale>");
    ConsoleLog_PrintLine(DAT_1458e0ae0, "  sleep <m/s>");
    ConsoleLog_PrintLine(DAT_1458e0ae0, "  restDist <m>");
    return false;
}
}   // namespace f4m_140530b70

// @f4 0x140532560
// Script::ExportWorkshopPowerGrid   tesscriptfunctions_console.cpp:24685
namespace f4m_140532570 {
// Always false (a trivial override).
bool Script_ExportWorkshopPowerGrid()
{
    return false;
}
}   // namespace f4m_140532570

// @f4 0x140532570
// Script::EnterWorkshopMode   tesscriptfunctions_console.cpp:24734
namespace f4m_140532580 {
struct WorkshopRef {
    void** vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t formID;
};

extern "C" const char DAT_142ca1ca0[];
extern "C" const char DAT_142ca1ce8[];
extern "C" const char DAT_142ca1d58[];
extern "C" const char DAT_142ca1d10[];
extern void* DAT_1458e0ae0;
WorkshopRef* Workshop_StartNearbyWorkshop(int8_t* state);
void ConsoleLog_PrintLine(void* console, const char* format, ...);

static inline const char* GetName(WorkshopRef* ref)
{
    return ((const char* (*)(WorkshopRef*))ref->vtable[0x1d0 / 8])(ref);
}

bool Script_EnterWorkshopMode(void* a1, void* a2, void* a3, void* a4)
{
    int8_t state = 1;
    WorkshopRef* ref = Workshop_StartNearbyWorkshop(&state);
    switch (state) {
    case 0:
        {
        uint32_t id = ref->formID;
        void* console = DAT_1458e0ae0;
        const char* name = GetName(ref);
        ConsoleLog_PrintLine(console, DAT_142ca1d58, name, id);
    }
        break;
    case 1:
        ConsoleLog_PrintLine(DAT_1458e0ae0, DAT_142ca1d10);
        break;
    case 2:
        ConsoleLog_PrintLine(DAT_1458e0ae0, DAT_142ca1ce8);
        break;
    case 3:
        {
        uint32_t id = ref->formID;
        void* console = DAT_1458e0ae0;
        const char* name = GetName(ref);
        ConsoleLog_PrintLine(console, DAT_142ca1ca0, name, id);
    }
        break;
    }
    return true;
}
}   // namespace f4m_140532580

// @f4 0x140532650
// Script::ToggleVBlankOptim   tesscriptfunctions_console.cpp:22152
namespace f4m_140532660 {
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

extern uint32_t DAT_14654202c;  // presentation flags; 8 enables the vertical-blank optimisation

// src: STRING "ToggleVBlankOptim" (short name "tvbo", help "Toggles VBlank optim"), opcode 0x2f4; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Flips the vertical-blank optimisation flag and reports the new state on the console.
bool Cmd_ToggleVBlankOptim_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    if (DAT_14654202c & 8) {
        DAT_14654202c &= ~8u;
        DAT_1458e0ae0->ConsoleLog_PrintLine("VBlank optimization is now disabled");
    } else {
        DAT_14654202c |= 8;
        DAT_1458e0ae0->ConsoleLog_PrintLine("VBlank optimization is now enabled");
    }
    return true;
}
}   // namespace f4m_140532660

// @f4 0x1405326b0
// Script::ProcessValidDismemberments   tesscriptfunctions_console.cpp:24852
namespace f4m_1405326c0 {
extern void BSDismember_CalculateValidDismembermentLocations(void *actor, bool enabled);
// src: reasoned — enables a state on an optional actor and acknowledges the
// request.
bool EnableOptionalActorState(void *context, void *argument, void *reference) {
  (void)context;
  (void)argument;
  if (reference) {
    void *actor =
        *(static_cast<const uint8_t *>(reference) + 0x1A) == 65 ? reference : 0;
    if (actor)
      BSDismember_CalculateValidDismembermentLocations(reference, true);
  }
  return true;
}
}   // namespace f4m_1405326c0

// @f4 0x1405327a0
// Script::SetAmbientParticlesEnabled   tesscriptfunctions_console.cpp:22191
namespace f4m_1405327b0 {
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

extern bool Sky_EffectsEnabled;  // whether ambient particles are drawn

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetAmbientParticlesEnabled" (short name "sape"), opcode 0x2f8; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Turns ambient particles on (nonzero) or off (zero) and reports the new state on the console.
bool Cmd_SetAmbientParticlesEnabled_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                            TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                            ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t enable = 0;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &enable)) {
        Sky_EffectsEnabled = enable != 0;
        DAT_1458e0ae0->ConsoleLog_PrintLine("Ambient Particles %s", enable ? "Enabled" : "Disabled");
    }
    return true;
}
}   // namespace f4m_1405327b0

// @f4 0x140532830
// Script::SetESRAMSetup   tesscriptfunctions_console.cpp:25061
namespace f4m_140532840 {
extern void* DAT_1458e0ae0;
extern const char DAT_142ca1e70[];
void ConsoleLog_PrintLine(void*, const char*);

bool Script_SetESRAMSetup()
{
    ConsoleLog_PrintLine(DAT_1458e0ae0, DAT_142ca1e70);
    return true;
}
}   // namespace f4m_140532840

// @f4 0x140532860
// Script::ToggleESRAM   tesscriptfunctions_console.cpp:25108
namespace f4m_140532870 {
extern void* DAT_1458e0ae0;
extern const char DAT_142ca1e70[];
void ConsoleLog_PrintLine(void*, const char*);

bool Script_ToggleESRAM()
{
    ConsoleLog_PrintLine(DAT_1458e0ae0, DAT_142ca1e70);
    return true;
}
}   // namespace f4m_140532870

// @f4 0x140532890
// Script::CallStackTraceDepth   tesscriptfunctions_console.cpp:22316
namespace f4m_1405328a0 {
// Script_CallStackTraceDepth: console command: parses one optional numeric parameter; with no value it
// prints the current stack trace depth, otherwise it sets the depth.

struct ConsoleLog;

extern ConsoleLog* DAT_1458e0ae0;
extern unsigned int BSCoreUtils_StackTrace_uiFramesS;

bool Script_ParseParameters(void* a_paramInfo, void* a_scriptData, void* a_offset, void* a_thisObj, void* a_containingObj,
                   void* a_script, void* a_locals, unsigned int* a_value);
void ConsoleLog_PrintLine(ConsoleLog* a_log, const char* a_format, ...);
void BSCoreUtils_StackTrace_SetCaptureDepth(unsigned int a_depth);

bool Script_CallStackTraceDepth(void* a_paramInfo, void* a_scriptData, void* a_thisObj, void* a_containingObj, void* a_script,
                   void* a_locals, double* a_result, void* a_offset)
{
    unsigned int depth = 0;
    if (!Script_ParseParameters(a_paramInfo, a_scriptData, a_offset, a_thisObj, a_containingObj, a_script, a_locals,
                       &depth)) {
        return false;
    }
    if (depth == 0) {
        ConsoleLog_PrintLine(DAT_1458e0ae0, "Stack trace depth: %u", BSCoreUtils_StackTrace_uiFramesS);
    } else {
        BSCoreUtils_StackTrace_SetCaptureDepth(depth);
    }
    return true;
}
}   // namespace f4m_1405328a0

// @f4 0x140532920
// Script::MatlockCapture   tesscriptfunctions_console.cpp:22351
namespace f4m_140532930 {
// Always true (a trivial override).
bool Script_MatlockCapture()
{
    return true;
}
}   // namespace f4m_140532930

// @f4 0x1405346b0
// `anonymous namespace'::ShowQuestsFunctor   tesscriptfunctions_console.cpp:2148
namespace f4m_1405346c0 {
extern const char DAT_142c9a4a0[];
extern const char DAT_142c9a4a4[];

class ConsoleLog { public: void PrintLine(const char* a_fmt, ...); };
extern ConsoleLog* DAT_1458e0ae0;

class TESForm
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
	virtual const char* GetFullName() const;  // 1D0
};

class TESQuest : public TESForm
{
public:
	uint32_t GetCurrentStage();
	uint8_t unk08[0xf4 - 0x08];
	uint16_t flags;  // F4
	uint8_t unkF6[0x2d0 - 0xf6];
	void* unk2D0;
	bool IsStarted() const { return (flags & 1) != 0; }
	bool IsStopping() const { return ((flags >> 7) & 1) != 0; }
	bool IsRunning() const { return IsStarted() && !IsStopping() && !unk2D0; }
};

namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

BSContainer::ForEachResult ShowQuestsFunctor_f(TESForm* apForm)
{
	TESQuest* quest = static_cast<TESQuest*>(apForm);
	if (quest)
	{
		uint32_t running = quest->IsRunning();
		ConsoleLog* log = DAT_1458e0ae0;
		log->PrintLine("%s (%s) -- Stage %u", quest->GetFullName(), running ? DAT_142c9a4a0 : DAT_142c9a4a4, quest->GetCurrentStage());
	}
	return BSContainer::kContinue;
}
}   // namespace f4m_1405346c0

// @f4 0x140534770
// `anonymous namespace'::SetEnv   tesscriptfunctions_console.cpp:3468
namespace f4m_140534780 {
struct BSShaderMaterial_140534780;
struct BSShaderProperty_140534780;
struct NiAVObject_140534780;
struct NiObjectNET_140534780;
struct BSFixedString_140534780;
struct ConsoleLog_140534780;

extern ConsoleLog_140534780* DAT_1458e0ae0;
extern BSShaderMaterial_140534780 BSEffectShaderProperty_ms_RTTI;
extern const char DAT_142c9c8d0[];

bool op_equals(const BSFixedString_140534780& name, const char* text);
const char* BSFixedString_QString(const BSFixedString_140534780& name);
void ConsoleLog_PrintLine(ConsoleLog_140534780* console, const char* format, const char* name);
void BSShaderProperty_SetMaterial(BSShaderProperty_140534780* property, BSShaderMaterial_140534780* material, bool update);
void BSShaderProperty_SetFlag(BSShaderProperty_140534780* property, uint32_t flag, bool enable);
void BSShaderProperty_ClearRenderPasses(BSShaderProperty_140534780* property);

struct BSFixedString_140534780 {
    const char* text;
};

struct RefCounted_140534780 {
    virtual void unk00_140534780();
    virtual void Release_140534780();

    long refCount;
};

struct BSShaderMaterial_140534780 {
    void* unk00;
    BSShaderMaterial_140534780* next;
    uint8_t unk10[0x58];
    RefCounted_140534780* map;
    uint8_t unk70[0x08];
    RefCounted_140534780* normals;
    uint8_t unk80[0x30];
    float scale;
};

struct BSShaderProperty_140534780 {
    virtual void unk00_140534780();
    virtual void unk08_140534780();
    virtual BSShaderMaterial_140534780* GetMaterial_140534780();

    uint8_t unk08data[0x50];
    BSShaderMaterial_140534780* material;
};

struct SubObjectList_140534780 {
    uint8_t unk00[0x128];
    BSShaderProperty_140534780** entries;
    uint8_t unk130[0x02];
    uint16_t count;
};

struct TESForm_140534780 {
    uint8_t unk00[0x10];
    BSFixedString_140534780 name;
    uint8_t unk18[0x120];
    BSShaderProperty_140534780* shader;
};

struct NiObjectNET_140534780 {
    virtual void unk00_140534780();
    virtual void unk08_140534780();
    virtual void unk10_140534780();
    virtual void unk18_140534780();
    virtual SubObjectList_140534780* GetSubObjectList_140534780();
    virtual void unk28_140534780();
    virtual void unk30_140534780();
    virtual void unk38_140534780();
    virtual void unk40_140534780();
    virtual void unk48_140534780();
    virtual TESForm_140534780* GetForm_140534780();

    uint64_t unk08data;
    BSFixedString_140534780 name;
};

struct NiAVObject_140534780 : NiObjectNET_140534780 {
};

// src: PC_PDB_2019 0x140534780
void SetEnv_f(NiAVObject_140534780* apObj, const char* apSubObjectName,
                   RefCounted_140534780* apMap, RefCounted_140534780* apNormals, float afScale)
{
    if (!apObj->GetForm_140534780())
        goto fallback_140534780;

    if (apSubObjectName && !op_equals(apObj->name, apSubObjectName))
        goto fallback_140534780;

    TESForm_140534780* form;
    form = apObj->GetForm_140534780();

    BSShaderProperty_140534780* shader;
    shader = form->shader;

    if (shader)
    {
        bool found;
        BSShaderMaterial_140534780* node;
        found = false;
        node = shader->GetMaterial_140534780();
        while (node)
        {
            if (node == &BSEffectShaderProperty_ms_RTTI)
            {
                found = true;
                break;
            }
            node = node->next;
        }

        BSShaderProperty_140534780* property;
        property = found ? shader : 0;

        if (!property)
            return;

        const char* formName;
        formName = BSFixedString_QString(form->name);
        ConsoleLog_PrintLine(DAT_1458e0ae0, DAT_142c9c8d0, formName);
        BSShaderProperty_SetMaterial(property, property->material, true);
        BSShaderProperty_SetFlag(property, 7, true);

        BSShaderMaterial_140534780* material;
        material = property->material;
        RefCounted_140534780* previousMap;
        previousMap = material->map;
        if (previousMap != apMap)
        {
            if (apMap)
                _InterlockedIncrement(&apMap->refCount);
            material->map = apMap;
            if (previousMap)
            {
                long remaining;
                remaining = _InterlockedDecrement(&previousMap->refCount);
                if (remaining == 0)
                    previousMap->Release_140534780();
            }
        }

        material = property->material;
        RefCounted_140534780* previousNormals;
        previousNormals = material->normals;
        if (previousNormals != apNormals)
        {
            if (apNormals)
                _InterlockedIncrement(&apNormals->refCount);
            material->normals = apNormals;
            if (previousNormals)
            {
                long remaining;
                remaining = _InterlockedDecrement(&previousNormals->refCount);
                if (remaining == 0)
                    previousNormals->Release_140534780();
            }
        }

        property->material->scale = afScale;
        return BSShaderProperty_ClearRenderPasses(property);
    }

    return;

fallback_140534780:
    SubObjectList_140534780* list;
    list = apObj->GetSubObjectList_140534780();
    if (!list)
        return;

    list = apObj->GetSubObjectList_140534780();
    for (uint32_t index = 0; index < list->count; ++index)
        SetEnv_f((NiAVObject_140534780 *)(list->entries[index]), apSubObjectName, apMap, apNormals, afScale);
}
}   // namespace f4m_140534780

// @f4 0x140534970
// <lambda_8a26fdde09783f6d253417a6de621bf5>::operator()   tesscriptfunctions_console.cpp:3931
namespace f4m_140534980 {
extern uint64_t objname_f;
extern char DAT_142c49db8[];

struct Pad8 {
    uint64_t pad;
};

struct ArrayFull : public Pad8, public BSTArrayHeapAllocator, public BSTArrayBase {
};

struct Owner {
    ArrayFull* array;
};

struct Item {
    uint8_t pad0[0x10];
    uint64_t key;
};

struct RawFunctor {
    void* vtable;
    void* allocator;
};

uint64_t* lambda_8a26fdde_op_call(Owner* owner, Item* item)
{
    uint64_t* result = 0;
    if (item->key == objname_f) {
        ArrayFull* arr = owner->array;
        uint32_t cap = arr->capacity;
        RawFunctor functor;
        functor.vtable = (void*)DAT_142c49db8;
        functor.allocator = (void*)arr;
        uint32_t index = arr->AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, cap, 8);
        if (index != 0xFFFFFFFF) {
            uint64_t* slot = (uint64_t*)((uint8_t*)arr->data + (uint64_t)index * 8);
            if (slot) {
                *slot = (uint64_t)item;
            }
        }
    }
    return result;
}
}   // namespace f4m_140534980

// @f4 0x140534a00
// <lambda_3b1c58839b60c9663fcdb7a6b4fc4ab9>::operator()   tesscriptfunctions_console.cpp:3959
namespace f4m_140534a10 {
extern "C" {
extern const float DAT_142c48d60;
extern unsigned char DAT_1436d89f0[];
extern unsigned char DAT_1436f1260[];
extern unsigned char NiMatrix3_IDENTITY[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern unsigned char objname_f[];
extern unsigned char NiPoint3_ZERO[];

__int64 RTDynamicCast(__int64, int, __int64, __int64, int);
void MemoryManager_UpdateInitState(unsigned char*, unsigned*);
void* MemoryManager_Allocate(unsigned char*, unsigned __int64, unsigned int, bool);
void* NiNode_ctor(void*, unsigned int);
void NiObjectNET_SetName(void*, void*);
void BSGeometryConstructor_ctor(void*, void*);
void BSGeometryConstructor_AddWireSphere(void*, float, const void*, const void*, const void*, unsigned int);
void BSGeometryConstructor_Flush(void*);
void BSGeometryConstructor_dtor(void*);
void NiAVObject_Update(void*, void*);
void* BSFadeNode_FindParentFadeNode(void*);
bool BSFadeNode_UpdateGeomArray(void*, unsigned int);
}

struct VisitorState
{
	void** vtbl;
	__int64 unk08;
	__int64 unk10;
	__int64 unk18;
	__int64 unk20;
	void* object;
};

struct PointLightData
{
	__int64 unk00;
	__int64 unk08;
	__int64 unk10;
	__int64 unk18;
	__int64 unk20;
	void* component;
	__int64 unk30;
	__int64 unk38;
	__int64 unk40;
	__int64 unk48;
	__int64 unk50;
	__int64 unk58;
	float translateX;
	float translateY;
	float translateZ;
	unsigned int unk6c;
	unsigned int unk70;
	unsigned int unk74;
	unsigned int unk78;
	unsigned int unk7c;
	unsigned int unk80;
	unsigned int unk84;
	unsigned int unk88;
	unsigned int unk8c;
	unsigned int unk90;
	unsigned int unk94;
	unsigned int unk98;
	unsigned int unk9c;
	unsigned int unka0;
	unsigned int unka4;
	unsigned int unka8;
	float brightness;
	unsigned int unkb0;
	unsigned int unkb4;
	unsigned int unkb8;
	unsigned int unkbc;
	unsigned int unkc0;
	unsigned int unkc4;
	unsigned int unkc8;
	unsigned int unkcc;
	unsigned int unkd0;
	unsigned int unkd4;
	unsigned int unkd8;
	unsigned int unkdc;
	unsigned int unke0;
	unsigned int unke4;
	unsigned int unke8;
	unsigned int unkec;
	unsigned int unkf0;
	unsigned int unkf4;
	unsigned int unkf8;
	unsigned int unkfc;
	unsigned int unk100;
	unsigned int unk104;
	unsigned int unk108;
	unsigned int unk10c;
	unsigned int unk110;
	unsigned int unk114;
	unsigned int unk118;
	unsigned int unk11c;
	unsigned int unk120;
	unsigned int unk124;
	unsigned int unk128;
	float colorRed;
	float colorGreen;
	float colorBlue;
	float intensity;
};

struct NiColorA
{
	float r;
	float g;
	float b;
	float a;
};

struct NiUpdateData
{
	float fTime;
	unsigned int pad04;
	void* pCamera;
	__int64 unk10;
	unsigned int unk18;
};

struct GeometryConstructor
{
	__int64 unk00;
	__int64 unk08;
	__int64 unk10;
	__int64 unk18;
	__int64 unk20;
	__int64 unk28;
	__int64 unk30;
	__int64 unk38;
	__int64 unk40;
	__int64 unk48;
	__int64 unk50;
	__int64 unk58;
};

struct NodeData
{
	__int64 unk00;
	__int64 unk08;
	__int64 unk10;
	__int64 unk18;
	__int64 unk20;
	__int64 unk28;
	__int64 unk30;
	__int64 unk38;
	__int64 unk40;
	__int64 unk48;
	__int64 unk50;
	__int64 unk58;
	float translateX;
	float translateY;
	float translateZ;
};

__int64 lambda_3b1c5883_op_call(void* apObj, VisitorState* state)
{
	if (((__int64 (__fastcall *)(VisitorState*))state->vtbl[0x14])(state) != 0)
	{
		__int64 zero = 0;
		PointLightData* light = (PointLightData*)RTDynamicCast((__int64)state, 0, (__int64)DAT_1436d89f0, (__int64)DAT_1436f1260, (int)zero);
		if (light != nullptr)
		{
			NiColorA color;
			NiUpdateData upd;
			GeometryConstructor constructor;

			color.r = light->colorRed;
			color.g = light->colorGreen;
			color.b = light->colorBlue;
			color.a = DAT_142c48d60;
			float radius = light->intensity * light->brightness;

			if (DAT_1438cce00 != 2)
				MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

			void* raw = MemoryManager_Allocate(DAT_1438cc980, 0x140u, 0x10u, true);
			NodeData* node;
			if (raw != nullptr)
				node = (NodeData*)NiNode_ctor(raw, 0);
			else
				node = (NodeData*)zero;

			NiObjectNET_SetName(node, objname_f);
			node->translateX = light->translateX;
			node->translateY = light->translateY;
			node->translateZ = light->translateZ;

			void* component = light->component;
			void** componentVtbl = *(void***)component;
			((void (__fastcall *)(void*, NodeData*, bool))componentVtbl[0x3a])(component, node, true);

			BSGeometryConstructor_ctor(&constructor, node);
			BSGeometryConstructor_AddWireSphere(&constructor, radius, NiPoint3_ZERO, &color, NiMatrix3_IDENTITY, (unsigned int)zero);
			BSGeometryConstructor_Flush(&constructor);
			upd.pCamera = (void*)zero;
			upd.unk10 = zero;
			upd.unk18 = (unsigned int)zero;
			upd.fTime = 0.0f;
			NiAVObject_Update(node, &upd);
			BSGeometryConstructor_dtor(&constructor);
		}
	}

	void* object = state->object;
	if (object != nullptr)
	{
		for (;;)
		{
			void* fadeNode;
			do
			{
				fadeNode = BSFadeNode_FindParentFadeNode(object);
			} while (fadeNode == nullptr);
			BSFadeNode_UpdateGeomArray(fadeNode, 0xFFFFFFFFu);
		}
	}
	return 0;
}
}   // namespace f4m_140534a10

// @f4 0x140534ed0
// SetDebugData   tesscriptfunctions_console.cpp:7233
namespace f4m_140534ee0 {
extern uint8_t ImageSpaceManager_bEOFEnabled;
extern uint8_t bdebugSetS;
extern void* BSShaderManager_St;
extern void* tes_f;
extern void* BGSTerrainManager_spLODLandRoot;
extern int DAT_146721c1c;

void* TES_GetWorldSpace(void* object);
void* TESWorldSpace_GetTerrainManager(void* object, int index);

struct Object_140534ee0 {
    uint8_t unk00[0x226];
    uint8_t flag;
};

struct Vtbl_140534ee0 {
    uint8_t unk00[0x168];
    void (*unk168)(void* self, uint8_t flag);
};

void SetDebugData_f(int value)
{
    uint8_t enabled = value != 0;
    bdebugSetS = enabled;

    if (ImageSpaceManager_bEOFEnabled != 0)
        ImageSpaceManager_bEOFEnabled = !enabled;

    if (BSShaderManager_St != 0)
        ((Object_140534ee0*)BSShaderManager_St)->flag = enabled;

    if (TES_GetWorldSpace(tes_f) != 0)
    {
        void* found = TESWorldSpace_GetTerrainManager(TES_GetWorldSpace(tes_f), 0);
        if (found != 0 && BGSTerrainManager_spLODLandRoot != 0)
        {
            Vtbl_140534ee0* vtbl = *(Vtbl_140534ee0**)BGSTerrainManager_spLODLandRoot;
            vtbl->unk168(BGSTerrainManager_spLODLandRoot, bdebugSetS);
        }
    }

    DAT_146721c1c = value;
}
}   // namespace f4m_140534ee0

// @f4 0x140534ff0
// ConsoleShaderError   tesscriptfunctions_console.cpp:8603
namespace f4m_140535000 {
// Same code as 0x1400e33f0 (matched). Original name unknown.

extern void* DAT_1458e0ae0;
void ConsoleLog_PrintLine(void*, void*);

void ConsoleShaderError_f(void* apArg1)
{
    ConsoleLog_PrintLine(DAT_1458e0ae0, apArg1);
}
}   // namespace f4m_140535000

// @f4 0x140535040
// <lambda_093af637cfdd26c79d71b8c128ffd86f>::operator()   tesscriptfunctions_console.cpp:9265
namespace f4m_140535050 {
struct SceneObject;
struct SceneDispatch {
    void (*otherMethods[45])();
    void (*setVisible)(SceneObject*, bool);
};

struct SceneObject {
    SceneDispatch* dispatch;
    uint64_t state;
    const char* name;
};

struct MarkerSettings {
    uint32_t mode;
};

extern const char* BSFixedString_QString(const char* const*);
extern const void* BSstristr_2(const char*, const char*);
extern void BSShaderUtil_TintGeometry(SceneObject*, void*, bool);
extern void BSShaderUtil_UndoTintGeometry(SceneObject*);

struct MarkerVisitor {
    const MarkerSettings* settings;
    void* hiddenMaterial;
    void* alternateMaterial;

    void lambda_093af637_op_call(SceneObject* object);
};

void MarkerVisitor::lambda_093af637_op_call(SceneObject* object)
{
    const char* name = BSFixedString_QString(&object->name);
    if (name && BSstristr_2(name, "EditorMarker")) {
        return;
    }

    object->dispatch->setVisible(object, false);
    switch (settings->mode) {
    case 2:
        return BSShaderUtil_TintGeometry(object, alternateMaterial, true);
    case 1:
        BSShaderUtil_TintGeometry(object, hiddenMaterial, false);
        return object->dispatch->setVisible(object, true);
    case 0:
        BSShaderUtil_UndoTintGeometry(object);
        break;
    }
}
}   // namespace f4m_140535050

// @f4 0x140535320
// <lambda_bd2d5454f7e0efec0f6fa6c35a509fde>::operator()   tesscriptfunctions_console.cpp:9408
namespace f4m_140535330 {
void BSVisit_TraverseScenegraphAVObjects(void*, void*);

int lambda_bd2d5454_op_call(void* apArg1, void* apArg2)
{
    BSVisit_TraverseScenegraphAVObjects(apArg2, *(void**)apArg1);
    return 1;
}
}   // namespace f4m_140535330

// @f4 0x140535360
// <lambda_f6eafd2545cfa95864b9ca2b8b5e24e1>::operator()   tesscriptfunctions_console.cpp:9388
namespace f4m_140535370 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

void lambda_093af637_op_call(unsigned __int64);

unsigned int lambda_f6eafd25_op_call(Object* apThis)
{
	lambda_093af637_op_call(apThis->u0);
	return 0;
}
}   // namespace f4m_140535370

// @f4 0x140535650
// `anonymous namespace'::StartQuestsFunctor   tesscriptfunctions_console.cpp:12014
namespace f4m_140535660 {
uint64_t BGSStoryTeller_BeginStartUpQuest(uint64_t, uint64_t);

extern uint64_t DAT_1458d0778;

uint32_t StartQuestsFunctor_f(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0xf4);
    if ((value1 & 1) != 0) {
        return 1;
    }
    const uint64_t value2 = DAT_1458d0778;
    BGSStoryTeller_BeginStartUpQuest(value2, arg1);
    return 1;
}
}   // namespace f4m_140535660

// @f4 0x1405357e0
// `anonymous namespace'::TopicClearSayOncesFunctor   tesscriptfunctions_console.cpp:12287
namespace f4m_1405357f0 {
void TESTopicInfo_ResetSaidOnceFlags(void*);

int TopicClearSayOncesFunctor_f(void* apArg1)
{
    if (apArg1 != 0)
    {
        TESTopicInfo_ResetSaidOnceFlags(apArg1);
    }
    return 1;
}
}   // namespace f4m_1405357f0

// @f4 0x140535800
// `anonymous namespace'::ClearSayOnceFlagFunctor   tesscriptfunctions_console.cpp:12294
namespace f4m_140535810 {
// src: reasoned name. A node with a BSTArray of child nodes at +0x50.
class TreeNode {
public:
    static uint32_t TopicClearSayOncesFunctor_f(TreeNode* node);  // visits one child (null-safe), returns 1 to go on
    static uint32_t ClearSayOnceFlagFunctor_f(TreeNode* node);

    char unk00[0x50];
    TreeNode** children;     // 50
    uint32_t childCapacity;  // 58
    uint32_t pad5c;          // 5c
    uint32_t childCount;     // 60
};

// Visits the node's children until one asks to stop; a null node is skipped.
uint32_t TreeNode::ClearSayOnceFlagFunctor_f(TreeNode* node)
{
    if (node) {
        uint32_t i = 0;
        uint32_t result;
        do {
            if (i >= node->childCount) {
                break;
            }
            result = TopicClearSayOncesFunctor_f(node->children[i]);
            ++i;
        } while (result == 1);
    }
    return 1;
}
}   // namespace f4m_140535810

// @f4 0x140535850
// `Script::ResetDialogueFlags'::`2'::MobDialogueFlagResetter::Operate   tesscriptfunctions_console.cpp:12320
namespace f4m_140535860 {
struct ReadWriteLock;
struct Notifier;
struct FlagSet;

// Shared record guarded by its lock.
struct GuardedRecord
{
    void* vtable;
    uint8_t flags[0x18];  // 0x08
    uint64_t lock;        // 0x20
};

// Reference whose record and notifier this function touches.
struct RecordOwner
{
    uint8_t headerData[0x100];
    GuardedRecord* record;  // 0x100
    uint8_t ownerData[0x1f8];
    Notifier* notifier;     // 0x300
};

void AIProcess_SetGreetingFlag(Notifier* notifier, bool value);
void BSReadWriteLock_LockForWrite(ReadWriteLock* lock);
void BSReadWriteLock_UnlockWrite(ReadWriteLock* lock);
void BaseExtraList_RemoveExtra(FlagSet* flags, uint8_t flag) throw();

// Holds the write lock for the scope.
struct AutoWriteLock
{
    ReadWriteLock* lock;

    explicit AutoWriteLock(ReadWriteLock* l) : lock(l) { BSReadWriteLock_LockForWrite(lock); }
    ~AutoWriteLock()
    {
        if (lock)
            BSReadWriteLock_UnlockWrite(lock);
    }
};

// Resets the owner's notifier and sets flag 0x6f on its record under the record's write lock.
void f_2_MobDialogueFlagResetter_Operate(void* context, RecordOwner* owner)
{
    if (owner->notifier)
        AIProcess_SetGreetingFlag(owner->notifier, false);

    GuardedRecord* record = owner->record;
    AutoWriteLock guard(reinterpret_cast<ReadWriteLock*>(&record->lock));
    BaseExtraList_RemoveExtra(reinterpret_cast<FlagSet*>(record->flags), 0x6f);
}
}   // namespace f4m_140535860

// @f4 0x1405358b0
// `Script::ModifyFaceGen'::`29'::ReplaceHeadTask::ReplaceHeadTask   tesscriptfunctions_console.cpp:12596
namespace f4m_1405358c0 {
uint64_t BSFaceGenPendingHeadData_ctor(uint64_t, uint64_t, uint64_t, uint64_t, uint8_t, uint8_t, uint32_t, uint64_t);

extern unsigned char DAT_142c9ee58[];

uint64_t f_29_ReplaceHeadTask_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    uint32_t outputValue1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg3);
    outputValue1 = value1;
    BSFaceGenPendingHeadData_ctor(arg1, arg2, reinterpret_cast<uintptr_t>(&outputValue1), arg4, 1, static_cast<uint8_t>(0), 0, static_cast<uint64_t>(0));
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c9ee58);
    return arg1;
}
}   // namespace f4m_1405358c0

// @f4 0x140535900
// `Script::ModifyFaceGen'::`29'::ReplaceHeadTask::PostProcess   tesscriptfunctions_console.cpp:12599
namespace f4m_140535910 {
struct Actor;
struct ActorProcess;
struct ActorUpdate;
struct SceneObject;
struct SceneOwner;

struct ReferenceCount
{
    virtual void Retain();
    virtual void DeleteThis();

    long countAndFlags;

    void Release()
    {
        if ((_InterlockedDecrement(&countAndFlags) & 0x3ff) == 0)
        {
            DeleteThis();
        }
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
    ReferenceCount lifetime;

    Actor* AsActor()
    {
        return formType == 0x41 ? reinterpret_cast<Actor*>(this) : 0;
    }
};

struct ActorOperations
{
    void* referenceOperations[130];
    SceneObject* (*GetAttachment)(Actor* actor);
    void* actorOperations[9];
    SceneObject* (*GetSceneRoot)(Actor* actor);
};

struct Actor
{
    ActorOperations* operations;
    uint64_t actorState[95];
    ActorProcess* process;
};

struct SceneObjectOperations
{
    void* objectOperations[4];
    void* (*GetSceneNode)(SceneObject* object);
};

struct SceneOwnerOperations
{
    void* ownerOperations[61];
    void (*RemoveAttachment)(SceneOwner* owner, SceneObject* object);
};

struct SceneOwner
{
    SceneOwnerOperations* operations;
};

struct SceneObject
{
    SceneObjectOperations* operations;
    uint64_t objectState[4];
    SceneOwner* owner;
};

struct SceneUpdate
{
    float time;
    void* camera;
    void* context;
    uint32_t flags;
};

struct ReferenceHandle
{
    uint32_t value;
};

struct ActorUpdate
{
    uint64_t updateState[13];
    ReferenceHandle actorHandle;
};

bool BSPointerHandleManagerInterface_GetSmartPointer(const ReferenceHandle* handle, ObjectReference** result);
void RecurseAndRemoveObjectsFromPalette(SceneObject* attachment, SceneObject* replacement);
void AIProcess_SetFaceSkinnedNode(ActorProcess* process, SceneObject* replacement);
void BSFaceGenPendingHeadData_Attach(ActorUpdate* update, ObjectReference* reference);
void NiAVObject_Update(SceneObject* root, SceneUpdate* update);

void f_29_ReplaceHeadTask_PostProcess(ActorUpdate* update)
{
    ReferenceHandle handle = update->actorHandle;
    ObjectReference* resolved = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&handle, &resolved);
    ObjectReference* reference = resolved;
    if (reference)
    {
        Actor* typed = resolved->AsActor();
        if (typed)
        {
            Actor* actor = reference->AsActor();
            ActorProcess* process = actor->process;
            SceneObject* root = actor->operations->GetSceneRoot(actor);
            if (root && root->operations->GetSceneNode(root))
            {
                SceneObject* attachment = actor->operations->GetAttachment(actor);
                if (attachment && attachment->owner)
                {
                    RecurseAndRemoveObjectsFromPalette(attachment, 0);
                    AIProcess_SetFaceSkinnedNode(process, 0);
                    attachment->owner->operations->RemoveAttachment(attachment->owner, attachment);
                }
            }

            BSFaceGenPendingHeadData_Attach(update, reference);
            if (root)
            {
                SceneUpdate scene;
                scene.time = 0.0f;
                scene.camera = 0;
                scene.context = 0;
                scene.flags = 0;
                NiAVObject_Update(root, &scene);
            }
        }
        reference->lifetime.Release();
    }
}
}   // namespace f4m_140535910

// @f4 0x140535a50
// `anonymous namespace'::BinaryStreamWithRescan   tesscriptfunctions_console.cpp:12986
namespace f4m_140535a60 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct ResourceStream
{
    typedef void (*DeleteFn)(ResourceStream*, uint32_t);

    DeleteFn* dispatch;
    size_t position;
    void* resource;
    void* readBuffer;
    size_t length;
    uint32_t openResult;
};

ResourceStream* BSResourceNiBinaryStream_ctor(ResourceStream* stream, const char* path, bool writable,
                              const char* root, bool useBufferedReads);
uint32_t BSResource_RescanFor(const char* path, void* location, bool writable);

inline ResourceStream* AllocateResourceStream()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return static_cast<ResourceStream*>(
        MemoryManager_Allocate(&DAT_1438cc980, sizeof(ResourceStream), 0, false));
}

ResourceStream* BinaryStreamWithRescan_f(const char* path)
{
    ResourceStream* memory = AllocateResourceStream();
    ResourceStream* stream = memory ? BSResourceNiBinaryStream_ctor(memory, path, false, 0, false) : 0;
    if (stream->openResult == 1 && BSResource_RescanFor(path, 0, false) == 0)
    {
        stream->dispatch[0](stream, 1);
        ResourceStream* replacement = AllocateResourceStream();
        if (replacement)
            return BSResourceNiBinaryStream_ctor(replacement, path, false, 0, false);
        return 0;
    }
    return stream;
}
}   // namespace f4m_140535a60

// @f4 0x140535b50
// RunBatch   tesscriptfunctions_console.cpp:13002
namespace f4m_140535b60 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern char DAT_142c9c148[];
extern class UIMessageQueue* DAT_1458d0ac8;

class BSFixedString;
enum UI_MESSAGE_TYPE { UI_MESSAGE_TYPE_ZERO = 0 };

void* BinaryStreamWithRescan_f(char const* fileName) throw();
void Console_CreateConsoleMenu() throw();
void MemoryManager_UpdateInitState(char* manager, unsigned int* state) throw();
void* MemoryManager_Allocate(void* manager, unsigned long long size, unsigned int alignment, bool aligned) throw();
BSFixedString const& InterfaceStrings_QConsole() throw();

class UIMessage
{
protected:
    UIMessage() throw();
public:
    virtual ~UIMessage();

    char pad08[0x10];       // 0x08
};

// src: RTTI
class ConsoleData : public UIMessage
{
public:
    ConsoleData() throw() : type(5), field20(0), field28(0), pData(0) {}
    virtual ~ConsoleData();

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(DAT_1438cc980, size, 0, false);
    }

    unsigned int type;      // 0x18
    unsigned int pad1c;
    void* field20;          // 0x20
    unsigned int field28;   // 0x28
    unsigned int pad2c;
    void* pData;            // 0x30
};

class UIMessageQueue
{
public:
    template <class T>
    void AddMessage(BSFixedString const& name, UI_MESSAGE_TYPE type, std::unique_ptr<T>& message) throw();
};

// src: PC_PDB_2019 0x140535b60
void RunBatch(char const* apFileName)
{
    void* pdata = BinaryStreamWithRescan_f(apFileName);
    Console_CreateConsoleMenu();
    ConsoleData* p = new ConsoleData;
    p->pData = pdata;
    p->type = 2;
    std::unique_ptr<ConsoleData> message(p);
    UIMessageQueue* queue = DAT_1458d0ac8;
    queue->AddMessage<ConsoleData>(InterfaceStrings_QConsole(), UI_MESSAGE_TYPE_ZERO, message);
}
}   // namespace f4m_140535b60

// @f4 0x140535c30
// <lambda_cb2327f1d5c553f5d164249a8b15962a>::operator()   tesscriptfunctions_console.cpp:18191
namespace f4m_140535c40 {
struct Target;
void AddUnique_f(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_cb2327f1_op_call(Target** slot)
{
    AddUnique_f(*slot);
    return 1;
}
}   // namespace f4m_140535c40

// @f4 0x140535c60
// <lambda_c929359e7bfd494a4686685b73585f6f>::operator()   tesscriptfunctions_console.cpp:18200
namespace f4m_140535c70 {
struct Target;
void AddUnique_f(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_c929359e_op_call(Target** slot)
{
    AddUnique_f(*slot);
    return 1;
}
}   // namespace f4m_140535c70

// @f4 0x140536440
// `anonymous namespace'::ConvertFloat   tesscriptfunctions_console.cpp:19479
namespace f4m_140536450 {
// Reasoned: parses a float.
float ConvertFloat_f(const char* text)
{
    return (float)atof(text);
}
}   // namespace f4m_140536450

// @f4 0x140536730
// printNVHBAOSettingsToLog   tesscriptfunctions_console.cpp:23618
namespace f4m_140536740 {
class ConsoleManager {
public:
    void ConsoleLog_PrintLine(const char* format, ...);
};

struct AmbientOcclusionSettings {
    float radius;
    float bias;
    float detailAO;
    float coarseAO;
    float powerExponent;
    int backgroundAOEnabled;
    float backgroundViewDepth;
};

struct AmbientOcclusionDepthSettings {
    int depthClamp;
    int depthThresholdEnabled;
    float depthMax;
    float depthSharpness;
};

struct AmbientOcclusionBlurSettings {
    int blurEnabled;
    int blurRadius;
    float blurSharpness;
    int blurProfileEnabled;
    float blurProfileScale;
    float foregroundBlurViewDepth;
    float backgroundBlurViewDepth;
};

extern AmbientOcclusionSettings NVHBAO_Params;
extern AmbientOcclusionDepthSettings DAT_14384f680;
extern AmbientOcclusionBlurSettings DAT_14384f690;
extern ConsoleManager* DAT_1458e0ae0;

void printNVHBAOSettingsToLog()
{
    DAT_1458e0ae0->ConsoleLog_PrintLine(" radius = %f ", NVHBAO_Params.radius);
    DAT_1458e0ae0->ConsoleLog_PrintLine(" bias = %f ", NVHBAO_Params.bias);
    DAT_1458e0ae0->ConsoleLog_PrintLine(" powerexponent = %f ", NVHBAO_Params.powerExponent);
    DAT_1458e0ae0->ConsoleLog_PrintLine(" DetailAO = %f ", NVHBAO_Params.detailAO);
    DAT_1458e0ae0->ConsoleLog_PrintLine(" CoarseAO = %f ", NVHBAO_Params.coarseAO);
    DAT_1458e0ae0->ConsoleLog_PrintLine(" ---------------- ");
    DAT_1458e0ae0->ConsoleLog_PrintLine(" blurenable = %d ", DAT_14384f690.blurEnabled != 0);
    DAT_1458e0ae0->ConsoleLog_PrintLine(" blurradius = %d ", DAT_14384f690.blurRadius);
    DAT_1458e0ae0->ConsoleLog_PrintLine(" blursharpness = %f ", DAT_14384f690.blurSharpness);
    DAT_1458e0ae0->ConsoleLog_PrintLine(" blurp = %d ", DAT_14384f690.blurProfileEnabled != 0);
    DAT_1458e0ae0->ConsoleLog_PrintLine(" blurpscale = %f ", DAT_14384f690.blurProfileScale);
    DAT_1458e0ae0->ConsoleLog_PrintLine(" blurpfvd = %f ", DAT_14384f690.foregroundBlurViewDepth);
    DAT_1458e0ae0->ConsoleLog_PrintLine(" blurpbvd = %f ", DAT_14384f690.backgroundBlurViewDepth);
    DAT_1458e0ae0->ConsoleLog_PrintLine(" ---------------- ");
    DAT_1458e0ae0->ConsoleLog_PrintLine(" depthclamp = %d ", DAT_14384f680.depthClamp);
    DAT_1458e0ae0->ConsoleLog_PrintLine(" depththresh = %d ", DAT_14384f680.depthThresholdEnabled != 0);
    DAT_1458e0ae0->ConsoleLog_PrintLine(" depthmax = %f ", DAT_14384f680.depthMax);
    DAT_1458e0ae0->ConsoleLog_PrintLine(" depthsharp = %f ", DAT_14384f680.depthSharpness);
    DAT_1458e0ae0->ConsoleLog_PrintLine(" ---------------- ");
    DAT_1458e0ae0->ConsoleLog_PrintLine(" backao = %d ", NVHBAO_Params.backgroundAOEnabled != 0);
    DAT_1458e0ae0->ConsoleLog_PrintLine(" backviewdepth = %f ", NVHBAO_Params.backgroundViewDepth);
}
}   // namespace f4m_140536740

// @f4 0x140537bf0
// <lambda_9b8cb1020404626504c426a7ce87a914>::operator()   aiprocess.h:1724
namespace f4m_140537c00 {
struct Arg1;

struct Arg1
{
	char pad00[0x8];
	unsigned __int64 u8;
};

void ActorKnowledge_ClearDetectionState(unsigned __int64);

unsigned int lambda_9b8cb102_op_call(void*, Arg1* apArg1)
{
	ActorKnowledge_ClearDetectionState(apArg1->u8);
	return 1;
}
}   // namespace f4m_140537c00

// @f4 0x140538200
// <lambda_f87049fc820e16ce48cfce940c7cb8dc>::operator()   tesscriptfunctions_console.cpp:782
namespace f4m_140538210 {
extern "C" void lambda_28a33824_op_call(void* self);
extern "C" void* BSFixedString_QString(void* self);
extern "C" void ConsoleLog_PrintLine(void* a, const char* fmt, void* b);
extern "C" void* DAT_1458e0ae0;
extern "C" const char DAT_142c67454[];

struct Cls_140537d90 {
    uint8_t* unk00;
    uint8_t* unk08;
    uint8_t* unk10;
};

extern "C" void lambda_f87049fc_op_call(Cls_140537d90* self)
{
    uint8_t* p = self->unk00;
    if (*p != 0) {
        return;
    }
    *p = 1;
    uint8_t* q = self->unk08;
    uint8_t* r = *reinterpret_cast<uint8_t**>(q);
    if (*r == 0) {
        *r = 1;
        lambda_28a33824_op_call(*reinterpret_cast<uint8_t**>(q + 8));
    }
    void* s = *reinterpret_cast<void**>(self->unk10);
    void* t = BSFixedString_QString(static_cast<uint8_t*>(s) + 0x10);
    ConsoleLog_PrintLine(DAT_1458e0ae0, DAT_142c67454, t);
}
}   // namespace f4m_140538210

// @f4 0x140538540
// <lambda_b549ae881873f34c238f6e1ed11d1d71>::operator()   tesscriptfunctions_console.cpp:877
namespace f4m_140538550 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct Object10;
struct Object11;
struct Object12;

struct Object
{
    Object2* m0;
    void* m8;
    Object3* m10;
    Object9* m18;
    Object12* m20;
    void* m28;
    Object11* m30;
    void* m38;
};

struct Object2
{
    unsigned char m0;
};

struct Object3
{
    Object4* m0;
    Object5* m8;
    Object7* m10;
};

struct Object4
{
    unsigned char m0;
};

struct Object5
{
    Object6* m0;
    void* m8;
};

struct Object6
{
    unsigned char m0;
};

struct Object7
{
    Object8* m0;
};

struct Object8
{
    uint8_t pad0[0x10];
    unsigned char m10;
};

struct Object9
{
    Object10* m0;
};

struct Object10
{
    unsigned char m0;
};

struct Object11
{
    void* m0;
};

struct Object12
{
    unsigned char m0;
};

extern void* DAT_1458e0ae0;
extern const char DAT_142c67454[];
extern const char DAT_142ca21d0[];
uint8_t PrintPapyrusVariableToConsole_f(void*, void*, unsigned int, void*, void*);
void* lambda_28a33824_op_call(void*);
void ConsoleLog_PrintLine(void*, const char*, ...);
void* BSFixedString_QString(void*);
unsigned char WildCard_Match(void*, void*, int32_t);
int BSScript_ObjectTypeInfo_GetVariableIndex(void*, void*);

int lambda_b549ae88_op_call(Object* apArg1, void* __restrict apArg2)
{
    if (apArg1->m0->m0 != 0)
    {
        void* result = BSFixedString_QString(apArg1->m8);
        void* result2;
        result2 = BSFixedString_QString(apArg2);
        unsigned char result3 = WildCard_Match(result2, result, 0);
        if (0 == result3)
        {
            return 1;
        }
    }
    void* value11 = apArg1->m10;
    if (apArg1->m10->m0->m0 == 0)
    {
        Object3* value4 = apArg1->m10;
        apArg1->m10->m0->m0 = 1;
        if (value4->m8->m0->m0 == 0)
        {
            Object5* value7;
            value7 = value4->m8;
            value4->m8->m0->m0 = 1;
            lambda_28a33824_op_call(value7->m8);
        }
        ConsoleLog_PrintLine(DAT_1458e0ae0, DAT_142c67454, (BSFixedString_QString(&value4->m10->m0->m10)));
        value11 = value4;
    }
    if (apArg1->m18->m0->m0 == 0)
    {
        apArg1->m18->m0->m0 = 1;
        ConsoleLog_PrintLine(DAT_1458e0ae0, DAT_142ca21d0);
    }
    auto t2 = apArg1->m30->m0;
    unsigned char result9 = PrintPapyrusVariableToConsole_f(apArg1->m28, apArg1->m30, (BSScript_ObjectTypeInfo_GetVariableIndex(t2, apArg2)), apArg2, (apArg1->m38));
    int32_t value17;
    auto t1 = result9 == 0 && apArg1->m20->m0 == 0 ? 0 : 1;
    value17 = t1;
    apArg1->m20->m0 = value17;
    return 1;
}
}   // namespace f4m_140538550

// @f4 0x14053a420
// <lambda_1ff37b2ed3391d857861fb2a561b9aa7>::operator()   tesscriptfunctions_console.cpp:711
namespace f4m_14053a430 {
// lambda_1ff37b2e_op_call: a one-time step (a closure over a done flag, an object and a named entry): the first time, it marks
// itself done, hands the object to lambda_1c07a106_op_call and writes a message to the log in DAT_1458e0ae0, the text in
// DAT_142ca22ac with the entry's name, or the text in DAT_142ca2290 when the name is empty. The closure, the entry, its
// name and the log are private stand-ins in own words; the message texts are placeholder globals.

struct EntryName
{
    uint32_t BSFixedString_QLength() const;      // the name's length
    const char* BSFixedString_QString() const;   // the name's text

    uint8_t unknown000[0x8];
};

struct NamedEntry
{
    uint8_t unknown000[0x8];
    EntryName name;
};

struct MessageLog;
struct StepTarget;

extern MessageLog* DAT_1458e0ae0;   // the log
extern const char DAT_142ca2290[];  // the message for an unnamed entry
extern const char DAT_142ca22ac[];  // the message with the entry's name

void ConsoleLog_PrintLine(MessageLog* log, const char* format, ...);
void lambda_1c07a106_op_call(StepTarget* target);

struct OneTimeStep
{
    void lambda_1ff37b2e_op_call();

    bool* done;
    StepTarget* target;
    NamedEntry** entry;
};

void OneTimeStep::lambda_1ff37b2e_op_call()
{
    if (!*done)
    {
        *done = true;
        lambda_1c07a106_op_call(target);
        if ((*entry)->name.BSFixedString_QLength() == 0)
            ConsoleLog_PrintLine(DAT_1458e0ae0, DAT_142ca2290);
        else
            ConsoleLog_PrintLine(DAT_1458e0ae0, DAT_142ca22ac, (*entry)->name.BSFixedString_QString());
    }
}
}   // namespace f4m_14053a430

// @f4 0x14053c510
// std::operator>><char,std::char_traits<char> >   istream:1030
namespace f4m_14053c520 {
// The standard stream interfaces this unit calls into the C++ runtime DLL.
// src: CRT (istream), basic_istream<char>::get(char&)
namespace std {

template<class _Elem>
struct char_traits;

class ios_base {
public:
    enum iostate {
        goodbit = 0x0,
        eofbit  = 0x1,
        failbit = 0x2,
        badbit  = 0x4
    };
};

template<class _Elem, class _Traits>
class basic_streambuf {
public:
    virtual void Unknown00();  // 0x00
    virtual void Lock();       // 0x08
    virtual void Unlock();     // 0x10

    __declspec(dllimport) int sbumpc();
};

template<class _Elem, class _Traits>
class basic_ios : public ios_base {
public:
    __declspec(dllimport) basic_streambuf<_Elem, _Traits>* rdbuf() const;
    __declspec(dllimport) void setstate(int state, bool rethrow = false);
};

template<class _Elem, class _Traits>
class basic_istream : public basic_ios<_Elem, _Traits> {
public:
    __declspec(dllimport) bool _Ipfx(bool noskip);

    basic_istream& get(_Elem& ch);
};

// The stream's basic_ios subobject; istream holds it as a virtual base, so its
// offset comes from the stream's vbtable.  src: CRT (istream)
inline basic_ios<char, char_traits<char> >* Ios(basic_istream<char, char_traits<char> >* stream)
{
    char* vbtable = *reinterpret_cast<char**>(stream);
    return reinterpret_cast<basic_ios<char, char_traits<char> >*>(
        reinterpret_cast<char*>(stream) + *reinterpret_cast<int*>(vbtable + 4));
}

// Reads one character, leaving the stream's state word describing the result.
// src: CRT (istream)
template<class _Elem, class _Traits>
basic_istream<_Elem, _Traits>& basic_istream<_Elem, _Traits>::get(_Elem& ch)
{
    int state = goodbit;

    if (Ios(this)->rdbuf() != 0)
        Ios(this)->rdbuf()->Lock();

    if (_Ipfx(false))
    {
        int meta = Ios(this)->rdbuf()->sbumpc();
        if (meta == -1)
            state |= eofbit | failbit;
        else
            ch = static_cast<_Elem>(meta);
    }

    Ios(this)->setstate(state);

    if (Ios(this)->rdbuf() != 0)
        Ios(this)->rdbuf()->Unlock();

    return *this;
}

// The one instantiation the game uses.  src: CRT (istream)
template basic_istream<char, char_traits<char> >&
    basic_istream<char, char_traits<char> >::get(char& ch);

}
}   // namespace f4m_14053c520

// @f4 0x14053cee0
// BSTArray<BSScript::Variable,BSScrapArrayAllocator>::CopyTo<BSScript::Variable,BSScrapArrayAllocator>   bstarray.inl:166
namespace f4m_14053cef0 {
namespace BSScript {
class Variable
{
public:
    Variable& operator=(const Variable& arSource)
    {
        Assign(arSource);
        return *this;
    }

private:
    void Assign(const Variable& arSource);

    void* pType;
    void* pValue;
};
}



template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x14053cef0
template <>
template <>
bool BSTArray<BSScript::Variable, BSScrapArrayAllocator>::CopyTo<BSScript::Variable, BSScrapArrayAllocator>(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&arDestArray), uiCapacity, size, sizeof(BSScript::Variable)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_14053cef0

// @f4 0x14053e560
// BSTArray<BSTTuple<unsigned int,NiPointer<ActorKnowledge> >,BSTArrayHeapAllocator>::ForEach<<lambda_9b8cb1020404626504c426a7ce87a914> >   bstarray.h:700
namespace f4m_14053ebb0 {
// src: reasoned name. An object that holds a reference-counted pointer at +0x28; 0x140f5d870 clears it.
class HandleHolder {
public:
    void ActorKnowledge_ClearDetectionState();  // drops the reference at +0x28
};

// One entry of the array: a key and the object it maps to.
struct HolderEntry {
    void* key;             // 00
    HandleHolder* holder;  // 08
};

// src: reasoned name. A BSTArray of key/holder entries.
class HolderArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_ForEach_5();

    HolderEntry* Entries() const { return static_cast<HolderEntry*>(data); }
};

// Drops the reference of every entry's holder; always reports that the walk may go on.
uint32_t HolderArray::BSTArray_ForEach_5()
{
    HolderEntry* end = 0;
    HolderEntry* begin = 0;
    if (size) {
        begin = Entries();
        end = begin + size;
    }
    for (HolderEntry* entry = begin; entry != end; ++entry) {
        entry->holder->ActorKnowledge_ClearDetectionState();
    }
    return 1;
}
}   // namespace f4m_14053ebb0

// @f4 0x14053e7d0
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSScrapArrayAllocator>::ForEach<<lambda_b72aea2c835cb3de00004b3d59b65846> >   bstarray.h:700
namespace f4m_14053ec00 {
int lambda_b72aea2c_op_call( void* target, uint32_t* item );

struct UInt32ArrayOwner // src: reasoned
{
    uint64_t unk00;
    uint32_t* data;
    uint32_t capacity;
    uint32_t unk14;
    uint32_t size;

    bool empty() const
    {
        return size == 0;
    }

    uint32_t* begin() const
    {
        return empty() ? nullptr : data;
    }

    uint32_t* end() const
    {
        return empty() ? nullptr : ( data + size );
    }

    int BSTArray_ForEach_8( void* target ) const;
};

int UInt32ArrayOwner::BSTArray_ForEach_8( void* target ) const
{
    int status = 1;
    uint32_t* it = begin();
    uint32_t* last = end();
    while ( it != last )
    {
        status = lambda_b72aea2c_op_call( target, it );
        if ( status != 1 )
        {
            break;
        }
        ++it;
    }
    return status;
}
}   // namespace f4m_14053ec00

// @f4 0x14053f260
// BSPortalGraph::ForEachAlwaysRenderChild<<lambda_bd2d5454f7e0efec0f6fa6c35a509fde> >   bsportalgraph.h:249
namespace f4m_14053f270 {
class Element;

extern "C" void BSVisit_TraverseScenegraphAVObjects(Element* element, void* object);

class ObjectArray
{
public:
    uint32_t BSPortalGraph_ForEachAlwaysRenderChild(void* const& object);

    uint8_t unknown000[0x58];
    Element** items;
    uint8_t unknown060[0x8];
    uint32_t count;
};

uint32_t ObjectArray::BSPortalGraph_ForEachAlwaysRenderChild(void* const& object)
{
    Element** begin = count == 0 ? 0 : items;
    Element** end = count == 0 ? 0 : items + count;
    for (Element** element = begin; element != end; ++element)
        BSVisit_TraverseScenegraphAVObjects(*element, object);
    return 1;
}
}   // namespace f4m_14053f270

// @f4 0x14053f420
// GridCellArray::ForEachAttachedCell<ForEachReferenceFunc<<lambda_a5f6bec27ce70096ed4d6e4ff5d588cb> > >   gridcell.h:118
namespace f4m_14053f430 {
// GridCellArray_ForEachAttachedCell_3: visits every attached cell of a square grid, row by row, until the visitor
// asks to stop. When a_start is given, cells before it are skipped. Returns the visitor's
// last answer, 1 meaning continue.

struct GridCell
{
    unsigned char pad00[0x44];
    unsigned char state;
};

struct CellGrid
{
    unsigned char pad00[0x10];
    unsigned int dimension;
};

GridCell** GridCellArray_Get(CellGrid* a_grid, unsigned int a_x, unsigned int a_y);
int TESObjectCELL_ForEachReference_3(GridCell* a_cell, void* a_visitor);

int GridCellArray_ForEachAttachedCell_3(CellGrid* a_grid, void** a_visitor, GridCell* a_start)
{
    int result = 1;
    for (unsigned int x = 0; x < a_grid->dimension && result == 1; ++x) {
        for (unsigned int y = 0; y < a_grid->dimension && result == 1; ++y) {
            GridCell* cell = *GridCellArray_Get(a_grid, x, y);
            if (cell && cell->state == 8) {
                if (a_start) {
                    if (a_start != cell) {
                        continue;
                    }
                    a_start = 0;
                }
                result = TESObjectCELL_ForEachReference_3(cell, *a_visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_14053f430

// @f4 0x14053f4d0
// BGSEquipSlot::ForEachBaseSlot<<lambda_bd9d31f83fa701d70bb005f87f9f7909>,<lambda_b35bc4ccc7784d5e8139d34b0303276c> >   bgsequipslot.h:126
namespace f4m_14053f4e0 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = BGSEquipSlot_ForEachBaseSlot(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_14053f4e0

// @f4 0x14053f750
// TESDataHandler::ForEachFormOfType<`anonymous namespace'::AddSpellFunctor>   tesdatahandler.h:384
namespace f4m_14053f760 {
struct Object_14053f760
{
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual uint32_t GetType();
};

struct Bucket_14053f760
{
    Object_14053f760** data;   // 0x00
    uint32_t capacity;         // 0x08
    uint32_t pad0C;
    uint32_t size;             // 0x10
    uint32_t pad14;

    Object_14053f760** begin() { return size == 0 ? 0 : data; }
    Object_14053f760** end() { return size == 0 ? 0 : data + size; }
};

struct Table_14053f760
{
    char pad[0x68];
    Bucket_14053f760 buckets[1];

    void TESDataHandler_ForEachFormOfType(int index, uint32_t* count);
};

struct Manager_14053f760
{
    bool Actor_AddSpell(Object_14053f760* obj);
};
extern Manager_14053f760* pPlayer_f;

void Table_14053f760::TESDataHandler_ForEachFormOfType(int index, uint32_t* count)
{
    Bucket_14053f760& bucket = buckets[index];
    Object_14053f760** it = bucket.begin();
    Object_14053f760** last = bucket.end();
    for (; it != last; ++it)
    {
        Object_14053f760* obj = *it;
        if (obj)
        {
            uint32_t type = obj->GetType();
            if ((type & 0xfffffffc) == 0 && type != 1)
            {
                if (pPlayer_f->Actor_AddSpell(obj))
                    ++*count;
            }
        }
    }
}
}   // namespace f4m_14053f760

// @f4 0x14053f9f0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiPointer<BSFaceGenModelMap::Entry>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator   bstscattertable.h:1520
namespace f4m_14053fa00 {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// src: PC_PDB_2019 (NiBinaryStream)
class NiBinaryStream
{
public:
    unsigned __int64 PutS(const char* apString);   // 0x141b3f290
};

int FormatTextBuffer(char* apBuffer, unsigned __int64 auiSize, const char* apFormat, ...);   // 0x1400431d0

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// The face model an entry holds (only the index the dump prints is named).
struct FaceGenModelData
{
    void* pVTable;           // 0x00
    unsigned int uiIndex;    // 0x08
};

// src: PC_PDB_2019 (BSFaceGenModelMap::Entry); only the field this function reads is named
class BSFaceGenModelMap
{
public:
    class Entry
    {
    public:
        void* pVTable;                  // 0x00
        unsigned int uiRefCount;        // 0x08
        FaceGenModelData* pModelData;   // 0x10
    };
};

extern const char DAT_142c9e550[];   // the dump's line format (index, model name)

// src: PC_PDB_2019 (BSTScatterTable building blocks)
struct BSTScatterTableDefaultKVStorage
{
};
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 0x00
    Value value;                    // 0x08
    BSTScatterTableEntry* pNext;    // 0x10 (null for an empty slot)
};
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::EntryType Entry;

    // src: PC_PDB_2019 (BSTScatterTableBase<>::Iterator: the current slot and the end of the table)
    struct Iterator
    {
        Iterator(Entry* apEntry, Entry* apEnd) : pEntry(apEntry), pEnd(apEnd) {}
        Iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const Iterator& arOther) const { return pEntry != arOther.pEntry; }
        Entry* operator->() const { return pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    // src: reasoned name (an empty slot below the end)
    static bool IsUnoccupied(const Entry* apEntry, const Entry* apEnd) { return apEntry < apEnd && !apEntry->pNext; }
    // the first occupied slot at or after apEntry (kept copy e.g. 0x141735b20)
    // Q14: the condition in an inline call keeps the game's top-tested loop
    static Entry* GetOccupied(Entry* apEntry, const Entry* apEnd)
    {
        while (IsUnoccupied(apEntry, apEnd))
            ++apEntry;
        return apEntry;
    }

    Iterator begin() const
    {
        Entry* pEntry = 0;
        Entry* pEnd = 0;
        if (pEntries)
        {
            pEntry = pEntries;
            pEnd = pEntries + uiCapacity;
            pEntry = GetOccupied(pEntry, pEnd);
        }
        return Iterator(pEntry, pEnd);
    }
    Iterator end() const
    {
        Entry* pEnd = pEntries ? pEntries + uiCapacity : 0;
        return Iterator(pEnd, pEnd);
    }

protected:
    // Calls the functor on every key and value until it says stop.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        Iterator curr = begin();
        const Iterator last = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (curr != last && eResult == BSContainer::kContinue)
        {
            eResult = aFunctor(curr->key, curr->value);
            ++curr;
        }
    }

public:
    unsigned int uiPad00;     // 0x00
    unsigned int uiCapacity;  // 0x04
    unsigned int uiFree;      // 0x08
    unsigned int uiGood;      // 0x0c
    Entry* pSentinel;         // 0x10
    void* pAllocatorPad;      // 0x18
    Entry* pEntries;          // 0x20
};

typedef NiPointer<BSFaceGenModelMap::Entry> FaceGenEntryPtr;
typedef BSTScatterTableTraits<BSFixedString, FaceGenEntryPtr, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, FaceGenEntryPtr, BSTScatterTableDefaultKVStorage> >, 8>
    FaceGenModelTraits;

namespace
{
// Writes one line per cached face model (its index and name) to the dump stream.
// src: PC_PDB_2019 (`anonymous namespace'::OutputFaceGenModelsToFile: a 0x208-byte line buffer, then the stream)
struct OutputFaceGenModelsToFile
{
    BSContainer::ForEachResult operator()(const BSFixedString& akName, const FaceGenEntryPtr& aspEntry)
    {
        BSContainer::ForEachResult eResult = BSContainer::kStop;
        if (pStream)
        {
            if (aspEntry)
            {
                const char* pName = akName.QString();
                FormatTextBuffer(cBuffer, sizeof(cBuffer), DAT_142c9e550, aspEntry->pModelData->uiIndex - 1, pName);
                pStream->PutS(cBuffer);
            }
            eResult = BSContainer::kContinue;
        }
        return eResult;
    }

    char cBuffer[0x208];        // 0x000
    NiBinaryStream* pStream;    // 0x208
};
}

// src: PC_PDB_2019 0x14053fa00
template void BSTScatterTableBase<FaceGenModelTraits>::ForEachImpl<OutputFaceGenModelsToFile>(OutputFaceGenModelsToFile& aFunctor) const;
}   // namespace f4m_14053fa00

// @f4 0x14053fe80
// TES::ForEachLoadedCell<ForEachReferenceFunc<<lambda_a5f6bec27ce70096ed4d6e4ff5d588cb> > >   tes.h:522
namespace f4m_14053fe90 {
// addr: 0x14053fd70
// src: Fallout4 PC_PDB_2019 0x14053fd70 TES::ForEachLoadedCell

struct TESObjectCELL_14053fd70 {
    char pad[0x44];
    unsigned char cCellState;
};

struct ForEachReferenceFunc_14053fd70 {
    void* pLambda;
};

struct TES_14053fd70 {
    char pad[0x18];
    void* pGridCells;
};

extern "C" void* tes_f;
extern "C" int GridCellArray_ForEachAttachedCell_3(void* apGrid, ForEachReferenceFunc_14053fd70& arFunc);
extern "C" TESObjectCELL_14053fd70* TES_GetSkyCell(const TES_14053fd70* apTES);
extern "C" int TESObjectCELL_ForEachReference_3(TESObjectCELL_14053fd70* apCell, ForEachReferenceFunc_14053fd70 aFunc);

int TES_ForEachLoadedCell_3(TES_14053fd70* self, ForEachReferenceFunc_14053fd70& arFunc) {
    int iResult;
    TESObjectCELL_14053fd70* pInterior = *(TESObjectCELL_14053fd70**)((char*)tes_f + 0x58);
    if (pInterior) {
        iResult = TESObjectCELL_ForEachReference_3(pInterior, arFunc);
    } else {
        iResult = GridCellArray_ForEachAttachedCell_3(self->pGridCells, arFunc);
        if (iResult == 1) {
            TESObjectCELL_14053fd70* pSky = TES_GetSkyCell(self);
            if (pSky && pSky->cCellState == 8)
                iResult = TESObjectCELL_ForEachReference_3(pSky, arFunc);
        }
    }
    return iResult;
}
}   // namespace f4m_14053fe90

// @f4 0x140540030
// TES::ForEachLoadedReference<<lambda_a5f6bec27ce70096ed4d6e4ff5d588cb> >   tes.h:728
namespace f4m_140540040 {
struct GridDistantArray;
struct NiNode;
struct NiDirectionalLight;
struct NiFogProperty;
class lambda_a5f6bec27ce70096ed4d6e4ff5d588cb;
typedef lambda_a5f6bec27ce70096ed4d6e4ff5d588cb LoadedRefFunc;
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
using BSContainer::ForEachResult;
template<class F> struct ForEachReferenceFunc {
    const F& arFunc;
    ForEachReferenceFunc(const F& f) : arFunc(f) {}
};
class TESObjectCELL;
class GridCellArray {
public:
    ForEachResult GridCellArray_ForEachAttachedCell_3(const ForEachReferenceFunc<LoadedRefFunc>& func);
};

struct TESFullName {
    virtual ~TESFullName();
    const char* cFullName;
};

class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    ForEachResult TESObjectCELL_ForEachReference_3(const lambda_a5f6bec27ce70096ed4d6e4ff5d588cb& func);
};

namespace BSResource { namespace Archive2 { class StreamOpenedEvent; } }
class PositionPlayerEvent;
template<class Event> class BSTEventSink { public: virtual ~BSTEventSink(); };

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>, public BSTEventSink<PositionPlayerEvent> {
public:
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;

    TESObjectCELL* GetSkyCell() const;
    template<class F> ForEachResult ForEachLoadedReference(const F& arFunc, TESObjectCELL* apStartCell) const;
};

extern TES* tes_f;

// src: PC_PDB_2019 0x140540040
template<> ForEachResult TES::ForEachLoadedReference(const LoadedRefFunc& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachResult result;
    TESObjectCELL* interior = tes_f->pInteriorCell;
    {
        ForEachReferenceFunc<LoadedRefFunc> func(arFunc);
        if (interior)
            goto visitInterior;
        result = pGridCellA->GridCellArray_ForEachAttachedCell_3(func);
    }
    if (result == BSContainer::kContinue) {
        TESObjectCELL* sky = GetSkyCell();
        if (sky && sky->cCellState == 8)
            result = sky->TESObjectCELL_ForEachReference_3(arFunc);
    }
    goto done;

visitInterior:
    result = interior->TESObjectCELL_ForEachReference_3(arFunc);
done:
    return result;
}
}   // namespace f4m_140540040

// @f4 0x140545600
// BSResource::EntryBucketQueue<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>,32>::Process<<lambda_cd91042cf92de   bsresourceentryqueue.h:275
namespace f4m_140545610 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t field_00[0x18];
    QueueNode* next;
};

struct QueueSlot {
    long lock;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[32];
    long cursor;
};

struct NodeSink {
    void* target;
};

void BSResource_EntryDBBase_ReleaseEntry(void* target, QueueNode* node, uint32_t index);

// Takes the next slot of a ring, pops one node under that slot's lock and hands it on; repeats while nodes remain.
void BSResource_EntryBucketQueue_Process_2(SlotRing* ring, NodeSink* sink)
{
    long oldValue;
    do {
        oldValue = ring->cursor;
    } while (_InterlockedCompareExchange(&ring->cursor, (oldValue + 1) & 0x1f, oldValue) != oldValue);

    uint32_t index = oldValue;
    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        unsigned int spins = 0;
        while (_InterlockedCompareExchange(&slot->lock, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        QueueNode* first = slot->head;
        bool found;
        if (first) {
            node = first;
            slot->head = first->next;
            first->next = 0;
            found = true;
            if (!slot->head)
                slot->tail = &slot->head;
        } else {
            found = false;
        }
        _mm_mfence();
        _InterlockedExchange(&slot->lock, 0);
        if (!found)
            break;
        BSResource_EntryDBBase_ReleaseEntry(sink->target, node, index);
    }
}
}   // namespace f4m_140545610

// @f4 0x1405457e0
// BSQueuedResourceCollection<BSResource::EntryDB<BShkbHkxDB::DBTraits>,2>::ProcessBusyHandles<<lambda_02dfc106d212d44f44a2b78ac1afd2a5> >   bsqueuedresourcecollection.h:192
namespace f4m_1405457f0 {
// addr: 0x141c9e280
// src: reasoned name

extern "C" {
void BSResource_Streamer_RescheduleEntry_3(void*, void*, uint32_t);
}
extern void* DAT_1438ccfd0;

struct Element141c9e280 {
    void* item;
    uint64_t unk;
    uint32_t next;
};

struct Item141c9e280 {
    char pad[0xc];
    uint32_t state;
};

struct Group141c9e280 {
    char pad1[0x78];
    uint32_t count;
    char pad2[0xc];
    uint32_t flags;
    void* array;
    char pad3[0x30];
    uint32_t index;
};

uint32_t BSQueuedResourceCollection_ProcessBusyHandles(Group141c9e280* self, uint32_t* value)
{
    uint32_t* link = &self->index;
    uint32_t idx = *link;
    while (idx != 0xffffffffu) {
        std::atomic_thread_fence(std::memory_order_acquire);
        Element141c9e280* d1 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
        void* item = d1[idx].item;
        bool keep = false;
        if (item) {
            uint32_t state = ((Item141c9e280*)item)->state & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                std::atomic_thread_fence(std::memory_order_acquire);
                Element141c9e280* d2 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
                void* item2 = d2[idx].item;
                if (item2) {
                    BSResource_Streamer_RescheduleEntry_3((char*)DAT_1438ccfd0 + 0x200, item2, *value);
                }
                std::atomic_thread_fence(std::memory_order_acquire);
                Element141c9e280* d3 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
                link = &d3[idx].next;
                keep = true;
            }
        }
        if (!keep) {
            std::atomic_thread_fence(std::memory_order_acquire);
            Element141c9e280* d4 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
            *link = d4[idx].next;
            --self->count;
        }
        idx = *link;
    }
    return self->count;
}
}   // namespace f4m_1405457f0

// @f4 0x140545900
// BSQueuedResourceCollection<BSResource::EntryDB<BShkbHkxDB::DBTraits>,2>::ProcessBusyHandles<<lambda_0db57a48e20312181ca105376d31df89> >   bsqueuedresourcecollection.h:192
namespace f4m_140545910 {
struct RefTarget {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

struct Slot {
    RefTarget* target;
    uint32_t field_08;
    uint32_t field_0c;
    uint32_t next;
    uint32_t field_14;
};

struct SlotArray {
    uint32_t capacity;
    Slot* heapSlots;

    Slot* at(uint32_t index)
    {
        Slot* base = (capacity & 0x80000000) ? reinterpret_cast<Slot*>(&heapSlots) : heapSlots;
        return base + index;
    }
};

struct SlotTable {
    uint8_t field_00[0x78];
    int32_t count;
    uint8_t field_7c[0xc];
    SlotArray slots;
    uint8_t field_98[0x30];
    uint32_t firstUsed;
};

extern char* DAT_1438ccfd0;
void BSResource_EntryDBBase_ForceLoadEntry_2(void* owner, RefTarget* target);

// Releases every used slot of the table in chain order and returns the remaining count.
int BSQueuedResourceCollection_ProcessBusyHandles_2(SlotTable* table)
{
    uint32_t& head = table->firstUsed;
    uint32_t index = head;
    if (index != 0xffffffff) {
        do {
            RefTarget* first = table->slots.at(index)->target;
            if (first) {
                uint32_t firstKind = first->flags & 0x70000000;
                if (firstKind == 0x10000000 || firstKind == 0x20000000) {
                    RefTarget* target = table->slots.at(index)->target;
                    char* owner = DAT_1438ccfd0;
                    uint32_t kind = target->flags & 0x70000000;
                    if (kind == 0x10000000 || kind == 0x20000000) {
                        BSResource_EntryDBBase_ForceLoadEntry_2(owner + 0x100, target);
                        target->flags;
                    }
                }
            }
            index = table->slots.at(index)->next;
            head = index;
            --table->count;
        } while (index != 0xffffffff);
    }
    return table->count;
}
}   // namespace f4m_140545910

// @f4 0x140545ed0
// BSVisit::TraverseScenegraphAVObjects<<lambda_3b1c58839b60c9663fcdb7a6b4fc4ab9> >   bsnodevisitation.h:431
namespace f4m_140545ee0 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int lambda_3b1c5883_op_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_2(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = lambda_3b1c5883_op_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_2(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140545ee0

// @f4 0x140545fa0
// BSVisit::TraverseScenegraphAVObjects<<lambda_509520d738032af47490ea18c99b4db1> >   bsnodevisitation.h:394
namespace f4m_140545fb0 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int lambda_509520d7_op_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = lambda_509520d7_op_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140545fb0

// @f4 0x140546070
// BSVisit::TraverseScenegraphAVObjects<<lambda_8a26fdde09783f6d253417a6de621bf5> >   bsnodevisitation.h:431
namespace f4m_140546080 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int lambda_8a26fdde_op_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_3(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = lambda_8a26fdde_op_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_3(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140546080

// @f4 0x140546140
// BSVisit::TraverseScenegraphGeometries<<lambda_81119e01239c79151e993522ff52cfd6> >   bsnodevisitation.h:165
namespace f4m_140546150 {
struct Node_140546150;
struct Leaf_140546150;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_140546150 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_140546150* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_140546150* AsLeaf();
};

struct Node_140546150 {
    uint8_t unk00[0x128];
    Object_140546150** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_81119e01_op_call(void* visitor, Leaf_140546150* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries(Object_140546150* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_140546150* leaf = object->AsLeaf()) {
            result = lambda_81119e01_op_call(visitor, leaf);
        } else if (Node_140546150* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_140546150* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_140546150

// @f4 0x140546200
// BSVisit::TraverseScenegraphGeometries<<lambda_f6eafd2545cfa95864b9ca2b8b5e24e1> >   bsnodevisitation.h:165
namespace f4m_140546210 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

extern "C" void lambda_093af637_op_call(void* a, void* g);

struct NiNode_140aeb440;
struct BSGeom_140aeb440 {

};
struct NiAVObject_140aeb440 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual NiNode_140aeb440* IsNode();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual BSGeom_140aeb440* IsGeometry();
};
struct NiNode_140aeb440 : public NiAVObject_140aeb440 {
    uint8_t pad08[0x120];
    NiAVObject_140aeb440** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor_140aeb440 {
    void* target;
    uint32_t operator()(BSGeom_140aeb440* g) const {
        lambda_093af637_op_call(target, g);
        return 0;
    }
};

// Recursively traverses scenegraph geometries and applies the visitor.
// src: PC_PDB_2019 0x140546210
uint32_t Traverse_140546210(NiAVObject_140aeb440* obj, Functor_140aeb440& fn) {
    uint32_t res = 0;
    if (obj) {
        BSGeom_140aeb440* geom = obj->IsGeometry();
        if (geom) {
            res = fn(geom);
        } else {
            NiNode_140aeb440* node = obj->IsNode();
            if (node) {
                uint32_t count = node->childrenCount;
                for (uint32_t i = 0; i < count && res != 1; ++i) {
                    NiAVObject_140aeb440* child = node->children[i];
                    res = Traverse_140546210(child, fn);
                }
            }
        }
    }
    return res;
}
}   // namespace f4m_140546210

// @f4 0x1405463d0
// BSFaceGenManager::VisitCache<`anonymous namespace'::OutputFaceGenModelsToFile>   bsfacegenmanager.h:267
namespace f4m_1405463e0 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void BSReadWriteLock_LockForRead();  // LockForRead: re-entrant for the thread that holds the write lock
    void BSReadWriteLock_UnlockRead();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class MapVisitor;

// A hash map of 0x18-byte entries (key, value, next); the entry block is at +0x20 and the capacity at +4.
class EntryHashMap {
public:
    // Calls the visitor on each occupied entry until it asks to stop. The game keeps no unwind state across
    // this call, so it is declared as not throwing.
    void BSTScatterTableBase_ForEachImpl_3(MapVisitor& visitor) throw();

    uint32_t unk00;     // 00
    uint32_t capacity;  // 04
    uint32_t free;      // 08
    uint32_t good;      // 0c
    void* sentinel;     // 10
    void* allocator;    // 18
    void* entries;      // 20
};

// src: reasoned name. A large manager object that keeps a hash map at +0x34b8 behind a reader/writer lock
// at +0x34e0.
class LockedMapOwner {
public:
    void BSFaceGenManager_VisitCache(MapVisitor& visitor);

    char unk0000[0x34b8];
    EntryHashMap map;      // 34b8
    BSReadWriteLock lock;  // 34e0
};

// Visits every map entry while holding the read lock.
void LockedMapOwner::BSFaceGenManager_VisitCache(MapVisitor& visitor)
{
    BSAutoReadLock locker(&lock);
    map.BSTScatterTableBase_ForEachImpl_3(visitor);
}
}   // namespace f4m_1405463e0

// @f4 0x140546420
// BSFaceGenModelMap::VisitMap<`anonymous namespace'::OutputFaceGenModelsToFile>   bsfacegenmanager.h:111
namespace f4m_140546430 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void BSReadWriteLock_LockForRead();  // LockForRead: re-entrant for the thread that holds the write lock
    void BSReadWriteLock_UnlockRead();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class MapVisitor;

// A hash map of 0x18-byte entries (key, value, next); the entry block is at +0x20 and the capacity at +4.
class EntryHashMap {
public:
    // Calls the visitor on each occupied entry until it asks to stop. The game keeps no unwind state across
    // this call, so it is declared as not throwing.
    void BSTScatterTableBase_ForEachImpl_3(MapVisitor& visitor) throw();

    uint32_t unk00;     // 00
    uint32_t capacity;  // 04
    uint32_t free;      // 08
    uint32_t good;      // 0c
    void* sentinel;     // 10
    void* allocator;    // 18
    void* entries;      // 20
};

// src: reasoned name. An object that keeps a hash map at +8 behind a reader/writer lock at +0x30.
class LockedEntryMap {
public:
    void BSFaceGenModelMap_VisitMap(MapVisitor& visitor);

    void* unk00;
    EntryHashMap map;      // 08
    BSReadWriteLock lock;  // 30
};

// Visits every map entry while holding the read lock.
void LockedEntryMap::BSFaceGenModelMap_VisitMap(MapVisitor& visitor)
{
    BSAutoReadLock locker(&lock);
    map.BSTScatterTableBase_ForEachImpl_3(visitor);
}
}   // namespace f4m_140546430

// @f4 0x1405496a0
// `anonymous namespace'::ForceReloadLoadingTask::ForceReloadLoadingTask   tesscriptfunctions_console.cpp:18142
namespace f4m_1405496b0 {
extern "C" void IAnimationGraphManagerLoadingTask_ctor(void* self, void* a, uint32_t b);
extern "C" void IAnimationGraphManagerHolder_ClearAnimationGraphManager(void* self);
extern "C" void* DAT_142c9feb8;
extern "C" void* DAT_142c9ff80;

struct ForceReloadLoadingTask_1405496b0 {
    void* vtable;
    uint8_t unk08[0x58];
    void* vtable60;
    uint8_t unk68[0x2b0];
    void* unk318;
};

extern "C" ForceReloadLoadingTask_1405496b0* ForceReloadLoadingTask_ctor(ForceReloadLoadingTask_1405496b0* self, void* a, void* b)
{
    IAnimationGraphManagerLoadingTask_ctor(self, a, 3);
    self->unk318 = b;
    self->vtable = &DAT_142c9feb8;
    self->vtable60 = &DAT_142c9ff80;
    if (b != nullptr) {
        IAnimationGraphManagerHolder_ClearAnimationGraphManager(reinterpret_cast<uint8_t*>(b) + 0x48);
    } else {
        IAnimationGraphManagerHolder_ClearAnimationGraphManager(nullptr);
    }
    return self;
}
}   // namespace f4m_1405496b0

// @f4 0x1405497a0
// `anonymous namespace'::OutputFaceGenModelsToFile::OutputFaceGenModelsToFile   tesscriptfunctions_console.cpp:9063
namespace f4m_1405497b0 {
struct Object;

struct Object
{
	char pad00[0x208];
	unsigned __int64 u208;
};

extern char DAT_142c9e530[];
void NiBinaryStream_PutS(unsigned __int64, void*);

Object* OutputFaceGenModelsToFile_ctor(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u208 = auiArg1;
	NiBinaryStream_PutS(auiArg1, DAT_142c9e530);
	return apThis;
}
}   // namespace f4m_1405497b0

// @f4 0x140549aa0
// std::basic_istream<char,std::char_traits<char> >::_Sentry_base::_Sentry_base   istream:88
namespace f4m_140549ab0 {
extern "C" __declspec(dllimport) void* __stdcall DAT_142c17668(void* self);

struct FUN_140549ab0_Struct {
    void* stream;
};

extern "C" FUN_140549ab0_Struct* basic_istream_Sentry_base_ctor(FUN_140549ab0_Struct* self, void* stream)
{
    self->stream = stream;
    void* vtable = *reinterpret_cast<void**>(stream);
    void* base = reinterpret_cast<uint8_t*>(stream) + *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(vtable) + 4);
    void* buf = DAT_142c17668(base);
    if (buf != nullptr) {
        void* s = self->stream;
        void* vt = *reinterpret_cast<void**>(s);
        void* b = reinterpret_cast<uint8_t*>(s) + *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(vt) + 4);
        void* r = DAT_142c17668(b);
        void* rvt = *reinterpret_cast<void**>(r);
        reinterpret_cast<void(*)(void*)>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rvt) + 8))(r);
    }
    return self;
}
}   // namespace f4m_140549ab0

// @f4 0x140549af0
// std::basic_istream<char,std::char_traits<char> >::sentry::sentry   istream:111
namespace f4m_140549b00 {
extern "C" void* DAT_142c17668;
extern "C" void* DAT_142c17740;

struct Cls_140549b00 {
    void* stream;
    uint8_t unk08;
};

extern "C" Cls_140549b00* basic_istream_sentry_ctor(Cls_140549b00* self, void* stream, uint8_t flag)
{
    self->stream = stream;
    void** vtbl = *reinterpret_cast<void***>(stream);
    void* ios = reinterpret_cast<uint8_t*>(stream) + *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(vtbl) + 4);
    typedef void* (__fastcall *RdbufFn)(void*);
    void* sb = reinterpret_cast<RdbufFn>(DAT_142c17668)(ios);
    if (sb != nullptr) {
        void* s2 = self->stream;
        void** vtbl2 = *reinterpret_cast<void***>(s2);
        void* ios2 = reinterpret_cast<uint8_t*>(s2) + *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(vtbl2) + 4);
        void* sb2 = reinterpret_cast<RdbufFn>(DAT_142c17668)(ios2);
        void** sbvtbl = *reinterpret_cast<void***>(sb2);
        reinterpret_cast<void(__fastcall*)(void*)>(sbvtbl[1])(sb2);
    }
    typedef bool (__fastcall *IpfxFn)(void*, uint8_t);
    bool result = reinterpret_cast<IpfxFn>(DAT_142c17740)(self->stream, flag);
    self->unk08 = result;
    return self;
}
}   // namespace f4m_140549b00

// @f4 0x140549b60
// BSScrapArray<BSTriShape *>::~BSScrapArray<BSTriShape *>
namespace f4m_140549b70 {
struct BSTriShape;  // BSTriShape
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTriShape*, BSScrapArrayAllocator>
struct BSTriShapePtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTriShapePtrArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_140549b70

// @f4 0x140549b90
// BSScrapArray<`anonymous namespace'::ForceReloadLoadingTask *>::~BSScrapArray<`anonymous namespace'::ForceReloadLoadingTask *>
namespace f4m_140549ba0 {
struct Anonymous_namespace_ForceReloadLoadingTask;  // `anonymous_namespace'::ForceReloadLoadingTask
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<`anonymous_namespace'::ForceReloadLoadingTask*, BSScrapArrayAllocator>
struct Anonymous_namespace_ForceReloadLoadingTaskPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_2();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void Anonymous_namespace_ForceReloadLoadingTaskPtrArrayScrap::BSScrapArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_140549ba0

// @f4 0x140549bc0
// BSScrapArray<BSTTuple<float,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > > >::~BSScrapArray<BSTTuple<float,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > > >
namespace f4m_140549bd0 {
struct BSTTupleFloatBSPointerHandleTESObjectREFRBSUntypedPointerHandle215;  // BSTTuple<float,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTTuple<float,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>>, BSScrapArrayAllocator>
struct BSTTupleFloatBSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_3();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleFloatBSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArrayScrap::BSScrapArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_140549bd0

// @f4 0x14054b110
// std::basic_istream<char,std::char_traits<char> >::_Sentry_base::~_Sentry_base   istream:94
namespace f4m_14054b120 {
extern "C" __declspec(dllimport) void* __cdecl FUN_142c17668(void* self);

struct FUN_14054b120_Struct {
    void* unk00;
};

extern "C" void basic_istream_Sentry_base_dtor(FUN_14054b120_Struct* self)
{
    void* p = self->unk00;
    void* vtable = *reinterpret_cast<void**>(p);
    int32_t offset = *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(vtable) + 4);
    void* obj = reinterpret_cast<uint8_t*>(p) + offset;
    void* result = FUN_142c17668(obj);
    if (result != nullptr) {
        void* p2 = self->unk00;
        void* vtable2 = *reinterpret_cast<void**>(p2);
        int32_t offset2 = *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(vtable2) + 4);
        void* obj2 = reinterpret_cast<uint8_t*>(p2) + offset2;
        void* result2 = FUN_142c17668(obj2);
        void* vtable3 = *reinterpret_cast<void**>(result2);
        typedef void (*Func)(void*);
        Func func = *reinterpret_cast<Func*>(reinterpret_cast<uint8_t*>(vtable3) + 0x10);
        func(result2);
    }
}
}   // namespace f4m_14054b120

// @f4 0x14054b160
// std::basic_istream<char,std::char_traits<char> >::sentry::~sentry
namespace f4m_14054b170 {
extern "C" __declspec(dllimport) void* __cdecl FUN_142c17668(void* self);

struct FUN_14054b120_Struct {
    void* unk00;
};

extern "C" void basic_istream_sentry_dtor(FUN_14054b120_Struct* self)
{
    void* p = self->unk00;
    void* vtable = *reinterpret_cast<void**>(p);
    int32_t offset = *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(vtable) + 4);
    void* obj = reinterpret_cast<uint8_t*>(p) + offset;
    void* result = FUN_142c17668(obj);
    if (result != nullptr) {
        void* p2 = self->unk00;
        void* vtable2 = *reinterpret_cast<void**>(p2);
        int32_t offset2 = *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(vtable2) + 4);
        void* obj2 = reinterpret_cast<uint8_t*>(p2) + offset2;
        void* result2 = FUN_142c17668(obj2);
        void* vtable3 = *reinterpret_cast<void**>(result2);
        typedef void (*Func)(void*);
        Func func = *reinterpret_cast<Func*>(reinterpret_cast<uint8_t*>(vtable3) + 0x10);
        func(result2);
    }
}
}   // namespace f4m_14054b170

// @f4 0x14054b6d0
// std::basic_istream<char,std::char_traits<char> >::sentry::operator int std::_Bool_struct<std::basic_istream<char,std::char_traits<char> > >::*   istream:118
namespace f4m_14054b6e0 {
// Reasoned: 0 when the flag at 0x08 is set, -1 otherwise.
struct FUN_14054b6e0_Object
{
    int32_t operator_int_std_Bool_struct() const;

    uint64_t unk00;
    bool     flag; // 0x08
};

int32_t FUN_14054b6e0_Object::operator_int_std_Bool_struct() const
{
    return flag ? 0 : -1;
}
}   // namespace f4m_14054b6e0

// @f4 0x14054b810
// operator*   nicolor.inl:97
namespace f4m_14054b820 {
struct Vector3
{
    float x;
    float y;
    float z;
};

Vector3* op_times(Vector3* object, float scale, const Vector3* source)
{
    *object = *source;
    object->x *= scale;
    object->y *= scale;
    object->z *= scale;
    return object;
}
}   // namespace f4m_14054b820

// @f4 0x14054ba60
// `anonymous namespace'::AddSpellFunctor::operator()   tesscriptfunctions_console.cpp:11083
namespace f4m_14054ba70 {
struct VisitedObject;
struct ObjectRegistry;

typedef uint32_t (*ObjectKindQuery)(VisitedObject* object);

struct ObjectDispatch
{
    const ObjectKindQuery& GetKind() const
    {
        enum { KindSlot = 103 };
        return reinterpret_cast<const ObjectKindQuery*>(this)[KindSlot];
    }
};

struct VisitedObject
{
    const ObjectDispatch* dispatch;
};

struct CountingVisitor
{
    uint32_t count;
};

extern ObjectRegistry* pPlayer_f;
bool Actor_AddSpell(ObjectRegistry* registry, VisitedObject* object);

uint32_t AddSpellFunctor_op_call(CountingVisitor* visitor, VisitedObject* object)
{
    uint32_t kind = object->dispatch->GetKind()(object);
    if ((kind & ~3u) == 0 && kind != 1)
    {
        if (Actor_AddSpell(pPlayer_f, object))
        {
            ++visitor->count;
        }
    }
    return 1;
}
}   // namespace f4m_14054ba70

// @f4 0x14054bac0
// ClearDetectionStateFunctor::operator()   tesscriptfunctions_console.cpp:5616
namespace f4m_14054bad0 {
extern "C" {
    void ActorKnowledge_ClearDetectionState(void* param);
}

int32_t ClearDetectionStateFunctor_op_call(void* param_rdi, void* param_rsi, void** param_r8)
{
    ActorKnowledge_ClearDetectionState(*param_r8);
    return 1;
}
}   // namespace f4m_14054bad0

// @f4 0x14054bc90
// `anonymous namespace'::OutputFaceGenModelsToFile::operator()   tesscriptfunctions_console.cpp:9065
namespace f4m_14054bca0 {
extern const char DAT_142c9e550[];

class BSFixedString
{
public:
    const char* QString() const;
    void* pData;
};

struct ModelDetail
{
    uint64_t unk00;
    int count;
};

namespace BSFaceGenModelMap
{
struct Entry
{
    uint8_t unk00[0x10];
    ModelDetail* detail;
};
}

template <class T>
class NiPointer
{
public:
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

class NiBinaryStream
{
public:
    size_t PutS(const char* s);
};

int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);

namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

namespace anonymous_namespace_14054bca0
{
struct OutputFaceGenModelsToFile
{
    char buffer[0x208];
    NiBinaryStream* pStream;

    BSContainer::ForEachResult operator()(const BSFixedString& aName, const NiPointer<BSFaceGenModelMap::Entry>& aspEntry);
};
}

// src: PC_PDB_2019 0x14054bca0
BSContainer::ForEachResult anonymous_namespace_14054bca0::OutputFaceGenModelsToFile::operator()(const BSFixedString& aName, const NiPointer<BSFaceGenModelMap::Entry>& aspEntry)
{
    BSContainer::ForEachResult eResult = BSContainer::kStop;
    if (pStream)
    {
        if (aspEntry.m_pObject)
        {
            const char* name = aName.QString();
            FormatTextBuffer(buffer, sizeof(buffer), DAT_142c9e550, aspEntry.m_pObject->detail->count - 1, name);
            pStream->PutS(buffer);
        }
        eResult = BSContainer::kContinue;
    }
    return eResult;
}
}   // namespace f4m_14054bca0

// @f4 0x14054c600
// std::basic_stringstream<char,std::char_traits<char>,std::allocator<char> >::`vbase destructor'
namespace f4m_14054c610 {
namespace std {
template <class T> struct char_traits;
template <> struct char_traits<char> {};
template <class C, class T>
class __declspec(dllimport) basic_ios
{
public:
    virtual ~basic_ios() throw();
    char data[0x48];
};
}

typedef std::basic_ios<char, std::char_traits<char> > Ios_14054c610;

void std_basic_stringstream_dtor(Ios_14054c610* ios) throw();

struct Stream_14054c610
{
    char pad00[0x98];
    Ios_14054c610 ios;      // 0x98

    void std_basic_stringstream_vbase_destructor() throw();
};

void Stream_14054c610::std_basic_stringstream_vbase_destructor() throw()
{
    std_basic_stringstream_dtor(&ios);
    ios.std::basic_ios<char, std::char_traits<char> >::~basic_ios();
}
}   // namespace f4m_14054c610

// @f4 0x14054d260
// std::basic_stringstream<char,std::char_traits<char>,std::allocator<char> >::`scalar deleting destructor'
namespace f4m_14054d270 {
// src: PC_PDB_2019 0x14054d270
// std::basic_stringstream<char,std::char_traits<char>,std::allocator<char> >::`scalar deleting destructor'

extern "C" {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void std_basic_stringstream_dtor(void*);
// __imp_??1?$basic_ios@DU?$char_traits@D@std@@@std@@UEAA@XZ at 0x142c17650
extern void* const PTR_142c17650;
}
void MemoryManager_UpdateInitState(char*, int*);

typedef struct {
    void Deallocate(void*, bool);
} MemoryManager;

void* __stdcall stringstream_scalar_deleting_destructor(void* self, unsigned int flags)
{
    char* base = (char*)self - 0x98;
    std_basic_stringstream_dtor(base + 0x98);
    ((void (__stdcall*)(void*))PTR_142c17650)(base + 0x98);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(base, false);
    }
    return base;
}
}   // namespace f4m_14054d270

// @f4 0x14054d420
// `anonymous namespace'::ForceReloadLoadingTask::`scalar deleting destructor'
namespace f4m_14054d430 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void IAnimationGraphManagerLoadingTask_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* ForceReloadLoadingTask_scalar_deleting_destructor(void* object, uint32_t flags)
{
    IAnimationGraphManagerLoadingTask_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14054d430

// @f4 0x14054d590
// `Script::ResetDialogueFlags'::`2'::MobDialogueFlagResetter::`scalar deleting destructor'
namespace f4m_14054d5a0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c9c130;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* f_2_MobDialogueFlagResetter_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c9c130;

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
}   // namespace f4m_14054d5a0

// @f4 0x14054d750
// `Script::ModifyFaceGen'::`29'::ReplaceHeadTask::`scalar deleting destructor'
namespace f4m_14054d760 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSFaceGenPendingHeadData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* f_29_ReplaceHeadTask_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BSFaceGenPendingHeadData_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14054d760

// @f4 0x14054ea80
// BSQueuedResourceCollection<BSResource::EntryDB<BShkbHkxDB::DBTraits>,2>::DoGetBusyHandleCount   bsqueuedresourcecollection.h:234
namespace f4m_14054ea90 {
// State word of a resource entry. // src: PDB 1.10.155
struct ResourceEntry
{
    char Reserved[0xC];
    volatile uint32_t Ctrl;
};

// Handle holding a pointer to its resource entry. // src: PDB 1.10.155
struct EntryHandle
{
    ResourceEntry* pEntry;
};

// Handle entry in BSQueuedResourceCollection. // src: PDB 1.10.155
struct HandleEntry
{
    EntryHandle Handle;
    const char* Name;
    uint32_t NextBusy;
};

// BSTSmallArray implementation. // src: PDB 1.10.155
template <class T, size_t N>
struct BSTSmallArray
{
    uint32_t uiUsingInternalBuffer;
    union
    {
        T* pExternal;
        T Buffer[N];
    };
    uint32_t size;

    T* data()
    {
        if (uiUsingInternalBuffer & 0x80000000)
            return Buffer;
        return pExternal;
    }

    T& operator[](size_t aIndex)
    {
        return data()[aIndex];
    }
};

// Collection base and collection types. // src: PDB 1.10.155
struct BSQueuedResourceCollection
{
    char Pad00[0x78];
    uint32_t uiBusyCount;
    char Pad7C[0xC];
    BSTSmallArray<HandleEntry, 2> HandlesA;
    uint32_t BusyList;

    // BSQueuedResourceCollection::DoGetBusyHandleCount // src: PDB 1.10.155
    uint32_t BSQueuedResourceCollection_DoGetBusyHandleCount(void* aUnused = nullptr);
};

uint32_t BSQueuedResourceCollection::BSQueuedResourceCollection_DoGetBusyHandleCount(void* aUnused)
{
    uint32_t* p_BusyList = &this->BusyList;
    uint32_t BusyList = this->BusyList;
    if (BusyList != (uint32_t)-1)
    {
        do
        {
            ResourceEntry* res = this->HandlesA[BusyList].Handle.pEntry;
            uint32_t state = 0;
            if (res)
            {
                state = res->Ctrl & 0x70000000;
                state += 0xF0000000;
            }
            if (!res || (state & 0xEFFFFFFF) != 0)
            {
                *p_BusyList = this->HandlesA[BusyList].NextBusy;
                --this->uiBusyCount;
            }
            else
            {
                p_BusyList = &this->HandlesA[BusyList].NextBusy;
            }
            BusyList = *p_BusyList;
        } while (BusyList != (uint32_t)-1);
        return this->uiBusyCount;
    }
    else
    {
        return this->uiBusyCount;
    }
}
}   // namespace f4m_14054ea90

// @f4 0x14054eff0
// `anonymous namespace'::ForceReloadLoadingTask::GetGraphManagerToLoad   tesscriptfunctions_console.cpp:18153
namespace f4m_14054f000 {
struct TargetObject
{
    uint8_t unk00[0x318];
    void* unk318;
};

extern "C" void* ForceReloadLoadingTask_GetGraphManagerToLoad(TargetObject* self)
{
    void* ptr = self->unk318;

    if (ptr != nullptr)
    {
        void* adjusted_ptr = (uint8_t*)ptr + 0x48;
        return adjusted_ptr;
    }

    return nullptr;
}
}   // namespace f4m_14054f000

// @f4 0x14054f1d0
// BSShaderManager::GetShaderErrorCallback   bsshadermanager.h:206
namespace f4m_14054f1e0 {
extern void* BSShaderManager_pShaderErrorCallback;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x146721a60.
void* BSShaderManager_GetShaderErrorCallback()
{
    return BSShaderManager_pShaderErrorCallback;
}
}   // namespace f4m_14054f1e0

// @f4 0x14054f200
// Console::GetTargetREFR   console.h:65
namespace f4m_14054f210 {
extern uint32_t Console_hPickRef; // the default value

struct Object_14054f210
{
    Object_14054f210* Console_GetTargetREFR();

    uint32_t value; // 0x00
};

// Constructor: starts with the default value.
Object_14054f210* Object_14054f210::Console_GetTargetREFR()
{
    value = Console_hPickRef;
    return this;
}
}   // namespace f4m_14054f210

// @f4 0x14054f9f0
// ShadowSceneNode::QEyePosition   shadowscenenode.h:543
namespace f4m_14054fa00 {
struct Obj { char m_pad[1]; };
Obj* ShadowSceneNode_QEyePosition(Obj* self) { return (Obj*)((char*)self + 0x30c); }
}   // namespace f4m_14054fa00

// @f4 0x14054fa50
// `anonymous namespace'::ForceReloadLoadingTask::QHeldActor   tesscriptfunctions_console.cpp:18148
namespace f4m_14054fa60 {
struct Obj {
    char m_pad_0x0[0x318];
    void* m_value;
};

void* ForceReloadLoadingTask_QHeldActor(Obj* self) { return self->m_value; }
}   // namespace f4m_14054fa60

// @f4 0x14054fed0
// ShadowSceneNode::QOpaqueWireframe   shadowscenenode.h:417
namespace f4m_14054fee0 {
// src: reasoned name (a small helper whose real name is not known yet). Returns the byte member at offset 0x227.
uint8_t ShadowSceneNode_QOpaqueWireframe(void* object)
{
    return *reinterpret_cast<uint8_t*>(static_cast<char*>(object) + 0x227);
}
}   // namespace f4m_14054fee0

// @f4 0x14054ffe0
// FixedStrings::QSpecialIdle_AreaEffect   globalfunc.h:525
namespace f4m_14054fff0 {
extern void* FixedStrings_strSpecialIdle_AreaEffect;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1458d4e60.
void* FixedStrings_QSpecialIdle_AreaEffect()
{
    return &FixedStrings_strSpecialIdle_AreaEffect;
}
}   // namespace f4m_14054fff0

// @f4 0x140550320
// ShadowSceneNode::QWireframe   shadowscenenode.h:413
namespace f4m_140550330 {
struct Record_140550330
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned __int64 unkd0;
    unsigned __int64 unkd8;
    unsigned __int64 unke0;
    unsigned __int64 unke8;
    unsigned __int64 unkf0;
    unsigned __int64 unkf8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 unk158;
    unsigned __int64 unk160;
    unsigned __int64 unk168;
    unsigned __int64 unk170;
    unsigned __int64 unk178;
    unsigned __int64 unk180;
    unsigned __int64 unk188;
    unsigned __int64 unk190;
    unsigned __int64 unk198;
    unsigned __int64 unk1a0;
    unsigned __int64 unk1a8;
    unsigned __int64 unk1b0;
    unsigned __int64 unk1b8;
    unsigned __int64 unk1c0;
    unsigned __int64 unk1c8;
    unsigned __int64 unk1d0;
    unsigned __int64 unk1d8;
    unsigned __int64 unk1e0;
    unsigned __int64 unk1e8;
    unsigned __int64 unk1f0;
    unsigned __int64 unk1f8;
    unsigned __int64 unk200;
    unsigned __int64 unk208;
    unsigned __int64 unk210;
    unsigned __int64 unk218;
    unsigned int unk220;
    unsigned short unk224;
    unsigned char value;
};
unsigned char ShadowSceneNode_QWireframe(const Record_140550330* record)
{
    return record->value;
}
}   // namespace f4m_140550330

// @f4 0x140550980
// BSPortalGraph::RemoveAllOccluders   bsportalgraph.h:224
namespace f4m_140550990 {
struct ListNode
{
    ListNode* next;
    uint8_t unknown008[0x8];
    uint64_t unknown010;
};

struct Object
{
    uint8_t unknown000[0x10];
    ListNode* first;
    uint64_t unknown018;
    uint32_t unknown020;
};

extern "C" void BSPointerAllocator_Deallocate(uint32_t* value, ListNode* node);

void BSPortalGraph_RemoveAllOccluders(Object* object)
{
    ListNode* node = object->first;
    while (node)
    {
        ListNode* current = node;
        node = current->next;
        current->unknown010 = 0;
        BSPointerAllocator_Deallocate(&object->unknown020, current);
    }
    object->unknown020 = 0;
    object->first = nullptr;
    object->unknown018 = 0;
}
}   // namespace f4m_140550990

// @f4 0x140550a60
// `anonymous namespace'::ForceReloadLoadingTask::ReportTaskFinished   tesscriptfunctions_console.cpp:18159
namespace f4m_140550a70 {
void IAnimationGraphManagerLoadingTask_SetDefaultTargets();

void ForceReloadLoadingTask_ReportTaskFinished(void)
{
    IAnimationGraphManagerLoadingTask_SetDefaultTargets();
    return;
}
}   // namespace f4m_140550a70

// @f4 0x140550a70
// BSInputEnableLayer::Reset   bsinputenablemanager.h:357
namespace f4m_140550a80 {
struct Object;

struct Object
{
	unsigned int u0;
};

extern unsigned __int64 DAT_1458d0780;
void BSInputEnableManager_ResetLayer(unsigned __int64, unsigned int);

void BSInputEnableLayer_Reset(Object* apThis)
{
	BSInputEnableManager_ResetLayer(DAT_1458d0780, apThis->u0);
}
}   // namespace f4m_140550a80

// @f4 0x140551640
// ShadowSceneNode::SetWetnessLevel   shadowscenenode.h:546
namespace f4m_140551650 {
extern uint8_t DAT_1438c79a8;

void ShadowSceneNode_SetWetnessLevel(uint64_t arg1, float arg2)
{
    const uint8_t value1 = DAT_1438c79a8;
    if (!(value1 == 0)) {
        *reinterpret_cast<float*>(arg1 + 0x2f8) = arg2;
        return;
    }
    *reinterpret_cast<float*>(arg1 + 0x2f8) = _mm_cvtss_f32(_mm_setzero_ps());
    return;
}
}   // namespace f4m_140551650

// @f4 0x140551670
// ShadowSceneNode::SetWireframe   shadowscenenode.h:414
namespace f4m_140551680 {
struct Obj {
    char m_pad[0x226];
    unsigned char m_value;
};

void ShadowSceneNode_SetWireframe(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_140551680

// @f4 0x140551770
// ShadowSceneNode::ToggleWireframe   shadowscenenode.h:422
namespace f4m_140551780 {
void ShadowSceneNode_ToggleWireframe(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x226);
    *reinterpret_cast<uint8_t*>(arg1 + 0x227) = 0;
    *reinterpret_cast<uint8_t*>(arg1 + 0x226) = static_cast<uint8_t>(value1 == 0);
}
}   // namespace f4m_140551780

// @f4 0x140553670
// std::basic_stringbuf<char,std::char_traits<char>,std::allocator<char> >::_Init   sstream:315
namespace f4m_140553680 {
extern void (*DAT_142c17628)(void* streambuf, char* begin, char* current, char* end);
extern void (*DAT_142c17730)(void* streambuf, char* begin, char* current, char* end);
extern char* (*DAT_142c17610)(void* streambuf);

char* std_allocator_allocate(void* buffer, size_t count);

struct StreamBuf_140553680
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
    char* endPtr;   
    uint32_t mode;  
    uint32_t unk74; 
};

void std_basic_stringbuf_Init(StreamBuf_140553680* object, const char* source, size_t count, uint32_t mode)
{
    object->endPtr = 0;
    object->mode = mode;
    if (count == 0)
        return;
    if ((mode & 6) == 6)
        return;
    char* buffer = std_allocator_allocate(&object->unk74, count);
    memcpy(buffer, source, count);
    char* end = buffer + count;
    object->endPtr = end;
    if (!(object->mode & 4))
        DAT_142c17628(object, buffer, buffer, end);
    uint32_t flags = object->mode;
    if (!(flags & 2)) {
        DAT_142c17730(object, buffer, (flags & 0x10) ? end : buffer, end);
        if (DAT_142c17610(object) == 0)
            DAT_142c17628(object, buffer, 0, buffer);
    }
    object->mode |= 1;
}
}   // namespace f4m_140553680

// @f4 0x1405558b0
// std::basic_stringbuf<char,std::char_traits<char>,std::allocator<char> >::overflow   sstream:121
namespace f4m_1405558c0 {
// The parts of the C++ library's stream buffer this unit uses: msvcp110 exports basic_streambuf<char>, so its
// accessors are imported calls.  src: PC_PDB_2019 (class and member names)
namespace std {
    template <class Elem>
    struct char_traits;

    template <class T>
    class allocator {
    public:
        T* allocate(size_t _Count);
    };

    template <class Elem, class Traits>
    class basic_streambuf {
    public:
        virtual ~basic_streambuf();

    protected:
        __declspec(dllimport) Elem* eback() const;
        __declspec(dllimport) Elem* gptr() const;
        __declspec(dllimport) Elem* pbase() const;
        __declspec(dllimport) Elem* pptr() const;
        __declspec(dllimport) Elem* epptr() const;
        __declspec(dllimport) Elem* _Pninc();
        __declspec(dllimport) void setg(Elem* _First, Elem* _Next, Elem* _Last);
        __declspec(dllimport) void setp(Elem* _First, Elem* _Last);
        __declspec(dllimport) void setp(Elem* _First, Elem* _Next, Elem* _Last);

        uint8_t unk08[0x68 - 0x08];
    };
}

// std::basic_stringbuf<char>'s state after the streambuf base.  src: PC_PDB_2019 (layout of std::basic_stringbuf<char>)
class ConsoleStringBuf : public std::basic_streambuf<char, std::char_traits<char> > {
public:
    enum {
        kAllocated = 1,  // the buffer was allocated here
        kConstant = 2,   // the buffer may not be written
        kNoread = 4,     // the buffer may not be read
        kAppend = 8      // writes go to the end
    };

    virtual int overflow(int _Meta);

    char* _Seekhigh;
    int _Mystate;
    std::allocator<char> _Al;
};

// std::allocator<char>::deallocate (shared code, bound in the shared symbol map)
void std_allocator_deallocate_3(std::allocator<char>* apAllocator, char* _Ptr, size_t _Count);

// src: PC_PDB_2019 0x1405558c0 (std::basic_stringbuf<char>::overflow)
int ConsoleStringBuf::overflow(int _Meta)
{
    const int eof = -1;
    if (_Mystate & kConstant) {
        return eof;
    } else if (_Meta == eof) {
        return 0;
    }

    if ((_Mystate & kAppend) && pptr() != nullptr && pptr() < _Seekhigh) {
        setp(pbase(), _Seekhigh, epptr());
    }

    if (pptr() != nullptr && pptr() < epptr()) {
        *_Pninc() = static_cast<char>(_Meta);
        return _Meta;
    }

    // Grow the buffer by half (at least 32 characters, staying under INT_MAX) and store the character.
    const size_t _Oldsize = pptr() == nullptr ? 0 : epptr() - eback();
    size_t _Newsize = _Oldsize;
    size_t _Inc = _Newsize / 2 < 32 ? 32 : _Newsize / 2;
    while (0 < _Inc && 0x7fffffff - _Inc < _Newsize) {
        _Inc /= 2;
    }
    if (_Inc == 0) {
        return eof;
    }

    _Newsize += _Inc;
    char* _Newptr = _Al.allocate(_Newsize);
    char* _Oldptr = eback();
    if (0 < _Oldsize) {
        memcpy(_Newptr, _Oldptr, _Oldsize);
    }

    if (_Oldsize == 0) {
        _Seekhigh = _Newptr;
        setp(_Newptr, _Newptr + _Newsize);
        if (_Mystate & kNoread) {
            setg(_Newptr, nullptr, _Newptr);
        } else {
            setg(_Newptr, _Newptr, _Newptr + 1);
        }
    } else {
        _Seekhigh = _Newptr + (_Seekhigh - _Oldptr);
        setp(_Newptr + (pbase() - _Oldptr), _Newptr + (pptr() - _Oldptr), _Newptr + _Newsize);
        if (_Mystate & kNoread) {
            setg(_Newptr, nullptr, _Newptr);
        } else {
            setg(_Newptr, _Newptr + (gptr() - _Oldptr), pptr() + 1);
        }
    }

    if (_Mystate & kAllocated) {
        std_allocator_deallocate_3(&_Al, _Oldptr, _Oldsize);
    }
    _Mystate |= kAllocated;

    *_Pninc() = static_cast<char>(_Meta);
    return _Meta;
}
}   // namespace f4m_1405558c0

// @f4 0x140555b50
// std::basic_stringbuf<char,std::char_traits<char>,std::allocator<char> >::pbackfail   sstream:191
namespace f4m_140555b60 {
// The parts of the C++ library's stream buffer this unit uses: msvcp110 exports basic_streambuf<char>, so its
// accessors are imported calls.  src: PC_PDB_2019 (class and member names)
namespace std {
    template <class Elem>
    struct char_traits;

    template <class Elem, class Traits>
    class basic_streambuf {
    public:
        virtual ~basic_streambuf();

    protected:
        __declspec(dllimport) Elem* eback() const;
        __declspec(dllimport) Elem* gptr() const;
        __declspec(dllimport) void gbump(int _Off);

        uint8_t unk08[0x68 - 0x08];
    };
}

// std::basic_stringbuf<char>'s state after the streambuf base.  src: PC_PDB_2019 (layout of std::basic_stringbuf<char>)
class ConsoleStringBuf : public std::basic_streambuf<char, std::char_traits<char> > {
public:
    enum {
        kConstant = 2   // the buffer may not be written
    };

    virtual int pbackfail(int _Meta);

    char* _Seekhigh;
    int _Mystate;
};

// src: PC_PDB_2019 0x140555b60 (std::basic_stringbuf<char>::pbackfail)
int ConsoleStringBuf::pbackfail(int _Meta)
{
    const int eof = -1;
    if (gptr() == nullptr || gptr() <= eback()) {
        return eof;
    }
    if (_Meta != eof && static_cast<char>(_Meta) != gptr()[-1] && (_Mystate & kConstant)) {
        return eof;
    }
    gbump(-1);
    if (_Meta != eof) {
        *gptr() = static_cast<char>(_Meta);
    } else {
        _Meta = 0;
    }
    return _Meta;
}
}   // namespace f4m_140555b60

// @f4 0x140555c20
// std::basic_stringbuf<char,std::char_traits<char>,std::allocator<char> >::seekoff   sstream:228
namespace f4m_140555c30 {
// The parts of the C++ library's stream buffer this unit uses: msvcp110 exports basic_streambuf<char>, so its
// accessors are imported calls.  src: PC_PDB_2019 (class and member names)
namespace std {
    template <class Elem>
    struct char_traits;

    template <class T>
    class allocator {
    };

    __declspec(dllimport) extern const long long _BADOFF;   // the invalid stream offset

    // A stream position: offset, file position, conversion state.  src: PC_PDB_2019 (std::fpos<int>)
    template <class State>
    class fpos {
    public:
        fpos(long long _Off) : _Myoff(_Off), _Fpos(0), _Mystate(0) {}

        long long _Myoff;
        long long _Fpos;
        State _Mystate;
    };

    template <class Elem, class Traits>
    class basic_streambuf {
    public:
        virtual ~basic_streambuf();

    protected:
        __declspec(dllimport) Elem* eback() const;
        __declspec(dllimport) Elem* gptr() const;
        __declspec(dllimport) Elem* pbase() const;
        __declspec(dllimport) Elem* pptr() const;
        __declspec(dllimport) Elem* epptr() const;
        __declspec(dllimport) Elem* _Pninc();
        __declspec(dllimport) void setg(Elem* _First, Elem* _Next, Elem* _Last);
        __declspec(dllimport) void setp(Elem* _First, Elem* _Last);
        __declspec(dllimport) void setp(Elem* _First, Elem* _Next, Elem* _Last);
        __declspec(dllimport) void gbump(int _Off);
        __declspec(dllimport) void pbump(int _Off);

        uint8_t unk08[0x68 - 0x08];
    };
}

// std::basic_stringbuf<char>'s state after the streambuf base.  src: PC_PDB_2019 (layout of std::basic_stringbuf<char>)
class ConsoleStringBuf : public std::basic_streambuf<char, std::char_traits<char> > {
public:
    enum {
        kIn = 1,    // ios_base::in
        kOut = 2    // ios_base::out
    };
    enum {
        kBeg = 0,   // ios_base::beg
        kCur = 1,   // ios_base::cur
        kEnd = 2    // ios_base::end
    };

    virtual std::fpos<int> seekoff(long long _Off, int _Way, int _Which);

    char* _Seekhigh;
    int _Mystate;
    std::allocator<char> _Al;
};

// src: PC_PDB_2019 0x140555c30 (std::basic_stringbuf<char>::seekoff)
std::fpos<int> ConsoleStringBuf::seekoff(long long _Off, int _Way, int _Which)
{
    if (pptr() != nullptr && _Seekhigh < pptr()) {
        _Seekhigh = pptr();
    }

    if ((_Which & kIn) && gptr() != nullptr) {
        if (_Way == kEnd) {
            _Off += _Seekhigh - eback();
        } else if (_Way == kCur && (_Which & kOut) == 0) {
            _Off += gptr() - eback();
        } else if (_Way != kBeg) {
            _Off = std::_BADOFF;
        }

        if (0 <= _Off && _Off <= _Seekhigh - eback()) {
            gbump(static_cast<int>(eback() - gptr() + _Off));
            if ((_Which & kOut) && pptr() != nullptr) {
                setp(pbase(), gptr(), epptr());
            }
        } else {
            _Off = std::_BADOFF;
        }
    } else if ((_Which & kOut) && pptr() != nullptr) {
        if (_Way == kEnd) {
            _Off += _Seekhigh - eback();
        } else if (_Way == kCur) {
            _Off += pptr() - eback();
        } else if (_Way != kBeg) {
            _Off = std::_BADOFF;
        }

        if (0 <= _Off && _Off <= _Seekhigh - eback()) {
            pbump(static_cast<int>(eback() - pptr() + _Off));
        } else {
            _Off = std::_BADOFF;
        }
    } else if (_Off != 0) {
        _Off = std::_BADOFF;
    }
    return std::fpos<int>(_Off);
}
}   // namespace f4m_140555c30

// @f4 0x140555e50
// std::basic_stringbuf<char,std::char_traits<char>,std::allocator<char> >::seekpos   sstream:281
namespace f4m_140555e60 {
// The parts of the C++ library's stream buffer this unit uses: msvcp110 exports basic_streambuf<char>, so its
// accessors are imported calls.  src: PC_PDB_2019 (class and member names)
namespace std {
    template <class Elem>
    struct char_traits;

    template <class T>
    class allocator {
    };

    __declspec(dllimport) extern const long long _BADOFF;   // the invalid stream offset

    // A stream position: offset, file position, conversion state.  src: PC_PDB_2019 (std::fpos<int>)
    template <class State>
    class fpos {
    public:
        fpos(long long _Off) : _Myoff(_Off), _Fpos(0), _Mystate(0) {}
        operator long long() const { return _Myoff + _Fpos; }

        long long _Myoff;
        long long _Fpos;
        State _Mystate;
    };

    template <class Elem, class Traits>
    class basic_streambuf {
    public:
        virtual ~basic_streambuf();

    protected:
        __declspec(dllimport) Elem* eback() const;
        __declspec(dllimport) Elem* gptr() const;
        __declspec(dllimport) Elem* pbase() const;
        __declspec(dllimport) Elem* pptr() const;
        __declspec(dllimport) Elem* epptr() const;
        __declspec(dllimport) Elem* _Pninc();
        __declspec(dllimport) void setg(Elem* _First, Elem* _Next, Elem* _Last);
        __declspec(dllimport) void setp(Elem* _First, Elem* _Last);
        __declspec(dllimport) void setp(Elem* _First, Elem* _Next, Elem* _Last);
        __declspec(dllimport) void gbump(int _Off);
        __declspec(dllimport) void pbump(int _Off);

        uint8_t unk08[0x68 - 0x08];
    };
}

// std::basic_stringbuf<char>'s state after the streambuf base.  src: PC_PDB_2019 (layout of std::basic_stringbuf<char>)
class ConsoleStringBuf : public std::basic_streambuf<char, std::char_traits<char> > {
public:
    enum {
        kIn = 1,    // ios_base::in
        kOut = 2    // ios_base::out
    };
    enum {
        kBeg = 0,   // ios_base::beg
        kCur = 1,   // ios_base::cur
        kEnd = 2    // ios_base::end
    };

    virtual std::fpos<int> seekpos(std::fpos<int> _Ptr, int _Mode);

    char* _Seekhigh;
    int _Mystate;
    std::allocator<char> _Al;
};

// src: PC_PDB_2019 0x140555e60 (std::basic_stringbuf<char>::seekpos)
std::fpos<int> ConsoleStringBuf::seekpos(std::fpos<int> _Ptr, int _Mode)
{
    long long _Off = static_cast<long long>(_Ptr);
    if (pptr() != nullptr && _Seekhigh < pptr()) {
        _Seekhigh = pptr();
    }

    if (_Off == std::_BADOFF) {
    } else if ((_Mode & kIn) && gptr() != nullptr) {
        if (0 <= _Off && _Off <= _Seekhigh - eback()) {
            gbump(static_cast<int>(eback() - gptr() + _Off));
            if ((_Mode & kOut) && pptr() != nullptr) {
                setp(pbase(), gptr(), epptr());
            }
        } else {
            _Off = std::_BADOFF;
        }
    } else if ((_Mode & kOut) && pptr() != nullptr) {
        if (0 <= _Off && _Off <= _Seekhigh - eback()) {
            pbump(static_cast<int>(eback() - pptr() + _Off));
        } else {
            _Off = std::_BADOFF;
        }
    } else {
        _Off = std::_BADOFF;
    }
    return std::fpos<int>(_Off);
}
}   // namespace f4m_140555e60

// @f4 0x140555ff0
// std::basic_stringbuf<char,std::char_traits<char>,std::allocator<char> >::underflow   sstream:208
namespace f4m_140556000 {
// The parts of the C++ library's stream buffer this unit uses: msvcp110 exports basic_streambuf<char>, so its
// accessors are imported calls.  src: PC_PDB_2019 (class and member names)
namespace std {
    template <class Elem>
    struct char_traits;

    template <class Elem, class Traits>
    class basic_streambuf {
    public:
        virtual ~basic_streambuf();

    protected:
        __declspec(dllimport) Elem* eback() const;
        __declspec(dllimport) Elem* gptr() const;
        __declspec(dllimport) Elem* egptr() const;
        __declspec(dllimport) Elem* pptr() const;
        __declspec(dllimport) void gbump(int _Off);
        __declspec(dllimport) void setg(Elem* _First, Elem* _Next, Elem* _Last);

        uint8_t unk08[0x68 - 0x08];
    };
}

// std::basic_stringbuf<char>'s state after the streambuf base.  src: PC_PDB_2019 (layout of std::basic_stringbuf<char>)
class ConsoleStringBuf : public std::basic_streambuf<char, std::char_traits<char> > {
public:
    enum {
        kConstant = 2,  // the buffer may not be written
        kNoread = 4     // the buffer may not be read
    };

    virtual int underflow();

    char* _Seekhigh;
    int _Mystate;
};

// src: PC_PDB_2019 0x140556000 (std::basic_stringbuf<char>::underflow)
int ConsoleStringBuf::underflow()
{
    const int eof = -1;
    if (gptr() == nullptr) {
        return eof;
    } else if (gptr() < egptr()) {
        return static_cast<unsigned char>(*gptr());
    } else if ((_Mystate & kNoread) || pptr() == nullptr || (pptr() <= gptr() && _Seekhigh <= gptr())) {
        return eof;
    } else {
        if (_Seekhigh < pptr()) {
            _Seekhigh = pptr();
        }
        setg(eback(), gptr(), _Seekhigh);
        return static_cast<unsigned char>(*gptr());
    }
}
}   // namespace f4m_140556000

// @f4 0x1429d1dd0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstscattertable.h:163
namespace f4m_1429d1de0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_1429d1de0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_1429d1de0

// @f4 0x1429d1ec0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429d1ed0 {
void destroy_MaxKeyValue_11();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_11()
{
    atexit_f(destroy_MaxKeyValue_11);
}
}   // namespace f4m_1429d1ed0

// @f4 0x1429d1ed0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BS   bsresourcestreamer.h:162
namespace f4m_1429d1ee0 {
void destroy_MaxKeyValue_12();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_12()
{
    atexit_f(destroy_MaxKeyValue_12);
}
}   // namespace f4m_1429d1ee0

// @f4 0x1429d1ee0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSF   bsresourcestreamer.h:162
namespace f4m_1429d1ef0 {
void destroy_MaxKeyValue_13();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_13()
{
    atexit_f(destroy_MaxKeyValue_13);
}
}   // namespace f4m_1429d1ef0

// @f4 0x1429d1ef0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429d1f00 {
void destroy_MaxKeyValue_14();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_14()
{
    atexit_f(destroy_MaxKeyValue_14);
}
}   // namespace f4m_1429d1f00

// @f4 0x1429d1f00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429d1f10 {
void destroy_MaxKeyValue_15();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_15()
{
    atexit_f(destroy_MaxKeyValue_15);
}
}   // namespace f4m_1429d1f10

// @f4 0x1429d1f30
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureSandboxParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_1429d1f40 {
void BSFixedString_ctor(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName_2();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_2;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName_2() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_2);
    atexit_f(destroy_ProcedureTypeName_2);
}
}   // namespace f4m_1429d1f40

// @f4 0x1429d1f50
// `dynamic initializer for 'BGSTypedItem<BGSAIWorldLocationPointRadius,BGSAIWorldLocation>::TypeName''   bgstypeditem.h:57
namespace f4m_1429d1f60 {
void BSFixedString_ctor(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName();
extern uint64_t BGSTypedItem_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName() {
    BSFixedString_ctor(&BGSTypedItem_TypeName);
    atexit_f(destroy_TypeName);
}
}   // namespace f4m_1429d1f60

// @f4 0x1429d1f70
// `dynamic initializer for 'BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::TypeName''   bgstypeditem.h:57
namespace f4m_1429d1f80 {
void BSFixedString_ctor(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_2();
extern uint64_t BGSTypedItem_TypeName_2;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_2() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_2);
    atexit_f(destroy_TypeName_2);
}
}   // namespace f4m_1429d1f80

// @f4 0x1429d1fb0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureSandboxExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_1429d1fc0 {
void BSFixedString_ctor(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_4();
extern uint64_t BGSTypedItem_TypeName_4;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_4() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_4);
    atexit_f(destroy_TypeName_4);
}
}   // namespace f4m_1429d1fc0

// @f4 0x1429d1fd0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''   bgstypeditem.h:57
namespace f4m_1429d1fe0 {
void BSFixedString_ctor(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_5();
extern uint64_t BGSTypedItem_TypeName_5;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_5() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_5);
    atexit_f(destroy_TypeName_5);
}
}   // namespace f4m_1429d1fe0

// @f4 0x1429d1ff0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_1429d2000 {
void BSFixedString_ctor(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_6();
extern uint64_t BGSTypedItem_TypeName_6;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_6() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_6);
    atexit_f(destroy_TypeName_6);
}
}   // namespace f4m_1429d2000

// @f4 0x1429d2010
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_1429d2020 {
void BSFixedString_ctor(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_7();
extern uint64_t BGSTypedItem_TypeName_7;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_7() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_7);
    atexit_f(destroy_TypeName_7);
}
}   // namespace f4m_1429d2020

// @f4 0x1429d2030
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_1429d2040 {
void BSFixedString_ctor(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_8();
extern uint64_t BGSTypedItem_TypeName_8;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_8() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_8);
    atexit_f(destroy_TypeName_8);
}
}   // namespace f4m_1429d2040

// @f4 0x1429d2050
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_1429d2060 {
void BSFixedString_ctor(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_9();
extern uint64_t BGSTypedItem_TypeName_9;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_9() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_9);
    atexit_f(destroy_TypeName_9);
}
}   // namespace f4m_1429d2060

// @f4 0x1429d2070
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_1429d2080 {
void BSFixedString_ctor(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_10();
extern uint64_t BGSTypedItem_TypeName_10;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_10() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_10);
    atexit_f(destroy_TypeName_10);
}
}   // namespace f4m_1429d2080

// @f4 0x1429d2090
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_1429d20a0 {
void BSFixedString_ctor(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_11();
extern uint64_t BGSTypedItem_TypeName_11;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_11() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_11);
    atexit_f(destroy_TypeName_11);
}
}   // namespace f4m_1429d20a0

// @f4 0x1429d20b0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_1429d20c0 {
void BSFixedString_ctor(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_12();
extern uint64_t BGSTypedItem_TypeName_12;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_12() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_12);
    atexit_f(destroy_TypeName_12);
}
}   // namespace f4m_1429d20c0

// @f4 0x1429d20d0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_1429d20e0 {
void BSFixedString_ctor(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_13();
extern uint64_t BGSTypedItem_TypeName_13;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_13() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_13);
    atexit_f(destroy_TypeName_13);
}
}   // namespace f4m_1429d20e0

// @f4 0x142b6c960
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSR
namespace f4m_142b6c970 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b6c970

// @f4 0x142b6c970
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142b6c980 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142b6c980

// @f4 0x142b6c980
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCell
namespace f4m_142b6c990 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142b6c990

// @f4 0x142b6c990
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b6c9a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_11()
{
}
}   // namespace f4m_142b6c9a0

// @f4 0x142b6c9a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTra
namespace f4m_142b6c9b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_12()
{
}
}   // namespace f4m_142b6c9b0

// @f4 0x142b6c9b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTrai
namespace f4m_142b6c9c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_13()
{
}
}   // namespace f4m_142b6c9c0

// @f4 0x142b6c9c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b6c9d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_14()
{
}
}   // namespace f4m_142b6c9d0

// @f4 0x142b6c9d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142b6c9e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_15()
{
}
}   // namespace f4m_142b6c9e0

// @f4 0x142b6c9f0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureSandboxParamTypes>::ProcedureTypeName''
namespace f4m_142b6ca00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_2;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_4() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_2); }
}   // namespace f4m_142b6ca00

// @f4 0x142b6ca00
// `dynamic atexit destructor for 'BGSTypedItem<BGSAIWorldLocationPointRadius,BGSAIWorldLocation>::TypeName''
namespace f4m_142b6ca10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void destroy_TypeName_14() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace f4m_142b6ca10

// @f4 0x142b6ca10
// `dynamic atexit destructor for 'BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::TypeName''
namespace f4m_142b6ca20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_2;
void BSFixedString_dtor(void *object);

void destroy_TypeName_15() { BSFixedString_dtor(&BGSTypedItem_TypeName_2); }
}   // namespace f4m_142b6ca20

// @f4 0x142b6ca30
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureSandboxExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142b6ca40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_4;
void BSFixedString_dtor(void *object);

void destroy_TypeName_17() { BSFixedString_dtor(&BGSTypedItem_TypeName_4); }
}   // namespace f4m_142b6ca40

// @f4 0x142b6ca40
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''
namespace f4m_142b6ca50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_5;
void BSFixedString_dtor(void *object);

void destroy_TypeName_18() { BSFixedString_dtor(&BGSTypedItem_TypeName_5); }
}   // namespace f4m_142b6ca50

// @f4 0x142b6ca50
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142b6ca60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_6;
void BSFixedString_dtor(void *object);

void destroy_TypeName_19() { BSFixedString_dtor(&BGSTypedItem_TypeName_6); }
}   // namespace f4m_142b6ca60

// @f4 0x142b6ca60
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142b6ca70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_7;
void BSFixedString_dtor(void *object);

void destroy_TypeName_20() { BSFixedString_dtor(&BGSTypedItem_TypeName_7); }
}   // namespace f4m_142b6ca70

// @f4 0x142b6ca70
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142b6ca80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_8;
void BSFixedString_dtor(void *object);

void destroy_TypeName_21() { BSFixedString_dtor(&BGSTypedItem_TypeName_8); }
}   // namespace f4m_142b6ca80

// @f4 0x142b6ca80
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142b6ca90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_9;
void BSFixedString_dtor(void *object);

void destroy_TypeName_22() { BSFixedString_dtor(&BGSTypedItem_TypeName_9); }
}   // namespace f4m_142b6ca90

// @f4 0x142b6ca90
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142b6caa0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_10;
void BSFixedString_dtor(void *object);

void destroy_TypeName_23() { BSFixedString_dtor(&BGSTypedItem_TypeName_10); }
}   // namespace f4m_142b6caa0

// @f4 0x142b6caa0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142b6cab0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_11;
void BSFixedString_dtor(void *object);

void destroy_TypeName_24() { BSFixedString_dtor(&BGSTypedItem_TypeName_11); }
}   // namespace f4m_142b6cab0

// @f4 0x142b6cab0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142b6cac0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_12;
void BSFixedString_dtor(void *object);

void destroy_TypeName_25() { BSFixedString_dtor(&BGSTypedItem_TypeName_12); }
}   // namespace f4m_142b6cac0

// @f4 0x142b6cac0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142b6cad0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_13;
void BSFixedString_dtor(void *object);

void destroy_TypeName_26() { BSFixedString_dtor(&BGSTypedItem_TypeName_13); }
}   // namespace f4m_142b6cad0

// @f4 0x142b6cae0
// `Script::ShowLightBounds'::`4'::`dynamic atexit destructor for 'objname''
namespace f4m_142b6caf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char objname_f;
void BSFixedString_dtor(void *object);

void ShowLightBounds_4_destroy_objname() { BSFixedString_dtor(&objname_f); }
}   // namespace f4m_142b6caf0

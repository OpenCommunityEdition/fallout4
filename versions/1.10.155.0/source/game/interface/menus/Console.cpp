#include <string.h>
#include "bscore/bsstring.h"
#include "bscore/bsstringutilities.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsdevices/bsinputdefines.h"
#include "bsdevices/bsinputevent.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/uimessagequeue.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/menus/console.h"
#include "game/interface/menus/console.local.h"
#include "game/interface/menus/consolelog.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/gameplay/tesscript.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace BSStringUtilities { bool IsWhitespace(char acTestChar); }
namespace InterfaceStrings { const BSFixedString &QConsole(); }
namespace {
extern BSTArray<ConsoleHotkey> ConsoleHotkeyArray;
}
namespace {
extern BSTArray<ConsoleMacro> ConsoleMacroArray;
}

namespace {

SettingT<INISettingCollection> iConsoleSizeScreenPercent("iConsoleSizeScreenPercent:Menu", 40);
SettingT<INISettingCollection> rConsoleTextColor("rConsoleTextColor:Menu", MakeRGBA(255, 255, 255, 255));
SettingT<INISettingCollection> iConsoleTextSize("iConsoleTextSize:Menu", 20);
SettingT<INISettingCollection> rConsoleHistoryTextColor("rConsoleHistoryTextColor:Menu", MakeRGBA(153, 153, 153, 153));
SettingT<INISettingCollection> iConsoleHistoryCharBufferSize("iConsoleHistoryCharBufferSize:Menu", 16384);
SettingT<INISettingCollection> iConsoleSelectedRefColor("iConsoleSelectedRefColor:Menu", 0);

ConsoleLogPrinter::~ConsoleLogPrinter() {}

void ConsoleLogPrinter::Forward(const char *apString) const {
    ConsoleLog::QInstance().PrintLine("> %s", apString);
}

SettingT<INISettingCollection> sConsoleINIFile("sConsoleINI:Menu", "Fallout4Console.ini");
SettingT<INISettingCollection> sConsoleDefaultINIFile("sConsoleDefaultINI:Menu", "Fallout4ConsoleDefault.ini");
SettingT<INISettingCollection> sConsoleNetworkPath("sConsoleNetworkPath:Menu", "\\\\bgs\\f4\\users\\");
SettingT<INISettingCollection> bUseConsoleHotkeys("bUseConsoleHotkeys:Menu", false);

bool GetNextWord(const char *&arpInput, char *apOutput, const char *apDelimiters, const char *apEnd, bool abSkipWhitespace) {
    while (abSkipWhitespace && BSStringUtilities::IsWhitespace(*arpInput))
        ++arpInput;
    const char *pend = static_cast<const char *>(strpbrk(arpInput, apDelimiters));
    if (apEnd && (apEnd < pend || !pend))
        pend = apEnd;
    int ilength;
    if (pend)
        ilength = pend - arpInput;
    else
        ilength = BSstrlen(arpInput);
    int count = ilength > 1023 ? 1023 : ilength < 0 ? 0 : ilength;
    __int64 n = count;
    BSstrncpy(apOutput, arpInput, n);
    apOutput[n] = '\0';
    arpInput = pend ? &pend[1] : &arpInput[n];
    return pend || count > 0;
}

ConsoleMacro::ConsoleMacro() : iArgumentCount(0), iLineCount(0) {}

const char *ConsoleMacro::QMacro() const {
    return Macro.QString();
}

const char *ConsoleMacro::QText() const {
    return Text.QString();
}

int ConsoleMacro::QArgumentCount() const {
    return iArgumentCount;
}

int ConsoleMacro::QLineCount() const {
    return iLineCount;
}

bool ConsoleMacro::QCommand() const {
    return bCommand;
}

bool ConsoleMacro::QDefault() const {
    return bDefault;
}

BSTArray<ConsoleMacro, BSTArrayHeapAllocator> ConsoleMacroArray;

ConsoleHotkey::ConsoleHotkey() : eDevice(ID_NONE), uiKey(0xFFFFFFFF), uiFlags(0) {}

const char *ConsoleHotkey::QHotkey() const {
    return Hotkey.QString();
}

const char *ConsoleHotkey::QCommand() const {
    return Command.QString();
}

INPUT_DEVICE ConsoleHotkey::QDevice() const {
    return eDevice;
}

unsigned int ConsoleHotkey::QKey() const {
    return uiKey;
}

unsigned int ConsoleHotkey::QFlags() const {
    return uiFlags;
}

bool ConsoleHotkey::QValid() const {
    return uiKey != 0xFFFFFFFF;
}

bool ConsoleHotkey::QDefault() const {
    return bDefault;
}

BSTArray<ConsoleHotkey, BSTArrayHeapAllocator> ConsoleHotkeyArray;

ConsoleHotkeyManager::ConsoleHotkeyManager() {}

ConsoleHotkeyManager::~ConsoleHotkeyManager() {}

unsigned int FindMacro(const char *apMacro) {
    return Find(ConsoleMacroArray, apMacro, 0, [](const ConsoleMacro &arMacro, const char *apMacro) {
        return BSstricmp(arMacro.QMacro(), apMacro) == 0;
    });
}

unsigned int FindMacro(const char *apMacro, bool abFindCommands) {
    return Find(ConsoleMacroArray, apMacro, 0, [&](const ConsoleMacro &arMacro, const char *apMacro) {
        return (abFindCommands || !arMacro.QCommand()) && BSstricmp(arMacro.QCommand() ? arMacro.QMacro() + 1 : arMacro.QMacro(), apMacro) == 0;
    });
}

unsigned int FindHotkey(const char *apHotkey) {
    return Find(ConsoleHotkeyArray, apHotkey, 0, [](const ConsoleHotkey &arHotkey, const char *apHotkey) {
        return BSstricmp(arHotkey.QHotkey(), apHotkey) == 0;
    });
}

}  // namespace

namespace ConsoleUtils {

BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetTargetREFR() {
    return BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >(Console::hPickRef);
}

}  // namespace ConsoleUtils

ConsoleCommand::ConsoleCommand() {
    Command.SetTemporary();
    ForEachCommand.SetTemporary();
    Command.SetParentQuest(Console::pScopeQuest);
    ForEachCommand.SetParentQuest(Console::pScopeQuest);
}

BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> Console::ConsolePickRefs;
BSTArray<ConsoleCommand, BSTArrayHeapAllocator> Console::QueuedCommandArray;

void Console::ProcessHotkeyManagerInput() {
    BSInputEventQueue::QInstance().StartInputProcessing(ConsoleHotkeyManager::QInstance());
}

Console::~Console() {}

void Console::MapCodeObjectFunctions() {
    MapCodeMethodToASFunction("executeCommand", 0);
    MapCodeMethodToASFunction("onHideComplete", 1);
}

BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Console::GetCurrentPickREFR() {
    if (iCurrentPickIndex >= 0 && iCurrentPickIndex < ConsolePickRefs.QSize())
        return ConsolePickRefs[iCurrentPickIndex];
    return BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >(BSUntypedPointerHandle<21, 5>::hNull);
}

void Console::SetScopeQuest(TESQuest *apQuest) {
    pScopeQuest = apQuest;
}

void Console::CreateConsoleMenu() {
    if (!bCreated) {
        UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QConsole(), UIMT_SHOW);
        UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QConsole(), UIMT_HIDE);
        bCreated = true;
    }
}

void Console::ToggleOpenConsoleToggles() {}

Console::VMBridge *Console::GetVMBridge(bool abCreate) {
    return pVMBridge;
}

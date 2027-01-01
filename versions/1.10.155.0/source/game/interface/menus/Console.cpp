#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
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

namespace InterfaceStrings { const BSFixedString &QConsole(); }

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

ConsoleHotkeyManager::~ConsoleHotkeyManager() {}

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

#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bsdevices/bsinputdefines.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/xinisetting.h"
#include "game/interface/menus/console.h"
#include "game/interface/menus/console.local.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace {

SettingT<INISettingCollection> iConsoleSizeScreenPercent("iConsoleSizeScreenPercent:Menu", 40);
SettingT<INISettingCollection> rConsoleTextColor("rConsoleTextColor:Menu", MakeRGBA(255, 255, 255, 255));
SettingT<INISettingCollection> iConsoleTextSize("iConsoleTextSize:Menu", 20);
SettingT<INISettingCollection> rConsoleHistoryTextColor("rConsoleHistoryTextColor:Menu", MakeRGBA(153, 153, 153, 153));
SettingT<INISettingCollection> iConsoleHistoryCharBufferSize("iConsoleHistoryCharBufferSize:Menu", 16384);
SettingT<INISettingCollection> iConsoleSelectedRefColor("iConsoleSelectedRefColor:Menu", 0);
SettingT<INISettingCollection> sConsoleINIFile("sConsoleINI:Menu", "Fallout4Console.ini");
SettingT<INISettingCollection> sConsoleDefaultINIFile("sConsoleDefaultINI:Menu", "Fallout4ConsoleDefault.ini");
SettingT<INISettingCollection> sConsoleNetworkPath("sConsoleNetworkPath:Menu", "\\\\bgs\\f4\\users\\");
SettingT<INISettingCollection> bUseConsoleHotkeys("bUseConsoleHotkeys:Menu", false);

ConsoleMacro::ConsoleMacro() : iArgumentCount(0), iLineCount(0) {}

int ConsoleMacro::QArgumentCount() const {
    return iArgumentCount;
}

int ConsoleMacro::QLineCount() const {
    return iLineCount;
}

ConsoleHotkey::ConsoleHotkey() : eDevice(ID_NONE), uiKey(0xFFFFFFFF), uiFlags(0) {}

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

ConsoleHotkeyManager::~ConsoleHotkeyManager() {}

}  // namespace

namespace ConsoleUtils {

BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetTargetREFR() {
    return BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >(Console::hPickRef);
}

}  // namespace ConsoleUtils

Console::~Console() {}

BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Console::GetCurrentPickREFR() {
    if (iCurrentPickIndex >= 0 && iCurrentPickIndex < ConsolePickRefs.QSize())
        return ConsolePickRefs[iCurrentPickIndex];
    return BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >(BSUntypedPointerHandle<21, 5>::hNull);
}

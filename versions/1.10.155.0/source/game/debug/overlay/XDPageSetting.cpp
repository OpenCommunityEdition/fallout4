#include "bsmain/setting.h"
#include "game/debug/overlay/xdpagesetting.h"

namespace DPageSettings {

const char *pDPageFileS = "DebugPages.ini";

// Without a name, the file that was read before is used.
void Read(const char *apFile) {
    if (!apFile) {
        apFile = SettingT<DPageSettingCollection>::QCollection().SettingFile();
        if (BSstrempty(apFile))
            apFile = pDPageFileS;
    }
    SettingT<DPageSettingCollection>::QCollection().ReadSettingsFromFile(apFile);
}

void Write(const char *apFile) {
    if (!apFile) {
        apFile = SettingT<DPageSettingCollection>::QCollection().SettingFile();
        if (BSstrempty(apFile))
            apFile = pDPageFileS;
    }
    SettingT<DPageSettingCollection>::QCollection().WriteSettingsToFile(apFile);
}

}  // namespace DPageSettings

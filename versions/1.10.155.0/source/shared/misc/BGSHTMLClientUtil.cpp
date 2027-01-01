#include "bsmain/xinisetting.h"

namespace HTMLClientUtil { bool PushMessage(const char *, const char *, const char *, const char *, unsigned int); }

SettingT<INISettingCollection> sPushHostName("sPushHostName:General", "localhost");

SettingT<INISettingCollection> sPushXboxOneConsoleIP("sPushXboxOneConsoleIP:General", "");

SettingT<INISettingCollection> sPushXboxOneFileDir("sPushXboxOneFileDir:General", "XG:\\Data");

SettingT<INISettingCollection> sPushXboxDebugIP("sPushXboxDebugIP:General", "");

namespace HTMLClientUtil {

bool IsServerPresent(const char *apAltHost) {
    return PushMessage("", "GET", "version", apAltHost, 0x1F91);
}

}  // namespace HTMLClientUtil

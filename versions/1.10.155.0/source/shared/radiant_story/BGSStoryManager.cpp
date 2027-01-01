#include "bsdevices/xprefsettings.h"
#include "shared/radiant_story/bgsstorymanager.h"
#include "shared/radiant_story/bgsstorymanagerquestfinder.h"

SettingT<INIPrefSettingCollection> bEnableStoryManagerLogging("bEnableStoryManagerLogging:General", false);
SettingT<INIPrefSettingCollection> iStoryManagerLoggingEvent("iStoryManagerLoggingEvent:General", -1);

void BGSStoryManager::Revert() {
    pVisitor->Revert();
    ++iNextQueryID;
}

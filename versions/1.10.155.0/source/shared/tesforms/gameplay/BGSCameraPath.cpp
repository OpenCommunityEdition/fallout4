#include "bsmain/xinisetting.h"
#include "shared/misc/niformarray.h"
#include "shared/tesforms/gameplay/bgscamerapath.h"

SettingT<INISettingCollection> bDebugCameraPathSelection("bDebugCameraPathSelection:Camera", false);

unsigned int BGSCameraPath::GetIndexForChild(BGSCameraPath *apChild) {
    if (pChildPaths)
        return pChildPaths->GetIndexForForm(apChild);
    return 0xFFFFFFFF;
}

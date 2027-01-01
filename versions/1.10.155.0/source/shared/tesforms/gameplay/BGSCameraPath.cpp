#include "bsmain/xinisetting.h"
#include "gamebryo/corelibs/nimain/nitlargearray.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/niformarray.h"
#include "shared/tesforms/gameplay/bgscamerapath.h"

SettingT<INISettingCollection> bDebugCameraPathSelection("bDebugCameraPathSelection:Camera", false);

void BGSCameraPath::InitializeData() {
    data.cFlags = 0;
    pParentPath = 0;
    pPrevPath = 0;
}

bool BGSCameraPath::GetAllowNoShots() {
    return ((data.cFlags >> 7)) ? true : false;
}

void BGSCameraPath::SetAllowNoShots(bool abVal) {
    if (abVal)
        data.cFlags |= 0x80;
    else
        data.cFlags &= ~0x80;
}

bool BGSCameraPath::GetRandomPaths() {
    return (data.cFlags & 0x40) ? true : false;
}

void BGSCameraPath::SetRandomPaths(bool abVal) {
    if (abVal)
        data.cFlags |= 0x40;
    else
        data.cFlags &= ~0x40;
}

bool BGSCameraPath::GetZoomDefault() {
    return (data.cFlags & 1) == 0 && (data.cFlags & 2) == 0;
}

void BGSCameraPath::SetZoomDefault() {
    data.cFlags &= ~0x3;
}

bool BGSCameraPath::GetZoomDisable() {
    return ((data.cFlags & 1)) ? true : false;
}

bool BGSCameraPath::GetZoomShotList() {
    return (data.cFlags & 2) ? true : false;
}

void BGSCameraPath::SetZoomShotList() {
    data.cFlags &= ~0x1;
    data.cFlags |= 2;
}

unsigned int BGSCameraPath::GetChildCount() {
    if (pChildPaths)
        return pChildPaths->GetSize();
    return 0;
}

BGSCameraPath *BGSCameraPath::GetChildByIndex(unsigned int aiIndex) {
    if (pChildPaths)
        return dynamic_cast<BGSCameraPath *>(pChildPaths->GetFormAt(aiIndex));
    return 0;
}

unsigned int BGSCameraPath::GetIndexForChild(BGSCameraPath *apChild) {
    if (pChildPaths)
        return pChildPaths->GetIndexForForm(apChild);
    return 0xFFFFFFFF;
}

void BGSCameraPath::RemoveChild(BGSCameraPath *apChild) {
    if (apChild && pChildPaths)
        RemoveChildAtIndex(pChildPaths->GetIndexForForm(apChild));
}

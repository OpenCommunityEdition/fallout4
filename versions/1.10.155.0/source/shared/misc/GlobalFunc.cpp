#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "shared/misc/globalfunc.local.h"

extern SettingT<INISettingCollection> bLoadMarkers;
extern SettingT<INISettingCollection> bShowMarkersGame;

namespace {

void EditorMarkerRemover::DetachFromParent(NiAVObject *apObject) {
    if (bLoadMarkers.Bool())
        apObject->SetAppCulled(!bShowMarkersGame.Bool());
    else if (apObject->GetParent())
        apObject->GetParent()->DetachChild(apObject);
}

}  // namespace

void RemoveAlphaProperties(NiAVObject *apObject) {
    if (apObject)
        apObject->AttachProperty(0);
}

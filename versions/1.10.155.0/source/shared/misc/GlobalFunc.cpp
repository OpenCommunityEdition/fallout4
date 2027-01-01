#include "bsshader/bsshaderproperty.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/globalfunc.local.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesworldspace.h"

bool BoundInFrustum(const NiBound &, NiCamera *);
bool RecurseAndGetObjectIndexInSceneGraph(NiAVObject *, NiAVObject *, int &, bool, bool);
NiAVObject *RecurseAndGetObjectByIndexInSceneGraph(NiAVObject *, int &, bool, bool);
bool RecurseAndGetGeometryIndexInSceneGraph(NiAVObject *, NiAVObject *, int &, bool, bool, bool);
bool RecurseAndGetGeometryIndexInSceneGraph(NiAVObject *, BSShaderProperty *, int &, bool, bool, bool);
NiAVObject *RecurseAndGetGeometryByIndexInSceneGraph(NiAVObject *, int &, bool, bool, bool);

namespace {

bool EditorMarkerRemover::RemoveMarkersFromPalette() {
    bool bResult = false;
    if (spPalette)
        bResult = true;
    return bResult;
}

}  // namespace

bool NodeInFrustum(NiAVObject *apObject, NiCamera *apCamera) {
    if (apObject)
        return BoundInFrustum(apObject->GetWorldBound(), apCamera);
    return false;
}

int GetObjectIndexInSceneGraph(NiAVObject *apRoot, NiAVObject *apObject, bool abIgnoreDecals, bool abIgnoreSkinnedDecals) {
    int iValue = 0;
    return RecurseAndGetObjectIndexInSceneGraph(apRoot, apObject, iValue, abIgnoreDecals, abIgnoreSkinnedDecals) ? iValue : -1;
}

NiAVObject *GetObjectByIndexInSceneGraph(NiAVObject *apRoot, int aiIndex, bool abIgnoreDecals, bool abIgnoreSkinnedDecals) {
    if (aiIndex == -1)
        return 0;
    int iValue = aiIndex;
    return RecurseAndGetObjectByIndexInSceneGraph(apRoot, iValue, abIgnoreDecals, abIgnoreSkinnedDecals);
}

int GetGeometryIndexInSceneGraph(NiAVObject *apRoot, NiAVObject *apObject, bool abIgnoreDecals, bool abRestrictToBlocks,
                                 bool abIgnoreSkinnedDecals) {
    int iValue = 0;
    return RecurseAndGetGeometryIndexInSceneGraph(apRoot, apObject, iValue, abIgnoreDecals, abRestrictToBlocks, abIgnoreSkinnedDecals) ?
        iValue : -1;
}

int GetGeometryIndexInSceneGraph(NiAVObject *apRoot, BSShaderProperty *apObject, bool abIgnoreDecals, bool abRestrictToBlocks,
                                 bool abIgnoreSkinnedDecals) {
    int iValue = 0;
    return RecurseAndGetGeometryIndexInSceneGraph(apRoot, apObject, iValue, abIgnoreDecals, abRestrictToBlocks, abIgnoreSkinnedDecals) ?
        iValue : -1;
}

NiAVObject *GetGeometryByIndexInSceneGraph(NiAVObject *apRoot, int aiIndex, bool abIgnoreDecals, bool abRestrictToBlocks,
                                           bool abIgnoreSkinnedDecals) {
    if (aiIndex == -1)
        return 0;
    int iValue = aiIndex;
    return RecurseAndGetGeometryByIndexInSceneGraph(apRoot, iValue, abIgnoreDecals, abRestrictToBlocks, abIgnoreSkinnedDecals);
}

void RemoveAlphaProperties(NiAVObject *apObject) {
    if (apObject)
        apObject->AttachProperty(0);
}

bool GetLocationCellOrWorld(TESForm *apLocation, TESObjectCELL *&arpCell, TESWorldSpace *&arpWorld) {
    arpCell = 0;
    arpWorld = 0;
    if (apLocation) {
        if (apLocation->GetFormTypeAsChar() == 74) {
            arpWorld = static_cast<TESWorldSpace *>(apLocation);
            return true;
        }
        if (apLocation->GetFormTypeAsChar() == 63) {
            arpCell = static_cast<TESObjectCELL *>(apLocation);
            return true;
        }
        return false;
    }
    return false;
}

TESObjectCELL *GetLocationCell(TESForm *apLocationForm, const NiPoint3 &arLocation) {
    if (!apLocationForm)
        return 0;
    if (apLocationForm->GetFormTypeAsChar() == 63)
        return static_cast<TESObjectCELL *>(apLocationForm);
    return static_cast<TESWorldSpace *>(apLocationForm)->GetCellFromWorldCoord(arLocation);
}

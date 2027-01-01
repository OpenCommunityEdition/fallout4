#include "bsmain/xinisetting.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "shared/facegen/bsfacegenninode.h"
#include "shared/facegen/bsfacegenninode.local.h"

SettingT<INISettingCollection> bFacegenDisableMorphs("bFacegenDisableMorphs:General", false);

void BSFaceGenNiNode::SetBaseRotation(const NiMatrix3 &aRot) {
    BaseRotation = aRot;
    usFlags |= 8;
    SetRotate(BaseRotation);
}

void BSFaceGenNiNode::UpdateDownwardPass(NiUpdateData &UpdateData, unsigned int auiFlags) {
    if (!GetAppCulled())
        UpdateMorphing(UpdateData);
    NiNode::UpdateDownwardPass(UpdateData, auiFlags);
}

DoClearMorphingData::DoClearMorphingData() {}

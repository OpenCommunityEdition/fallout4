#include "bsmain/xinisetting.h"
#include "bspathfinding/bspathingfacetarget.h"

SettingT<INISettingCollection> fPathingFaceTargetLenToSourcePadScaleSC("fPathingFaceTargetLenToSourcePadScale:Pathfinding", 1.25f);

bool BSPathingFaceTarget::HasFaceTarget() const {
    return eType != FACE_TARGET_NONE;
}

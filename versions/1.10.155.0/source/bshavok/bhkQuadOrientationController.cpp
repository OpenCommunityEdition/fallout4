#include "bshavok/bhkquadorientationcontroller.h"
#include "bsmain/xinisetting.h"

namespace {

SettingT<INISettingCollection> bUseCastFromOffset("bUseCastFromOffset:Havok", true);

}  // namespace

bhkQuadOrientationController::~bhkQuadOrientationController() {}

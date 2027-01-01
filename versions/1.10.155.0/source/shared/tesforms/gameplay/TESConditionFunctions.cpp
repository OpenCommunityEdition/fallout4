#include "bsmain/xinisetting.h"
#include "shared/tesforms/gameplay/tesconditionfunctions.local.h"

namespace {

bool FindAliasWithScript::GetFound(float &arfFoundValue) const {
    arfFoundValue = fFoundValue;
    return bFoundAlias;
}

}  // namespace

SettingT<INISettingCollection> bTestLeftSideCameras("bTestLeftSideCameras:Camera", false);

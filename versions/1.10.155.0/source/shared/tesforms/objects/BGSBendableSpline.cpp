#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "shared/tesforms/objects/bgsbendablespline.h"

extern SettingT<INISettingCollection> fDefaultSplineColorR;
extern SettingT<INISettingCollection> fDefaultSplineColorG;
extern SettingT<INISettingCollection> fDefaultSplineColorB;

SettingT<INISettingCollection> fDefaultSplineColorR("fDefaultSplineColorR:General", 0.1f);
SettingT<INISettingCollection> fDefaultSplineColorG("fDefaultSplineColorG:General", 0.1f);
SettingT<INISettingCollection> fDefaultSplineColorB("fDefaultSplineColorB:General", 0.1f);
SettingT<INISettingCollection> fDefaultSplineWindSensibility("fDefaultSplineWindSensibility:General", 0.0f);
SettingT<INISettingCollection> fDefaultSplineFlexibility("fDefaultSplineFlexibility:General", 0.0f);

BGSBendableSpline::SplineData_Untilv130::SplineData_Untilv130() : fNumTiles(1.0f), usNumSlices(4), usFlags(0) {
    Color.r = 0.0f;
    Color.r = fDefaultSplineColorR.Float();
    Color.g = fDefaultSplineColorG.Float();
    Color.b = fDefaultSplineColorB.Float();
}

BGSBendableSpline::SplineData::SplineData() {
    WindSensibility = fDefaultSplineWindSensibility.Float();
    Flexibility = fDefaultSplineFlexibility.Float();
}

BGSBendableSpline::~BGSBendableSpline() {}

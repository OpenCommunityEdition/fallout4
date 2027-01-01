#include "havok/behavior/behavior/modifier/eventsfromrange/hkbeventsfromrangemodifier.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbEventRangeDataClass;
extern hkClass hkbEventRangeDataArrayClass;
extern hkClass hkbEventsFromRangeModifierClass;

const hkClass &hkbEventRangeData::staticClass() {
    return hkbEventRangeDataClass;
}

const hkClass &hkbEventRangeDataArray::staticClass() {
    return hkbEventRangeDataArrayClass;
}

const hkClass &hkbEventsFromRangeModifier::staticClass() {
    return hkbEventsFromRangeModifierClass;
}

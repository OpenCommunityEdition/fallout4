#include "havok/behavior/custom/modifier/bseventeverynevents/bseventeveryneventsmodifier.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass BSEventEveryNEventsModifierClass;

const hkClass &BSEventEveryNEventsModifier::staticClass() {
    return BSEventEveryNEventsModifierClass;
}

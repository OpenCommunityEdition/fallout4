#include "havok/behavior/custom/modifier/bsdirectatcapturepose/bsdirectatcaptureposemodifier.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass BSDirectAtCapturePoseModifierClass;

const hkClass &BSDirectAtCapturePoseModifier::staticClass() {
    return BSDirectAtCapturePoseModifierClass;
}

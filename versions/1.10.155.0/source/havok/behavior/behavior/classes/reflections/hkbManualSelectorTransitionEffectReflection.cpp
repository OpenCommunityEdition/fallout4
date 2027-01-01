#include "havok/behavior/behavior/transitioneffect/manualselector/hkbmanualselectortransitioneffect.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbManualSelectorTransitionEffectClass;
extern const hkTypeInfo hkbManualSelectorTransitionEffectTypeInfo;

const hkClass &hkbManualSelectorTransitionEffect::staticClass() {
    return hkbManualSelectorTransitionEffectClass;
}

static void finishLoadedObjecthkbManualSelectorTransitionEffect(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbManualSelectorTransitionEffect(f);
}

static void cleanupLoadedObjecthkbManualSelectorTransitionEffect(void *p) {
    static_cast<hkbManualSelectorTransitionEffect *>(p)->~hkbManualSelectorTransitionEffect();
}

static const void *getVtablehkbManualSelectorTransitionEffect() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbManualSelectorTransitionEffect)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbManualSelectorTransitionEffect(f);
    return u.pointer;
}

const hkTypeInfo hkbManualSelectorTransitionEffectTypeInfo(
    "hkbManualSelectorTransitionEffect",
    "!hkbManualSelectorTransitionEffect",
    finishLoadedObjecthkbManualSelectorTransitionEffect,
    cleanupLoadedObjecthkbManualSelectorTransitionEffect,
    getVtablehkbManualSelectorTransitionEffect(),
    sizeof(hkbManualSelectorTransitionEffect));

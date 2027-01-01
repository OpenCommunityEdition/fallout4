#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/custom/generator/bsistatetagging/bsistatetagginggenerator.h"

extern const hkClass BSiStateTaggingGeneratorClass;
extern const hkClass BSiStateTaggingStateListenerClass;
extern const hkClass hkbStateListenerClass;
extern const hkTypeInfo BSiStateTaggingStateListenerTypeInfo;

const hkClass &BSiStateTaggingGenerator::staticClass() {
    return BSiStateTaggingGeneratorClass;
}

const hkInternalClassMember BSiStateTaggingStateListener::Members[] = {
    {"iStateToSetAs", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSiStateTaggingStateListener, m_iStateToSetAs), 0},
    {"iPriority", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSiStateTaggingStateListener, m_iPriority), 0},
};

const hkClass BSiStateTaggingStateListenerClass(
    "BSiStateTaggingStateListener",
    &hkbStateListenerClass,
    sizeof(BSiStateTaggingStateListener),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(BSiStateTaggingStateListener::Members),
    2,
    0,
    0,
    0,
    1);

const hkClass &BSiStateTaggingStateListener::staticClass() {
    return BSiStateTaggingStateListenerClass;
}

static void finishLoadedObjectBSiStateTaggingStateListener(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) BSiStateTaggingStateListener(f);
}

static void cleanupLoadedObjectBSiStateTaggingStateListener(void *p) {
    static_cast<BSiStateTaggingStateListener *>(p)->~BSiStateTaggingStateListener();
}

static const void *getVtableBSiStateTaggingStateListener() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(BSiStateTaggingStateListener)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) BSiStateTaggingStateListener(f);
    return u.pointer;
}

const hkTypeInfo BSiStateTaggingStateListenerTypeInfo(
    "BSiStateTaggingStateListener",
    "!BSiStateTaggingStateListener",
    finishLoadedObjectBSiStateTaggingStateListener,
    cleanupLoadedObjectBSiStateTaggingStateListener,
    getVtableBSiStateTaggingStateListener(),
    sizeof(BSiStateTaggingStateListener));

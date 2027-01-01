#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/node/hkbbindable.h"

extern const hkClass hkbBindableClass;
extern const hkClass hkbVariableBindingSetClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbBindableTypeInfo;

const hkInternalClassMember hkbBindable::Members[] = {
    {"variableBindingSet", &hkbVariableBindingSetClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbBindable, m_variableBindingSet), 0},
    {"cachedBindables", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBindable, m_cachedBindables), 0},
    {"areBindablesCached", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBindable, m_areBindablesCached), 0},
    {"hasEnableChanged", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBindable, m_hasEnableChanged), 0},
};

const hkClass hkbBindableClass(
    "hkbBindable",
    &hkReferencedObjectClass,
    sizeof(hkbBindable),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbBindable::Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hkbBindable::staticClass() {
    return hkbBindableClass;
}

static void cleanupLoadedObjecthkbBindable(void *p) {
    static_cast<hkbBindable *>(p)->~hkbBindable();
}

static const void *getVtablehkbBindable() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbBindable)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbBindable(f);
    return u.pointer;
}

static void finishLoadedObjecthkbBindable(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbBindable(f);
}

const hkTypeInfo hkbBindableTypeInfo(
    "hkbBindable",
    "!hkbBindable",
    finishLoadedObjecthkbBindable,
    cleanupLoadedObjecthkbBindable,
    getVtablehkbBindable(),
    sizeof(hkbBindable));

#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/reflection/registry/hkdefaultclassnameregistry.h"
#include "havok/common/serialize/util/hkbuiltintyperegistry.local.h"
#include "havok/source/common/base/object/hksingleton.h"
#include "havok/source/common/base/reflection/registry/hkclassnameregistry.h"
#include "havok/source/common/base/reflection/registry/hktypeinforegistry.h"
#include "havok/source/common/base/reflection/registry/hkvtableclassregistry.h"
#include "havok/source/common/serialize/util/hkbuiltintyperegistry.h"

hkDefaultBuiltinTypeRegistry::hkDefaultBuiltinTypeRegistry() {
    init();
}

hkTypeInfoRegistry *hkDefaultBuiltinTypeRegistry::getTypeInfoRegistry() {
    return hkSingleton<hkTypeInfoRegistry>::s_instance;
}

hkClassNameRegistry *hkDefaultBuiltinTypeRegistry::getClassNameRegistry() {
    return hkSingleton<hkDefaultClassNameRegistry>::s_instance;
}

hkVtableClassRegistry *hkDefaultBuiltinTypeRegistry::getVtableClassRegistry() {
    return hkSingleton<hkVtableClassRegistry>::s_instance;
}

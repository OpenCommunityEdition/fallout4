#include "havok/common/base/container/string/hkstring.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/serialize/util/hkstaticclassnameregistry.h"
#include "havok/source/common/base/reflection/registry/hkclassnameregistry.h"

hkStaticClassNameRegistry::hkStaticClassNameRegistry(hkClass *const *apClassconst, int aiValue, const char *apString) {
    m_classes = reinterpret_cast<const hkClass *const *>(apClassconst);
    m_classVersion = aiValue;
    m_ready = 0;
    m_name = apString;
}

hkStaticClassNameRegistry::hkStaticClassNameRegistry(hkClass const *const *apClassconstconst, int aiValue, const char *apString) {
    m_classes = reinterpret_cast<const hkClass *const *>(apClassconstconst);
    m_classVersion = aiValue;
    m_ready = 1;
    m_name = apString;
}

const char *hkStaticClassNameRegistry::getName() const {
    return m_name;
}

const hkClass *hkStaticClassNameRegistry::getClassByName(const char *className) const {
    checkIfReady();
    for (int index = 0; m_classes[index]; ++index) {
        const char *name = const_cast<hkClass *>(m_classes[index])->getName();
        if (!hkString::strCmp(className, name))
            return m_classes[index];
    }
    return 0;
}

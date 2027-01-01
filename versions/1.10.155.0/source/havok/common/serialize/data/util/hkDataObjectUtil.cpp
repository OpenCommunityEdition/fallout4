#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/serialize/data/hkdataobject.h"
#include "havok/common/serialize/data/util/hkdataobjectutil.local.h"
#include "havok/common/serialize/typemanager/hktypemanager.h"
#include "havok/source/common/base/object/hksingleton.h"
#include "havok/source/common/base/reflection/registry/hkclassnameregistry.h"
#include "havok/source/common/serialize/resource/hkresource.h"
#include "havok/source/common/serialize/util/hkbuiltintyperegistry.h"

namespace hkDataObjectUtil { hkResource *toResourceWithRegistry(const hkDataObject &, const hkClassNameRegistry *, unsigned int); }
extern hkClass hkReferencedObjectClass;
namespace hkDataObjectUtil { hkTypeManager::Type *getTypeFromMemberTypeClassName(hkTypeManager &, hkClassMember::Type, hkClassMember::Type, const char *, int); }

Copier::LiveObjectInfo::LiveObjectInfo() : m_refCount(0), m_size(-1) {
    m_variant.m_object = 0;
    m_variant.m_class = 0;
}

unsigned int Copier::isReferencedObject(const hkClass &arClass) {
    return arClass.hasVtable() && hkReferencedObjectClass.isSuperClass(arClass);
}

namespace hkDataObjectUtil {

hkResource *toResource(const hkDataObject &arDataObject, unsigned int auiValue) {
    return toResourceWithRegistry(arDataObject, hkSingleton<hkBuiltinTypeRegistry>::s_instance->getClassNameRegistry(), auiValue);
}

hkTypeManager::Type *getTypeFromMemberType(hkTypeManager &arTypeManager, hkClassMember::Type aeType, hkClassMember::Type aeType2,
                                           const hkClass *apClass, int aiValue) {
    if (apClass)
        return getTypeFromMemberTypeClassName(arTypeManager, aeType, aeType2, apClass->getName(), aiValue);
    return getTypeFromMemberTypeClassName(arTypeManager, aeType, aeType2, reinterpret_cast<const char *>(apClass), aiValue);
}

}  // namespace hkDataObjectUtil

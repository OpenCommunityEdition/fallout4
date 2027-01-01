#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/serialize/data/hkdataobject.h"
#include "havok/common/serialize/data/util/hkdataobjectutil.local.h"
#include "havok/common/serialize/typemanager/hktypemanager.h"
#include "havok/source/common/base/object/hksingleton.h"
#include "havok/source/common/base/reflection/registry/hkclassnameregistry.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/serialize/packfile/hkpackfiledata.h"
#include "havok/source/common/serialize/resource/hkresource.h"
#include "havok/source/common/serialize/util/hkbuiltintyperegistry.h"

namespace hkDataObjectUtil { hkResource *toResourceWithRegistry(const hkDataObject &, const hkClassNameRegistry *, unsigned int); }
extern hkClass hkReferencedObjectClass;
namespace hkDataObjectUtil { hkTypeManager::Type *getTypeFromMemberTypeClassName(hkTypeManager &, hkClassMember::Type, hkClassMember::Type, const char *, int); }

Copier::LiveObjectInfo::LiveObjectInfo() : m_refCount(0), m_size(-1) {
    m_variant.m_object = 0;
    m_variant.m_class = 0;
}

Copier::Copier(const hkClassNameRegistry *creg, unsigned int allocatedOnHeap, unsigned int destroyOnCopy) : m_classReg(creg),
    m_allocatedOnHeap(allocatedOnHeap), m_destroyOnCopy(destroyOnCopy) {
}

unsigned int Copier::isReferencedObject(const hkClass &arClass) {
    return arClass.hasVtable() && hkReferencedObjectClass.isSuperClass(arClass);
}

hkPackfileData *Copier::toPackfile(const hkDataObject &topObj) {
    if (topObj.isNull())
        return 0;
    m_trackedData.setAndDontIncrementRefCount(new hkPackfileData(m_classReg.val()));
    hkVariant contents = deepCopyToNative(topObj);
    if (contents.m_object) {
        hkClass *klass = const_cast<hkClass *>(contents.m_class);
        if (klass) {
            finishAndTrackObjectsInPackfile(m_trackedData.val());
            m_trackedData->setContentsWithName(contents.m_object, klass->getName());
            hkPackfileData *resource = m_trackedData.val();
            resource->addReference();
            m_trackedData = 0;
            return resource;
        }
    }
    m_trackedData = 0;
    return 0;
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

#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/serialize/data/hkdataobject.h"
#include "havok/common/serialize/data/hkdataobjectimpl.h"
#include "havok/common/serialize/data/util/hkdataobjecttonative.h"
#include "havok/source/common/base/reflection/registry/hkclassnameregistry.h"

const hkClass *hkDataObjectToNative::findClassOf(const hkDataObject &obj) {
    const hkDataClassImpl *dataClass = obj.getImplementation()->getClass();
    const char *className = const_cast<hkDataClassImpl *>(dataClass)->getName();
    return const_cast<hkClassNameRegistry *>(m_classReg)->getClassByName(className);
}

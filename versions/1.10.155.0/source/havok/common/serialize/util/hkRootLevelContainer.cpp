#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefvariant.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/serialize/util/hkrootlevelcontainer.h"

namespace hkString { int strCmp(const char *, const char *); }

hkRootLevelContainer::NamedVariant::NamedVariant(const char *apString, void *apBuffer, const hkClass *apClass) {
    m_name = apString;
    m_variant.set(apBuffer, apClass);
    m_className = m_variant.getClass() ? m_variant.getClass()->getName() : 0;
}

hkRootLevelContainer::NamedVariant::NamedVariant(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) : m_name(aFinishLoadedObjectFlag),
                                                 m_className(aFinishLoadedObjectFlag), m_variant(aFinishLoadedObjectFlag) {}

hkRootLevelContainer::hkRootLevelContainer(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) : m_namedVariants(aFinishLoadedObjectFlag) {}

namespace {

bool hasRootLevelContainer(hkVariant aVariant) {
    return hkString::strCmp(aVariant.m_class->getName(), "hkRootLevelContainer") == 0;
}

}  // namespace

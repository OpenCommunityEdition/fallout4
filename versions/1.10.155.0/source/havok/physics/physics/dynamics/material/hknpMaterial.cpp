#include "havok/common/base/container/string/hkstring.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterial.h"

hknpMaterial::hknpMaterial(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) : m_name(aFinishLoadedObjectFlag) {}

hknpMaterial::hknpMaterial(const hknpMaterial &src) {
    m_name = src.m_name;
    hkString::memCpy(&m_isExclusive, &src.m_isExclusive, 72);
}

hknpRefMaterial::hknpRefMaterial(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) : hkReferencedObject(aFinishLoadedObjectFlag),
                                 m_material(aFinishLoadedObjectFlag) {}

hknpMaterialDescriptor::hknpMaterialDescriptor(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) : m_name(aFinishLoadedObjectFlag),
                                               m_material(aFinishLoadedObjectFlag) {}

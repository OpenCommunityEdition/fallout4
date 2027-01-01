#include "havok/source/physics/physics/dynamics/material/hknpmaterial.h"

hknpRefMaterial::hknpRefMaterial(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) : hkReferencedObject(aFinishLoadedObjectFlag),
                                 m_material(aFinishLoadedObjectFlag) {}

hknpMaterialDescriptor::hknpMaterialDescriptor(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) : m_name(aFinishLoadedObjectFlag),
                                               m_material(aFinishLoadedObjectFlag) {}

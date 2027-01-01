#include "havok/common/base/types/geometry/hkgeometry.h"

hkGeometry::hkGeometry(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) : hkReferencedObject(aFinishLoadedObjectFlag),
                       m_vertices(aFinishLoadedObjectFlag), m_triangles(aFinishLoadedObjectFlag) {}

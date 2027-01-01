#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics/physics/collide/shape/composite/mesh/extern/hknpdefaultexternmeshshapegeometry.h"
#include "havok/physics/physics/extensions/worldsnapshot/hknpworldsnapshot.local.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/reflection/registry/hkvtableclassregistry.h"
#include "havok/source/common/serialize/packfile/hkpackfilewriter.h"
#include "havok/source/physics/physics/collide/shape/composite/mesh/extern/hknpexternmeshshape.h"

namespace {

ObjectConverter::ObjectConverter(const hkVtableClassRegistry *apVtableClassRegistry) : m_vTableClassRegistry(apVtableClassRegistry) {}

ObjectConverter::ReplacedGeometry::ReplacedGeometry(const hknpExternMeshShapeGeometry *apHknpExternMeshShapeGeometry,
                                                    const hknpDefaultExternMeshShapeGeometry *apHknpDefaultExternMeshShapeGeometry) :
                                                    m_original(apHknpExternMeshShapeGeometry),
                                                    m_replacement(apHknpDefaultExternMeshShapeGeometry) {}

}  // namespace

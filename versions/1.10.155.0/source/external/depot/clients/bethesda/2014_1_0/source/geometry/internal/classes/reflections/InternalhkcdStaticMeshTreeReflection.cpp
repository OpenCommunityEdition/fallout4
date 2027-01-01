#include "external/depot/clients/bethesda/2014_1_0/source/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h"

extern hkClass hkcdStaticMeshTreeBaseSectionSharedVerticesClass;
extern hkClass hkcdStaticMeshTreeBaseSectionPrimitivesClass;
extern hkClass hkcdStaticMeshTreeBaseSectionDataRunsClass;
extern hkClass hkcdStaticMeshTreeBaseSectionClass;
extern hkClass hkcdStaticMeshTreeBasePrimitiveClass;
extern hkClass hkcdStaticMeshTreeBaseClass;
extern hkClass hkcdStaticMeshTreeDefaultDataRunClass;

const hkClass &hkcdStaticMeshTreeBase::Section::SharedVertices::staticClass() {
    return hkcdStaticMeshTreeBaseSectionSharedVerticesClass;
}

const hkClass &hkcdStaticMeshTreeBase::Section::Primitives::staticClass() {
    return hkcdStaticMeshTreeBaseSectionPrimitivesClass;
}

const hkClass &hkcdStaticMeshTreeBase::Section::DataRuns::staticClass() {
    return hkcdStaticMeshTreeBaseSectionDataRunsClass;
}

const hkClass &hkcdStaticMeshTreeBase::Section::staticClass() {
    return hkcdStaticMeshTreeBaseSectionClass;
}

const hkClass &hkcdStaticMeshTreeBase::Primitive::staticClass() {
    return hkcdStaticMeshTreeBasePrimitiveClass;
}

const hkClass &hkcdStaticMeshTreeBase::staticClass() {
    return hkcdStaticMeshTreeBaseClass;
}

const hkClass &hkcdStaticMeshTreeDefaultDataRun::staticClass() {
    return hkcdStaticMeshTreeDefaultDataRunClass;
}

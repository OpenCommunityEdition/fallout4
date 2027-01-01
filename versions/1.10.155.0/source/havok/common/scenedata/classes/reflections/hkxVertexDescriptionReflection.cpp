#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/common/scenedata/mesh/hkxvertexdescription.h"

extern hkClass hkxVertexDescriptionClass;
extern hkClass hkxVertexDescriptionElementDeclClass;

const hkClass &hkxVertexDescription::ElementDecl::staticClass() {
    return hkxVertexDescriptionElementDeclClass;
}

const hkClass &hkxVertexDescription::staticClass() {
    return hkxVertexDescriptionClass;
}

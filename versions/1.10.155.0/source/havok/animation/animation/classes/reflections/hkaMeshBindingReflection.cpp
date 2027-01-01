#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/animation/animation/deform/skinning/hkameshbinding.h"

extern hkClass hkaMeshBindingClass;
extern hkClass hkaMeshBindingMappingClass;

const hkClass &hkaMeshBinding::Mapping::staticClass() {
    return hkaMeshBindingMappingClass;
}

const hkClass &hkaMeshBinding::staticClass() {
    return hkaMeshBindingClass;
}

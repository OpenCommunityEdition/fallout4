#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/shape/compound/collection/mesh/hkpmeshmaterial.h"

class hkpBSMaterial : public hkpMeshMaterial {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpBSMaterial);
    hkpBSMaterial(unsigned int, unsigned int);
    hkpBSMaterial() : uiMaterialCRC(0) {}
    unsigned int uiMaterialCRC;
};

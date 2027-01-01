#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hknpBSMaterial;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hknpBSMaterial : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpBSMaterial);
    static const hkClass &staticClass();
    hknpBSMaterial(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    hknpBSMaterial(unsigned int auiFilter, unsigned int auiMaterial);
    hknpBSMaterial();
    static const hkInternalClassMember Members[];
    unsigned int m_uiFilterInfo;
    unsigned int m_uiMaterialCRC;
};

struct hknpBSMaterialProperties : public hkReferencedObject {
    HK_DECLARE_CLASS_ALLOCATOR(hknpBSMaterialProperties);
    static const hkClass &staticClass();
    hknpBSMaterialProperties(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_MaterialA(flag) {}
    hknpBSMaterialProperties();
    static void postFinish(void *);
    virtual ~hknpBSMaterialProperties() {}
    static const hkInternalClassMember Members[];
    hkArray<hknpBSMaterial, hkContainerHeapAllocator> m_MaterialA;
};

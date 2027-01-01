#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hknpBSMaterial;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hknpBSMaterial : public hkReferencedObject {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpBSMaterial(hkFinishLoadedObjectFlag);
    hknpBSMaterial(unsigned int auiFilter, unsigned int auiMaterial);
    hknpBSMaterial();
    static const hkInternalClassMember Members[0];
    unsigned int m_uiFilterInfo;  // 0x10
    unsigned int m_uiMaterialCRC;  // 0x14
};

struct hknpBSMaterialProperties : public hkReferencedObject {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpBSMaterialProperties(hkFinishLoadedObjectFlag);
    hknpBSMaterialProperties();
    static void postFinish(void *);
    virtual ~hknpBSMaterialProperties();
    static const hkInternalClassMember Members[0];
    hkArray<hknpBSMaterial, hkContainerHeapAllocator> m_MaterialA;  // 0x10
};

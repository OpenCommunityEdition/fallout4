#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/internal/collide/mopp/machine/hkpmoppvirtualmachine.h"

class hkAabb;
class hkTransformf;
class hkVector4f;
class hkpMoppCode;
class hkpMoppPrimitiveInfo;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

struct __declspec(align(16)) hkpMoppObbVirtualMachineQuery {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpMoppObbVirtualMachineQuery);
    int m_xHi;
    int m_yHi;
    int m_zHi;
    int m_HiPadding;
    int m_xLo;
    int m_yLo;
    int m_zLo;
    int m_LoPadding;
    int m_offset_x;
    int m_offset_y;
    int m_offset_z;
    unsigned int m_primitiveOffset;
    int m_shift;
    unsigned int m_properties[1];
};

class hkpMoppObbVirtualMachine : public hkpMoppVirtualMachine {
public:
    typedef hkArray<hkpMoppPrimitiveInfo, hkContainerHeapAllocator> *hkpPrimitiveOutputArray;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpMoppObbVirtualMachine);
    hkpMoppObbVirtualMachine();
    ~hkpMoppObbVirtualMachine() {}
    void queryObb(const hkpMoppCode *, const hkTransformf &, const hkVector4f &, const float, hkArray<hkpMoppPrimitiveInfo, hkContainerHeapAllocator> *);
    void queryAabb(const hkpMoppCode *, const hkAabb &, hkArray<hkpMoppPrimitiveInfo, hkContainerHeapAllocator> *);
protected:
    void queryAabbOnTree(const hkpMoppObbVirtualMachineQuery *, const unsigned char *, int);
    void generateQueryFromNode(const hkVector4f &, const hkTransformf &, const float, hkpMoppObbVirtualMachineQuery &);
    void generateQueryFromAabb(const hkVector4f &, const hkVector4f &, hkpMoppObbVirtualMachineQuery &);
    __declspec(align(16)) int m_xHi;
    int m_yHi;
    int m_zHi;
    int m_HiPadding;
    int m_xLo;
    int m_yLo;
    int m_zLo;
    int m_LoPadding;
    hkPadSpu<const hkpMoppCode *> m_code;
    hkPadSpu<int> m_reindexingMask;
};

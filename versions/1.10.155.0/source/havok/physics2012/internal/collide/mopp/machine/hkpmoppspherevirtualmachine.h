#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/internal/collide/mopp/machine/hkpmoppvirtualmachine.h"

class hkSphere;
class hkpMoppCode;
class hkpMoppPrimitiveInfo;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hkpMoppSphereVirtualMachine : public hkpMoppVirtualMachine {
public:
    struct hkpMoppSphereVirtualMachineQuery {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpMoppSphereVirtualMachineQuery);
        __declspec(align(16)) int m_x;
        int m_y;
        int m_z;
        int m_radius;
        int m_offset_x;
        int m_offset_y;
        int m_offset_z;
        unsigned int m_primitiveOffset;
        int m_shift;
        unsigned int m_properties[1];
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpMoppSphereVirtualMachine);
    hkpMoppSphereVirtualMachine();
    ~hkpMoppSphereVirtualMachine();
    void querySphere(const hkpMoppCode *, const hkSphere &, hkArray<hkpMoppPrimitiveInfo, hkContainerHeapAllocator> *);
    void querySphereP4(const hkpMoppCode *, const hkSphere &, hkArray<hkpMoppPrimitiveInfo, hkContainerHeapAllocator> *);
protected:
    void querySphereOnTree(const hkpMoppSphereVirtualMachineQuery *, const unsigned char *);
    __declspec(align(16)) int m_x;
    int m_y;
    int m_z;
    int m_radius;
};

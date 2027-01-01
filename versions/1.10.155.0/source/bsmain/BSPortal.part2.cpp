#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x141ccb100
// BSPortalSharedNode::BSPortalSharedNode   bsportal.cpp:59
namespace f4m_141ccb110 {
// src: PC_PDB_2019 0x141ccb110
class BSLight;
class BSPortal;

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern void BSTArrayBase_ctor(BSTArrayBase*);

// The shared header provides the two array base layouts. Their constructors
// are exposed as address-named calls, so construct each subobject in order.
template<class T, class Allocator>
class BSTArray {
public:
    Allocator allocator;
    BSTArrayBase base;

    BSTArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

class NiNode {
public:
    explicit NiNode(unsigned int initialSize);
    virtual ~NiNode();

protected:
    unsigned char beforeFlags[0x100];
    uint64_t m_uFlags;
    unsigned char afterFlags[0x30];
};

class BSPortalSharedNode : public NiNode {
public:
    explicit BSPortalSharedNode(BSPortal* apPortal);
    virtual ~BSPortalSharedNode();

private:
    BSTArray<BSLight*, BSTArrayHeapAllocator> kLights;
    BSPortal* pPortal;
};

BSPortalSharedNode::BSPortalSharedNode(BSPortal* apPortal) : NiNode(0)
{
    m_uFlags |= 0x2800;
    pPortal = apPortal;
}
}   // namespace f4m_141ccb110

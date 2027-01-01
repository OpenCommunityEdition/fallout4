#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <atomic>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x141e00de0
// hclSimpleMeshBoneDeformOperator::hclSimpleMeshBoneDeformOperator   hclsimplemeshbonedeformoperator.h:101
namespace f4m_141e00df0 {
// The default constructor of hclSimpleMeshBoneDeformOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (17).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e00df0 {
    NameString_141e00df0() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141e00df0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclSimpleMeshBoneDeformOperator : public hclOperator {
public:
    hclSimpleMeshBoneDeformOperator();
    virtual ~hclSimpleMeshBoneDeformOperator();
};

hclSimpleMeshBoneDeformOperator::hclSimpleMeshBoneDeformOperator()
{
    type = 17;
}
}   // namespace f4m_141e00df0

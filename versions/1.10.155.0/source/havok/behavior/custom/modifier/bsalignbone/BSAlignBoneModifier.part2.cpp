#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x141f5b360
// BSAlignBoneModifier::BSAlignBoneModifier   bsalignbonemodifier.cpp:45
namespace f4m_141f5b370 {
class hkbVariableBindingSet;
class hkbNodeInternalStateInfo;

// src: reasoned name (Havok behavior node type id 0x7e passed to hkbNode::hkbNode)
enum hkbNodeType
{
    HKB_NODE_TYPE_BS_ALIGN_BONE_MODIFIER = 0x7e
};

// Havok behavior base classes (layouts only; hkbModifier is 0x58 bytes in the PDB).
class hkbBindable : public hkReferencedObject
{
public:
    virtual ~hkbBindable();

    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
public:
    hkbNode(hkbNodeType nodeType);
    virtual ~hkbNode();

    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkInt8 m_type;
    hkbNodeInternalStateInfo* m_nodeInfo;
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkbNodeType nodeType)
        : hkbNode(nodeType)
        , m_enable(true)
    {
    }

    hkBool m_enable;
};

// src: PC_PDB_2019 class layout (BSAlignBoneModifier, 0xe0 bytes)
class BSAlignBoneModifier : public hkbModifier
{
public:
    // src: reasoned name (enumerator values not in the PDB facts)
    enum CONTEXT
    {
        CONTEXT_0 = 0
    };

    BSAlignBoneModifier();

    hkEnum<CONTEXT, signed char> m_context;     // 0x58
    short m_boneIndex;                          // 0x5a
    hkStringPtr m_targetName;                   // 0x60
    hkBool m_rotation;                          // 0x68
    hkBool m_translation;                       // 0x69
    hkBool m_mirrored;                          // 0x6a
    short m_weaponBoneIndex;                    // 0x6c
    short m_weaponMirroredBoneIndex;            // 0x6e
    hkBool m_debugVisuals;                      // 0x70
    hkBool m_debugMode;                         // 0x71
    hkVector4f m_debugTargetLocation;           // 0x80
    hkQuaternionf m_debugTargetRotation;        // 0x90
    hkBool m_hasTarget;                         // 0xa0
    hkQsTransformf m_targetMS;                  // 0xb0
};

// src: PC_PDB_2019 0x141f5b370
BSAlignBoneModifier::BSAlignBoneModifier()
    : hkbModifier(HKB_NODE_TYPE_BS_ALIGN_BONE_MODIFIER)
    , m_context(CONTEXT_0)
    , m_boneIndex(-1)
    , m_rotation(true)
    , m_translation(true)
    , m_mirrored(false)
    , m_weaponBoneIndex(-1)
    , m_weaponMirroredBoneIndex(-1)
    , m_debugVisuals(false)
    , m_debugMode(false)
{
    // Q14: setAll(0.0f) rather than setZero() (setZero swaps xmm0/xmm1 with the identity loads)
    m_debugTargetLocation.setAll(0.0f);
    m_debugTargetRotation.setIdentity();
    // Q14: m_hasTarget set here, between the rotation and the transform, as the game stores it
    m_hasTarget = false;
    m_targetMS.setIdentity();
}
}   // namespace f4m_141f5b370

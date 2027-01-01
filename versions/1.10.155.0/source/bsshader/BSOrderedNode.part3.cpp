#include "f4_common.h"


// @f4 0x1428be870
// BSOrderedNode::IsEqual   bsorderednode.cpp:190
namespace f4m_1428be880 {
class NiObject
{
public:
    virtual ~NiObject();
    virtual bool IsEqual(NiObject* pkObject);
};

class NiNode : public NiObject
{
public:
    virtual bool IsEqual(NiObject* pkObject);
    char pad08[0x138];
};

class BSNiNode : public NiNode
{
};

class NiPoint3
{
public:
    bool operator==(const NiPoint3& kPt) const { return x == kPt.x && y == kPt.y && z == kPt.z; }
    float x, y, z;
};

class NiBound
{
public:
    bool operator==(const NiBound& kBound) const { return m_kCenter == kBound.m_kCenter && m_fRadius == kBound.m_fRadius; }
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class BSOrderedNode : public BSNiNode
{
public:
    virtual bool IsEqual(NiObject* pkObject);

    NiBound StaticBound;
    bool bHasStaticBound;
};

// src: PC_PDB_2019 0x1428be880
bool BSOrderedNode::IsEqual(NiObject* pkObject)
{
    bool bEqual = NiNode::IsEqual(pkObject);
    if (bEqual)
    {
        BSOrderedNode* pkNode = (BSOrderedNode*)pkObject;
        if (bHasStaticBound != pkNode->bHasStaticBound)
            bEqual = false;
        else if (bHasStaticBound)
            bEqual = StaticBound == pkNode->StaticBound;
        else
            bEqual = true;
    }
    return bEqual;
}
}   // namespace f4m_1428be880

// @f4 0x1428bea30
// BSOrderedNode::BSOrderedNode   bsorderednode.cpp:37
namespace f4m_1428bea40 {
class NiRTTI;
class NiTimeController;
class NiExtraData;
class NiCollisionObject;

// src: modding community
struct NiPoint3 {
    void Set(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
    }

    float x;
    float y;
    float z;
};

extern const NiPoint3 NiPoint3_ZERO;

// src: modding community
struct NiBound {
    NiBound() { SetDefault(); }

    void SetDefault()
    {
        center.Set(NiPoint3_ZERO);
        radius = 0.0f;
    }

    void Set(const NiPoint3& newCenter, float newRadius)
    {
        center = newCenter;
        radius = newRadius;
    }

    NiPoint3 center;
    float radius;
};

// src: modding community
struct NiTransform {
    float rotation[3][4];
    NiPoint3 translation;
    float scale;
};

namespace BSNiNode_ctor {

// src: modding community
class NiNode {
protected:
    NiNode(uint16_t childCapacity, bool initializeChildren);
    virtual const NiRTTI* GetRTTI() const;

    static void SetFixedBound(uint64_t& flags, bool enabled)
    {
        const uint64_t fixedBoundFlag = 0x2000;
        if (enabled) {
            flags |= fixedBoundFlag;
        } else {
            flags &= ~fixedBoundFlag;
        }
    }

    uint32_t referenceCount;
    const char* name;
    NiTimeController* controller;
    NiExtraData** extraData;
    uint16_t extraDataCount;
    uint16_t extraDataCapacity;
    NiNode* parent;
    NiTransform localTransform;
    NiTransform worldTransform;
    NiTransform previousWorldTransform;
    NiBound worldBound;
    uint64_t flags;
    NiCollisionObject* collisionObject;
    uint32_t updateState;

    struct ChildArray {
        const void* vtable;
        NiNode** entries;
        uint16_t capacity;
        uint16_t firstFreeEntry;
        uint16_t count;
        uint16_t growBy;
    } children;
    uint32_t childUpdateState;
};

}

// src: RTTI
class BSOrderedNode : public BSNiNode_ctor::NiNode {
public:
    BSOrderedNode(uint16_t childCapacity, const NiBound* bound);
    virtual const NiRTTI* GetRTTI() const;

private:
    NiBound alphaSortBound;
    bool staticBound;
};

// src: RTTI and initialization of the ordered node's sorting bound
BSOrderedNode::BSOrderedNode(uint16_t childCapacity, const NiBound* bound)
    : NiNode(childCapacity, true)
{
    if (bound) {
        alphaSortBound.Set(bound->center, bound->radius);
    } else {
        alphaSortBound.SetDefault();
    }

    staticBound = bound != 0;
    SetFixedBound(flags, staticBound && 0.0f != alphaSortBound.radius);
}
}   // namespace f4m_1428bea40

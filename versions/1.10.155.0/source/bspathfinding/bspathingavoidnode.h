#pragma once
#include "bsmain/bstarrayptr.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSPathingAvoidNode;
class BSPathingAvoidNodeArray;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class BSTArrayHeapAllocator;
class NiPoint3;

class BSPathingAvoidNode {
public:
    enum AVOID_NODE_TYPE {
        AVOID_NODE_SPHERE,
        AVOID_NODE_CYLINDER,
        AVOID_NODE_SPHERE_ACTOR,
        AVOID_NODE_SPHERE_TARGET,
        AVOID_NODE_SPHERE_THREAT,
        AVOID_NODE_SPHERE_OBSTACLE,
    };
    BSPathingAvoidNode(const BSPathingAvoidNode & aAvoidNode) {
        Point1.x = aAvoidNode.Point1.x;
        Point1.y = aAvoidNode.Point1.y;
        Point1.z = aAvoidNode.Point1.z;
        Point2.x = aAvoidNode.Point2.x;
        Point2.y = aAvoidNode.Point2.y;
        Point2.z = aAvoidNode.Point2.z;
        fRadius = aAvoidNode.fRadius;
        fCost = aAvoidNode.fCost;
        eType = aAvoidNode.eType;
    }
    BSPathingAvoidNode(const NiPoint3 & arPoint1, const NiPoint3 & arPoint2, float afRadius, float afCost) :
        Point1(arPoint1),
        Point2(arPoint2),
        fRadius(afRadius),
        fCost(afCost),
        eType(AVOID_NODE_CYLINDER) {
    }
    BSPathingAvoidNode(const NiPoint3 & arPoint1, float arPoint2, float afRadius, BSPathingAvoidNode::AVOID_NODE_TYPE afCost) :
        Point1(arPoint1),
        fRadius(arPoint2),
        fCost(afRadius),
        eType(afCost) {
    }
    BSPathingAvoidNode(const NiPoint3 & arPoint, float afRadius, float afCost) :
        Point1(arPoint),
        fRadius(afRadius),
        fCost(afCost),
        eType(AVOID_NODE_SPHERE) {
    }
    BSPathingAvoidNode() {}
    float GetCostForPoint(const NiPoint3 & arPoint) const;
    BSPathingAvoidNode::AVOID_NODE_TYPE GetType() const { return eType; }
    const NiPoint3 & GetPoint1() const { return Point1; }
    const NiPoint3 & GetPoint2() const { return Point2; }
    float GetRadius() const { return fRadius; }
    float GetCost() const { return fCost; }
    void Write(BSPathingStreamWrite & arStream) const;
    void Read(BSPathingStreamRead & arStream);
protected:
    NiPoint3 Point1;  // 0x0
    NiPoint3 Point2;  // 0xc
    float fRadius;  // 0x18
    float fCost;  // 0x1c
    BSPathingAvoidNode::AVOID_NODE_TYPE eType;  // 0x20
};

class BSPathingAvoidNodeArray : public BSTArrayRefCounted<BSPathingAvoidNode, BSTArrayHeapAllocator> {
public:
    float GetCostForPoint(const NiPoint3 & arPoint) const;
    float ComputeCenter(const NiPoint3 & arStartPoint, NiPoint3 & arCenter) const;
    BSPathingAvoidNodeArray * Clone() const;
};

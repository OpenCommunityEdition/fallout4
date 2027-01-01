#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/action/hclaction.h"

class hclClothInstance;
class hclSimClothInstance;
class hkFinishLoadedObjectFlag;

class hclClothPickingAction : public hclAction {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclClothPickingAction);
    hclClothPickingAction(hkFinishLoadedObjectFlag flag) : hclAction(flag) {}
    hclClothPickingAction();
    virtual void apply(hclSimClothInstance *, float, hkVector4f *) const;
    virtual hkBool isActive() const;
    void startDragging(int);
    void dragTo(const hkVector4f &);
    void stopDragging();
    void setStiffness(float);
    static void findClosestParticle(float, const hclClothInstance *, const hkVector4f &, int &, int &);
    static void findClosestParticle(float, const hclSimClothInstance *, const hkVector4f &, int &, float &);
protected:
    hkBool m_beingDragged;  // 0x10
    hkVector4f m_currentGoalPos;  // 0x20
    int m_particleIndex;  // 0x30
    float m_stiffness;  // 0x34
};

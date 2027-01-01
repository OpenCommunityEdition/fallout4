#pragma once
#include "gamebryo/corelibs/nimain/ninode.h"

class BSTempNode;
class BSTempNodeManager;
class NiRTTI;
class NiUpdateData;

class BSTempNodeManager : public NiNode {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    BSTempNodeManager() : NiNode(0) {}
    virtual ~BSTempNodeManager();
    virtual void UpdateDownwardPass(NiUpdateData &UpdateData, unsigned int uFlags);
    virtual void UpdateTransformAndBounds(NiUpdateData &UpdateData);
protected:
    float CalcDelta(float afTime);
    void RemoveExpired(float afTime);
public:
    static const NiRTTI ms_RTTI;
protected:
    float fPrevTime;
};

class BSTempNode : public NiNode {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    BSTempNode(float afTime) : NiNode(0), fTime(afTime) {}
    virtual ~BSTempNode();
    float QTime() { return fTime; }
    void SetTime(float afTime) {
        fTime = afTime;
        if (afTime < 0.0f)
            fTime = 0.0f;
    }
    bool UpdateTime(float afTime) {
        float fTime2 = fTime;
        fTime = fTime2 - afTime;
        if (fTime2 - afTime < 0.0f)
            fTime = 0.0f;
        return 0.0f == fTime;
    }
    static const NiRTTI ms_RTTI;
protected:
    float fTime;
};

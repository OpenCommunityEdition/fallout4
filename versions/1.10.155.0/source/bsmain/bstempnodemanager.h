#pragma once
#include "gamebryo/corelibs/nimain/ninode.h"

class BSTempNode;
class BSTempNodeManager;
class NiRTTI;
class NiUpdateData;

class BSTempNodeManager : public NiNode {
public:
    virtual const NiRTTI *GetRTTI() const;
    BSTempNodeManager();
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
    virtual const NiRTTI *GetRTTI() const;
    BSTempNode(float afTime);
    virtual ~BSTempNode();
    float QTime();
    void SetTime(float afTime);
    bool UpdateTime(float afTime);
    static const NiRTTI ms_RTTI;
protected:
    float fTime;
};

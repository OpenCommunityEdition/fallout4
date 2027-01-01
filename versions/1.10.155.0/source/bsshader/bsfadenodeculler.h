#pragma once
#include "gamebryo/corelibs/nimain/nicullingprocess.h"

class NiAVObject;
class NiCamera;
class NiRTTI;
class NiVisibleArray;

class BSFadeNodeCuller : public NiCullingProcess {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    BSFadeNodeCuller(NiVisibleArray * apVisSet) : NiCullingProcess(apVisSet) {}
    virtual void Process(NiAVObject * apCamera);
    virtual void Process(const NiCamera *, NiAVObject *, NiVisibleArray *);
    static const NiRTTI ms_RTTI;
};

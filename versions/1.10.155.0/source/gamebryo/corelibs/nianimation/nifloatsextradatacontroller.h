#pragma once
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nianimation/niextradatacontroller.h"

class NiBlendInterpolator;
class NiCloningProcess;
class NiFloatsExtraDataController;
class NiInterpolator;
class NiObject;
class NiRTTI;
class NiStream;
class NiUpdateData;

class NiFloatsExtraDataController : public NiExtraDataController {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiFloatsExtraDataController *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
protected:
    NiFloatsExtraDataController();
public:
    NiFloatsExtraDataController(const BSFixedString &kFloatsExtraDataName, int iFloatsExtraDataIndex);
    virtual ~NiFloatsExtraDataController();
    virtual void Update(NiUpdateData &UpdateData);
    int GetFloatsExtraDataIndex() const;
    void SetFloatsExtraDataIndex(int);
    virtual NiInterpolator *CreatePoseInterpolator(unsigned short usIndex);
    virtual void SynchronizePoseInterpolator(NiInterpolator *pkInterp, unsigned short usIndex);
    virtual NiBlendInterpolator *CreateBlendInterpolator(unsigned short usIndex, bool bManagerControlled, bool bAccumulateAnimations, float fWeightThreshold, unsigned char ucArraySize) const;
    virtual const char *GetCtlrID();
protected:
    virtual bool InterpolatorIsCorrectType(NiInterpolator *pkInterpolator, unsigned short usIndex) const;
#ifdef BETAVERSION
public:
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
protected:
#endif
public:
    static const NiRTTI ms_RTTI;
protected:
    int m_iFloatsExtraDataIndex;
    BSFixedString m_kCtlrID;
};

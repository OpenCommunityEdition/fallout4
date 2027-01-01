#pragma once
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nianimation/niinterpcontroller.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSFixedString;
class NiCloningProcess;
class NiInterpolator;
class NiObject;
class NiObjectNET;
class NiRTTI;
class NiSingleInterpController;
class NiStream;

class NiSingleInterpController : public NiInterpController {
protected:
    virtual bool InterpTargetIsCorrectType(NiObjectNET *) const = 0;
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    void CopyMembers(NiSingleInterpController *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    virtual unsigned short GetInterpolatorCount() const;
    virtual const char *GetInterpolatorID(unsigned short usIndex);
    virtual unsigned short GetInterpolatorIndex(const char *pcID) const;
    virtual unsigned short GetInterpolatorIndexFx(const BSFixedString &arName) const;
    virtual NiInterpolator *GetInterpolator(unsigned short usIndex) const;
    virtual void SetInterpolator(NiInterpolator *pkInterpolator, unsigned short usIndex);
    virtual void ResetTimeExtrema();
    virtual void GuaranteeTimeRange(float fStartTime, float fEndTime);
    virtual void ProcessClone(NiCloningProcess &kCloning);
protected:
    NiSingleInterpController();
    virtual bool TargetIsRequiredType() const;
#ifdef BETAVERSION
public:
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
protected:
#endif
public:
    static const NiRTTI ms_RTTI;
protected:
    NiPointer<NiInterpolator> m_spInterpolator;
};

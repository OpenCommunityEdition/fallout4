#pragma once
#include "gamebryo/corelibs/nianimation/nisingleinterpcontroller.h"

class NiBlendInterpolator;
class NiCloningProcess;
class NiColorA;
class NiColorInterpController;
class NiInterpolator;
class NiObject;
class NiRTTI;
class NiStream;

class NiColorInterpController : public NiSingleInterpController {
public:
    virtual NiInterpolator *GetPoseInterpolator(unsigned short);
protected:
    virtual void GetTargetColorValue(NiColorA &) = 0;
public:
    virtual const NiRTTI *GetRTTI() const;
    void CopyMembers(NiColorInterpController *, NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual bool RegisterStreamables(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    virtual void SynchronizePoseInterpolator(NiInterpolator *, unsigned short);
    virtual NiBlendInterpolator *CreateBlendInterpolator(unsigned short, bool, bool, float, unsigned char) const;
protected:
    NiColorInterpController();
    virtual bool InterpolatorIsCorrectType(NiInterpolator *, unsigned short) const;
#ifdef BETAVERSION
public:
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
protected:
#endif
public:
    static const NiRTTI ms_RTTI;
};

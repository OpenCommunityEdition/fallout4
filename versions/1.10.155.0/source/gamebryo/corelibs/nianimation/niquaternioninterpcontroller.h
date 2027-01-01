#pragma once
#include "gamebryo/corelibs/nianimation/nisingleinterpcontroller.h"

class NiBlendInterpolator;
class NiCloningProcess;
class NiInterpolator;
class NiObject;
class NiQuaternion;
class NiQuaternionInterpController;
class NiRTTI;
class NiStream;

class NiQuaternionInterpController : public NiSingleInterpController {
protected:
    virtual void GetTargetQuaternionValue(NiQuaternion &) = 0;
public:
    virtual const NiRTTI *GetRTTI() const;
    void CopyMembers(NiQuaternionInterpController *, NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual bool RegisterStreamables(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    virtual NiInterpolator *CreatePoseInterpolator(unsigned short);
    virtual void SynchronizePoseInterpolator(NiInterpolator *, unsigned short);
    virtual NiBlendInterpolator *CreateBlendInterpolator(unsigned short, bool, bool, float, unsigned char) const;
protected:
    NiQuaternionInterpController();
    virtual bool InterpolatorIsCorrectType(NiInterpolator *, unsigned short) const;
#ifdef BETAVERSION
public:
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
protected:
#endif
public:
    static const NiRTTI ms_RTTI;
};

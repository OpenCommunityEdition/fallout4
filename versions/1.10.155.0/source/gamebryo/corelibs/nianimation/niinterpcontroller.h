#pragma once
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

class BSFixedString;
class NiAVObject;
class NiBlendInterpolator;
class NiCloningProcess;
class NiInterpController;
class NiInterpolator;
class NiObject;
class NiRTTI;
class NiStream;
class NiUpdateData;

class NiInterpController : public NiTimeController {
public:
    virtual unsigned short GetInterpolatorCount() const = 0;
    virtual const char *GetInterpolatorID(unsigned short) = 0;
    virtual unsigned short GetInterpolatorIndex(const char *) const = 0;
    virtual unsigned short GetInterpolatorIndexFx(const BSFixedString &) const = 0;
    virtual NiInterpolator *GetInterpolator(unsigned short) const = 0;
    virtual void SetInterpolator(NiInterpolator *, unsigned short) = 0;
    virtual void ResetTimeExtrema();
    virtual const char *GetCtlrID();
    virtual NiInterpolator *CreatePoseInterpolator(unsigned short) = 0;
    virtual void SynchronizePoseInterpolator(NiInterpolator *, unsigned short) = 0;
    virtual NiBlendInterpolator *CreateBlendInterpolator(unsigned short, bool, bool, float, unsigned char) const = 0;
    virtual void GuaranteeTimeRange(float, float) = 0;
protected:
    virtual bool InterpolatorIsCorrectType(NiInterpolator *, unsigned short) const = 0;
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    void CopyMembers(NiInterpController *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    virtual void Update(NiUpdateData &) = 0;
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    bool GetManagerControlled() const;
    void SetManagerControlled(bool bManagerControlled);
    static void GuaranteeTimeRange(NiAVObject *pkObject, float fStartTime, float fEndTime);
protected:
    NiInterpController();
public:
    static const NiRTTI ms_RTTI;
    static const unsigned short INVALID_INDEX;
    static const float INVALID_TIME;

protected:
    enum {
        MANAGER_CONTROLLED_MASK = 0x20,
    };
};

#include "gamebryo/corelibs/nianimation/niinterpcontroller.inl"

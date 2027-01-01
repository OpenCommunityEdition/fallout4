#pragma once
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class NiBSplineBasisData;
class NiBSplineData;
class NiBSplineInterpolator;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;

class NiBSplineInterpolator : public NiInterpolator {
public:
    virtual unsigned short GetChannelCount() const = 0;
    virtual unsigned int GetControlPointCount(unsigned short usChannel) const;
    virtual unsigned int GetDimension(unsigned short) const = 0;
    virtual unsigned int GetDegree(unsigned short) const = 0;
    virtual bool GetChannelPosed(unsigned short) const = 0;
    virtual bool UsesCompressedControlPoints() const;
    virtual unsigned int GetAllocatedSize(unsigned short usChannel) const;
    virtual unsigned int GetControlHandle(unsigned short) const = 0;
    virtual void SetControlHandle(unsigned int, unsigned short) = 0;
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    void CopyMembers(NiBSplineInterpolator *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkOther);
    virtual ~NiBSplineInterpolator();
    virtual void Collapse();
    NiBSplineData *GetData() const;
    void SetData(NiBSplineData *pkData, NiBSplineBasisData *pkBasisData);
    NiBSplineBasisData *GetBasisData() const;
    void SetTimeRange(float fStart, float fEnd);
    virtual void GuaranteeTimeRange(float, float);
    virtual NiInterpolator *GetSequenceInterpolator(float, float);
protected:
    NiBSplineInterpolator(NiBSplineData *pkData, NiBSplineBasisData *pkBasisData);
private:
    virtual void GetActiveTimeRangeImpl(float &arBegin, float &arEnd) const;
#ifdef BETAVERSION
public:
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
private:
#endif
public:
    static const NiRTTI ms_RTTI;
protected:
    float m_fStartTime;
    float m_fEndTime;
    NiPointer<NiBSplineData> m_spData;
    NiPointer<NiBSplineBasisData> m_spBasisData;
};

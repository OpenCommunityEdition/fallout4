#pragma once
#include "gamebryo/corelibs/nimain/niobject.h"

class NiBSplineBasisData;
class NiRTTI;
class NiStream;

class NiBSplineData : public NiObject {
public:
    typedef unsigned int Handle;
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &stream);
    virtual bool RegisterStreamables(NiStream &stream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
    NiBSplineData();
    virtual ~NiBSplineData();
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    unsigned int InsertControlPoints(const float *pafControlPoints, unsigned int uiCount, unsigned int uiDimension);
    unsigned int InsertAndCompactControlPoints(const float *pafControlPoints, unsigned int uiCount, unsigned int uiDimension, float &fOffset, float &fHalfRange);
    const float *GetControlPoint(unsigned int kHandle, unsigned int uiIndex, unsigned int uiDimension) const;
    const short *GetCompactControlPoint(unsigned int kHandle, unsigned int uiIndex, unsigned int uiDimension) const;
    void GetValueDegree3(float fTime, float *afPos, unsigned int uiDimension, NiBSplineBasisData *pkBasisData, unsigned int kControlPointHandle) const;
    void GetCompactedValueDegree3(float fTime, float *afPos, unsigned int uiDimension, NiBSplineBasisData *pkBasisData, unsigned int kControlPointHandle, float fOffset, float fHalfRange) const;
    static const NiRTTI ms_RTTI;
protected:
    float *m_pafControlPoints;
    short *m_pasCompactControlPoints;
    unsigned int m_uiControlPointCount;
    unsigned int m_uiCompactControlPointCount;
};

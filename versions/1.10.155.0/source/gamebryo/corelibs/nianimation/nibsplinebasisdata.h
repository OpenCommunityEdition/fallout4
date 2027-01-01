#pragma once
#include "gamebryo/corelibs/nianimation/nibsplinebasis.h"
#include "gamebryo/corelibs/nimain/niobject.h"

class NiBSplineBasisData;
class NiCloningProcess;
class NiRTTI;
class NiStream;

class NiBSplineBasisData : public NiObject {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &stream);
    virtual bool RegisterStreamables(NiStream &stream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiBSplineBasisData *pkDest, NiCloningProcess &kCloning);
    NiBSplineBasisData();
    virtual ~NiBSplineBasisData();
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    void SetBasis(const NiBSplineBasis<float, 3> *pkBasisDegree3);
    NiBSplineBasis<float, 3> &GetDegree3Basis();
    static const NiRTTI ms_RTTI;
protected:
    NiBSplineBasis<float, 3> m_kBasisDegree3;
};

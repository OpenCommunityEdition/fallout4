#pragma once
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSFixedString;
class BSNonUniformScaleExtraData;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;

class BSNonUniformScaleExtraData : public NiExtraData {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(BSNonUniformScaleExtraData *pDest, NiCloningProcess &arCloneData);
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *apObject);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
#endif
    static NiObject *CreateObject();
    BSNonUniformScaleExtraData(const NiPoint3 &);
    BSNonUniformScaleExtraData() {
        Scale.x = NiPoint3::UNIT_ALL.x;
        Scale.y = NiPoint3::UNIT_ALL.y;
        Scale.z = NiPoint3::UNIT_ALL.z;
        SetName(TagS);
    }
    virtual ~BSNonUniformScaleExtraData() {}
    static const BSFixedString & QTag() { return TagS; }
    float QXScale() const;
    float QYScale() const;
    float QZScale() const;
protected:
    void Init();
public:
    static const NiRTTI ms_RTTI;
protected:
    static const BSFixedString TagS;
    NiPoint3 Scale;
};

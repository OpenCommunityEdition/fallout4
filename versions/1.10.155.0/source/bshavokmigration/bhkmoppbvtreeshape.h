#pragma once
#include "bshavokmigration/bhkbvtreeshape.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class bhkSerializable;
class bhkShapeCollection;
class hkSerializableCinfo;
class hkpMoppBvTreeShape;
class hkpMoppCode;
class hkpShape;
template <class T> class NiTPrimitiveArray;

struct hkMoppBvTreeShapeCinfo : public hkBvTreeShapeCinfo {
    hkMoppBvTreeShapeCinfo();
    void WriteCInfo(NiStream &arStream) const;
    const hkpMoppCode *m_code;
    float fScale;
};

class bhkMoppBvTreeShape : public bhkBvTreeShape {
public:
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    static NiObject *CreateObject();
    virtual const NiRTTI *GetRTTI() const;
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    bhkMoppBvTreeShape(const hkMoppBvTreeShapeCinfo &);
    bhkMoppBvTreeShape(bhkShapeCollection *apShape, bool abEnableChunkSubDivision);
    bhkMoppBvTreeShape();
    virtual ~bhkMoppBvTreeShape();
    hkpMoppBvTreeShape *Gethk() const;
    hkpMoppBvTreeShape *operator*() const;
    hkMoppBvTreeShapeCinfo &GetCinfo();
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    virtual void CopyMembers(bhkSerializable *apDest, NiCloningProcess &arCloneData);
    virtual hkSerializableCinfo &CreateCinfo(bool &arCreated);
    virtual void KillCinfo(bool abCreated);
    void Init(bhkShapeCollection *apShapeCollection, bool abEnableChunkSubDivision);
    virtual void Init(const hkSerializableCinfo &arInfo);
    virtual unsigned int QCinfoSize() const;
    virtual int LoadCInfo(NiStream &arStream);
    virtual bool WriteCInfo(NiStream &arStream);
    const hkpMoppCode *GethkpMoppCode();
    const hkpMoppCode *GetOriginalhkpMoppCode();
    static bhkMoppBvTreeShape *Getbhk(const hkpShape *);
protected:
    virtual void PostInit(const hkSerializableCinfo &arInfo);
    void CopyCinfo(hkMoppBvTreeShapeCinfo &arInfo);
public:
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};

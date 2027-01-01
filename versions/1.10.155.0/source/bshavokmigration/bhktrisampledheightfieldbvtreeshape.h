#pragma once
#include "bshavokmigration/bhkbvtreeshape.h"
#include "bshavokmigration/hkbsheightfieldshape.h"
#include "havok/physics2012/collide/shape/heightfield/trisampledheightfield/hkptrisampledheightfieldbvtreeshape.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class bhkSerializable;
class hkSerializableCinfo;
class hkpShape;
template <class T> class NiTPrimitiveArray;

struct hkTriSampledHeightFieldBvTreeShapeCinfo : public hkBvTreeShapeCinfo, public hkBSHeightFieldShapeCinfo {
    hkTriSampledHeightFieldBvTreeShapeCinfo(bool);
    void WriteCInfo(NiStream &) const;
    bool bCreateWeldingData;
};

class bhkTriSampledHeightFieldBvTreeShape : public bhkBvTreeShape {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *);
    bhkTriSampledHeightFieldBvTreeShape(const hkTriSampledHeightFieldBvTreeShapeCinfo &);
    bhkTriSampledHeightFieldBvTreeShape();
    virtual ~bhkTriSampledHeightFieldBvTreeShape();
    hkpTriSampledHeightFieldBvTreeShape *Gethk() const { return static_cast<hkpTriSampledHeightFieldBvTreeShape *>(phkObject); }
    hkpTriSampledHeightFieldBvTreeShape *operator*() const { return Gethk(); }
    hkTriSampledHeightFieldBvTreeShapeCinfo &GetCinfo() {
        bool bc;
        return static_cast<hkTriSampledHeightFieldBvTreeShapeCinfo &>(CreateCinfo(bc));
    }
    virtual NiObject *CreateClone(NiCloningProcess &);
    virtual void CopyMembers(bhkSerializable *, NiCloningProcess &);
    virtual hkSerializableCinfo &CreateCinfo(bool &);
    virtual void KillCinfo(bool);
    virtual void Init(const hkSerializableCinfo &);
    virtual unsigned int QCinfoSize() const { return sizeof(hkTriSampledHeightFieldBvTreeShapeCinfo); }
    virtual void LoadBinary(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool WriteCInfo(NiStream &);
    static bhkTriSampledHeightFieldBvTreeShape *Getbhk(const hkpShape *);
protected:
    void CopyCinfo(hkTriSampledHeightFieldBvTreeShapeCinfo &);
public:
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};

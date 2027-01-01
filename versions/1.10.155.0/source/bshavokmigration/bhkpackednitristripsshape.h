#pragma once
#include "bshavokmigration/bhkshapecollection.h"
#include "bshavokmigration/hkpackednitristripsshape.h"

class NiCloningProcess;
class NiColor;
class NiNode;
class NiObject;
class NiPoint3;
class NiRTTI;
class NiStream;
class bhkSerializable;
class hkNiTriStripsShapeCinfo;
class hkSerializableCinfo;
class hkpShape;
template <class T> class NiTPrimitiveArray;

class bhkPackedNiTriStripsShape : public bhkShapeCollection {
public:
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *apObject);
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    bhkPackedNiTriStripsShape(const hkNiTriStripsShapeCinfo &);
    bhkPackedNiTriStripsShape(const hkPackedNiTriStripsShapeCinfo &);
    bhkPackedNiTriStripsShape() { ++iCount; }
    virtual ~bhkPackedNiTriStripsShape();
    hkPackedNiTriStripsShape *Gethk() const { return static_cast<hkPackedNiTriStripsShape *>(phkObject); }
    hkPackedNiTriStripsShape *operator*() const { return Gethk(); }
    hkPackedNiTriStripsShapeCinfo &GetCinfo() {
        bool bc;
        return static_cast<hkPackedNiTriStripsShapeCinfo &>(CreateCinfo(bc));
    }
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    virtual void CopyMembers(bhkSerializable *apDest, NiCloningProcess &arCloneData);
    virtual hkSerializableCinfo &CreateCinfo(bool &arCreated);
    void Init(const hkNiTriStripsShapeCinfo &arInfo);
    virtual void Init(const hkSerializableCinfo &arInfo);
    virtual unsigned int QCinfoSize() const { return sizeof(hkPackedNiTriStripsShapeCinfo); }
    virtual int LoadCInfo(NiStream &arStream);
    virtual void KillCinfo(bool abCreated);
    virtual bool WriteCInfo(NiStream &arStream);
    virtual void BuildDisplayGeometry(NiNode *apNode, const NiColor &arDefColor);
    virtual bool CanShare(NiCloningProcess &arCloneData) const;
    virtual unsigned int QSubMaterial(unsigned int aiKey) const;
    void SetRadius(float);
    float GetRadius();
    void SetScale(const NiPoint3 &);
    void SetScale(float);
    float GetScale();
    static bhkPackedNiTriStripsShape *Getbhk(const hkpShape *);
    void ConvertToCompressed();
    void ConvertToUncompressed();
protected:
    void CopyCinfo(hkPackedNiTriStripsShapeCinfo &arInfo);
public:
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};

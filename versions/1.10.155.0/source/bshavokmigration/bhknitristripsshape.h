#pragma once
#include "bshavokmigration/bhkshapecollection.h"
#include "bshavokmigration/hknitristripsshape.h"

class NiAVObject;
class NiCloningProcess;
class NiColor;
class NiNode;
class NiObject;
class NiPoint3;
class NiRTTI;
class NiStream;
class NiTriShape;
class NiTriStrips;
class NiTriStripsData;
class bhkSerializable;
class hkSerializableCinfo;
class hkpShape;
template <class T> class NiTPrimitiveArray;

class bhkNiTriStripsShape : public bhkShapeCollection {
public:
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *apObject);
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    bhkNiTriStripsShape(const hkNiTriStripsShapeCinfo &);
    bhkNiTriStripsShape(NiAVObject *, int);
    bhkNiTriStripsShape() { ++iCount; }
    virtual ~bhkNiTriStripsShape();
    hkNiTriStripsShape *Gethk() const { return static_cast<hkNiTriStripsShape *>(phkObject); }
    hkNiTriStripsShape *operator*() const { return Gethk(); }
    hkNiTriStripsShapeCinfo &GetCinfo() {
        bool bc;
        return static_cast<hkNiTriStripsShapeCinfo &>(CreateCinfo(bc));
    }
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    virtual void CopyMembers(bhkSerializable *apDest, NiCloningProcess &arCloneData);
    virtual hkSerializableCinfo &CreateCinfo(bool &arCreated);
    virtual void Init(const hkSerializableCinfo &arInfo);
    virtual unsigned int QCinfoSize() const { return sizeof(hkNiTriStripsShapeCinfo); }
    virtual int LoadCInfo(NiStream &arStream);
    virtual void KillCinfo(bool abCreated);
    virtual bool WriteCInfo(NiStream &arStream);
    virtual void BuildDisplayGeometry(NiNode *apNode, const NiColor &arDefColor);
    virtual bool CanShare(NiCloningProcess &arCloneData) const;
    virtual unsigned int QSubMaterial(unsigned int aiKey) const;
    int GetNumSubparts() const;
    hkNiTriStripsData &GetSubpartAt(int aiAt) const;
    const hkNiTriStripsData &GetSubpart(unsigned int aiKey) const;
    void AddSubpart(const hkNiTriStripsData &arPart) {
        if (phkObject)
            static_cast<hkNiTriStripsShape *>(phkObject)->addSubpart(arPart);
    }
    void SetRadius(float);
    float GetRadius() const;
    void SetScale(const NiPoint3 &);
    void SetScale(float);
    float GetScale() const;
    void Add(NiTriStrips *apShape, int aiFilter);
    void Add(NiTriStripsData *apShape, int aiFilter);
    void Add(NiTriShape *apShape, int aiFilter);
    bool Add(NiAVObject *apShape, int aiFilter);
    static bhkNiTriStripsShape *Getbhk(const hkpShape *);
protected:
    void CopyCinfo(hkNiTriStripsShapeCinfo &arInfo);
public:
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
protected:
    static hkNiTriStripsData EmptySubpart;
};

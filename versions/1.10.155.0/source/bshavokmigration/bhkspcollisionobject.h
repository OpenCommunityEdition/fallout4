#pragma once
#include "bshavokmigration/bhkpcollisionobject.h"

class NiAVObject;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class bhkShapePhantom;
class hkpPhantom;
template <class T> class NiTPrimitiveArray;

class bhkSPCollisionObject : public bhkPCollisionObject {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    void CopyMembers(bhkSPCollisionObject *apDest, NiCloningProcess &arCloneData);
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    static NiObject *CreateObject();
    bhkSPCollisionObject(NiAVObject *);
    bhkSPCollisionObject() {}
    bhkShapePhantom *GetPhantom();
    virtual void hktoNiTransform();
    virtual void NitohkTransform();
    virtual void AddViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    static bhkSPCollisionObject *Getbhk(const hkpPhantom *);
    static bhkSPCollisionObject *GetbhkSPCollisionObject(NiAVObject *);
    static const NiRTTI ms_RTTI;
};

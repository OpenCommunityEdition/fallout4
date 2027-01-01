#pragma once
#include "gamebryo/corelibs/nimain/niobject.h"

class NiAVObject;
class NiCloningProcess;
class NiCollisionObject;
class NiRTTI;
class NiStream;
class NiUpdateData;

class NiCollisionObject : public NiObject {
public:
    struct OldNifInit {
        NiAVObject *m_pkAVObject;
        NiStream *m_pkStream;
        bool m_bABV;
        unsigned short m_usProgagationBits;
    };
    virtual void SetSceneGraphObject(NiAVObject *pkSceneObject);
    virtual void UpdateWorldData(NiUpdateData &) = 0;
    virtual void Initialize(void *) {}
    virtual void Convert(unsigned int, void *) {}
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    void CopyMembers(NiCollisionObject *pDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
protected:
    NiCollisionObject();
public:
    NiCollisionObject(NiAVObject *pkSceneObject);
    virtual ~NiCollisionObject() = 0;
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
    virtual void AddViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    NiAVObject *GetSceneGraphObject() const { return m_pkSceneObject; }
    static const NiRTTI ms_RTTI;
protected:
    NiAVObject *m_pkSceneObject;
};

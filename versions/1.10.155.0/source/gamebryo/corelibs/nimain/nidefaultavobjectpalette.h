#pragma once
#include "bssystem/bsfixedstring.h"
#include "bscore/bsthashmap.h"
#include "gamebryo/corelibs/nimain/niavobjectpalette.h"

class BSFixedString;
class NiAVObject;
class NiCloningProcess;
class NiDefaultAVObjectPalette;
class NiObject;
class NiRTTI;
class NiStream;
template <class T, class U> struct BSTDefaultScatterTable;

class NiDefaultAVObjectPalette : public NiAVObjectPalette {
public:
    typedef BSTHashMap<BSFixedString, NiAVObject *, BSTDefaultScatterTable> MapType;
    virtual void SetScene(NiAVObject *pkScene);
    virtual NiAVObject *GetScene();
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiDefaultAVObjectPalette *pDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &stream);
    virtual void LinkObject(NiStream &stream);
    virtual bool RegisterStreamables(NiStream &stream);
    virtual void SaveBinary(NiStream &stream);
    virtual bool IsEqual(NiObject *pObject);
    static NiObject *CreateObject();
    NiDefaultAVObjectPalette(NiAVObject *pkScene, unsigned int uiHashSize);
    virtual ~NiDefaultAVObjectPalette() {}
    virtual NiAVObject *GetAVObject(const BSFixedString &arName);
    virtual void SetAVObject(const BSFixedString &arName, NiAVObject *pkObj);
    virtual void ProcessClone(NiCloningProcess &kCloning);
    virtual void ResetAndFillFromScenegraph();
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    unsigned int GetObjectCount();
    static const NiRTTI ms_RTTI;
protected:
    BSTHashMap<BSFixedString, NiAVObject *, BSTDefaultScatterTable> m_kHash;
    NiAVObject *m_pkScene;
};

#include "gamebryo/corelibs/nimain/nidefaultavobjectpalette.inl"

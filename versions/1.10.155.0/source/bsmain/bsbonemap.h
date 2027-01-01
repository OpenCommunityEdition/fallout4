#pragma once
#include "bscore/bsthashmap.h"
#include "gamebryo/corelibs/nimain/niextradata.h"

class BSBoneMap;
class BSFixedString;
class NiAVObject;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
template <class T, class U> struct BSTDefaultScatterTable;

class BSBoneMap : public NiExtraData {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    void CopyMembers(BSBoneMap *pDest, NiCloningProcess &arCloneData);
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *apObject);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
#endif
    static NiObject *CreateObject();
    BSBoneMap(NiAVObject *ap3D);
    BSBoneMap();
    virtual ~BSBoneMap();
    bool GetBone(const BSFixedString &arBoneName, NiAVObject *&arpBone) const;
    bool RemoveBone(const BSFixedString &arBoneName);
    void AddBone(NiAVObject *ap3D);
    void RefreshMap(NiAVObject *ap3D);
    static void Create(NiAVObject *ap3D);
    static const BSFixedString &QTag() { return TagS; }
protected:
    void CreateBoneMap(NiAVObject *ap3D);
public:
    static const NiRTTI ms_RTTI;
protected:
    static const BSFixedString TagS;
    BSTHashMap<BSFixedString, NiAVObject *, BSTDefaultScatterTable> mBoneNames;
};

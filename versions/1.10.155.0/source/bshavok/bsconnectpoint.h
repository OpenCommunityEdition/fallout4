#pragma once
#include "bscore/bstarray.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"

class BSFixedString;
class BSTArrayHeapAllocator;
class NiAVObject;
class NiCloningProcess;
class NiNode;
class NiObject;
class NiRTTI;
class NiStream;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSConnectPoint { class ChildOrigin; class Children; class ConnectPointName; class Parent; class Parents; struct ConnectData; }

namespace BSConnectPoint {

struct ConnectData {
    ConnectData() : pParent(0), pChild(0), pSuffix(0), uiSourceFormID(0), bRec(false) {}
    NiNode *pParent;
    NiNode *pChild;
    const char *pSuffix;
    unsigned int uiSourceFormID;
    bool bRec;
};

class Children : public NiExtraData {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(BSConnectPoint::Children *, NiCloningProcess &);
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *apObject);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
#endif
    static NiObject *CreateObject();
    Children(unsigned int auiPoints, const BSFixedString *apArray);
    Children() : NiExtraData(TagS), bSkinned(false) {}
    void Add(const BSFixedString &);
    unsigned int QNumPoints() const { return ChildA.QSize(); }
    const BSFixedString QChild(unsigned int) const;
    static const BSFixedString &Tag() { return TagS; }
    static BSConnectPoint::Children *FindWritable(const NiAVObject *apObject) {
        return apObject ? static_cast<Children *>(apObject->GetExtraData(TagS)) : nullptr;
    }
    static const BSConnectPoint::Children *Find(const NiAVObject *apObject) {
        return apObject ? static_cast<const Children *>(apObject->GetExtraData(TagS)) : nullptr;
    }
    void SetSkinned(bool abTF) { bSkinned = abTF; }
    bool QSkinned() const { return bSkinned; }
    virtual bool KeepForExport() const { return true; }
    static const NiRTTI ms_RTTI;
protected:
    static const BSFixedString TagS;
    BSTArray<BSFixedString, BSTArrayHeapAllocator> ChildA;
    bool bSkinned;
#ifdef BETAVERSION
public:
    void CheckSkin(NiAVObject *apObject);
#endif
};

class Parent : public BSIntrusiveRefCounted {
public:
    Parent(const BSConnectPoint::Parent &arSource);
    Parent();
    void SaveBinary(NiStream &arStream) const;
    void LoadBinary(NiStream &arStream);
    bool RegisterStreamables(NiStream &);
    void LinkObject(NiStream &arStream);
    void SetParent(const BSFixedString &arName) { ParentName = arName; }
    const BSFixedString &QParent() const { return ParentName; }
    NiNode *FindOrCreateNode(NiNode *apRoot, const char *apSuffix, NiNode *apAltSearchRoot, void (*aAttachFunc)(NiAVObject *, NiNode *)) const;
    NiNode *FindParent(NiNode *apRoot, const char *apSuffix, NiNode *apAltSearchRoot) const;
    const char *GetBaseName(BSFixedString &) const;
    void ConnectChild(const BSConnectPoint::ConnectData &arData, bool abSkinned) const;
    void SetName(const BSFixedString &arName) { Name = arName; }
    void SetRot(const NiQuaternion &arRot) {
        Rot.m_fW = arRot.m_fW;
        Rot.m_fX = arRot.m_fX;
        Rot.m_fY = arRot.m_fY;
        Rot.m_fZ = arRot.m_fZ;
    }
    void SetPos(const NiPoint3 &arPos) {
        Pos.x = arPos.x;
        Pos.y = arPos.y;
        Pos.z = arPos.z;
    }
    void SetScale(float afScale) { fScale = afScale; }
    const BSFixedString &QName() const { return Name; }
    const NiQuaternion &QRot() const { return Rot; }
    const NiPoint3 &QPos() const { return Pos; }
    float QScale() const { return fScale; }
private:
    const BSConnectPoint::Parent &operator=(const BSConnectPoint::Parent &);
    BSFixedString ParentName;
    BSFixedString Name;
    NiQuaternion Rot;
    NiPoint3 Pos;
    float fScale;
#ifdef BETAVERSION
public:
    void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings) const;
#endif
};

class Parents : public NiExtraData {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(BSConnectPoint::Parents *, NiCloningProcess &);
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *apObject);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
#endif
    static NiObject *CreateObject();
    Parents(unsigned int auiParents, const BSConnectPoint::Parent *apArray);
    Parents();
    void Add(const BSConnectPoint::Parents &arAddParents);
    void Add(BSConnectPoint::Parent *arAddParents);
    unsigned int QNumParents() const { return pParentA.QSize(); }
    const BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> &&QParent(unsigned int auiIndex) const;
    BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> FindMatch(const BSConnectPoint::ConnectPointName &arName) const;
    BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> FindMatch(const BSFixedString &arName, const char *apSuffix) const;
    static const BSFixedString &Tag() { return TagS; }
    static BSConnectPoint::Parents *FindWritable(const NiAVObject *apObject) {
        return apObject ? static_cast<Parents *>(apObject->GetExtraData(TagS)) : nullptr;
    }
    static const BSConnectPoint::Parents *Find(const NiAVObject *apObject) {
        return apObject ? static_cast<const Parents *>(apObject->GetExtraData(TagS)) : nullptr;
    }
    template <class Functor>
    void ForEach(const Functor &arFunctor) const {
        pParentA.ForEach(arFunctor);
    }
    virtual bool KeepForExport() const { return true; }
    static const NiRTTI ms_RTTI;
protected:
    static const BSFixedString TagS;
    BSTArray<BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> pParentA;
};

class ChildOrigin : public NiExtraData {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
#endif
    void CopyMembers(BSConnectPoint::ChildOrigin *, NiCloningProcess &);
    ChildOrigin() : NiExtraData(TagS), WeakOrigin(true), pOrigin(0), uiID(0), cIndex(0), bKeptBones(false) {}
    virtual ~ChildOrigin() { DecOrigin(pOrigin, WeakOrigin); }
    void SetOrigin(NiNode *apOrigin, bool aWeak);
    void SetID(unsigned int auiID) { uiID = auiID; }
    void SetIndex(unsigned char acIndex) { cIndex = acIndex; }
    void SetKeptBones(bool abKeptBones) { bKeptBones = abKeptBones; }
    NiNode *QOrigin() const { return pOrigin; }
    unsigned int QID() const { return uiID; }
    unsigned char QIndex() const { return cIndex; }
    bool QKeptBones() const { return bKeptBones; }
    static const BSFixedString &Tag() { return TagS; }
    static const BSConnectPoint::ChildOrigin *Find(const NiAVObject *apObject) {
        return apObject ? static_cast<const ChildOrigin *>(apObject->GetExtraData(TagS)) : nullptr;
    }
    static void ClearAllOriginData(NiNode &arNode);
protected:
    void IncOrigin(NiNode *apOrigin, bool aWeak) {
        if (!aWeak && apOrigin)
            apOrigin->IncRefCount();
    }
    void DecOrigin(NiNode *apOrigin, bool aWeak) {
        if (!aWeak && apOrigin)
            apOrigin->DecRefCount();
    }
public:
    static const NiRTTI ms_RTTI;
protected:
    static const BSFixedString TagS;
    bool WeakOrigin;
    NiNode *pOrigin;
    unsigned int uiID;
    unsigned char cIndex;
    bool bKeptBones;
};

template <class Functor>
bool ForEachParent(NiAVObject *apObject, const Functor &arFunc) {
    bool bresult = false;
    const Parents *pparents = Parents::Find(apObject);
    if (pparents) {
        pparents->ForEach([=](const BSTSmartPointer<Parent, BSTSmartPointerIntrusiveRefCount> &aspParent) -> BSContainer::ForEachResult {
            return arFunc(aspParent);
        });
        bresult = true;
    }
    return bresult;
}

}  // namespace BSConnectPoint

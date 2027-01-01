#pragma once
#include "bscore/bstarray.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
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
    ConnectData();
    NiNode * pParent;  // 0x0
    NiNode * pChild;  // 0x8
    const char * pSuffix;  // 0x10
    unsigned int uiSourceFormID;  // 0x18
    bool bRec;  // 0x1c
};

class Children : public NiExtraData {
public:
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess &);
    void CopyMembers(BSConnectPoint::Children *, NiCloningProcess &);
    virtual void LoadBinary(NiStream & arStream);
    virtual void LinkObject(NiStream & arStream);
    virtual bool RegisterStreamables(NiStream & arStream);
    virtual void SaveBinary(NiStream & arStream);
    virtual bool IsEqual(NiObject * apObject);
    static NiObject * CreateObject();
    Children(unsigned int auiPoints, const BSFixedString * apArray);
    Children();
    void Add(const BSFixedString &);
    unsigned int QNumPoints() const;
    const BSFixedString QChild(unsigned int) const;
    static const BSFixedString & Tag();
    static BSConnectPoint::Children * FindWritable(const NiAVObject *);
    static const BSConnectPoint::Children * Find(const NiAVObject * apObject);
    void SetSkinned(bool abTF);
    bool QSkinned() const;
    virtual bool KeepForExport() const;
    static const NiRTTI ms_RTTI;
protected:
    static const BSFixedString TagS;
    BSTArray<BSFixedString, BSTArrayHeapAllocator> ChildA;  // 0x18
    bool bSkinned;  // 0x30
};

class Parent : public BSIntrusiveRefCounted {
public:
    Parent(const BSConnectPoint::Parent & arSource);
    Parent();
    void SaveBinary(NiStream & arStream) const;
    void LoadBinary(NiStream & arStream);
    bool RegisterStreamables(NiStream &);
    void LinkObject(NiStream & arStream);
    void SetParent(const BSFixedString & arName);
    const BSFixedString & QParent() const;
    NiNode * FindOrCreateNode(NiNode * apRoot, const char * apSuffix, NiNode * apAltSearchRoot, void (*aAttachFunc)(NiAVObject *, NiNode *)) const;
    NiNode * FindParent(NiNode * apRoot, const char * apSuffix, NiNode * apAltSearchRoot) const;
    const char * GetBaseName(BSFixedString &) const;
    void ConnectChild(const BSConnectPoint::ConnectData & arData, bool abSkinned) const;
    void SetName(const BSFixedString & arName);
    void SetRot(const NiQuaternion & arRot);
    void SetPos(const NiPoint3 & arPos);
    void SetScale(float afScale);
    const BSFixedString & QName() const;
    const NiQuaternion & QRot() const;
    const NiPoint3 & QPos() const;
    float QScale() const;
private:
    const BSConnectPoint::Parent & operator=(const BSConnectPoint::Parent &);
    BSFixedString ParentName;  // 0x8
    BSFixedString Name;  // 0x10
    NiQuaternion Rot;  // 0x18
    NiPoint3 Pos;  // 0x28
    float fScale;  // 0x34
};

class Parents : public NiExtraData {
public:
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess &);
    void CopyMembers(BSConnectPoint::Parents *, NiCloningProcess &);
    virtual void LoadBinary(NiStream & arStream);
    virtual void LinkObject(NiStream & arStream);
    virtual bool RegisterStreamables(NiStream & arStream);
    virtual void SaveBinary(NiStream & arStream);
    virtual bool IsEqual(NiObject * apObject);
    static NiObject * CreateObject();
    Parents(unsigned int auiParents, const BSConnectPoint::Parent * apArray);
    Parents();
    void Add(const BSConnectPoint::Parents & arAddParents);
    void Add(BSConnectPoint::Parent * arAddParents);
    unsigned int QNumParents() const;
    const BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> && QParent(unsigned int auiIndex) const;
    BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> FindMatch(const BSConnectPoint::ConnectPointName & arName) const;
    BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> FindMatch(const BSFixedString & arName, const char * apSuffix) const;
    static const BSFixedString & Tag();
    static BSConnectPoint::Parents * FindWritable(const NiAVObject * apObject);
    static const BSConnectPoint::Parents * Find(const NiAVObject * apObject);
    virtual bool KeepForExport() const;
    static const NiRTTI ms_RTTI;
protected:
    static const BSFixedString TagS;
    BSTArray<BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> pParentA;  // 0x18
};

class ChildOrigin : public NiExtraData {
public:
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess &);
    void CopyMembers(BSConnectPoint::ChildOrigin *, NiCloningProcess &);
    ChildOrigin();
    virtual ~ChildOrigin();
    void SetOrigin(NiNode * apOrigin, bool aWeak);
    void SetID(unsigned int auiID);
    void SetIndex(unsigned char acIndex);
    void SetKeptBones(bool abKeptBones);
    NiNode * QOrigin() const;
    unsigned int QID() const;
    unsigned char QIndex() const;
    bool QKeptBones() const;
    static const BSFixedString & Tag();
    static const BSConnectPoint::ChildOrigin * Find(const NiAVObject * apObject);
    static void ClearAllOriginData(NiNode & arNode);
protected:
    void IncOrigin(NiNode * apOrigin, bool aWeak);
    void DecOrigin(NiNode * apOrigin, bool aWeak);
public:
    static const NiRTTI ms_RTTI;
protected:
    static const BSFixedString TagS;
    bool WeakOrigin;  // 0x18
    NiNode * pOrigin;  // 0x20
    unsigned int uiID;  // 0x28
    unsigned char cIndex;  // 0x2c
    bool bKeptBones;  // 0x2d
};

}  // namespace BSConnectPoint

#pragma once
#include "bscore/bsassert.h"
#include "bscore/bsthashmap.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"

#undef BS_FILE
#ifdef BS_ALT_BSFLATTENEDBONETREE   // some objects found this header by another path
#define BS_FILE "g:\\_f4\\code\\gamesln\\gamebryo\\corelibs\\nimain\\BSFlattenedBoneTree.h"
#else
#define BS_FILE "g:\\_F4\\Code\\GameSln\\Gamebryo\\CoreLibs\\NiMain/BSFlattenedBoneTree.h"
#endif

class BSFixedString;
class BSFlattenedBoneRef;
class BSFlattenedBoneSmartRef;
class BSFlattenedBoneTree;
class NiAVObject;
class NiCloningProcess;
class NiMatrix3;
class NiObject;
class NiPoint3;
class NiQuaternion;
class NiRTTI;
class NiTransform;
class NiUpdateData;
template <class T, class U> struct BSTDefaultScatterTable;

// A bone: either a node of its own (the index is then negative), or one of a BSFlattenedBoneTree.
class BSFlattenedBoneRef {
public:
    BSFlattenedBoneRef(const BSFlattenedBoneSmartRef &);
    BSFlattenedBoneRef(NiAVObject *apObj, int aiBone) : spBaseObj(apObj), iBone(aiBone) {}
    BSFlattenedBoneRef() : iBone(-1) {}
    BSFlattenedBoneRef &operator=(const BSFlattenedBoneSmartRef &);
    bool QValid() const { return spBaseObj != 0; }
    NiAVObject *QBaseObject() const { return spBaseObj; }
    int QBoneIndex() const { return iBone; }
    bool QIsRealObject() const { return iBone < 0; }
    void SetBaseObject(NiAVObject *apObj) { spBaseObj = apObj; }
    void SetBoneIndex(int aiBone) { iBone = aiBone; }
    NiAVObject *DemandBoneNode() const;
    const BSFixedString &GetName() const;
    unsigned int GetChildCount() const;
    bool GetParent(BSFlattenedBoneSmartRef &arOutParent) const;
    bool GetParent(BSFlattenedBoneRef &arOutParent) const;
    void SetTranslate(float, float, float) const;
    void SetTranslate(const NiPoint3 &) const;
    const NiPoint3 &GetTranslate() const;
    void SetRotate(const NiQuaternion &arRotate) const;
    void SetRotate(float, float, float, float) const;
    void SetRotate(const NiMatrix3 &arRotate) const;
    void GetRotate(NiQuaternion &) const;
    void GetRotate(float &, float &, float &, float &) const;
    const NiMatrix3 &GetRotate() const;
    void SetRotateAboutCenter(const NiMatrix3 &, const NiPoint3 &, const NiPoint3 &) const;
    void SetScale(float) const;
    float GetScale() const;
    const NiTransform &GetLocalTransform() const;
    const NiPoint3 &GetWorldTranslate() const;
    const NiMatrix3 &GetWorldRotate() const;
    float GetWorldScale() const;
    const NiTransform &GetWorldTransform() const;
private:
    NiPointer<NiAVObject> spBaseObj;
    int iBone;
};

// The same, with a reference of its own to the object.
class BSFlattenedBoneSmartRef {
public:
    BSFlattenedBoneSmartRef(const BSFlattenedBoneSmartRef &arOther) : BaseRef(arOther.BaseRef) { IncRef(); }
    BSFlattenedBoneSmartRef(const BSFlattenedBoneRef &arOther) : BaseRef(arOther) { IncRef(); }
    BSFlattenedBoneSmartRef(NiAVObject *apObj, int aiBone) : BaseRef(apObj, aiBone) { IncRef(); }
    BSFlattenedBoneSmartRef() {}
    ~BSFlattenedBoneSmartRef() { ClearRef(); }

    BSFlattenedBoneSmartRef &operator=(const BSFlattenedBoneSmartRef &);
    BSFlattenedBoneSmartRef &operator=(const BSFlattenedBoneRef &);
    void SetBaseObject(NiAVObject *);
    bool QValid() const { return BaseRef.QValid(); }
    NiAVObject *QBaseObject() const { return BaseRef.QBaseObject(); }
    int QBoneIndex() const { return BaseRef.QBoneIndex(); }
    bool QIsRealObject() const { return BaseRef.QIsRealObject(); }
    void SetBoneIndex(int aiBone) { BaseRef.SetBoneIndex(aiBone); }
    NiAVObject *DemandBoneNode() const { return BaseRef.DemandBoneNode(); }
    const BSFixedString &GetName() const { return BaseRef.GetName(); }
    unsigned int GetChildCount() const { return BaseRef.GetChildCount(); }
    bool GetParent(BSFlattenedBoneSmartRef &arOutParent) const { return BaseRef.GetParent(arOutParent); }
    bool GetParent(BSFlattenedBoneRef &arOutParent) const { return BaseRef.GetParent(arOutParent); }
    void SetTranslate(float afX, float afY, float afZ) const { BaseRef.SetTranslate(afX, afY, afZ); }
    void SetTranslate(const NiPoint3 &arTranslate) const { BaseRef.SetTranslate(arTranslate); }
    const NiPoint3 &GetTranslate() const { return BaseRef.GetTranslate(); }
    void SetRotate(const NiQuaternion &arRotate) const { BaseRef.SetRotate(arRotate); }
    void SetRotate(float afW, float afX, float afY, float afZ) const { BaseRef.SetRotate(afW, afX, afY, afZ); }
    void SetRotate(const NiMatrix3 &arRotate) const { BaseRef.SetRotate(arRotate); }
    void GetRotate(NiQuaternion &arRotate) const { BaseRef.GetRotate(arRotate); }
    void GetRotate(float &arfW, float &arfX, float &arfY, float &arfZ) const { BaseRef.GetRotate(arfW, arfX, arfY, arfZ); }
    const NiMatrix3 &GetRotate() const { return BaseRef.GetRotate(); }
    void SetRotateAboutCenter(const NiMatrix3 &arRotate, const NiPoint3 &arCenter, const NiPoint3 &arTranslate) const { BaseRef.SetRotateAboutCenter(arRotate, arCenter, arTranslate); }
    void SetScale(float afScale) const { BaseRef.SetScale(afScale); }
    float GetScale() const { return BaseRef.GetScale(); }
    const NiTransform &GetLocalTransform() const { return BaseRef.GetLocalTransform(); }
    const NiPoint3 &GetWorldTranslate() const { return BaseRef.GetWorldTranslate(); }
    const NiMatrix3 &GetWorldRotate() const { return BaseRef.GetWorldRotate(); }
    float GetWorldScale() const { return BaseRef.GetWorldScale(); }
    const NiTransform &GetWorldTransform() const { return BaseRef.GetWorldTransform(); }
private:
    void IncRef() {
        NiAVObject *pObj = BaseRef.QBaseObject();
        if (pObj)
            pObj->IncRefCount();
    }

    void ClearRef() {
        NiAVObject *pObj = BaseRef.QBaseObject();
        if (pObj) {
            pObj->DecRefCount();
            BaseRef.SetBaseObject(nullptr);
        }
    }

    BSFlattenedBoneRef BaseRef;
};

class BSFlattenedBoneTree : public NiNode {
public:
    struct FlattenedBone {
        ~FlattenedBone();
        void Clear();
        NiTransform Local;
        NiTransform World;
        short iParent;
        short iFirstChild;
        unsigned short uiChildCount;
        short iNextSibling;
        NiPointer<NiNode> spGBNode;
        BSFixedString Name;
        bool bDeferredAttach;
    };
    typedef BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> MapType;
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(BSFlattenedBoneTree *apDest, NiCloningProcess &arCloning);
    static NiAVObject *ConvertNodeTree(NiAVObject *apSrcRoot);
    static bool GetBoneByTransform(const NiAVObject *apRoot, const NiTransform *const apTrans, BSFlattenedBoneRef &arOutRef);
    static bool GetBoneByName(NiAVObject *apRoot, const BSFixedString &arName, BSFlattenedBoneRef &arOutRef);
    static bool RemoveAVObjectFromScenegraph(NiNode *apRoot, NiAVObject *apObject);
    void RemoveBone(unsigned int aBoneIndex);
    virtual ~BSFlattenedBoneTree();
    int GetBoneIndex(const BSFixedString &arBoneName) const;
    NiNode *GetOrCreateBoneNode(const BSFixedString &aiBone, bool &arDefer);
    NiNode *GetOrCreateBoneNode(int aiBone, bool &arDefer);
    NiNode *GetBoneNode(const BSFixedString &aiBone);
    NiNode *GetBoneNode(int aiBone) const;
    const BSFixedString &GetBoneName(int aiBone) const;
    unsigned int GetBoneChildCount(int aiBone) const;
    int GetBoneParent(int aiBone) const;
    int RecoverBoneIndex(const NiTransform *apBoneWorldTransform) const;
    void SetBoneTranslate(int aiBone, float x, float y, float z);
    void SetBoneTranslate(int, const NiPoint3 &);
    const NiPoint3 &GetBoneTranslate(int) const;
    void SetBoneRotate(int aiBone, const NiQuaternion &kRot);
    void SetBoneRotate(int, float, float, float, float);
    void SetBoneRotate(int aiBone, const NiMatrix3 &kRot);
    void GetBoneRotate(int, NiQuaternion &) const;
    void GetBoneRotate(int, float &, float &, float &, float &) const;
    const NiMatrix3 &GetBoneRotate(int aiBone) const;
    void SetBoneRotateAboutCenter(int, const NiMatrix3 &, const NiPoint3 &, const NiPoint3 &);
    void SetBoneScale(int aiBone, float fScale);
    float GetBoneScale(int) const;
    const NiTransform &GetBoneLocalTransform(int aiBone) const;
    const NiPoint3 &GetBoneWorldTranslate(int aiBone) const;
    const NiMatrix3 &GetBoneWorldRotate(int aiBone) const;
    float GetBoneWorldScale(int) const;
    const NiTransform &GetBoneWorldTransform(int aiBone) const;
    const NiTransform &GetFlatBoneWorldTransform(int) const;
    void AdjustBonesWorldTranslate(const NiPoint3 &arTrans);
    virtual void UpdateDownwardPass(NiUpdateData &arUpdateData, unsigned int auFlags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData &arUpdateData, unsigned int auFlags);
    virtual void UpdateRigidDownwardPass(NiUpdateData &arUpdateData, unsigned int auFlags);
    virtual void UpdateTransformAndBounds(NiUpdateData &arData);
    virtual NiAVObject *GetObjectByName(const BSFixedString &arName);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    unsigned int QFlattenedBoneCount() { return iBoneCount; }

    // Calls the functor with the tree and the index of each child bone, until it says that it is done.
    template <class Functor>
    BSContainer::ForEachResult ForEachChild(int aiBone, const Functor &aFunctor) const {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        const FlattenedBone &rBone = pBoneA[aiBone];
        int iChildCount = rBone.uiChildCount;
        if (iChildCount) {
            short iChild = rBone.iFirstChild;
            for (int i = 0; i < iChildCount; ++i) {
                const FlattenedBone &rChild = pBoneA[iChild];
                eResult = aFunctor(*this, iChild);
                if (eResult == BSContainer::Stop)
                    break;
                iChild = rChild.iNextSibling;
            }
        }
        return eResult;
    }

    static BSFlattenedBoneTree *Find(NiAVObject *apRoot, int aDepth);
    static const BSFlattenedBoneTree *Find(const NiAVObject *apRoot, int aDepth);
    bool QDeferredAttaches() const { return m_uFlags.GetBit(DEFERRED_ATTACHES_MASK); }
    void SetDeferredAttaches(bool abTF) { m_uFlags.SetBit(abTF, DEFERRED_ATTACHES_MASK); }
protected:
    BSFlattenedBoneTree(unsigned int auiNumChildren);
    void UpdateBoneArray();
    void AttachDeferredNodes();
public:
    static const NiRTTI ms_RTTI;
protected:
    int iBoneCount;
    int iExpandedBoneCount;
    FlattenedBone *pBoneA;
    BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> BoneMap;

protected:
    static const unsigned __int64 DEFERRED_ATTACHES_MASK = 0x4000000000000;
};

inline NiAVObject *BSFlattenedBoneRef::DemandBoneNode() const {
    BSASSERT(438, spBaseObj != 0, "Accessing a BSFlattenedBoneRef that doesn't point to anything.");
    NiAVObject *pNode = spBaseObj;
    if (iBone >= 0 && pNode) {
        bool bDefer = false;
        pNode = NiAssertCast(BSFlattenedBoneTree, pNode)->GetOrCreateBoneNode(iBone, bDefer);
    }
    return pNode;
}

inline const BSFixedString &BSFlattenedBoneRef::GetName() const {
    BSASSERT(450, spBaseObj != 0, "Accessing a BSFlattenedBoneRef that doesn't point to anything.");
    const BSFixedString &rEmpty = BSFixedString::QEmptyString();
    if (spBaseObj) {
        if (iBone >= 0)
            return NiAssertCast(BSFlattenedBoneTree, QBaseObject())->GetBoneName(iBone);
        return spBaseObj->GetName();
    }
    return rEmpty;
}

inline unsigned int BSFlattenedBoneRef::GetChildCount() const {
    BSASSERT(468, spBaseObj != 0, "Accessing a BSFlattenedBoneRef that doesn't point to anything.");
    if (spBaseObj) {
        if (iBone >= 0)
            return NiAssertCast(BSFlattenedBoneTree, QBaseObject())->GetBoneChildCount(iBone);
        return spBaseObj->IsNode() ? static_cast<NiNode *>(QBaseObject())->GetArrayCount() : 0;
    }
    return 0;
}

inline bool BSFlattenedBoneRef::GetParent(BSFlattenedBoneRef &arOutParent) const {
    BSASSERT(491, spBaseObj != 0, "Accessing a BSFlattenedBoneRef that doesn't point to anything.");
    if (spBaseObj) {
        if (iBone >= 0) {
            arOutParent.SetBoneIndex(NiAssertCast(BSFlattenedBoneTree, QBaseObject())->GetBoneParent(iBone));
            arOutParent.SetBaseObject(spBaseObj);
            return true;
        }
        arOutParent.SetBoneIndex(-1);
        arOutParent.SetBaseObject(spBaseObj->GetParent());
        return arOutParent.QValid();
    }
    arOutParent.SetBoneIndex(-1);
    arOutParent.SetBaseObject(nullptr);
    return false;
}

inline void BSFlattenedBoneRef::SetRotate(const NiMatrix3 &arRotate) const {
    BSASSERT(569, spBaseObj != 0, "Accessing a BSFlattenedBoneRef that doesn't point to anything.");
    if (spBaseObj) {
        if (iBone >= 0)
            NiAssertCast(BSFlattenedBoneTree, QBaseObject())->SetBoneRotate(iBone, arRotate);
        else
            spBaseObj->SetRotate(arRotate);
    }
}

inline const NiMatrix3 &BSFlattenedBoneRef::GetRotate() const {
    BSASSERT(618, spBaseObj != 0, "Accessing a BSFlattenedBoneRef that doesn't point to anything.");
    if (spBaseObj) {
        if (iBone >= 0)
            return NiAssertCast(BSFlattenedBoneTree, QBaseObject())->GetBoneRotate(iBone);
        return spBaseObj->GetRotate();
    }
    return NiMatrix3::IDENTITY;
}

inline const NiTransform &BSFlattenedBoneRef::GetLocalTransform() const {
    BSASSERT(728, spBaseObj != 0, "Accessing a BSFlattenedBoneRef that doesn't point to anything.");
    NiAVObject *pObj = spBaseObj;
    const NiTransform *pResult;
    if (pObj) {
        if (iBone >= 0)
            pResult = &NiAssertCast(BSFlattenedBoneTree, pObj)->GetBoneLocalTransform(iBone);
        else
            pResult = &pObj->GetLocalTransform();
    } else {
        pResult = &NiTransform::IDENTITY;
    }
    return *pResult;
}

inline const NiPoint3 &BSFlattenedBoneRef::GetWorldTranslate() const {
    BSASSERT(746, spBaseObj != 0, "Accessing a BSFlattenedBoneRef that doesn't point to anything.");
    NiAVObject *pObj = spBaseObj;
    const NiPoint3 *pResult;
    if (pObj) {
        if (iBone >= 0)
            pResult = &NiAssertCast(BSFlattenedBoneTree, pObj)->GetBoneWorldTranslate(iBone);
        else
            pResult = &pObj->GetWorldTranslate();
    } else {
        pResult = &NiPoint3::ZERO;
    }
    return *pResult;
}

inline const NiMatrix3 &BSFlattenedBoneRef::GetWorldRotate() const {
    BSASSERT(764, spBaseObj != 0, "Accessing a BSFlattenedBoneRef that doesn't point to anything.");
    NiAVObject *pObj = spBaseObj;
    const NiMatrix3 *pResult;
    if (pObj) {
        if (iBone >= 0)
            pResult = &NiAssertCast(BSFlattenedBoneTree, pObj)->GetBoneWorldRotate(iBone);
        else
            pResult = &pObj->GetWorldRotate();
    } else {
        pResult = &NiMatrix3::IDENTITY;
    }
    return *pResult;
}

inline const NiTransform &BSFlattenedBoneRef::GetWorldTransform() const {
    BSASSERT(800, spBaseObj != 0, "Accessing a BSFlattenedBoneRef that doesn't point to anything.");
    NiAVObject *pObj = spBaseObj;
    const NiTransform *pResult;
    if (pObj) {
        if (iBone >= 0)
            pResult = &NiAssertCast(BSFlattenedBoneTree, pObj)->GetBoneWorldTransform(iBone);
        else
            pResult = &pObj->GetWorldTransform();
    } else {
        pResult = &NiTransform::IDENTITY;
    }
    return *pResult;
}

inline const BSFixedString &BSFlattenedBoneTree::GetBoneName(int aiBone) const {
    BSASSERT(819, aiBone >= 0 && aiBone < iBoneCount, "Bone index out of range");
    return pBoneA[aiBone].Name;
}

inline int BSFlattenedBoneTree::GetBoneParent(int aiBone) const {
    BSASSERT(830, aiBone >= 0 && aiBone < iBoneCount, "Bone index out of range");
    return pBoneA[aiBone].iParent;
}

// The bone whose world transform this is, or -1.
inline int BSFlattenedBoneTree::RecoverBoneIndex(const NiTransform *apBoneWorldTransform) const {
    size_t uiResult = ~0ull;
    size_t uiAddress = reinterpret_cast<size_t>(apBoneWorldTransform);
    size_t uiBones = reinterpret_cast<size_t>(pBoneA);
    if (uiAddress >= uiBones && uiAddress < reinterpret_cast<size_t>(pBoneA + iBoneCount)) {
        uiResult = (uiAddress - uiBones) / sizeof(FlattenedBone);
        if (apBoneWorldTransform != &pBoneA[uiResult].World)
            uiResult = ~0ull;
    }
    BSASSERT(853, uiResult + 1 <= 0x80000000ull, "BSFlattenedBoneTree::RecoverBoneIndex : Bone index is out of bounds.");
    return static_cast<int>(uiResult);
}

inline void BSFlattenedBoneTree::SetBoneTranslate(int aiBone, float x, float y, float z) {
    BSASSERT(877, aiBone >= 0 && aiBone < iBoneCount, "Bone index out of range");
    FlattenedBone &rBone = pBoneA[aiBone];
    if (rBone.spGBNode)
        rBone.spGBNode->SetTranslate(x, y, z);
    else
        rBone.Local.m_Translate = NiPoint3(x, y, z);
}

inline void BSFlattenedBoneTree::SetBoneRotate(int aiBone, const NiMatrix3 &kRot) {
    BSASSERT(914, aiBone >= 0 && aiBone < iBoneCount, "Bone index out of range");
    FlattenedBone &rBone = pBoneA[aiBone];
    if (rBone.spGBNode)
        rBone.spGBNode->SetRotate(kRot);
    else
        rBone.Local.m_Rotate = kRot;
}

inline const NiMatrix3 &BSFlattenedBoneTree::GetBoneRotate(int aiBone) const {
    BSASSERT(929, aiBone >= 0 && aiBone < iBoneCount, "Bone index out of range");
    const FlattenedBone &rBone = pBoneA[aiBone];
    return rBone.spGBNode ? rBone.spGBNode->GetRotate() : rBone.Local.m_Rotate;
}

inline void BSFlattenedBoneTree::SetBoneScale(int aiBone, float fScale) {
    BSASSERT(1007, aiBone >= 0 && aiBone < iBoneCount, "Bone index out of range");
    FlattenedBone &rBone = pBoneA[aiBone];
    if (rBone.spGBNode)
        rBone.spGBNode->SetScale(fScale);
    else {
        BSASSERT(1019, fScale >= 0.0f, "No negative scales permitted");
        rBone.Local.m_fScale = fabs(fScale);
    }
}

inline const NiTransform &BSFlattenedBoneTree::GetBoneLocalTransform(int aiBone) const {
    BSASSERT(1034, aiBone >= 0 && aiBone < iBoneCount, "Bone index out of range");
    const FlattenedBone &rBone = pBoneA[aiBone];
    return rBone.spGBNode ? rBone.spGBNode->GetLocalTransform() : rBone.Local;
}

inline const NiPoint3 &BSFlattenedBoneTree::GetBoneWorldTranslate(int aiBone) const {
    BSASSERT(1054, aiBone >= 0 && aiBone < iBoneCount, "Bone index out of range");
    const FlattenedBone &rBone = pBoneA[aiBone];
    return rBone.spGBNode ? rBone.spGBNode->GetWorldTranslate() : rBone.World.m_Translate;
}

inline const NiMatrix3 &BSFlattenedBoneTree::GetBoneWorldRotate(int aiBone) const {
    BSASSERT(1074, aiBone >= 0 && aiBone < iBoneCount, "Bone index out of range");
    const FlattenedBone &rBone = pBoneA[aiBone];
    return rBone.spGBNode ? rBone.spGBNode->GetWorldRotate() : rBone.World.m_Rotate;
}

inline const NiTransform &BSFlattenedBoneTree::GetBoneWorldTransform(int aiBone) const {
    BSASSERT(1090, aiBone >= 0 && aiBone < iBoneCount, "Bone index out of range");
    const FlattenedBone &rBone = pBoneA[aiBone];
    return rBone.spGBNode ? rBone.spGBNode->GetWorldTransform() : rBone.World;
}

inline void BSFlattenedBoneTree::AdjustBonesWorldTranslate(const NiPoint3 &arTrans) {
    for (int i = 0; i < iBoneCount; ++i)
        pBoneA[i].World.m_Translate += arTrans;
}

#pragma once
#include "bscore/bsthashmap.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"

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

class BSFlattenedBoneRef {
public:
    BSFlattenedBoneRef(const BSFlattenedBoneSmartRef &);
    BSFlattenedBoneRef(NiAVObject * apObj, int aiBone);
    BSFlattenedBoneRef();
    BSFlattenedBoneRef & operator=(const BSFlattenedBoneSmartRef &);
    bool QValid() const;
    NiAVObject * QBaseObject() const;
    int QBoneIndex() const;
    bool QIsRealObject() const;
    void SetBaseObject(NiAVObject * apObj);
    void SetBoneIndex(int aiBone);
    NiAVObject * DemandBoneNode() const;
    const BSFixedString & GetName() const;
    unsigned int GetChildCount() const;
    bool GetParent(BSFlattenedBoneSmartRef & arOutParent) const;
    bool GetParent(BSFlattenedBoneRef & arOutParent) const;
    void SetTranslate(float, float, float) const;
    void SetTranslate(const NiPoint3 &) const;
    const NiPoint3 & GetTranslate() const;
    void SetRotate(const NiQuaternion & arRotate) const;
    void SetRotate(float, float, float, float) const;
    void SetRotate(const NiMatrix3 & arRotate) const;
    void GetRotate(NiQuaternion &) const;
    void GetRotate(float &, float &, float &, float &) const;
    const NiMatrix3 & GetRotate() const;
    void SetRotateAboutCenter(const NiMatrix3 &, const NiPoint3 &, const NiPoint3 &) const;
    void SetScale(float) const;
    float GetScale() const;
    const NiTransform & GetLocalTransform() const;
    const NiPoint3 & GetWorldTranslate() const;
    const NiMatrix3 & GetWorldRotate() const;
    float GetWorldScale() const;
    const NiTransform & GetWorldTransform() const;
private:
    NiPointer<NiAVObject> spBaseObj;  // 0x0
    int iBone;  // 0x8
};

class BSFlattenedBoneSmartRef {
public:
    BSFlattenedBoneSmartRef(const BSFlattenedBoneSmartRef & arOther);
    BSFlattenedBoneSmartRef(const BSFlattenedBoneRef & arOther);
    BSFlattenedBoneSmartRef(NiAVObject *, int);
    BSFlattenedBoneSmartRef();
    ~BSFlattenedBoneSmartRef();
    BSFlattenedBoneSmartRef & operator=(const BSFlattenedBoneSmartRef &);
    BSFlattenedBoneSmartRef & operator=(const BSFlattenedBoneRef &);
    void SetBaseObject(NiAVObject *);
    bool QValid() const;
    NiAVObject * QBaseObject() const;
    int QBoneIndex() const;
    bool QIsRealObject() const;
    void SetBoneIndex(int);
    NiAVObject * DemandBoneNode() const;
    const BSFixedString & GetName() const;
    unsigned int GetChildCount() const;
    bool GetParent(BSFlattenedBoneSmartRef &) const;
    bool GetParent(BSFlattenedBoneRef &) const;
    void SetTranslate(float, float, float) const;
    void SetTranslate(const NiPoint3 &) const;
    const NiPoint3 & GetTranslate() const;
    void SetRotate(const NiQuaternion &) const;
    void SetRotate(float, float, float, float) const;
    void SetRotate(const NiMatrix3 &) const;
    void GetRotate(NiQuaternion &) const;
    void GetRotate(float &, float &, float &, float &) const;
    const NiMatrix3 & GetRotate() const;
    void SetRotateAboutCenter(const NiMatrix3 &, const NiPoint3 &, const NiPoint3 &) const;
    void SetScale(float) const;
    float GetScale() const;
    const NiTransform & GetLocalTransform() const;
    const NiPoint3 & GetWorldTranslate() const;
    const NiMatrix3 & GetWorldRotate() const;
    float GetWorldScale() const;
    const NiTransform & GetWorldTransform() const;
private:
    void IncRef();
    void ClearRef();
    BSFlattenedBoneRef BaseRef;  // 0x0
};

class BSFlattenedBoneTree : public NiNode {
public:
    struct FlattenedBone {
        ~FlattenedBone();
        void Clear();
        NiTransform Local;  // 0x0
        NiTransform World;  // 0x40
        short iParent;  // 0x80
        short iFirstChild;  // 0x82
        unsigned short uiChildCount;  // 0x84
        short iNextSibling;  // 0x86
        NiPointer<NiNode> spGBNode;  // 0x88
        BSFixedString Name;  // 0x90
        bool bDeferredAttach;  // 0x98
    };
    typedef BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> MapType;
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(BSFlattenedBoneTree * apDest, NiCloningProcess & arCloning);
    static NiAVObject * ConvertNodeTree(NiAVObject * apSrcRoot);
    static bool GetBoneByTransform(const NiAVObject * apRoot, const NiTransform * const apTrans, BSFlattenedBoneRef & arOutRef);
    static bool GetBoneByName(NiAVObject * apRoot, const BSFixedString & arName, BSFlattenedBoneRef & arOutRef);
    static bool RemoveAVObjectFromScenegraph(NiNode * apRoot, NiAVObject * apObject);
    void RemoveBone(unsigned int aBoneIndex);
    virtual ~BSFlattenedBoneTree();
    int GetBoneIndex(const BSFixedString & arBoneName) const;
    NiNode * GetOrCreateBoneNode(const BSFixedString & aiBone, bool & arDefer);
    NiNode * GetOrCreateBoneNode(int aiBone, bool & arDefer);
    NiNode * GetBoneNode(const BSFixedString & aiBone);
    NiNode * GetBoneNode(int aiBone) const;
    const BSFixedString & GetBoneName(int aiBone) const;
    unsigned int GetBoneChildCount(int aiBone) const;
    int GetBoneParent(int aiBone) const;
    int RecoverBoneIndex(const NiTransform * apBoneWorldTransform) const;
    void SetBoneTranslate(int aiBone, float x, float y, float z);
    void SetBoneTranslate(int, const NiPoint3 &);
    const NiPoint3 & GetBoneTranslate(int) const;
    void SetBoneRotate(int aiBone, const NiQuaternion & kRot);
    void SetBoneRotate(int, float, float, float, float);
    void SetBoneRotate(int aiBone, const NiMatrix3 & kRot);
    void GetBoneRotate(int, NiQuaternion &) const;
    void GetBoneRotate(int, float &, float &, float &, float &) const;
    const NiMatrix3 & GetBoneRotate(int aiBone) const;
    void SetBoneRotateAboutCenter(int, const NiMatrix3 &, const NiPoint3 &, const NiPoint3 &);
    void SetBoneScale(int aiBone, float fScale);
    float GetBoneScale(int) const;
    const NiTransform & GetBoneLocalTransform(int aiBone) const;
    const NiPoint3 & GetBoneWorldTranslate(int aiBone) const;
    const NiMatrix3 & GetBoneWorldRotate(int aiBone) const;
    float GetBoneWorldScale(int) const;
    const NiTransform & GetBoneWorldTransform(int aiBone) const;
    const NiTransform & GetFlatBoneWorldTransform(int) const;
    void AdjustBonesWorldTranslate(const NiPoint3 & arTrans);
    virtual void UpdateDownwardPass(NiUpdateData & arUpdateData, unsigned int auFlags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData & arUpdateData, unsigned int auFlags);
    virtual void UpdateRigidDownwardPass(NiUpdateData & arUpdateData, unsigned int auFlags);
    virtual void UpdateTransformAndBounds(NiUpdateData & arData);
    virtual NiAVObject * GetObjectByName(const BSFixedString & arName);
    unsigned int QFlattenedBoneCount();
    static BSFlattenedBoneTree * Find(NiAVObject * apRoot, int aDepth);
    static const BSFlattenedBoneTree * Find(const NiAVObject * apRoot, int aDepth);
    bool QDeferredAttaches() const;
    void SetDeferredAttaches(bool abTF);
protected:
    BSFlattenedBoneTree(unsigned int auiNumChildren);
    void UpdateBoneArray();
    void AttachDeferredNodes();
public:
    static const NiRTTI ms_RTTI;
protected:
    int iBoneCount;  // 0x140
    int iExpandedBoneCount;  // 0x144
    BSFlattenedBoneTree::FlattenedBone * pBoneA;  // 0x148
    BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> BoneMap;  // 0x150
};

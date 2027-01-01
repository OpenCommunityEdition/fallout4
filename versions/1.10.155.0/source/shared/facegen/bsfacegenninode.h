#pragma once
#include "bsmain/bsmodeldb.h"
#include "bsresource/bsresourceentrydb.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/character/tesnpcdef.h"

class BSFaceGenAnimationData;
class BSFaceGenNiNode;
class BSFixedString;
class BSTArrayHeapAllocator;
class BSTriShape;
class NiAVObject;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiUpdateData;
struct FaceGenUpdateData;
template <class T, class U> class BSTArray;
template <class T, class U> class BSTScrapHashMap;
namespace BSModelDB { struct DBTraits; }
namespace BSResource { template <class T, class U> class Entry; template <class T> class EntryDB; }

class BSFaceGenNiNode : public NiNode {
public:
    enum eFaceNodeFlags {
        FNF_FORCE_BASE_MORPH = 1,
        FNF_FIXED_NORMALS,
        FNF_ANIMATION_UPDATE = 4,
        FNF_ROTATED_LAST_UPDATE = 8,
        FNF_APPLY_ROTATION_TO_PARENT = 16,
        FNF_PLAYER_CHARACTER = 32,
        FNF_IN_DIALOGUE = 64,
        FNF_DISABLE_MORPH_UPDATES = 128,
        FNF_FORCE_MORPH_UPDATES = 256,
        FNF_HAS_CURR_HEAD_TARGET = 0x400,
        FNF_ACTOR_IS_IN_RANGE = 0x800,
        FNF_IN_DIALOGUE_WITH_PLAYER = 0x1000,
        FNF_FEMALE = 0x2000,
    };
    virtual void FixSkinInstances(NiNode * apRoot, bool abWarnOnFail);
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> * apStrings);
#endif
    virtual NiObject * CreateClone(NiCloningProcess & arCloneData);
    void CopyMembers(BSFaceGenNiNode * apDest, NiCloningProcess & arCloneData);
    BSFaceGenNiNode();
    virtual ~BSFaceGenNiNode();
    bool GetFlag(unsigned short ausFlag) const { return (usFlags & ausFlag) != 0; }
    void SetFlag(BSFaceGenNiNode::eFaceNodeFlags aeFlag, bool abSetting) {
        if (abSetting)
            usFlags |= aeFlag;
        else
            usFlags &= ~aeFlag;
    }
    const NiPointer<BSFaceGenAnimationData> &GetAnimationData() const { return spAnimationData; }
    void SetAnimationData(BSFaceGenAnimationData * apData);
    const NiMatrix3 &GetBaseRotation() const { return BaseRotation; }
    void SetBaseRotation(const NiMatrix3 & aRot);
    bool GetAnimationUpdate() const;
    void SetAnimationUpdate(bool abUpdate) {
        if (abUpdate)
            usFlags |= 4;
        else
            usFlags &= ~4;
    }
    bool GetApplyRotToParent() const;
    void SetApplyRotToParent(bool abApply) {
        if (abApply)
            usFlags |= 0x10;
        else
            usFlags &= ~0x10;
    }
    bool GetIAmPlayerCharacter() const;
    void SetIAmPlayerCharacter(bool abIAmPC) {
        if (abIAmPC)
            usFlags |= 0x20;
        else
            usFlags &= ~0x20;
    }
    bool GetIAmInDialogue() const;
    void SetIAmInDialogue(bool);
    bool GetForceBaseMorphs() const { return (usFlags &0x1) != 0; }
    void SetForceBaseMorphs(bool abForceBaseMorph) {
        if (abForceBaseMorph)
            usFlags |= 1;
        else
            usFlags &= ~1;
    }
    bool GetDisableMorphUpdates() const { return (usFlags &0x80) != 0; }
    void SetDisableMorphUpdates(bool abDisable) {
        if (abDisable)
            usFlags |= 0x80;
        else
            usFlags &= ~0x80;
    }
    bool GetForceMorphUpdates() const { return (usFlags &0x100) != 0; }
    void SetForceMorphUpdates(bool abForce) {
        if (abForce)
            usFlags |= 0x100;
        else
            usFlags &= ~0x100;
    }
    SEX GetSex() const;
    void SetSex(SEX aeSex) {
        if (aeSex == SEX_FEMALE)
            usFlags |= 0x2000;
        else
            usFlags &= ~0x2000;
    }
    virtual void UpdateDownwardPass(NiUpdateData & UpdateData, unsigned int auiFlags);
    void FixSkinInstances(NiNode * apRoot, BSTriShape * apTri, BSTScrapHashMap<BSFixedString, NiAVObject *> & arBoneMap, bool abWarnOnFail);
    void FixSkinInstances(NiNode * apRoot, BSTriShape * apTri, bool abWarnOnFail);
    void UpdateAllChildrenMorphData(bool abChanged);
    void ApplyFacialMorphs(FaceGenUpdateData & arObjData);
    void ApplyMorphToChildren(unsigned int aeWhich, float afModifierValue);
    bool QMorphLoaded(unsigned char auiWhich) const;
    void ResetFaceBaseMorphData();
    void ClearMorphingDataFromChildren();
    void SetModelSource(BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > & aSource) {
        SourceModel = aSource;
    }
private:
    void UpdateMorphing(NiUpdateData & UpdateData);
public:
    static const NiRTTI ms_RTTI;
protected:
    static BSTArray<NiPointer<BSFaceGenNiNode>, BSTArrayHeapAllocator> MorphQueueA;
    NiMatrix3 BaseRotation;  // 0x140
    NiPointer<BSFaceGenAnimationData> spAnimationData;  // 0x170
    float fLastTime;  // 0x178
    unsigned short usFlags;  // 0x17c
private:
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > SourceModel;  // 0x180
};

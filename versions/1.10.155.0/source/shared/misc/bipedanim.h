#pragma once
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/iomanagerdef.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/bipedanimdef.h"
#include "shared/tesforms/character/tesnpcdef.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"

class BGSEquipIndex;
class BGSObjectInstance;
class BGSObjectInstanceExtra;
class BGSTextureSet;
class BSFixedString;
class BSLightingShaderProperty;
class BSTArrayHeapAllocator;
class BSTriShape;
class BipedAnim;
class ModelReferenceEffect;
class NiAVObject;
class NiExtraData;
class NiNode;
class QueuedReference;
class TESAmmo;
class TESForm;
class TESModel;
class TESObjectARMA;
class TESObjectARMO;
class TESObjectLIGH;
class TESObjectREFR;
class TESObjectWEAP;
class TESRace;
class UpdateAnimationBIPObjectVisitor;
class WeaponAnimationGraphManagerHolder;
struct BIPOBJECT;
struct BSAnimationUpdateData;
template <class T, class U> class BSTArray;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BGSObjectInstanceT;
template <class T> class NiPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;

struct BIPOBJECT {
    BIPOBJECT();
    ~BIPOBJECT();
    void Clear();
    void SetModExtra(const BGSObjectInstanceExtra * apExtra);
    BIPOBJECT & operator=(const BIPOBJECT & arAssignFrom);
    BGSObjectInstance Parent;  // 0x0
    BGSObjectInstanceExtra * pModExtra;  // 0x10
    TESObjectARMA * pArmorAddon;  // 0x18
    TESModel * pPart;  // 0x20
    BGSTextureSet * pSkinTexture;  // 0x28
    NiPointer<NiAVObject> spPartClone;  // 0x30
    BSModelDB::HandleListHead HandleList;  // 0x38
    BSTSmartPointer<WeaponAnimationGraphManagerHolder, BSTSmartPointerIntrusiveRefCount> spObjectGraphManager;  // 0x40
    NiPointer<ModelReferenceEffect> spHitEffect;  // 0x48
    bool bSkinned;  // 0x50
};

class UpdateAnimationBIPObjectVisitor {
    UpdateAnimationBIPObjectVisitor(const UpdateAnimationBIPObjectVisitor & arUpdateData);
public:
    UpdateAnimationBIPObjectVisitor(const BSAnimationUpdateData & arUpdateData);
    bool operator()(const BIPED_OBJECT &, const BIPOBJECT &) const;
private:
    UpdateAnimationBIPObjectVisitor & operator=(const UpdateAnimationBIPObjectVisitor &);
    const BSAnimationUpdateData & rUpdateData;  // 0x0
};

class BipedAnim : public BSIntrusiveRefCounted {
public:
    BipedAnim(TESObjectREFR * apRef, bool abFirst);
    ~BipedAnim();
    void InitRoot(const TESObjectREFR & arRefr, NiAVObject & arRoot);
    NiNode *GetRoot() { return pRoot; }
    void RemoveClothingAndArmor();
    void RemoveAllParts();
    static void RunBiped3DDetach(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahOwner, NiAVObject * ap3D, bool abShouldRetarget3D);
    void RemovePart(TESModel * apObj, bool abQueue3DTasks);
    void RemovePart(BIPED_OBJECT apObj, bool abQueue3DTasks);
    void RemovePart(BIPOBJECT * apObj, bool abQueue3DTasks);
    void Revert();
    const BGSObjectInstance &GetParent(BIPED_OBJECT aeBipedObject) { return object[aeBipedObject].Parent; }
    TESForm * FindPart(NiAVObject * apNode);
    bool FindObject(TESForm * apObj);
    BIPOBJECT * FindBipObject(const TESForm * apObj);
    BIPOBJECT *GetBipObject(BIPED_OBJECT aeBipedObject) { return &object[aeBipedObject]; }
    void InitNaked(TESRace * apRace, TESObjectARMO * apSkin, SEX aeSex);
    void SetBipedPart(const BGSObjectInstanceT<TESObjectARMO> & arArmor, TESObjectARMA * apArma, TESModel * apModel, BGSTextureSet * apSkinTexture);
    void LoadBipedParts();
    void QueueBipedParts(IO_TASK_PRIORITY aePriority, QueuedReference * apParent);
    void LoadBipedAnimationGraphs();
    static bool FadeNodeOrParentCulled(NiAVObject * apObj);
    BIPOBJECT *QBufferedObjects() { return bufferedObjects; }

    // Calls visitor(object type, object) until it returns false.
    template <class Visitor>
    void ForEachBipedObject(const Visitor &visitor) const {
        bool bcontinue = true;
        for (unsigned int i = 0; i < 44 && bcontinue; ++i)
            bcontinue = visitor(static_cast<BIPED_OBJECT>(i), object[i]);
    }
    void SetBipedWeapon(const BGSObjectInstanceT<TESObjectWEAP> & arWeapon, BGSEquipIndex aEquipIndex);
    void AttachBipedWeapon(const BGSObjectInstanceT<TESObjectWEAP> & arWeapon, BGSEquipIndex aEquipIndex);
    void RemoveBipedWeapon(BIPED_OBJECT aeBipedObject, bool abQueue3DTasks);
    void ClearDroppedWeapons();
    unsigned char GetGearedUpWeaponCount() const;
    void SetBipedAmmo(TESAmmo * apAmmo);
    void AttachBipedAmmo(TESAmmo * apAmmo);
    void RemoveBipedAmmo();
    void SetBipedTorch(TESObjectLIGH * apTorch, BGSEquipIndex aEquipIndex);
    void AttachBipedTorch(TESObjectLIGH * apTorch, BGSEquipIndex aEquipIndex);
    void RemoveBipedTorch(BGSEquipIndex aEquipIndex);
    void GetTorchObject(BGSEquipIndex aEquipIndex, NiPointer<NiAVObject> & arspTorch) const;
    BIPOBJECT * GetShieldObject();
    BIPOBJECT * GetBodyObject();
    bool IsFaceBonesObject(BIPED_OBJECT aBipedObject);
    void LoadFaceBonesModel(BIPED_OBJECT aBipedObject, NiPointer<NiNode> & aspModel);
    bool SetBipObjectGraphVar(BIPED_OBJECT aeBipedObject, const BSFixedString & arVariable, float aiValue);
    bool SetBipObjectGraphVar(BIPED_OBJECT aeBipedObject, const BSFixedString & arVariable, int aiValue);
    static void AttachToSkeleton(NiNode * apSkeleton, NiAVObject * apSkin, NiNode * apParentNode, bool abShowWarnings);
    static void AddMissingBones(NiNode * apSkeleton, NiAVObject * apSkin, NiNode * apParentNode);
    static NiAVObject * LoadAndAttachAddOn(TESModel * apModel, BIPED_OBJECT aeAttachmentType, TESObjectREFR * apRequester, BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> & apBiped, NiAVObject * apObj3D);
    static void AddAddonNodes(NiNode * apClonedFrom, NiNode * apNode, BIPED_OBJECT aeAttachmentType, TESObjectREFR * apRequester, BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> & apBiped);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetRequester() { return hActorRef; }
    static BSLightingShaderProperty * GetLightingProperty(NiAVObject * apObj);
    static BSLightingShaderProperty * GetSkinBipedObject(NiAVObject * apObj);
    static unsigned int GetSkinModelFlags(NiAVObject * apObj);
    static bool FindSkinnedNode(NiAVObject * apAVObject);
    static NiExtraData * FindParentExtra(NiAVObject * ap3D);
    static void AttachToParent(NiNode * apSkeleton, NiNode * apNode, NiNode * apClonedFromNode, BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> & apBiped, BIPED_OBJECT aeBipedObject);
    static BIPED_OBJECT GetBipedObject(TESObjectREFR * apActor, TESForm * apItem, BGSEquipIndex aEquipIndex);
    static BGSEquipIndex GetBipedObjectEquipIndex(TESObjectREFR *, TESForm *, BIPED_OBJECT);
    NiAVObject * ApplySkinnedObjects(NiNode * apClone, BIPED_OBJECT aeBipedObject, bool abFirstPerson);
    void BuildObjectArray(BSTArray<BGSObjectInstance, BSTArrayHeapAllocator> & arObjectArray);
    static void InitHavok(BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> & apBiped, BIPED_OBJECT aeBipedObject, NiAVObject * ap3d);
    void HideShowBufferedSkin(NiAVObject * apObj, BIPED_OBJECT aeBipedObject, bool abFirstPerson);
    void HideShowSkinParts(BSTriShape * apTri, BIPED_OBJECT aeBipedObject, bool abFirstPerson);
    void HideHeadExtraGeometry(BIPED_OBJECT aeBipedObject);
    void HideHeadTri(NiAVObject * apObj, BIPED_OBJECT aeBipedObject);
protected:
    NiAVObject * AttachSkinnedObject(NiNode * apNode, NiNode * apParentNode, BIPED_OBJECT aeBipedObject, bool abFirstPerson);
    void AdjustSkinComplexion(NiAVObject * apObj, BIPED_OBJECT aeBipedObject);
private:
    bool CreateAnimationGraphManagerHolder(const BIPED_OBJECT aeSlotC, TESObjectREFR & arParentHolder);
    bool RetrieveProjectForBipedSlot(BIPED_OBJECT aeSlot, BSFixedString & arProjectPath);
    NiNode * pRoot;  // 0x8
    BIPOBJECT object[44];  // 0x10
    BIPOBJECT bufferedObjects[44];  // 0xf30
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActorRef;  // 0x1e50
};

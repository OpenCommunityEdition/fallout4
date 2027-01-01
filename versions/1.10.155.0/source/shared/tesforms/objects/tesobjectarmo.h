#pragma once
#include "bscore/bsttuple.h"
#include "bscore/bstarray.h"
#include "shared/formcomponents/bgsattachparentarray.h"
#include "shared/formcomponents/bgsbipedobjectform.h"
#include "shared/formcomponents/bgsblockbashdata.h"
#include "shared/formcomponents/bgsdestructibleobjectform.h"
#include "shared/formcomponents/bgsequiptype.h"
#include "shared/formcomponents/bgsinstancenamingrulesform.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/bgspickupputdownsounds.h"
#include "shared/formcomponents/tesbipedmodelform.h"
#include "shared/formcomponents/tesdescription.h"
#include "shared/formcomponents/tesenchantableform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/formcomponents/tesraceform.h"
#include "shared/misc/bipedanimdef.h"
#include "shared/tesforms/character/tesnpcdef.h"
#include "shared/tesforms/objects/tesobject.h"

class ActorValueInfo;
class BGSKeyword;
class BGSMaterialSwap;
class BSTArrayHeapAllocator;
class BipedAnim;
class EnchantmentItem;
class TESFile;
class TESForm;
class TESObjectARMA;
class TESObjectARMO;
class TESRace;
template <class T, class U> struct BSTTuple;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BGSObjectInstanceT;
template <class T> class BSSimpleList;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BGSTypedFormValuePair { union SharedVal; }

class TESObjectARMO : public TESBoundObject, public TESFullName, public TESRaceForm, public TESEnchantableForm, public BGSDestructibleObjectForm, public BGSPickupPutdownSounds, public TESBipedModelForm, public BGSEquipType, public BGSBipedObjectForm, public BGSBlockBashData, public BGSKeywordForm, public TESDescription, public BGSInstanceNamingRulesForm {
public:
    struct InstanceData : public TBO_InstanceData {
        InstanceData();
        virtual ~InstanceData();
        const TESObjectARMO::InstanceData &operator=(const TESObjectARMO::InstanceData &arData);
        void Clear();
        void Load(TESFile *apFile);
        virtual BGSKeywordForm *GetKeywordData() const;
        virtual void CreateKeywordData();
        virtual void DeleteKeywordData();
        virtual BGSBlockBashData *GetBlockBashData() const;
        virtual void CreateBlockBashData();
        virtual void DeleteBlockBashData();
        virtual BSTArray<EnchantmentItem *, BSTArrayHeapAllocator> *GetEnchantmentArray() const;
        virtual void CreateEnchantmentArray();
        virtual void DeleteEnchantmentArray();
        virtual BSTArray<BGSMaterialSwap *, BSTArrayHeapAllocator> *GetMaterialSwapArray() const;
        virtual void CreateMaterialSwapArray();
        virtual void DeleteMaterialSwapArray();
        virtual float GetWeight() const;
        virtual int GetValue() const;
        virtual unsigned int GetHealth() const;
        virtual float GetColorRemappingIndex() const;

        template <class Functor>
        void ForEachDamageType(Functor &arFunc) const { BGSTypedFormValuePair::ForEachPair(arFunc, pDamageTypesA); }
        template <class Functor>
        void ForEachDamageType(const Functor &arFunc) const { BGSTypedFormValuePair::ForEachPair(arFunc, pDamageTypesA); }
        template <class Functor>
        void ForEachActorValue(const Functor &arFunc) const { BGSTypedFormValuePair::ForEachPair(arFunc, pActorValuesA); }

        BSTArray<EnchantmentItem *, BSTArrayHeapAllocator> *pEnchantments;
        BSTArray<BGSMaterialSwap *, BSTArrayHeapAllocator> *pMaterialSwapA;
        BGSBlockBashData *pBlockBashData;
        BGSKeywordForm *pKeywords;
        BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> *pDamageTypesA;
        BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> *pActorValuesA;
        float fWeight;
        float fColorRemappingIndex;
        unsigned int uiValue;
        unsigned int uiHealth;
        STAGGER_MAGNITUDE eStaggerRating;
        unsigned short usRating;
        unsigned short usIndex;
    };
    class ArmorAddon {
    public:
        ArmorAddon(unsigned short aiValue, TESObjectARMA *apAA) : usIndex(aiValue), pArmorAddon(apAA) {}
        ArmorAddon(TESObjectARMA *);
        ArmorAddon();
        bool operator==(const TESObjectARMO::ArmorAddon &);
        unsigned short QIndex() const { return usIndex; }
        void SetIndex(unsigned short);
        TESObjectARMA *QArmorAddon() const { return pArmorAddon; }
        void SetArmorAddon(TESObjectARMA *apAA) { pArmorAddon = apAA; }
    protected:
        unsigned short usIndex;
        TESObjectARMA *pArmorAddon;
    };
    struct ARMOComponentLoad {
        ARMOComponentLoad() : uiValue(0), fWeight(0.0f), uiHealth(0) {}
        unsigned int uiValue;
        float fWeight;
        unsigned int uiHealth;
    };
    typedef BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator> ArmorModelArray;
    virtual TBO_InstanceData *CreateInstanceData(const TBO_InstanceData *apCopyFrom) const;
    virtual const TESObjectARMO::InstanceData *GetBaseInstanceData() const { return &data; }
    TESObjectARMO();
    virtual ~TESObjectARMO();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile *apFile);
    virtual void Copy(TESForm *apCopy);
    void CopyHelper(TESObjectARMO *apCopy);
    void CopyFromTemplate();
    virtual TESFile *GetDescriptionOwnerFile() const { return pTemplate ? pTemplate->GetFile(-1) : GetFile(-1); }
    virtual void InitItemImpl();
    static void AddToBiped(const BGSObjectInstanceT<TESObjectARMO> &arArmor, TESRace *apRace, const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> &aspBiped, SEX aeSex, unsigned short auiIndex);
    void BuildDefaultModelList(BSSimpleList<const char *> &arList, SEX aeSex);
    const BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator> *GetModelArray() const { return &ModelArray; }
    bool UseArmor(TESRace *apRace);
    bool UseModel(TESRace *apRace, int aiIndex);
    bool GetShield(BIPED_OBJECT aeShieldObject) const;
    virtual BGSKeyword *GetDefaultKeyword() const;
    float GetArmorRating(const TESObjectARMO::InstanceData *apinst) const { return apinst ? apinst->usRating : data.usRating; }
    bool Protects(const ActorValueInfo &arCondition, bool abOnly) const;
    unsigned short GetCalculatedArmorRating(const TESObjectARMO::InstanceData *apinst) const {
        return apinst ? apinst->usRating : data.usRating;
    }
    void SetArmorRating(unsigned short);
    void SetStaggerRating(STAGGER_MAGNITUDE);
    const unsigned short GetArmorAddonIndex(const TESObjectARMO::InstanceData *apInst) const {
        return apInst ? apInst->usIndex : data.usIndex;
    }
    void SetArmorAddonIndex(unsigned short);
    STAGGER_MAGNITUDE GetStaggerRating(const TESObjectARMO::InstanceData *apinst) const {
        return apinst ? apinst->eStaggerRating : data.eStaggerRating;
    }
    float GetFormWeight() const { return data.fWeight; }
    void SetFormWeight(float);
    unsigned int GetFormValue() const { return data.uiValue; }
    void SetFormValue(unsigned int);
    unsigned int GetFormHealth() const { return data.uiHealth; }
    void SetFormHealth(unsigned int);
    TESObjectARMO *QTemplate() const;
    virtual float GetDesirability(TBO_InstanceData *apInstanceData, const TESForm *apUser) const;
    static const unsigned int uiTypeID = ARMO_ID;
protected:
    TESObjectARMO::InstanceData data;
    BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator> ModelArray;
    TESObjectARMO *pTemplate;
    BGSAttachParentArray AttachParents;
};

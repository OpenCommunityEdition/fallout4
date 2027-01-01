#pragma once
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
        const TESObjectARMO::InstanceData & operator=(const TESObjectARMO::InstanceData & arData);
        void Clear();
        void Load(TESFile * apFile);
        virtual BGSKeywordForm * GetKeywordData() const;
        virtual void CreateKeywordData();
        virtual void DeleteKeywordData();
        virtual BGSBlockBashData * GetBlockBashData() const;
        virtual void CreateBlockBashData();
        virtual void DeleteBlockBashData();
        virtual BSTArray<EnchantmentItem *, BSTArrayHeapAllocator> * GetEnchantmentArray() const;
        virtual void CreateEnchantmentArray();
        virtual void DeleteEnchantmentArray();
        virtual BSTArray<BGSMaterialSwap *, BSTArrayHeapAllocator> * GetMaterialSwapArray() const;
        virtual void CreateMaterialSwapArray();
        virtual void DeleteMaterialSwapArray();
        virtual float GetWeight() const;
        virtual int GetValue() const;
        virtual unsigned int GetHealth() const;
        virtual float GetColorRemappingIndex() const;
        BSTArray<EnchantmentItem *, BSTArrayHeapAllocator> * pEnchantments;  // 0x10
        BSTArray<BGSMaterialSwap *, BSTArrayHeapAllocator> * pMaterialSwapA;  // 0x18
        BGSBlockBashData * pBlockBashData;  // 0x20
        BGSKeywordForm * pKeywords;  // 0x28
        BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> * pDamageTypesA;  // 0x30
        BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> * pActorValuesA;  // 0x38
        float fWeight;  // 0x40
        float fColorRemappingIndex;  // 0x44
        unsigned int uiValue;  // 0x48
        unsigned int uiHealth;  // 0x4c
        STAGGER_MAGNITUDE eStaggerRating;  // 0x50
        unsigned short usRating;  // 0x54
        unsigned short usIndex;  // 0x56
    };
    class ArmorAddon {
    public:
        ArmorAddon(unsigned short aiValue, TESObjectARMA * apAA);
        ArmorAddon(TESObjectARMA *);
        ArmorAddon();
        bool operator==(const TESObjectARMO::ArmorAddon &);
        unsigned short QIndex() const;
        void SetIndex(unsigned short);
        TESObjectARMA * QArmorAddon() const;
        void SetArmorAddon(TESObjectARMA * apAA);
    protected:
        unsigned short usIndex;  // 0x0
        TESObjectARMA * pArmorAddon;  // 0x8
    };
    struct ARMOComponentLoad {
        ARMOComponentLoad();
        unsigned int uiValue;  // 0x0
        float fWeight;  // 0x4
        unsigned int uiHealth;  // 0x8
    };
    typedef BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator> ArmorModelArray;
    virtual TBO_InstanceData * CreateInstanceData(const TBO_InstanceData * apCopyFrom) const;
    virtual const TESObjectARMO::InstanceData * GetBaseInstanceData() const;
    TESObjectARMO();
    virtual ~TESObjectARMO();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile * apFile);
    virtual void Copy(TESForm * apCopy);
    void CopyHelper(TESObjectARMO * apCopy);
    void CopyFromTemplate();
    virtual TESFile * GetDescriptionOwnerFile() const;
    virtual void InitItemImpl();
    static void AddToBiped(const BGSObjectInstanceT<TESObjectARMO> & arArmor, TESRace * apRace, const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> & aspBiped, SEX aeSex, unsigned short auiIndex);
    void BuildDefaultModelList(BSSimpleList<const char *> & arList, SEX aeSex);
    const BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator> * GetModelArray() const;
    bool UseArmor(TESRace * apRace);
    bool UseModel(TESRace * apRace, int aiIndex);
    bool GetShield(BIPED_OBJECT aeShieldObject) const;
    virtual BGSKeyword * GetDefaultKeyword() const;
    float GetArmorRating(const TESObjectARMO::InstanceData * apinst) const;
    bool Protects(const ActorValueInfo & arCondition, bool abOnly) const;
    unsigned short GetCalculatedArmorRating(const TESObjectARMO::InstanceData * apinst) const;
    void SetArmorRating(unsigned short);
    void SetStaggerRating(STAGGER_MAGNITUDE);
    const unsigned short GetArmorAddonIndex(const TESObjectARMO::InstanceData * apInst) const;
    void SetArmorAddonIndex(unsigned short);
    STAGGER_MAGNITUDE GetStaggerRating(const TESObjectARMO::InstanceData * apinst) const;
    float GetFormWeight() const;
    void SetFormWeight(float);
    unsigned int GetFormValue() const;
    void SetFormValue(unsigned int);
    unsigned int GetFormHealth() const;
    void SetFormHealth(unsigned int);
    TESObjectARMO * QTemplate() const;
    virtual float GetDesirability(TBO_InstanceData * apInstanceData, const TESForm * apUser) const;
    static const unsigned int uiTypeID;
protected:
    TESObjectARMO::InstanceData data;  // 0x250
    BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator> ModelArray;  // 0x2a8
    TESObjectARMO * pTemplate;  // 0x2c0
    BGSAttachParentArray AttachParents;  // 0x2c8
};

#pragma once
#include "bscore/bstarray.h"
#include "shared/formcomponents/bgsbipedobjectform.h"
#include "shared/formcomponents/bgsmodelmaterialswap.h"
#include "shared/formcomponents/tesraceform.h"
#include "shared/tesforms/character/tesnpcdef.h"
#include "shared/tesforms/objects/tesobject.h"

class BGSArtObject;
class BGSFootstepSet;
class BGSListForm;
class BGSTextureSet;
class BSFixedString;
class BSTArrayHeapAllocator;
class BipedAnim;
class NiPoint3;
class TESFile;
class TESForm;
class TESModel;
class TESObjectARMO;
class TESObjectREFR;
class TESRace;
struct OBJ_ARMA_OLD;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BGSObjectInstanceT;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

struct OBJ_ARMA_OLD {
    unsigned char cPriority;  // 0x0
    unsigned char cModelRange[2];  // 0x1
    unsigned char cUnused[2];  // 0x3
    unsigned char cSoundValue;  // 0x5
    float fWeaponAdjust;  // 0x8
};

struct OBJ_ARMA {
    OBJ_ARMA(OBJ_ARMA_OLD aOAO);
    OBJ_ARMA();
    unsigned char cPriorityA[2];  // 0x0
    unsigned char cModelRange[2];  // 0x2
    unsigned char cUnused[2];  // 0x4
    unsigned char cSoundValue;  // 0x6
    float fWeaponAdjust;  // 0x8
};

class TESObjectARMA : public TESObject, public TESRaceForm, public BGSBipedObjectForm {
public:
    TESObjectARMA();
    virtual ~TESObjectARMA();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile * apFile);
    bool UseModel(TESRace * apRace);
    virtual void InitItemImpl();
    void AddToBiped(const BGSObjectInstanceT<TESObjectARMO> & arArmor, const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> & aspBiped, SEX aeSex);
    TESModel * GetBipedTESModel(SEX aSex);
    static TESModel * GetBipedTESModel(TESForm * apObj, TESObjectREFR * apRef);
    TESModel * GetBipedTESModel1stPerson(SEX aSex);
    const char * GetBipedModel(SEX aeSex);
    TESModel * GetFacebonesTESModel(SEX aSex);
    void SetBipedModel(SEX aeSex, const char * apModelName);
    void UpdateBipedFacebonesModel(SEX aSex, bool aSearchResources);
    bool ImportBoneScaleModifiers(SEX aeSex, bool aClearIfNotFound);
    void SetPriority(SEX, unsigned char);
    unsigned char GetPriority(SEX aeSex) const;
    const BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable> * QScaleModifiers(SEX aeSex) const;
    void SetWeaponAdjust(float);
    float QWeaponAdjust() const;
    void UpdateRangeValues();
    unsigned char QModelCount(SEX) const;
    unsigned int GetTextureCount(SEX aeSex) const;
    void SetSkinTexture(SEX);
    BGSTextureSet * QSkinTexture(SEX aeSex) const;
    void SetSkinTextureSwapList(SEX);
    BGSListForm * QSkinTextureSwapList(SEX);
    void SetFootstepSet(BGSFootstepSet *);
    BGSFootstepSet * QFootstepSet() const;
    void SetArtObject(BGSArtObject *);
    BGSArtObject * QArtObject() const;
    unsigned char QSoundValue() const;
    bool QNoUnderarmorScaling() const;
    void SetNoUnderarmorScaling(bool);
protected:
    OBJ_ARMA data;  // 0x40
    BGSModelMaterialSwap bipedModel[2];  // 0x50
    BGSModelMaterialSwap bipedModelFacebones[2];  // 0xd0
    BGSModelMaterialSwap bipedModel1stPerson[2];  // 0x150
    BGSTextureSet * pSkinTexturesA[2];  // 0x1d0
    BGSListForm * pSkinTextureSwapListsA[2];  // 0x1e0
    BSTArray<TESRace *, BSTArrayHeapAllocator> AdditionalRaces;  // 0x1f0
    BGSFootstepSet * pFootstepSet;  // 0x208
    BGSArtObject * pArtObject;  // 0x210
    BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable> * pScaleModifiers[2];  // 0x218
};

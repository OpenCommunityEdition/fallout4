#pragma once
#include "bscore/bstscattertable.h"
#include "bscore/bsthashmap.h"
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
    unsigned char cPriority;
    unsigned char cModelRange[2];
    unsigned char cUnused[2];
    unsigned char cSoundValue;
    float fWeaponAdjust;
};

struct OBJ_ARMA {
    OBJ_ARMA(OBJ_ARMA_OLD aOAO) {
        unsigned char ucPriority = aOAO.cPriority;
        cPriorityA[1] = ucPriority;
        cPriorityA[0] = ucPriority;
        cModelRange[0] = aOAO.cModelRange[0];
        cModelRange[1] = aOAO.cModelRange[1];
        cUnused[0] = aOAO.cUnused[0];
        cUnused[1] = aOAO.cUnused[1];
        cSoundValue = aOAO.cSoundValue;
        fWeaponAdjust = aOAO.fWeaponAdjust;
    }
    OBJ_ARMA() {
        cPriorityA[0] = 0;
        cPriorityA[1] = 0;
        cModelRange[0] = 0;
        cModelRange[1] = 0;
        cUnused[0] = 0;
        cUnused[1] = 0;
        cSoundValue = 0;
        fWeaponAdjust = 0.0f;
    }
    unsigned char cPriorityA[2];
    unsigned char cModelRange[2];
    unsigned char cUnused[2];
    unsigned char cSoundValue;
    float fWeaponAdjust;
};

class TESObjectARMA : public TESObject, public TESRaceForm, public BGSBipedObjectForm {
public:
    TESObjectARMA();
    virtual ~TESObjectARMA();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile *apFile);
    bool UseModel(TESRace *apRace);
    virtual void InitItemImpl();
    void AddToBiped(const BGSObjectInstanceT<TESObjectARMO> &arArmor, const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> &aspBiped, SEX aeSex);
    TESModel *GetBipedTESModel(SEX aSex);
    static TESModel *GetBipedTESModel(TESForm *apObj, TESObjectREFR *apRef);
    TESModel *GetBipedTESModel1stPerson(SEX aSex);
    const char *GetBipedModel(SEX aeSex);
    TESModel *GetFacebonesTESModel(SEX aSex);
    void SetBipedModel(SEX aeSex, const char *apModelName);
    void UpdateBipedFacebonesModel(SEX aSex, bool aSearchResources);
    bool ImportBoneScaleModifiers(SEX aeSex, bool aClearIfNotFound);
    void SetPriority(SEX, unsigned char);
    unsigned char GetPriority(SEX aeSex) const { return data.cPriorityA[aeSex]; }
    const BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable> *QScaleModifiers(SEX aeSex) const { return pScaleModifiers[aeSex]; }
    void SetWeaponAdjust(float);
    float QWeaponAdjust() const;
    void UpdateRangeValues();
    unsigned char QModelCount(SEX) const;
    unsigned int GetTextureCount(SEX aeSex) const;
    void SetSkinTexture(SEX);
    BGSTextureSet *QSkinTexture(SEX aeSex) const { return pSkinTexturesA[aeSex]; }
    void SetSkinTextureSwapList(SEX);
    BGSListForm *QSkinTextureSwapList(SEX);
    void SetFootstepSet(BGSFootstepSet *);
    BGSFootstepSet *QFootstepSet() const { return pFootstepSet; }
    void SetArtObject(BGSArtObject *);
    BGSArtObject *QArtObject() const { return pArtObject; }
    unsigned char QSoundValue() const;
    bool QNoUnderarmorScaling() const { return (GetFormFlags() >> 6) & 1; }
    void SetNoUnderarmorScaling(bool);
protected:
    OBJ_ARMA data;
    BGSModelMaterialSwap bipedModel[2];
    BGSModelMaterialSwap bipedModelFacebones[2];
    BGSModelMaterialSwap bipedModel1stPerson[2];
    BGSTextureSet *pSkinTexturesA[2];
    BGSListForm *pSkinTextureSwapListsA[2];
    BSTArray<TESRace *, BSTArrayHeapAllocator> AdditionalRaces;
    BGSFootstepSet *pFootstepSet;
    BGSArtObject *pArtObject;
    BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable> *pScaleModifiers[2];
};

#pragma once
#include "bscore/bstarray.h"
#include "shared/formcomponents/tesform.h"
#include "bscore/bsttuple.h"
#include "bscore/bsscraparray.h"
#include "shared/extradata/containeritemextra.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesformdef.h"

class BGSKeyword;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class ContainerItemExtra;
class TESBoundObject;
class TESForm;
class TESGlobal;
class TESLeveledList;
class TESObjectREFR;
struct CALCED_OBJECT;
struct INSTANCE_FILTER;
struct LEVELED_OBJECT;
template <class T, class U> class BSTArray;
template <class T, class U> struct BSTTuple;
template <class T> class BSScrapArray;
namespace BGSTypedFormValuePair { union SharedVal; }

struct INSTANCE_FILTER {
    INSTANCE_FILTER() : uiLevelOverride(0), cTierStartLevel(0), cAltLevelsPerTier(0), bEpic(false) {}
    bool IsDefault() const { return uiLevelOverride == 0 && cTierStartLevel == 0 && cAltLevelsPerTier == 0 && KeywordChanceA.QEmpty(); }
    const INSTANCE_FILTER &operator=(const INSTANCE_FILTER &arSource);
    bool operator==(const INSTANCE_FILTER &arComp) const;
    void AddKeywordChance(BGSKeyword *apKeyword, unsigned int auiChance);
    unsigned int GetKeywordChance(BGSKeyword *apKeyword) const;

    template <class Functor>
    void ForEachKeywordChance(const Functor &arFunc) const {
        for (unsigned int i = 0; i < KeywordChanceA.QSize(); ++i) {
            if (arFunc(KeywordChanceA[i].First, KeywordChanceA[i].Second) == BSContainer::Stop)
                i = KeywordChanceA.QSize();
        }
    }

    unsigned int uiLevelOverride;
    unsigned char cTierStartLevel;
    unsigned char cAltLevelsPerTier;
    bool bEpic;
private:
    BSScrapArray<BSTTuple<BGSKeyword *, unsigned int> > KeywordChanceA;
};

struct CALCED_OBJECT {
    CALCED_OBJECT(const CALCED_OBJECT &arCopy) { *this = arCopy; }
    CALCED_OBJECT() : pObject(0), pOverrideName(0), iCount(0) {}
    const CALCED_OBJECT &operator=(const CALCED_OBJECT &aC);
    TESBoundObject *pObject;
    const char *pOverrideName;
    int iCount;
    ContainerItemExtra ItemExtra;
    INSTANCE_FILTER InstanceFilter;
};

struct LEVELED_OBJECT_FILE {
    unsigned short sLevel;
    unsigned int iFormID;
    unsigned short sCount;
    unsigned char cChanceNone;
};

struct LEVELED_OBJECT {
    LEVELED_OBJECT(TESForm *apForm, unsigned short asCount, unsigned short asLevel, ContainerItemExtra *apItemExtra,
                   unsigned char acChanceNone)
        : pForm(apForm), pItemExtra(apItemExtra), sCount(asCount), sLevel(asLevel), cChanceNone(acChanceNone) {}
    LEVELED_OBJECT() : pForm(0), pItemExtra(0), sCount(1), sLevel(1), cChanceNone(0) {}
    ~LEVELED_OBJECT();
    void Swap(LEVELED_OBJECT &arObj);
    void CopyFrom(const LEVELED_OBJECT &arObj);
    TESForm *pForm;
    ContainerItemExtra *pItemExtra;
    unsigned short sCount;
    unsigned short sLevel;
    unsigned char cChanceNone;
};

enum class LeveledListAllBelowForce {
    NEVER = -1,
    DEFAULT,
    ALWAYS,
    SHIFT_UP,
};

class TESLeveledList : public BaseFormComponent {
public:
    virtual unsigned char GetChanceNone();
    virtual bool GetMultCalc();
    virtual int GetMaxLevelDifference() { return 0; }
    virtual const char *GetOverrideName() { return 0; }
#ifdef BETAVERSION
    virtual void ErrorCheckList(TESForm *apOwner) const;
#endif
    virtual bool GetCanContainFormsOfType(ENUM_FORM_ID) const = 0;
    TESLeveledList();
    virtual ~TESLeveledList();
    static unsigned int GetComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    void SetChanceNone(unsigned char acChance);
    bool GetCalcAllBelow();
    void SetCalcAllBelow(bool abAllBelow);
    void SetMultCalc(bool abVal);
    bool GetUseAll();
    void SetUseAll(bool abVal);
    TESGlobal *GetSpecialGlobal() const;
    void SetSpecialGlobal(TESGlobal *apGlobal);
    TESGlobal *GetChanceGlobal();
    void SetChanceGlobal(TESGlobal *);
    unsigned char QLeveledListSize() const { return ucBaseListCount; }
    unsigned char QScriptAddedListSize() const { return ucScriptListCount; }
    unsigned int QMaxListIndex() const { return 255; }
    BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal> > *QKeywordChanceData() const {
        return pKeywordChanceA;
    }
    void AddKeywordChancesToInstanceFilter(INSTANCE_FILTER &arFilter) const;
    void FreeLeveledList();
    LEVELED_OBJECT *AddLeveledObject(unsigned short asLevel, unsigned short asCount, unsigned char acChanceNone, TESForm *apForm,
                                     ContainerItemExtra *apExtra);
    void CalculateCurrentFormList(unsigned short asLevel, unsigned short asCount, BSScrapArray<CALCED_OBJECT> &arOutCont,
                                  LeveledListAllBelowForce aeAllBelowForce, bool abClampToPlayer, INSTANCE_FILTER *apInstanceFilter,
                                  const char *apOverrideName);
    void CalculateCurrentFormListForRef(TESObjectREFR *apRef, BSScrapArray<CALCED_OBJECT> &arOutCont, bool abLegendary);
    void RemoveArrayIndices(const BSScrapArray<unsigned char> &arIndices);
    void AppendPointerToScriptAddedList(LEVELED_OBJECT *apObj);
    static TESLeveledList *AddCalcedObject(BSScrapArray<CALCED_OBJECT> &arCont, TESBoundObject *apObject, int aiCount,
                                           const ContainerItemExtra *apExtra, const INSTANCE_FILTER *apInstanceFilter,
                                           const char *apOverrideName);
    static void MultiplyCounts(BSScrapArray<CALCED_OBJECT> &arCont, int aiCount);
    static void CombineCalcedObjects(BSScrapArray<CALCED_OBJECT> &arCont, const BSScrapArray<CALCED_OBJECT> &arInCont);
    virtual void CopyComponent(BaseFormComponent *apCopyFC);
    virtual void InitComponent(TESForm *apOwner);
    static TESLeveledList *GetFormAsLeveledList(TESForm *apForm);
    bool HasObject(unsigned int aiFormID) {
        return ForEachNonListFormRecursive([&aiFormID](TESForm *apForm) -> BSContainer::ForEachResult {
                   return apForm->GetFormID() == aiFormID ? BSContainer::Stop : BSContainer::Continue;
               }) == BSContainer::Stop;
    }
    void RemoveAllScriptAddedLeveledObjects();
    void AddScriptAddedLeveledObject(TESForm *apOwner, unsigned short asLevel, unsigned short asCount, TESForm *apForm);
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    void Revert(BGSLoadFormBuffer *apLoadGameBuffer);
protected:
    const LEVELED_OBJECT *GetLeveledList() const { return pLeveledListA; }
    LEVELED_OBJECT *GetLeveledList() { return pLeveledListA; }
    void CalculateCurrentForm(unsigned short asLevel, TESForm *&apOutForm, unsigned short &asOutCount, ContainerItemExtra *&apOutExtra,
                              INSTANCE_FILTER &arOutInstanceFilter, bool abRecurse, LeveledListAllBelowForce aeAllBelowForce,
                              bool abEpicLoot, bool abClampToPlayer);
    void AllocateNewLeveledListArray(unsigned char auiCount) {
        if (!pLeveledListA) {
            pLeveledListA = new LEVELED_OBJECT[auiCount];
            memset(pLeveledListA, 0, auiCount * sizeof(LEVELED_OBJECT));
            ucBaseListCount = auiCount;
        }
    }
public:
    // Goes into the lists that are in this one.
    template <class Functor>
    BSContainer::ForEachResult ForEachNonListFormRecursive(const Functor &arFunc) const {
        BSContainer::ForEachResult eresult = BSContainer::Continue;
        for (unsigned int i = 0; i < ucBaseListCount && eresult == BSContainer::Continue; ++i) {
            if (pLeveledListA[i].pForm) {
                TESLeveledList *plist = GetFormAsLeveledList(pLeveledListA[i].pForm);
                if (plist)
                    eresult = plist->ForEachNonListFormRecursive(arFunc);
                else
                    eresult = arFunc(pLeveledListA[i].pForm);
            }
        }
        return eresult;
    }
public:
    static const unsigned int uiComponentType = 'LVLC';
protected:
    TESGlobal *pChanceGlobal;
    BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal> > *pKeywordChanceA;
    LEVELED_OBJECT *pLeveledListA;
    LEVELED_OBJECT **pScriptAddedListA;
    unsigned char ucScriptListCount;
    unsigned char ucBaseListCount;
    unsigned char cChanceNone;
    unsigned char cLLFlags;
    unsigned char cMaxUseAllCount;
#ifdef BETAVERSION
public:
    bool ListContainsFormIDRecursive(unsigned int auiFormID) const;
#endif
};

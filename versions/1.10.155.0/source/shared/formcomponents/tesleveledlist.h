#pragma once
#include "bscore/bsscraparray.h"
#include "shared/extradata/containeritemextra.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesformdef.h"

class BGSKeyword;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BSTArrayHeapAllocator;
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
    INSTANCE_FILTER();
    bool IsDefault() const;
    const INSTANCE_FILTER & operator=(const INSTANCE_FILTER & arSource);
    bool operator==(const INSTANCE_FILTER & arComp) const;
    void AddKeywordChance(BGSKeyword * apKeyword, unsigned int auiChance);
    unsigned int GetKeywordChance(BGSKeyword * apKeyword) const;
    unsigned int uiLevelOverride;  // 0x0
    unsigned char cTierStartLevel;  // 0x4
    unsigned char cAltLevelsPerTier;  // 0x5
    bool bEpic;  // 0x6
private:
    BSScrapArray<BSTTuple<BGSKeyword *, unsigned int> > KeywordChanceA;  // 0x8
};

struct CALCED_OBJECT {
    CALCED_OBJECT(const CALCED_OBJECT & arCopy);
    CALCED_OBJECT();
    const CALCED_OBJECT & operator=(const CALCED_OBJECT & aC);
    TESBoundObject * pObject;  // 0x0
    const char * pOverrideName;  // 0x8
    int iCount;  // 0x10
    ContainerItemExtra ItemExtra;  // 0x18
    INSTANCE_FILTER InstanceFilter;  // 0x30
};

struct LEVELED_OBJECT_FILE {
    unsigned short sLevel;  // 0x0
    unsigned int iFormID;  // 0x4
    unsigned short sCount;  // 0x8
    unsigned char cChanceNone;  // 0xa
};

struct LEVELED_OBJECT {
    LEVELED_OBJECT(TESForm * apForm, unsigned short asCount, unsigned short asLevel, ContainerItemExtra * apItemExtra, unsigned char acChanceNone);
    LEVELED_OBJECT();
    ~LEVELED_OBJECT();
    void Swap(LEVELED_OBJECT & arObj);
    void CopyFrom(const LEVELED_OBJECT & arObj);
    TESForm * pForm;  // 0x0
    ContainerItemExtra * pItemExtra;  // 0x8
    unsigned short sCount;  // 0x10
    unsigned short sLevel;  // 0x12
    unsigned char cChanceNone;  // 0x14
};

enum LeveledListAllBelowForce {
    NEVER = -1,
    DEFAULT,
    ALWAYS,
    SHIFT_UP,
};

class TESLeveledList : public BaseFormComponent {
public:
    virtual unsigned char GetChanceNone();
    virtual bool GetMultCalc();
    virtual int GetMaxLevelDifference();
    virtual const char * GetOverrideName();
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
    TESGlobal * GetSpecialGlobal() const;
    void SetSpecialGlobal(TESGlobal * apGlobal);
    TESGlobal * GetChanceGlobal();
    void SetChanceGlobal(TESGlobal *);
    unsigned char QLeveledListSize() const;
    unsigned char QScriptAddedListSize() const;
    unsigned int QMaxListIndex() const;
    BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> * QKeywordChanceData() const;
    void AddKeywordChancesToInstanceFilter(INSTANCE_FILTER & arFilter) const;
    void FreeLeveledList();
    LEVELED_OBJECT * AddLeveledObject(unsigned short asLevel, unsigned short asCount, unsigned char acChanceNone, TESForm * apForm, ContainerItemExtra * apExtra);
    void CalculateCurrentFormList(unsigned short asLevel, unsigned short asCount, BSScrapArray<CALCED_OBJECT> & arOutCont, LeveledListAllBelowForce aeAllBelowForce, bool abClampToPlayer, INSTANCE_FILTER * apInstanceFilter, const char * apOverrideName);
    void CalculateCurrentFormListForRef(TESObjectREFR * apRef, BSScrapArray<CALCED_OBJECT> & arOutCont, bool abLegendary);
    void RemoveArrayIndices(const BSScrapArray<unsigned char> & arIndices);
    void AppendPointerToScriptAddedList(LEVELED_OBJECT * apObj);
    static TESLeveledList * AddCalcedObject(BSScrapArray<CALCED_OBJECT> & arCont, TESBoundObject * apObject, int aiCount, const ContainerItemExtra * apExtra, const INSTANCE_FILTER * apInstanceFilter, const char * apOverrideName);
    static void MultiplyCounts(BSScrapArray<CALCED_OBJECT> & arCont, int aiCount);
    static void CombineCalcedObjects(BSScrapArray<CALCED_OBJECT> & arCont, const BSScrapArray<CALCED_OBJECT> & arInCont);
    virtual void CopyComponent(BaseFormComponent * apCopyFC);
    virtual void InitComponent(TESForm * apOwner);
    static TESLeveledList * GetFormAsLeveledList(TESForm * apForm);
    bool HasObject(unsigned int aiFormID);
    void RemoveAllScriptAddedLeveledObjects();
    void AddScriptAddedLeveledObject(TESForm * apOwner, unsigned short asLevel, unsigned short asCount, TESForm * apForm);
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void Revert(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    const LEVELED_OBJECT * GetLeveledList() const;
    LEVELED_OBJECT * GetLeveledList();
    void CalculateCurrentForm(unsigned short asLevel, TESForm *& apOutForm, unsigned short & asOutCount, ContainerItemExtra *& apOutExtra, INSTANCE_FILTER & arOutInstanceFilter, bool abRecurse, LeveledListAllBelowForce aeAllBelowForce, bool abEpicLoot, bool abClampToPlayer);
    void AllocateNewLeveledListArray(unsigned char auiCount);
public:
    static const unsigned int uiComponentType;
protected:
    TESGlobal * pChanceGlobal;  // 0x8
    BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> * pKeywordChanceA;  // 0x10
    LEVELED_OBJECT * pLeveledListA;  // 0x18
    LEVELED_OBJECT ** pScriptAddedListA;  // 0x20
    unsigned char ucScriptListCount;  // 0x28
    unsigned char ucBaseListCount;  // 0x29
    unsigned char cChanceNone;  // 0x2a
    unsigned char cLLFlags;  // 0x2b
    unsigned char cMaxUseAllCount;  // 0x2c
};

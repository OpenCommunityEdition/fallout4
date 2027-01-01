#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bstcaseinsensitivestringmap.h"
#include "bssystem/bsfixedstring.h"
#include "shared/misc/niformarray.h"

class BGSAction;
class BGSActionData;
class BSFixedString;
class BSTArrayHeapAllocator;
class IDLE_ANIM_ROOT;
class NiAVObject;
class NiFormArray;
class TESForm;
class TESIdleForm;
class TESIdleManager;
class TESObjectREFR;
struct EVENT_COLLECT_FILTER;
template <class T> class BSScrapArray;
template <class T> class BSTArrayIterator;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class IDLE_ANIM_ROOT {
public:
    IDLE_ANIM_ROOT(const char * apBehaviorGraphName);
    NiFormArray ActionAnimA;  // 0x0
    NiFormArray LooseAnimA;  // 0x20
    BSFixedString BehaviorGraphName;  // 0x40
};

struct EVENT_COLLECT_FILTER {
    EVENT_COLLECT_FILTER(unsigned int aAnimationFilter);
    EVENT_COLLECT_FILTER();
    unsigned int AnimationFilter;  // 0x0
    bool bDefaultCheckConditions;  // 0x4
};

class TESIdleManager : public BSTSingletonSDM<TESIdleManager, BSTSingletonSDMOpStaticBuffer> {
public:
    enum GraphToQuery {
        GTQ_CURRENT = -1,
        GTQ_THIRD,
        GTQ_FIRST,
    };
    typedef BSTArray<TESIdleForm *, BSTArrayHeapAllocator> IdleFormArray;
    typedef BSTArrayIterator<TESIdleForm *> IdleFormIterator;
    TESIdleManager();
    ~TESIdleManager();
    void AddLoadedIdle(TESIdleForm * apIdle);
    void RemoveLoadedIdle(TESIdleForm * apIdle);
    void AddIdleForAction(TESIdleForm * apIdle, const BGSAction * apAction, IDLE_ANIM_ROOT * apRoot);
    void InitLoadedIdles();
    bool IsRootIdle(TESIdleForm * apIdle, IDLE_ANIM_ROOT * apRoot) const;
    const BGSAction * FindActionForRootIdle(TESIdleForm * apIdle, IDLE_ANIM_ROOT * apRoot) const;
    void DestroyRootIdleArrays();
    void DestroyRootIdleArrayForms();
    IDLE_ANIM_ROOT * AddIdleAnimRoot(TESIdleForm * apBehaviorGraphName);
    IDLE_ANIM_ROOT * AddIdleAnimRoot(const char * apBehaviorGraphName);
    IDLE_ANIM_ROOT * GetIdleAnimRoot(const char * apForm) const;
    IDLE_ANIM_ROOT * GetIdleAnimRoot(const TESObjectREFR & apForm) const;
    IDLE_ANIM_ROOT * GetIdleAnimRoot(TESForm * apForm) const;
    bool GetIdleAnimRootOverrides(const TESObjectREFR & arRefr, BSScrapArray<IDLE_ANIM_ROOT *> & arOverrideA) const;
    NiFormArray * GetLooseIdleArray(TESForm * apBehaviorGraphName) const;
    NiFormArray * GetLooseIdleArray(const char * apBehaviorGraphName) const;
    void RemoveAsActionRoot(TESIdleForm * apIdle);
    TESIdleForm * GetIdleToPlay(TESObjectREFR * apActionRef, TESObjectREFR * apTargetRef, const BGSAction * apAction);
    TESIdleForm * GetIdleToPlay(BGSActionData * apActionData);
    bool HasAction(const TESObjectREFR * apActionRef, const BGSAction * apAction);
    bool CollectIdles(TESObjectREFR & arActionRef, TESObjectREFR * apTargetRef, const BGSAction & arAction, BSScrapArray<const TESIdleForm *> & arIdleArray);
    bool CollectIdles(TESObjectREFR &, const BGSAction &, BSScrapArray<const TESIdleForm *> &);
    bool CollectIdles(BGSActionData & arActionData, BSScrapArray<const TESIdleForm *> & arIdleArray);
    static bool CollectActionIdlesForRoot(unsigned int auiAction, const IDLE_ANIM_ROOT & arRoot, const TESObjectREFR * apActionRef, const TESObjectREFR * apActivatedRef, BSScrapArray<const TESIdleForm *> & arOutArray, const EVENT_COLLECT_FILTER * apFilterData, const bool abIgnoreConditionsC);
    static const BGSActionData * QCurrentActionData();
private:
    static void GetBehaviorGraphNameForForm(TESForm * apForm, BSFixedString & aOutName, const NiAVObject * ap3d);
    static void GetBehaviorGraphNameFromModelAnd3D(const char * apInDir, const NiAVObject * ap3d, BSFixedString & arOutName);
    TESIdleForm * GetIdleForSequence(BGSActionData * apActionData, TESObjectREFR * apRef, TESObjectREFR * apTarget);
    static const BGSActionData * pCurrentActionData;
    BSTCaseInsensitiveStringMap<IDLE_ANIM_ROOT *> IdleArrayMap;  // 0x8
    BSTArray<TESIdleForm *, BSTArrayHeapAllocator> LoadedIdleArray;  // 0x30
};

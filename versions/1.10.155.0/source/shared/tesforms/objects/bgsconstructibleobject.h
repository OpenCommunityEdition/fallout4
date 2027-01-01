#pragma once
#include "bscore/bstarray.h"
#include "bscore/bsttuple.h"
#include "shared/ai/tescondition.h"
#include "shared/formcomponents/bgspickupputdownsounds.h"
#include "shared/formcomponents/tesdescription.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgskeyword.h"

class BGSArtObject;
class BGSConstructibleObject;
class BGSInventoryList;
class BGSKeyword;
class TESBoundObject;
class TESFile;
class TESFurniture;
class TESObjectREFR;
template <class T, class U> class BSTArray;
template <class T, class U> struct BSTTuple;
template <class T> class BSScrapArray;
namespace BGSTypedFormValuePair { union SharedVal; }

class BGSConstructibleObject : public TESForm, public BGSPickupPutdownSounds, public TESDescription {
public:
    struct ConstructibleObjectData {
        ConstructibleObjectData();
        bool operator==(const BGSConstructibleObject::ConstructibleObjectData &arData);
        unsigned short usNumConstructed;
        unsigned short WorkshopPriority;
    };
    BGSConstructibleObject();
    virtual ~BGSConstructibleObject();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal> > *QRequiredItems() const {
        return pRequiredItemA;
    }
    const TESCondition &QConditions() const { return Conditions; }
    TESForm *QCreatedItem() const { return pCreatedItem; }
    BGSKeyword *QBenchKeyword() const { return pBenchKeyword; }
    unsigned short QCreatedCount() const { return Data.usNumConstructed; }
    unsigned short QWorkshopPriority() const { return Data.WorkshopPriority; }
    void SetWorkshopPriority(unsigned short);
    BGSArtObject *GetMenuArt() const;
    void SetMenuArt(BGSArtObject *apObj);
    bool CanBeCreatedOnWorkbench(TESFurniture *apBench, bool abCheckConditions) const;
    bool PlayerPassesConditions() const;
    unsigned int CalcPlayerAptitudeForItem() const;
    void CalcRequiredItemListForTier(BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal> > *&arpRequiredItemA,
                                     unsigned int auiTier) const;
    bool RefHasRequiredItems(TESObjectREFR &arRef, BSScrapArray<BSTTuple<TESBoundObject *, unsigned int> > *apOutItemA,
                             bool aRepairing) const;
    static bool RefHasRequiredItems(BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal> > *apRequiredItemA, TESObjectREFR &arRef,
                                    BSScrapArray<BSTTuple<TESBoundObject *, unsigned int> > *apOutItemA, bool aRepairing);
    static bool ListHasRequiredItems(BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal> > *apRequiredItemA,
                                     const BGSInventoryList &arList, BSScrapArray<BSTTuple<TESBoundObject *, unsigned int> > *apOutItemA,
                                     bool aRepairing);
    bool RequiredItemArrayHasItem(unsigned int auiItemIndex, const BSScrapArray<BSTTuple<TESBoundObject *, unsigned int> > *apOutItemA,
                                  unsigned int *apiOutNeedsMore) const;
    static bool RequiredItemArrayHasItem(BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal> > *apRequiredItemA,
                                         unsigned int auiItemIndex,
                                         const BSScrapArray<BSTTuple<TESBoundObject *, unsigned int> > *apOutItemA,
                                         unsigned int *apiOutNeedsMore);
    static BGSConstructibleObject *FindRecipe(const TESForm *apForm);
    bool HasFilterKeyword(BGSKeyword *apKeyword) const { return FilterKeywordA.HasKeyword(apKeyword); }
    bool QUnfiltered() const { return FilterKeywordA.QSize() == 0; }

    template <class Functor>
    void ForEachRequiredItem(const Functor &arFunc) const { BGSTypedFormValuePair::ForEachPair(arFunc, pRequiredItemA); }
    template <class Functor>
    void ForEachFilterKeyword(const Functor &arFunc) const { FilterKeywordA.ForEachKeyword(arFunc); }

    static const unsigned int uiTypeID = COBJ_ID;
protected:
    BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal> > *pRequiredItemA;
    TESCondition Conditions;
    TESForm *pCreatedItem;
    BGSKeyword *pBenchKeyword;
    BGSConstructibleObject::ConstructibleObjectData Data;
    BGSTypedKeywordValueArray<9> FilterKeywordA;
};

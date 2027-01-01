#pragma once
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/handletypes.h"

class BGSObjectVisibilityManager;
class TESFile;
class TESObjectREFR;
template <class T, class U> class BSPointerHandle;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, class U> struct BSTTuple;
template <int T, int U> class BSUntypedPointerHandle;
namespace BSStreamer { class ScrapStreamer; }
namespace CombatMathUtilities { class Box; }

class BGSObjectVisibilityManager : public TESForm, public BSTSingletonImplicit<BGSObjectVisibilityManager> {
public:
    struct ObjectVisibilityData {
        ObjectVisibilityData(const NiPoint3 &arMin, const NiPoint3 &arMax) : Min(arMin), Max(arMax) {}
        void SaveTo(BSStreamer::ScrapStreamer &) const;
        void LoadFrom(const BSStreamer::ScrapStreamer & arStreamer);
        NiPoint3 Min;  // 0x0
        NiPoint3 Max;  // 0xc
    };
    typedef BSTTuple<CombatMathUtilities::Box, float> ReferenceVisibilityData;
    BGSObjectVisibilityManager();
    virtual ~BGSObjectVisibilityManager();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    virtual void ClearData();
    void AddReference(TESObjectREFR & arRef);
    void RemoveReference(TESObjectREFR & arRef);
#ifdef BETAVERSION
    template <class Functor>
    void ForEachReference(const Functor &arFunctor) const {
        ReferenceVisibilityMap.ForEach(arFunctor);
    }
#endif
    unsigned int CalculateVisibilityCount(const NiPoint3 & arStart, const NiPoint3 & arEnd, unsigned int auiMaxCount);
protected:
    BSTHashMap<unsigned int, BGSObjectVisibilityManager::ObjectVisibilityData, BSTDefaultScatterTable> ObjectVisibilityMap;  // 0x20
    BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTTuple<CombatMathUtilities::Box, float>, BSTDefaultScatterTable> ReferenceVisibilityMap;  // 0x50
};

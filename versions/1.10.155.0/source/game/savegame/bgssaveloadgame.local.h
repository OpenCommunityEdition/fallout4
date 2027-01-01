#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"

class Actor;
class BGSFormChanges;
class BGSLoadFormBuffer;
class TESObjectCELL;
struct ConstructFormData;
template <class T, class U> class BSPointerHandle;
template <class T, class U> struct BSTTuple;
template <int T, int U> class BSUntypedPointerHandle;
namespace BGSSaveLoadGameUtil { struct InitPackageLocationsFunctor; }

namespace `anonymous-namespace' {

struct SaveForm {
    SaveForm(unsigned int, const BGSFormChanges &);
    unsigned int uiKey;  // 0x0
    unsigned int iFormID;  // 0x4
};

struct GatherSaveFormsFunctor {
    GatherSaveFormsFunctor(unsigned int);
    BSContainer::ForEachResult operator()(unsigned int, const BGSFormChanges &);
    BSScrapArray<SaveForm> SaveFormsArray;  // 0x0
};

struct LoadReconstructedFormFunctor {
    LoadReconstructedFormFunctor(TESObjectCELL *, BGSLoadFormBuffer &);
    BSContainer::ForEachResult operator()(const ConstructFormData &) const;
    `anonymous-namespace'::LoadReconstructedFormFunctor & operator=(const `anonymous-namespace'::LoadReconstructedFormFunctor &);
    TESObjectCELL * pCell;  // 0x0
    BGSLoadFormBuffer & rBuffer;  // 0x8
};

}  // namespace `anonymous-namespace'

namespace BGSSaveLoadGameUtil {

struct InitPackageLocationsFunctor {
private:
    InitPackageLocationsFunctor(const BGSSaveLoadGameUtil::InitPackageLocationsFunctor &);
public:
    InitPackageLocationsFunctor();
    BSContainer::ForEachResult operator()(unsigned int, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >) const;
private:
    const BGSSaveLoadGameUtil::InitPackageLocationsFunctor & operator=(const BGSSaveLoadGameUtil::InitPackageLocationsFunctor &);
};

}  // namespace BGSSaveLoadGameUtil

namespace `anonymous-namespace' {

struct ShouldRemoveFormFunctor {
    bool operator()(unsigned int, const BGSFormChanges &);
};

struct ExpiredCellMapEntry {
    ExpiredCellMapEntry(const `anonymous-namespace'::ExpiredCellMapEntry &);
    ExpiredCellMapEntry(__int64, int);
    ExpiredCellMapEntry();
    ~ExpiredCellMapEntry();
    const `anonymous-namespace'::ExpiredCellMapEntry & operator=(const `anonymous-namespace'::ExpiredCellMapEntry &);
    __int64 QKey() const;
    int QValue() const;
    void Set(__int64, int);
    void SetKey(__int64);
    void SetValue(int);
    __int64 iKey;  // 0x0
    int iValue;  // 0x8
    int pad;  // 0xc
};

}  // namespace `anonymous-namespace'

struct GatherChangedFormsFunctor {
    GatherChangedFormsFunctor(unsigned int auiSize);
    BSContainer::ForEachResult operator()(unsigned int auiFormID, const BGSFormChanges & arChanges);
    BSScrapArray<BSTTuple<unsigned int, unsigned int> > FormArray;  // 0x0
};

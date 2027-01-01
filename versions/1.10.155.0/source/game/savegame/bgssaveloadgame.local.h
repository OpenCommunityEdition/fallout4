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

namespace {

struct SaveForm {
    SaveForm(unsigned int, const BGSFormChanges &);
    unsigned int uiKey;
    unsigned int iFormID;
};

struct GatherSaveFormsFunctor {
    GatherSaveFormsFunctor(unsigned int);
    BSContainer::ForEachResult operator()(unsigned int, const BGSFormChanges &);
    BSScrapArray<SaveForm> SaveFormsArray;
};

struct LoadReconstructedFormFunctor {
    LoadReconstructedFormFunctor(TESObjectCELL *, BGSLoadFormBuffer &);
    BSContainer::ForEachResult operator()(const ConstructFormData &) const;
    LoadReconstructedFormFunctor & operator=(const LoadReconstructedFormFunctor &);
    TESObjectCELL *pCell;
    BGSLoadFormBuffer &rBuffer;
};

}  // namespace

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

namespace {

struct ShouldRemoveFormFunctor {
    bool operator()(unsigned int, const BGSFormChanges &);
};

struct ExpiredCellMapEntry {
    ExpiredCellMapEntry(const ExpiredCellMapEntry &);
    ExpiredCellMapEntry(__int64, int);
    ExpiredCellMapEntry();
    ~ExpiredCellMapEntry();
    const ExpiredCellMapEntry & operator=(const ExpiredCellMapEntry &);
    __int64 QKey() const;
    int QValue() const;
    void Set(__int64, int);
    void SetKey(__int64);
    void SetValue(int);
    __int64 iKey;
    int iValue;
    int pad;
};

}  // namespace

struct GatherChangedFormsFunctor {
    GatherChangedFormsFunctor(unsigned int auiSize);
    BSContainer::ForEachResult operator()(unsigned int auiFormID, const BGSFormChanges &arChanges);
    BSScrapArray<BSTTuple<unsigned int, unsigned int> > FormArray;
};

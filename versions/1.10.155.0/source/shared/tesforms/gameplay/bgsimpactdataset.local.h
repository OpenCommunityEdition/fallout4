#pragma once
#include "bscore/bstscattertable.h"
#include "bscore/bsthashmap.h"
#include "bscore/bscoretypes.h"

class BGSImpactData;
class BGSMaterialType;
class TESForm;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, class U> struct BSTDefaultScatterTable;

namespace {

struct ImpactDataSetUtilFunctor {
private:
    ImpactDataSetUtilFunctor(const ImpactDataSetUtilFunctor &);
public:
    ImpactDataSetUtilFunctor(BSTHashMap<const BGSMaterialType *, BGSImpactData *, BSTDefaultScatterTable> &);
    BSContainer::ForEachResult operator()(TESForm *);
private:
    ImpactDataSetUtilFunctor &operator=(const ImpactDataSetUtilFunctor &);
public:
    BSTHashMap<const BGSMaterialType *, BGSImpactData *, BSTDefaultScatterTable> &rImpactMap;
};

}

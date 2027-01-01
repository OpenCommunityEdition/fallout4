#pragma once
#include "bscore/bstscattertable.h"
#include "bscore/bsthashmap.h"
#include "bscore/bscoretypes.h"

class BGSImpactData;
class BGSMaterialType;
class TESForm;
template <class T, class U, template <class, class> class V> class BSTHashMap;

namespace {

struct ImpactDataSetUtilFunctor {
private:
    ImpactDataSetUtilFunctor(const ImpactDataSetUtilFunctor &);
public:
    ImpactDataSetUtilFunctor(BSTHashMap<const BGSMaterialType *, BGSImpactData *> &);
    BSContainer::ForEachResult operator()(TESForm *);
private:
    ImpactDataSetUtilFunctor &operator=(const ImpactDataSetUtilFunctor &);
public:
    BSTHashMap<const BGSMaterialType *, BGSImpactData *> &rImpactMap;
};

}

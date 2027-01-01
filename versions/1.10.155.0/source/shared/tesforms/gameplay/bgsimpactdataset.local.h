#pragma once
#include "bscore/bscoretypes.h"

class BGSImpactData;
class BGSMaterialType;
class TESForm;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, class U> struct BSTDefaultScatterTable;

namespace `anonymous-namespace' {

struct ImpactDataSetUtilFunctor {
private:
    ImpactDataSetUtilFunctor(const `anonymous-namespace'::ImpactDataSetUtilFunctor &);
public:
    ImpactDataSetUtilFunctor(BSTHashMap<const BGSMaterialType *, BGSImpactData *, BSTDefaultScatterTable> &);
    BSContainer::ForEachResult operator()(TESForm *);
private:
    `anonymous-namespace'::ImpactDataSetUtilFunctor & operator=(const `anonymous-namespace'::ImpactDataSetUtilFunctor &);
public:
    BSTHashMap<const BGSMaterialType *, BGSImpactData *, BSTDefaultScatterTable> & rImpactMap;  // 0x0
};

}  // namespace `anonymous-namespace'

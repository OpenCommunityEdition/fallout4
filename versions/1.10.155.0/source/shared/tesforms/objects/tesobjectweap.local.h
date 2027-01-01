#pragma once
#include "bscore/bscoretypes.h"
#include "shared/animation/bgsanimationsubgraphdatasingleton.h"

class IKeywordFormBase;
struct SubGraphData;
struct SubgraphIdentifier;
template <class T> class BSScrapArray;
template <class T> class BSTScrapSet;

namespace WeaponUtils {

namespace `anonymous-namespace' {

class CollectCalculationIdentifiers : public IRaceSubGraphDataFunctor {
    CollectCalculationIdentifiers(const WeaponUtils::`anonymous-namespace'::CollectCalculationIdentifiers &);
public:
    CollectCalculationIdentifiers(BSTScrapSet<SubgraphIdentifier> &, const BSScrapArray<const IKeywordFormBase *> &);
private:
    virtual BSContainer::ForEachResult ForEachOperator(const SubGraphData &);
    WeaponUtils::`anonymous-namespace'::CollectCalculationIdentifiers & operator=(const WeaponUtils::`anonymous-namespace'::CollectCalculationIdentifiers &);
    BSTScrapSet<SubgraphIdentifier> & rImportantIdentifiersA;  // 0x8
    const BSScrapArray<const IKeywordFormBase *> & rRaceKeywordBaseA;  // 0x10
};

}  // namespace `anonymous-namespace'

}  // namespace WeaponUtils

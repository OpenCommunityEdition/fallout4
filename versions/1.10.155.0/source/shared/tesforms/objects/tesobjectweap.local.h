#pragma once
#include "bscore/bscoretypes.h"
#include "shared/animation/bgsanimationsubgraphdatasingleton.h"

class IKeywordFormBase;
struct SubGraphData;
struct SubgraphIdentifier;
template <class T> class BSScrapArray;
template <class T> class BSTScrapSet;

namespace WeaponUtils {

namespace {

class CollectCalculationIdentifiers : public IRaceSubGraphDataFunctor {
    CollectCalculationIdentifiers(const WeaponUtils::CollectCalculationIdentifiers &);
public:
    CollectCalculationIdentifiers(BSTScrapSet<SubgraphIdentifier> &, const BSScrapArray<const IKeywordFormBase *> &);
private:
    virtual BSContainer::ForEachResult ForEachOperator(const SubGraphData &);
    WeaponUtils::CollectCalculationIdentifiers &operator=(const WeaponUtils::CollectCalculationIdentifiers &);
    BSTScrapSet<SubgraphIdentifier> &rImportantIdentifiersA;
    const BSScrapArray<const IKeywordFormBase *> &rRaceKeywordBaseA;
};

}

}  // namespace WeaponUtils

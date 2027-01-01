#pragma once
#include "bsanimation/bssubgraphdatatypes.h"
#include "bssystem/bsfixedstring.h"

struct BGSBehaviorRootData;

struct BGSBehaviorRootData {
    BGSBehaviorRootData(const BSFixedString & arIdleManagerRootToUse, const BSFixedString & arBehaviorRootFilename, const SubgraphIdentifier & arIdentifier, const bool abFirstC);
    BGSBehaviorRootData(const BGSBehaviorRootData & arCopy);
    BGSBehaviorRootData();
    bool operator==(const BGSBehaviorRootData & arQueryEqual) const;
    BGSBehaviorRootData & operator=(const BGSBehaviorRootData &);
    BSFixedString IdleManagerRootToUse;  // 0x0
    BSFixedString BehaviorRootFilename;  // 0x8
    SubgraphIdentifier Identifier;  // 0x10
    bool bFirstPerson;  // 0x18
};

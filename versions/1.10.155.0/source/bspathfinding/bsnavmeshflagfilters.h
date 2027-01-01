#pragma once
#include "bscore/bstsmallarray.h"

struct BSNavmeshFlagFilters {
    struct FlagCosts {
        unsigned int uiFlag;  // 0x0
        float fHasFlagCost;  // 0x4
        float fDoesntHaveFlagCost;  // 0x8
        float fChangedFlagCost;  // 0xc
    };
    BSNavmeshFlagFilters() : uiMustHaveFlags(0), uiCantHaveFlags(0) {}
    void AddCantHaveFlag(unsigned int auiFlag) { uiCantHaveFlags |= auiFlag; }
    void AddMustHaveFlag(unsigned int);
    void AddFlag(unsigned int auiFlag, bool abMustHave, bool abCantHave, float afHasCost, float afDoesntHaveCost, float afChangeCost);
    void AddFlag(unsigned int auiFlag, float afHasCost, float afDoesntHaveCost, float afChangeCost);
    bool CanTraverse(unsigned int auiFromTriFlags, unsigned int auiToTriFlags, float & arfInOutCost) const;
private:
    BSTSmallArray<BSNavmeshFlagFilters::FlagCosts, 4> FlagCostsA;  // 0x0
    unsigned int uiMustHaveFlags;  // 0x50
    unsigned int uiCantHaveFlags;  // 0x54
#ifdef BETAVERSION
    unsigned int uiAllFlags;
#endif
};

#pragma once
#include "bscore/bstsingleton.h"
#include "bshavok/bhkworldm.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class ExteriorCellSingleton;
class bhkWorldM;

class ExteriorCellSingleton : public BSTSingletonExplicit<ExteriorCellSingleton> {
    ExteriorCellSingleton(const ExteriorCellSingleton &apWorldToAdopt);
    ExteriorCellSingleton();
public:
    ExteriorCellSingleton(bhkWorldM *apWorldToAdopt);
    ~ExteriorCellSingleton() {}
    bhkWorldM *QExteriorWorld() const { return spExteriorWorld; }
private:
    ExteriorCellSingleton &operator=(const ExteriorCellSingleton &);
    NiPointer<bhkWorldM> spExteriorWorld;
};

#pragma once
#include "bscore/bscoretypes.h"
#include "bspathfinding/bsnavmeshinfomap.h"

class BSNavmeshInfo;

namespace {

struct ClearPrecomputedPathFlag : public BSNavmeshInfoMap::IVisitor {
    virtual BSContainer::ForEachResult Visit(const BSNavmeshInfo &);
};

}  // namespace

#pragma once
#include "gamebryo/gamebryoenums.h"

class NiAVObject;
class NiNode;

namespace BSNiNodeUtils {

class ReparentSkinInstanceFunctor {
public:
    ReparentSkinInstanceFunctor(NiNode * apNewParent);
    BSVisit::BSVisitControl operator()(NiAVObject * apAVObject);
private:
    NiNode * pNewParent;  // 0x0
};

}  // namespace BSNiNodeUtils

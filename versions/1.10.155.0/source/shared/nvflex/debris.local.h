#pragma once
#include "bscore/bstarray.h"
#include "gamebryo/gamebryoenums.h"

class BSTArrayHeapAllocator;
class BSTriShape;
class NiAVObject;

namespace NVFlex {

struct CollectMeshes {
    BSVisit::BSVisitControl operator()(NiAVObject * apAVObject);
    BSTArray<BSTriShape *, BSTArrayHeapAllocator> shapes;  // 0x0
};

}  // namespace NVFlex

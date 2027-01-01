#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/gamebryoenums.h"
#include "shared/nvflex/debris.h"
#include "shared/nvflex/debris.local.h"

namespace NVFlex {

BSVisit::BSVisitControl CollectMeshes::operator()(NiAVObject *apAVObject) {
    BSTriShape *pTriShape = apAVObject->IsTriShape();
    if (pTriShape)
        shapes.Add(pTriShape);
    return BSVisit::Continue;
}

BSTArray<BSTArray<NVFlex::DebrisTemplate *, BSTArrayHeapAllocator>, BSTArrayHeapAllocator> debrisTemplates;
BSTArray<NVFlex::ExplosionTemplate *, BSTArrayHeapAllocator> explosionTemplates;
BSTArray<NVFlex::CreatureTemplate *, BSTArrayHeapAllocator> creatureTemplates;

}  // namespace NVFlex

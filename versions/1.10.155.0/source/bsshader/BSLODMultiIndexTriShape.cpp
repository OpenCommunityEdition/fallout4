#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsshader/bslodmultiindextrishape.h"
#include "bsshader/bsmeshlodtrishape.h"
#include "bsshader/bsmultiindextrishape.h"
#include "bsshader/bsshaderproperty.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bsskininstance.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

#undef BS_FILE
#define BS_FILE "BSLODMultiIndexTriShape.cpp"

void BSLODMultiIndexTriShape::CopyMembers(BSLODMultiIndexTriShape *pkDest, NiCloningProcess &kCloning) {
    BSMultiIndexTriShape::CopyMembers(pkDest, kCloning);
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 3; ++j)
            pkDest->uiNumPrimitivesA[j][i] = uiNumPrimitivesA[j][i];
    }
}

BSLODMultiIndexTriShape::BSLODMultiIndexTriShape(BSMeshLODTriShape *apTriShape,
    unsigned int *apNumIndices) : BSMultiIndexTriShape(apTriShape) {
    AutoMemContext tempMemContext(MC_RENDER_MULTIINDEX, true, BS_FILE, 76);
    SetNumLODIndicesAtLevel(0, 0, apTriShape->QNumPrimitivesAtLevel(0));
    SetNumLODIndicesAtLevel(0, 1, *apNumIndices);
    SetNumLODIndicesAtLevel(1, 0, apTriShape->QNumPrimitivesAtLevel(1));
    SetNumLODIndicesAtLevel(1, 1, apNumIndices[1]);
    SetNumLODIndicesAtLevel(2, 0, apTriShape->QNumPrimitivesAtLevel(2));
    SetNumLODIndicesAtLevel(2, 1, apNumIndices[2]);
    ucType = 6;
}

unsigned int BSLODMultiIndexTriShape::GetRenderableTris(unsigned int auiLODMode) {
    return GetNumPrimitivesAtLodMode(auiLODMode, 0);
}

bool BSLODMultiIndexTriShape::GetRenderable(unsigned int auiLODMode, unsigned int auiFadeLOD, unsigned int auiMaterial,
    bool abMeshLODFade) {
    bool bmeshlodtorender = GetNumPrimitivesAtLodMode(auiLODMode, auiMaterial) ? true : false;
    bool secondMatch = abMeshLODFade;
    if (abMeshLODFade)
        secondMatch = GetNumPrimitivesAtLodMode(auiFadeLOD, auiMaterial) ? true : false;
    return bmeshlodtorender || secondMatch;
}

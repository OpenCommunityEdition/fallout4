#include "bscore/bstarray.h"
#include "bsmain/bsgeometrylistcullingprocess.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/niavobject.h"

void BSGeometryListCullingProcess::AppendNonAccum(NiAVObject &arVisible) {
    BSGeometry *pGeometry = arVisible.IsGeometry();
    if (pGeometry)
        AppendVirtual(*pGeometry);
    else
        pObjectA.Add(&arVisible);
}

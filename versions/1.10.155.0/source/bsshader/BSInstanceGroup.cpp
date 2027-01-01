#include "bscore/bstarray.h"
#include "bsshader/bsinstancegroup.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niflags.h"

void BSInstanceGroup::RemoveAll() {
    unsigned int uii = 0;
    if (uii < kGeomArray.QSize()) {
        unsigned __int64 mask = 0xfffffff7ffffffff;
        do {
            BSGeometry *pgeom = kGeomArray[uii];
            if (pgeom)
                pgeom->SetFlags(pgeom->QFlags() & mask);
            ++uii;
        } while (uii < kGeomArray.QSize());
    }
    BSTArray<BSGeometry *> *array = &kGeomArray;
    (*array).Clear(true);
}

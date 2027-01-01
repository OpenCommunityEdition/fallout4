#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "game/misc/bsgamehtmlserver.local.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "gamebryo/gamebryoenums.h"

namespace {

TextureAmalgamator::TextureAmalgamator(BSScrapArray<NiTexture *> &arArray) : TexturesA(arArray) {}

GeometryAndTextureCounter::GeometryAndTextureCounter() : uiCount(0), uiTriCount(0), uiBoneCount(0) {}

BSVisit::BSVisitControl GeometryAndTextureCounter::operator()(NiAVObject *apGeometry) {
    if (apGeometry && !apGeometry->IsGeometry())
        ++uiBoneCount;
    return BSVisit::Continue;
}

OutputFaceGenNodes::OutputFaceGenNodes(int (*ahPrintF)(const char *, ...)) : bComma(false), hPrintF(ahPrintF) {}

}  // namespace

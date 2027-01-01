#include "bscore/bsassert.h"
#include "bscore/bsnonreentrantspinlock.h"
#include "bsresource/bsresourceentry.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "shared/facegen/bsfacegenmodel.h"
#include "shared/facegen/bsfacegenmorphdata.h"

#undef BS_FILE
#define BS_FILE "..\\Shared\\FaceGen\\BSFaceGenModel.cpp"

BSFaceGenModelMeshData::BSFaceGenModelMeshData() {}

BSFaceGenModelMeshData::~BSFaceGenModelMeshData() {}

BSFaceGenModel::BSFaceGenModel() {}

BSFaceGenModel::BSFaceGenModel(const BSFaceGenModel &aRhs) : spMeshData(aRhs.spMeshData) {}

const BSFaceGenModel &BSFaceGenModel::operator=(const BSFaceGenModel &aRhs) {
    spMeshData = aRhs.spMeshData;
    return *this;
}

bool BSFaceGenModel::LoadModel(const char *apNIFFilename, const char *apTRIFilename, bool abHair, bool abHasWrinkleData,
                               const char *apWrinkleMapPath) {
    return LoadModelMesh(apNIFFilename, apTRIFilename, abHair, abHasWrinkleData, apWrinkleMapPath);
}

void BSFaceGenModelExtraData::SetBoneName(unsigned int auiBone, const BSFixedString &arBoneName) {
    BSASSERT(296, auiBone < 128, "Can only have %u head bones!", 128);
    sBoneNames[auiBone] = arBoneName;
}

BSFixedString BSFaceGenModelExtraData::sTag;

void BSFaceGenModelExtraData::InitSDM() {
    sTag = BSFixedString("FMD");
}

void BSFaceGenModelExtraData::KillSDM() {
    sTag = BSFixedString(0);
}

#include <intrin.h>
#include "bscore/bsnonreentrantspinlock.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "shared/facegen/bsfacegenmodel.h"

BSFaceGenModel::BSFaceGenModel() {
}

const BSFaceGenModel &BSFaceGenModel::operator=(const BSFaceGenModel &aRhs) {
    spMeshData = aRhs.spMeshData;
    return *this;
}

bool BSFaceGenModel::LoadModel(const char *apNIFFilename, const char *apTRIFilename, bool abHair, bool abHasWrinkleData,
                               const char *apWrinkleMapPath) {
    return LoadModelMesh(apNIFFilename, apTRIFilename, abHair, abHasWrinkleData, apWrinkleMapPath);
}

void BSFaceGenModelExtraData::SetBoneName(unsigned int auiBone, const BSFixedString &arBoneName) {
    sBoneNames[auiBone] = arBoneName;
}

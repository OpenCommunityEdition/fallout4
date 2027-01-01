#include "shared/facegen/bsfacegenmodel.h"

const BSFaceGenModel &BSFaceGenModel::operator=(const BSFaceGenModel &aRhs) {
    spMeshData = aRhs.spMeshData;
    return *this;
}

bool BSFaceGenModel::LoadModel(const char *apNIFFilename, const char *apTRIFilename, bool abHair, bool abHasWrinkleData,
                               const char *apWrinkleMapPath) {
    return LoadModelMesh(apNIFFilename, apTRIFilename, abHair, abHasWrinkleData, apWrinkleMapPath);
}

#include "bscore/bscriticalsection.h"
#include "bscore/win32/bsstring_win32.h"
#include "bssystem/bsfixedstring.h"
#include "shared/distantterrain/bgsterrainutils.h"

namespace { extern BSFixedString ToggleRefExtraName; }

BSCriticalSection BGSTerrainUtils::LandMutex;

BGSTerrainSettings::BGSTerrainSettings() : bHasLOD(false), sMinX(0), sMinY(0), uiDimension(0), uiMinLevelWithData(0),
                                       uiMaxLevelWithData(0) {}

BGSTerrainSettings::BGSTerrainSettings(const BGSTerrainSettings &arRhs) : bHasLOD(arRhs.bHasLOD), sMinX(arRhs.sMinX), sMinY(arRhs.sMinY),
                                       uiDimension(arRhs.uiDimension), uiMinLevelWithData(arRhs.uiMinLevelWithData),
                                       uiMaxLevelWithData(arRhs.uiMaxLevelWithData) {}

const BGSTerrainSettings &BGSTerrainSettings::operator=(const BGSTerrainSettings &arRhs) {
    bHasLOD = arRhs.bHasLOD;
    sMinX = arRhs.sMinX;
    sMinY = arRhs.sMinY;
    uiDimension = arRhs.uiDimension;
    uiMinLevelWithData = arRhs.uiMinLevelWithData;
    uiMaxLevelWithData = arRhs.uiMaxLevelWithData;
    return *this;
}

const char *BGSTerrainUtils::GetLandNoiseTextureFileName() {
    return "Textures\\Terrain\\Noise.dds";
}

const char *BGSTerrainUtils::GetLandDetailNormalTextureFileName() {
    return "Textures\\Terrain\\DetailNormals.dds";
}

void BGSTerrainUtils::BuildMeshTemporaryFileName(char *apBuf, unsigned int auiBufLen, const char *apWorldName, short asCellOriginX,
    short asCellOriginY, unsigned int auiDimension) {
    BSsprintf(apBuf, auiBufLen, "Data\\Meshes\\Terrain\\Scratch\\%s.TMP.%u.%i,%i.HEM", apWorldName, auiDimension,
        static_cast<int>(asCellOriginX), static_cast<int>(asCellOriginY));
}

void BGSTerrainUtils::BuildMeshFileName(char *apBuf, unsigned int auiBufLen, const char *apWorldName, short asCellOriginX,
    short asCellOriginY, unsigned int auiDimension) {
    BSsprintf(apBuf, auiBufLen, "Data\\Meshes\\Terrain\\%s\\%s.%u.%i.%i.BTR", apWorldName, apWorldName, auiDimension,
        static_cast<int>(asCellOriginX), static_cast<int>(asCellOriginY));
}

void BGSTerrainUtils::BuildDiffuseTextureFileName(char *apBuf, unsigned int auiBufLen, const char *apWorldName, short asCellOriginX,
    short asCellOriginY, unsigned int auiDimension) {
    BSsprintf(apBuf, auiBufLen, "Data\\Textures\\Terrain\\%s\\%s.%u.%i.%i.DDS", apWorldName, apWorldName, auiDimension,
        static_cast<int>(asCellOriginX), static_cast<int>(asCellOriginY));
}

void BGSTerrainUtils::BuildNormalTextureFileName(char *apBuf, unsigned int auiBufLen, const char *apWorldName, short asCellOriginX,
    short asCellOriginY, unsigned int auiDimension) {
    BSsprintf(apBuf, auiBufLen, "Data\\Textures\\Terrain\\%s\\%s.%u.%i.%i_msn.DDS", apWorldName, apWorldName, auiDimension,
        static_cast<int>(asCellOriginX), static_cast<int>(asCellOriginY));
}

void BGSTerrainUtils::BuildObjectMeshFileName(char *apBuf, unsigned int auiBufLen, const char *apWorldName, short asCellOriginX,
    short asCellOriginY, unsigned int auiDimension) {
    BSsprintf(apBuf, auiBufLen, "Data\\Meshes\\Terrain\\%s\\Objects\\%s.%u.%i.%i.BTO", apWorldName, apWorldName, auiDimension,
        static_cast<int>(asCellOriginX), static_cast<int>(asCellOriginY));
}

void BGSTerrainUtils::BuildLocalTerrainMeshFileName(char *apBuf, unsigned int auiBufLen, const char *apWorldName, short asCellX,
    short asCellY) {
    BSsprintf(apBuf, auiBufLen, "Data\\Meshes\\Terrain\\%s\\Local\\%s.%i.%i.BLT", apWorldName, apWorldName, static_cast<int>(asCellX),
        static_cast<int>(asCellY));
}

void BGSTerrainUtils::BuildObjectDiffuseTextureAtlasFileName(char *apBuf, unsigned int auiBufLen, const char *apWorldName) {
    BSsprintf(apBuf, auiBufLen, "Data\\Textures\\Terrain\\%s\\Objects\\%s.Objects.DDS", apWorldName, apWorldName);
}

void BGSTerrainUtils::BuildObjectNormalTextureAtlasFileName(char *apBuf, unsigned int auiBufLen, const char *apWorldName) {
    BSsprintf(apBuf, auiBufLen, "Data\\Textures\\Terrain\\%s\\Objects\\%s.Objects_n.DDS", apWorldName, apWorldName);
}

void BGSTerrainUtils::BuildObjectSpecTextureAtlasFileName(char *apBuf, unsigned int auiBufLen, const char *apWorldName) {
    BSsprintf(apBuf, auiBufLen, "Data\\Textures\\Terrain\\%s\\Objects\\%s.Objects_s.DDS", apWorldName, apWorldName);
}

void BGSTerrainUtils::BuildDiffuseSourceTextureFileName(char *apBuf, unsigned int auiBufLen, const char *apWorldName,
    short asCellOriginX, short asCellOriginY, unsigned int auiDimension) {
    BSsprintf(apBuf, auiBufLen, "..\\Source\\TGATextures\\Terrain\\%s\\%s.%u.%i.%i.tga", apWorldName, apWorldName, auiDimension,
        static_cast<int>(asCellOriginX), static_cast<int>(asCellOriginY));
}

void BGSTerrainUtils::BuildNormalSourceTextureFileName(char *apBuf, unsigned int auiBufLen, const char *apWorldName,
    short asCellOriginX, short asCellOriginY, unsigned int auiDimension) {
    BSsprintf(apBuf, auiBufLen, "..\\Source\\TGATextures\\Terrain\\%s\\%s.%u.%i.%i_msn.tga", apWorldName, apWorldName, auiDimension,
        static_cast<int>(asCellOriginX), static_cast<int>(asCellOriginY));
}

void BGSTerrainUtils::BuildObjectDiffuseSourceTextureAtlasFileName(char *apBuf, unsigned int auiBufLen, const char *apWorldName) {
    BSsprintf(apBuf, auiBufLen, "..\\Source\\TGATextures\\Terrain\\%s\\Objects\\%s.Objects.tga", apWorldName, apWorldName);
}

void BGSTerrainUtils::BuildObjectNormalSourceTextureAtlasFileName(char *apBuf, unsigned int auiBufLen, const char *apWorldName) {
    BSsprintf(apBuf, auiBufLen, "..\\Source\\TGATextures\\Terrain\\%s\\Objects\\%s.Objects_n.tga", apWorldName, apWorldName);
}

void BGSTerrainUtils::BuildObjectSpecSourceTextureAtlasFileName(char *apBuf, unsigned int auiBufLen, const char *apWorldName) {
    BSsprintf(apBuf, auiBufLen, "..\\Source\\TGATextures\\Terrain\\%s\\Objects\\%s.Objects_s.tga", apWorldName, apWorldName);
}

void BGSTerrainUtils::BuildTreeMeshFileName(char *apBuf, unsigned int auiBufLen, const char *apWorldName, short asCellOriginX,
    short asCellOriginY, unsigned int auiDimension) {
    BSsprintf(apBuf, auiBufLen, "Data\\Meshes\\Terrain\\%s\\Trees\\%s.%u.%i.%i.BTT", apWorldName, apWorldName, auiDimension,
        static_cast<int>(asCellOriginX), static_cast<int>(asCellOriginY));
}

void BGSTerrainUtils::BuildTreeTypeListFileName(char *apBuf, unsigned int auiBufLen, const char *apWorldName) {
    BSsprintf(apBuf, auiBufLen, "Data\\Meshes\\Terrain\\%s\\Trees\\%s.LST", apWorldName, apWorldName);
}

void BGSTerrainUtils::BuildTreeTextureFileName(char *apBuf, unsigned int auiBufLen, const char *apWorldName) {
    BSsprintf(apBuf, auiBufLen, "Data\\Textures\\Terrain\\%s\\Trees\\%sTreeLOD.DDS", apWorldName, apWorldName);
}

void BGSTerrainUtils::BuildVisDataFileName(char *apBuf, unsigned int auiBufLen, const char *apWorldName, short ausCellX, short ausCellY) {
    BSsprintf(apBuf, auiBufLen, "Data\\Vis\\%s\\%s.%i.%i.VIS", apWorldName, apWorldName, static_cast<int>(ausCellX),
        static_cast<int>(ausCellY));
}

unsigned int BGSTerrainUtils::QObjectDetailLevelForDimension(const unsigned int &auiDimension) {
    if (auiDimension != 4) {
        if (auiDimension != 8) {
            if (auiDimension != 16)
                return auiDimension != 32 ? 0 : 3;
            return 2;
        }
        return 1;
    }
    return 0;
}

namespace {

BSFixedString ToggleRefExtraName("ToggleRefID");

}  // namespace

BSFixedString &BGSTerrainUtils::QToggleRefExtraName() {
    return ToggleRefExtraName;
}

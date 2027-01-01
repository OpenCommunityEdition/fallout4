#pragma once

class BSCriticalSection;
class BSFixedString;
class BSHEMesh;
class TESWorldSpace;
struct BGSTerrainSettings;

struct BGSTerrainSettings {
    BGSTerrainSettings(const BGSTerrainSettings & arRhs);
    BGSTerrainSettings();
    const BGSTerrainSettings & operator=(const BGSTerrainSettings & arRhs);
    bool bHasLOD;  // 0x0
    short sMinX;  // 0x2
    short sMinY;  // 0x4
    unsigned int uiDimension;  // 0x8
    unsigned int uiMinLevelWithData;  // 0xc
    unsigned int uiMaxLevelWithData;  // 0x10
};

class BGSTerrainUtils {
public:
    static BSHEMesh * CreateHEMeshFromCellLand(TESWorldSpace *, short, short);
    static void BuildMeshTemporaryFileName(char * apBuf, const unsigned int auiBufLen, const char * apWorldName, const short asCellOriginX, const short asCellOriginY, const unsigned int auiDimension);
    static void BuildMeshFileName(char * apBuf, const unsigned int auiBufLen, const char * apWorldName, const short asCellOriginX, const short asCellOriginY, const unsigned int auiDimension);
    static void BuildDiffuseTextureFileName(char * apBuf, const unsigned int auiBufLen, const char * apWorldName, const short asCellOriginX, const short asCellOriginY, const unsigned int auiDimension);
    static void BuildNormalTextureFileName(char * apBuf, const unsigned int auiBufLen, const char * apWorldName, const short asCellOriginX, const short asCellOriginY, const unsigned int auiDimension);
    static const char * GetLandNoiseTextureFileName();
    static const char * GetLandDetailNormalTextureFileName();
    static unsigned int QObjectDetailLevelForDimension(const unsigned int & auiDimension);
    static void BuildLocalTerrainMeshFileName(char * apBuf, const unsigned int auiBufLen, const char * apWorldName, const short asCellX, const short asCellY);
    static void BuildObjectMeshFileName(char * apBuf, const unsigned int auiBufLen, const char * apWorldName, const short asCellOriginX, const short asCellOriginY, const unsigned int auiDimension);
    static void BuildObjectDiffuseTextureAtlasFileName(char * apBuf, const unsigned int auiBufLen, const char * apWorldName);
    static void BuildObjectNormalTextureAtlasFileName(char * apBuf, const unsigned int auiBufLen, const char * apWorldName);
    static void BuildObjectSpecTextureAtlasFileName(char * apBuf, const unsigned int auiBufLen, const char * apWorldName);
    static void BuildTreeMeshFileName(char * apBuf, const unsigned int auiBufLen, const char * apWorldName, const short asCellOriginX, const short asCellOriginY, const unsigned int auiDimension);
    static void BuildTreeTextureFileName(char * apBuf, const unsigned int auiBufLen, const char * apWorldName);
    static void BuildTreeTypeListFileName(char * apBuf, const unsigned int auiBufLen, const char * apWorldName);
    static void BuildDiffuseSourceTextureFileName(char * apBuf, const unsigned int auiBufLen, const char * apWorldName, const short asCellOriginX, const short asCellOriginY, const unsigned int auiDimension);
    static void BuildNormalSourceTextureFileName(char * apBuf, const unsigned int auiBufLen, const char * apWorldName, const short asCellOriginX, const short asCellOriginY, const unsigned int auiDimension);
    static void BuildObjectDiffuseSourceTextureAtlasFileName(char * apBuf, const unsigned int auiBufLen, const char * apWorldName);
    static void BuildObjectNormalSourceTextureAtlasFileName(char * apBuf, const unsigned int auiBufLen, const char * apWorldName);
    static void BuildObjectSpecSourceTextureAtlasFileName(char * apBuf, const unsigned int auiBufLen, const char * apWorldName);
    static void BuildVisDataFileName(char * apBuf, const unsigned int auiBufLen, const char * apWorldName, const short ausCellX, const short ausCellY);
    static void BuildSettingsFileName(char * apBuf, const unsigned int auiBufLen, const char * apWorldName, bool abPrependData);
    static BGSTerrainSettings ReadSettingsFile(const char * apWorldName);
    static BSFixedString & QToggleRefExtraName();
    static unsigned int QObjectDetailLevels();
    static unsigned int QMaxObjectBlockDimension();
    static unsigned int QMinObjectBlockDimension() { return 4; }
private:
    static BSCriticalSection LandMutex;
    static const unsigned int NUM_OBJECT_DETAIL_LEVELS;
    static const unsigned int MAX_OBJECT_BLOCK_DIM;
    static const unsigned int MIN_OBJECT_BLOCK_DIM;
};

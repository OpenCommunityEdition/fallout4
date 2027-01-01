#pragma once
#include <directxpackedvector.h>
#include <windows.h>
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/formcomponents/teschildcell.h"
#include "shared/formcomponents/tesform.h"

class BSGeometry;
class BSTArrayHeapAllocator;
class BSTriShape;
class INISettingCollection;
class NiBound;
class NiColorA;
class NiNode;
class NiPoint3;
class QueuedFile;
class TESFile;
class TESGrassAreaParam;
class TESLandTexture;
class TESObjectCELL;
class TESObjectLAND;
class TESWorldSpace;
class hknpShape;
struct CHAR_NORM;
struct COORD_DATA;
struct FORM;
struct FORM_GROUP;
struct LANDS8;
struct OBJ_LAND;
struct hknpBSMaterialProperties;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class SettingT;
template <class T> class hkRefPtr;

struct LANDS8 {
    TESObjectLAND * pNWLand;  // 0x0
    TESObjectLAND * pNLand;  // 0x8
    TESObjectLAND * pNELand;  // 0x10
    TESObjectLAND * pWLand;  // 0x18
    TESObjectLAND * pELand;  // 0x20
    TESObjectLAND * pSWLand;  // 0x28
    TESObjectLAND * pSLand;  // 0x30
    TESObjectLAND * pSELand;  // 0x38
};

struct OBJ_LAND {
    unsigned int iFlags;  // 0x0
};

struct CLR_RGB {
    unsigned char cR;  // 0x0
    unsigned char cG;  // 0x1
    unsigned char cB;  // 0x2
};

struct CHAR_NORM {
    char cX;  // 0x0
    char cY;  // 0x1
    char cZ;  // 0x2
};

struct HGT_STRUCT {
    float fOrigin;  // 0x0
    char pVdelta[1089];  // 0x4
};

struct FILE_TEX_DATA {
    unsigned int iTextureID;  // 0x0
    unsigned char cBlock;  // 0x4
    unsigned short sIndex;  // 0x6
};

struct FILE_TEX_VERT_DATA {
    unsigned short iVertIndex;  // 0x0
    float fPercent;  // 0x4
};

struct COORD_DATA {
    NiPoint2 Cellpoint;  // 0x0
    NiPoint2 Blockpoint;  // 0x8
    tagPOINT Block;  // 0x10
    int iBlock;  // 0x18
    NiPoint2 Tilepoint;  // 0x1c
    tagPOINT Tile;  // 0x24
    int iShape;  // 0x2c
    NiPoint3 Vertcoord;  // 0x30
    int iVertidx;  // 0x3c
    int iTrivertidx[3];  // 0x40
    bool bTriright;  // 0x4c
    bool bTriupper;  // 0x4d
};

class TESObjectLAND : public TESForm, public TESChildCell {
public:
    enum COORD_DATA_FLAGS {
        CDF_VERTEX_COORD = 1,
        CDF_FORCE_TO_VERTEX,
        CDF_CALC_NEAREST = 4,
        CDF_BLOCK_ONLY = 8,
        CDF_DEFAULTS = 5,
    };
    struct LandVertex {
        DirectX::PackedVector::XMHALF4 PositionXYZTangentX;  // 0x0
        DirectX::PackedVector::XMHALF2 TexcoordUV;  // 0x8
        unsigned char NormalXYZTangentY[4];  // 0xc
        unsigned char BinormalXYZTangentZ[4];  // 0x10
        unsigned char ColorRGBA[4];  // 0x14
        unsigned char Texweight[8];  // 0x18
    };
    struct LoadedLandData {
        static void InitSDM();
        static void KillSDM();
        static TESObjectLAND::LoadedLandData * Request();
        static void Release(TESObjectLAND::LoadedLandData * apLoadedLandData);
    private:
        LoadedLandData();
        ~LoadedLandData();
    public:
        NiNode * ppMesh[4];  // 0x0
        float pfHeights[1156];  // 0x20
        unsigned char pPercentArrays[4][289][12];  // 0x1230
        unsigned char pColors[4][289][3];  // 0x4860
        CHAR_NORM pNormals[4][289];  // 0x55ec
        BSTArray<hkRefPtr<const hknpShape>, BSTArrayHeapAllocator> SaveLoadHfDataA;  // 0x6378
        NiPointer<BSTriShape> spGeom[4];  // 0x6390
        NiPointer<BSTriShape> spBorder;  // 0x63b0
        NiPoint2 HeightExtents;  // 0x63b8
        TESLandTexture * pDefQuadTexture[4];  // 0x63c0
        TESLandTexture * pQuadTextureArray[4][12];  // 0x63e0
        int iCellX;  // 0x6560
        int iCellY;  // 0x6564
        float fBaseHeight;  // 0x6568
    private:
        TESObjectLAND::LoadedLandData * pNext;  // 0x6570
    };
    TESObjectLAND();
    virtual ~TESObjectLAND();
    virtual TESForm * CreateDuplicateForm(bool abCreateEditorID, BSTHashMap<TESForm *, TESForm *, BSTDefaultScatterTable> * apCopyMap);
    virtual bool Load(TESFile * pFile);
    virtual void SetFormID(unsigned int aiID, bool abUpdateFile);
    virtual void ClearData();
    virtual void SetAltered(bool abVal);
    virtual bool BelongsInGroup(FORM * apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly);
    virtual void CreateGroupData(FORM * apOutGroupFORM, FORM_GROUP * apParentGroup);
    OBJ_LAND * GetData();
    void FillLands8(LANDS8 * pL8, bool abForceLoad, bool * apLoaded);
    void UpdateMesh(bool, LANDS8 *);
    void AssignTexture(const COORD_DATA & aCoord, TESLandTexture * apTexture);
    void AssignTexture(const NiPoint3 & aCoord, TESLandTexture * apTexture);
    float GetDefaultWorldHeight() const;
    static TESLandTexture * GetDefaultTexture();
    TESLandTexture * GetDefaultTexture(unsigned char acBlock);
    TESLandTexture * GetMainTexture(unsigned char acBlock, unsigned short asVertIndex);
    TESLandTexture * GetMainTexture(const NiPoint3 & aCoord);
    TESLandTexture * GetTexture(unsigned char acBlock, unsigned short asTexIndex);
    int GetTextureIndex(unsigned char acBlock, TESLandTexture * apTexture);
    int GetFirstFreeIndex(unsigned char acBlock, const TESLandTexture & arTexture);
    void SetDefaultTexture(unsigned char acBlock, TESLandTexture * apTexture);
    void SetTexture(unsigned char acBlock, unsigned short asTexIndex, TESLandTexture * apTexture);
    float GetDefaultTexturePercent(int aiBlock, int aiVertIndex) const;
    float GetTexturePercent(unsigned char acBlock, unsigned short asVertIndex, unsigned short asTexIndex);
    void SetTexturePercent(unsigned char acBlock, unsigned short asVertIndex, unsigned short asTexIndex, float afPercent);
    void AdjustTextureArrays();
    void ClearAllTextures();
    void ReplaceTextureUsage(unsigned char, TESLandTexture *, TESLandTexture *);
    static void RemoveTextureFromArrays(unsigned char acBlock, unsigned short asRemoveIndex, TESObjectLAND::LoadedLandData * apLoadedData, bool abUpdatePercents);
    void RemoveTextureFromArrays(unsigned char acBlock, unsigned short asRemoveIndex, bool abUpdatePercents);
    void SetNewDefaultTexture(unsigned char acBlock, unsigned short asNewDefaultIndex);
    void AddTexturePercent(unsigned char acBlock, unsigned short asVertIndex, TESLandTexture * apTexture, float afPercent);
    void AddTexturePercentAll(unsigned char acBlock, unsigned short asVertIndex, TESLandTexture * apTexture, float afPercent);
    bool FreeLowUseTextures(unsigned char acBlock, float afMinUsage);
    float GetTextureUsePercent(unsigned char acBlock, unsigned short asTexIndex);
    void OutputToFile(const char * apLabel);
    void DrawLandBorder(bool abShow, unsigned int auiColor1);
    void GetCellXY(int & arX, int & arY) const;
    int GetCellX() const;
    int GetCellY() const;
    void GetWorldCellXY(float & arX, float & arY) const;
    float GetWorldCellX() const;
    float GetWorldCellY() const;
    TESWorldSpace * GetWorldSpace();
    virtual TESObjectCELL * GetSaveParentCell() const;
    TESObjectCELL * GetParentCell() const;
    void SetCell(TESObjectCELL * apCell);
    bool GetLandRemapped() const;
    void SetLandRemapped(bool abVal);
    bool HasGoodNormals() const;
    void SetGoodNormals(bool abVal);
    bool LoadVertices(bool abLoad3D, bool abCreateHavokData);
    bool LoadVerticesIntoArrays();
    bool CopyDataIntoArrays(float *, CHAR_NORM *, unsigned char (*)[289][3], TESLandTexture **, TESLandTexture ***, unsigned char (*)[289][12], OBJ_LAND *);
    bool UnLoadVertices();
    void Attach3D(bool abCreateHavokData);
    void Detach3D();
    bool ShouldQuadBeCulled(unsigned int auiQuad, bool abAllowAttaching) const;
    void UpdateCullState();
    bool GetCoordData(COORD_DATA * cdata, const int aiBlock, const int aiVertex, int * apCellX, int * apCellY) const;
    bool GetCoordData(COORD_DATA * cdata, const NiPoint3 & coord, unsigned int auiFlags) const;
    void GetVertexLocation(unsigned int aiBlock, unsigned int aiVertIndex, int * apCellX, int * apCellY, NiPoint3 & arReturn) const;
    void PreloadGrassData(QueuedFile * apParent);
    int GetGrassParameters(int aiBlock, int aiVertIndex, TESGrassAreaParam * apParam, unsigned int auiSize) const;
    static int GetGrassEvalSize();
    float GetBaseHeight() const;
    bool GetLandHeight(int iblock, int vertidx, float & height);
    bool GetLandHeight(const NiPoint3 & cdata, float & height);
    bool GetLandHeight(const COORD_DATA & cdata, float & height);
    float GetMinBlockHeight(int iblock);
    NiPoint2 GetMinMaxBlockHeight(int iblock);
    NiPoint2 GetMinMaxLandHeight();
    void SetExtents(NiPoint2 &);
    bool GetLandColor(const NiPoint3 & cdata, NiColorA & color);
    bool GetLandColor(const COORD_DATA & cdata, NiColorA & color);
    void GetColorA(int iblock, int index, NiColorA & color) const;
    void SetColorA(int aiBlock, int index, const NiColorA & arColor);
    BSGeometry * GetGeometry(const unsigned int arPoint);
    BSGeometry * GetGeometry(const NiPoint3 & arPoint);
    void GetLandData(const COORD_DATA & arData, float & arHeight, NiPoint3 & arLandNormal, NiPoint3 & arFaceNormal, NiColorA & arLandColor) const;
    bool GetLandNormal(const COORD_DATA & aCoord, NiPoint3 & aNormal, NiPoint3 & aFaceNormal);
    bool GetLandNormal(const NiPoint3 & aCoord, NiPoint3 & aNormal, NiPoint3 & aFaceNormal);
    bool VertexInRect(tagRECT * apRect, const NiPoint3 & aPoint);
    bool IsLandAltered();
    bool IsLoaded();
    void MarkLoaded(bool loaded);
    bool HasVertices() const;
    static unsigned short * GetDefTriListBLOCK();
    void RunGeometryEnum(const NiBound & affectbound, void (*EnumFunc)(BSGeometry *, void *), void * param);
    void RunGeometryEnum(const NiPoint3 & epicenter, float affectradius, void (*EnumFunc)(BSGeometry *, void *), void * param);
    NiNode * GetQuadLandNode(unsigned int auiBlock);
    NiPoint3 GetWorldOffsetForBlock(int aiBlock);
    static void InitializeStatics();
    static void KillStatics();
    bool CreateLandscape();
    void InitDistantTextureBlending();
    static void MergeMatchingTextures(TESLandTexture * apDefText, TESLandTexture ** apTextA, unsigned char (*apTexWeightA)[289]);
    static const char * QDefaultLandDiffuseTexture();
    static const char * QDefaultLandNormalTexture();
    static const char * QDefaultLandSpecularTexture();
    void CreateCellHfCollision(float * apHeights, unsigned short * apShapeTags, hknpBSMaterialProperties * apMaterialProperties, unsigned int auiSize, bool abForce);
    void MarkLandForHiRes();
    bool IsLandMarkedHiRes() const;
protected:
    void MakeLandTriStrips(unsigned char aiBlock);
    void GetVertex(int aiblock, int index, NiPoint3 & vert) const;
    void GetNormal(int iblock, int index, NiPoint3 & norm) const;
    void SetVertex(int aiblock, int index, const NiPoint3 & aVert);
    void SetNormal(int aiBlock, int index, const NiPoint3 & arNorm);
    void SetNormal(int aiBlock, int index, const CHAR_NORM & arNorm);
    float * QLandHeights();
    CHAR_NORM * QLandNormals();
    unsigned char * QLandColors();
    TESLandTexture ** GetDefaultTextureArray();
    void RunGeometryEnumBlock(int iblock, const NiBound & affectbound, void (*EnumFunc)(BSGeometry *, void *), void * param);
public:
    static void UpdateAllLandShaderBuffers();
    static void CopyIntoLandShaderBuffers(TESObjectLAND * apLand);
    static void RemoveFromLandShaderBuffers(TESObjectLAND * apLand);
    static void UpdateGPUShaderBuffers();
    static void ClearLandShaderBuffers();
    static void CullLandShaderBuffers();
    static void DebugOutputLandShaderData();
    static void CreateGeometry(TESObjectLAND::LoadedLandData * apLoadedData, unsigned int auiBlock);
protected:
    static bool bStaticsDefined;
    static int iLANDsinuse;
    static int iGrassEvalSize;
    static SettingT<INISettingCollection> sDefaultLandDiffuseTexture;
    static SettingT<INISettingCollection> sDefaultLandNormalTexture;
    static SettingT<INISettingCollection> sDefaultLandSpecularTexture;
private:
    OBJ_LAND Data;  // 0x28
    TESObjectCELL * pParentCell;  // 0x30
    NiPointer<QueuedFile> spQueuedTextures;  // 0x38
protected:
    TESObjectLAND::LoadedLandData * pLoadedData;  // 0x40
};

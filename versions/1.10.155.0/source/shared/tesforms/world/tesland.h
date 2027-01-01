#pragma once
#include "bscore/bsthashmap.h"
#include "bsmain/xinisetting.h"
#include <directxpackedvector.h>
#include <windows.h>
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/formcomponents/teschildcell.h"
#include "shared/formcomponents/tesform.h"

class BSGeometry;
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
template <class T> class SettingT;
template <class T> class hkRefPtr;

struct LANDS8 {
    TESObjectLAND *pNWLand;
    TESObjectLAND *pNLand;
    TESObjectLAND *pNELand;
    TESObjectLAND *pWLand;
    TESObjectLAND *pELand;
    TESObjectLAND *pSWLand;
    TESObjectLAND *pSLand;
    TESObjectLAND *pSELand;
};

struct OBJ_LAND {
    unsigned int iFlags;
};

struct CLR_RGB {
    unsigned char cR;
    unsigned char cG;
    unsigned char cB;
};

struct CHAR_NORM {
    char cX;
    char cY;
    char cZ;
};

struct HGT_STRUCT {
    float fOrigin;
    char pVdelta[1089];
};

struct FILE_TEX_DATA {
    unsigned int iTextureID;
    unsigned char cBlock;
    unsigned short sIndex;
};

struct FILE_TEX_VERT_DATA {
    unsigned short iVertIndex;
    float fPercent;
};

struct COORD_DATA {
    NiPoint2 Cellpoint;
    NiPoint2 Blockpoint;
    tagPOINT Block;
    int iBlock;
    NiPoint2 Tilepoint;
    tagPOINT Tile;
    int iShape;
    NiPoint3 Vertcoord;
    int iVertidx;
    int iTrivertidx[3];
    bool bTriright;
    bool bTriupper;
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
        DirectX::PackedVector::XMHALF4 PositionXYZTangentX;
        DirectX::PackedVector::XMHALF2 TexcoordUV;
        unsigned char NormalXYZTangentY[4];
        unsigned char BinormalXYZTangentZ[4];
        unsigned char ColorRGBA[4];
        unsigned char Texweight[8];
    };
    struct LoadedLandData {
        static void InitSDM();
        static void KillSDM();
        static TESObjectLAND::LoadedLandData *Request();
        static void Release(TESObjectLAND::LoadedLandData *apLoadedLandData);
    private:
        LoadedLandData();
        ~LoadedLandData();
    public:
        NiNode *ppMesh[4];
        float pfHeights[1156];
        unsigned char pPercentArrays[4][289][12];
        unsigned char pColors[4][289][3];
        CHAR_NORM pNormals[4][289];
        BSTArray<hkRefPtr<const hknpShape> > SaveLoadHfDataA;
        NiPointer<BSTriShape> spGeom[4];
        NiPointer<BSTriShape> spBorder;
        NiPoint2 HeightExtents;
        TESLandTexture *pDefQuadTexture[4];
        TESLandTexture *pQuadTextureArray[4][12];
        int iCellX;
        int iCellY;
        float fBaseHeight;
    private:
        TESObjectLAND::LoadedLandData *pNext;
    };
    TESObjectLAND();
    virtual ~TESObjectLAND();
    virtual TESForm *CreateDuplicateForm(bool abCreateEditorID, BSTHashMap<TESForm *, TESForm *> *apCopyMap);
    virtual bool Load(TESFile *pFile);
    virtual void SetFormID(unsigned int aiID, bool abUpdateFile);
    virtual void ClearData();
    virtual void SetAltered(bool abVal);
    virtual bool BelongsInGroup(FORM *apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly);
    virtual void CreateGroupData(FORM *apOutGroupFORM, FORM_GROUP *apParentGroup);
    OBJ_LAND *GetData() { return &Data; }
    void FillLands8(LANDS8 *pL8, bool abForceLoad, bool *apLoaded);
    void UpdateMesh(bool, LANDS8 *);
    void AssignTexture(const COORD_DATA &aCoord, TESLandTexture *apTexture);
    void AssignTexture(const NiPoint3 &aCoord, TESLandTexture *apTexture);
    float GetDefaultWorldHeight() const;
    static TESLandTexture *GetDefaultTexture();
    TESLandTexture *GetDefaultTexture(unsigned char acBlock);
    TESLandTexture *GetMainTexture(unsigned char acBlock, unsigned short asVertIndex);
    TESLandTexture *GetMainTexture(const NiPoint3 &aCoord);
    TESLandTexture *GetTexture(unsigned char acBlock, unsigned short asTexIndex);
    int GetTextureIndex(unsigned char acBlock, TESLandTexture *apTexture);
    int GetFirstFreeIndex(unsigned char acBlock, const TESLandTexture &arTexture);
    void SetDefaultTexture(unsigned char acBlock, TESLandTexture *apTexture);
    void SetTexture(unsigned char acBlock, unsigned short asTexIndex, TESLandTexture *apTexture);
    float GetDefaultTexturePercent(int aiBlock, int aiVertIndex) const;
    float GetTexturePercent(unsigned char acBlock, unsigned short asVertIndex, unsigned short asTexIndex);
    void SetTexturePercent(unsigned char acBlock, unsigned short asVertIndex, unsigned short asTexIndex, float afPercent);
    void AdjustTextureArrays();
    void ClearAllTextures();
    void ReplaceTextureUsage(unsigned char, TESLandTexture *, TESLandTexture *);
    static void RemoveTextureFromArrays(unsigned char acBlock, unsigned short asRemoveIndex, TESObjectLAND::LoadedLandData *apLoadedData,
                                        bool abUpdatePercents);
    void RemoveTextureFromArrays(unsigned char acBlock, unsigned short asRemoveIndex, bool abUpdatePercents);
    void SetNewDefaultTexture(unsigned char acBlock, unsigned short asNewDefaultIndex);
    void AddTexturePercent(unsigned char acBlock, unsigned short asVertIndex, TESLandTexture *apTexture, float afPercent);
    void AddTexturePercentAll(unsigned char acBlock, unsigned short asVertIndex, TESLandTexture *apTexture, float afPercent);
    bool FreeLowUseTextures(unsigned char acBlock, float afMinUsage);
    float GetTextureUsePercent(unsigned char acBlock, unsigned short asTexIndex);
    void OutputToFile(const char *apLabel);
    void DrawLandBorder(bool abShow, unsigned int auiColor1);
    void GetCellXY(int &arX, int &arY) const;
    int GetCellX() const;
    int GetCellY() const;
    void GetWorldCellXY(float &arX, float &arY) const;
    float GetWorldCellX() const;
    float GetWorldCellY() const;
    TESWorldSpace *GetWorldSpace();
    virtual TESObjectCELL *GetSaveParentCell() const { return pParentCell; }
    TESObjectCELL *GetParentCell() const { return pParentCell; }
    void SetCell(TESObjectCELL *apCell);
    bool GetLandRemapped() const;
    void SetLandRemapped(bool abVal);
    bool HasGoodNormals() const;
    void SetGoodNormals(bool abVal);
    bool LoadVertices(bool abLoad3D, bool abCreateHavokData);
    bool LoadVerticesIntoArrays();
    bool CopyDataIntoArrays(float *, CHAR_NORM *, unsigned char (*)[289][3], TESLandTexture **, TESLandTexture ***,
                            unsigned char (*)[289][12], OBJ_LAND *);
    bool UnLoadVertices();
    void Attach3D(bool abCreateHavokData);
    void Detach3D();
    bool ShouldQuadBeCulled(unsigned int auiQuad, bool abAllowAttaching) const;
    void UpdateCullState();
    bool GetCoordData(COORD_DATA *cdata, const int aiBlock, const int aiVertex, int *apCellX, int *apCellY) const;
    bool GetCoordData(COORD_DATA *cdata, const NiPoint3 &coord, unsigned int auiFlags) const;
    void GetVertexLocation(unsigned int aiBlock, unsigned int aiVertIndex, int *apCellX, int *apCellY, NiPoint3 &arReturn) const;
    void PreloadGrassData(QueuedFile *apParent);
    int GetGrassParameters(int aiBlock, int aiVertIndex, TESGrassAreaParam *apParam, unsigned int auiSize) const;
    static int GetGrassEvalSize() { return iGrassEvalSize; }
    float GetBaseHeight() const { return pLoadedData ? pLoadedData->fBaseHeight : 0.0f; }
    bool GetLandHeight(int iblock, int vertidx, float &height);
    bool GetLandHeight(const NiPoint3 &cdata, float &height);
    bool GetLandHeight(const COORD_DATA &cdata, float &height);
    float GetMinBlockHeight(int iblock);
    NiPoint2 GetMinMaxBlockHeight(int iblock);
    NiPoint2 GetMinMaxLandHeight();
    void SetExtents(NiPoint2 &);
    bool GetLandColor(const NiPoint3 &cdata, NiColorA &color);
    bool GetLandColor(const COORD_DATA &cdata, NiColorA &color);
    void GetColorA(int iblock, int index, NiColorA &color) const;
    void SetColorA(int aiBlock, int index, const NiColorA &arColor);
    BSGeometry *GetGeometry(const unsigned int arPoint);
    BSGeometry *GetGeometry(const NiPoint3 &arPoint);
    void GetLandData(const COORD_DATA &arData, float &arHeight, NiPoint3 &arLandNormal, NiPoint3 &arFaceNormal,
                     NiColorA &arLandColor) const;
    bool GetLandNormal(const COORD_DATA &aCoord, NiPoint3 &aNormal, NiPoint3 &aFaceNormal);
    bool GetLandNormal(const NiPoint3 &aCoord, NiPoint3 &aNormal, NiPoint3 &aFaceNormal);
    bool VertexInRect(tagRECT *apRect, const NiPoint3 &aPoint);
    bool IsLandAltered();
    bool IsLoaded();
    void MarkLoaded(bool loaded);
    bool HasVertices() const { return pLoadedData != 0; }
    static unsigned short *GetDefTriListBLOCK();
    void RunGeometryEnum(const NiBound &affectbound, void (*EnumFunc)(BSGeometry *, void *), void *param);
    void RunGeometryEnum(const NiPoint3 &epicenter, float affectradius, void (*EnumFunc)(BSGeometry *, void *), void *param);
    NiNode *GetQuadLandNode(unsigned int auiBlock);
    NiPoint3 GetWorldOffsetForBlock(int aiBlock);
    static void InitializeStatics();
    static void KillStatics();
    bool CreateLandscape();
    void InitDistantTextureBlending();
    static void MergeMatchingTextures(TESLandTexture *apDefText, TESLandTexture **apTextA, unsigned char (*apTexWeightA)[289]);
    static const char *QDefaultLandDiffuseTexture();
    static const char *QDefaultLandNormalTexture();
    static const char *QDefaultLandSpecularTexture();
    void CreateCellHfCollision(float *apHeights, unsigned short *apShapeTags, hknpBSMaterialProperties *apMaterialProperties,
                               unsigned int auiSize, bool abForce);
    void MarkLandForHiRes();
    bool IsLandMarkedHiRes() const;
protected:
    void MakeLandTriStrips(unsigned char aiBlock);
    void GetVertex(int aiblock, int index, NiPoint3 &vert) const;
    void GetNormal(int iblock, int index, NiPoint3 &norm) const;
    void SetVertex(int aiblock, int index, const NiPoint3 &aVert);
    void SetNormal(int aiBlock, int index, const NiPoint3 &arNorm);
    void SetNormal(int aiBlock, int index, const CHAR_NORM &arNorm);
    float *QLandHeights();
    CHAR_NORM *QLandNormals();
    unsigned char *QLandColors();
    TESLandTexture **GetDefaultTextureArray();
    void RunGeometryEnumBlock(int iblock, const NiBound &affectbound, void (*EnumFunc)(BSGeometry *, void *), void *param);
public:
    static void UpdateAllLandShaderBuffers();
    static void CopyIntoLandShaderBuffers(TESObjectLAND *apLand);
    static void RemoveFromLandShaderBuffers(TESObjectLAND *apLand);
    static void UpdateGPUShaderBuffers();
    static void ClearLandShaderBuffers();
    static void CullLandShaderBuffers();
    static void DebugOutputLandShaderData();
    static void CreateGeometry(TESObjectLAND::LoadedLandData *apLoadedData, unsigned int auiBlock);
protected:
    static bool bStaticsDefined;
    static int iLANDsinuse;
    static int iGrassEvalSize;
    static SettingT<INISettingCollection> sDefaultLandDiffuseTexture;
    static SettingT<INISettingCollection> sDefaultLandNormalTexture;
    static SettingT<INISettingCollection> sDefaultLandSpecularTexture;
private:
    OBJ_LAND Data;
    TESObjectCELL *pParentCell;
    NiPointer<QueuedFile> spQueuedTextures;
protected:
    TESObjectLAND::LoadedLandData *pLoadedData;
};

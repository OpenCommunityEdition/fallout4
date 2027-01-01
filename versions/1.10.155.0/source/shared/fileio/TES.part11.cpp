#include "f4_common.h"
#include <float.h>
#include <math.h>
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <xmmintrin.h>

// @f4 0x1400f75a0
// TES::LineVsRect   tes.cpp:1426
namespace f4m_1400f75a0 {
struct tagRECT {
  long left, top, right, bottom;
};
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator-(const NiPoint3 &p) const {
    return NiPoint3(x - p.x, y - p.y, z - p.z);
  }
  NiPoint3 operator+(const NiPoint3 &p) const {
    return NiPoint3(x + p.x, y + p.y, z + p.z);
  }
  float Length() const { return sqrtf(x * x + y * y + z * z); }
  void Unitize();
};
class TES {
public:
  static bool LineVsRect(const tagRECT &, const NiPoint3 &, const NiPoint3 &,
                         NiPoint3 &);
};
// src: PC_PDB_2019 0x1400f75a0
bool TES::LineVsRect(const tagRECT &aTestRect, const NiPoint3 &aStartPt,
                     const NiPoint3 &aEndPt, NiPoint3 &aOutputIntersectPt) {
  bool intersects = false;
  if (aTestRect.left >= aTestRect.right)
    return false;
  if (aTestRect.bottom >= aTestRect.top)
    return false;
  if (aStartPt.x < static_cast<float>(aTestRect.left) &&
      aEndPt.x < static_cast<float>(aTestRect.left))
    return false;
  if (aStartPt.y < static_cast<float>(aTestRect.bottom) &&
      aEndPt.y < static_cast<float>(aTestRect.bottom))
    return false;
  if (aStartPt.x > static_cast<float>(aTestRect.right) &&
      aEndPt.x > static_cast<float>(aTestRect.right))
    return false;
  if (aStartPt.y > static_cast<float>(aTestRect.top) &&
      aEndPt.y > static_cast<float>(aTestRect.top))
    return false;
  if (aStartPt.x > static_cast<float>(aTestRect.left) &&
      aStartPt.x < static_cast<float>(aTestRect.right) &&
      aStartPt.y > static_cast<float>(aTestRect.bottom) &&
      aStartPt.y < static_cast<float>(aTestRect.top) &&
      aEndPt.x > static_cast<float>(aTestRect.left) &&
      aEndPt.x < static_cast<float>(aTestRect.right) &&
      aEndPt.y > static_cast<float>(aTestRect.bottom) &&
      aEndPt.y < static_cast<float>(aTestRect.top))
    return false;
  if (aEndPt.x != aStartPt.x && aEndPt.y != aStartPt.y) {
    NiPoint3 first(FLT_MAX, FLT_MAX, FLT_MAX),
        second(FLT_MAX, FLT_MAX, FLT_MAX);
    int count = 0;
    float dx = aEndPt.x - aStartPt.x, dy = aEndPt.y - aStartPt.y;
    float slope = dy / dx, intercept = aEndPt.y - aEndPt.x * slope;
    float y = static_cast<float>(aTestRect.left) * slope + intercept;
    if (y <= static_cast<float>(aTestRect.top) &&
        y >= static_cast<float>(aTestRect.bottom)) {
      first = NiPoint3(static_cast<float>(aTestRect.left), y, 0);
      ++count;
    }
    float inverseSlope = 1.0f / slope;
    float x = (static_cast<float>(aTestRect.top) - intercept) * inverseSlope;
    if (x <= static_cast<float>(aTestRect.right) &&
        x >= static_cast<float>(aTestRect.left)) {
      if (count == 0)
        first = NiPoint3(x, static_cast<float>(aTestRect.top), 0);
      else
        second = NiPoint3(x, static_cast<float>(aTestRect.top), 0);
      ++count;
    }
    if (count < 2) {
      y = static_cast<float>(aTestRect.right) * slope + intercept;
      if (y <= static_cast<float>(aTestRect.top) &&
          y >= static_cast<float>(aTestRect.bottom)) {
        if (count == 0)
          first = NiPoint3(static_cast<float>(aTestRect.right), y, 0);
        else
          second = NiPoint3(static_cast<float>(aTestRect.right), y, 0);
        ++count;
      }
    }
    if (count < 2) {
      x = (static_cast<float>(aTestRect.bottom) - intercept) * inverseSlope;
      if (x <= static_cast<float>(aTestRect.right) &&
          x >= static_cast<float>(aTestRect.left)) {
        if (count == 0)
          first = NiPoint3(x, static_cast<float>(aTestRect.bottom), 0);
        else
          second = NiPoint3(x, static_cast<float>(aTestRect.bottom), 0);
        ++count;
      }
    }
    if (count) {
      intersects = true;
      if (count == 2) {
        if (aStartPt.x > static_cast<float>(aTestRect.left) &&
            aStartPt.x < static_cast<float>(aTestRect.right) &&
            aStartPt.y > static_cast<float>(aTestRect.bottom) &&
            aStartPt.y < static_cast<float>(aTestRect.top)) {
          NiPoint3 linevect(aEndPt.x - aStartPt.x, aEndPt.y - aStartPt.y, 0);
          NiPoint3 intersect1vect(first.x - aStartPt.x, first.y - aStartPt.y,
                                  0);
          linevect.Unitize();
          intersect1vect.Unitize();
          if ((linevect + intersect1vect).Length() > 1.0f)
            aOutputIntersectPt = first;
          else
            aOutputIntersectPt = second;
        } else if ((first - aStartPt).Length() < (second - aStartPt).Length())
          aOutputIntersectPt = first;
        else
          aOutputIntersectPt = second;
      } else
        aOutputIntersectPt = first;
    }
  } else if (aEndPt.x == aStartPt.x && aStartPt.y == aEndPt.y) {
    if (aStartPt.x <= static_cast<float>(aTestRect.right) &&
        aStartPt.x >= static_cast<float>(aTestRect.left) &&
        aStartPt.y <= static_cast<float>(aTestRect.top) &&
        aStartPt.y >= static_cast<float>(aTestRect.bottom)) {
      intersects = true;
      aOutputIntersectPt = aStartPt;
    }
  } else if (aEndPt.x == aStartPt.x) {
    if (aStartPt.x <= static_cast<float>(aTestRect.right) &&
        aStartPt.x >= static_cast<float>(aTestRect.left)) {
      const float boundTop = float(aTestRect.top),
                  boundBottom = float(aTestRect.bottom);
      intersects = true;
      if (aStartPt.y > aEndPt.y) {
        aOutputIntersectPt.x = aStartPt.x;
        aOutputIntersectPt.y = boundTop;
        aOutputIntersectPt.z = 0;
      } else {
        aOutputIntersectPt.x = aStartPt.x;
        aOutputIntersectPt.y = boundBottom;
        aOutputIntersectPt.z = 0;
      }
    }
  } else if (aStartPt.y == aEndPt.y) {
    if (aStartPt.y <= static_cast<float>(aTestRect.top) &&
        aStartPt.y >= static_cast<float>(aTestRect.bottom)) {
      const float boundLeft = float(aTestRect.left),
                  boundRight = float(aTestRect.right);
      intersects = true;
      if (aStartPt.x > aEndPt.x) {
        aOutputIntersectPt.y = aStartPt.y;
        aOutputIntersectPt.x = boundRight;
        aOutputIntersectPt.z = 0;
      } else {
        aOutputIntersectPt.y = aStartPt.y;
        aOutputIntersectPt.x = boundLeft;
        aOutputIntersectPt.z = 0;
      }
    }
  }
  return intersects;
}
}   // namespace f4m_1400f75a0

// @f4 0x1400fa2d0
// TES::GetLandTexture   tes.cpp:7298
namespace f4m_1400fa2e0 {
// src: PC_PDB_2019 0x1400fa2e0

class TESLandTexture {};

struct LandTextureCache {
    uint64_t unk00;
    TESLandTexture* tex; // +0x08
    int x; // +0x10
    int y; // +0x14
};

LandTextureCache* GetOptimizationData();

// src: PC_PDB_2019 0x1400fa2e0
class TESObjectLAND {
public:
    TESLandTexture* GetMainTexture(const NiPoint3& arPos);
};

// src: PC_PDB_2019 0x1400fa2e0
class TESObjectCELL {
public:
    TESObjectLAND* GetLand();
};

// src: PC_PDB_2019 0x1400fa2e0
class TES {
public:
    TESObjectCELL* GetGridCellCell(int aiX, int aiY);
    TESLandTexture* GetLandTexture(const NiPoint3& arPos);
};

static int FloorFloat(float afVal)
{
    int i = static_cast<int>(afVal);
    float f = static_cast<float>(i);
    float res = (afVal - f < 0.0f) ? (f - 1.0f) : f;
    return static_cast<int>(res);
}

// src: PC_PDB_2019 0x1400fa2e0
TESLandTexture* TES::GetLandTexture(const NiPoint3& arPos)
{
    LandTextureCache* pCache = GetOptimizationData();
    int gridX = FloorFloat(arPos.x);
    int gridY = FloorFloat(arPos.y);
    int cacheX = gridX - (gridX % 128);
    int cacheY = gridY - (gridY % 128);
    if (cacheX == pCache->x && cacheY == pCache->y) {
        return pCache->tex;
    }
    TESObjectCELL* pCell = GetGridCellCell(gridX >> 12, gridY >> 12);
    if (!pCell) {
        return 0;
    }
    TESLandTexture* pTex = pCell->GetLand()->GetMainTexture(arPos);
    if (pTex) {
        pCache->tex = pTex;
        pCache->x = cacheX;
        pCache->y = cacheY;
    }
    return pTex;
}
}   // namespace f4m_1400fa2e0

// @f4 0x1400fa470
// TES::LineVsLand   tes.cpp:7390
namespace f4m_1400fa480 {
extern const float DAT_142c56184;
struct NiPoint3 {
  float x, y, z;
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    NiPoint3 v = {x - rhs.x, y - rhs.y, z - rhs.z};
    return v;
  }
  void operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
  }
  void operator+=(const NiPoint3 &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
  }
  void operator-=(const NiPoint3 &rhs) {
    x -= rhs.x;
    y -= rhs.y;
    z -= rhs.z;
  }
  float normalize() {
    float sum = x * x;
    sum += y * y;
    sum += z * z;
    float length = sqrtf(sum);
    if (length > 1e-6f) {
      *this *= 1.0f / length;
    } else {
      x = 0;
      y = 0;
      z = 0;
      length = 0;
    }
    return length;
  }
};
struct TerrainLand;
struct WorldSpace;
enum CellState {
  NotLoaded,
  Unloading,
  LoadingData,
  Loading,
  Loaded,
  Detaching,
  AttachQueued,
  Attaching,
  Attached
};
struct Cell {
  char formData[0x44];
  unsigned char state;
};
static unsigned getState(const Cell *c) { return c->state; }
struct CellGrid;
struct DataHandler;
extern unsigned DAT_1436d9b50;
extern DataHandler *DAT_1458cf080;
extern Cell **GridCellArray_Get(CellGrid *, int, int);
extern Cell *TESDataHandler_GetCellFromCellCoord(DataHandler *, int, int, WorldSpace *, bool);
extern TerrainLand *TESObjectCELL_GetLand(Cell *);
extern bool TESObjectLAND_GetLandHeight(TerrainLand *, const NiPoint3 &, float &);
struct World {
  char worldState[0x18];
  CellGrid *grid;
  char gridState[0x28];
  int centerX, centerY;
  char locationState[0x88];
  WorldSpace *worldSpace;
  static int coordinate(float value) {
    float n = float(int(value));
    return int(value - n < 0.0f ? n - 1.0f : n) >> 12;
  }
  Cell *cellAtGrid(int x, int y) const {
    unsigned size = DAT_1436d9b50;
    int ix = x + int(size / 2) - centerX;
    int iy = y + int(size / 2) - centerY;
    Cell *cell = 0;
    if (ix < int(size) && iy < int(size) && ix >= 0 && iy >= 0)
      cell = *GridCellArray_Get(grid, ix, iy);
    if (!cell && worldSpace)
      cell =
          TESDataHandler_GetCellFromCellCoord(DAT_1458cf080, short(x), short(y), worldSpace, false);
    return cell;
  }
};
bool TES_LineVsLand(const World &world, const NiPoint3 &start,
                   const NiPoint3 &end, NiPoint3 &point, float stepSize) {
  NiPoint3 step = end - start;
  float length = step.normalize();
  point.x = start.x;
  point.y = start.y;
  point.z = start.z;
  int count = int(length / stepSize);
  step *= stepSize;
  float elevation;
  for (int i = 0; i < count; ++i) {
    int x = World::coordinate(point.x);
    int y = World::coordinate(point.y);
    elevation = DAT_142c56184;
    Cell *cell = world.cellAtGrid(x, y);
    if (!cell)
      return false;
    bool found = false;
    switch (getState(cell)) {
    case Loading:
    case Loaded:
    case Detaching:
    case AttachQueued:
    case Attaching:
    case Attached:
      found = TESObjectLAND_GetLandHeight(TESObjectCELL_GetLand(cell), point, elevation);
      break;
    }
    if (!found)
      return false;
    if (elevation >= point.z) {
      point -= step;
      return true;
    }
    point += step;
  }
  point -= step;
  int x = World::coordinate(end.x);
  int y = World::coordinate(end.y);
  elevation = DAT_142c56184;
  Cell *cell = world.cellAtGrid(x, y);
  bool found = false;
  if (cell) {
    switch (getState(cell)) {
    case Loading:
    case Loaded:
    case Detaching:
    case AttachQueued:
    case Attaching:
    case Attached:
      found = TESObjectLAND_GetLandHeight(TESObjectCELL_GetLand(cell), end, elevation);
      break;
    }
  }
  if (!found)
    return false;
  if (elevation >= end.z)
    return true;
  return false;
}
}   // namespace f4m_1400fa480

// @f4 0x1400fecb0
// TES::InitFadeOutMultipliers   tes.cpp:764
namespace f4m_1400fecc0 {
extern float DAT_1436d4d68;
extern float DAT_1436d4d50;
extern float DAT_1436d4d80;
extern float DAT_1436d4d98;
extern float BSFadeNode_pfFadeOutMultiplierA;
extern float DAT_1438c4e1c;
extern float DAT_1438c4e20;
extern float DAT_1438c4e24;
extern float DAT_1438c4e28;
extern float DAT_1438c4e2c;
extern float DAT_1438c4e38;
extern float DAT_1438c4e40;
extern void* pPlayer;
extern void* DAT_1458d0a98;

class BGSGrassManager
{
public:
    void UpdateGrassRadius();
};

struct FadeOutMultiplierSource
{
    unsigned char pad00[0x78];
    float fadeOutMultiplier;
};

struct FadeOutMultiplierHolder
{
    unsigned char pad00[0xcc8];
    FadeOutMultiplierSource* source;
};

class TES
{
public:
    static void InitFadeOutMultipliers();
};

// src: PC_PDB_2019 0x1400fecc0
void TES::InitFadeOutMultipliers()
{
    FadeOutMultiplierHolder* holder = (FadeOutMultiplierHolder*)pPlayer;
    float fadeOut = DAT_1436d4d50;
    float distant = DAT_1436d4d68;
    DAT_1438c4e20 = distant;
    if (holder)
    {
        FadeOutMultiplierSource* source = holder->source;
        if (source)
        {
            float multiplier = source->fadeOutMultiplier;
            if (multiplier != 0.0f)
                fadeOut *= multiplier;
        }
    }
    float common = DAT_1436d4d80;
    DAT_1438c4e24 = fadeOut;
    BSFadeNode_pfFadeOutMultiplierA = common;
    DAT_1438c4e1c = common;
    DAT_1438c4e28 = common;
    DAT_1438c4e2c = common;
    DAT_1438c4e38 = common;
    DAT_1438c4e40 = DAT_1436d4d98;
    ((BGSGrassManager*)DAT_1458d0a98)->UpdateGrassRadius();
}
}   // namespace f4m_1400fecc0

// @f4 0x140102f70
// TES::ForEachLoadedCellOverlappingAABB<ForEachReferenceFunc<TES::FilterRefsByRadius<`anonymous namespace'::FilterReferencesForAllKeywordsOfSet<`anonymous namespace'::CollectReferences> > > >   tes.h:675
namespace f4m_140102f80 {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class TESWorldSpace;
class GridDistantArray;
class NiNode;
class NiDirectionalLight;
class NiFogProperty;
class TESRegion;
class Sky;
class ImageSpaceModifierInstance;
template <class T> class NiPointer
{
public:
    T* m_pObject;
};
struct PositionPlayerEvent;
namespace BSResource { namespace Archive2 { struct StreamOpenedEvent; } }

class NiPoint2
{
public:
    float x;
    float y;

    NiPoint2(float fX, float fY) : x(fX), y(fY) {}
    NiPoint2 operator+(const NiPoint2& kPt) const { return NiPoint2(x + kPt.x, y + kPt.y); }
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    void* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESFullName : public BaseFormComponent
{
public:
    const char* pFullName;
};

class TESObjectCELL : public TESForm, public TESFullName
{
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;

    void GetWorldXandY(float& afX, float& afY) const;
};

struct GridCell
{
    TESObjectCELL* pCell;
};

class GridArray
{
public:
    virtual ~GridArray();

    int iUnknown08;               // meaning unknown
    int iUnknown0C;               // meaning unknown
    unsigned int uiDimension;     // name guessed: cells per side (set from uGridsToLoad)
};

class GridCellArray : public GridArray
{
public:
    GridCell* Get(unsigned int auiX, unsigned int auiY) const;

    template <class F>
    BSContainer::ForEachResult ForEachAttachedCell(const F& arFunc, TESObjectCELL* apStartCell)
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (unsigned int x = 0; x < uiDimension && result == BSContainer::kContinue; ++x) {
            for (unsigned int y = 0; y < uiDimension && result == BSContainer::kContinue; ++y) {
                TESObjectCELL* pCell = Get(x, y)->pCell;
                if (pCell && pCell->cCellState == 8) {
                    if (apStartCell) {
                        if (apStartCell != pCell)
                            continue;
                        apStartCell = 0;
                    }
                    result = arFunc(pCell);
                }
            }
        }
        return result;
    }
};

class TESWorldSpace
{
public:
    TESObjectCELL* GetSkyCell();
};

template <class F> struct ForEachReferenceFunc
{
    const F& rFunc;

    BSContainer::ForEachResult operator()(TESObjectCELL* pCell) const;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>,
            public BSTEventSink<PositionPlayerEvent>
{
public:
    template <class T> class FilterRefsByRadius;

    TESObjectCELL* GetSkyCell() const
    {
        return pWorldSpace ? pWorldSpace->GetSkyCell() : 0;
    }

    template <class F>
    BSContainer::ForEachResult ForEachLoadedCellOverlappingAABB(const F& arFunc, const NiPoint3& arAABBCenter,
                                                                float afHalfWidth) const;

    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
    TESObjectCELL** pInteriorBuffer;
    TESObjectCELL** pExteriorBuffer;
    unsigned int iTempInteriorBufferSize;
    unsigned int iTempExteriorBufferSize;
    int iSaveGridX;
    int iSaveGridY;
    void (*pfnTACCallbackFunc)();   // signature unknown
    void* pTACCallbackData;
    TESRegion* pTACRegionFilter;
    Sky* pSky;
    BSSimpleList<NiPointer<ImageSpaceModifierInstance> > listActiveImageSpaceModifiers;
    unsigned int iTotalToLoad;
    unsigned int iLoaded;
    unsigned __int64 CellCaptureStartTime;
    bool bDisablePercentageUpdate;
    bool bShowLANDborders;
    bool bFadeWhenLoading;
    bool bForceUpdateMultiBoundExterior;
    bool bCollisionBoxes;
    bool bRunningCellTests;
    bool bRunningCellTests2;
    bool bRunningGraphicsTests;
    bool bRunningCellListGraphicsTests;
    bool bRunningSubmergedObjectTest;
    bool bAllowUnusedPurge;
    float fCell_delta_x;
    float fCell_delta_y;
    TESWorldSpace* pWorldSpace;
};

// The TES singleton.
extern TES* tes_f;
// Width of one exterior cell in world units.
extern float CELL_WIDTH_FLOAT;

namespace {
class CollectReferences;
template <class T> class FilterReferencesOfAnyBaseObjectOfSet;
}

typedef TES::FilterRefsByRadius<FilterReferencesOfAnyBaseObjectOfSet<CollectReferences> > CollectByRadiusFilter;
typedef ForEachReferenceFunc<CollectByRadiusFilter> CollectByRadiusFunc;

// TESObjectCELL::ForEachReference<CollectByRadiusFilter> (its name has an anonymous-namespace type, so the
// symbol map cannot bind it; called by its address name).
BSContainer::ForEachResult TESObjectCELL_ForEachReference(TESObjectCELL* pCell, const CollectByRadiusFilter& arFunc);

template <>
inline BSContainer::ForEachResult CollectByRadiusFunc::operator()(TESObjectCELL* pCell) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (pCell)
        result = TESObjectCELL_ForEachReference(pCell, rFunc);
    return result;
}

// Calls the wrapped reference visitor for a cell whose square overlaps the bounds (name guessed).
template <class F> struct ForEachCellInBoundsFunctor
{
    const F& rFunc;
    float fMinX;
    float fMaxX;
    float fMinY;
    float fMaxY;

    ForEachCellInBoundsFunctor(const F& arFunc, float afMinX, float afMaxX, float afMinY, float afMaxY)
        : rFunc(arFunc), fMinX(afMinX), fMaxX(afMaxX), fMinY(afMinY), fMaxY(afMaxY)
    {
    }

    BSContainer::ForEachResult operator()(TESObjectCELL* pCell) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        float fCellX;
        float fCellY;
        pCell->GetWorldXandY(fCellX, fCellY);
        NiPoint2 kCellMin(fCellX, fCellY);
        NiPoint2 kCellMax = kCellMin + NiPoint2(CELL_WIDTH_FLOAT, CELL_WIDTH_FLOAT);
        if (kCellMin.x < fMaxX && kCellMax.x > fMinX && kCellMin.y < fMaxY && kCellMax.y > fMinY)
            result = rFunc(pCell);
        return result;
    }
};

// src: PC_PDB_2019 0x140102f80
template <class F>
BSContainer::ForEachResult TES::ForEachLoadedCellOverlappingAABB(const F& arFunc, const NiPoint3& arAABBCenter,
                                                                 float afHalfWidth) const
{
    BSContainer::ForEachResult result;
    TESObjectCELL* pInterior = tes_f->pInteriorCell;
    if (pInterior) {
        result = arFunc(pInterior);
    } else {
        float fMinX = arAABBCenter.x - afHalfWidth;
        float fMaxX = arAABBCenter.x + afHalfWidth;
        float fMinY = arAABBCenter.y - afHalfWidth;
        float fMaxY = arAABBCenter.y + afHalfWidth;
        result = pGridCellA->ForEachAttachedCell(ForEachCellInBoundsFunctor<F>(arFunc, fMinX, fMaxX, fMinY, fMaxY), 0);
        if (result == BSContainer::kContinue)
            result = arFunc(GetSkyCell());
    }
    return result;
}


template BSContainer::ForEachResult TES::ForEachLoadedCellOverlappingAABB(const CollectByRadiusFunc&, const NiPoint3&,
                                                                          float) const;
}   // namespace f4m_140102f80

// @f4 0x140103160
// TES::ForEachLoadedCellOverlappingAABB<ForEachReferenceFunc<TES::FilterRefsByRadius<`anonymous namespace'::FilterReferencesForAllKeywordsOfSet<`anonymous namespace'::FindClosestReference> > > >   tes.h:675
namespace f4m_140103170 {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class TESWorldSpace;
class GridDistantArray;
class NiNode;
class NiDirectionalLight;
class NiFogProperty;
class TESRegion;
class Sky;
class ImageSpaceModifierInstance;
template <class T> class NiPointer
{
public:
    T* m_pObject;
};
struct PositionPlayerEvent;
namespace BSResource { namespace Archive2 { struct StreamOpenedEvent; } }

class NiPoint2
{
public:
    float x;
    float y;

    NiPoint2(float fX, float fY) : x(fX), y(fY) {}
    NiPoint2 operator+(const NiPoint2& kPt) const { return NiPoint2(x + kPt.x, y + kPt.y); }
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    void* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESFullName : public BaseFormComponent
{
public:
    const char* pFullName;
};

class TESObjectCELL : public TESForm, public TESFullName
{
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;

    void GetWorldXandY(float& afX, float& afY) const;
};

struct GridCell
{
    TESObjectCELL* pCell;
};

class GridArray
{
public:
    virtual ~GridArray();

    int iUnknown08;               // meaning unknown
    int iUnknown0C;               // meaning unknown
    unsigned int uiDimension;     // name guessed: cells per side (set from uGridsToLoad)
};

class GridCellArray : public GridArray
{
public:
    GridCell* Get(unsigned int auiX, unsigned int auiY) const;

    template <class F>
    BSContainer::ForEachResult ForEachAttachedCell(const F& arFunc, TESObjectCELL* apStartCell)
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (unsigned int x = 0; x < uiDimension && result == BSContainer::kContinue; ++x) {
            for (unsigned int y = 0; y < uiDimension && result == BSContainer::kContinue; ++y) {
                TESObjectCELL* pCell = Get(x, y)->pCell;
                if (pCell && pCell->cCellState == 8) {
                    if (apStartCell) {
                        if (apStartCell != pCell)
                            continue;
                        apStartCell = 0;
                    }
                    result = arFunc(pCell);
                }
            }
        }
        return result;
    }
};

class TESWorldSpace
{
public:
    TESObjectCELL* GetSkyCell();
};

template <class F> struct ForEachReferenceFunc
{
    const F& rFunc;

    BSContainer::ForEachResult operator()(TESObjectCELL* pCell) const;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>,
            public BSTEventSink<PositionPlayerEvent>
{
public:
    template <class T> class FilterRefsByRadius;

    TESObjectCELL* GetSkyCell() const
    {
        return pWorldSpace ? pWorldSpace->GetSkyCell() : 0;
    }

    template <class F>
    BSContainer::ForEachResult ForEachLoadedCellOverlappingAABB(const F& arFunc, const NiPoint3& arAABBCenter,
                                                                float afHalfWidth) const;

    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
    TESObjectCELL** pInteriorBuffer;
    TESObjectCELL** pExteriorBuffer;
    unsigned int iTempInteriorBufferSize;
    unsigned int iTempExteriorBufferSize;
    int iSaveGridX;
    int iSaveGridY;
    void (*pfnTACCallbackFunc)();   // signature unknown
    void* pTACCallbackData;
    TESRegion* pTACRegionFilter;
    Sky* pSky;
    BSSimpleList<NiPointer<ImageSpaceModifierInstance> > listActiveImageSpaceModifiers;
    unsigned int iTotalToLoad;
    unsigned int iLoaded;
    unsigned __int64 CellCaptureStartTime;
    bool bDisablePercentageUpdate;
    bool bShowLANDborders;
    bool bFadeWhenLoading;
    bool bForceUpdateMultiBoundExterior;
    bool bCollisionBoxes;
    bool bRunningCellTests;
    bool bRunningCellTests2;
    bool bRunningGraphicsTests;
    bool bRunningCellListGraphicsTests;
    bool bRunningSubmergedObjectTest;
    bool bAllowUnusedPurge;
    float fCell_delta_x;
    float fCell_delta_y;
    TESWorldSpace* pWorldSpace;
};

// The TES singleton.
extern TES* tes_f;
// Width of one exterior cell in world units.
extern float CELL_WIDTH_FLOAT;

namespace {
class CollectReferences;
template <class T> class FilterReferencesOfAnyBaseObjectOfSet;
}

typedef TES::FilterRefsByRadius<FilterReferencesOfAnyBaseObjectOfSet<CollectReferences> > CollectByRadiusFilter;
typedef ForEachReferenceFunc<CollectByRadiusFilter> CollectByRadiusFunc;

// TESObjectCELL::ForEachReference<CollectByRadiusFilter> (its name has an anonymous-namespace type, so the
// symbol map cannot bind it; called by its address name).
BSContainer::ForEachResult TESObjectCELL_ForEachReference_2(TESObjectCELL* pCell, const CollectByRadiusFilter& arFunc);

template <>
inline BSContainer::ForEachResult CollectByRadiusFunc::operator()(TESObjectCELL* pCell) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (pCell)
        result = TESObjectCELL_ForEachReference_2(pCell, rFunc);
    return result;
}

// Calls the wrapped reference visitor for a cell whose square overlaps the bounds (name guessed).
template <class F> struct ForEachCellInBoundsFunctor
{
    const F& rFunc;
    float fMinX;
    float fMaxX;
    float fMinY;
    float fMaxY;

    ForEachCellInBoundsFunctor(const F& arFunc, float afMinX, float afMaxX, float afMinY, float afMaxY)
        : rFunc(arFunc), fMinX(afMinX), fMaxX(afMaxX), fMinY(afMinY), fMaxY(afMaxY)
    {
    }

    BSContainer::ForEachResult operator()(TESObjectCELL* pCell) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        float fCellX;
        float fCellY;
        pCell->GetWorldXandY(fCellX, fCellY);
        NiPoint2 kCellMin(fCellX, fCellY);
        NiPoint2 kCellMax = kCellMin + NiPoint2(CELL_WIDTH_FLOAT, CELL_WIDTH_FLOAT);
        if (kCellMin.x < fMaxX && kCellMax.x > fMinX && kCellMin.y < fMaxY && kCellMax.y > fMinY)
            result = rFunc(pCell);
        return result;
    }
};

// src: PC_PDB_2019 0x140103170
template <class F>
BSContainer::ForEachResult TES::ForEachLoadedCellOverlappingAABB(const F& arFunc, const NiPoint3& arAABBCenter,
                                                                 float afHalfWidth) const
{
    BSContainer::ForEachResult result;
    TESObjectCELL* pInterior = tes_f->pInteriorCell;
    if (pInterior) {
        result = arFunc(pInterior);
    } else {
        float fMinX = arAABBCenter.x - afHalfWidth;
        float fMaxX = arAABBCenter.x + afHalfWidth;
        float fMinY = arAABBCenter.y - afHalfWidth;
        float fMaxY = arAABBCenter.y + afHalfWidth;
        result = pGridCellA->ForEachAttachedCell(ForEachCellInBoundsFunctor<F>(arFunc, fMinX, fMaxX, fMinY, fMaxY), 0);
        if (result == BSContainer::kContinue)
            result = arFunc(GetSkyCell());
    }
    return result;
}


template BSContainer::ForEachResult TES::ForEachLoadedCellOverlappingAABB(const CollectByRadiusFunc&, const NiPoint3&,
                                                                          float) const;
}   // namespace f4m_140103170

// @f4 0x140103350
// TES::ForEachLoadedCellOverlappingAABB<ForEachReferenceFunc<TES::FilterRefsByRadius<`anonymous namespace'::FilterReferencesOfAnyBaseObjectOfSet<`anonymous namespace'::CollectReferences> > > >   tes.h:675
namespace f4m_140103360 {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class TESWorldSpace;
class GridDistantArray;
class NiNode;
class NiDirectionalLight;
class NiFogProperty;
class TESRegion;
class Sky;
class ImageSpaceModifierInstance;
template <class T> class NiPointer
{
public:
    T* m_pObject;
};
struct PositionPlayerEvent;
namespace BSResource { namespace Archive2 { struct StreamOpenedEvent; } }

class NiPoint2
{
public:
    float x;
    float y;

    NiPoint2(float fX, float fY) : x(fX), y(fY) {}
    NiPoint2 operator+(const NiPoint2& kPt) const { return NiPoint2(x + kPt.x, y + kPt.y); }
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    void* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESFullName : public BaseFormComponent
{
public:
    const char* pFullName;
};

class TESObjectCELL : public TESForm, public TESFullName
{
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;

    void GetWorldXandY(float& afX, float& afY) const;
};

struct GridCell
{
    TESObjectCELL* pCell;
};

class GridArray
{
public:
    virtual ~GridArray();

    int iUnknown08;               // meaning unknown
    int iUnknown0C;               // meaning unknown
    unsigned int uiDimension;     // name guessed: cells per side (set from uGridsToLoad)
};

class GridCellArray : public GridArray
{
public:
    GridCell* Get(unsigned int auiX, unsigned int auiY) const;

    template <class F>
    BSContainer::ForEachResult ForEachAttachedCell(const F& arFunc, TESObjectCELL* apStartCell)
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (unsigned int x = 0; x < uiDimension && result == BSContainer::kContinue; ++x) {
            for (unsigned int y = 0; y < uiDimension && result == BSContainer::kContinue; ++y) {
                TESObjectCELL* pCell = Get(x, y)->pCell;
                if (pCell && pCell->cCellState == 8) {
                    if (apStartCell) {
                        if (apStartCell != pCell)
                            continue;
                        apStartCell = 0;
                    }
                    result = arFunc(pCell);
                }
            }
        }
        return result;
    }
};

class TESWorldSpace
{
public:
    TESObjectCELL* GetSkyCell();
};

template <class F> struct ForEachReferenceFunc
{
    const F& rFunc;

    BSContainer::ForEachResult operator()(TESObjectCELL* pCell) const;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>,
            public BSTEventSink<PositionPlayerEvent>
{
public:
    template <class T> class FilterRefsByRadius;

    TESObjectCELL* GetSkyCell() const
    {
        return pWorldSpace ? pWorldSpace->GetSkyCell() : 0;
    }

    template <class F>
    BSContainer::ForEachResult ForEachLoadedCellOverlappingAABB(const F& arFunc, const NiPoint3& arAABBCenter,
                                                                float afHalfWidth) const;

    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
    TESObjectCELL** pInteriorBuffer;
    TESObjectCELL** pExteriorBuffer;
    unsigned int iTempInteriorBufferSize;
    unsigned int iTempExteriorBufferSize;
    int iSaveGridX;
    int iSaveGridY;
    void (*pfnTACCallbackFunc)();   // signature unknown
    void* pTACCallbackData;
    TESRegion* pTACRegionFilter;
    Sky* pSky;
    BSSimpleList<NiPointer<ImageSpaceModifierInstance> > listActiveImageSpaceModifiers;
    unsigned int iTotalToLoad;
    unsigned int iLoaded;
    unsigned __int64 CellCaptureStartTime;
    bool bDisablePercentageUpdate;
    bool bShowLANDborders;
    bool bFadeWhenLoading;
    bool bForceUpdateMultiBoundExterior;
    bool bCollisionBoxes;
    bool bRunningCellTests;
    bool bRunningCellTests2;
    bool bRunningGraphicsTests;
    bool bRunningCellListGraphicsTests;
    bool bRunningSubmergedObjectTest;
    bool bAllowUnusedPurge;
    float fCell_delta_x;
    float fCell_delta_y;
    TESWorldSpace* pWorldSpace;
};

// The TES singleton.
extern TES* tes_f;
// Width of one exterior cell in world units.
extern float CELL_WIDTH_FLOAT;

namespace {
class CollectReferences;
template <class T> class FilterReferencesOfAnyBaseObjectOfSet;
}

typedef TES::FilterRefsByRadius<FilterReferencesOfAnyBaseObjectOfSet<CollectReferences> > CollectByRadiusFilter;
typedef ForEachReferenceFunc<CollectByRadiusFilter> CollectByRadiusFunc;

// TESObjectCELL::ForEachReference<CollectByRadiusFilter> (its name has an anonymous-namespace type, so the
// symbol map cannot bind it; called by its address name).
BSContainer::ForEachResult TESObjectCELL_ForEachReference_3(TESObjectCELL* pCell, const CollectByRadiusFilter& arFunc);

template <>
inline BSContainer::ForEachResult CollectByRadiusFunc::operator()(TESObjectCELL* pCell) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (pCell)
        result = TESObjectCELL_ForEachReference_3(pCell, rFunc);
    return result;
}

// Calls the wrapped reference visitor for a cell whose square overlaps the bounds (name guessed).
template <class F> struct ForEachCellInBoundsFunctor
{
    const F& rFunc;
    float fMinX;
    float fMaxX;
    float fMinY;
    float fMaxY;

    ForEachCellInBoundsFunctor(const F& arFunc, float afMinX, float afMaxX, float afMinY, float afMaxY)
        : rFunc(arFunc), fMinX(afMinX), fMaxX(afMaxX), fMinY(afMinY), fMaxY(afMaxY)
    {
    }

    BSContainer::ForEachResult operator()(TESObjectCELL* pCell) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        float fCellX;
        float fCellY;
        pCell->GetWorldXandY(fCellX, fCellY);
        NiPoint2 kCellMin(fCellX, fCellY);
        NiPoint2 kCellMax = kCellMin + NiPoint2(CELL_WIDTH_FLOAT, CELL_WIDTH_FLOAT);
        if (kCellMin.x < fMaxX && kCellMax.x > fMinX && kCellMin.y < fMaxY && kCellMax.y > fMinY)
            result = rFunc(pCell);
        return result;
    }
};

// src: PC_PDB_2019 0x140103360
template <class F>
BSContainer::ForEachResult TES::ForEachLoadedCellOverlappingAABB(const F& arFunc, const NiPoint3& arAABBCenter,
                                                                 float afHalfWidth) const
{
    BSContainer::ForEachResult result;
    TESObjectCELL* pInterior = tes_f->pInteriorCell;
    if (pInterior) {
        result = arFunc(pInterior);
    } else {
        float fMinX = arAABBCenter.x - afHalfWidth;
        float fMaxX = arAABBCenter.x + afHalfWidth;
        float fMinY = arAABBCenter.y - afHalfWidth;
        float fMaxY = arAABBCenter.y + afHalfWidth;
        result = pGridCellA->ForEachAttachedCell(ForEachCellInBoundsFunctor<F>(arFunc, fMinX, fMaxX, fMinY, fMaxY), 0);
        if (result == BSContainer::kContinue)
            result = arFunc(GetSkyCell());
    }
    return result;
}


template BSContainer::ForEachResult TES::ForEachLoadedCellOverlappingAABB(const CollectByRadiusFunc&, const NiPoint3&,
                                                                          float) const;
}   // namespace f4m_140103360

// @f4 0x140103540
// TES::ForEachLoadedCellOverlappingAABB<ForEachReferenceFunc<TES::FilterRefsByRadius<`anonymous namespace'::FilterReferencesOfAnyBaseObjectOfSet<`anonymous namespace'::FindClosestReference> > > >   tes.h:675
namespace f4m_140103550 {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class TESWorldSpace;
class GridDistantArray;
class NiNode;
class NiDirectionalLight;
class NiFogProperty;
class TESRegion;
class Sky;
class ImageSpaceModifierInstance;
template <class T> class NiPointer
{
public:
    T* m_pObject;
};
struct PositionPlayerEvent;
namespace BSResource { namespace Archive2 { struct StreamOpenedEvent; } }

class NiPoint2
{
public:
    float x;
    float y;

    NiPoint2(float fX, float fY) : x(fX), y(fY) {}
    NiPoint2 operator+(const NiPoint2& kPt) const { return NiPoint2(x + kPt.x, y + kPt.y); }
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    void* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESFullName : public BaseFormComponent
{
public:
    const char* pFullName;
};

class TESObjectCELL : public TESForm, public TESFullName
{
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;

    void GetWorldXandY(float& afX, float& afY) const;
};

struct GridCell
{
    TESObjectCELL* pCell;
};

class GridArray
{
public:
    virtual ~GridArray();

    int iUnknown08;               // meaning unknown
    int iUnknown0C;               // meaning unknown
    unsigned int uiDimension;     // name guessed: cells per side (set from uGridsToLoad)
};

class GridCellArray : public GridArray
{
public:
    GridCell* Get(unsigned int auiX, unsigned int auiY) const;

    template <class F>
    BSContainer::ForEachResult ForEachAttachedCell(const F& arFunc, TESObjectCELL* apStartCell)
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (unsigned int x = 0; x < uiDimension && result == BSContainer::kContinue; ++x) {
            for (unsigned int y = 0; y < uiDimension && result == BSContainer::kContinue; ++y) {
                TESObjectCELL* pCell = Get(x, y)->pCell;
                if (pCell && pCell->cCellState == 8) {
                    if (apStartCell) {
                        if (apStartCell != pCell)
                            continue;
                        apStartCell = 0;
                    }
                    result = arFunc(pCell);
                }
            }
        }
        return result;
    }
};

class TESWorldSpace
{
public:
    TESObjectCELL* GetSkyCell();
};

template <class F> struct ForEachReferenceFunc
{
    const F& rFunc;

    BSContainer::ForEachResult operator()(TESObjectCELL* pCell) const;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>,
            public BSTEventSink<PositionPlayerEvent>
{
public:
    template <class T> class FilterRefsByRadius;

    TESObjectCELL* GetSkyCell() const
    {
        return pWorldSpace ? pWorldSpace->GetSkyCell() : 0;
    }

    template <class F>
    BSContainer::ForEachResult ForEachLoadedCellOverlappingAABB(const F& arFunc, const NiPoint3& arAABBCenter,
                                                                float afHalfWidth) const;

    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
    TESObjectCELL** pInteriorBuffer;
    TESObjectCELL** pExteriorBuffer;
    unsigned int iTempInteriorBufferSize;
    unsigned int iTempExteriorBufferSize;
    int iSaveGridX;
    int iSaveGridY;
    void (*pfnTACCallbackFunc)();   // signature unknown
    void* pTACCallbackData;
    TESRegion* pTACRegionFilter;
    Sky* pSky;
    BSSimpleList<NiPointer<ImageSpaceModifierInstance> > listActiveImageSpaceModifiers;
    unsigned int iTotalToLoad;
    unsigned int iLoaded;
    unsigned __int64 CellCaptureStartTime;
    bool bDisablePercentageUpdate;
    bool bShowLANDborders;
    bool bFadeWhenLoading;
    bool bForceUpdateMultiBoundExterior;
    bool bCollisionBoxes;
    bool bRunningCellTests;
    bool bRunningCellTests2;
    bool bRunningGraphicsTests;
    bool bRunningCellListGraphicsTests;
    bool bRunningSubmergedObjectTest;
    bool bAllowUnusedPurge;
    float fCell_delta_x;
    float fCell_delta_y;
    TESWorldSpace* pWorldSpace;
};

// The TES singleton.
extern TES* tes_f;
// Width of one exterior cell in world units.
extern float CELL_WIDTH_FLOAT;

namespace {
class FindClosestReference;
template <class T> class FilterReferencesOfAnyBaseObjectOfSet;
}

typedef TES::FilterRefsByRadius<FilterReferencesOfAnyBaseObjectOfSet<FindClosestReference> > ClosestByRadiusFilter;
typedef ForEachReferenceFunc<ClosestByRadiusFilter> ClosestByRadiusFunc;

// TESObjectCELL::ForEachReference<ClosestByRadiusFilter> (its name has an anonymous-namespace type, so the
// symbol map cannot bind it; called by its address name).
BSContainer::ForEachResult TESObjectCELL_ForEachReference_4(TESObjectCELL* pCell, const ClosestByRadiusFilter& arFunc);

template <>
inline BSContainer::ForEachResult ClosestByRadiusFunc::operator()(TESObjectCELL* pCell) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (pCell)
        result = TESObjectCELL_ForEachReference_4(pCell, rFunc);
    return result;
}

// Calls the wrapped reference visitor for a cell whose square overlaps the bounds (name guessed).
template <class F> struct ForEachCellInBoundsFunctor
{
    const F& rFunc;
    float fMinX;
    float fMaxX;
    float fMinY;
    float fMaxY;

    ForEachCellInBoundsFunctor(const F& arFunc, float afMinX, float afMaxX, float afMinY, float afMaxY)
        : rFunc(arFunc), fMinX(afMinX), fMaxX(afMaxX), fMinY(afMinY), fMaxY(afMaxY)
    {
    }

    BSContainer::ForEachResult operator()(TESObjectCELL* pCell) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        float fCellX;
        float fCellY;
        pCell->GetWorldXandY(fCellX, fCellY);
        NiPoint2 kCellMin(fCellX, fCellY);
        NiPoint2 kCellMax = kCellMin + NiPoint2(CELL_WIDTH_FLOAT, CELL_WIDTH_FLOAT);
        if (kCellMin.x < fMaxX && kCellMax.x > fMinX && kCellMin.y < fMaxY && kCellMax.y > fMinY)
            result = rFunc(pCell);
        return result;
    }
};

// src: PC_PDB_2019 0x140103550
template <class F>
BSContainer::ForEachResult TES::ForEachLoadedCellOverlappingAABB(const F& arFunc, const NiPoint3& arAABBCenter,
                                                                 float afHalfWidth) const
{
    BSContainer::ForEachResult result;
    TESObjectCELL* pInterior = tes_f->pInteriorCell;
    if (pInterior) {
        result = arFunc(pInterior);
    } else {
        float fMinX = arAABBCenter.x - afHalfWidth;
        float fMaxX = arAABBCenter.x + afHalfWidth;
        float fMinY = arAABBCenter.y - afHalfWidth;
        float fMaxY = arAABBCenter.y + afHalfWidth;
        result = pGridCellA->ForEachAttachedCell(ForEachCellInBoundsFunctor<F>(arFunc, fMinX, fMaxX, fMinY, fMaxY), 0);
        if (result == BSContainer::kContinue)
            result = arFunc(GetSkyCell());
    }
    return result;
}


template BSContainer::ForEachResult TES::ForEachLoadedCellOverlappingAABB(const ClosestByRadiusFunc&, const NiPoint3&,
                                                                          float) const;
}   // namespace f4m_140103550

// @f4 0x140103730
// TES::ForEachLoadedCellOverlappingAABB<ForEachReferenceFunc<TES::FilterRefsByRadius<`anonymous namespace'::FilterReferencesOfBaseObject<`anonymous namespace'::CollectReferences> > > >   tes.h:675
namespace f4m_140103740 {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class TESWorldSpace;
class GridDistantArray;
class NiNode;
class NiDirectionalLight;
class NiFogProperty;
class TESRegion;
class Sky;
class ImageSpaceModifierInstance;
template <class T> class NiPointer
{
public:
    T* m_pObject;
};
struct PositionPlayerEvent;
namespace BSResource { namespace Archive2 { struct StreamOpenedEvent; } }

class NiPoint2
{
public:
    float x;
    float y;

    NiPoint2(float fX, float fY) : x(fX), y(fY) {}
    NiPoint2 operator+(const NiPoint2& kPt) const { return NiPoint2(x + kPt.x, y + kPt.y); }
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    void* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESFullName : public BaseFormComponent
{
public:
    const char* pFullName;
};

class TESObjectCELL : public TESForm, public TESFullName
{
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;

    void GetWorldXandY(float& afX, float& afY) const;
};

struct GridCell
{
    TESObjectCELL* pCell;
};

class GridArray
{
public:
    virtual ~GridArray();

    int iUnknown08;               // meaning unknown
    int iUnknown0C;               // meaning unknown
    unsigned int uiDimension;     // name guessed: cells per side (set from uGridsToLoad)
};

class GridCellArray : public GridArray
{
public:
    GridCell* Get(unsigned int auiX, unsigned int auiY) const;

    template <class F>
    BSContainer::ForEachResult ForEachAttachedCell(const F& arFunc, TESObjectCELL* apStartCell)
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (unsigned int x = 0; x < uiDimension && result == BSContainer::kContinue; ++x) {
            for (unsigned int y = 0; y < uiDimension && result == BSContainer::kContinue; ++y) {
                TESObjectCELL* pCell = Get(x, y)->pCell;
                if (pCell && pCell->cCellState == 8) {
                    if (apStartCell) {
                        if (apStartCell != pCell)
                            continue;
                        apStartCell = 0;
                    }
                    result = arFunc(pCell);
                }
            }
        }
        return result;
    }
};

class TESWorldSpace
{
public:
    TESObjectCELL* GetSkyCell();
};

template <class F> struct ForEachReferenceFunc
{
    const F& rFunc;

    BSContainer::ForEachResult operator()(TESObjectCELL* pCell) const;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>,
            public BSTEventSink<PositionPlayerEvent>
{
public:
    template <class T> class FilterRefsByRadius;

    TESObjectCELL* GetSkyCell() const
    {
        return pWorldSpace ? pWorldSpace->GetSkyCell() : 0;
    }

    template <class F>
    BSContainer::ForEachResult ForEachLoadedCellOverlappingAABB(const F& arFunc, const NiPoint3& arAABBCenter,
                                                                float afHalfWidth) const;

    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
    TESObjectCELL** pInteriorBuffer;
    TESObjectCELL** pExteriorBuffer;
    unsigned int iTempInteriorBufferSize;
    unsigned int iTempExteriorBufferSize;
    int iSaveGridX;
    int iSaveGridY;
    void (*pfnTACCallbackFunc)();   // signature unknown
    void* pTACCallbackData;
    TESRegion* pTACRegionFilter;
    Sky* pSky;
    BSSimpleList<NiPointer<ImageSpaceModifierInstance> > listActiveImageSpaceModifiers;
    unsigned int iTotalToLoad;
    unsigned int iLoaded;
    unsigned __int64 CellCaptureStartTime;
    bool bDisablePercentageUpdate;
    bool bShowLANDborders;
    bool bFadeWhenLoading;
    bool bForceUpdateMultiBoundExterior;
    bool bCollisionBoxes;
    bool bRunningCellTests;
    bool bRunningCellTests2;
    bool bRunningGraphicsTests;
    bool bRunningCellListGraphicsTests;
    bool bRunningSubmergedObjectTest;
    bool bAllowUnusedPurge;
    float fCell_delta_x;
    float fCell_delta_y;
    TESWorldSpace* pWorldSpace;
};

// The TES singleton.
extern TES* tes_f;
// Width of one exterior cell in world units.
extern float CELL_WIDTH_FLOAT;

namespace {
class CollectReferences;
template <class T> class FilterReferencesOfAnyBaseObjectOfSet;
}

typedef TES::FilterRefsByRadius<FilterReferencesOfAnyBaseObjectOfSet<CollectReferences> > CollectByRadiusFilter;
typedef ForEachReferenceFunc<CollectByRadiusFilter> CollectByRadiusFunc;

// TESObjectCELL::ForEachReference<CollectByRadiusFilter> (its name has an anonymous-namespace type, so the
// symbol map cannot bind it; called by its address name).
BSContainer::ForEachResult TESObjectCELL_ForEachReference_5(TESObjectCELL* pCell, const CollectByRadiusFilter& arFunc);

template <>
inline BSContainer::ForEachResult CollectByRadiusFunc::operator()(TESObjectCELL* pCell) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (pCell)
        result = TESObjectCELL_ForEachReference_5(pCell, rFunc);
    return result;
}

// Calls the wrapped reference visitor for a cell whose square overlaps the bounds (name guessed).
template <class F> struct ForEachCellInBoundsFunctor
{
    const F& rFunc;
    float fMinX;
    float fMaxX;
    float fMinY;
    float fMaxY;

    ForEachCellInBoundsFunctor(const F& arFunc, float afMinX, float afMaxX, float afMinY, float afMaxY)
        : rFunc(arFunc), fMinX(afMinX), fMaxX(afMaxX), fMinY(afMinY), fMaxY(afMaxY)
    {
    }

    BSContainer::ForEachResult operator()(TESObjectCELL* pCell) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        float fCellX;
        float fCellY;
        pCell->GetWorldXandY(fCellX, fCellY);
        NiPoint2 kCellMin(fCellX, fCellY);
        NiPoint2 kCellMax = kCellMin + NiPoint2(CELL_WIDTH_FLOAT, CELL_WIDTH_FLOAT);
        if (kCellMin.x < fMaxX && kCellMax.x > fMinX && kCellMin.y < fMaxY && kCellMax.y > fMinY)
            result = rFunc(pCell);
        return result;
    }
};

// src: PC_PDB_2019 0x140103740
template <class F>
BSContainer::ForEachResult TES::ForEachLoadedCellOverlappingAABB(const F& arFunc, const NiPoint3& arAABBCenter,
                                                                 float afHalfWidth) const
{
    BSContainer::ForEachResult result;
    TESObjectCELL* pInterior = tes_f->pInteriorCell;
    if (pInterior) {
        result = arFunc(pInterior);
    } else {
        float fMinX = arAABBCenter.x - afHalfWidth;
        float fMaxX = arAABBCenter.x + afHalfWidth;
        float fMinY = arAABBCenter.y - afHalfWidth;
        float fMaxY = arAABBCenter.y + afHalfWidth;
        result = pGridCellA->ForEachAttachedCell(ForEachCellInBoundsFunctor<F>(arFunc, fMinX, fMaxX, fMinY, fMaxY), 0);
        if (result == BSContainer::kContinue)
            result = arFunc(GetSkyCell());
    }
    return result;
}


template BSContainer::ForEachResult TES::ForEachLoadedCellOverlappingAABB(const CollectByRadiusFunc&, const NiPoint3&,
                                                                          float) const;
}   // namespace f4m_140103740

// @f4 0x140103920
// TES::ForEachLoadedCellOverlappingAABB<ForEachReferenceFunc<TES::FilterRefsByRadius<`anonymous namespace'::FilterReferencesOfBaseObject<`anonymous namespace'::FindClosestReference> > > >   tes.h:675
namespace f4m_140103930 {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class TESWorldSpace;
class GridDistantArray;
class NiNode;
class NiDirectionalLight;
class NiFogProperty;
class TESRegion;
class Sky;
class ImageSpaceModifierInstance;
template <class T> class NiPointer
{
public:
    T* m_pObject;
};
struct PositionPlayerEvent;
namespace BSResource { namespace Archive2 { struct StreamOpenedEvent; } }

class NiPoint2
{
public:
    float x;
    float y;

    NiPoint2(float fX, float fY) : x(fX), y(fY) {}
    NiPoint2 operator+(const NiPoint2& kPt) const { return NiPoint2(x + kPt.x, y + kPt.y); }
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    void* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESFullName : public BaseFormComponent
{
public:
    const char* pFullName;
};

class TESObjectCELL : public TESForm, public TESFullName
{
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;

    void GetWorldXandY(float& afX, float& afY) const;
};

struct GridCell
{
    TESObjectCELL* pCell;
};

class GridArray
{
public:
    virtual ~GridArray();

    int iUnknown08;               // meaning unknown
    int iUnknown0C;               // meaning unknown
    unsigned int uiDimension;     // name guessed: cells per side (set from uGridsToLoad)
};

class GridCellArray : public GridArray
{
public:
    GridCell* Get(unsigned int auiX, unsigned int auiY) const;

    template <class F>
    BSContainer::ForEachResult ForEachAttachedCell(const F& arFunc, TESObjectCELL* apStartCell)
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (unsigned int x = 0; x < uiDimension && result == BSContainer::kContinue; ++x) {
            for (unsigned int y = 0; y < uiDimension && result == BSContainer::kContinue; ++y) {
                TESObjectCELL* pCell = Get(x, y)->pCell;
                if (pCell && pCell->cCellState == 8) {
                    if (apStartCell) {
                        if (apStartCell != pCell)
                            continue;
                        apStartCell = 0;
                    }
                    result = arFunc(pCell);
                }
            }
        }
        return result;
    }
};

class TESWorldSpace
{
public:
    TESObjectCELL* GetSkyCell();
};

template <class F> struct ForEachReferenceFunc
{
    const F& rFunc;

    BSContainer::ForEachResult operator()(TESObjectCELL* pCell) const;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>,
            public BSTEventSink<PositionPlayerEvent>
{
public:
    template <class T> class FilterRefsByRadius;

    TESObjectCELL* GetSkyCell() const
    {
        return pWorldSpace ? pWorldSpace->GetSkyCell() : 0;
    }

    template <class F>
    BSContainer::ForEachResult ForEachLoadedCellOverlappingAABB(const F& arFunc, const NiPoint3& arAABBCenter,
                                                                float afHalfWidth) const;

    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
    TESObjectCELL** pInteriorBuffer;
    TESObjectCELL** pExteriorBuffer;
    unsigned int iTempInteriorBufferSize;
    unsigned int iTempExteriorBufferSize;
    int iSaveGridX;
    int iSaveGridY;
    void (*pfnTACCallbackFunc)();   // signature unknown
    void* pTACCallbackData;
    TESRegion* pTACRegionFilter;
    Sky* pSky;
    BSSimpleList<NiPointer<ImageSpaceModifierInstance> > listActiveImageSpaceModifiers;
    unsigned int iTotalToLoad;
    unsigned int iLoaded;
    unsigned __int64 CellCaptureStartTime;
    bool bDisablePercentageUpdate;
    bool bShowLANDborders;
    bool bFadeWhenLoading;
    bool bForceUpdateMultiBoundExterior;
    bool bCollisionBoxes;
    bool bRunningCellTests;
    bool bRunningCellTests2;
    bool bRunningGraphicsTests;
    bool bRunningCellListGraphicsTests;
    bool bRunningSubmergedObjectTest;
    bool bAllowUnusedPurge;
    float fCell_delta_x;
    float fCell_delta_y;
    TESWorldSpace* pWorldSpace;
};

// The TES singleton.
extern TES* tes_f;
// Width of one exterior cell in world units.
extern float CELL_WIDTH_FLOAT;

namespace {
class CollectReferences;
template <class T> class FilterReferencesOfAnyBaseObjectOfSet;
}

typedef TES::FilterRefsByRadius<FilterReferencesOfAnyBaseObjectOfSet<CollectReferences> > CollectByRadiusFilter;
typedef ForEachReferenceFunc<CollectByRadiusFilter> CollectByRadiusFunc;

// TESObjectCELL::ForEachReference<CollectByRadiusFilter> (its name has an anonymous-namespace type, so the
// symbol map cannot bind it; called by its address name).
BSContainer::ForEachResult TESObjectCELL_ForEachReference_6(TESObjectCELL* pCell, const CollectByRadiusFilter& arFunc);

template <>
inline BSContainer::ForEachResult CollectByRadiusFunc::operator()(TESObjectCELL* pCell) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (pCell)
        result = TESObjectCELL_ForEachReference_6(pCell, rFunc);
    return result;
}

// Calls the wrapped reference visitor for a cell whose square overlaps the bounds (name guessed).
template <class F> struct ForEachCellInBoundsFunctor
{
    const F& rFunc;
    float fMinX;
    float fMaxX;
    float fMinY;
    float fMaxY;

    ForEachCellInBoundsFunctor(const F& arFunc, float afMinX, float afMaxX, float afMinY, float afMaxY)
        : rFunc(arFunc), fMinX(afMinX), fMaxX(afMaxX), fMinY(afMinY), fMaxY(afMaxY)
    {
    }

    BSContainer::ForEachResult operator()(TESObjectCELL* pCell) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        float fCellX;
        float fCellY;
        pCell->GetWorldXandY(fCellX, fCellY);
        NiPoint2 kCellMin(fCellX, fCellY);
        NiPoint2 kCellMax = kCellMin + NiPoint2(CELL_WIDTH_FLOAT, CELL_WIDTH_FLOAT);
        if (kCellMin.x < fMaxX && kCellMax.x > fMinX && kCellMin.y < fMaxY && kCellMax.y > fMinY)
            result = rFunc(pCell);
        return result;
    }
};

// src: PC_PDB_2019 0x140103930
template <class F>
BSContainer::ForEachResult TES::ForEachLoadedCellOverlappingAABB(const F& arFunc, const NiPoint3& arAABBCenter,
                                                                 float afHalfWidth) const
{
    BSContainer::ForEachResult result;
    TESObjectCELL* pInterior = tes_f->pInteriorCell;
    if (pInterior) {
        result = arFunc(pInterior);
    } else {
        float fMinX = arAABBCenter.x - afHalfWidth;
        float fMaxX = arAABBCenter.x + afHalfWidth;
        float fMinY = arAABBCenter.y - afHalfWidth;
        float fMaxY = arAABBCenter.y + afHalfWidth;
        result = pGridCellA->ForEachAttachedCell(ForEachCellInBoundsFunctor<F>(arFunc, fMinX, fMaxX, fMinY, fMaxY), 0);
        if (result == BSContainer::kContinue)
            result = arFunc(GetSkyCell());
    }
    return result;
}


template BSContainer::ForEachResult TES::ForEachLoadedCellOverlappingAABB(const CollectByRadiusFunc&, const NiPoint3&,
                                                                          float) const;
}   // namespace f4m_140103930

// @f4 0x140107440
// `anonymous namespace'::FilterReferencesForAllKeywordsOfSet<`anonymous namespace'::FindClosestReference>::operator()   tes.cpp:10659
namespace f4m_140107450 {
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A(const NiPoint3& point) { x = point.x; y = point.y; z = point.z; }
    NiPoint3A(__m128 value) { _mm_store_ps(&x, value); }
    operator __m128() const { return _mm_load_ps(&x); }
    NiPoint3A operator-(const NiPoint3A& other) const {
        return _mm_sub_ps(*this, other);
    }
    float SqrLength() const {
        __m128 sum = _mm_mul_ps(*this, *this);
        __m128 yz = _mm_shuffle_ps(sum, sum, _MM_SHUFFLE(2, 1, 2, 1));
        sum = _mm_add_ss(sum, yz);
        yz = _mm_shuffle_ps(yz, yz, _MM_SHUFFLE(1, 1, 1, 1));
        sum = _mm_add_ss(sum, yz);
        return _mm_cvtss_f32(_mm_shuffle_ps(sum, sum, 0));
    }
};
static inline float SqrXYLength(const NiPoint3& point) {
    return point.x * point.x + point.y * point.y;
}
class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};
template<class T> class BSTEventSink { public: virtual ~BSTEventSink(); };
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
class IAnimationGraphManagerHolder { public: virtual ~IAnimationGraphManagerHolder(); };
class BGSKeyword;
class TBO_InstanceData;
class IKeywordFormBase { public: virtual ~IKeywordFormBase(); virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const; };
class ActorValueOwner { public: virtual ~ActorValueOwner(); };
// The engine array: the count lives in the base, the elements are read through the allocator buffer.
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int QSize() const { return size; }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
};
template<class Event> class BSTEventSource {
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> pSinksA, pPendingRegistersA, pPendingUnregistersA;
    unsigned char cNotifying;
};
struct OBJ_REFR {
    NiPoint3A Angle, Location;
    TESBoundObject* pObjectReference;
};
class TESObjectCELL;
class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public IKeywordFormBase, public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};
template<class T> class NiPointer {
public:
    T* operator->() const { return m_pObject; }
    T* m_pObject;
    NiPointer& operator=(const NiPointer& rhs) {
        T* old = m_pObject;
        T* p = rhs.m_pObject;
        if (old != p) {
            if (p) p->IncRefCount();
            m_pObject = p;
            if (old) old->DecRefCount();
        }
        return *this;
    }
};
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
namespace {
struct FindClosestReference {
    NiPoint3 Center;
    float fClosestDistSqr;
    NiPointer<TESObjectREFR>* pClosest;
    BSContainer::ForEachResult operator()(const NiPointer<TESObjectREFR>& aspRef) const {
        float distance = (aspRef.m_pObject->data.Location - Center).SqrLength();
        if (distance < fClosestDistSqr) {
            const_cast<FindClosestReference*>(this)->fClosestDistSqr = distance;
            *pClosest = aspRef;
        }
        return BSContainer::kContinue;
    }
};
template<class T> struct FilterReferencesForAllKeywordsOfSet {
    // every keyword of this set must be on a reference before the wrapped functor sees it
    BSTArray<BGSKeyword*, BSScrapArrayAllocator>& rKeywords;
    T& rFunc;
    BSContainer::ForEachResult operator()(NiPointer<TESObjectREFR>& aspRef) const;
};
}
// src: PC_PDB_2019 0x140107450
template<> BSContainer::ForEachResult FilterReferencesForAllKeywordsOfSet<FindClosestReference>::operator()(NiPointer<TESObjectREFR>& aspRef) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    if (aspRef.m_pObject)
    {
        bool hasAll = true;
        for (unsigned int i = 0; i < rKeywords.QSize() && hasAll; ++i)
            hasAll = aspRef->HasKeyword(rKeywords[i], 0);
        if (hasAll)
            eResult = rFunc(aspRef);
    }
    return eResult;
}
}   // namespace f4m_140107450

// @f4 0x1401077b0
// TES::FilterRefsByRadius<`anonymous namespace'::FilterReferencesForAllKeywordsOfSet<`anonymous namespace'::CollectReferences> >::operator()   tes.h:779
namespace f4m_1401077c0 {
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A(const NiPoint3& point) { x = point.x; y = point.y; z = point.z; }
    NiPoint3A(__m128 value) { _mm_store_ps(&x, value); }
    operator __m128() const { return _mm_load_ps(&x); }
    NiPoint3A operator-(const NiPoint3A& other) const {
        return _mm_sub_ps(*this, other);
    }
    float SqrLength() const {
        __m128 sum = _mm_mul_ps(*this, *this);
        __m128 yz = _mm_shuffle_ps(sum, sum, _MM_SHUFFLE(2, 1, 2, 1));
        sum = _mm_add_ss(sum, yz);
        yz = _mm_shuffle_ps(yz, yz, _MM_SHUFFLE(1, 1, 1, 1));
        sum = _mm_add_ss(sum, yz);
        return _mm_cvtss_f32(_mm_shuffle_ps(sum, sum, 0));
    }
};

static inline float SqrXYLength(const NiPoint3& point) {
    return point.x * point.x + point.y * point.y;
}

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};
template<class T> class BSTEventSink { public: virtual ~BSTEventSink(); };
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
class IAnimationGraphManagerHolder { public: virtual ~IAnimationGraphManagerHolder(); };
class IKeywordFormBase { public: virtual ~IKeywordFormBase(); };
class ActorValueOwner { public: virtual ~ActorValueOwner(); };
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {};
template<class Event> class BSTEventSource {
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> pSinksA, pPendingRegistersA, pPendingUnregistersA;
    unsigned char cNotifying;
};
struct OBJ_REFR {
    NiPoint3A Angle, Location;
    TESBoundObject* pObjectReference;
};
class TESObjectCELL;
class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public IKeywordFormBase, public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

template<class T> class NiPointer { public: T* m_pObject; };

namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
namespace {
struct CollectReferences;
template<class T> struct FilterReferencesForAllKeywordsOfSet;
typedef FilterReferencesForAllKeywordsOfSet<CollectReferences> KeywordFilter;
}
class TES {
public:
    template<class T> struct FilterRefsByRadius {
        const T& rFunc;
        const NiPoint3& rCenter;
        float fRadius, fRadiusSqr;
        bool bOriginOnly, bXYOnly;
        BSContainer::ForEachResult operator()(TESObjectREFR* apRef) const;
    };
};

extern float TESObjectREFR_GetModelBoundSize(TESObjectREFR*);
extern BSContainer::ForEachResult FilterReferencesForAllKeywordsOfSet_op_call(const KeywordFilter*, NiPointer<TESObjectREFR>&);

// src: PC_PDB_2019 0x1401077c0
template<> BSContainer::ForEachResult TES::FilterRefsByRadius<KeywordFilter>::operator()(TESObjectREFR* apRef) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    float distance = FLT_MAX;
    if (apRef)
        distance = bXYOnly ? SqrXYLength(apRef->data.Location - rCenter)
                           : (apRef->data.Location - rCenter).SqrLength();

    if (bOriginOnly) {
        if (distance <= fRadiusSqr) {
            NiPointer<TESObjectREFR> spref = { apRef };
            if (apRef) apRef->IncRefCount();
            result = FilterReferencesForAllKeywordsOfSet_op_call(&rFunc, spref);
            if (apRef) apRef->DecRefCount();
        }
    } else if (apRef) {
        float radius = fRadius + TESObjectREFR_GetModelBoundSize(apRef);
        radius *= radius;
        if (distance <= radius) {
            NiPointer<TESObjectREFR> spref = { apRef };
            if (apRef) apRef->IncRefCount();
            result = FilterReferencesForAllKeywordsOfSet_op_call(&rFunc, spref);
            if (apRef) apRef->DecRefCount();
        }
    }
    return result;
}
}   // namespace f4m_1401077c0

// @f4 0x140107960
// TES::FilterRefsByRadius<`anonymous namespace'::FilterReferencesForAllKeywordsOfSet<`anonymous namespace'::FindClosestReference> >::operator()   tes.h:779
namespace f4m_140107970 {
class __declspec(align(16)) NiPoint3A : public NiPoint3 {

public:

    NiPoint3A(const NiPoint3& point) { x = point.x; y = point.y; z = point.z; }

    NiPoint3A(__m128 value) { _mm_store_ps(&x, value); }

    operator __m128() const { return _mm_load_ps(&x); }

    NiPoint3A operator-(const NiPoint3A& other) const {

        return _mm_sub_ps(*this, other);

    }

    float SqrLength() const {

        __m128 sum = _mm_mul_ps(*this, *this);

        __m128 yz = _mm_shuffle_ps(sum, sum, _MM_SHUFFLE(2, 1, 2, 1));

        sum = _mm_add_ss(sum, yz);

        yz = _mm_shuffle_ps(yz, yz, _MM_SHUFFLE(1, 1, 1, 1));

        sum = _mm_add_ss(sum, yz);

        return _mm_cvtss_f32(_mm_shuffle_ps(sum, sum, 0));

    }

};

static inline float SqrXYLength(const NiPoint3& point) {

    return point.x * point.x + point.y * point.y;

}

class BSHandleRefObject : public NiRefObject {

public:

    void DecRefCount() {

        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)

            DeleteThis();

    }

};

template<class T> class BSTEventSink { public: virtual ~BSTEventSink(); };

struct BSActiveGraphIfInactiveEvent;

struct BSAnimationGraphEvent;

namespace BGSInventoryListEvent { struct Event; }

namespace ActorValueEvents { struct ActorValueChangedEvent; }

class IAnimationGraphManagerHolder { public: virtual ~IAnimationGraphManagerHolder(); };

class IKeywordFormBase { public: virtual ~IKeywordFormBase(); };

class ActorValueOwner { public: virtual ~ActorValueOwner(); };

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {};

template<class Event> class BSTEventSource {

    BSSpinLock mLock;

    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> pSinksA, pPendingRegistersA, pPendingUnregistersA;

    unsigned char cNotifying;

};

struct OBJ_REFR {

    NiPoint3A Angle, Location;

    TESBoundObject* pObjectReference;

};

class TESObjectCELL;

class TESObjectREFR : public TESForm, public BSHandleRefObject,

    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,

    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,

    public IKeywordFormBase, public ActorValueOwner,

    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {

public:

    TESObjectCELL* pParentCell;

    OBJ_REFR data;

};

template<class T> class NiPointer { public: T* m_pObject; };

namespace BSContainer { enum ForEachResult { kStop, kContinue }; }

namespace {

struct FindClosestReference;

template<class T> struct FilterReferencesForAllKeywordsOfSet;

typedef FilterReferencesForAllKeywordsOfSet<FindClosestReference> KeywordFilter;

}

class TES {

public:

    template<class T> struct FilterRefsByRadius {

        const T& rFunc;

        const NiPoint3& rCenter;

        float fRadius, fRadiusSqr;

        bool bOriginOnly, bXYOnly;

        BSContainer::ForEachResult operator()(TESObjectREFR* apRef) const;

    };

};

extern float TESObjectREFR_GetModelBoundSize(TESObjectREFR*);

extern BSContainer::ForEachResult FilterReferencesForAllKeywordsOfSet_op_call_2(const KeywordFilter*, NiPointer<TESObjectREFR>&);

// src: PC_PDB_2019 0x140107970

template<> BSContainer::ForEachResult TES::FilterRefsByRadius<KeywordFilter>::operator()(TESObjectREFR* apRef) const

{

    BSContainer::ForEachResult result = BSContainer::kContinue;

    float distance = FLT_MAX;

    if (apRef)

        distance = bXYOnly ? SqrXYLength(apRef->data.Location - rCenter)

                           : (apRef->data.Location - rCenter).SqrLength();

    if (bOriginOnly) {

        if (distance <= fRadiusSqr) {

            NiPointer<TESObjectREFR> spref = { apRef };

            if (apRef) apRef->IncRefCount();

            result = FilterReferencesForAllKeywordsOfSet_op_call_2(&rFunc, spref);

            if (apRef) apRef->DecRefCount();

        }

    } else if (apRef) {

        float radius = fRadius + TESObjectREFR_GetModelBoundSize(apRef);

        radius *= radius;

        if (distance <= radius) {

            NiPointer<TESObjectREFR> spref = { apRef };

            if (apRef) apRef->IncRefCount();

            result = FilterReferencesForAllKeywordsOfSet_op_call_2(&rFunc, spref);

            if (apRef) apRef->DecRefCount();

        }

    }

    return result;

}
}   // namespace f4m_140107970

// @f4 0x140107d90
// TES::FilterRefsByRadius<`anonymous namespace'::FilterReferencesOfAnyBaseObjectOfSet<`anonymous namespace'::FindClosestReference> >::operator()   tes.h:779
namespace f4m_140107da0 {
class __declspec(align(16)) NiPoint3A : public NiPoint3 {

public:

    NiPoint3A(const NiPoint3& point) { x = point.x; y = point.y; z = point.z; }

    NiPoint3A(__m128 value) { _mm_store_ps(&x, value); }

    operator __m128() const { return _mm_load_ps(&x); }

    NiPoint3A operator-(const NiPoint3A& other) const {

        return _mm_sub_ps(*this, other);

    }

    float SqrLength() const {

        __m128 sum = _mm_mul_ps(*this, *this);

        __m128 yz = _mm_shuffle_ps(sum, sum, _MM_SHUFFLE(2, 1, 2, 1));

        sum = _mm_add_ss(sum, yz);

        yz = _mm_shuffle_ps(yz, yz, _MM_SHUFFLE(1, 1, 1, 1));

        sum = _mm_add_ss(sum, yz);

        return _mm_cvtss_f32(_mm_shuffle_ps(sum, sum, 0));

    }

};

static inline float SqrXYLength(const NiPoint3& point) {

    return point.x * point.x + point.y * point.y;

}

class BSHandleRefObject : public NiRefObject {

public:

    void DecRefCount() {

        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)

            DeleteThis();

    }

};

template<class T> class BSTEventSink { public: virtual ~BSTEventSink(); };

struct BSActiveGraphIfInactiveEvent;

struct BSAnimationGraphEvent;

namespace BGSInventoryListEvent { struct Event; }

namespace ActorValueEvents { struct ActorValueChangedEvent; }

class IAnimationGraphManagerHolder { public: virtual ~IAnimationGraphManagerHolder(); };

class IKeywordFormBase { public: virtual ~IKeywordFormBase(); };

class ActorValueOwner { public: virtual ~ActorValueOwner(); };

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {};

template<class Event> class BSTEventSource {

    BSSpinLock mLock;

    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> pSinksA, pPendingRegistersA, pPendingUnregistersA;

    unsigned char cNotifying;

};

struct OBJ_REFR {

    NiPoint3A Angle, Location;

    TESBoundObject* pObjectReference;

};

class TESObjectCELL;

class TESObjectREFR : public TESForm, public BSHandleRefObject,

    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,

    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,

    public IKeywordFormBase, public ActorValueOwner,

    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {

public:

    TESObjectCELL* pParentCell;

    OBJ_REFR data;

};

template<class T> class NiPointer { public: T* m_pObject; };

namespace BSContainer { enum ForEachResult { kStop, kContinue }; }

namespace {

struct FindClosestReference;

template<class T> struct FilterReferencesOfAnyBaseObjectOfSet;

typedef FilterReferencesOfAnyBaseObjectOfSet<FindClosestReference> KeywordFilter;

}

class TES {

public:

    template<class T> struct FilterRefsByRadius {

        const T& rFunc;

        const NiPoint3& rCenter;

        float fRadius, fRadiusSqr;

        bool bOriginOnly, bXYOnly;

        BSContainer::ForEachResult operator()(TESObjectREFR* apRef) const;

    };

};

extern float TESObjectREFR_GetModelBoundSize(TESObjectREFR*);

extern BSContainer::ForEachResult FilterReferencesOfAnyBaseObjectOfSet_op_call(const KeywordFilter*, NiPointer<TESObjectREFR>&);

// src: PC_PDB_2019 0x140107da0

template<> BSContainer::ForEachResult TES::FilterRefsByRadius<KeywordFilter>::operator()(TESObjectREFR* apRef) const

{

    BSContainer::ForEachResult result = BSContainer::kContinue;

    float distance = FLT_MAX;

    if (apRef)

        distance = bXYOnly ? SqrXYLength(apRef->data.Location - rCenter)

                           : (apRef->data.Location - rCenter).SqrLength();

    if (bOriginOnly) {

        if (distance <= fRadiusSqr) {

            NiPointer<TESObjectREFR> spref = { apRef };

            if (apRef) apRef->IncRefCount();

            result = FilterReferencesOfAnyBaseObjectOfSet_op_call(&rFunc, spref);

            if (apRef) apRef->DecRefCount();

        }

    } else if (apRef) {

        float radius = fRadius + TESObjectREFR_GetModelBoundSize(apRef);

        radius *= radius;

        if (distance <= radius) {

            NiPointer<TESObjectREFR> spref = { apRef };

            if (apRef) apRef->IncRefCount();

            result = FilterReferencesOfAnyBaseObjectOfSet_op_call(&rFunc, spref);

            if (apRef) apRef->DecRefCount();

        }

    }

    return result;

}
}   // namespace f4m_140107da0

// @f4 0x140107f40
// TES::FilterRefsByRadius<`anonymous namespace'::FilterReferencesOfBaseObject<`anonymous namespace'::CollectReferences> >::operator()   tes.h:779
namespace f4m_140107f50 {
class __declspec(align(16)) NiPoint3A : public NiPoint3 {

public:

    NiPoint3A(const NiPoint3& point) { x = point.x; y = point.y; z = point.z; }

    NiPoint3A(__m128 value) { _mm_store_ps(&x, value); }

    operator __m128() const { return _mm_load_ps(&x); }

    NiPoint3A operator-(const NiPoint3A& other) const {

        return _mm_sub_ps(*this, other);

    }

    float SqrLength() const {

        __m128 sum = _mm_mul_ps(*this, *this);

        __m128 yz = _mm_shuffle_ps(sum, sum, _MM_SHUFFLE(2, 1, 2, 1));

        sum = _mm_add_ss(sum, yz);

        yz = _mm_shuffle_ps(yz, yz, _MM_SHUFFLE(1, 1, 1, 1));

        sum = _mm_add_ss(sum, yz);

        return _mm_cvtss_f32(_mm_shuffle_ps(sum, sum, 0));

    }

};

static inline float SqrXYLength(const NiPoint3& point) {

    return point.x * point.x + point.y * point.y;

}

class BSHandleRefObject : public NiRefObject {

public:

    void DecRefCount() {

        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)

            DeleteThis();

    }

};

template<class T> class BSTEventSink { public: virtual ~BSTEventSink(); };

struct BSActiveGraphIfInactiveEvent;

struct BSAnimationGraphEvent;

namespace BGSInventoryListEvent { struct Event; }

namespace ActorValueEvents { struct ActorValueChangedEvent; }

class IAnimationGraphManagerHolder { public: virtual ~IAnimationGraphManagerHolder(); };

class IKeywordFormBase { public: virtual ~IKeywordFormBase(); };

class ActorValueOwner { public: virtual ~ActorValueOwner(); };

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {};

template<class Event> class BSTEventSource {

    BSSpinLock mLock;

    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> pSinksA, pPendingRegistersA, pPendingUnregistersA;

    unsigned char cNotifying;

};

struct OBJ_REFR {

    NiPoint3A Angle, Location;

    TESBoundObject* pObjectReference;

};

class TESObjectCELL;

class TESObjectREFR : public TESForm, public BSHandleRefObject,

    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,

    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,

    public IKeywordFormBase, public ActorValueOwner,

    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {

public:

    TESObjectCELL* pParentCell;

    OBJ_REFR data;

};

template<class T> class NiPointer { public: T* m_pObject; };

namespace BSContainer { enum ForEachResult { kStop, kContinue }; }

namespace {

struct CollectReferences;

template<class T> struct FilterReferencesOfBaseObject;

typedef FilterReferencesOfBaseObject<CollectReferences> KeywordFilter;

}

class TES {

public:

    template<class T> struct FilterRefsByRadius {

        const T& rFunc;

        const NiPoint3& rCenter;

        float fRadius, fRadiusSqr;

        bool bOriginOnly, bXYOnly;

        BSContainer::ForEachResult operator()(TESObjectREFR* apRef) const;

    };

};

extern float TESObjectREFR_GetModelBoundSize(TESObjectREFR*);

extern BSContainer::ForEachResult FilterReferencesOfBaseObject_op_call(const KeywordFilter*, NiPointer<TESObjectREFR>);

// src: PC_PDB_2019 0x140107f50

template<> BSContainer::ForEachResult TES::FilterRefsByRadius<KeywordFilter>::operator()(TESObjectREFR* apRef) const

{

    BSContainer::ForEachResult result = BSContainer::kContinue;

    float distance = FLT_MAX;

    if (apRef)

        distance = bXYOnly ? SqrXYLength(apRef->data.Location - rCenter)

                           : (apRef->data.Location - rCenter).SqrLength();

    if (bOriginOnly) {

        if (distance <= fRadiusSqr) {

            NiPointer<TESObjectREFR> spref = { apRef };

            if (apRef) apRef->IncRefCount();

            result = FilterReferencesOfBaseObject_op_call(&rFunc, spref);

            if (apRef) apRef->DecRefCount();

        }

    } else if (apRef) {

        float radius = fRadius + TESObjectREFR_GetModelBoundSize(apRef);

        radius *= radius;

        if (distance <= radius) {

            NiPointer<TESObjectREFR> spref = { apRef };

            if (apRef) apRef->IncRefCount();

            result = FilterReferencesOfBaseObject_op_call(&rFunc, spref);

            if (apRef) apRef->DecRefCount();

        }

    }

    return result;

}
}   // namespace f4m_140107f50

// @f4 0x1401080d0
// TES::FilterRefsByRadius<`anonymous namespace'::FilterReferencesOfBaseObject<`anonymous namespace'::FindClosestReference> >::operator()   tes.h:779
namespace f4m_1401080e0 {
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A(const NiPoint3& point) { x = point.x; y = point.y; z = point.z; }
    NiPoint3A(__m128 value) { _mm_store_ps(&x, value); }
    operator __m128() const { return _mm_load_ps(&x); }
    NiPoint3A operator-(const NiPoint3A& other) const {
        return _mm_sub_ps(*this, other);
    }
    float SqrLength() const {
        __m128 sum = _mm_mul_ps(*this, *this);
        __m128 yz = _mm_shuffle_ps(sum, sum, _MM_SHUFFLE(2, 1, 2, 1));
        sum = _mm_add_ss(sum, yz);
        yz = _mm_shuffle_ps(yz, yz, _MM_SHUFFLE(1, 1, 1, 1));
        sum = _mm_add_ss(sum, yz);
        return _mm_cvtss_f32(_mm_shuffle_ps(sum, sum, 0));
    }
};
static inline float SqrXYLength(const NiPoint3& point) {
    return point.x * point.x + point.y * point.y;
}
class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};
template<class T> class BSTEventSink { public: virtual ~BSTEventSink(); };
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
class IAnimationGraphManagerHolder { public: virtual ~IAnimationGraphManagerHolder(); };
class IKeywordFormBase { public: virtual ~IKeywordFormBase(); };
class ActorValueOwner { public: virtual ~ActorValueOwner(); };
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {};
template<class Event> class BSTEventSource {
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> pSinksA, pPendingRegistersA, pPendingUnregistersA;
    unsigned char cNotifying;
};
struct OBJ_REFR {
    NiPoint3A Angle, Location;
    TESBoundObject* pObjectReference;
};
class TESObjectCELL;
class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public IKeywordFormBase, public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};
template<class T> class NiPointer { public: T* m_pObject; };
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
namespace {
struct FindClosestReference;
template<class T> struct FilterReferencesOfBaseObject {
    const TESBoundObject* pBase;
    T& rFunc;
    BSContainer::ForEachResult operator()(NiPointer<TESObjectREFR> spref) const;
};
typedef FilterReferencesOfBaseObject<FindClosestReference> KeywordFilter;
}
class TES {
public:
    template<class T> struct FilterRefsByRadius {
        const T& rFunc;
        const NiPoint3& rCenter;
        float fRadius, fRadiusSqr;
        bool bOriginOnly, bXYOnly;
        BSContainer::ForEachResult operator()(TESObjectREFR* apRef) const;
    };
};
extern float TESObjectREFR_GetModelBoundSize(TESObjectREFR*);
extern BSContainer::ForEachResult FindClosestReference_op_call(const FindClosestReference*, NiPointer<TESObjectREFR>&);
template<> __forceinline BSContainer::ForEachResult KeywordFilter::operator()(NiPointer<TESObjectREFR> spref) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    TESObjectREFR* ref = spref.m_pObject;
    NiPointer<TESObjectREFR> copy = { ref };
    if (ref) ref->IncRefCount();
    if (ref && ref->data.pObjectReference == pBase)
        result = FindClosestReference_op_call(&rFunc, copy);
    if (ref) ref->DecRefCount();
    return result;
}
// src: PC_PDB_2019 0x1401080e0
template<> BSContainer::ForEachResult TES::FilterRefsByRadius<KeywordFilter>::operator()(TESObjectREFR* apRef) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    float distance = FLT_MAX;
    if (apRef)
        distance = bXYOnly ? SqrXYLength(apRef->data.Location - rCenter)
                           : (apRef->data.Location - rCenter).SqrLength();
    if (bOriginOnly) {
        if (distance <= fRadiusSqr) {
            NiPointer<TESObjectREFR> spref = { apRef };
            if (apRef) apRef->IncRefCount();
            result = rFunc(spref);
            if (apRef) apRef->DecRefCount();
        }
    } else if (apRef) {
        float radius = fRadius + TESObjectREFR_GetModelBoundSize(apRef);
        radius *= radius;
        if (distance <= radius) {
            NiPointer<TESObjectREFR> spref = { apRef };
            if (apRef) apRef->IncRefCount();
            result = rFunc(spref);
            if (apRef) apRef->DecRefCount();
        }
    }
    return result;
}
}   // namespace f4m_1401080e0

// @f4 0x14010d950
// NiPoint3::UnitizeGetLength   nipoint3.h:534
namespace f4m_14010d960 {
extern const float DAT_142c4b190;
extern const float DAT_142c48d60;

class NiPoint3
{
public:
    float x;
    float y;
    float z;

    float UnitizeGetLength();
};

// src: PC_PDB_2019 0x14010d960
float NiPoint3::UnitizeGetLength()
{
    float length = sqrtf(x * x + y * y + z * z);
    if (length > DAT_142c4b190)
    {
        float scale = DAT_142c48d60 / length;
        x *= scale;
        y *= scale;
        z *= scale;
        return length;
    }
    x = 0.0f;
    y = 0.0f;
    z = 0.0f;
    return 0.0f;
}
}   // namespace f4m_14010d960

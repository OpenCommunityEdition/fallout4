#pragma once
#include "bscore/bstarray.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bssystem/bsfixedstring.h"
#include "game/debug/overlay/basicoverlay.h"
#include "game/debug/overlay/xdpagesetting.h"
#include "gamebryo/gamebryoenums.h"
#include "havok/physics/physics/dynamics/body/hknpbodyid.h"
#include "shared/tesforms/world/tesobjectrefr.h"

class BSGeometry;
class IBSTextWidget;
class ListBox;

namespace {

struct RenderTriGeomCountVistor {
    RenderTriGeomCountVistor();
    BSVisit::BSVisitControl operator()(BSGeometry *apGeom);
    unsigned int uiTriCount;
};

struct EntityMeshData {
    EntityMeshData();
    hknpBodyId id;
    BSPointerHandle<TESObjectREFR> hRefr;
    unsigned int uiNumTris;
    float fTriPerCubicMeter;
    float fColRenderTriRatio;
};

struct FindMeshEntFunctor {
    bool operator()(const EntityMeshData &, hknpBodyId) const;
};

struct TriCountCmp {
    TriCountCmp(bool abFlip);
    int operator()(const EntityMeshData &arMeshDataA, const EntityMeshData &arMeshDataB) const;
    int iFlip;
};

struct RefrCmp {
    RefrCmp(bool abFlip);
    int operator()(const EntityMeshData &, const EntityMeshData &) const;
    int iFlip;
};

struct ColRenderRatioCmp {
    ColRenderRatioCmp(bool abFlip);
    int operator()(const EntityMeshData &arMeshDataA, const EntityMeshData &arMeshDataB) const;
    int iFlip;
};

struct TriPerVolCmp {
    TriPerVolCmp(bool abFlip);
    int operator()(const EntityMeshData &arMeshDataA, const EntityMeshData &arMeshDataB) const;
    int iFlip;
};

enum COLMESH_COL {
    CM_REFR,
    CM_TRICOUNT,
    CM_COL_RENDER_TRI_RATIO,
    CM_TRI_PERVOLUME,
    CM_COUNT,
};

}  // namespace

class CollisionMeshOverlay : public BasicOverlay {
public:
    CollisionMeshOverlay();
    virtual ~CollisionMeshOverlay();
    static CollisionMeshOverlay *QInstance();
    static const BSFixedString NameS;
    static SettingT<DPageSettingCollection> iStartPosX;
    static SettingT<DPageSettingCollection> iStartPosY;
    static SettingT<DPageSettingCollection> bMinimizedINI;
    static SettingT<INISettingCollection> uiTriCountYellowThreshold;
    static SettingT<INISettingCollection> uiTriCountRedThreshold;
    virtual void SetColor(unsigned int auiTriCount);
    virtual void Update();
    void FlipSort();
    COLMESH_COL QSort() const;
    void SetSort(COLMESH_COL aeSort);
    void NextDisplayPage();
    void PrevDisplayPage();
    void ResetDisplayPage();
protected:
    static BasicOverlay::CInfo CreateInfo;
    static const unsigned int uiREGWIDTH;
    static const unsigned int uiREGHEIGHT;
    static const unsigned int uiLEFTX;
    virtual void ShowHide();
    virtual void DoSetPosition();
    virtual void ProcessInput(const BSFixedString &arEvent);
    static void SortButtonCallback(const IBSButtonBar::PressResult &arResult);
    static void PrevButtonCallback(const IBSButtonBar::PressResult &);
    static void NextButtonCallback(const IBSButtonBar::PressResult &);
    static CollisionMeshOverlay *pInstance;
    BSTArray<EntityMeshData> MeshDataA;
    ListBox *pMeshList;
    IBSTextWidget *pTriText;
    COLMESH_COL eSort;
    IBSButtonBar *pPrevButton;
    IBSButtonBar *pNextButton;
    unsigned int uiDisplayPage;
    bool bSortDir;
    bool bUpdateSort;
};

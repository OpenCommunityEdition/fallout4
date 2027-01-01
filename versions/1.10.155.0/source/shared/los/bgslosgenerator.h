#pragma once
#include "bscore/bstsingleton.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/los/bgslosgengridconstructor.h"
#include "shared/los/bgslosgenhavok.h"
#include "shared/los/bgslosgenlosarray.h"
#include "shared/los/bgslosgenocclusionarray.h"
#include "shared/los/bgslosgenparalleltaskmanager.h"
#include "shared/los/bgslosgenquadgrid.h"

class BGSLOSGenQuad;
class TESObjectCELL;
#endif

class BGSLOSGenerator;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

#ifdef BETAVERSION
class BGSLOSGenerator : public BSTSingletonSDM<BGSLOSGenerator, BSTSingletonSDMOpStaticBuffer> {
public:
    enum STAGE {
        STAGE_NONE,
        STAGE_FIND_QUADS,
        STAGE_FIND_OCCLUSION_DATA,
        STAGE_FIND_LOS,
        STAGE_CONSTRUCT_LOS_GRID,
        STAGE_COUNT,
    };
    enum LOS_GEN_SYSTEMS {
        LOS_GEN_QUADS,
        LOS_GEN_HAVOK,
        LOS_GEN_OCCLUSION,
        LOS_GEN_LOS,
        LOS_GEN_GRID,
        LOS_GEN_SYSTEM_COUNT,
    };
    BGSLOSGenerator();
    ~BGSLOSGenerator();
    void Clear();
protected:
    void Generate(STAGE apInput);
public:
    bool Generate(const char *apInput);
    bool Debug(const char *apInput);
    TESObjectCELL *QCell() const { return pCell; }
    const BGSLOSGenQuadGrid *QQuadGrid() const { return &QuadGrid; }
    const BGSLOSGenOcclusionArray *QOcclusionArray() const { return &OcclusionArray; }
    const BGSLOSGenHavok *QHavokData() const { return &HavokData; }
    const BGSLOSGenLOSArray *QLOSArray() const { return &LOSArray; }
    const BGSLOSGenGridConstructor *QGridConstructor() const;
    const BGSLOSGenParallelTaskManager *QParallelTaskManager() const { return &ParallelTaskManager; }
    const BGSLOSGenQuad *QCentralQuad() const { return pCentralQuad; }
    const NiPoint3 &QCentralPoint() const { return CentralPoint; }
    void Update();
    NiNode *QDebugGeometry() const;
    void CreateDebugGeometry();
    static bool QInitialized() { return pInstance ? true : false; }
    void PrintLine(const char *apMessage, ...) const;
    void StartGeneration();
    void EndGeneration();
protected:
    bool UpdateCentralQuad();
    void SetCell(TESObjectCELL *apCell);
    bool Save(const char *apFileName) const;
    bool Load(const char *apFileName);
    LOS_GEN_SYSTEMS GetSystemForString(const char *apString);
    void ClearDebugGeometry();
    STAGE eStage;
    BGSLOSGenQuadGrid QuadGrid;
    BGSLOSGenOcclusionArray OcclusionArray;
    BGSLOSGenHavok HavokData;
    BGSLOSGenLOSArray LOSArray;
    BGSLOSGenGridConstructor GridConstructor;
    BGSLOSGenParallelTaskManager ParallelTaskManager;
    TESObjectCELL *pCell;
    NiPointer<NiNode> spDebugGeometry;
    const BGSLOSGenQuad *pCentralQuad;
    NiPoint3 CentralPoint;
    static BGSLOSGenerator *pInstance;
};
#else
class BGSLOSGenerator : public BSTSingletonSDM<BGSLOSGenerator, BSTSingletonSDMOpStaticBuffer> {
public:
    void Update();
    bool Generate(const char * apInput) { return false; }
    bool Debug(const char * apInput) { return false; }
};
#endif

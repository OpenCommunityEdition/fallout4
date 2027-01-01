#pragma once
#include "bscore/bsnonreentrantspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/iomanagerdef.h"
#include "bsshader/shaders/bsgrassshadercommon.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BGSGrassManager;
class BSFixedString;
class BSInstanceTriShape;
class BSTArrayHeapAllocator;
class GrassParam;
class NiNode;
class QueuedFile;
class TESGrass;
class TESObjectCELL;
struct CreateGrassParams;
struct GrassType;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
namespace BSResource { template <class T> class EntryDB; }

class TESGrassAreaParam {
public:
    GrassParam kGrassParam;  // 0x0
    float pfDensity[9];  // 0x28
};

class BGSQueuedGrassModelHandles : public BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2> {
public:
    BGSQueuedGrassModelHandles(IO_TASK_PRIORITY aePriority, QueuedFile * apParent);
    void AddRequest(TESGrass * apGrass, const BSModelDB::DBTraits::ArgsType & arArgs);
};

class BGSGrassManager : public BSTSingletonSDM<BGSGrassManager, BSTSingletonSDMOpStaticBuffer> {
public:
    typedef BSTHashMap<unsigned __int64, GrassType *, BSTDefaultScatterTable> TypeMapType;
    BGSGrassManager();
    ~BGSGrassManager();
    void AddCellGrass(TESObjectCELL & arCell, volatile bool * abCancel);
    bool AddCellGrassFromBuffer(TESObjectCELL & arCell);
    bool AddCellGrassFromFile(TESObjectCELL & arCell);
    void RemoveCellGrass(TESObjectCELL & arCell);
    void ShowCellGrass(TESObjectCELL & arCell, bool abShow);
    void Clear();
    void ProcessAttachQueue();
    NiNode *QGrassNode() const { return spGrassNode; }
    void SetEnabled(bool abEnabled);
    bool QEnabled() const;
    int QGrassCellRadius() const { return iGrassCellRadius; }
    void UpdateGrassRadius();
    static void CreateCellGrassDirectory();
private:
    unsigned int CreateGrass(const CreateGrassParams & arParams);
    bool CheckCreateFromDensity(float fgrassSizeInv, const float * apfDensityA, float afX, float afY);
    BSInstanceTriShape * LoadGrassType(GrassParam * apParam, int aiGrassX, int aiGrassY, unsigned __int64 & auiKey, BSFixedString & aGrassName);
    static const unsigned int uiVertexTileSize;
    static const unsigned int uiMaxGrassCount;
    static int iGrassCellRadius;
public:
    bool bSavingData;  // 0x1
private:
    BSTHashMap<unsigned __int64, GrassType *, BSTDefaultScatterTable> GrassTypeMap;  // 0x8
    BSNonReentrantSpinLock GrassTypeMapLock;  // 0x38
    BSNonReentrantSpinLock AttachQueueLock;  // 0x3c
    BSTArray<NiPointer<BSInstanceTriShape>, BSTArrayHeapAllocator> AttachQueue;  // 0x40
    float fGrassRadius;  // 0x58
    NiPointer<NiNode> spGrassNode;  // 0x60
    int iGrassEvalRadius;  // 0x68
    int iGrassEvalSquared;  // 0x6c
    unsigned int uiEvalChunkRadius;  // 0x70
    unsigned short * pInstanceData;  // 0x78
    bool bEnabled;  // 0x80
};

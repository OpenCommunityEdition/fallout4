#pragma once
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bsmain/bstarrayptr.h"
#include "bspathfinding/bsnavmeshhandles.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"

class BSDynamicTriShape;
class BSNavmeshCoverEdge;
class BSNavmeshInfo;
class BSNavmeshObstacleCoverData;
class BSNavmeshObstacleData;
class BSTArrayHeapAllocator;
class bhkNPCollisionObject;
struct BSNavmeshEdgeHandle;
struct PortalEdgeSwap;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class NiPointer;

class BSNavmeshObstacleData : public NiRefObject {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 blocksize);
    static void operator delete(void *, void *);
    static void operator delete(void * ptr);
    BSNavmeshObstacleData();
    virtual ~BSNavmeshObstacleData();
    bool CheckMoved() const;
    NiPointer<bhkNPCollisionObject> pColObj;  // 0x10
    NiPointer<BSNavmeshObstacleCoverData> spCoverData;  // 0x18
    NiPoint3A Center;  // 0x20
    hkQuaternionf hkRot;  // 0x30
    NiMatrix3 OriginalOrientation;  // 0x40
    NiMatrix3 Orientation;  // 0x70
    NiPoint3A OriginalMin;  // 0xa0
    NiPoint3A OriginalMax;  // 0xb0
    NiPoint3A BoxMin;  // 0xc0
    NiPoint3A BoxMax;  // 0xd0
    NiPoint3A aabbMin;  // 0xe0
    NiPoint3A aabbMax;  // 0xf0
    NiPoint3A Rotation;  // 0x100
    unsigned __int64 iLastUpdateTime;  // 0x110
    unsigned int SourceFormID;  // 0x118
    float SourceScale;  // 0x11c
    bool bActive;  // 0x120
    bool bExterior;  // 0x121
    bool bExternallyControlled;  // 0x122
    BSTArray<BSNavmeshInfo *, BSTArrayHeapAllocator> Navmeshes;  // 0x128
    NiPointer<BSDynamicTriShape> sp3DNode;  // 0x140
};

class BSNavmeshObstacleCoverData : public NiRefObject {
public:
    BSNavmeshObstacleCoverData();
    virtual ~BSNavmeshObstacleCoverData();
    unsigned int QCoverEdgeCount() const { return CoverEdgeArray.QSize(); }
    void AddCoverEdge(unsigned int auiEdgeIndex, const BSNavmeshCoverEdge & arCoverEdge);
    const BSNavmeshCoverEdge & QCoverEdge(unsigned int auiIndex) const;
    unsigned int QFlags() const;
    void SetFlags(unsigned int auiFlags) { uiFlags = auiFlags; }
    bool QHasCoverData(unsigned int auiEdgeIndex) const { return (uiFlags & (1 << auiEdgeIndex)) > 0; }
protected:
    BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator> CoverEdgeArray;  // 0x10
    unsigned int uiFlags;  // 0x28
};

class BSNavmeshObstacleCoverDataArray : public BSTArrayRefCounted<NiPointer<BSNavmeshObstacleCoverData>, BSTArrayHeapAllocator> {
};

class BSNavmeshReferenceObstacleArray : public NiRefObject {
public:
    BSNavmeshReferenceObstacleArray() : SourceFormID(0xFFFFFFFF), SourceScale(1.0f) {}
    virtual ~BSNavmeshReferenceObstacleArray() {}
    unsigned int SourceFormID;  // 0x10
    float SourceScale;  // 0x14
    BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> Obstacles;  // 0x18
};

struct PortalEdgeSwap {
    BSNavmeshEdgeHandle hOldEdge;  // 0x0
    BSNavmeshEdgeHandle hNewEdge;  // 0x18
};

class BSNavmeshObstacleUndoData : public NiRefObject {
public:
    enum OBSTACLE_UNDO_STATE {
        OBSTACLE_UNDO_STATE_INVALID,
        OBSTACLE_UNDO_STATE_ACTIVE,
        OBSTACLE_UNDO_STATE_UNDONE,
        OBSTACLE_UNDO_STATE_RESET,
    };
    BSNavmeshObstacleUndoData();
    BSNavmeshObstacleUndoData::OBSTACLE_UNDO_STATE eState;  // 0x10
    NiPointer<BSNavmeshObstacleData> spObstacle;  // 0x18
    int iFirstAddedVertexIndex;  // 0x20
    int iAddedVertexCount;  // 0x24
    int iFirstAddedTriangleIndex;  // 0x28
    int iAddedTriangleCount;  // 0x2c
    int iFirstAddedCoverEdgeIndex;  // 0x30
    int iAddedCoverEdgeCount;  // 0x34
    BSTArray<unsigned short, BSTArrayHeapAllocator> DisabledTrianglesA;  // 0x38
    BSTArray<unsigned short, BSTArrayHeapAllocator> BoundsTrianglesA;  // 0x50
    BSTHashMap<unsigned short, NiPointer<BSNavmeshObstacleData>, BSTDefaultScatterTable> RemovedTriangleToObstacleMap;  // 0x68
    BSTHashMap<BSNavmeshEdgeHandle, unsigned short, BSTDefaultScatterTable> PreviousEdgeMap;  // 0x98
    BSTHashMap<BSNavmeshEdgeHandle, unsigned short, BSTDefaultScatterTable> PreviousCoverEdgeMap;  // 0xc8
    BSTArray<PortalEdgeSwap, BSTArrayHeapAllocator> PortalSwapsA;  // 0xf8
    BSTArray<BSNavmeshEdgeHandle, BSTArrayHeapAllocator> BrokenPortalsA;  // 0x110
};

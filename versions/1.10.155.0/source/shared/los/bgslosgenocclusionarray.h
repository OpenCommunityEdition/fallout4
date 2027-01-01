#pragma once
#include "bscore/bstpoint3.h"
#include "bscore/bstpointbase.h"
#include "shared/los/bgslosgenparalleltaskmanager.h"

class BGSLOSGenFile;
class BGSLOSGenOcclusionArray;
class BSGeometryConstructor;
class NiPoint3;

class BGSLOSGenOcclusionArray : public BGSLOSGenParallelTaskDispatcher<BGSLOSGenOcclusionArray> {
public:
    enum AXIS {
        AXIS_X,
        AXIS_Y,
        AXIS_Z,
        AXIS_COUNT,
    };
    enum VOXEL_FLAG {
        FACE_X = 1,
        FACE_NX,
        FACE_Y = 4,
        FACE_NY = 8,
        FACE_Z = 16,
        FACE_NZ = 32,
        FACE_ALL = 63,
        FACE_COUNT = 6,
        FILLED_FLAGS = 192,
        FILLED_PARITAL = 64,
        FILLED_FULL = 128,
    };
    BGSLOSGenOcclusionArray();
    ~BGSLOSGenOcclusionArray();
    void Clear();
    void FindOcclusionData();
    bool QInitialized() const { return pOcclusionArray ? true : false; }
    unsigned char *QOcclusionColumn(int aiX, int aiY) const { return pOcclusionArray[aiX][aiY]; }
    const BSTPoint3<int, BSTPointDefaultOps<int> > &QDimensions() const;
    bool Debug(const char *apInput);
    void CreateDebugGeometry(BSGeometryConstructor &arConstructor) const;
    bool QDrawOcclusionDebugGeometry() const;
    void Save(BGSLOSGenFile *apFile) const;
    bool Load(BGSLOSGenFile *apFile);
protected:
    void ClearOcclusionArray();
    void ClearVoxelData();
    int FindVoxelData(const BSTPoint3<int, BSTPointDefaultOps<int> > &arPoint, const NiPoint3 &arStart, const NiPoint3 &arEnd, BGSLOSGenOcclusionArray::AXIS aeAxis);
    void FindVoxelData(const BSTPoint3<int, BSTPointDefaultOps<int> > &arPoint, BGSLOSGenOcclusionArray::AXIS aeAxis);
    void FindVoxelData();
    void FindVoxelDataXYParallel();
    void FindVoxelDataXZParallel();
    void FindVoxelDataYZParallel();
    void SetVoxelFilledPartial(const BSTPoint3<int, BSTPointDefaultOps<int> > &arPoint);
    void SetVoxelFilledFull(const BSTPoint3<int, BSTPointDefaultOps<int> > &arPoint);
    void FillVoxelGaps();
    void FillVoxelGapsParallel();
    void CreateOcclusionArray();
    void AllocateOcclusionArray();
    unsigned int FloodfillVoxels(const NiPoint3 &arLocation);
    void CreateVoxelDebugGeometry(BSGeometryConstructor &arConstructor) const;
    void CreateOcclusionDebugGeometry(BSGeometryConstructor &arConstructor) const;
public:
    static const unsigned int GRANULARITY;
    static const unsigned int GRANULARITY_HALF;
    static const int GRANULARITY_SHIFT;
    static const float GRANULARITY_FLOAT;
    static const float GRANULARITY_HALF_FLOAT;
protected:
    unsigned char ***pOcclusionArray;
    unsigned char ***pVoxelArray;
    BSTPoint3<int, BSTPointDefaultOps<int> > Dimensions;
    bool bDrawOcclusionDebugGeometry;
};

#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstpoint2.h"
#include "bscore/bstpoint3.h"
#include "bscore/bstpointbase.h"
#include "shared/los/bgslosgenparalleltaskmanager.h"
#include "shared/los/bgslosgriddata.h"
#include "shared/los/bgslosquadgridsparse.h"

class BGSLOSData;
class BGSLOSGenCellGrid;
class BGSLOSGenFile;
class BGSLOSGenGridConstructor;
class BGSLOSGenQuadGroup;
class BGSLOSQuadExterior;
class BGSLOSQuadGrid;
class BGSLOSQuadInterior;
class BSGeometryConstructor;
class BSTArrayHeapAllocator;
class TESObjectCELL;

class BGSLOSGenCellGrid : public BGSLOSGenParallelTaskDispatcher<BGSLOSGenCellGrid> {
public:
    BGSLOSGenCellGrid(TESObjectCELL *apCell, unsigned int auiTotalQuadGroupCount);
    ~BGSLOSGenCellGrid();
    void AddQuadGroup(const BGSLOSGenQuadGroup *apQuadGroup);
    void SetReorderedQuadGroupIndex(unsigned int auiIndex, const BGSLOSGenQuadGroup *apQuadGroup);
    TESObjectCELL *QCell() const { return pCell; }
    unsigned int QQuadGroupCount() const { return QuadGroupArray.QSize(); }
    const BGSLOSGenQuadGroup *QQuadGroup(unsigned int auiIndex) const { return QuadGroupArray[auiIndex]; }
    const BGSLOSGenQuadGroup *QQuadGroupByIndex(unsigned int auiIndex) const { return QuadGroupArray[pQuadGroupNewIndexArray[auiIndex]]; }
    void SetGridData(BGSLOSQuadGrid *apGrid, BGSLOSData *apLOSData);
    void SetDimensions(const BSTPoint2<int, BSTPointDefaultOps<int> > &arDimensions) {
        Dimensions.x = arDimensions.x;
        Dimensions.y = arDimensions.y;
    }
    void SetMinGridCorner(const BSTPoint2<int, BSTPointDefaultOps<int> > &arMinGridCorner) {
        MinGridCorner.x = arMinGridCorner.x;
        MinGridCorner.y = arMinGridCorner.y;
    }
    void SetMinCorner(const BSTPoint3<int, BSTPointDefaultOps<int> > &arMinCorner) {
        MinCorner.x = arMinCorner.x;
        MinCorner.y = arMinCorner.y;
        MinCorner.z = arMinCorner.z;
    }
    void SetMaxCorner(const BSTPoint3<int, BSTPointDefaultOps<int> > &arMaxCorner) {
        MaxCorner.x = arMaxCorner.x;
        MaxCorner.y = arMaxCorner.y;
        MaxCorner.z = arMaxCorner.z;
    }
    const BSTPoint2<int, BSTPointDefaultOps<int> > &QDimensions() const { return Dimensions; }
    const BSTPoint2<int, BSTPointDefaultOps<int> > &QMinGridCorner() const { return MinGridCorner; }
    const BSTPoint3<int, BSTPointDefaultOps<int> > &QMinCorner() const { return MinCorner; }
    const BSTPoint3<int, BSTPointDefaultOps<int> > &QMaxCorner() const { return MaxCorner; }
    const BGSLOSGridData *QGridData() const { return &GridData; }
    unsigned short QReorderedIndex(unsigned int ausOldIndex) const { return pQuadGroupReorderedIndexArray[ausOldIndex]; }
    unsigned short QOriginalIndex(unsigned int ausNewIndex) const { return pQuadGroupOriginalIndexArray[ausNewIndex]; }
    void TestGridParallel();
protected:
    TESObjectCELL *pCell;
    BSTArray<const BGSLOSGenQuadGroup *, BSTArrayHeapAllocator> QuadGroupArray;
    unsigned int uiTotalQuadGroupCount;
    unsigned short *pQuadGroupNewIndexArray;
    unsigned short *pQuadGroupReorderedIndexArray;
    unsigned short *pQuadGroupOriginalIndexArray;
    BSTPoint2<int, BSTPointDefaultOps<int> > Dimensions;
    BSTPoint2<int, BSTPointDefaultOps<int> > MinGridCorner;
    BSTPoint3<int, BSTPointDefaultOps<int> > MinCorner;
    BSTPoint3<int, BSTPointDefaultOps<int> > MaxCorner;
    BGSLOSGridData GridData;
};

class BGSLOSGenGridConstructor {
public:
    BGSLOSGenGridConstructor();
    ~BGSLOSGenGridConstructor();
    void Clear();
    void ConstructGrid();
    bool QInitialized() const { return CellGridArray.QSize() != 0; }
    bool Debug(const char *apInput);
    void CreateDebugGeometry(BSGeometryConstructor &arConstructor) const;
    bool QDrawGridDebugGeometry() const;
    void Save(BGSLOSGenFile *apFile) const;
    bool Load(BGSLOSGenFile *apFile);
    unsigned int ComputeHammingWeight(unsigned char *apBuffer1, unsigned char *apBuffer2, unsigned int auiLength) const;
protected:
    BGSLOSGenCellGrid *CreateCellGrid(TESObjectCELL *apCell) const;
    void FindQuadGroups(BGSLOSGenCellGrid *apCellGrid) const;
    void ReorderQuadGroups(BGSLOSGenCellGrid *apCellGrid) const;
    void CreateQuadGrid(BGSLOSGenCellGrid *apCellGrid) const;
    void FindDimensions(BGSLOSGenCellGrid *apCellGrid) const;
    unsigned short **CreateGrid(BGSLOSGenCellGrid *apCellGrid, BSTArray<unsigned short, BSTArrayHeapAllocator> &arOverlappingQuadArray) const;
    bool CreateSparseQuadGrid(BGSLOSGenCellGrid *apCellGrid, unsigned short **&arpDefaultGrid, BSTArray<BGSLOSSparseQuad, BSTArrayHeapAllocator> &arSparseQuadArray) const;
    unsigned short *CreateQuadGridOffsetArray(BGSLOSGenCellGrid *apCellGrid) const;
    BGSLOSData *CreateLOSData(BGSLOSGenCellGrid *apCellGrid, unsigned int *apLOSQuadOffsetArray, unsigned short *apQuadGridOffsetArray) const;
    BGSLOSQuadInterior *CreateInteriorQuadArray(BGSLOSGenCellGrid *apCellGrid, unsigned int *apLOSQuadOffsetArray) const;
    BGSLOSQuadExterior *CreateExteriorQuadArray(BGSLOSGenCellGrid *apCellGrid, unsigned int *apLOSQuadOffsetArray) const;
    unsigned int Log2Ceil(unsigned int auiValue) const;
    void ComputeBitCounts();
    unsigned int Compress(unsigned char *apBuffer, unsigned int auiInputBits, unsigned char *apCompressedBuffer, unsigned int auiCompressedBufferSize, unsigned int *uiFactors) const;
    unsigned int Compress(unsigned char *apBuffer, unsigned int auiInputBits, unsigned char *apCompressedBuffer, unsigned int auiCompressedBufferSize) const;
    BSTArray<BGSLOSGenCellGrid *, BSTArrayHeapAllocator> CellGridArray;
    unsigned char pBitCountArray[256];
    unsigned int uiTotalQuadCount;
    bool bDrawGridDebugGeometry;
};

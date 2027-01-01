#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstpoint2.h"
#include "bscore/bstpoint3.h"
#include "bscore/bstpointbase.h"
#include "shared/los/bgslosgenquad.h"

class BGSLOSGenFile;
class BGSLOSGenQuadGrid;
class BSGeometryConstructor;
class BSTArrayHeapAllocator;
class NiPoint3;
class TESObjectCELL;

class BGSLOSGenQuadGrid {
public:
    BGSLOSGenQuadGrid();
    ~BGSLOSGenQuadGrid();
    void Clear();
    void Init();
    void FindQuads();
    const BSTPoint3<int, BSTPointDefaultOps<int> > &QMinCorner() const { return MinCorner; }
    const BSTPoint3<int, BSTPointDefaultOps<int> > &QMaxCorner() const { return MaxCorner; }
    const BSTPoint3<int, BSTPointDefaultOps<int> > &QExtents() const { return Extents; }
    const BSTPoint2<int, BSTPointDefaultOps<int> > &QDimensions() const { return Dimensions; }
    int QQuadSize() const { return iQuadSize; }
    const BSTArray<TESObjectCELL *, BSTArrayHeapAllocator> *QCellArray() const { return &CellArray; }
    unsigned int QQuadCount() const { return QuadArray.QSize(); }
    const BGSLOSGenQuad *GetQuad(const NiPoint3 &arPoint) const;
    const BGSLOSGenQuad *GetQuad(unsigned int arPoint) const;
    const BGSLOSGenQuad *GetQuad(const BSTPoint2<int, BSTPointDefaultOps<int> > &arPoint) const;
    const BGSLOSGenQuad *GetNextQuad(const BGSLOSGenQuad *apQuad) const;
    unsigned int QQuadGroupCount() const { return QuadGroupArray.QSize(); }
    const BGSLOSGenQuadGroup *QQuadGroup(unsigned int auiQuadGroupIndex) const { return &QuadGroupArray[auiQuadGroupIndex]; }
    bool QInitialized() const { return QuadArray.QSize() != 0; }
    bool QInterior() const;
    bool Debug(const char *apInput);
    void CreateDebugGeometry(BSGeometryConstructor &arConstructor) const;
    bool QDrawQuadDebugGeometry() const;
    void Save(BGSLOSGenFile *apFile) const;
    bool Load(BGSLOSGenFile *apFile);
protected:
    void AllocateQuadGrid();
    void FindCells();
    void FindExtents();
    void CreateQuads(TESObjectCELL *apCell);
    void CreateQuads();
    void FindQuadGroups(const BSTPoint2<int, BSTPointDefaultOps<int> > &arPoint, BSTArray<BGSLOSGenQuadGroup, BSTArrayHeapAllocator> *apQuadGroupArray);
    void FindQuadGroups();
    bool AddQuad(const BSTPoint2<int, BSTPointDefaultOps<int> > &arGridPoint, unsigned short ausBaseHeight, unsigned short ausHeight, unsigned char aucValidDirs, TESObjectCELL *apCell, NiPoint3 *apQuadDirections);
    void CreateExtentDebugGeometry(BSGeometryConstructor &arConstructor) const;
    void CreateQuadDebugGeometry(BSGeometryConstructor &arConstructor) const;
    BSTPoint3<int, BSTPointDefaultOps<int> > MinCorner;
    BSTPoint3<int, BSTPointDefaultOps<int> > MaxCorner;
    BSTPoint3<int, BSTPointDefaultOps<int> > Extents;
    BSTPoint2<int, BSTPointDefaultOps<int> > Dimensions;
    int iQuadSize;
    bool bInterior;
    BSTArray<TESObjectCELL *, BSTArrayHeapAllocator> CellArray;
    unsigned short **pQuadGrid;
    BSTArray<BGSLOSGenQuad, BSTArrayHeapAllocator> QuadArray;
    BSTArray<BGSLOSGenQuadGroup, BSTArrayHeapAllocator> QuadGroupArray;
    bool bDrawExtentDebugGeometry;
    bool bDrawQuadDebugGeometry;
    unsigned char ucQuadHeightPercent;
};

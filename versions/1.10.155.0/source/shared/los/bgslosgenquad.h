#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstpoint2.h"
#include "bscore/bstpointbase.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BGSLOSGenFile;
class BGSLOSGenQuad;
class BGSLOSGenQuadGroup;
class BSTArrayHeapAllocator;
class TESObjectCELL;

class BGSLOSGenQuad {
public:
    enum DIRECTIONS {
        NW_CORNER,
        NE_CORNER,
        SE_CORNER,
        SW_CORNER,
        N_FACE,
        E_FACE,
        S_FACE,
        W_FACE,
        CENTER,
        DIRECTION_COUNT,
        CORNER_COUNT = 4,
        ALL_CORNERS = 15,
        ALL_FACES = 240,
        ALL_DIRECTIONS = 255,
    };
    BGSLOSGenQuad(const BSTPoint2<int, BSTPointDefaultOps<int> > &arGridPoint, const NiPoint3 &arWorldCenter, unsigned short ausBaseHeight, unsigned short ausHeight, unsigned char aucValidDirections, TESObjectCELL *apCell, NiPoint3 *apQuadDirections);
    BGSLOSGenQuad() {}
    const NiPoint3 &QWorldCenter() const { return WorldCenter; }
    const BSTPoint2<int, BSTPointDefaultOps<int> > &QGridPoint() const { return GridPoint; }
    const NiPoint3 &QDirection(unsigned int auiDirection) const { return Directions[auiDirection]; }
    unsigned short QHeight() const { return usHeight; }
    unsigned short QBaseHeight() const { return usBaseHeight; }
    unsigned char QValidDirections() const;
    bool QValidDirection(BGSLOSGenQuad::DIRECTIONS aeDirection) const { return (ucValidDirections & (1 << aeDirection)) != 0; }
    bool QAllDirectionsValid() const { return ucValidDirections == 0xFF; }
    TESObjectCELL *QCell() const { return pCell; }
    unsigned short QQuadIndex() const { return usQuadIndex; }
    unsigned short QQuadGroupIndex() const { return usQuadGroupIndex; }
    unsigned short QNextQuadIndex() const { return usNextQuadIndex; }
    unsigned short QPrevQuadIndex() const { return usPrevQuadIndex; }
    void SetQuadIndex(unsigned short ausIndex) { usQuadIndex = ausIndex; }
    void SetQuadGroupIndex(unsigned short ausGroupIndex) { usQuadGroupIndex = ausGroupIndex; }
    void SetNextQuadIndex(unsigned short ausIndex) { usNextQuadIndex = ausIndex; }
    void SetPrevQuadIndex(unsigned short ausIndex) { usPrevQuadIndex = ausIndex; }
    void SetHeight(unsigned short ausHeight) { usHeight = ausHeight; }
    static unsigned short ConvertBaseHeight(unsigned short ausBaseHeight);
    static unsigned short ConvertHeight(unsigned short ausHeight);
    void Save(BGSLOSGenFile *apFile) const;
    void Load(BGSLOSGenFile *apFile);
    static const unsigned short INVALID_INDEX;
protected:
    NiPoint3 WorldCenter;
    BSTPoint2<int, BSTPointDefaultOps<int> > GridPoint;
    unsigned short usHeight;
    unsigned short usBaseHeight;
    unsigned short usQuadIndex;
    unsigned short usQuadGroupIndex;
    unsigned short usNextQuadIndex;
    unsigned short usPrevQuadIndex;
    unsigned char ucValidDirections;
    TESObjectCELL *pCell;
    NiPoint3 Directions[9];
};

class BGSLOSGenQuadGroup : public BSTArray<const BGSLOSGenQuad *, BSTArrayHeapAllocator> {
public:
    BGSLOSGenQuadGroup() : usQuadGroupIndex(0xFFFF), usNextQuadGroupIndex(0xFFFF), usPrevQuadGroupIndex(0xFFFF) {}
    unsigned short QQuadGroupIndex() const { return usQuadGroupIndex; }
    void SetQuadGroupIndex(unsigned short ausQuadGroupIndex) { usQuadGroupIndex = ausQuadGroupIndex; }
    unsigned short QNextQuadGroupIndex() const { return usNextQuadGroupIndex; }
    void SetNextQuadGroupIndex(unsigned short ausNextQuadGroupIndex) { usNextQuadGroupIndex = ausNextQuadGroupIndex; }
    unsigned short QPrevQuadGroupIndex() const { return usPrevQuadGroupIndex; }
    void SetPrevQuadGroupIndex(unsigned short ausPrevQuadGroupIndex) { usPrevQuadGroupIndex = ausPrevQuadGroupIndex; }
    void Save(BGSLOSGenFile *apFile) const;
    void Load(BGSLOSGenFile *apFile);
protected:
    unsigned short usQuadGroupIndex;
    unsigned short usNextQuadGroupIndex;
    unsigned short usPrevQuadGroupIndex;
};

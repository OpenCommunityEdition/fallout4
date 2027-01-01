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
    BGSLOSGenQuad();
    const NiPoint3 &QWorldCenter() const;
    const BSTPoint2<int, BSTPointDefaultOps<int> > &QGridPoint() const;
    const NiPoint3 &QDirection(unsigned int auiDirection) const;
    unsigned short QHeight() const;
    unsigned short QBaseHeight() const;
    unsigned char QValidDirections() const;
    bool QValidDirection(BGSLOSGenQuad::DIRECTIONS aeDirection) const;
    bool QAllDirectionsValid() const;
    TESObjectCELL *QCell() const;
    unsigned short QQuadIndex() const;
    unsigned short QQuadGroupIndex() const;
    unsigned short QNextQuadIndex() const;
    unsigned short QPrevQuadIndex() const;
    void SetQuadIndex(unsigned short ausIndex);
    void SetQuadGroupIndex(unsigned short ausGroupIndex);
    void SetNextQuadIndex(unsigned short ausIndex);
    void SetPrevQuadIndex(unsigned short ausIndex);
    void SetHeight(unsigned short ausHeight);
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
    BGSLOSGenQuadGroup();
    unsigned short QQuadGroupIndex() const;
    void SetQuadGroupIndex(unsigned short ausQuadGroupIndex);
    unsigned short QNextQuadGroupIndex() const;
    void SetNextQuadGroupIndex(unsigned short ausNextQuadGroupIndex);
    unsigned short QPrevQuadGroupIndex() const;
    void SetPrevQuadGroupIndex(unsigned short ausPrevQuadGroupIndex);
    void Save(BGSLOSGenFile *apFile) const;
    void Load(BGSLOSGenFile *apFile);
protected:
    unsigned short usQuadGroupIndex;
    unsigned short usNextQuadGroupIndex;
    unsigned short usPrevQuadGroupIndex;
};

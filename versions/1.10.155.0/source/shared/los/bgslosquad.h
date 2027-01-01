#pragma once

template <class T, class U> class BSTPoint2;
template <class T> class BSTPointDefaultOps;

class BGSLOSQuad {
public:
    enum QUAD_TYPE {
        INTERIOR,
        EXTERIOR,
    };
    static const unsigned short INVALID_INDEX = 0xFFFF;
};

class BGSLOSQuadInterior : public BGSLOSQuad {
public:
    BGSLOSQuadInterior() : uiData(0) {}
    unsigned int QOffset() const { return uiData >> 14; }
    unsigned int QBaseHeight() const { return (uiData & 0x3FF) << 4; }
    unsigned int QHeight() const { return ((uiData >> 6) & 0x70) + 64; }
    static BGSLOSQuad::QUAD_TYPE QType() { return INTERIOR; }
    bool TestPoint(BSTPoint2<int, BSTPointDefaultOps<int> > & arGridPoint, unsigned int auiHeight) const;
    unsigned int GetBaseHeight(BSTPoint2<int, BSTPointDefaultOps<int> > & arGridPoint) const { return (uiData & 0x3FF) << 4; }
protected:
    void SetData(unsigned short ausBaseHeight, unsigned short ausHeight, unsigned int auiOffset);
public:
    static const unsigned int BASE_HEIGHT_MASK;
    static const unsigned int BASE_HEIGHT_GRANULARITY;
    static const unsigned int BASE_HEIGHT_GRANULARITY_SHIFT;
    static const unsigned int HEIGHT_MASK;
    static const unsigned int HEIGHT_SHIFT;
    static const unsigned int HEIGHT_GRANULARITY;
    static const unsigned int HEIGHT_GRANULARITY_SHIFT;
    static const unsigned int HEIGHT_BASE;
    static const unsigned int OFFSET_MASK;
    static const unsigned int OFFSET_SHIFT;
protected:
    unsigned int uiData;  // 0x0
};

class BGSLOSQuadExterior : public BGSLOSQuad {
public:
    BGSLOSQuadExterior() : uiData(0), usBaseHeightOffsets(0) {}
    unsigned int QOffset() const { return uiData >> 14; }
    unsigned int QBaseHeight() const { return (uiData &0x3FF) << 4; }
    unsigned int QHeight() const { return ((uiData >> 6) & 0x70) + 64; }
    static BGSLOSQuad::QUAD_TYPE QType() { return EXTERIOR; }
    bool TestPoint(BSTPoint2<int, BSTPointDefaultOps<int> > & arGridPoint, unsigned int auiHeight) const;
    unsigned int GetBaseHeight(BSTPoint2<int, BSTPointDefaultOps<int> > & arGridPoint) const;
protected:
    void SetData(unsigned short ausBaseHeight, unsigned short ausHeight, unsigned int auiOffset);
    void SetBaseHeightOffsets(unsigned short (*ausBaseHeightOffsetsArray)[2]);
public:
    static const unsigned int BASE_HEIGHT_MASK;
    static const unsigned int BASE_HEIGHT_GRANULARITY;
    static const unsigned int BASE_HEIGHT_GRANULARITY_SHIFT;
    static const unsigned int HEIGHT_MASK;
    static const unsigned int HEIGHT_SHIFT;
    static const unsigned int HEIGHT_GRANULARITY;
    static const unsigned int HEIGHT_GRANULARITY_SHIFT;
    static const unsigned int HEIGHT_BASE;
    static const unsigned int OFFSET_MASK;
    static const unsigned int OFFSET_SHIFT;
    static const unsigned int BASE_HEIGHT_OFFSET_BIT_SHIFT;
    static const unsigned int BASE_HEIGHT_OFFSET_MASK;
    static const unsigned int BASE_HEIGHT_OFFSET_EMPTY_QUAD;
protected:
    unsigned int uiData;  // 0x0
    unsigned short usBaseHeightOffsets;  // 0x4
};

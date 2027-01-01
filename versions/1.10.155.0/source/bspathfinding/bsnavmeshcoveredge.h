#pragma once

class BSPathingStreamRead;
class BSPathingStreamWrite;

class BSNavmeshCoverEdgeBase {
public:
    struct BitMask {
        BitMask(unsigned int auiStart, unsigned int auiEnd, unsigned int auiGranularity);
        unsigned int uiMask;  // 0x0
        unsigned int uiPosition;  // 0x4
        unsigned int uiGranularity;  // 0x8
        unsigned int uiShift;  // 0xc
    };
    enum DIRECTION {
        LEFT,
        RIGHT,
        DIRECTION_COUNT,
    };
    static const BSNavmeshCoverEdgeBase::BitMask HEIGHT_MASK;
    static const BSNavmeshCoverEdgeBase::BitMask CONTINUOUS_MASK[2];
    static const BSNavmeshCoverEdgeBase::BitMask CONNECTED_MASK[2];
    static const BSNavmeshCoverEdgeBase::BitMask CONNECTED_START_MASK;
    static const BSNavmeshCoverEdgeBase::BitMask LOS_MASK[2];
    static const BSNavmeshCoverEdgeBase::BitMask EXTEND_EDGE_MASK[2];
    static const unsigned char HEIGHT_MIN;
    static const unsigned char HEIGHT_MAX;
    static const unsigned int HEIGHT_GRANULARITY;
    static const float HEIGHT_GRANULARITY_INVERSE;
    static const float MIN_WIDTH;
    static const unsigned int CONNECTED_LEDGE_COVER_HEIGHT;
    static const unsigned char CONNECTED_HEIGHT_MAX;
    static const unsigned char LEDGE_COVER_HEIGHT;
    static const float VERTEX_POSITION_MULT;
};

class BSNavmeshCoverEdge : public BSNavmeshCoverEdgeBase {
public:
    BSNavmeshCoverEdge(unsigned short ausLeftVertex, unsigned short ausRightVertex);
    BSNavmeshCoverEdge() {}
    unsigned short QVertex(unsigned int auiDirection) const { return usVertexArray[auiDirection]; }
    unsigned short QVertexIndex(unsigned int auiDirection) const;
    float QVertexPosition(unsigned int auiDirection) const {
        return static_cast<float>(usVertexArray[auiDirection]) * BSNavmeshCoverEdgeBase::VERTEX_POSITION_MULT;
    }
    unsigned char QHeight() const { return uiData & BSNavmeshCoverEdgeBase::HEIGHT_MASK.uiMask; }
    bool QLedgeCover() const { return QHeight() == BSNavmeshCoverEdgeBase::LEDGE_COVER_HEIGHT; }
    bool QMaxHeightCover() const;
    unsigned int QContinuous(unsigned int auiDirection) const;
    unsigned int QContinuous() const {
        return (BSNavmeshCoverEdgeBase::CONTINUOUS_MASK[0].uiMask | BSNavmeshCoverEdgeBase::CONTINUOUS_MASK[1].uiMask) & uiData;
    }
    bool QConnected(unsigned int auiDirection) const;
    unsigned int QConnectedHeight(unsigned int auiDirection) const;
    unsigned int QConnectedStart() const { return uiData & BSNavmeshCoverEdgeBase::CONNECTED_START_MASK.uiMask; }
    unsigned int QHasLOS(unsigned int auiDirection) const;
    unsigned int QHasLOS() const {
        return (BSNavmeshCoverEdgeBase::LOS_MASK[0].uiMask | BSNavmeshCoverEdgeBase::LOS_MASK[1].uiMask) & uiData;
    }
    unsigned int QLOSDistance(unsigned int auiDirection) const { return QDataShifted(BSNavmeshCoverEdgeBase::LOS_MASK[auiDirection]); }
    unsigned int QExtendEdge(unsigned int auiDirection) const;
    static unsigned char GetCoverHeight(float afHeight, bool abRoundUp, bool abRoundDown);
    static unsigned short GetVertexPositionIndex(float afPosition);
    void Write(BSPathingStreamWrite & arStream) const;
    void Read(BSPathingStreamRead & arStream);
protected:
    void SetVertex(unsigned int auiDirection, unsigned short ausVertex) { usVertexArray[auiDirection] = ausVertex; }
    void SetVertexPosition(unsigned int auiDirection, float afPosition) {
        usVertexArray[auiDirection] = GetVertexPositionIndex(afPosition);
    }
    void SetHeight(unsigned int auiHeight);
    void SetConnectionData(bool abContinuousLeft, bool abContinuousRight, unsigned int auiConnectedHeightLeft, unsigned int auiConnectedHeightRight, bool abConnectedStart);
    void SetLOSDistance(float afLOSDistanceLeft, float afLOSDistanceRight);
    void SetExtendEdge(bool abExtendLeft, bool abExtendRight);
    void SetData(unsigned int auiData, const BSNavmeshCoverEdgeBase::BitMask & arBitMask);
    unsigned int QData(const BSNavmeshCoverEdgeBase::BitMask & arBitMask) const { return uiData & arBitMask.uiMask; }
    unsigned int QDataShifted(const BSNavmeshCoverEdgeBase::BitMask & arBitMask) const {
        return (uiData & arBitMask.uiMask) >> arBitMask.uiShift;
    }
    unsigned short usVertexArray[2];  // 0x0
    unsigned int uiData;  // 0x4
};

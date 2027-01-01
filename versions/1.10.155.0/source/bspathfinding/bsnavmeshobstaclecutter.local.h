#pragma once

struct ObstacleCoverEdgeSegment;

struct ObstacleCoverEdgeSegment {
    ObstacleCoverEdgeSegment(unsigned short ausTriangleIndex, unsigned short ausEdgeIndex, unsigned short ausLeftVertex, unsigned short ausRightVertex, float afStartPosition, float afEndPosition);
    bool operator>(const ObstacleCoverEdgeSegment & arSegment) const;
    unsigned short usTriangleIndex;  // 0x0
    unsigned short usEdgeIndex;  // 0x2
    unsigned short usVertexArray[2];  // 0x4
    float fStartPosition;  // 0x8
    float fEndPosition;  // 0xc
};

#pragma once

struct BSNavmeshVertex;

struct BSNavmeshEdge {
    unsigned short Vertices[2];  // 0x0
};

struct BSNavmeshEdgeVertices {
    BSNavmeshVertex * Vertices[2];  // 0x0
};

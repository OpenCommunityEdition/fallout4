#pragma once

struct hkcdTriangleVoronoi {
    enum Region {
        INVALID = -1,
        VERTEX_0,
        EDGE_0,
        VERTEX_1,
        EDGE_1,
        VERTEX_2,
        EDGE_2,
        INSIDE,
    };
    enum Feature {
        VERTEX,
        EDGE,
        FACE,
    };
    static unsigned int isEdge(hkcdTriangleVoronoi::Region);
    static unsigned int isVertex(hkcdTriangleVoronoi::Region);
    static hkcdTriangleVoronoi::Feature getFeature(hkcdTriangleVoronoi::Region);
};

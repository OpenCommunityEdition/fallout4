#pragma once

namespace hknpConvexPolytopeShape_0_to_1 {

namespace __l2 {

enum ShapeFlags_1 {
    IS_CONVEX_SHAPE = 1,
    IS_CONVEX_POLYTOPE_SHAPE,
    IS_COMPOSITE_SHAPE = 4,
    IS_HEIGHT_FIELD_SHAPE = 8,
    USE_SINGLE_POINT_MANIFOLD = 16,
    IS_TRIANGLE_OR_QUAD_NO_EDGES = 32,
    SUPPORTS_BPLANE_COLLISIONS = 64,
    USE_NORMAL_TO_FIND_SUPPORT_PLANE = 128,
    USE_SMALL_FACE_INDICES = 256,
    NO_GET_ALL_SHAPE_KEYS_ON_SPU = 512,
    SHAPE_NOT_SUPPORTED_ON_SPU = 0x400,
};

}  // namespace __l2

}  // namespace hknpConvexPolytopeShape_0_to_1

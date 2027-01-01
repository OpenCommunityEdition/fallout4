#pragma once

namespace Umbra {

class Vector2 {
public:
    float v[2];  // 0x0
};

class Vector3 {
public:
    float v[3];  // 0x0
};

class Vector4 {
public:
    float v[4];  // 0x0
};

class Matrix4x4 {
public:
    float m[4][4];  // 0x0
};

enum MatrixFormat {
    MF_COLUMN_MAJOR,
    MF_ROW_MAJOR,
};

enum TriangleWinding {
    WINDING_CCW,
    WINDING_CW,
    WINDING_TWO_SIDED,
};

}  // namespace Umbra

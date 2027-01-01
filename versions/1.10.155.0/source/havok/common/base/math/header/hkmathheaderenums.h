#pragma once

struct hkVectorPermutation {
    enum Permutation {
        XYZW = 291,
        WZYX = 0x3210,
        WXYZ = 0x3012,
        ZWXY = 0x2301,
        YZWX = 0x1230,
        XYWZ = 306,
        YXWZ = 0x1032,
        YXZW = 0x1023,
        YZXW = 0x1203,
        YWZX = 0x1320,
        WYZX = 0x3120,
        XZYW = 531,
        XZZW = 547,
        XYYW = 275,
        ZXYW = 0x2013,
        ZYZW = 0x2123,
        XYXY = 257,
        XXYY = 17,
        ZZWW = 0x2233,
        YYXX = 0x1100,
        ZWZW = 0x2323,
        ZWXW = 0x2303,
        ZYXZ = 0x2102,
        ZYZZ = 0x2122,
        XZXZ = 514,
        XZYZ = 530,
        YWYW = 0x1313,
        YXWW = 0x1033,
        YXYX = 0x1010,
        XYWW = 307,
        XYZZ = 290,
        XWYW = 787,
        WZWZ = 0x3232,
        XWZY = 801,
        ZWYW = 0x2313,
        XXZZ = 34,
        YYWW = 0x1133,
        YYZZ = 0x1122,
        YZZZ = 0x1222,
        YZZY = 0x1221,
        ZZXX = 0x2200,
        WWYY = 0x3311,
        WXXW = 0x3003,
        WWZZ = 0x3322,
        WZXY = 0x3201,
        XWYZ = 786,
        XZWY = 561,
        XXXX = 0,
        YYYY = 0x1111,
        ZZZZ = 0x2222,
        WWWW = 0x3333,
        XWWW = 819,
        WXWW = 0x3033,
        WWXW = 0x3303,
        WYWW = 0x3133,
        WWYW = 0x3313,
        WWZW = 0x3323,
        ZWWW = 0x2333,
        WWWZ = 0x3332,
        ZXYZ = 0x2012,
        YZXZ = 0x1202,
        YXXY = 0x1001,
        ZZYY = 0x2211,
        YZZW = 0x1223,
        XYYX = 272,
        WZYW = 0x3213,
        WXYY = 0x3011,
        ZYXW = 0x2103,
        XXYZ = 18,
        YZWW = 0x1233,
        YZXX = 0x1200,
    };
};

struct hkVector4ComparisonMask {
    enum Mask {
        INDEX_W = 3,
        INDEX_Z = 2,
        INDEX_Y = 1,
        INDEX_X = 0,
        MASK_NONE = 0,
        MASK_W = 8,
        MASK_Z = 4,
        MASK_ZW = 12,
        MASK_Y = 2,
        MASK_YW = 10,
        MASK_YZ = 6,
        MASK_YZW = 14,
        MASK_X = 1,
        MASK_XW = 9,
        MASK_XZ = 5,
        MASK_XZW = 13,
        MASK_XY = 3,
        MASK_XYW = 11,
        MASK_XYZ = 7,
        MASK_XYZW = 15,
    };
};

enum hkMathAccuracyMode {
    HK_ACC_FULL,
    HK_ACC_23_BIT,
    HK_ACC_12_BIT,
    HK_ACC_MID = 1,
};

enum hkMathDivByZeroMode {
    HK_DIV_IGNORE,
    HK_DIV_SET_ZERO,
    HK_DIV_SET_ZERO_AND_ONE,
    HK_DIV_SET_MAX,
    HK_DIV_SET_HIGH,
};

enum hkMathNegSqrtMode {
    HK_SQRT_IGNORE,
    HK_SQRT_SET_ZERO,
};

enum hkMathIoMode {
    HK_IO_BYTE_ALIGNED,
    HK_IO_NATIVE_ALIGNED,
    HK_IO_SIMD_ALIGNED,
    HK_IO_NOT_CACHED,
};

enum hkMathRoundingMode {
    HK_ROUND_DEFAULT,
    HK_ROUND_TRUNCATE,
    HK_ROUND_NEAREST,
};

struct hkMxVectorPermutation {
    enum Permutation {
        SHIFT_RIGHT_CYCLIC,
        SHIFT_LEFT_CYCLIC,
        REVERSE,
    };
};

enum hkMathValueType {
    HK_VALUE_SIGNED,
    HK_VALUE_UNSIGNED,
};

enum hkMathSortDir {
    HK_SORT_ASCENDING,
    HK_SORT_DESCENDING,
};

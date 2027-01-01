#pragma once

struct gfsdk_float2 {
    float x;  // 0x0
    float y;  // 0x4
};

struct gfsdk_float3 {
    float x;  // 0x0
    float y;  // 0x4
    float z;  // 0x8
};

struct gfsdk_float4 {
    float x;  // 0x0
    float y;  // 0x4
    float z;  // 0x8
    float w;  // 0xc
};

struct gfsdk_float4x4 {
    float _11;  // 0x0
    float _12;  // 0x4
    float _13;  // 0x8
    float _14;  // 0xc
    float _21;  // 0x10
    float _22;  // 0x14
    float _23;  // 0x18
    float _24;  // 0x1c
    float _31;  // 0x20
    float _32;  // 0x24
    float _33;  // 0x28
    float _34;  // 0x2c
    float _41;  // 0x30
    float _42;  // 0x34
    float _43;  // 0x38
    float _44;  // 0x3c
};

struct gfsdk_new_delete_t {
    void * (*new_)(unsigned __int64);  // 0x0
    void (*delete_)(void *);  // 0x8
};

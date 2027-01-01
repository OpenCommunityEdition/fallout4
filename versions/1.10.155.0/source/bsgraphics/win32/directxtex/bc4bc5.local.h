#pragma once

namespace DirectX {

struct BC4_UNORM {
    float R(unsigned __int64 uOffset) const;
    float DecodeFromIndex(unsigned __int64 uIndex) const;
    unsigned __int64 GetIndex(unsigned __int64 uOffset) const;
    void SetIndex(unsigned __int64 uOffset, unsigned __int64 uIndex);
    unsigned char red_0;  // 0x0
    unsigned char red_1;  // 0x1
    unsigned char indices[6];  // 0x2
    unsigned __int64 data;  // 0x0
};

struct BC4_SNORM {
    float R(unsigned __int64 uOffset) const;
    float DecodeFromIndex(unsigned __int64 uIndex) const;
    unsigned __int64 GetIndex(unsigned __int64 uOffset) const;
    void SetIndex(unsigned __int64 uOffset, unsigned __int64 uIndex);
    signed char red_0;  // 0x0
    signed char red_1;  // 0x1
    unsigned char indices[6];  // 0x2
    unsigned __int64 data;  // 0x0
};

}  // namespace DirectX

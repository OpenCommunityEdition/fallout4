#pragma once
#include <windows.h>
#include "sdk/directx/include/d3d9types.h"

struct _D3DVSHADERCAPS2_0 {
    unsigned long Caps;  // 0x0
    int DynamicFlowControlDepth;  // 0x4
    int NumTemps;  // 0x8
    int StaticFlowControlDepth;  // 0xc
};

struct _D3DPSHADERCAPS2_0 {
    unsigned long Caps;  // 0x0
    int DynamicFlowControlDepth;  // 0x4
    int NumTemps;  // 0x8
    int StaticFlowControlDepth;  // 0xc
    int NumInstructionSlots;  // 0x10
};

struct _D3DOVERLAYCAPS {
    unsigned int Caps;  // 0x0
    unsigned int MaxOverlayDisplayWidth;  // 0x4
    unsigned int MaxOverlayDisplayHeight;  // 0x8
};

struct _D3DCONTENTPROTECTIONCAPS {
    unsigned long Caps;  // 0x0
    _GUID KeyExchangeType;  // 0x4
    unsigned int BufferAlignmentStart;  // 0x14
    unsigned int BlockAlignmentSize;  // 0x18
    unsigned __int64 ProtectedMemorySize;  // 0x20
};

struct _D3DCAPS9 {
    _D3DDEVTYPE DeviceType;  // 0x0
    unsigned int AdapterOrdinal;  // 0x4
    unsigned long Caps;  // 0x8
    unsigned long Caps2;  // 0xc
    unsigned long Caps3;  // 0x10
    unsigned long PresentationIntervals;  // 0x14
    unsigned long CursorCaps;  // 0x18
    unsigned long DevCaps;  // 0x1c
    unsigned long PrimitiveMiscCaps;  // 0x20
    unsigned long RasterCaps;  // 0x24
    unsigned long ZCmpCaps;  // 0x28
    unsigned long SrcBlendCaps;  // 0x2c
    unsigned long DestBlendCaps;  // 0x30
    unsigned long AlphaCmpCaps;  // 0x34
    unsigned long ShadeCaps;  // 0x38
    unsigned long TextureCaps;  // 0x3c
    unsigned long TextureFilterCaps;  // 0x40
    unsigned long CubeTextureFilterCaps;  // 0x44
    unsigned long VolumeTextureFilterCaps;  // 0x48
    unsigned long TextureAddressCaps;  // 0x4c
    unsigned long VolumeTextureAddressCaps;  // 0x50
    unsigned long LineCaps;  // 0x54
    unsigned long MaxTextureWidth;  // 0x58
    unsigned long MaxTextureHeight;  // 0x5c
    unsigned long MaxVolumeExtent;  // 0x60
    unsigned long MaxTextureRepeat;  // 0x64
    unsigned long MaxTextureAspectRatio;  // 0x68
    unsigned long MaxAnisotropy;  // 0x6c
    float MaxVertexW;  // 0x70
    float GuardBandLeft;  // 0x74
    float GuardBandTop;  // 0x78
    float GuardBandRight;  // 0x7c
    float GuardBandBottom;  // 0x80
    float ExtentsAdjust;  // 0x84
    unsigned long StencilCaps;  // 0x88
    unsigned long FVFCaps;  // 0x8c
    unsigned long TextureOpCaps;  // 0x90
    unsigned long MaxTextureBlendStages;  // 0x94
    unsigned long MaxSimultaneousTextures;  // 0x98
    unsigned long VertexProcessingCaps;  // 0x9c
    unsigned long MaxActiveLights;  // 0xa0
    unsigned long MaxUserClipPlanes;  // 0xa4
    unsigned long MaxVertexBlendMatrices;  // 0xa8
    unsigned long MaxVertexBlendMatrixIndex;  // 0xac
    float MaxPointSize;  // 0xb0
    unsigned long MaxPrimitiveCount;  // 0xb4
    unsigned long MaxVertexIndex;  // 0xb8
    unsigned long MaxStreams;  // 0xbc
    unsigned long MaxStreamStride;  // 0xc0
    unsigned long VertexShaderVersion;  // 0xc4
    unsigned long MaxVertexShaderConst;  // 0xc8
    unsigned long PixelShaderVersion;  // 0xcc
    float PixelShader1xMaxValue;  // 0xd0
    unsigned long DevCaps2;  // 0xd4
    float MaxNpatchTessellationLevel;  // 0xd8
    unsigned long Reserved5;  // 0xdc
    unsigned int MasterAdapterOrdinal;  // 0xe0
    unsigned int AdapterOrdinalInGroup;  // 0xe4
    unsigned int NumberOfAdaptersInGroup;  // 0xe8
    unsigned long DeclTypes;  // 0xec
    unsigned long NumSimultaneousRTs;  // 0xf0
    unsigned long StretchRectFilterCaps;  // 0xf4
    _D3DVSHADERCAPS2_0 VS20Caps;  // 0xf8
    _D3DPSHADERCAPS2_0 PS20Caps;  // 0x108
    unsigned long VertexTextureFilterCaps;  // 0x11c
    unsigned long MaxVShaderInstructionsExecuted;  // 0x120
    unsigned long MaxPShaderInstructionsExecuted;  // 0x124
    unsigned long MaxVertexShader30InstructionSlots;  // 0x128
    unsigned long MaxPixelShader30InstructionSlots;  // 0x12c
};

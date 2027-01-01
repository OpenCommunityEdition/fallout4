#pragma once
#include <windows.h>
#include <objidl.h>
#include "sdk/directx/include/d3d9types.h"

struct D3DXMATRIX;
struct D3DXVECTOR2;
struct D3DXVECTOR3;
struct ID3DXSprite;
struct IDirect3DCubeTexture9;
struct IDirect3DDevice9;
struct IDirect3DSurface9;
struct IDirect3DTexture9;
struct _D3DVIEWPORT9;
struct _D3DXFONT_DESCA;
struct _D3DXFONT_DESCW;
struct _D3DXRTE_DESC;
struct _D3DXRTS_DESC;

struct ID3DXBuffer : public IUnknown {
    virtual void * GetBufferPointer() = 0;
    virtual unsigned long GetBufferSize() = 0;
    virtual long QueryInterface(const _GUID &, void **) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};

struct ID3DXSprite : public IUnknown {
    virtual long GetDevice(IDirect3DDevice9 **) = 0;
    virtual long GetTransform(D3DXMATRIX *) = 0;
    virtual long SetTransform(const D3DXMATRIX *) = 0;
    virtual long SetWorldViewRH(const D3DXMATRIX *, const D3DXMATRIX *) = 0;
    virtual long SetWorldViewLH(const D3DXMATRIX *, const D3DXMATRIX *) = 0;
    virtual long Begin(unsigned long) = 0;
    virtual long Draw(IDirect3DTexture9 *, const tagRECT *, const D3DXVECTOR3 *, const D3DXVECTOR3 *, unsigned long) = 0;
    virtual long Flush() = 0;
    virtual long End() = 0;
    virtual long OnLostDevice() = 0;
    virtual long OnResetDevice() = 0;
    virtual long QueryInterface(const _GUID &, void **) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};

struct _D3DXFONT_DESCA {
    int Height;  // 0x0
    unsigned int Width;  // 0x4
    unsigned int Weight;  // 0x8
    unsigned int MipLevels;  // 0xc
    int Italic;  // 0x10
    unsigned char CharSet;  // 0x14
    unsigned char OutputPrecision;  // 0x15
    unsigned char Quality;  // 0x16
    unsigned char PitchAndFamily;  // 0x17
    char FaceName[32];  // 0x18
};

struct _D3DXFONT_DESCW {
    int Height;  // 0x0
    unsigned int Width;  // 0x4
    unsigned int Weight;  // 0x8
    unsigned int MipLevels;  // 0xc
    int Italic;  // 0x10
    unsigned char CharSet;  // 0x14
    unsigned char OutputPrecision;  // 0x15
    unsigned char Quality;  // 0x16
    unsigned char PitchAndFamily;  // 0x17
    wchar_t FaceName[32];  // 0x18
};

struct ID3DXFont : public IUnknown {
    virtual long GetDevice(IDirect3DDevice9 **) = 0;
    virtual long GetDescA(_D3DXFONT_DESCA *) = 0;
    virtual long GetDescW(_D3DXFONT_DESCW *) = 0;
    virtual int GetTextMetricsA(tagTEXTMETRICA *) = 0;
    virtual int GetTextMetricsW(tagTEXTMETRICW *) = 0;
    virtual HDC__ * GetDC() = 0;
    virtual long GetGlyphData(unsigned int, IDirect3DTexture9 **, tagRECT *, tagPOINT *) = 0;
    virtual long PreloadCharacters(unsigned int, unsigned int) = 0;
    virtual long PreloadGlyphs(unsigned int, unsigned int) = 0;
    virtual long PreloadTextA(const char *, int) = 0;
    virtual long PreloadTextW(const wchar_t *, int) = 0;
    virtual int DrawTextA(ID3DXSprite *, const char *, int, tagRECT *, unsigned long, unsigned long) = 0;
    virtual int DrawTextW(ID3DXSprite *, const wchar_t *, int, tagRECT *, unsigned long, unsigned long) = 0;
    virtual long OnLostDevice() = 0;
    virtual long OnResetDevice() = 0;
    virtual long QueryInterface(const _GUID &, void **) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
    long GetDesc(_D3DXFONT_DESCA *);
    long PreloadText(const char *, int);
};

struct _D3DXRTS_DESC {
    unsigned int Width;  // 0x0
    unsigned int Height;  // 0x4
    _D3DFORMAT Format;  // 0x8
    int DepthStencil;  // 0xc
    _D3DFORMAT DepthStencilFormat;  // 0x10
};

struct ID3DXRenderToSurface : public IUnknown {
    virtual long GetDevice(IDirect3DDevice9 **) = 0;
    virtual long GetDesc(_D3DXRTS_DESC *) = 0;
    virtual long BeginScene(IDirect3DSurface9 *, const _D3DVIEWPORT9 *) = 0;
    virtual long EndScene(unsigned long) = 0;
    virtual long OnLostDevice() = 0;
    virtual long OnResetDevice() = 0;
    virtual long QueryInterface(const _GUID &, void **) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};

struct _D3DXRTE_DESC {
    unsigned int Size;  // 0x0
    unsigned int MipLevels;  // 0x4
    _D3DFORMAT Format;  // 0x8
    int DepthStencil;  // 0xc
    _D3DFORMAT DepthStencilFormat;  // 0x10
};

struct ID3DXRenderToEnvMap : public IUnknown {
    virtual long GetDevice(IDirect3DDevice9 **) = 0;
    virtual long GetDesc(_D3DXRTE_DESC *) = 0;
    virtual long BeginCube(IDirect3DCubeTexture9 *) = 0;
    virtual long BeginSphere(IDirect3DTexture9 *) = 0;
    virtual long BeginHemisphere(IDirect3DTexture9 *, IDirect3DTexture9 *) = 0;
    virtual long BeginParabolic(IDirect3DTexture9 *, IDirect3DTexture9 *) = 0;
    virtual long Face(_D3DCUBEMAP_FACES, unsigned long) = 0;
    virtual long End(unsigned long) = 0;
    virtual long OnLostDevice() = 0;
    virtual long OnResetDevice() = 0;
    virtual long QueryInterface(const _GUID &, void **) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};

struct ID3DXLine : public IUnknown {
    virtual long GetDevice(IDirect3DDevice9 **) = 0;
    virtual long Begin() = 0;
    virtual long Draw(const D3DXVECTOR2 *, unsigned long, unsigned long) = 0;
    virtual long DrawTransform(const D3DXVECTOR3 *, unsigned long, const D3DXMATRIX *, unsigned long) = 0;
    virtual long SetPattern(unsigned long) = 0;
    virtual unsigned long GetPattern() = 0;
    virtual long SetPatternScale(float) = 0;
    virtual float GetPatternScale() = 0;
    virtual long SetWidth(float) = 0;
    virtual float GetWidth() = 0;
    virtual long SetAntialias(int) = 0;
    virtual int GetAntialias() = 0;
    virtual long SetGLLines(int) = 0;
    virtual int GetGLLines() = 0;
    virtual long End() = 0;
    virtual long OnLostDevice() = 0;
    virtual long OnResetDevice() = 0;
    virtual long QueryInterface(const _GUID &, void **) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};

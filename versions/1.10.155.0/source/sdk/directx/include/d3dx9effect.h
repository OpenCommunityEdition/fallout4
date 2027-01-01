#pragma once
#include <windows.h>
#include <objidl.h>
#include "sdk/directx/include/d3d9types.h"
#include "sdk/directx/include/d3dx9shader.h"

struct D3DXMATRIX;
struct D3DXVECTOR4;
struct ID3DXBuffer;
struct ID3DXConstantTable;
struct ID3DXEffect;
struct ID3DXEffectPool;
struct ID3DXEffectStateManager;
struct IDirect3DBaseTexture9;
struct IDirect3DDevice9;
struct IDirect3DPixelShader9;
struct IDirect3DVertexShader9;
struct _D3DLIGHT9;
struct _D3DMATERIAL9;
struct _D3DMATRIX;
struct _D3DXEFFECT_DESC;
struct _D3DXFUNCTION_DESC;
struct _D3DXPARAMETER_DESC;
struct _D3DXPASS_DESC;
struct _D3DXTECHNIQUE_DESC;

struct _D3DXEFFECT_DESC {
    const char * Creator;  // 0x0
    unsigned int Parameters;  // 0x8
    unsigned int Techniques;  // 0xc
    unsigned int Functions;  // 0x10
};

struct _D3DXPARAMETER_DESC {
    const char * Name;  // 0x0
    const char * Semantic;  // 0x8
    _D3DXPARAMETER_CLASS Class;  // 0x10
    _D3DXPARAMETER_TYPE Type;  // 0x14
    unsigned int Rows;  // 0x18
    unsigned int Columns;  // 0x1c
    unsigned int Elements;  // 0x20
    unsigned int Annotations;  // 0x24
    unsigned int StructMembers;  // 0x28
    unsigned long Flags;  // 0x2c
    unsigned int Bytes;  // 0x30
};

struct _D3DXTECHNIQUE_DESC {
    const char * Name;  // 0x0
    unsigned int Passes;  // 0x8
    unsigned int Annotations;  // 0xc
};

struct _D3DXPASS_DESC {
    const char * Name;  // 0x0
    unsigned int Annotations;  // 0x8
    const unsigned long * pVertexShaderFunction;  // 0x10
    const unsigned long * pPixelShaderFunction;  // 0x18
};

struct _D3DXFUNCTION_DESC {
    const char * Name;  // 0x0
    unsigned int Annotations;  // 0x8
};

struct ID3DXEffectPool : public IUnknown {
    virtual long QueryInterface(const _GUID &, void **) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};

struct ID3DXBaseEffect : public IUnknown {
    virtual long GetDesc(_D3DXEFFECT_DESC *) = 0;
    virtual long GetParameterDesc(const char *, _D3DXPARAMETER_DESC *) = 0;
    virtual long GetTechniqueDesc(const char *, _D3DXTECHNIQUE_DESC *) = 0;
    virtual long GetPassDesc(const char *, _D3DXPASS_DESC *) = 0;
    virtual long GetFunctionDesc(const char *, _D3DXFUNCTION_DESC *) = 0;
    virtual const char * GetParameter(const char *, unsigned int) = 0;
    virtual const char * GetParameterByName(const char *, const char *) = 0;
    virtual const char * GetParameterBySemantic(const char *, const char *) = 0;
    virtual const char * GetParameterElement(const char *, unsigned int) = 0;
    virtual const char * GetTechnique(unsigned int) = 0;
    virtual const char * GetTechniqueByName(const char *) = 0;
    virtual const char * GetPass(const char *, unsigned int) = 0;
    virtual const char * GetPassByName(const char *, const char *) = 0;
    virtual const char * GetFunction(unsigned int) = 0;
    virtual const char * GetFunctionByName(const char *) = 0;
    virtual const char * GetAnnotation(const char *, unsigned int) = 0;
    virtual const char * GetAnnotationByName(const char *, const char *) = 0;
    virtual long SetValue(const char *, const void *, unsigned int) = 0;
    virtual long GetValue(const char *, void *, unsigned int) = 0;
    virtual long SetBool(const char *, int) = 0;
    virtual long GetBool(const char *, int *) = 0;
    virtual long SetBoolArray(const char *, const int *, unsigned int) = 0;
    virtual long GetBoolArray(const char *, int *, unsigned int) = 0;
    virtual long SetInt(const char *, int) = 0;
    virtual long GetInt(const char *, int *) = 0;
    virtual long SetIntArray(const char *, const int *, unsigned int) = 0;
    virtual long GetIntArray(const char *, int *, unsigned int) = 0;
    virtual long SetFloat(const char *, float) = 0;
    virtual long GetFloat(const char *, float *) = 0;
    virtual long SetFloatArray(const char *, const float *, unsigned int) = 0;
    virtual long GetFloatArray(const char *, float *, unsigned int) = 0;
    virtual long SetVector(const char *, const D3DXVECTOR4 *) = 0;
    virtual long GetVector(const char *, D3DXVECTOR4 *) = 0;
    virtual long SetVectorArray(const char *, const D3DXVECTOR4 *, unsigned int) = 0;
    virtual long GetVectorArray(const char *, D3DXVECTOR4 *, unsigned int) = 0;
    virtual long SetMatrix(const char *, const D3DXMATRIX *) = 0;
    virtual long GetMatrix(const char *, D3DXMATRIX *) = 0;
    virtual long SetMatrixArray(const char *, const D3DXMATRIX *, unsigned int) = 0;
    virtual long GetMatrixArray(const char *, D3DXMATRIX *, unsigned int) = 0;
    virtual long SetMatrixPointerArray(const char *, const D3DXMATRIX **, unsigned int) = 0;
    virtual long GetMatrixPointerArray(const char *, D3DXMATRIX **, unsigned int) = 0;
    virtual long SetMatrixTranspose(const char *, const D3DXMATRIX *) = 0;
    virtual long GetMatrixTranspose(const char *, D3DXMATRIX *) = 0;
    virtual long SetMatrixTransposeArray(const char *, const D3DXMATRIX *, unsigned int) = 0;
    virtual long GetMatrixTransposeArray(const char *, D3DXMATRIX *, unsigned int) = 0;
    virtual long SetMatrixTransposePointerArray(const char *, const D3DXMATRIX **, unsigned int) = 0;
    virtual long GetMatrixTransposePointerArray(const char *, D3DXMATRIX **, unsigned int) = 0;
    virtual long SetString(const char *, const char *) = 0;
    virtual long GetString(const char *, const char **) = 0;
    virtual long SetTexture(const char *, IDirect3DBaseTexture9 *) = 0;
    virtual long GetTexture(const char *, IDirect3DBaseTexture9 **) = 0;
    virtual long GetPixelShader(const char *, IDirect3DPixelShader9 **) = 0;
    virtual long GetVertexShader(const char *, IDirect3DVertexShader9 **) = 0;
    virtual long SetArrayRange(const char *, unsigned int, unsigned int) = 0;
    virtual long QueryInterface(const _GUID &, void **) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};

struct ID3DXEffectStateManager : public IUnknown {
    virtual long SetTransform(_D3DTRANSFORMSTATETYPE, const _D3DMATRIX *) = 0;
    virtual long SetMaterial(const _D3DMATERIAL9 *) = 0;
    virtual long SetLight(unsigned long, const _D3DLIGHT9 *) = 0;
    virtual long LightEnable(unsigned long, int) = 0;
    virtual long SetRenderState(_D3DRENDERSTATETYPE, unsigned long) = 0;
    virtual long SetTexture(unsigned long, IDirect3DBaseTexture9 *) = 0;
    virtual long SetTextureStageState(unsigned long, _D3DTEXTURESTAGESTATETYPE, unsigned long) = 0;
    virtual long SetSamplerState(unsigned long, _D3DSAMPLERSTATETYPE, unsigned long) = 0;
    virtual long SetNPatchMode(float) = 0;
    virtual long SetFVF(unsigned long) = 0;
    virtual long SetVertexShader(IDirect3DVertexShader9 *) = 0;
    virtual long SetVertexShaderConstantF(unsigned int, const float *, unsigned int) = 0;
    virtual long SetVertexShaderConstantI(unsigned int, const int *, unsigned int) = 0;
    virtual long SetVertexShaderConstantB(unsigned int, const int *, unsigned int) = 0;
    virtual long SetPixelShader(IDirect3DPixelShader9 *) = 0;
    virtual long SetPixelShaderConstantF(unsigned int, const float *, unsigned int) = 0;
    virtual long SetPixelShaderConstantI(unsigned int, const int *, unsigned int) = 0;
    virtual long SetPixelShaderConstantB(unsigned int, const int *, unsigned int) = 0;
    virtual long QueryInterface(const _GUID &, void **) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};

struct ID3DXEffect : public ID3DXBaseEffect {
    virtual long GetPool(ID3DXEffectPool **) = 0;
    virtual long SetTechnique(const char *) = 0;
    virtual const char * GetCurrentTechnique() = 0;
    virtual long ValidateTechnique(const char *) = 0;
    virtual long FindNextValidTechnique(const char *, const char **) = 0;
    virtual int IsParameterUsed(const char *, const char *) = 0;
    virtual long Begin(unsigned int *, unsigned long) = 0;
    virtual long BeginPass(unsigned int) = 0;
    virtual long CommitChanges() = 0;
    virtual long EndPass() = 0;
    virtual long End() = 0;
    virtual long GetDevice(IDirect3DDevice9 **) = 0;
    virtual long OnLostDevice() = 0;
    virtual long OnResetDevice() = 0;
    virtual long SetStateManager(ID3DXEffectStateManager *) = 0;
    virtual long GetStateManager(ID3DXEffectStateManager **) = 0;
    virtual long BeginParameterBlock() = 0;
    virtual const char * EndParameterBlock() = 0;
    virtual long ApplyParameterBlock(const char *) = 0;
    virtual long DeleteParameterBlock(const char *) = 0;
    virtual long CloneEffect(IDirect3DDevice9 *, ID3DXEffect **) = 0;
    virtual long SetRawValue(const char *, const void *, unsigned int, unsigned int) = 0;
    virtual long QueryInterface(const _GUID &, void **) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
    virtual long GetDesc(_D3DXEFFECT_DESC *) = 0;
    virtual long GetParameterDesc(const char *, _D3DXPARAMETER_DESC *) = 0;
    virtual long GetTechniqueDesc(const char *, _D3DXTECHNIQUE_DESC *) = 0;
    virtual long GetPassDesc(const char *, _D3DXPASS_DESC *) = 0;
    virtual long GetFunctionDesc(const char *, _D3DXFUNCTION_DESC *) = 0;
    virtual const char * GetParameter(const char *, unsigned int) = 0;
    virtual const char * GetParameterByName(const char *, const char *) = 0;
    virtual const char * GetParameterBySemantic(const char *, const char *) = 0;
    virtual const char * GetParameterElement(const char *, unsigned int) = 0;
    virtual const char * GetTechnique(unsigned int) = 0;
    virtual const char * GetTechniqueByName(const char *) = 0;
    virtual const char * GetPass(const char *, unsigned int) = 0;
    virtual const char * GetPassByName(const char *, const char *) = 0;
    virtual const char * GetFunction(unsigned int) = 0;
    virtual const char * GetFunctionByName(const char *) = 0;
    virtual const char * GetAnnotation(const char *, unsigned int) = 0;
    virtual const char * GetAnnotationByName(const char *, const char *) = 0;
    virtual long SetValue(const char *, const void *, unsigned int) = 0;
    virtual long GetValue(const char *, void *, unsigned int) = 0;
    virtual long SetBool(const char *, int) = 0;
    virtual long GetBool(const char *, int *) = 0;
    virtual long SetBoolArray(const char *, const int *, unsigned int) = 0;
    virtual long GetBoolArray(const char *, int *, unsigned int) = 0;
    virtual long SetInt(const char *, int) = 0;
    virtual long GetInt(const char *, int *) = 0;
    virtual long SetIntArray(const char *, const int *, unsigned int) = 0;
    virtual long GetIntArray(const char *, int *, unsigned int) = 0;
    virtual long SetFloat(const char *, float) = 0;
    virtual long GetFloat(const char *, float *) = 0;
    virtual long SetFloatArray(const char *, const float *, unsigned int) = 0;
    virtual long GetFloatArray(const char *, float *, unsigned int) = 0;
    virtual long SetVector(const char *, const D3DXVECTOR4 *) = 0;
    virtual long GetVector(const char *, D3DXVECTOR4 *) = 0;
    virtual long SetVectorArray(const char *, const D3DXVECTOR4 *, unsigned int) = 0;
    virtual long GetVectorArray(const char *, D3DXVECTOR4 *, unsigned int) = 0;
    virtual long SetMatrix(const char *, const D3DXMATRIX *) = 0;
    virtual long GetMatrix(const char *, D3DXMATRIX *) = 0;
    virtual long SetMatrixArray(const char *, const D3DXMATRIX *, unsigned int) = 0;
    virtual long GetMatrixArray(const char *, D3DXMATRIX *, unsigned int) = 0;
    virtual long SetMatrixPointerArray(const char *, const D3DXMATRIX **, unsigned int) = 0;
    virtual long GetMatrixPointerArray(const char *, D3DXMATRIX **, unsigned int) = 0;
    virtual long SetMatrixTranspose(const char *, const D3DXMATRIX *) = 0;
    virtual long GetMatrixTranspose(const char *, D3DXMATRIX *) = 0;
    virtual long SetMatrixTransposeArray(const char *, const D3DXMATRIX *, unsigned int) = 0;
    virtual long GetMatrixTransposeArray(const char *, D3DXMATRIX *, unsigned int) = 0;
    virtual long SetMatrixTransposePointerArray(const char *, const D3DXMATRIX **, unsigned int) = 0;
    virtual long GetMatrixTransposePointerArray(const char *, D3DXMATRIX **, unsigned int) = 0;
    virtual long SetString(const char *, const char *) = 0;
    virtual long GetString(const char *, const char **) = 0;
    virtual long SetTexture(const char *, IDirect3DBaseTexture9 *) = 0;
    virtual long GetTexture(const char *, IDirect3DBaseTexture9 **) = 0;
    virtual long GetPixelShader(const char *, IDirect3DPixelShader9 **) = 0;
    virtual long GetVertexShader(const char *, IDirect3DVertexShader9 **) = 0;
    virtual long SetArrayRange(const char *, unsigned int, unsigned int) = 0;
};

struct ID3DXEffectCompiler : public ID3DXBaseEffect {
    virtual long SetLiteral(const char *, int) = 0;
    virtual long GetLiteral(const char *, int *) = 0;
    virtual long CompileEffect(unsigned long, ID3DXBuffer **, ID3DXBuffer **) = 0;
    virtual long CompileShader(const char *, const char *, unsigned long, ID3DXBuffer **, ID3DXBuffer **, ID3DXConstantTable **) = 0;
    virtual long QueryInterface(const _GUID &, void **) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
    virtual long GetDesc(_D3DXEFFECT_DESC *) = 0;
    virtual long GetParameterDesc(const char *, _D3DXPARAMETER_DESC *) = 0;
    virtual long GetTechniqueDesc(const char *, _D3DXTECHNIQUE_DESC *) = 0;
    virtual long GetPassDesc(const char *, _D3DXPASS_DESC *) = 0;
    virtual long GetFunctionDesc(const char *, _D3DXFUNCTION_DESC *) = 0;
    virtual const char * GetParameter(const char *, unsigned int) = 0;
    virtual const char * GetParameterByName(const char *, const char *) = 0;
    virtual const char * GetParameterBySemantic(const char *, const char *) = 0;
    virtual const char * GetParameterElement(const char *, unsigned int) = 0;
    virtual const char * GetTechnique(unsigned int) = 0;
    virtual const char * GetTechniqueByName(const char *) = 0;
    virtual const char * GetPass(const char *, unsigned int) = 0;
    virtual const char * GetPassByName(const char *, const char *) = 0;
    virtual const char * GetFunction(unsigned int) = 0;
    virtual const char * GetFunctionByName(const char *) = 0;
    virtual const char * GetAnnotation(const char *, unsigned int) = 0;
    virtual const char * GetAnnotationByName(const char *, const char *) = 0;
    virtual long SetValue(const char *, const void *, unsigned int) = 0;
    virtual long GetValue(const char *, void *, unsigned int) = 0;
    virtual long SetBool(const char *, int) = 0;
    virtual long GetBool(const char *, int *) = 0;
    virtual long SetBoolArray(const char *, const int *, unsigned int) = 0;
    virtual long GetBoolArray(const char *, int *, unsigned int) = 0;
    virtual long SetInt(const char *, int) = 0;
    virtual long GetInt(const char *, int *) = 0;
    virtual long SetIntArray(const char *, const int *, unsigned int) = 0;
    virtual long GetIntArray(const char *, int *, unsigned int) = 0;
    virtual long SetFloat(const char *, float) = 0;
    virtual long GetFloat(const char *, float *) = 0;
    virtual long SetFloatArray(const char *, const float *, unsigned int) = 0;
    virtual long GetFloatArray(const char *, float *, unsigned int) = 0;
    virtual long SetVector(const char *, const D3DXVECTOR4 *) = 0;
    virtual long GetVector(const char *, D3DXVECTOR4 *) = 0;
    virtual long SetVectorArray(const char *, const D3DXVECTOR4 *, unsigned int) = 0;
    virtual long GetVectorArray(const char *, D3DXVECTOR4 *, unsigned int) = 0;
    virtual long SetMatrix(const char *, const D3DXMATRIX *) = 0;
    virtual long GetMatrix(const char *, D3DXMATRIX *) = 0;
    virtual long SetMatrixArray(const char *, const D3DXMATRIX *, unsigned int) = 0;
    virtual long GetMatrixArray(const char *, D3DXMATRIX *, unsigned int) = 0;
    virtual long SetMatrixPointerArray(const char *, const D3DXMATRIX **, unsigned int) = 0;
    virtual long GetMatrixPointerArray(const char *, D3DXMATRIX **, unsigned int) = 0;
    virtual long SetMatrixTranspose(const char *, const D3DXMATRIX *) = 0;
    virtual long GetMatrixTranspose(const char *, D3DXMATRIX *) = 0;
    virtual long SetMatrixTransposeArray(const char *, const D3DXMATRIX *, unsigned int) = 0;
    virtual long GetMatrixTransposeArray(const char *, D3DXMATRIX *, unsigned int) = 0;
    virtual long SetMatrixTransposePointerArray(const char *, const D3DXMATRIX **, unsigned int) = 0;
    virtual long GetMatrixTransposePointerArray(const char *, D3DXMATRIX **, unsigned int) = 0;
    virtual long SetString(const char *, const char *) = 0;
    virtual long GetString(const char *, const char **) = 0;
    virtual long SetTexture(const char *, IDirect3DBaseTexture9 *) = 0;
    virtual long GetTexture(const char *, IDirect3DBaseTexture9 **) = 0;
    virtual long GetPixelShader(const char *, IDirect3DPixelShader9 **) = 0;
    virtual long GetVertexShader(const char *, IDirect3DVertexShader9 **) = 0;
    virtual long SetArrayRange(const char *, unsigned int, unsigned int) = 0;
};

#pragma once
#include <windows.h>
#include <objidl.h>

struct D3DXMATRIX;
struct D3DXVECTOR4;
struct ID3DXBuffer;
struct IDirect3DDevice9;
struct _D3DXCONSTANTTABLE_DESC;
struct _D3DXCONSTANT_DESC;

struct _D3DXMACRO {
    const char * Name;  // 0x0
    const char * Definition;  // 0x8
};

struct _D3DXSEMANTIC {
    unsigned int Usage;  // 0x0
    unsigned int UsageIndex;  // 0x4
};

enum _D3DXREGISTER_SET {
    D3DXRS_BOOL,
    D3DXRS_INT4,
    D3DXRS_FLOAT4,
    D3DXRS_SAMPLER,
    D3DXRS_FORCE_DWORD = 0x7fffffff,
};

enum _D3DXPARAMETER_CLASS {
    D3DXPC_SCALAR,
    D3DXPC_VECTOR,
    D3DXPC_MATRIX_ROWS,
    D3DXPC_MATRIX_COLUMNS,
    D3DXPC_OBJECT,
    D3DXPC_STRUCT,
    D3DXPC_FORCE_DWORD = 0x7fffffff,
};

enum _D3DXPARAMETER_TYPE {
    D3DXPT_VOID,
    D3DXPT_BOOL,
    D3DXPT_INT,
    D3DXPT_FLOAT,
    D3DXPT_STRING,
    D3DXPT_TEXTURE,
    D3DXPT_TEXTURE1D,
    D3DXPT_TEXTURE2D,
    D3DXPT_TEXTURE3D,
    D3DXPT_TEXTURECUBE,
    D3DXPT_SAMPLER,
    D3DXPT_SAMPLER1D,
    D3DXPT_SAMPLER2D,
    D3DXPT_SAMPLER3D,
    D3DXPT_SAMPLERCUBE,
    D3DXPT_PIXELSHADER,
    D3DXPT_VERTEXSHADER,
    D3DXPT_PIXELFRAGMENT,
    D3DXPT_VERTEXFRAGMENT,
    D3DXPT_UNSUPPORTED,
    D3DXPT_FORCE_DWORD = 0x7fffffff,
};

struct _D3DXCONSTANTTABLE_DESC {
    const char * Creator;  // 0x0
    unsigned long Version;  // 0x8
    unsigned int Constants;  // 0xc
};

struct _D3DXCONSTANT_DESC {
    const char * Name;  // 0x0
    _D3DXREGISTER_SET RegisterSet;  // 0x8
    unsigned int RegisterIndex;  // 0xc
    unsigned int RegisterCount;  // 0x10
    _D3DXPARAMETER_CLASS Class;  // 0x14
    _D3DXPARAMETER_TYPE Type;  // 0x18
    unsigned int Rows;  // 0x1c
    unsigned int Columns;  // 0x20
    unsigned int Elements;  // 0x24
    unsigned int StructMembers;  // 0x28
    unsigned int Bytes;  // 0x2c
    const void * DefaultValue;  // 0x30
};

struct ID3DXConstantTable : public IUnknown {
    virtual void * GetBufferPointer() = 0;
    virtual unsigned long GetBufferSize() = 0;
    virtual long GetDesc(_D3DXCONSTANTTABLE_DESC *) = 0;
    virtual long GetConstantDesc(const char *, _D3DXCONSTANT_DESC *, unsigned int *) = 0;
    virtual unsigned int GetSamplerIndex(const char *) = 0;
    virtual const char * GetConstant(const char *, unsigned int) = 0;
    virtual const char * GetConstantByName(const char *, const char *) = 0;
    virtual const char * GetConstantElement(const char *, unsigned int) = 0;
    virtual long SetDefaults(IDirect3DDevice9 *) = 0;
    virtual long SetValue(IDirect3DDevice9 *, const char *, const void *, unsigned int) = 0;
    virtual long SetBool(IDirect3DDevice9 *, const char *, int) = 0;
    virtual long SetBoolArray(IDirect3DDevice9 *, const char *, const int *, unsigned int) = 0;
    virtual long SetInt(IDirect3DDevice9 *, const char *, int) = 0;
    virtual long SetIntArray(IDirect3DDevice9 *, const char *, const int *, unsigned int) = 0;
    virtual long SetFloat(IDirect3DDevice9 *, const char *, float) = 0;
    virtual long SetFloatArray(IDirect3DDevice9 *, const char *, const float *, unsigned int) = 0;
    virtual long SetVector(IDirect3DDevice9 *, const char *, const D3DXVECTOR4 *) = 0;
    virtual long SetVectorArray(IDirect3DDevice9 *, const char *, const D3DXVECTOR4 *, unsigned int) = 0;
    virtual long SetMatrix(IDirect3DDevice9 *, const char *, const D3DXMATRIX *) = 0;
    virtual long SetMatrixArray(IDirect3DDevice9 *, const char *, const D3DXMATRIX *, unsigned int) = 0;
    virtual long SetMatrixPointerArray(IDirect3DDevice9 *, const char *, const D3DXMATRIX **, unsigned int) = 0;
    virtual long SetMatrixTranspose(IDirect3DDevice9 *, const char *, const D3DXMATRIX *) = 0;
    virtual long SetMatrixTransposeArray(IDirect3DDevice9 *, const char *, const D3DXMATRIX *, unsigned int) = 0;
    virtual long SetMatrixTransposePointerArray(IDirect3DDevice9 *, const char *, const D3DXMATRIX **, unsigned int) = 0;
    virtual long QueryInterface(const _GUID &, void **) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};

struct ID3DXTextureShader : public IUnknown {
    virtual long GetFunction(ID3DXBuffer **) = 0;
    virtual long GetConstantBuffer(ID3DXBuffer **) = 0;
    virtual long GetDesc(_D3DXCONSTANTTABLE_DESC *) = 0;
    virtual long GetConstantDesc(const char *, _D3DXCONSTANT_DESC *, unsigned int *) = 0;
    virtual const char * GetConstant(const char *, unsigned int) = 0;
    virtual const char * GetConstantByName(const char *, const char *) = 0;
    virtual const char * GetConstantElement(const char *, unsigned int) = 0;
    virtual long SetDefaults() = 0;
    virtual long SetValue(const char *, const void *, unsigned int) = 0;
    virtual long SetBool(const char *, int) = 0;
    virtual long SetBoolArray(const char *, const int *, unsigned int) = 0;
    virtual long SetInt(const char *, int) = 0;
    virtual long SetIntArray(const char *, const int *, unsigned int) = 0;
    virtual long SetFloat(const char *, float) = 0;
    virtual long SetFloatArray(const char *, const float *, unsigned int) = 0;
    virtual long SetVector(const char *, const D3DXVECTOR4 *) = 0;
    virtual long SetVectorArray(const char *, const D3DXVECTOR4 *, unsigned int) = 0;
    virtual long SetMatrix(const char *, const D3DXMATRIX *) = 0;
    virtual long SetMatrixArray(const char *, const D3DXMATRIX *, unsigned int) = 0;
    virtual long SetMatrixPointerArray(const char *, const D3DXMATRIX **, unsigned int) = 0;
    virtual long SetMatrixTranspose(const char *, const D3DXMATRIX *) = 0;
    virtual long SetMatrixTransposeArray(const char *, const D3DXMATRIX *, unsigned int) = 0;
    virtual long SetMatrixTransposePointerArray(const char *, const D3DXMATRIX **, unsigned int) = 0;
    virtual long QueryInterface(const _GUID &, void **) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};

enum _D3DXINCLUDE_TYPE {
    D3DXINC_LOCAL,
    D3DXINC_SYSTEM,
    D3DXINC_FORCE_DWORD = 0x7fffffff,
};

struct ID3DXInclude {
    virtual long Open(_D3DXINCLUDE_TYPE, const char *, const void *, const void **, unsigned int *) = 0;
    virtual long Close(const void *) = 0;
};

struct _D3DXSHADER_CONSTANTTABLE {
    unsigned long Size;  // 0x0
    unsigned long Creator;  // 0x4
    unsigned long Version;  // 0x8
    unsigned long Constants;  // 0xc
    unsigned long ConstantInfo;  // 0x10
    unsigned long Flags;  // 0x14
    unsigned long Target;  // 0x18
};

struct _D3DXSHADER_CONSTANTINFO {
    unsigned long Name;  // 0x0
    unsigned short RegisterSet;  // 0x4
    unsigned short RegisterIndex;  // 0x6
    unsigned short RegisterCount;  // 0x8
    unsigned short Reserved;  // 0xa
    unsigned long TypeInfo;  // 0xc
    unsigned long DefaultValue;  // 0x10
};

struct _D3DXSHADER_TYPEINFO {
    unsigned short Class;  // 0x0
    unsigned short Type;  // 0x2
    unsigned short Rows;  // 0x4
    unsigned short Columns;  // 0x6
    unsigned short Elements;  // 0x8
    unsigned short StructMembers;  // 0xa
    unsigned long StructMemberInfo;  // 0xc
};

struct _D3DXSHADER_STRUCTMEMBERINFO {
    unsigned long Name;  // 0x0
    unsigned long TypeInfo;  // 0x4
};

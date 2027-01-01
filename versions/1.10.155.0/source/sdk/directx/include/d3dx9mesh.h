#pragma once
#include <windows.h>
#include <objidl.h>
#include "sdk/directx/include/d3d9types.h"

struct D3DXCOLOR;
struct D3DXMATRIX;
struct D3DXVECTOR2;
struct D3DXVECTOR3;
struct D3DXVECTOR4;
struct ID3DXBuffer;
struct ID3DXMesh;
struct ID3DXPMesh;
struct ID3DXPRTBuffer;
struct ID3DXPatchMesh;
struct ID3DXSkinInfo;
struct ID3DXTextureGutterHelper;
struct IDirect3DBaseTexture9;
struct IDirect3DDevice9;
struct IDirect3DIndexBuffer9;
struct IDirect3DTexture9;
struct IDirect3DVertexBuffer9;
struct _D3DVERTEXELEMENT9;
struct _D3DXATTRIBUTERANGE;
struct _D3DXATTRIBUTEWEIGHTS;
struct _D3DXEFFECTDEFAULT;
struct _D3DXEFFECTINSTANCE;
struct _D3DXMATERIAL;
struct _D3DXPATCHINFO;
struct _D3DXSHMATERIAL;

enum _D3DXPATCHMESHTYPE {
    D3DXPATCHMESH_RECT = 1,
    D3DXPATCHMESH_TRI,
    D3DXPATCHMESH_NPATCH,
    D3DXPATCHMESH_FORCE_DWORD = 0x7fffffff,
};

enum _D3DXMESH {
    D3DXMESH_32BIT = 1,
    D3DXMESH_DONOTCLIP,
    D3DXMESH_POINTS = 4,
    D3DXMESH_RTPATCHES = 8,
    D3DXMESH_NPATCHES = 0x4000,
    D3DXMESH_VB_SYSTEMMEM = 16,
    D3DXMESH_VB_MANAGED = 32,
    D3DXMESH_VB_WRITEONLY = 64,
    D3DXMESH_VB_DYNAMIC = 128,
    D3DXMESH_VB_SOFTWAREPROCESSING = 0x8000,
    D3DXMESH_IB_SYSTEMMEM = 256,
    D3DXMESH_IB_MANAGED = 512,
    D3DXMESH_IB_WRITEONLY = 0x400,
    D3DXMESH_IB_DYNAMIC = 0x800,
    D3DXMESH_IB_SOFTWAREPROCESSING = 0x10000,
    D3DXMESH_VB_SHARE = 0x1000,
    D3DXMESH_USEHWONLY = 0x2000,
    D3DXMESH_SYSTEMMEM = 272,
    D3DXMESH_MANAGED = 544,
    D3DXMESH_WRITEONLY = 0x440,
    D3DXMESH_DYNAMIC = 0x880,
    D3DXMESH_SOFTWAREPROCESSING = 0x18000,
};

enum _D3DXPATCHMESH {
    D3DXPATCHMESH_DEFAULT,
};

enum _D3DXMESHSIMP {
    D3DXMESHSIMP_VERTEX = 1,
    D3DXMESHSIMP_FACE,
};

enum _D3DXCLEANTYPE {
    D3DXCLEAN_BACKFACING = 1,
    D3DXCLEAN_BOWTIES,
    D3DXCLEAN_SKINNING = 1,
    D3DXCLEAN_OPTIMIZATION = 1,
    D3DXCLEAN_SIMPLIFICATION = 3,
};

enum _MAX_FVF_DECL_SIZE {
    MAX_FVF_DECL_SIZE = 65,
};

enum _D3DXTANGENT {
    D3DXTANGENT_WRAP_U = 1,
    D3DXTANGENT_WRAP_V,
    D3DXTANGENT_WRAP_UV,
    D3DXTANGENT_DONT_NORMALIZE_PARTIALS,
    D3DXTANGENT_DONT_ORTHOGONALIZE = 8,
    D3DXTANGENT_ORTHOGONALIZE_FROM_V = 16,
    D3DXTANGENT_ORTHOGONALIZE_FROM_U = 32,
    D3DXTANGENT_WEIGHT_BY_AREA = 64,
    D3DXTANGENT_WEIGHT_EQUAL = 128,
    D3DXTANGENT_WIND_CW = 256,
    D3DXTANGENT_CALCULATE_NORMALS = 512,
    D3DXTANGENT_GENERATE_IN_PLACE = 0x400,
};

enum _D3DXIMT {
    D3DXIMT_WRAP_U = 1,
    D3DXIMT_WRAP_V,
    D3DXIMT_WRAP_UV,
};

enum _D3DXUVATLAS {
    D3DXUVATLAS_DEFAULT,
    D3DXUVATLAS_GEODESIC_FAST,
    D3DXUVATLAS_GEODESIC_QUALITY,
};

struct _D3DXATTRIBUTERANGE {
    unsigned long AttribId;  // 0x0
    unsigned long FaceStart;  // 0x4
    unsigned long FaceCount;  // 0x8
    unsigned long VertexStart;  // 0xc
    unsigned long VertexCount;  // 0x10
};

struct _D3DXMATERIAL {
    _D3DMATERIAL9 MatD3D;  // 0x0
    char * pTextureFilename;  // 0x48
};

enum _D3DXEFFECTDEFAULTTYPE {
    D3DXEDT_STRING = 1,
    D3DXEDT_FLOATS,
    D3DXEDT_DWORD,
    D3DXEDT_FORCEDWORD = 0x7fffffff,
};

struct _D3DXEFFECTDEFAULT {
    char * pParamName;  // 0x0
    _D3DXEFFECTDEFAULTTYPE Type;  // 0x8
    unsigned long NumBytes;  // 0xc
    void * pValue;  // 0x10
};

struct _D3DXEFFECTINSTANCE {
    char * pEffectFilename;  // 0x0
    unsigned long NumDefaults;  // 0x8
    _D3DXEFFECTDEFAULT * pDefaults;  // 0x10
};

struct _D3DXATTRIBUTEWEIGHTS {
    float Position;  // 0x0
    float Boundary;  // 0x4
    float Normal;  // 0x8
    float Diffuse;  // 0xc
    float Specular;  // 0x10
    float Texcoord[8];  // 0x14
    float Tangent;  // 0x34
    float Binormal;  // 0x38
};

enum _D3DXWELDEPSILONSFLAGS {
    D3DXWELDEPSILONS_WELDALL = 1,
    D3DXWELDEPSILONS_WELDPARTIALMATCHES,
    D3DXWELDEPSILONS_DONOTREMOVEVERTICES = 4,
    D3DXWELDEPSILONS_DONOTSPLIT = 8,
};

struct _D3DXWELDEPSILONS {
    float Position;  // 0x0
    float BlendWeights;  // 0x4
    float Normal;  // 0x8
    float PSize;  // 0xc
    float Specular;  // 0x10
    float Diffuse;  // 0x14
    float Texcoord[8];  // 0x18
    float Tangent;  // 0x38
    float Binormal;  // 0x3c
    float TessFactor;  // 0x40
};

struct ID3DXBaseMesh : public IUnknown {
    virtual long DrawSubset(unsigned long) = 0;
    virtual unsigned long GetNumFaces() = 0;
    virtual unsigned long GetNumVertices() = 0;
    virtual unsigned long GetFVF() = 0;
    virtual long GetDeclaration(_D3DVERTEXELEMENT9 *) = 0;
    virtual unsigned long GetNumBytesPerVertex() = 0;
    virtual unsigned long GetOptions() = 0;
    virtual long GetDevice(IDirect3DDevice9 **) = 0;
    virtual long CloneMeshFVF(unsigned long, unsigned long, IDirect3DDevice9 *, ID3DXMesh **) = 0;
    virtual long CloneMesh(unsigned long, const _D3DVERTEXELEMENT9 *, IDirect3DDevice9 *, ID3DXMesh **) = 0;
    virtual long GetVertexBuffer(IDirect3DVertexBuffer9 **) = 0;
    virtual long GetIndexBuffer(IDirect3DIndexBuffer9 **) = 0;
    virtual long LockVertexBuffer(unsigned long, void **) = 0;
    virtual long UnlockVertexBuffer() = 0;
    virtual long LockIndexBuffer(unsigned long, void **) = 0;
    virtual long UnlockIndexBuffer() = 0;
    virtual long GetAttributeTable(_D3DXATTRIBUTERANGE *, unsigned long *) = 0;
    virtual long ConvertPointRepsToAdjacency(const unsigned long *, unsigned long *) = 0;
    virtual long ConvertAdjacencyToPointReps(const unsigned long *, unsigned long *) = 0;
    virtual long GenerateAdjacency(float, unsigned long *) = 0;
    virtual long UpdateSemantics(_D3DVERTEXELEMENT9 *) = 0;
    virtual long QueryInterface(const _GUID &, void **) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};

struct ID3DXMesh : public ID3DXBaseMesh {
    virtual long LockAttributeBuffer(unsigned long, unsigned long **) = 0;
    virtual long UnlockAttributeBuffer() = 0;
    virtual long Optimize(unsigned long, const unsigned long *, unsigned long *, unsigned long *, ID3DXBuffer **, ID3DXMesh **) = 0;
    virtual long OptimizeInplace(unsigned long, const unsigned long *, unsigned long *, unsigned long *, ID3DXBuffer **) = 0;
    virtual long SetAttributeTable(const _D3DXATTRIBUTERANGE *, unsigned long) = 0;
    virtual long QueryInterface(const _GUID &, void **) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
    virtual long DrawSubset(unsigned long) = 0;
    virtual unsigned long GetNumFaces() = 0;
    virtual unsigned long GetNumVertices() = 0;
    virtual unsigned long GetFVF() = 0;
    virtual long GetDeclaration(_D3DVERTEXELEMENT9 *) = 0;
    virtual unsigned long GetNumBytesPerVertex() = 0;
    virtual unsigned long GetOptions() = 0;
    virtual long GetDevice(IDirect3DDevice9 **) = 0;
    virtual long CloneMeshFVF(unsigned long, unsigned long, IDirect3DDevice9 *, ID3DXMesh **) = 0;
    virtual long CloneMesh(unsigned long, const _D3DVERTEXELEMENT9 *, IDirect3DDevice9 *, ID3DXMesh **) = 0;
    virtual long GetVertexBuffer(IDirect3DVertexBuffer9 **) = 0;
    virtual long GetIndexBuffer(IDirect3DIndexBuffer9 **) = 0;
    virtual long LockVertexBuffer(unsigned long, void **) = 0;
    virtual long UnlockVertexBuffer() = 0;
    virtual long LockIndexBuffer(unsigned long, void **) = 0;
    virtual long UnlockIndexBuffer() = 0;
    virtual long GetAttributeTable(_D3DXATTRIBUTERANGE *, unsigned long *) = 0;
    virtual long ConvertPointRepsToAdjacency(const unsigned long *, unsigned long *) = 0;
    virtual long ConvertAdjacencyToPointReps(const unsigned long *, unsigned long *) = 0;
    virtual long GenerateAdjacency(float, unsigned long *) = 0;
    virtual long UpdateSemantics(_D3DVERTEXELEMENT9 *) = 0;
};

struct ID3DXPMesh : public ID3DXBaseMesh {
    virtual long ClonePMeshFVF(unsigned long, unsigned long, IDirect3DDevice9 *, ID3DXPMesh **) = 0;
    virtual long ClonePMesh(unsigned long, const _D3DVERTEXELEMENT9 *, IDirect3DDevice9 *, ID3DXPMesh **) = 0;
    virtual long SetNumFaces(unsigned long) = 0;
    virtual long SetNumVertices(unsigned long) = 0;
    virtual unsigned long GetMaxFaces() = 0;
    virtual unsigned long GetMinFaces() = 0;
    virtual unsigned long GetMaxVertices() = 0;
    virtual unsigned long GetMinVertices() = 0;
    virtual long Save(IStream *, const _D3DXMATERIAL *, const _D3DXEFFECTINSTANCE *, unsigned long) = 0;
    virtual long Optimize(unsigned long, unsigned long *, unsigned long *, ID3DXBuffer **, ID3DXMesh **) = 0;
    virtual long OptimizeBaseLOD(unsigned long, unsigned long *) = 0;
    virtual long TrimByFaces(unsigned long, unsigned long, unsigned long *, unsigned long *) = 0;
    virtual long TrimByVertices(unsigned long, unsigned long, unsigned long *, unsigned long *) = 0;
    virtual long GetAdjacency(unsigned long *) = 0;
    virtual long GenerateVertexHistory(unsigned long *) = 0;
    virtual long QueryInterface(const _GUID &, void **) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
    virtual long DrawSubset(unsigned long) = 0;
    virtual unsigned long GetNumFaces() = 0;
    virtual unsigned long GetNumVertices() = 0;
    virtual unsigned long GetFVF() = 0;
    virtual long GetDeclaration(_D3DVERTEXELEMENT9 *) = 0;
    virtual unsigned long GetNumBytesPerVertex() = 0;
    virtual unsigned long GetOptions() = 0;
    virtual long GetDevice(IDirect3DDevice9 **) = 0;
    virtual long CloneMeshFVF(unsigned long, unsigned long, IDirect3DDevice9 *, ID3DXMesh **) = 0;
    virtual long CloneMesh(unsigned long, const _D3DVERTEXELEMENT9 *, IDirect3DDevice9 *, ID3DXMesh **) = 0;
    virtual long GetVertexBuffer(IDirect3DVertexBuffer9 **) = 0;
    virtual long GetIndexBuffer(IDirect3DIndexBuffer9 **) = 0;
    virtual long LockVertexBuffer(unsigned long, void **) = 0;
    virtual long UnlockVertexBuffer() = 0;
    virtual long LockIndexBuffer(unsigned long, void **) = 0;
    virtual long UnlockIndexBuffer() = 0;
    virtual long GetAttributeTable(_D3DXATTRIBUTERANGE *, unsigned long *) = 0;
    virtual long ConvertPointRepsToAdjacency(const unsigned long *, unsigned long *) = 0;
    virtual long ConvertAdjacencyToPointReps(const unsigned long *, unsigned long *) = 0;
    virtual long GenerateAdjacency(float, unsigned long *) = 0;
    virtual long UpdateSemantics(_D3DVERTEXELEMENT9 *) = 0;
};

struct ID3DXSPMesh : public IUnknown {
    virtual unsigned long GetNumFaces() = 0;
    virtual unsigned long GetNumVertices() = 0;
    virtual unsigned long GetFVF() = 0;
    virtual long GetDeclaration(_D3DVERTEXELEMENT9 *) = 0;
    virtual unsigned long GetOptions() = 0;
    virtual long GetDevice(IDirect3DDevice9 **) = 0;
    virtual long CloneMeshFVF(unsigned long, unsigned long, IDirect3DDevice9 *, unsigned long *, unsigned long *, ID3DXMesh **) = 0;
    virtual long CloneMesh(unsigned long, const _D3DVERTEXELEMENT9 *, IDirect3DDevice9 *, unsigned long *, unsigned long *, ID3DXMesh **) = 0;
    virtual long ClonePMeshFVF(unsigned long, unsigned long, IDirect3DDevice9 *, unsigned long *, float *, ID3DXPMesh **) = 0;
    virtual long ClonePMesh(unsigned long, const _D3DVERTEXELEMENT9 *, IDirect3DDevice9 *, unsigned long *, float *, ID3DXPMesh **) = 0;
    virtual long ReduceFaces(unsigned long) = 0;
    virtual long ReduceVertices(unsigned long) = 0;
    virtual unsigned long GetMaxFaces() = 0;
    virtual unsigned long GetMaxVertices() = 0;
    virtual long GetVertexAttributeWeights(_D3DXATTRIBUTEWEIGHTS *) = 0;
    virtual long GetVertexWeights(float *) = 0;
    virtual long QueryInterface(const _GUID &, void **) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};

enum _D3DXMESHOPT {
    D3DXMESHOPT_COMPACT = 0x1000000,
    D3DXMESHOPT_ATTRSORT = 0x2000000,
    D3DXMESHOPT_VERTEXCACHE = 0x4000000,
    D3DXMESHOPT_STRIPREORDER = 0x8000000,
    D3DXMESHOPT_IGNOREVERTS = 0x10000000,
    D3DXMESHOPT_DONOTSPLIT = 0x20000000,
    D3DXMESHOPT_DEVICEINDEPENDENT = 0x400000,
};

struct _D3DXBONECOMBINATION {
    unsigned long AttribId;  // 0x0
    unsigned long FaceStart;  // 0x4
    unsigned long FaceCount;  // 0x8
    unsigned long VertexStart;  // 0xc
    unsigned long VertexCount;  // 0x10
    unsigned long * BoneId;  // 0x18
};

struct _D3DXPATCHINFO {
    _D3DXPATCHMESHTYPE PatchType;  // 0x0
    _D3DDEGREETYPE Degree;  // 0x4
    _D3DBASISTYPE Basis;  // 0x8
};

struct ID3DXPatchMesh : public IUnknown {
    virtual unsigned long GetNumPatches() = 0;
    virtual unsigned long GetNumVertices() = 0;
    virtual long GetDeclaration(_D3DVERTEXELEMENT9 *) = 0;
    virtual unsigned long GetControlVerticesPerPatch() = 0;
    virtual unsigned long GetOptions() = 0;
    virtual long GetDevice(IDirect3DDevice9 **) = 0;
    virtual long GetPatchInfo(_D3DXPATCHINFO *) = 0;
    virtual long GetVertexBuffer(IDirect3DVertexBuffer9 **) = 0;
    virtual long GetIndexBuffer(IDirect3DIndexBuffer9 **) = 0;
    virtual long LockVertexBuffer(unsigned long, void **) = 0;
    virtual long UnlockVertexBuffer() = 0;
    virtual long LockIndexBuffer(unsigned long, void **) = 0;
    virtual long UnlockIndexBuffer() = 0;
    virtual long LockAttributeBuffer(unsigned long, unsigned long **) = 0;
    virtual long UnlockAttributeBuffer() = 0;
    virtual long GetTessSize(float, unsigned long, unsigned long *, unsigned long *) = 0;
    virtual long GenerateAdjacency(float) = 0;
    virtual long CloneMesh(unsigned long, const _D3DVERTEXELEMENT9 *, ID3DXPatchMesh **) = 0;
    virtual long Optimize(unsigned long) = 0;
    virtual long SetDisplaceParam(IDirect3DBaseTexture9 *, _D3DTEXTUREFILTERTYPE, _D3DTEXTUREFILTERTYPE, _D3DTEXTUREFILTERTYPE, _D3DTEXTUREADDRESS, unsigned long) = 0;
    virtual long GetDisplaceParam(IDirect3DBaseTexture9 **, _D3DTEXTUREFILTERTYPE *, _D3DTEXTUREFILTERTYPE *, _D3DTEXTUREFILTERTYPE *, _D3DTEXTUREADDRESS *, unsigned long *) = 0;
    virtual long Tessellate(float, ID3DXMesh *) = 0;
    virtual long TessellateAdaptive(const D3DXVECTOR4 *, unsigned long, unsigned long, ID3DXMesh *) = 0;
    virtual long QueryInterface(const _GUID &, void **) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};

struct ID3DXSkinInfo : public IUnknown {
    virtual long SetBoneInfluence(unsigned long, unsigned long, const unsigned long *, const float *) = 0;
    virtual long SetBoneVertexInfluence(unsigned long, unsigned long, float) = 0;
    virtual unsigned long GetNumBoneInfluences(unsigned long) = 0;
    virtual long GetBoneInfluence(unsigned long, unsigned long *, float *) = 0;
    virtual long GetBoneVertexInfluence(unsigned long, unsigned long, float *, unsigned long *) = 0;
    virtual long GetMaxVertexInfluences(unsigned long *) = 0;
    virtual unsigned long GetNumBones() = 0;
    virtual long FindBoneVertexInfluenceIndex(unsigned long, unsigned long, unsigned long *) = 0;
    virtual long GetMaxFaceInfluences(IDirect3DIndexBuffer9 *, unsigned long, unsigned long *) = 0;
    virtual long SetMinBoneInfluence(float) = 0;
    virtual float GetMinBoneInfluence() = 0;
    virtual long SetBoneName(unsigned long, const char *) = 0;
    virtual const char * GetBoneName(unsigned long) = 0;
    virtual long SetBoneOffsetMatrix(unsigned long, const D3DXMATRIX *) = 0;
    virtual D3DXMATRIX * GetBoneOffsetMatrix(unsigned long) = 0;
    virtual long Clone(ID3DXSkinInfo **) = 0;
    virtual long Remap(unsigned long, unsigned long *) = 0;
    virtual long SetFVF(unsigned long) = 0;
    virtual long SetDeclaration(const _D3DVERTEXELEMENT9 *) = 0;
    virtual unsigned long GetFVF() = 0;
    virtual long GetDeclaration(_D3DVERTEXELEMENT9 *) = 0;
    virtual long UpdateSkinnedMesh(const D3DXMATRIX *, const D3DXMATRIX *, const void *, void *) = 0;
    virtual long ConvertToBlendedMesh(ID3DXMesh *, unsigned long, const unsigned long *, unsigned long *, unsigned long *, ID3DXBuffer **, unsigned long *, unsigned long *, ID3DXBuffer **, ID3DXMesh **) = 0;
    virtual long ConvertToIndexedBlendedMesh(ID3DXMesh *, unsigned long, unsigned long, const unsigned long *, unsigned long *, unsigned long *, ID3DXBuffer **, unsigned long *, unsigned long *, ID3DXBuffer **, ID3DXMesh **) = 0;
    virtual long QueryInterface(const _GUID &, void **) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};

struct _D3DXINTERSECTINFO {
    unsigned long FaceIndex;  // 0x0
    float U;  // 0x4
    float V;  // 0x8
    float Dist;  // 0xc
};

enum _D3DXSHCOMPRESSQUALITYTYPE {
    D3DXSHCQUAL_FASTLOWQUALITY = 1,
    D3DXSHCQUAL_SLOWHIGHQUALITY,
    D3DXSHCQUAL_FORCE_DWORD = 0x7fffffff,
};

enum _D3DXSHGPUSIMOPT {
    D3DXSHGPUSIMOPT_SHADOWRES256 = 1,
    D3DXSHGPUSIMOPT_SHADOWRES512 = 0,
    D3DXSHGPUSIMOPT_SHADOWRES1024 = 2,
    D3DXSHGPUSIMOPT_SHADOWRES2048,
    D3DXSHGPUSIMOPT_HIGHQUALITY,
    D3DXSHGPUSIMOPT_FORCE_DWORD = 0x7fffffff,
};

struct _D3DXSHMATERIAL {
    _D3DCOLORVALUE Diffuse;  // 0x0
    int bMirror;  // 0x10
    int bSubSurf;  // 0x14
    float RelativeIndexOfRefraction;  // 0x18
    _D3DCOLORVALUE Absorption;  // 0x1c
    _D3DCOLORVALUE ReducedScattering;  // 0x2c
};

struct _D3DXSHPRTSPLITMESHVERTDATA {
    unsigned int uVertRemap;  // 0x0
    unsigned int uSubCluster;  // 0x4
    unsigned char ucVertStatus;  // 0x8
};

struct _D3DXSHPRTSPLITMESHCLUSTERDATA {
    unsigned int uVertStart;  // 0x0
    unsigned int uVertLength;  // 0x4
    unsigned int uFaceStart;  // 0x8
    unsigned int uFaceLength;  // 0xc
    unsigned int uClusterStart;  // 0x10
    unsigned int uClusterLength;  // 0x14
};

struct ID3DXPRTBuffer : public IUnknown {
    virtual unsigned int GetNumSamples() = 0;
    virtual unsigned int GetNumCoeffs() = 0;
    virtual unsigned int GetNumChannels() = 0;
    virtual int IsTexture() = 0;
    virtual unsigned int GetWidth() = 0;
    virtual unsigned int GetHeight() = 0;
    virtual long Resize(unsigned int) = 0;
    virtual long LockBuffer(unsigned int, unsigned int, float **) = 0;
    virtual long UnlockBuffer() = 0;
    virtual long ScaleBuffer(float) = 0;
    virtual long AddBuffer(ID3DXPRTBuffer *) = 0;
    virtual long AttachGH(ID3DXTextureGutterHelper *) = 0;
    virtual long ReleaseGH() = 0;
    virtual long EvalGH() = 0;
    virtual long ExtractTexture(unsigned int, unsigned int, unsigned int, IDirect3DTexture9 *) = 0;
    virtual long ExtractToMesh(unsigned int, _D3DDECLUSAGE, unsigned int, ID3DXMesh *) = 0;
    virtual long QueryInterface(const _GUID &, void **) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};

struct ID3DXPRTCompBuffer : public IUnknown {
    virtual unsigned int GetNumSamples() = 0;
    virtual unsigned int GetNumCoeffs() = 0;
    virtual unsigned int GetNumChannels() = 0;
    virtual int IsTexture() = 0;
    virtual unsigned int GetWidth() = 0;
    virtual unsigned int GetHeight() = 0;
    virtual unsigned int GetNumClusters() = 0;
    virtual unsigned int GetNumPCA() = 0;
    virtual long NormalizeData() = 0;
    virtual long ExtractBasis(unsigned int, float *) = 0;
    virtual long ExtractClusterIDs(unsigned int *) = 0;
    virtual long ExtractPCA(unsigned int, unsigned int, float *) = 0;
    virtual long ExtractTexture(unsigned int, unsigned int, IDirect3DTexture9 *) = 0;
    virtual long ExtractToMesh(unsigned int, _D3DDECLUSAGE, unsigned int, ID3DXMesh *) = 0;
    virtual long QueryInterface(const _GUID &, void **) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};

struct ID3DXTextureGutterHelper : public IUnknown {
    virtual unsigned int GetWidth() = 0;
    virtual unsigned int GetHeight() = 0;
    virtual long ApplyGuttersFloat(float *, unsigned int, unsigned int, unsigned int);
    virtual long ApplyGuttersTex(IDirect3DTexture9 *);
    virtual long ApplyGuttersPRT(ID3DXPRTBuffer *);
    virtual long ResampleTex(IDirect3DTexture9 *, ID3DXMesh *, _D3DDECLUSAGE, unsigned int, IDirect3DTexture9 *);
    virtual long GetFaceMap(unsigned int *) = 0;
    virtual long GetBaryMap(D3DXVECTOR2 *) = 0;
    virtual long GetTexelMap(D3DXVECTOR2 *) = 0;
    virtual long GetGutterMap(unsigned char *) = 0;
    virtual long SetFaceMap(unsigned int *) = 0;
    virtual long SetBaryMap(D3DXVECTOR2 *) = 0;
    virtual long SetTexelMap(D3DXVECTOR2 *) = 0;
    virtual long SetGutterMap(unsigned char *) = 0;
    virtual long QueryInterface(const _GUID &, void **) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};

struct ID3DXPRTEngine : public IUnknown {
    virtual long SetMeshMaterials(const _D3DXSHMATERIAL **, unsigned int, unsigned int, int, float) = 0;
    virtual long SetPerVertexAlbedo(const void *, unsigned int, unsigned int) = 0;
    virtual long SetPerTexelAlbedo(IDirect3DTexture9 *, unsigned int, ID3DXTextureGutterHelper *) = 0;
    virtual long GetVertexAlbedo(D3DXCOLOR *, unsigned int) = 0;
    virtual long SetPerTexelNormal(IDirect3DTexture9 *) = 0;
    virtual long ExtractPerVertexAlbedo(ID3DXMesh *, _D3DDECLUSAGE, unsigned int) = 0;
    virtual long ResampleBuffer(ID3DXPRTBuffer *, ID3DXPRTBuffer *) = 0;
    virtual long GetAdaptedMesh(IDirect3DDevice9 *, unsigned int *, unsigned int *, float *, ID3DXMesh **) = 0;
    virtual unsigned int GetNumVerts() = 0;
    virtual unsigned int GetNumFaces() = 0;
    virtual long SetMinMaxIntersection(float, float) = 0;
    virtual long RobustMeshRefine(float, unsigned int) = 0;
    virtual long SetSamplingInfo(unsigned int, int, int, int, float) = 0;
    virtual long ComputeDirectLightingSH(unsigned int, ID3DXPRTBuffer *) = 0;
    virtual long ComputeDirectLightingSHAdaptive(unsigned int, float, float, unsigned int, ID3DXPRTBuffer *) = 0;
    virtual long ComputeDirectLightingSHGPU(IDirect3DDevice9 *, unsigned int, unsigned int, float, float, ID3DXPRTBuffer *) = 0;
    virtual long ComputeSS(ID3DXPRTBuffer *, ID3DXPRTBuffer *, ID3DXPRTBuffer *) = 0;
    virtual long ComputeSSAdaptive(ID3DXPRTBuffer *, float, float, unsigned int, ID3DXPRTBuffer *, ID3DXPRTBuffer *) = 0;
    virtual long ComputeBounce(ID3DXPRTBuffer *, ID3DXPRTBuffer *, ID3DXPRTBuffer *) = 0;
    virtual long ComputeBounceAdaptive(ID3DXPRTBuffer *, float, float, unsigned int, ID3DXPRTBuffer *, ID3DXPRTBuffer *) = 0;
    virtual long ComputeVolumeSamplesDirectSH(unsigned int, unsigned int, unsigned int, const D3DXVECTOR3 *, ID3DXPRTBuffer *) = 0;
    virtual long ComputeVolumeSamples(ID3DXPRTBuffer *, unsigned int, unsigned int, const D3DXVECTOR3 *, ID3DXPRTBuffer *) = 0;
    virtual long ComputeSurfSamplesDirectSH(unsigned int, unsigned int, const D3DXVECTOR3 *, const D3DXVECTOR3 *, ID3DXPRTBuffer *) = 0;
    virtual long ComputeSurfSamplesBounce(ID3DXPRTBuffer *, unsigned int, const D3DXVECTOR3 *, const D3DXVECTOR3 *, ID3DXPRTBuffer *, ID3DXPRTBuffer *) = 0;
    virtual long FreeSSData() = 0;
    virtual long FreeBounceData() = 0;
    virtual long ComputeLDPRTCoeffs(ID3DXPRTBuffer *, unsigned int, D3DXVECTOR3 *, ID3DXPRTBuffer *) = 0;
    virtual long ScaleMeshChunk(unsigned int, float, ID3DXPRTBuffer *) = 0;
    virtual long MultiplyAlbedo(ID3DXPRTBuffer *) = 0;
    virtual long SetCallBack(long (*)(float, void *), float, void *) = 0;
    virtual int ShadowRayIntersects(const D3DXVECTOR3 *, const D3DXVECTOR3 *) = 0;
    virtual int ClosestRayIntersects(const D3DXVECTOR3 *, const D3DXVECTOR3 *, unsigned long *, float *, float *, float *) = 0;
    virtual long QueryInterface(const _GUID &, void **) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};

struct _XFILECOMPRESSEDANIMATIONSET {
    unsigned long CompressedBlockSize;  // 0x0
    float TicksPerSec;  // 0x4
    unsigned long PlaybackType;  // 0x8
    unsigned long BufferLength;  // 0xc
};

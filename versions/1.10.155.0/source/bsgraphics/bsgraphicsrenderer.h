#pragma once
#ifndef D3D11_IGNORE_SDK_LAYERS
#define D3D11_IGNORE_SDK_LAYERS // only the debug layer; the compiler stops in it under wibo
#endif
#include <d3d11.h>
#undef small // rpcndr.h defines it, Havok has variables of this name
#include <directxmath.h>
#include "bsgraphics/bsgraphicstypes.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#ifdef BETAVERSION
namespace BSGraphics { struct RenderStatsEntry; }
namespace BSGraphics { struct ShaderMacro; }
#endif

class BSDynamicTriShape;
class BSFixedString;
class BSGeometrySegmentData;
class BSIStream;
class BSMergeInstancedTriShape;
class BSMultiStreamInstanceTriShape;
class BSResourceNiBinaryStream;
class NiAlphaProperty;
class NiCamera;
class NiColorA;
class NiPoint3;
class NiPoint3A;
class NiStream;
class NiTexture;
class NiTransform;
template <class T> class BSScrapArray;
namespace BSGraphics { class Buffer; class ByteBuffer; class CmdBuffer; class ComputeShader; class ConstantGroup; class Context; class DomainShader; class DynamicLineShape; class DynamicTriShape; class DynamicTriShapeData; class DynamicTriShapeDrawData; class HullShader; class IndexBuffer; class LineShape; class OcclusionQuery; class PixelShader; class StructuredBuffer; class Texture; class TextureAccess; class TriShape; class TriShapeDataAccess; class VertexBuffer; class VertexShader; struct ApplicationWindowProperties; struct CommandBufferPlatform; struct CommandBufferShaderResource; struct CommandBufferTexture; struct CubeMapRenderTargetProperties; struct DepthStencilTargetProperties; struct RenderTargetProperties; struct RendererInitOSData; struct RendererInitReturn; struct RendererInitWindowData; struct RendererShadowState; struct RendererSwapChainData; struct ScaleformRendererParameters; struct TextureHeader; struct TextureInfo; struct TextureStreamData; struct ViewData; }
namespace BSTextureStreamer { struct ChunkDesc; struct ChunkReadDesc; struct Stream; template <class T> struct NativeDesc; }

namespace BSGraphics {

class Renderer {
public:
    typedef void (*ResetRenderTargetsFunc)();
    Renderer();
    void Init(const BSGraphics::RendererInitOSData & aOSData, const BSGraphics::ApplicationWindowProperties & aFBData, BSGraphics::RendererInitReturn & aOut);
    void ClearResources();
    void Shutdown();
    bool QInitialized();
    void PushDebugMarker(const char * apName);
    void PopDebugMarker();
    int QWindow(BSGraphics::RendererInitWindowData & aWindowData);
    void SetWindowPosition(unsigned int auiIndex, int aiX, int aiY);
    void ResizeWindow(unsigned int auiIndex, unsigned int auiWidth, unsigned int auiHeight, bool abFullscreen, bool abBorderless);
    void ResizeWindow0(unsigned int auiWidth, unsigned int auiHeight);
    void SetWindowActiveState(bool abActive);
    void KillWindow(unsigned int auiIndex);
    void WindowSizeChanged(unsigned int auiIndex);
    void ResetWindow(unsigned int auiIndex);
    void UpdateViewPort(BSGraphics::RendererShadowState & arShadowState, unsigned int aiWidth, unsigned int aiHeight, bool abForceMatchRenderTarget);
    bool QFullScreen();
    unsigned int CreateSwapChain(BSGraphics::RendererSwapChainData & aSCData, bool bCreateSwapChainRenderTarget);
    bool QUseUISwapChain();
    void LockForTriShapeDataAccess();
    void UnlockForTriShapeDataAccess();
    void LockForResourceCreation();
    void UnlockForResourceCreation();
    void LockForShaderResourceUpdate();
    void UnlockForShaderResourceUpdate();
    void LockForCompute(BSGraphics::ComputeMode aeComputeMode, bool abAssumeRendererLocked);
    void UnlockForCompute(BSGraphics::ComputeMode aeComputeMode, bool abAssumeRendererLocked);
    void LockForDecompression();
    void UnlockForDecompression();
    void Lock();
    void Unlock();
    bool TryLock();
    bool TryUnlockForDebugGeometry();
    void LockForDebugGeometry();
    void Begin(unsigned int auiSwapChain);
    void End();
    void SkipNextPresent() { bSkipNextPresent = true; }
    void Suspend();
    void Resume();
    void Flush();
    void SetClearColor(float r, float g, float b, float a);
    void RestorePreviousClearColor();
    void SetClearStencil(unsigned int auiStencil);
    void ClearColor();
    void ClearDepthStencil(unsigned int, BSGraphics::ClearDepthStencilTarget);
    void ClearDepthStencil(BSGraphics::ClearDepthStencilTarget aeClearFlags);
    void SetDepthToDepthWrite();
    BSGraphics::TriShape * CreateTriShape(const BSScrapArray<BSGraphics::TriShape *> & apTriShapes);
    BSGraphics::TriShape * CreateTriShape(BSGraphics::VertexBuffer * apVertexBuffer, unsigned __int64 auiVertexDesc, BSGraphics::IndexBuffer * apIndices);
    BSGraphics::TriShape * CreateTriShape(BSGraphics::VertexBuffer * arDataSize, unsigned __int64 apData, unsigned short * auiVertexDesc, unsigned int apIndexBuffer);
    BSGraphics::TriShape * CreateTriShape(unsigned int & arDataSize, void * apData, unsigned __int64 auiVertexDesc, BSGraphics::IndexBuffer * apIndexBuffer);
    BSGraphics::TriShape * CreateTriShape(unsigned int & kStream, void * auiVertexDesc, unsigned __int64 auiVertexCount, unsigned short * auiIndexCount, unsigned int apDynData);
    BSGraphics::TriShape * CreateTriShape(NiStream & kStream, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiIndexCount, char *& apDynData);
    unsigned int GetTriShapeStreamDynamicFlags() const;
    void SetTriShapeStreamDynamicFlags(unsigned int auiFlags);
    void * GetStreamingDynamicData();
    void DrawTriShape(BSGraphics::TriShape * apTriShape, unsigned int auiStartIndex, unsigned int auiNumTriangles, BSGraphics::IndexBuffer * apAlternateIndexBuffer);
    void DrawTriShape(BSGraphics::TriShape * apTriShape, unsigned int auiStartIndex, unsigned int auiNumTriangles);
    void DrawTriShapeLargeIndices(BSGraphics::TriShape * apTriShape, unsigned int auiStartIndex, unsigned int auiNumTriangles);
    void DrawInstancedTriShape(BSGraphics::TriShape * apTriShape, unsigned int auiStartIndex, unsigned int auiNumTrianglesPerInstance, unsigned int auiNumInstances, unsigned __int64 uiVertexDesc, BSGraphics::VertexBuffer * apInstanceVB);
    void IncRef(BSGraphics::TextureStreamData * apTriShape);
    void IncRef(BSGraphics::Texture * apTriShape);
    void IncRef(BSGraphics::StructuredBuffer * apTriShape);
    void IncRef(BSGraphics::ByteBuffer * apTriShape);
    void IncRef(BSGraphics::IndexBuffer * apTriShape);
    void IncRef(BSGraphics::VertexBuffer * apTriShape);
    void IncRef(BSGraphics::DynamicLineShape * apTriShape);
    void IncRef(BSGraphics::LineShape * apTriShape);
    void IncRef(BSGraphics::DynamicTriShape * apTriShape);
    void IncRef(BSGraphics::TriShape * apTriShape);
    void DecRef(BSGraphics::TextureStreamData * apTriShape);
    void DecRef(BSGraphics::Texture * apTriShape);
    void DecRef(BSGraphics::StructuredBuffer * apTriShape);
    void DecRef(BSGraphics::ByteBuffer * apTriShape);
    void DecRef(BSGraphics::IndexBuffer * apTriShape);
    void DecRef(BSGraphics::VertexBuffer * apTriShape);
    void DecRef(BSGraphics::DynamicLineShape * apTriShape);
    void DecRef(BSGraphics::LineShape * apTriShape);
    void DecRef(BSGraphics::DynamicTriShape * apTriShape);
    void DecRef(BSGraphics::TriShape * apTriShape);
    BSGraphics::DynamicTriShape * CreateDynamicTriShape(unsigned __int64 auiVertexDesc, unsigned int auiMaxVerts);
    BSGraphics::DynamicTriShape * CreateDynamicTriShape(void * apStaticData, unsigned int auiStaticDataSize, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned short * apIndices, unsigned int auiIndexCount);
    BSGraphics::DynamicTriShape * GetParticlesDynamicTriShape();
    void * MapDynamicTriShapeDynamicData(BSDynamicTriShape * apDynTriShape, BSGraphics::DynamicTriShape * apTriShape, BSGraphics::DynamicTriShapeDrawData & arDrawData, unsigned int auiSize);
    void UnmapDynamicTriShapeDynamicData(BSGraphics::DynamicTriShape * apTriShape, BSGraphics::DynamicTriShapeDrawData & arDrawData);
    void DynamicDataMemcpy(void *, void *, unsigned int);
    void DrawDynamicTriShape(BSGraphics::DynamicTriShape * apTriShape, BSGraphics::DynamicTriShapeDrawData & arDrawData, unsigned int auiStartIndex, unsigned int auiNumTriangles, BSGraphics::IndexBuffer * apAlternateIndexBuffer);
    void DrawParticleShaderTriShape(const void * apVertexData, unsigned int auiNumVerts);
    BSGraphics::LineShape * CreateLineShape(void * apData, unsigned int auiDataSize, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned short * apIndices, unsigned int auiIndexCount);
    void DrawLineShape(BSGraphics::LineShape * apLineShape, unsigned int auiNumLines);
    BSGraphics::DynamicLineShape * CreateDynamicLineShape(void * apStaticData, unsigned int auiStaticDataSize, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned short * apIndices, unsigned int auiIndexCount);
    BSGraphics::DynamicLineShape * CreateDynamicLineShape(NiStream & kStream, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiIndexCount);
    void * MapDynamicLineShapeDynamicData(BSGraphics::DynamicLineShape * apLineShape, unsigned int auiSize);
    void UnmapDynamicLineShapeDynamicData(BSGraphics::DynamicLineShape * apLineShape);
    void DrawDynamicLineShape(BSGraphics::LineShape * apLineShape, unsigned int auiOffset, unsigned int auiStartIndex, unsigned int auiNumLines);
    void DrawDynamicLineShape(BSGraphics::DynamicLineShape * apLineShape, unsigned int auiStartIndex, unsigned int auiNumLines);
    unsigned __int64 GetVertexDesc(BSGraphics::DynamicTriShape *);
    BSGraphics::VertexBuffer * CreateVertexBuffer(unsigned int &, void *, unsigned int, unsigned __int64);
    BSGraphics::IndexBuffer * CreateIndexBuffer(unsigned int auiIndexCount, const unsigned short * apIndices);
    void CSSetBufferUAV(unsigned int aSlot, BSGraphics::IndexBuffer * apBuffer);
    void CSSetBufferUAV(unsigned int aSlot, BSGraphics::VertexBuffer * apBuffer);
    void CSSetBufferSR(unsigned int aSlot, BSGraphics::IndexBuffer * apBuffer);
    void CSSetBufferSR(unsigned int aSlot, BSGraphics::VertexBuffer * apBuffer);
    void VSSetBufferSR(unsigned int aSlot, BSGraphics::ByteBuffer * apBuffer);
    void VSSetBufferSR(unsigned int aSlot, BSGraphics::IndexBuffer * apBuffer);
    void VSSetBufferSR(unsigned int aSlot, BSGraphics::VertexBuffer * apBuffer);
    BSGraphics::ByteBuffer * CreateByteBuffer(unsigned int aDataSize, const void * apData);
    void CreateBufferSR(BSGraphics::IndexBuffer * apBuffer);
    void CreateBufferSR(BSGraphics::VertexBuffer * apBuffer);
    void CreateBufferSR(BSGraphics::ByteBuffer * apBuffer);
    void ClearBufferUAVSRV(BSGraphics::IndexBuffer * apBuffer);
    void ClearBufferUAVSRV(BSGraphics::VertexBuffer * apBuffer);
    void ClearBufferUAVSRV(BSGraphics::ByteBuffer * apBuffer);
    void CreateBufferUAV(BSGraphics::IndexBuffer * apBuffer);
    void CreateBufferUAV(BSGraphics::VertexBuffer * apBuffer);
    void SetVertexBuffer(BSGraphics::TriShape * apTriShape, BSGraphics::VertexBuffer * apVB);
    BSGraphics::TriShapeDataAccess * GetTriShapeDataAccess(BSGraphics::IndexBuffer * apTriShape, bool abWaitUntilReady);
    BSGraphics::TriShapeDataAccess * GetTriShapeDataAccess(BSGraphics::TriShape * apTriShape, bool abWaitUntilReady);
    BSGraphics::TriShapeDataAccess * GetDynamicTriShapeStaticDataAccess(BSGraphics::DynamicTriShape * apTriShape, bool abWaitUntilReady);
    void KickTriShapeDataAccessDmaCopy();
    bool GetTriShapeDataIsReady(BSGraphics::TriShapeDataAccess * apTSDA);
    void * GetTriShapeVertexData(BSGraphics::TriShapeDataAccess * apTSDA);
    unsigned short * GetTriShapeIndexData(BSGraphics::TriShapeDataAccess * apTSDA);
    void ReleaseTriShapeDataAccess(BSGraphics::TriShapeDataAccess * apTSDA);
    void InvalidateBuffer(BSGraphics::Buffer & aBuffer);
    BSGraphics::DynamicTriShape * ConvertTriShapeToDynamicTriShape(BSGraphics::TriShape * apTriShape, unsigned int auiVertexCount);
    unsigned int UpdateIndexBufferForInstancing(BSMultiStreamInstanceTriShape * apTrishape, unsigned int auiMaxInstances);
    BSGraphics::StructuredBuffer * CreateStructuredBuffer(unsigned int auiElementSize, unsigned int auiElementCount, bool abCreateUAV, bool abCPUReadback, const void * apData, bool abRawPlacementBuffer, bool abDynamic);
    void CSSetStructuredBufferUAV(unsigned int auiSlot, BSGraphics::StructuredBuffer * apBuffer);
    void CSSetStructuredBufferSR(unsigned int auiSlot, BSGraphics::StructuredBuffer * apBuffer);
    void VSSetStructuredBufferSR(unsigned int auiSlot, BSGraphics::StructuredBuffer * apBuffer);
    void PSSetStructuredBufferSR(unsigned int auiSlot, BSGraphics::StructuredBuffer * apBuffer);
    void MarkStructuredBufferForReadBack(BSGraphics::StructuredBuffer * apBuffer);
    void UpdateStructuredBuffer(BSGraphics::StructuredBuffer * apBuffer, const void * apSrc, unsigned int auiElementSize, unsigned int auiElementCount);
    void ReadBackStructuredBuffer(BSGraphics::StructuredBuffer * apBuffer, void * apDestination, unsigned int auiElementSize, unsigned int auiElementCount);
    void WriteToStructuredBuffer(BSGraphics::StructuredBuffer * apBuffer, void * apSource, unsigned int auiElementSize, unsigned int auiElementCount);
    void UpdatePendingBufferStatus();
    void PushStructuredBuffer(BSGraphics::StructuredBuffer *, void *, unsigned int, unsigned int);
    void CopyBuffer(BSGraphics::IndexBuffer *, unsigned int, const BSGraphics::IndexBuffer *, unsigned int, unsigned int, bool, BSGraphics::ComputeContextId);
    void CopyBuffer(BSGraphics::VertexBuffer *, unsigned int, const BSGraphics::VertexBuffer *, unsigned int, unsigned int, bool, BSGraphics::ComputeContextId);
    void SetTextureLoadLevel(unsigned int auiLevel);
    BSGraphics::Texture * CreateEmptyTexture(unsigned int auiWidth, unsigned int auiHeight);
    BSGraphics::Texture * CreateTextureFromStream(BSResourceNiBinaryStream * apStream, bool abIsDDX, bool abIsSRGB, bool aAllowDegrade);
    BSGraphics::Texture * CreateStreamingTexture(const BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader> & arInDesc, bool abIsDDX, bool abIsSRGB, BSTextureStreamer::ChunkReadDesc & arOutDesc, bool aAllowDegrade);
    bool ReadStreamingTextureData(BSGraphics::Texture * apTexture, BSTextureStreamer::Stream & arStream);
    void FinishStreamingTexture(BSGraphics::Texture * apTexture);
    BSGraphics::Texture * CreateTextureFromRenderTarget(unsigned int aiRenderTarget);
    BSGraphics::Texture * CreateTextureFromBuffer(unsigned int auiWidth, unsigned int auiHeight, char * apData, bool abSRGB, bool abSupportUnorderedAccess, BSGraphics::Usage aeUsage, BSGraphics::Format aeFormat, bool abMipMaps);
    BSGraphics::Texture * CreateTextureFromFile(const char * apFilename, BSGraphics::TextureFileFormat eFormat, bool abSupportUnorderedAccess);
    BSGraphics::Texture * Create3DTextureFrom2D(BSResourceNiBinaryStream & apFilename);
    BSGraphics::Texture * Create3DTextureFrom2D(const char * apFilename);
    void LoadUpgradeTextureDataFromStream(BSGraphics::Texture * apTexture, BSResourceNiBinaryStream * apStream);
    bool GetTextureInfoFromFile(const char * apFilename, BSGraphics::TextureFileFormat aeFormat, BSGraphics::TextureInfo & arInfo_out);
    bool MapTexture(BSGraphics::Texture * apTexture, BSGraphics::Map aeMap, BSGraphics::TextureAccess & arTextureAccess);
    void UnmapTexture(BSGraphics::Texture * apTexture);
    void CopyTexture(BSGraphics::Texture * apSourceTexture, BSGraphics::Texture * apDestTexture, unsigned int auiX, unsigned int auiY, unsigned int auiWidth, unsigned int auiHeight);
    void SaveTextureToFile(BSGraphics::Texture * apTexture, const char * apFilename, BSGraphics::TextureFileFormat eFormat, bool abSaveAlphaChannel, bool abNoConversion);
    static void GetTextureDimensions(const BSGraphics::TextureHeader & arHeader, unsigned int & auiWidth, unsigned int & auiHeight) {
        auiWidth = arHeader.uiWidth;
        auiHeight = arHeader.uiHeight;
    }
    void GetTextureDimensions(BSGraphics::Texture * apTexture, unsigned int & arWidth, unsigned int & arHeight, unsigned int & arMipCount, unsigned int & arArrayCount);
    void GetTextureDimensions(BSGraphics::Texture * apTexture, unsigned int & arWidth, unsigned int & arHeight, unsigned int & arMipCount);
    void GetTextureDimensions(BSGraphics::Texture * arHeader, unsigned int & auiWidth, unsigned int & auiHeight);
    static BSGraphics::Format GetTextureFormat(const BSGraphics::TextureHeader & arHeader) {
        return static_cast<BSGraphics::Format>(arHeader.uiFormat);
    }
    BSGraphics::Format GetTextureFormat(BSGraphics::Texture * arHeader);
    unsigned int GetTextureDataSize(const BSGraphics::Texture * apTexture);
    unsigned int GetTextureTotalSize(const BSGraphics::Texture * apTexture);
    unsigned short GetTextureMinLOD(BSGraphics::Texture * apTexture);
    void SetVSTexture(unsigned int, BSGraphics::Texture *, unsigned int);
    void SetVSTexture(unsigned int auiStage, BSGraphics::Texture * apTexture);
    void SetVSTexture(unsigned int, BSGraphics::Texture *, BSGraphics::TextureAddressMode);
    void SetVSTextureAddressMode(unsigned int auiStage, BSGraphics::TextureAddressMode aeMode);
    void SetVSTextureFilterMode(unsigned int, BSGraphics::TextureFilterMode);
    void SetVSTextureMode(unsigned int auiStage, BSGraphics::TextureAddressMode aeAddrMode, BSGraphics::TextureFilterMode aeFilterMode);
    void SetTexture(unsigned int auiStage, BSGraphics::Texture * apTexture, unsigned int auiMinLOD);
    void SetTexture(unsigned int auiStage, BSGraphics::Texture * apTexture);
    void SetTexture(unsigned int auiStage, BSGraphics::Texture * apTexture, BSGraphics::TextureAddressMode auiMinLOD);
    void ClearTextureDepth(unsigned int auiStage);
    void ClearTextureStencil(unsigned int auiStage);
    void SetUsesVertexIndexBuffer(bool aUsesVertexIndexBuffer);
    void SetTextureAddressMode(unsigned int auiStage, BSGraphics::TextureAddressMode aeMode);
    void SetTextureFilterMode(unsigned int auiStage, BSGraphics::TextureFilterMode aeMode);
    void SetTextureMode(unsigned int auiStage, BSGraphics::TextureAddressMode aeAddrMode, BSGraphics::TextureFilterMode aeFilterMode);
    bool IsTextureCubeMap(NiTexture * apTexture);
    unsigned __int64 GetTotalTextureMemory();
    BSGraphics::Texture * CreateTextureArrayEmpty(const BSGraphics::TextureHeader & apTexture, unsigned int auiCount);
    BSGraphics::Texture * CreateTextureArrayEmpty(const BSGraphics::TextureHeader & apTexture, unsigned int auiCount, unsigned int auiMipCount);
    BSGraphics::Texture * CreateTextureArrayEmpty(BSGraphics::Texture * apTexture, unsigned int auiCount);
    BSGraphics::Texture * CreateTextureArrayEmpty(BSGraphics::Texture * apTexture, unsigned int auiCount, unsigned int auiMipCount);
    bool CreateStreamingTextureArraySlice(BSGraphics::Texture * apTexture, const BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader> & arInDesc, BSTextureStreamer::ChunkReadDesc & arOutDesc, unsigned int auiSlice);
    bool ReadStreamingTextureDataToArraySlice(BSGraphics::Texture * apTexture, BSTextureStreamer::Stream & arStream, unsigned int auiSlice);
    bool ReadTextureDataToAraySlice(BSResourceNiBinaryStream * apStream, BSGraphics::Texture * apTexture, unsigned int auiSlice, BSGraphics::TextureHeader * apOutSourceHeader);
    void AddTextureToArray(BSGraphics::Texture * apSrcTexture, BSGraphics::Texture * apDestTexture, unsigned int auiSlice);
    void RemoveTextureFromArray(unsigned int auiSlice);
    void RemoveTextureArraySlice(BSGraphics::Texture * apTexture, unsigned int auiSlice);
    static bool CheckCompatibleWithArray(const BSGraphics::TextureHeader & arLhs, const BSGraphics::Texture * apArray);
    static bool CheckCompatibleWithArray(const BSGraphics::Texture * arLhs, const BSGraphics::Texture * apArray);
    bool CanTextureDegrade(BSGraphics::Texture * apTexture) const;
    void SetDegradesEnabled(bool abEnable);
    unsigned int GetTextureDegradeLevel(const BSGraphics::Texture * apTexture) const;
    unsigned int GetTextureMaxDegradeLevel(const BSGraphics::Texture * apTexture) const;
    bool TextureUpgrade(BSGraphics::Texture * apTexture, unsigned int auiDegradeLevel, bool abForce, BSGraphics::Texture *& apNewTexture);
    bool StreamingTextureUpgrade(BSGraphics::Texture * apTexture, unsigned int auiDegradeLevel, bool abForce, BSGraphics::Texture *& apNewTexture, BSTextureStreamer::ChunkDesc * apChunkOutA, BSTextureStreamer::ChunkReadDesc & arOutDesc);
    void FinishStreamingTextureUpgrade(BSGraphics::Texture *);
    BSGraphics::Texture * TextureDegrade(BSGraphics::Texture *, unsigned int, bool);
    void SetDSTexture(unsigned int auiStage, BSGraphics::Texture * apTexture);
    void SetDSTextureDepthStencil(unsigned int, int);
    void SetDSTextureMode(unsigned int auiStage, BSGraphics::TextureAddressMode aeAddrMode, BSGraphics::TextureFilterMode aeFilterMode);
    void BeginCompute(BSGraphics::ComputeMode, unsigned __int64);
    void FinishCompute(unsigned __int64 *);
    void RunComputeShader(BSGraphics::ComputeShader * apShader, unsigned int auiThreadGroupsX, unsigned int auiThreadGroupsY, unsigned int auiThreadGroupsZ);
    void SyncCompute();
    void SyncAsyncComputeToRender();
    void SetCSUnorderedAccessTexture(unsigned int, BSGraphics::Texture *);
    void SetCSTexture(unsigned int auiStage, BSGraphics::Texture * apTexture);
    void SetCSTextureFilterMode(unsigned int, BSGraphics::TextureFilterMode);
    void SetCSTextureAddressMode(unsigned int, BSGraphics::TextureAddressMode);
    void SetCSTextureMode(unsigned int auiStage, BSGraphics::TextureAddressMode aeAddrMode, BSGraphics::TextureFilterMode aeFilterMode);
    void CopyTexturesOffline(BSGraphics::Texture * apDst, const unsigned int auiTextureCount, BSGraphics::Texture ** apSrc, const int * aiDstX, const int * aiDstY);
    void SetShaders(BSGraphics::VertexShader * apVShader, BSGraphics::HullShader * apHShader, BSGraphics::DomainShader * apDShader, BSGraphics::PixelShader * apPShader);
    BSGraphics::VertexShader * CreateVertexShaderFromStream(BSIStream * apStream);
    BSGraphics::VertexShader * CreateVertexShaderFromBuffer(const void * apBuffer, unsigned __int64 auiBufferSize, unsigned int auiID, unsigned __int64 auiShaderDesc, unsigned char * apConstantBuffer, unsigned char * apConstantTable);
    void DestroyShader(BSGraphics::ComputeShader * apShader);
    void DestroyShader(BSGraphics::PixelShader * apShader);
    void DestroyShader(BSGraphics::DomainShader * apShader);
    void DestroyShader(BSGraphics::HullShader * apShader);
    void DestroyShader(BSGraphics::VertexShader * apShader);
    unsigned int GetShaderID(const BSGraphics::ComputeShader * apShader);
    unsigned int GetShaderID(const BSGraphics::PixelShader * apShader);
    unsigned int GetShaderID(const BSGraphics::DomainShader * apShader);
    unsigned int GetShaderID(const BSGraphics::HullShader * apShader);
    unsigned int GetShaderID(const BSGraphics::VertexShader * apShader);
    BSGraphics::HullShader * CreateHullShaderFromStream(BSIStream * apStream);
    BSGraphics::DomainShader * CreateDomainShaderFromStream(BSIStream * apStream);
    BSGraphics::DomainShader * CreateDomainShaderFromBuffer(const void *, unsigned __int64, unsigned int, unsigned int, unsigned char *, unsigned char *);
    BSGraphics::PixelShader * CreatePixelShaderFromBuffer(const void * apBuffer, unsigned __int64 auiBufferSize, unsigned int auiID, unsigned char * apConstantBuffers, unsigned char * apConstantTable);
    BSGraphics::PixelShader * CreatePixelShaderFromStream(BSIStream * apStream);
    void ClearPixelShader();
    void ClearComputeShader();
    BSGraphics::ComputeShader * CreateComputeShaderFromStream(BSIStream * apStream);
    BSGraphics::ConstantGroup * GetShaderConstantGroup(BSGraphics::ComputeShader * apShader, BSGraphics::ConstantGroupLevel aeLevel);
    BSGraphics::ConstantGroup * GetShaderConstantGroup(BSGraphics::PixelShader * apShader, BSGraphics::ConstantGroupLevel aeLevel);
    BSGraphics::ConstantGroup * GetShaderConstantGroup(BSGraphics::DomainShader * apShader, BSGraphics::ConstantGroupLevel aeLevel);
    BSGraphics::ConstantGroup * GetShaderConstantGroup(BSGraphics::HullShader * apShader, BSGraphics::ConstantGroupLevel aeLevel);
    BSGraphics::ConstantGroup * GetShaderConstantGroup(BSGraphics::VertexShader * apShader, BSGraphics::ConstantGroupLevel aeLevel);
    BSGraphics::ConstantGroup * GetCustomShaderConstantGroup(unsigned int auiNumRegisters, float ** apfData);
    template <class T> bool IsShaderConstantUsed(T *apShader, unsigned int auiConstantIndex);
    float * GetShaderConstantPointer(BSGraphics::ComputeShader *, BSGraphics::ConstantGroup *, unsigned int, unsigned int);
    float * GetShaderConstantPointer(BSGraphics::PixelShader *, BSGraphics::ConstantGroup *, unsigned int, unsigned int);
    float * GetShaderConstantPointer(BSGraphics::DomainShader *, BSGraphics::ConstantGroup *, unsigned int, unsigned int);
    float * GetShaderConstantPointer(BSGraphics::HullShader *, BSGraphics::ConstantGroup *, unsigned int, unsigned int);
    float * GetShaderConstantPointer(BSGraphics::VertexShader *, BSGraphics::ConstantGroup *, unsigned int, unsigned int);
    void FlushConstantGroup(BSGraphics::ConstantGroup *, BSGraphics::ConstantGroup *, BSGraphics::ConstantGroup *, BSGraphics::ConstantGroup *);
    void FlushConstantGroup(BSGraphics::ConstantGroup * apConstantGroup1, BSGraphics::ConstantGroup * apConstantGroup2);
    void FlushConstantGroup(BSGraphics::ConstantGroup * apConstantGroup);
    void ApplyConstantGroupVS(BSGraphics::ConstantGroup * apConstantGroup, BSGraphics::ConstantGroupLevel aeLevel);
    void ApplyConstantGroupPS(BSGraphics::ConstantGroup * apConstantGroup, BSGraphics::ConstantGroupLevel aeLevel);
    void ApplyConstantGroupDS(BSGraphics::ConstantGroup * apConstantGroup, BSGraphics::ConstantGroupLevel aeLevel);
    void ApplyConstantGroupHS(BSGraphics::ConstantGroup * apConstantGroup, BSGraphics::ConstantGroupLevel aeLevel);
    void ApplyConstantGroupCS(BSGraphics::ConstantGroup * apConstantGroup, BSGraphics::ConstantGroupLevel aeLevel);
    void ApplyConstantGroupVSPS(BSGraphics::ConstantGroup * apConstantGroupVS, BSGraphics::ConstantGroup * apConstantGroupPS, BSGraphics::ConstantGroupLevel aeLevel);
    void ApplyConstantGroupVSPSHSDS(BSGraphics::ConstantGroup *, BSGraphics::ConstantGroup *, BSGraphics::ConstantGroup *, BSGraphics::ConstantGroup *, BSGraphics::ConstantGroupLevel);
    void SetPerFrameConstants();
    void SetComputeConstants(unsigned char * apData, unsigned int auiBytes);
    void SetInstanceTransformConstants(unsigned char * apData, unsigned int auiBytes);
    unsigned int GetConstantBufferOffset(BSGraphics::PixelShader * apShader, unsigned int auiConstantIndex);
    unsigned int GetConstantBufferOffset(BSGraphics::VertexShader * apShader, unsigned int auiConstantIndex);
    void AlphaBlendStateSetMode(BSGraphics::AlphaBlendMode aeMode);
    BSGraphics::AlphaBlendMode AlphaBlendStateGetMode() const;
    void AlphaBlendStateSetAlphaToCoverage(BSGraphics::AlphaBlendAlphaToCoverage aeMode);
    void AlphaBlendStateSetWriteMode(BSGraphics::AlphaBlendWriteMode aeMode);
    BSGraphics::AlphaBlendWriteMode AlphaBlendStateGetWriteMode() const;
    void DepthStencilStateSetDepthMode(BSGraphics::DepthStencilDepthMode aeMode);
    BSGraphics::DepthStencilDepthMode DepthStencilStateGetDepthMode() const;
    void DepthStencilStateSetStencilMode(BSGraphics::DepthStencilStencilMode aeMode, unsigned int auiRef);
    void DepthStencilStateSetExMode(BSGraphics::DepthStencilExtraMode aeMode);
    void RasterStateSetFillMode(BSGraphics::RasterStateFillMode aeMode);
    BSGraphics::RasterStateFillMode RasterStateGetFillMode() const;
    void RasterStateSetCullMode(BSGraphics::RasterStateCullMode aeMode);
    BSGraphics::RasterStateCullMode RasterStateGetCullMode();
    void RasterStateSetDepthBias(BSGraphics::RasterStateDepthBiasMode aeMode);
    BSGraphics::RasterStateDepthBiasMode RasterStateGetDepthBias() const;
    void RasterStateSetScissorMode(BSGraphics::RasterStateScissorMode aeMode);
    void RasterStateSetScissorRect(float aLeft, float aTop, float aRight, float aBottom);
    void RasterStateSetScissorRect(unsigned int aLeft, unsigned int aTop, unsigned int aRight, unsigned int aBottom);
    void RasterStateSetPolygonStippleMode(BSGraphics::RasterStatePolygonStippleMode, unsigned int *);
    BSGraphics::OcclusionQuery * CreateOcclusionQuery();
    void DestroyOcclusionQuery(BSGraphics::OcclusionQuery * apQuery);
    void BeginOcclusionQuery(BSGraphics::OcclusionQuery * apQuery);
    void EndOcclusionQuery(BSGraphics::OcclusionQuery * apQuery);
    unsigned int GetOcclusionQueryResults(BSGraphics::OcclusionQuery * apQuery, bool abWait, bool abFlush);
    void ResetState();
    unsigned __int64 InsertFence(BSGraphics::ComputeContextId);
    void InsertWaitOnFence(unsigned __int64, BSGraphics::ComputeContextId);
    void SetShaderGPRAllocation(unsigned int, unsigned int);
    bool GetSLIMode() const;
    void LoadZPrePassShader(BSIStream * apStream);
    void ResetZPrePass();
    void RegisterForZPrePass(bool abFirstPerson, const BSGraphics::TriShape * apTriShape, unsigned int auiNumIndices, const NiTransform * apTransform, unsigned short aCullMode, BSGeometrySegmentData * apSegmentData, unsigned short aDepthBiasMode);
    void RegisterForAlphaTestZPrePass(bool abFirstPerson, const BSGraphics::TriShape * apTriShape, unsigned int auiNumIndices, const NiTransform * apTransform, unsigned short aCullMode, BSGeometrySegmentData * apSegmentData, const BSGraphics::Texture * apTexture, const NiAlphaProperty * apAlpha, unsigned int aClampMode, unsigned short aDepthBiasMode, const NiColorA & arTexCoordTransform);
    void RegisterForMergeInstancedZPrePass(const BSMergeInstancedTriShape * apMergeInstancedTriShape, unsigned int aNumIndices, unsigned short aCullMode, unsigned short aDepthBiasMode);
    void RegisterForAlphaTestMergeInstancedZPrePass(const BSMergeInstancedTriShape * apMergeInstancedTriShape, unsigned int aNumIndices, const BSGraphics::Texture * apTexture, const NiAlphaProperty * apAlpha, unsigned short aCullMode, unsigned int aClampMode, unsigned short aDepthBiasMode, const NiColorA & arTexCoordTransform);
    void DoZPrePass(NiCamera * apFirstPersonCamera, NiCamera * apWorldCamera, float afFPNear, float afFPFar, float afNear, float afFar);
    ID3D11Texture2D * GetScaleformTextureType(BSGraphics::Texture * apTexture);
    ID3D11Texture2D * GetScaleformTextureTypeFromRenderTarget(unsigned int auiTarget);
    ID3D11View * GetScaleformSurfaceType(unsigned int auiTarget);
    ID3D11View * GetScaleformDepthSurfaceType(unsigned int auiTarget);
    void GetScaleformRendererParameters(BSGraphics::ScaleformRendererParameters & aRendererParameters);
    void SetResetRenderTargetsFunc(void (*apFunc)()) { ResetRenderTargets = apFunc; }
    void ProcessCommandBuffer(char ** apBuffer);
    void BuildTextureCommandBuffer(unsigned int auiSlot, BSGraphics::Texture ** apTexture, BSGraphics::TextureAddressMode aeAddressMode, BSGraphics::TextureFilterMode aeFilterMode, BSGraphics::CommandBufferTexture * apBuffer);
    void BuildVSStructuredBufferSRCommandBuffer(unsigned int aSlot, BSGraphics::StructuredBuffer * apStructuredBuffer, BSGraphics::CommandBufferShaderResource * apBufferSR);
    void BuildVSBufferSRCommandBuffer(unsigned int aSlot, BSGraphics::IndexBuffer * apBuffer, BSGraphics::CommandBufferShaderResource * apBufferSR);
    void BuildVSBufferSRCommandBuffer(unsigned int aSlot, BSGraphics::VertexBuffer * apBuffer, BSGraphics::CommandBufferShaderResource * apBufferSR);
    void BuildVSBufferSRCommandBuffer(unsigned int aSlot, BSGraphics::ByteBuffer * apBuffer, BSGraphics::CommandBufferShaderResource * apBufferSR);
    void BuildPSStructuredBufferSRCommandBuffer(unsigned int aSlot, BSGraphics::StructuredBuffer * apStructuredBuffer, BSGraphics::CommandBufferShaderResource * apBufferSR);
    void BuildPSBufferSRCommandBuffer(unsigned int aSlot, BSGraphics::IndexBuffer * apBuffer, BSGraphics::CommandBufferShaderResource * apBufferSR);
    void BuildPSBufferSRCommandBuffer(unsigned int aSlot, BSGraphics::VertexBuffer * apBuffer, BSGraphics::CommandBufferShaderResource * apBufferSR);
    void BuildPSBufferSRCommandBuffer(unsigned int aSlot, BSGraphics::ByteBuffer * apBuffer, BSGraphics::CommandBufferShaderResource * apBufferSR);
    void BuildDrawCommandBuffer(BSGraphics::TriShape * apTrishape, BSGraphics::CommandBufferPlatform * apBuffer, BSGraphics::VertexShader * apVShader, BSGraphics::AlphaBlendMode aeAlphaBlendMode, BSGraphics::AlphaBlendWriteMode aeWriteMode, const char * apVertexConstantBuffer, unsigned int aVertexConstantBufferSize, const char * apPixelConstantBuffer, unsigned int aPixelConstantBufferSize, unsigned int aBoneSize);
    void CleanupCommandBuffer(char * apBuffer);
    char * GetCommandBufferVSConstantBuffer(char * apBuffer);
    char * GetCommandBufferVSBoneConstantBuffer(char * apBuffer);
    char * GetCommandBufferVSBonePrevConstantBuffer(char * apBuffer);
    void BuildDynamicTriShapeData(BSGraphics::DynamicTriShapeData & arDynTriShapeData, unsigned int aDynamicDataSize);
    void CleanupDynamicTriShapeData(BSGraphics::DynamicTriShapeData & arDynTriShapeData);
    static const BSFixedString & QTimerFrameDuration();
    void StartGPUTimer(const BSFixedString & arNameC);
    void StopGPUTimer(const BSFixedString & arNameC);
    bool GetGPUTimerDelta(const BSFixedString & arNameC, unsigned __int64 & aruiDelta) const;
    bool GetGPUTimerFrequency(unsigned __int64 & aruiFrequency) const;
    bool GetGPUTimerDuration(const BSFixedString & arNameC, float & arfDuration) const;
    BSGraphics::Context * CreateContext(bool aCreateDeferredContext, bool aCreateComputeContext, bool aCreateAsyncComputeDeviceContext, unsigned __int64 aDynamicBufferHeapSize, bool aUseFastSemantics);
    void DestroyContext(BSGraphics::Context * apContext);
    void SetContext(BSGraphics::Context * apContext);
    void ResetContext();
    void SubmitContext();
    void CopyInheritableState(BSGraphics::Context *);
    void CleanSharedState();
    void ExportCmdBuffer(BSGraphics::CmdBuffer &);
    void CommitCmdBuffer(BSGraphics::CmdBuffer &);
    void BeginBatchCommitCmdBuffer();
    void EndBatchCommitCmdBuffer();
    BSGraphics::TextureStreamData * CreateTextureStreamData(const BSTextureStreamer::ChunkDesc * apChunkA, const unsigned int * apuiUncompressedSizesA, unsigned int auiChunkCount, unsigned int auiDataFileIndex);
    static bool IsFormatSRGB(unsigned int auiFormat);
    static void SetSRGB(BSGraphics::TextureHeader & arHeader, bool abSRGB);
    void SetPosAdjust(const NiPoint3 & arPos) const;
    const NiPoint3A & QPosAdjust() const;
    void SetPreviousPosAdjust(const NiPoint3 & arPos) const;
    const NiPoint3A & QPreviousPosAdjust() const;
    BSGraphics::ViewData & QViewData();
    const BSGraphics::ViewData & QViewData() const;
    void Set1stPersonProjMatrix(const DirectX::XMMATRIX & arProjMat);
    BSGraphics::RendererData & QData();
    bool IsBufferWritePending(BSGraphics::StructuredBuffer & arStructuredBuffer);
    void CopyDSTargetToDSTarget(unsigned int, unsigned int);
protected:
    unsigned int CreateRenderTarget(int aId, const wchar_t * apName, const BSGraphics::RenderTargetProperties & aProperties);
    unsigned int CreateDepthStencilTarget(int aId, const wchar_t * apName, const BSGraphics::DepthStencilTargetProperties & aProperties);
    unsigned int CreateCubeMapRenderTarget(int aId, const wchar_t * apName, const BSGraphics::CubeMapRenderTargetProperties & aProperties);
    void DestroyRenderTarget(unsigned int aTarget);
    void DestroyDepthStencilTarget(unsigned int aTarget);
    void DestroyCubeMapRenderTarget(unsigned int aTarget);
    void SetRenderTarget(BSGraphics::RendererShadowState & arShadowState, unsigned int auiIndex, int aiTarget, BSGraphics::SetRenderTargetMode aeMode);
    void SetDepthStencilTarget(BSGraphics::RendererShadowState & arShadowState, int auiTarget, BSGraphics::SetRenderTargetMode aeMode, int aiSlice, bool abUseHTILE);
    void SetCubeMapRenderTarget(BSGraphics::RendererShadowState & arShadowState, int aiTarget, BSGraphics::SetRenderTargetMode aeMode, int aiView);
    void SetTextureRenderTarget(unsigned int auiStage, int aiRenderTarget, bool abCopy);
    void SetTextureRenderTarget(unsigned int auiStage, int aiRenderTarget, BSGraphics::TextureAddressMode aeMode, bool abCopy);
    void SetTextureDepth(unsigned int auiStage, int aiDepthStencilTarget);
    void SetTextureDepth(unsigned int auiStage, int aiDepthStencilTarget, BSGraphics::TextureAddressMode aeMode);
    void SetTextureStencil(unsigned int auiStage, int aiDepthStencilTarget);
    void SetTextureStencil(unsigned int auiStage, int aiDepthStencilTarget, BSGraphics::TextureAddressMode aeMode);
    void SetTextureCubeMapRenderTarget(unsigned int auiStage, int aiRenderTarget);
    void SetTextureCubeMapRenderTarget(unsigned int, int, BSGraphics::TextureAddressMode);
    void SetVSTextureRenderTarget(unsigned int auiStage, int aiRenderTarget, bool abCopy);
    void SetVSTextureRenderTarget(unsigned int auiStage, int aiRenderTarget, BSGraphics::TextureAddressMode aeMode, bool abCopy);
    void SetVSTextureDepthStencil(unsigned int auiStage, int aiDepthStencilTarget);
    void SetVSTextureDepthStencil(unsigned int auiStage, int aiDepthStencilTarget, BSGraphics::TextureAddressMode aeMode);
    void SetCSTextureRenderTarget(unsigned int auiStage, unsigned int aiRenderTarget, bool abCopy);
    void SetCSTextureDepthStencil(unsigned int auiStage, int aiDepthStencilTarget);
    void SetCSTextureDepthStencilHTILE(unsigned int, int);
    void SetCSUnorderedAccessTarget(unsigned int auiIndex, int auiTarget);
    void DecompressDepthStencilTarget(unsigned int auiTarget);
    void ResummarizeHTileDepthStencilTarget(unsigned int aTarget);
    void SaveRenderTargetToFile(unsigned int auiTarget, const char * apFilename, BSGraphics::TextureFileFormat eFormat, bool abSaveAlphaChannel);
    BSGraphics::Texture * SaveRenderTargetToTexture(unsigned int auiTarget, bool abForceSRGB, bool abMipMaps, BSGraphics::Usage aeUsage);
    void CopyRenderTargetToRenderTargetCopy(unsigned int auiTarget, unsigned int auiTargetCopy);
    void AliasRenderTarget(unsigned int auiTargetSrc, unsigned int auiTargetAlias);
    void CopyRenderTargetToTexture(unsigned int auiTarget, BSGraphics::Texture * apTexture, bool abMipMaps, bool acceptSrgbConversion);
    void CopyRenderTargetToClipboard(unsigned int auiTarget);
    void GenerateMipsForRenderTarget(unsigned int auiTarget);
    void BeginAsyncRenderTargetCopy(const unsigned int);
    void EndAsyncRenderTargetCopy(const unsigned int);
    void SyncRenderTarget(const unsigned int auiTargetC, const unsigned int auiSlotC);
    void SyncDepthTarget(const unsigned int auiDepthTargetC);
public:
    static void SetContextRollOptimEnabled(const bool abContextRollOptim) { bContextRollOptimEnabledS = abContextRollOptim; }
    static const bool QContextRollOptimEnabled() { return bContextRollOptimEnabledS; }
protected:
    static bool bContextRollOptimEnabledS;
private:
    bool bSkipNextPresent;  // 0x0
public:
    void (*ResetRenderTargets)();  // 0x8
private:
    BSGraphics::RendererData Data;  // 0x10
#ifdef BETAVERSION
public:
    void SynchronizeCPUGPUData(BSGraphics::TriShape *apShape);
    BSGraphics::VertexShader *CompileVertexShaderFromBuffer(const char *apBuffer, unsigned __int64 auiBufferSize);
    BSGraphics::VertexShader *CompileVertexShaderFromBuffer(const char *apBuffer, unsigned int auiBufferSize, const char *apFilename, const char *apShaderName, const BSGraphics::ShaderMacro *apMacros, unsigned int auiID, unsigned int auiConstantCount, const char * (*apConstantNameFunc)(unsigned int));
    BSGraphics::HullShader *CompileHullShaderFromBuffer(const char *apBuffer, unsigned int auiBufferSize, const char *apFilename, const char *apShaderName, const BSGraphics::ShaderMacro *apMacros, unsigned int auiID, unsigned int auiConstantCount, const char * (*apConstantNameFunc)(unsigned int));
    BSGraphics::DomainShader *CompileDomainShaderFromBuffer(const char *apBuffer, unsigned int auiBufferSize, const char *apFilename, const char *apShaderName, const BSGraphics::ShaderMacro *apMacros, unsigned int auiID, unsigned int auiConstantCount, const char * (*apConstantNameFunc)(unsigned int));
    BSGraphics::PixelShader *CompilePixelShaderFromBuffer(const char *apBuffer, unsigned __int64 auiBufferSize);
    BSGraphics::PixelShader *CompilePixelShaderFromBuffer(const char *apBuffer, unsigned int auiBufferSize, const char *apFilename, const char *apShaderName, const BSGraphics::ShaderMacro *apMacros, unsigned int auiID, unsigned int auiConstantCount, const char * (*apConstantNameFunc)(unsigned int));
    BSGraphics::ComputeShader *CompileComputeShaderFromBuffer(const char *apBuffer, unsigned int auiBufferSize, const char *apFilename, const char *apShaderName, const BSGraphics::ShaderMacro *apMacros, unsigned int auiID, unsigned int auiConstantCount, const char * (*apConstantNameFunc)(unsigned int));
    void SetCurrentRenderStatsGroup(unsigned int aRSG);
    unsigned int QCurrentRenderStatsGroup() const;
    void SetRenderStatsGroup(BSGraphics::RenderStatsGroup aeRSG);
    void ClearRenderStats();
    void ClearRenderStats(BSGraphics::RenderStatsEntry *apRenderStatsA);
    BSGraphics::RenderStatsEntry *GetRenderStatsTotal();
    BSGraphics::RenderStatsEntry *GetRenderStatsTotal(BSGraphics::RenderStatsEntry *apRenderStatsA);
    void AddRenderStats(unsigned int aTriCount);
    void AddRenderStats(BSGraphics::RenderStatsEntry *apRenderStatsA, unsigned int aTriCount);
    void SetRenderStatsTextureMemory(unsigned __int64);
    void SetRenderStatsTextureMemory(BSGraphics::RenderStatsEntry *, unsigned __int64);
    void AppendRenderStats(const BSGraphics::RenderStatsEntry *);
    void AppendRenderStats(const BSGraphics::RenderStatsEntry *, BSGraphics::RenderStatsEntry *);
    BSGraphics::RenderStatsEntry *QRenderStats(BSGraphics::RenderStatsGroup aRSG);
    void SetPresentInterval(unsigned int aInterval);
#endif
};

}  // namespace BSGraphics

#include "bsgraphics/win32/bsgraphicsrenderer.inl"

#ifdef BETAVERSION
namespace BSGraphics {

struct AutoDebugMarker {
    AutoDebugMarker(const char *apName);
    ~AutoDebugMarker();
};

}  // namespace BSGraphics
#endif

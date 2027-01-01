#pragma once

class BSDynamicLines;
class BSDynamicTriShape;
class BSLines;
class BSMeshLODTriShape;
class BSMultiStreamInstanceTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class IRendererResourceManager;
class NiAVObject;
class NiColorA;
class NiDefaultAVObjectPalette;
class NiNode;
class NiPick;
class NiPoint2;
class NiPoint3;
class NiShadeProperty;
class NiStream;
class NiTexture;
namespace BSGraphics { class Texture; }

class IRendererResourceManager {
public:
    struct FadeNodeSettings {
        const float * pFadeOutMultiplierAddr;  // 0x0
        const float * pMeshLODLevel1FadeAddr;  // 0x8
        const float * pMeshLODLevel2FadeAddr;  // 0x10
        float fDistanceMultiplier;  // 0x18
        float fMeshLODFadePercent;  // 0x1c
        float fMeshLODFadeTime;  // 0x20
        float fFadeOutAlphaThreshold;  // 0x24
        float fFadeInAlphaThreshold;  // 0x28
        float fMaxFadeIncrement;  // 0x2c
        float fActorAlphaFadeSeconds;  // 0x30
        float fFadeInTime;  // 0x34
        float fFadeOutTime;  // 0x38
        float fMeshLODFadeBound;  // 0x3c
        int iFadeCounter;  // 0x40
        unsigned int uiFadeEnabled;  // 0x44
        unsigned int uiDrawFadeEnabled;  // 0x48
    };
    virtual ~IRendererResourceManager();
    virtual void * CreateTriShape(NiStream &, unsigned __int64, unsigned int, unsigned int, char *&) = 0;
    virtual BSTriShape * CreateTriShape(unsigned int, unsigned int, NiPoint3 *, NiPoint2 *, NiColorA *, unsigned short *) = 0;
    virtual BSTriShape * CreateTriShape(unsigned int, unsigned short *, unsigned int, NiPoint3 *, NiPoint2 *, NiColorA *, NiPoint3 *, NiPoint3 *, NiPoint3 *, NiColorA *, NiColorA *, unsigned char *, NiColorA *, NiColorA *, float *, bool) = 0;
    virtual void * CreateTriShapeRendererData(void *, unsigned __int64, unsigned short *, unsigned int) = 0;
    virtual BSSubIndexTriShape * CreateSubIndexTriShape(unsigned int, unsigned int, unsigned short *, unsigned int, NiPoint3 *, NiPoint2 *, NiColorA *, NiPoint3 *, NiPoint3 *, NiPoint3 *, NiColorA *, NiColorA *, unsigned char *, NiColorA *, NiColorA *, float *) = 0;
    virtual void IncRefTriShape(void *) = 0;
    virtual void DecRefTriShape(void *) = 0;
    virtual BSDynamicTriShape * CreateDynamicTriShape(unsigned int, unsigned int, unsigned int, NiPoint3 *, NiPoint2 *, NiColorA *, unsigned short *) = 0;
    virtual BSDynamicTriShape * CreateDynamicTriShape(unsigned int, unsigned int, unsigned short *, unsigned int, NiPoint3 *, NiPoint2 *, NiColorA *, NiPoint3 *, NiPoint3 *, NiPoint3 *, NiColorA *, NiColorA *, unsigned char *, NiColorA *, NiColorA *, float *) = 0;
    virtual void IncRefDynamicTriShape(void *) = 0;
    virtual void DecRefDynamicTriShape(void *) = 0;
    virtual void ConvertBSTriShapeToBSDynamicTriShape(NiNode *, NiDefaultAVObjectPalette *) = 0;
    virtual void ApplyMaterials(NiAVObject *) = 0;
    virtual void SetTriShapeStreamDynamicFlags(unsigned int) = 0;
    virtual void * CreateParticleShape() = 0;
    virtual void IncRefParticleShape(void *) = 0;
    virtual void DecRefParticleShape(void *) = 0;
    virtual BSLines * CreateLineShape(unsigned int, unsigned short *, unsigned int, NiPoint3 *, NiPoint2 *, NiColorA *, NiPoint3 *, NiPoint3 *, NiPoint3 *, NiColorA *, NiColorA *, unsigned char *, NiColorA *, NiColorA *, float *) = 0;
    virtual BSDynamicLines * CreateDynamicLineShape(unsigned int, unsigned int, unsigned short *, unsigned int, NiPoint3 *, NiPoint2 *, NiColorA *, NiPoint3 *, NiPoint3 *, NiPoint3 *, NiColorA *, NiColorA *, unsigned char *, NiColorA *, NiColorA *, float *) = 0;
    virtual void * CreateDynamicLineShape(NiStream &, unsigned __int64, unsigned int, unsigned int) = 0;
    virtual BSDynamicLines * CreateDynamicLineShape(unsigned int, unsigned int, unsigned int, NiPoint3 *, NiPoint2 *, NiColorA *, unsigned short *) = 0;
    virtual void IncRefLines(void *) = 0;
    virtual void DecRefLines(void *) = 0;
    virtual void IncRefDynamicLines(void *) = 0;
    virtual void DecRefDynamicLines(void *) = 0;
    virtual void LoadTexture(NiTexture *) = 0;
    virtual void CreateStreamingTexture(NiTexture *, const void *, void *) = 0;
    virtual bool ReadStreamingTextureData(NiTexture *, void *) = 0;
    virtual bool CreateStreamingTextureArraySlice(NiTexture *, const void *, void *, unsigned int) = 0;
    virtual bool ReadStreamingTextureDataToArraySlice(NiTexture *, void *, unsigned int) = 0;
    virtual void FinishStreamingTexture(NiTexture *) = 0;
    virtual void IncRefTexture(BSGraphics::Texture *) = 0;
    virtual void DecRefTexture(BSGraphics::Texture *) = 0;
    virtual void GetTextureWidthHeight(NiTexture *, unsigned int &, unsigned int &) = 0;
    virtual unsigned int GetTextureFormat(NiTexture *) = 0;
    virtual bool UpdateTextureToDesiredMipLevel(NiTexture *, unsigned int &) = 0;
    virtual void LoadUpgradeTextureData(NiTexture *) = 0;
    virtual bool UpdateStreamingTextureToDesiredMipLevel(NiTexture *, unsigned int &, void *, void *) = 0;
    virtual void FinishStreamingTextureUpgade(NiTexture *) = 0;
    virtual void * CreateVertexBuffer(unsigned int &, void *, unsigned int, unsigned __int64) = 0;
    virtual void DecRefVertexBuffer(void *) = 0;
    virtual NiShadeProperty * CreateDefaultEffectShaderProperty(bool, bool) = 0;
    virtual BSMeshLODTriShape * CreateMeshLODTriShape(BSTriShape *, unsigned int *, unsigned int) = 0;
    virtual BSMeshLODTriShape * CreateMeshLODTriShape(unsigned int *, unsigned int, unsigned __int64, unsigned int, unsigned int, void *) = 0;
    virtual unsigned int UpdateIndexBufferForInstancing(BSMultiStreamInstanceTriShape *, unsigned int) = 0;
    virtual bool FindIntersectionsTriShapeFastPath(const NiPoint3 &, const NiPoint3 &, NiPick &, BSTriShape *) = 0;
    virtual void CreateTangentSpace(unsigned int, unsigned short *, unsigned int, NiPoint3 *, NiPoint2 *, NiPoint3 *, NiPoint3 *, NiPoint3 *) = 0;
    virtual float GetShaderFrameCount() = 0;
    virtual float GetShaderTimerDelta() = 0;
    virtual void GetFadeNodeSettings(IRendererResourceManager::FadeNodeSettings &) = 0;
    virtual void GetCameraVectors(NiPoint3 &, NiPoint3 &, NiPoint3 &) = 0;
    static IRendererResourceManager * pInstance;
};

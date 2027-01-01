#pragma once
#include "gamebryo/corelibs/nimain/irendererresourcemanager.h"

class BSDynamicLines;
class BSDynamicTriShape;
class BSLines;
class BSMeshLODTriShape;
class BSMultiStreamInstanceTriShape;
class BSSubIndexTriShape;
class BSTriShape;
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

class BSShaderResourceManager : public IRendererResourceManager {
    virtual BSTriShape * CreateTriShape(unsigned int auiNumTriangles, unsigned short * apIndices, unsigned int auiNumVertices, NiPoint3 * apPositions, NiPoint2 * apTexCoords0, NiColorA * apTexCoords1, NiPoint3 * apNormals, NiPoint3 * apBinormals, NiPoint3 * apTangents, NiColorA * apColors, NiColorA * apSkinBoneWeights, unsigned char * apSkinBoneIndices, NiColorA * apLandscapeData1, NiColorA * apLandscapeData2, float * apEyeData, bool aGeneratePositionData);
    virtual BSTriShape * CreateTriShape(unsigned int auiNumTriangles, unsigned int auiNumVertices, NiPoint3 * apPositions, NiPoint2 * apTexCoords, NiColorA * apColors, unsigned short * apIndices);
    virtual void * CreateTriShape(NiStream & kStream, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiIndexCount, char *& apDynData);
    virtual void * CreateTriShapeRendererData(void * apVertexBuffer, unsigned __int64 auiVertexDesc, unsigned short * apIndices, unsigned int auiIndexCount);
    virtual BSSubIndexTriShape * CreateSubIndexTriShape(unsigned int auiNumTriangles, unsigned int auiNumSegments, unsigned short * apIndices, unsigned int auiNumVertices, NiPoint3 * apPositions, NiPoint2 * apTexCoords0, NiColorA * apTexCoords1, NiPoint3 * apNormals, NiPoint3 * apBinormals, NiPoint3 * apTangents, NiColorA * apColors, NiColorA * apSkinBoneWeights, unsigned char * apSkinBoneIndices, NiColorA * apLandscapeData1, NiColorA * apLandscapeData2, float * apEyeData);
    virtual void IncRefTriShape(void * apRendererData);
    virtual void DecRefTriShape(void * apRendererData);
    virtual BSDynamicTriShape * CreateDynamicTriShape(unsigned int auiDynamicFlags, unsigned int auiNumTriangles, unsigned short * apIndices, unsigned int auiNumVertices, NiPoint3 * apPositions, NiPoint2 * apTexCoords0, NiColorA * apTexCoords1, NiPoint3 * apNormals, NiPoint3 * apBinormals, NiPoint3 * apTangents, NiColorA * apColors, NiColorA * apSkinBoneWeights, unsigned char * apSkinBoneIndices, NiColorA * apLandscapeData1, NiColorA * apLandscapeData2, float * apEyeData);
    virtual BSDynamicTriShape * CreateDynamicTriShape(unsigned int auiDynamicFlags, unsigned int auiNumTriangles, unsigned int auiNumVertices, NiPoint3 * apPositions, NiPoint2 * apTexCoords, NiColorA * apColors, unsigned short * apIndices);
    virtual void IncRefDynamicTriShape(void * apRendererData);
    virtual void DecRefDynamicTriShape(void * apRendererData);
    virtual void ConvertBSTriShapeToBSDynamicTriShape(NiNode * apRoot, NiDefaultAVObjectPalette * apObjectPal);
    virtual void ApplyMaterials(NiAVObject * apRoot);
    virtual void SetTriShapeStreamDynamicFlags(unsigned int auiFlags);
    virtual void * CreateParticleShape();
    virtual void IncRefParticleShape(void * apRendererData);
    virtual void DecRefParticleShape(void * apRendererData);
    virtual BSLines * CreateLineShape(unsigned int auiNumLines, unsigned short * apIndices, unsigned int auiNumVertices, NiPoint3 * apPositions, NiPoint2 * apTexCoords0, NiColorA * apTexCoords1, NiPoint3 * apNormals, NiPoint3 * apBinormals, NiPoint3 * apTangents, NiColorA * apColors, NiColorA * apSkinBoneWeights, unsigned char * apSkinBoneIndices, NiColorA * apLandscapeData1, NiColorA * apLandscapeData2, float * apEyeData);
    virtual BSDynamicLines * CreateDynamicLineShape(unsigned int auiDynamicFlags, unsigned int auiNumLines, unsigned int auiNumVertices, NiPoint3 * apPositions, NiPoint2 * apTexCoords, NiColorA * apColors, unsigned short * apIndices);
    virtual void * CreateDynamicLineShape(NiStream & kStream, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiIndexCount);
    virtual BSDynamicLines * CreateDynamicLineShape(unsigned int auiDynamicFlags, unsigned int auiNumLines, unsigned short * apIndices, unsigned int auiNumVertices, NiPoint3 * apPositions, NiPoint2 * apTexCoords0, NiColorA * apTexCoords1, NiPoint3 * apNormals, NiPoint3 * apBinormals, NiPoint3 * apTangents, NiColorA * apColors, NiColorA * apSkinBoneWeights, unsigned char * apSkinBoneIndices, NiColorA * apLandscapeData1, NiColorA * apLandscapeData2, float * apEyeData);
    virtual void IncRefLines(void * apRendererData);
    virtual void DecRefLines(void * apRendererData);
    virtual void IncRefDynamicLines(void * apRendererData);
    virtual void DecRefDynamicLines(void * apRendererData);
    virtual void LoadTexture(NiTexture * apTexture);
    virtual void CreateStreamingTexture(NiTexture * apTexture, const void * apUserDataIn, void * apUserDataOut);
    virtual bool ReadStreamingTextureData(NiTexture * apTexture, void * apUserDataIn);
    virtual bool CreateStreamingTextureArraySlice(NiTexture * apTexture, const void * apUserDataIn, void * apUserDataOut, unsigned int auiSlice);
    virtual bool ReadStreamingTextureDataToArraySlice(NiTexture * apTexture, void * apUserDataIn, unsigned int auiSlice);
    virtual void FinishStreamingTexture(NiTexture * apTexture);
    virtual void IncRefTexture(BSGraphics::Texture * apRendererData);
    virtual void DecRefTexture(BSGraphics::Texture * apRendererData);
    virtual void GetTextureWidthHeight(NiTexture * apTexture, unsigned int & auiWidth, unsigned int & auiHeight);
    virtual unsigned int GetTextureFormat(NiTexture * apTexture);
    virtual bool UpdateTextureToDesiredMipLevel(NiTexture * apTexture, unsigned int & aruiOldLevel);
    virtual void LoadUpgradeTextureData(NiTexture * apTexture);
    virtual bool UpdateStreamingTextureToDesiredMipLevel(NiTexture * apTexture, unsigned int & aruiOldLevel, void * apUserData0, void * apUserData1);
    virtual void FinishStreamingTextureUpgade(NiTexture * apTexture);
    virtual void * CreateVertexBuffer(unsigned int & auiDataSize, void * apData, unsigned int auiStride, unsigned __int64 auiVertexDesc);
    virtual void DecRefVertexBuffer(void * apRendererData);
    virtual NiShadeProperty * CreateDefaultEffectShaderProperty(bool abVertexColors, bool abSkinned);
    virtual BSMeshLODTriShape * CreateMeshLODTriShape(unsigned int * apLevels, unsigned int auiNumLevels, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiTriangleCount, void * apRendererData);
    virtual BSMeshLODTriShape * CreateMeshLODTriShape(BSTriShape * apTriShape, unsigned int * apLevels, unsigned int auiNumLevels);
    virtual void CreateTangentSpace(unsigned int auiNumTriangles, unsigned short * apIndices, unsigned int auiNumVertices, NiPoint3 * apPositions, NiPoint2 * apTexCoords, NiPoint3 * apNormals, NiPoint3 * apBinormals_out, NiPoint3 * apTangents_out);
    virtual unsigned int UpdateIndexBufferForInstancing(BSMultiStreamInstanceTriShape * apTrishape, unsigned int auiMaxInstances);
    virtual bool FindIntersectionsTriShapeFastPath(const NiPoint3 & aOrigin, const NiPoint3 & aDir, NiPick & aPick, BSTriShape * apTriShape);
    virtual float GetShaderFrameCount();
    virtual float GetShaderTimerDelta();
    virtual void GetFadeNodeSettings(IRendererResourceManager::FadeNodeSettings & aSettings);
    virtual void GetCameraVectors(NiPoint3 & arUp, NiPoint3 & arRight, NiPoint3 & arDir);
#ifdef BETAVERSION
    virtual void ConvertNiGeometry(NiAVObject *, bool);
#endif
};

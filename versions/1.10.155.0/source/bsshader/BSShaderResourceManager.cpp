#include "bscore/memorymanager.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmain/bsmultistreaminstancetrishape.h"
#include "bsmain/bstexturestreamer.local.h"
#include "bsshader/bsshaderdata.h"
#include "bsshader/bsshaderresourcemanager.h"
#include "bsshader/shaders/bseffectshaderproperty.h"
#include "gamebryo/corelibs/nicollision/nipick.h"
#include "gamebryo/corelibs/nimain/bsdynamiclines.h"
#include "gamebryo/corelibs/nimain/bsdynamictrishape.h"
#include "gamebryo/corelibs/nimain/bslines.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nishadeproperty.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitexture.h"

namespace BSGraphics { namespace Utility { void CreateTangentSpace(unsigned int, unsigned short *, unsigned int, NiPoint3 *, NiPoint2 *, NiPoint3 *, NiPoint3 *, NiPoint3 *); } }
namespace BSGraphics { extern Renderer gRenderer; }
namespace BSGraphics { namespace Utility { BSTriShape *CreateTriShape(unsigned int, unsigned short *, unsigned int, NiPoint3 *, NiPoint2 *, NiColorA *, NiPoint3 *, NiPoint3 *, NiPoint3 *, NiColorA *, NiColorA *, unsigned char *, NiColorA *, NiColorA *, float *, bool); } }
namespace BSGraphics { namespace Utility { BSDynamicTriShape *CreateDynamicTriShape(unsigned int, unsigned int, unsigned short *, unsigned int, NiPoint3 *, NiPoint2 *, NiColorA *, NiPoint3 *, NiPoint3 *, NiPoint3 *, NiColorA *, NiColorA *, unsigned char *, NiColorA *, NiColorA *, float *); } }
namespace BSGraphics { namespace Utility { BSLines *CreateLineShape(unsigned int, unsigned short *, unsigned int, NiPoint3 *, NiPoint2 *, NiColorA *, NiPoint3 *, NiPoint3 *, NiPoint3 *, NiColorA *, NiColorA *, unsigned char *, NiColorA *, NiColorA *, float *); } }
namespace BSGraphics { namespace Utility { BSDynamicLines *CreateDynamicLineShape(unsigned int, unsigned int, unsigned short *, unsigned int, NiPoint3 *, NiPoint2 *, NiColorA *, NiPoint3 *, NiPoint3 *, NiPoint3 *, NiColorA *, NiColorA *, unsigned char *, NiColorA *, NiColorA *, float *); } }
namespace BSGraphics { namespace Utility { bool FindIntersectionsTriShapeFastPath(const NiPoint3 &, const NiPoint3 &, NiPick &, BSTriShape *); } }

#ifdef BETAVERSION
namespace BSGraphics { namespace Utility { void ConvertNiGeometryToBSGeometry(NiAVObject *, bool); } }
#endif

void *BSShaderResourceManager::CreateTriShape(NiStream &kStream, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount,
                                              unsigned int auiIndexCount, char *&apDynData) {
    return BSGraphics::gRenderer.CreateTriShape(kStream, auiVertexDesc, auiVertexCount, auiIndexCount, apDynData);
}

BSTriShape *BSShaderResourceManager::CreateTriShape(unsigned int auiNumTriangles, unsigned int auiNumVertices, NiPoint3 *apPositions,
                                                    NiPoint2 *apTexCoords, NiColorA *apColors, unsigned short *apIndices) {
    return BSGraphics::Utility::CreateTriShape(auiNumTriangles, apIndices, auiNumVertices, apPositions, apTexCoords, 0, 0, 0, 0, apColors,
        0, 0, 0, 0, 0, false);
}

BSTriShape *BSShaderResourceManager::CreateTriShape(unsigned int auiNumTriangles, unsigned short *apIndices, unsigned int auiNumVertices,
                                                    NiPoint3 *apPositions, NiPoint2 *apTexCoords0, NiColorA *apTexCoords1,
                                                    NiPoint3 *apNormals, NiPoint3 *apBinormals, NiPoint3 *apTangents, NiColorA *apColors,
                                                    NiColorA *apSkinBoneWeights, unsigned char *apSkinBoneIndices,
                                                    NiColorA *apLandscapeData1, NiColorA *apLandscapeData2, float *apEyeData,
                                                    bool aGeneratePositionData) {
    return BSGraphics::Utility::CreateTriShape(auiNumTriangles, apIndices, auiNumVertices, apPositions, apTexCoords0, apTexCoords1,
        apNormals, apBinormals, apTangents, apColors, apSkinBoneWeights, apSkinBoneIndices, apLandscapeData1, apLandscapeData2, apEyeData,
        aGeneratePositionData);
}

void *BSShaderResourceManager::CreateTriShapeRendererData(void *apVertexBuffer, unsigned __int64 auiVertexDesc, unsigned short *apIndices,
                                                          unsigned int auiIndexCount) {
    return BSGraphics::gRenderer.CreateTriShape(static_cast<BSGraphics::VertexBuffer *>(apVertexBuffer), auiVertexDesc, apIndices,
        auiIndexCount);
}

void BSShaderResourceManager::IncRefTriShape(void *apRendererData) {
    BSGraphics::gRenderer.IncRef(static_cast<BSGraphics::TriShape *>(apRendererData));
}

void BSShaderResourceManager::DecRefTriShape(void *apRendererData) {
    BSGraphics::gRenderer.DecRef(static_cast<BSGraphics::TriShape *>(apRendererData));
}

BSDynamicTriShape *BSShaderResourceManager::CreateDynamicTriShape(unsigned int auiDynamicFlags, unsigned int auiNumTriangles,
                                                                  unsigned int auiNumVertices, NiPoint3 *apPositions,
                                                                  NiPoint2 *apTexCoords, NiColorA *apColors, unsigned short *apIndices) {
    return BSGraphics::Utility::CreateDynamicTriShape(auiDynamicFlags, auiNumTriangles, apIndices, auiNumVertices, apPositions,
        apTexCoords, 0, 0, 0, 0, apColors, 0, 0, 0, 0, 0);
}

void BSShaderResourceManager::IncRefDynamicTriShape(void *apRendererData) {
    BSGraphics::gRenderer.IncRef(static_cast<BSGraphics::DynamicTriShape *>(apRendererData));
}

void BSShaderResourceManager::DecRefDynamicTriShape(void *apRendererData) {
    BSGraphics::gRenderer.DecRef(static_cast<BSGraphics::DynamicTriShape *>(apRendererData));
}

#ifdef BETAVERSION
void BSShaderResourceManager::ConvertNiGeometry(NiAVObject *apRoot, bool abFacegen) {
    BSGraphics::Utility::ConvertNiGeometryToBSGeometry(apRoot, abFacegen);
}
#endif

void BSShaderResourceManager::ApplyMaterials(NiAVObject *apRoot) {
    BSShaderData::ApplyMaterials(apRoot);
}

void BSShaderResourceManager::SetTriShapeStreamDynamicFlags(unsigned int auiFlags) {
    BSGraphics::gRenderer.SetTriShapeStreamDynamicFlags(auiFlags);
}

void *BSShaderResourceManager::CreateParticleShape() {
    return 0;
}

void BSShaderResourceManager::IncRefParticleShape(void *apRendererData) {}

void BSShaderResourceManager::DecRefParticleShape(void *apRendererData) {}

BSLines *BSShaderResourceManager::CreateLineShape(unsigned int auiNumLines, unsigned short *apIndices, unsigned int auiNumVertices,
                                                  NiPoint3 *apPositions, NiPoint2 *apTexCoords0, NiColorA *apTexCoords1,
                                                  NiPoint3 *apNormals, NiPoint3 *apBinormals, NiPoint3 *apTangents, NiColorA *apColors,
                                                  NiColorA *apSkinBoneWeights, unsigned char *apSkinBoneIndices,
                                                  NiColorA *apLandscapeData1, NiColorA *apLandscapeData2, float *apEyeData) {
    return BSGraphics::Utility::CreateLineShape(auiNumLines, apIndices, auiNumVertices, apPositions, apTexCoords0, apTexCoords1, apNormals,
        apBinormals, apTangents, apColors, apSkinBoneWeights, apSkinBoneIndices, apLandscapeData1, apLandscapeData2, apEyeData);
}

void *BSShaderResourceManager::CreateDynamicLineShape(NiStream &kStream, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount,
                                                      unsigned int auiIndexCount) {
    return BSGraphics::gRenderer.CreateDynamicLineShape(kStream, auiVertexDesc, auiVertexCount, auiIndexCount);
}

BSDynamicLines *BSShaderResourceManager::CreateDynamicLineShape(unsigned int auiDynamicFlags, unsigned int auiNumLines,
                                                                unsigned int auiNumVertices, NiPoint3 *apPositions, NiPoint2 *apTexCoords,
                                                                NiColorA *apColors, unsigned short *apIndices) {
    return BSGraphics::Utility::CreateDynamicLineShape(auiDynamicFlags, auiNumLines, apIndices, auiNumVertices, apPositions, apTexCoords,
        0, 0, 0, 0, apColors, 0, 0, 0, 0, 0);
}

void BSShaderResourceManager::IncRefDynamicLines(void *apRendererData) {
    BSGraphics::gRenderer.IncRef(static_cast<BSGraphics::DynamicLineShape *>(apRendererData));
}

void BSShaderResourceManager::DecRefDynamicLines(void *apRendererData) {
    BSGraphics::gRenderer.DecRef(static_cast<BSGraphics::DynamicLineShape *>(apRendererData));
}

void BSShaderResourceManager::IncRefLines(void *apRendererData) {
    BSGraphics::gRenderer.IncRef(static_cast<BSGraphics::LineShape *>(apRendererData));
}

void BSShaderResourceManager::DecRefLines(void *apRendererData) {
    BSGraphics::gRenderer.DecRef(static_cast<BSGraphics::LineShape *>(apRendererData));
}

bool BSShaderResourceManager::ReadStreamingTextureData(NiTexture *apTexture, void *apUserDataIn) {
    if (apTexture->QRendererTexture())
        return BSGraphics::gRenderer.ReadStreamingTextureData(apTexture->QRendererTexture(),
            *static_cast<BSTextureStreamer::Stream *>(apUserDataIn));
    return false;
}

bool BSShaderResourceManager::ReadStreamingTextureDataToArraySlice(NiTexture *apTexture, void *apUserDataIn, unsigned int auiSlice) {
    if (apTexture->QRendererTexture())
        return BSGraphics::gRenderer.ReadStreamingTextureDataToArraySlice(apTexture->QRendererTexture(),
            *static_cast<BSTextureStreamer::Stream *>(apUserDataIn), auiSlice);
    return false;
}

void BSShaderResourceManager::IncRefTexture(BSGraphics::Texture *apRendererData) {
    BSGraphics::gRenderer.IncRef(apRendererData);
}

void BSShaderResourceManager::DecRefTexture(BSGraphics::Texture *apRendererData) {
    BSGraphics::gRenderer.DecRef(apRendererData);
}

void BSShaderResourceManager::GetTextureWidthHeight(NiTexture *apTexture, unsigned int &auiWidth, unsigned int &auiHeight) {
    if (apTexture->QRendererTexture()) {
        BSGraphics::gRenderer.GetTextureDimensions(apTexture->QRendererTexture(), auiWidth, auiHeight);
    } else {
        auiWidth = 0;
        auiHeight = 0;
    }
}

unsigned int BSShaderResourceManager::GetTextureFormat(NiTexture *apTexture) {
    if (apTexture->QRendererTexture())
        return BSGraphics::gRenderer.GetTextureFormat(apTexture->QRendererTexture());
    return 0;
}

void *BSShaderResourceManager::CreateVertexBuffer(unsigned int &auiDataSize, void *apData, unsigned int auiStride,
                                                  unsigned __int64 auiVertexDesc) {
    return BSGraphics::gRenderer.CreateVertexBuffer(auiDataSize, apData, auiStride, auiVertexDesc);
}

void BSShaderResourceManager::DecRefVertexBuffer(void *apRendererData) {
    BSGraphics::gRenderer.DecRef(static_cast<BSGraphics::VertexBuffer *>(apRendererData));
}

NiShadeProperty *BSShaderResourceManager::CreateDefaultEffectShaderProperty(bool abVertexColors, bool abSkinned) {
    BSEffectShaderProperty *pEffectShaderProperty = new BSEffectShaderProperty;
    pEffectShaderProperty->SetFlag(31, true);
    pEffectShaderProperty->SetFlag(32, true);
    pEffectShaderProperty->SetFlag(37, abVertexColors);
    pEffectShaderProperty->SetFlag(1, abSkinned);
    return pEffectShaderProperty;
}

void BSShaderResourceManager::CreateTangentSpace(unsigned int auiNumTriangles, unsigned short *apIndices, unsigned int auiNumVertices,
                                                 NiPoint3 *apPositions, NiPoint2 *apTexCoords, NiPoint3 *apNormals,
                                                 NiPoint3 *apBinormals_out, NiPoint3 *apTangents_out) {
    BSGraphics::Utility::CreateTangentSpace(auiNumTriangles, apIndices, auiNumVertices, apPositions, apTexCoords, apNormals,
        apBinormals_out, apTangents_out);
}

unsigned int BSShaderResourceManager::UpdateIndexBufferForInstancing(BSMultiStreamInstanceTriShape *apTrishape,
                                                                     unsigned int auiMaxInstances) {
    return BSGraphics::gRenderer.UpdateIndexBufferForInstancing(apTrishape, auiMaxInstances);
}

bool BSShaderResourceManager::FindIntersectionsTriShapeFastPath(const NiPoint3 &aOrigin, const NiPoint3 &aDir, NiPick &aPick,
                                                                BSTriShape *apTriShape) {
    return BSGraphics::Utility::FindIntersectionsTriShapeFastPath(aOrigin, aDir, aPick, apTriShape);
}

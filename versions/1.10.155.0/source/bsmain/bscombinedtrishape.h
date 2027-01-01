#pragma once
#include <directxmath.h>
#include "bscore/bsstaticarray.h"
#include "bscore/bstarray.h"
#include "bsmain/bstexturearray.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"

class BSCombinedTriShape;
class BSFixedString;
class BSTArrayHeapAllocator;
class NiCloningProcess;
class NiNode;
class NiObject;
class NiRTTI;
class NiStream;
class NiTexture;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSCombinedTriShapeUtil { struct CombineObjectsMaterialHandle; }
namespace BSGraphics { class StructuredBuffer; class Texture; }

class BSCombinedTriShape : public BSTriShape {
public:
    enum TexTypes : unsigned int {
        DIFFUSE,
        NORMAL,
        SPECULAR,
        GLOW,
        LOOKUP,
        TT_COUNT,
    };
    struct CombineObjectsMaterial {
        DirectX::XMFLOAT4 SpecularParam;
        DirectX::XMFLOAT4 EmitColor;
        DirectX::XMFLOAT4 WetnessControlSpec;
        DirectX::XMFLOAT4 WetnessControlReflect;
        unsigned int TexIndex[5];
        float LookupScale;
        float EnvMapScale;
    };
    struct TextureArrayDescription {
        void Initialize(unsigned int auiObjectCount);
        BSStaticArray<unsigned int> TexIndicesA;
        BSTextureArray::StaticTexture::LoadDesc *pLoadDescs;
        unsigned int uiDescCount;
        unsigned int uiMipCount;
        bool bIsSrgb;
    };
    struct TextureArrayInfo {
        void Initialize(unsigned int auiObjectCount);
        BSCombinedTriShape::TextureArrayDescription Descs[5];
    };
    class TextureFileNameArray : public BSIntrusiveRefCounted {
    public:
        TextureFileNameArray(unsigned int auiCount);
        ~TextureFileNameArray();
        void SetAt(unsigned int aIndex, const BSFixedString &arString);
        const BSFixedString &QAt(unsigned int) const;
    private:
        BSFixedString *pData;
    };
    struct WorldData {
        NiTransform NiLocalTransform;
        NiTransform CachedParentWorldTransform;
        NiTransform CachedParentPreviousWorldTransform;
        NiBound WorldBound;
        NiBound ModelBound;
        const NiNode *pParentNode;
    };
    struct CombinedData {
        float WorldData[24];
        float CubeMapIndex;
    };
    typedef BSTSmartPointer<BSCombinedTriShape::TextureFileNameArray, BSTSmartPointerIntrusiveRefCount> TextureFileNameArraySmartPtr;
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(BSCombinedTriShape *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
    BSCombinedTriShape(void *apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiTriangleCount, unsigned int auiNumObjects, unsigned int auiMaterialSize, void *apMaterialData, BSGraphics::Texture **apEnvMapTextures);
    BSCombinedTriShape();
    virtual ~BSCombinedTriShape();
    BSGraphics::StructuredBuffer * QDynamicDataBuffer() const { return pDynamicData; }
    BSGraphics::StructuredBuffer * QMaterialDataBuffer() const { return pMaterialData; }
    void SetTextureFileName(unsigned int aType, unsigned int aIndex, const BSFixedString &arFileName);
    const NiTexture *GetNiTexture(BSCombinedTriShape::TexTypes aTexType) const;
    NiTexture *GetNiTexture(BSCombinedTriShape::TexTypes aTexType) { return pStaticTextures[aTexType]; }
    void SetParentNode(const NiNode *aNode, unsigned int i) { WorldDatas[i].pParentNode = aNode; }
    void SetModelBound(const NiBound &aBound, unsigned int i);
    const BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator> &QWorldDatas() const;
    BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator> & QWorldDatas() { return WorldDatas; }
    virtual BSCombinedTriShape * IsBSCombinedTriShape() { return this; }
    const unsigned int QNumObjects() const { return uiNumObjects; }
    BSGraphics::Texture *GetEnvMapTexture(unsigned int idx) { return EnvMapArray[idx]; }
    void CheckModelBounds();
    void UpdateMaterialData(BSCombinedTriShape::TextureArrayInfo &arInfos);
    void SetSubGeomLocalTransform(const NiTransform &arTransformation, unsigned int aOffset);
    void UpdateCPUWorldBuffer();
    void SetupCombinedData();
    virtual void UpdateWorldBound();
    void SetCubeMapIdx(unsigned int aObjectId, float aCubeMapId) { pCombinedData[aObjectId].CubeMapIndex = aCubeMapId; }
    float QCubeMapIdx(unsigned int);
protected:
    void UpdateTransformations(const NiTransform &arTransform, const NiTransform &arPreviousTransform, unsigned int aShapeId);
public:
    static const NiRTTI ms_RTTI;
protected:
    BSTSmartPointer<BSCombinedTriShape::TextureFileNameArray, BSTSmartPointerIntrusiveRefCount> pTextureFileNames[5];
    NiPointer<BSTextureArray::StaticTexture> pStaticTextures[5];
    BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator> WorldDatas;
    BSCombinedTriShape::CombinedData *pCombinedData;
    BSGraphics::StructuredBuffer *pDynamicData;
    BSGraphics::StructuredBuffer *pMaterialData;
    BSCombinedTriShapeUtil::CombineObjectsMaterialHandle *pLocalMaterialData;
    unsigned int uiNumObjects;
    unsigned int uiMaterialSize;
    BSTArray<BSGraphics::Texture *, BSTArrayHeapAllocator> EnvMapArray;
};

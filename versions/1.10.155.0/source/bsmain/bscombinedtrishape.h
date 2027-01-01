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
        DirectX::XMFLOAT4 SpecularParam;  // 0x0
        DirectX::XMFLOAT4 EmitColor;  // 0x10
        DirectX::XMFLOAT4 WetnessControlSpec;  // 0x20
        DirectX::XMFLOAT4 WetnessControlReflect;  // 0x30
        unsigned int TexIndex[5];  // 0x40
        float LookupScale;  // 0x54
        float EnvMapScale;  // 0x58
    };
    struct TextureArrayDescription {
        void Initialize(unsigned int auiObjectCount);
        BSStaticArray<unsigned int> TexIndicesA;  // 0x0
        BSTextureArray::StaticTexture::LoadDesc * pLoadDescs;  // 0x10
        unsigned int uiDescCount;  // 0x18
        unsigned int uiMipCount;  // 0x1c
        bool bIsSrgb;  // 0x20
    };
    struct TextureArrayInfo {
        void Initialize(unsigned int auiObjectCount);
        BSCombinedTriShape::TextureArrayDescription Descs[5];  // 0x0
    };
    class TextureFileNameArray : public BSIntrusiveRefCounted {
    public:
        TextureFileNameArray(unsigned int auiCount);
        ~TextureFileNameArray();
        void SetAt(unsigned int aIndex, const BSFixedString & arString);
        const BSFixedString & QAt(unsigned int) const;
    private:
        BSFixedString * pData;  // 0x8
    };
    struct WorldData {
        NiTransform NiLocalTransform;  // 0x0
        NiTransform CachedParentWorldTransform;  // 0x40
        NiTransform CachedParentPreviousWorldTransform;  // 0x80
        NiBound WorldBound;  // 0xc0
        NiBound ModelBound;  // 0xd0
        const NiNode * pParentNode;  // 0xe0
    };
    struct CombinedData {
        float WorldData[24];  // 0x0
        float CubeMapIndex;  // 0x60
    };
    typedef BSTSmartPointer<BSCombinedTriShape::TextureFileNameArray, BSTSmartPointerIntrusiveRefCount> TextureFileNameArraySmartPtr;
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(BSCombinedTriShape * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
    BSCombinedTriShape(void * apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiTriangleCount, unsigned int auiNumObjects, unsigned int auiMaterialSize, void * apMaterialData, BSGraphics::Texture ** apEnvMapTextures);
    BSCombinedTriShape();
    virtual ~BSCombinedTriShape();
    BSGraphics::StructuredBuffer * QDynamicDataBuffer() const { return pDynamicData; }
    BSGraphics::StructuredBuffer * QMaterialDataBuffer() const { return pMaterialData; }
    void SetTextureFileName(unsigned int aType, unsigned int aIndex, const BSFixedString & arFileName);
    const NiTexture * GetNiTexture(BSCombinedTriShape::TexTypes aTexType) const;
    NiTexture * GetNiTexture(BSCombinedTriShape::TexTypes aTexType);
    void SetParentNode(const NiNode * aNode, unsigned int i);
    void SetModelBound(const NiBound & aBound, unsigned int i);
    const BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator> & QWorldDatas() const;
    BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator> & QWorldDatas() { return WorldDatas; }
    virtual BSCombinedTriShape * IsBSCombinedTriShape() { return this; }
    const unsigned int QNumObjects() const { return uiNumObjects; }
    BSGraphics::Texture * GetEnvMapTexture(unsigned int idx);
    void CheckModelBounds();
    void UpdateMaterialData(BSCombinedTriShape::TextureArrayInfo & arInfos);
    void SetSubGeomLocalTransform(const NiTransform & arTransformation, unsigned int aOffset);
    void UpdateCPUWorldBuffer();
    void SetupCombinedData();
    virtual void UpdateWorldBound();
    void SetCubeMapIdx(unsigned int aObjectId, float aCubeMapId);
    float QCubeMapIdx(unsigned int);
protected:
    void UpdateTransformations(const NiTransform & arTransform, const NiTransform & arPreviousTransform, unsigned int aShapeId);
public:
    static const NiRTTI ms_RTTI;
protected:
    BSTSmartPointer<BSCombinedTriShape::TextureFileNameArray, BSTSmartPointerIntrusiveRefCount> pTextureFileNames[5];  // 0x170
    NiPointer<BSTextureArray::StaticTexture> pStaticTextures[5];  // 0x198
    BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator> WorldDatas;  // 0x1c0
    BSCombinedTriShape::CombinedData * pCombinedData;  // 0x1d8
    BSGraphics::StructuredBuffer * pDynamicData;  // 0x1e0
    BSGraphics::StructuredBuffer * pMaterialData;  // 0x1e8
    BSCombinedTriShapeUtil::CombineObjectsMaterialHandle * pLocalMaterialData;  // 0x1f0
    unsigned int uiNumObjects;  // 0x1f8
    unsigned int uiMaterialSize;  // 0x1fc
    BSTArray<BSGraphics::Texture *, BSTArrayHeapAllocator> EnvMapArray;  // 0x200
};

#pragma once
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSDistantObjectInstanceDataBlock;
class BSDistantObjectInstanceRenderer;
class BSLightingShaderMaterial;
class BSRenderPass;
class BSTArrayHeapAllocator;
class BSTriShape;
class NiTexture;
namespace BSGraphics { class StructuredBuffer; }

class BSDistantObjectInstanceRenderer {
public:
    enum BlockState : unsigned int {
        NORMAL,
        SHOWING_ALL,
        CULLED,
    };
    struct InstanceBlock {
        unsigned int uiHandle;  // 0x0
        unsigned int uiInstanceCount;  // 0x4
        unsigned int uiActiveInstanceCount;  // 0x8
        BSGraphics::StructuredBuffer * pTransforms;  // 0x10
        BSGraphics::StructuredBuffer * pVisibility;  // 0x18
        unsigned int * pIDs;  // 0x20
        BSDistantObjectInstanceRenderer::BlockState State;  // 0x28
    };
    struct InstancedGeom {
        unsigned int uiID;  // 0x0
        NiPointer<BSTriShape> spGeom;  // 0x8
        BSTArray<BSDistantObjectInstanceRenderer::InstanceBlock, BSTArrayHeapAllocator> Blocks;  // 0x10
    };
    BSDistantObjectInstanceRenderer();
    ~BSDistantObjectInstanceRenderer();
    void SetTextures(NiTexture * apDiffuse, NiTexture * apNormal, NiTexture * apSpecular);
    unsigned int AddBlock(BSTriShape * apGeometry, BSDistantObjectInstanceDataBlock * apInstanceData);
    void RemoveBlock(unsigned int auiHandle);
    void UpdateBlockVisibility(unsigned int auiHandle, bool (*aCheckFunc)(unsigned int));
    void ShowAllForBlock(const unsigned int auiHandle);
    void UnCullBlock(const unsigned int auiHandle);
    void CullBlock(const unsigned int auiHandle);
    void Render();
    void Enable(bool abEnable) { bEnabled = abEnable; }
    bool QEnabled() { return bEnabled; }
    void SetWorldTransforms(const NiPoint3 & aOffset, const NiMatrix3 & aRotate) {
        WorldOffset = aOffset;
        WorldRotate = aRotate;
    }
    static BSDistantObjectInstanceRenderer & QInstance();
    static void KillSDM();
private:
    BSGraphics::StructuredBuffer * CreateTransformBuffer(BSDistantObjectInstanceDataBlock * apInstanceData);
    BSGraphics::StructuredBuffer * CreateVisibilityBuffer(BSDistantObjectInstanceDataBlock * apInstanceData);
    void CreateRenderPass();
    BSDistantObjectInstanceRenderer::InstanceBlock * FindBlock(unsigned int auiHandle);
    static BSDistantObjectInstanceRenderer * pInstance;
    BSTArray<BSDistantObjectInstanceRenderer::InstancedGeom, BSTArrayHeapAllocator> ObjectTypes;  // 0x0
    unsigned int uiNextHandle;  // 0x18
    BSRenderPass * pPass;  // 0x20
    BSLightingShaderMaterial * pMaterial;  // 0x28
    unsigned int uiGeomCount;  // 0x30
    NiPoint3 WorldOffset;  // 0x34
    NiMatrix3 WorldRotate;  // 0x40
    bool bEnabled;  // 0x70
};

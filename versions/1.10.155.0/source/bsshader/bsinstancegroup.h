#pragma once
#include "bscore/bstarray.h"
#include "bsshader/bsshaderproperty.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"

class BSCuller;
class BSCullingProcess;
class BSInstanceGroup;
class BSRenderPass;
class BSShaderAccumulator;
class BSTArrayHeapAllocator;
class NiRTTI;

class BSInstanceGroup : public BSGeometry {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    BSInstanceGroup();
    virtual ~BSInstanceGroup();
    bool CullInstances(BSCuller & arCuller);
    bool CullInstances(BSCullingProcess & arCuller);
    void Add(BSGeometry * apGeom);
    void Remove(BSGeometry * apGeom);
    void RemoveAll();
    BSShaderProperty::RenderPassArray * GetRenderPasses(unsigned int auiRenderMode, BSShaderAccumulator * apAccumulator);
    static const NiRTTI ms_RTTI;
    static const unsigned int MAXINSTANCES;
    static const unsigned int INSTANCEFLOAT4S;
    BSTArray<BSGeometry *, BSTArrayHeapAllocator> kGeomArray;  // 0x160
    bool bLandscape;  // 0x178
    float kInstanceDataArray[5400];  // 0x180
    unsigned int uiVisibleCount;  // 0x55e0
};

class BSInstanceGroupPass {
public:
    BSInstanceGroupPass(BSInstanceGroup * apGroup, int aiShader);
    ~BSInstanceGroupPass();
    void Render();
    void Render(BSShaderAccumulator * apAccumulator, unsigned int aeAccumHint);
    BSRenderPass * QRenderPass();
    BSInstanceGroup * pGroup;  // 0x0
    BSRenderPass * pRenderPass;  // 0x8
    unsigned int uiVisibleCount;  // 0x10
    int iShader;  // 0x14
    float kInstanceDataArray[5400];  // 0x20
};

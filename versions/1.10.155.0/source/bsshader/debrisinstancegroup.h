#pragma once
#include <functional>
#include "bscore/bstarray.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/debrisinstancedata.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSCuller;
class BSCullingProcess;
class BSGeometry;
class BSRenderPass;
class BSShaderAccumulator;
class BSTArrayHeapAllocator;
class NiRTTI;
namespace NVFlex { class DebrisInstanceData; class DebrisInstanceNode; }

namespace NVFlex {

class DebrisInstanceGroup : public NVFlex::DebrisInstanceDataOwner {
public:
    typedef BSTArray<NiPointer<NVFlex::DebrisInstanceNode>, BSTArrayHeapAllocator> GeometryArray;
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    DebrisInstanceGroup(BSGeometry * geom);
    virtual ~DebrisInstanceGroup();
private:
    bool CullInstances(std::function<bool __cdecl(NVFlex::DebrisInstanceNode &)> culler);
public:
    bool CullInstances(BSCuller & culler);
    bool CullInstances(BSCullingProcess & culler);
    void Add(NVFlex::DebrisInstanceNode * instance);
    void Remove(NVFlex::DebrisInstanceNode * instance);
    void RemoveAll();
private:
    BSShaderProperty::RenderPassArray * GetRenderPasses(std::function<BSShaderProperty::RenderPassArray * __cdecl(void)> getPasses);
public:
    BSShaderProperty::RenderPassArray * GetRenderPasses(unsigned int auiRenderMode, BSShaderAccumulator * apAccumulator);
    BSShaderProperty::RenderPassArray * GetRenderPasses_ShadowMapOrMask(unsigned int auiRenderMode, BSShaderAccumulator * apAccumulator);
    bool QEmpty() const { return m_instanceNodes.QSize() == 0; }
    static const NiRTTI ms_RTTI;
private:
    NiPointer<NVFlex::DebrisInstanceData> m_visibleInstances;  // 0x180
    NiPointer<BSGeometry> m_geometry;  // 0x188
    BSTArray<NiPointer<NVFlex::DebrisInstanceNode>, BSTArrayHeapAllocator> m_instanceNodes;  // 0x190
};

class DebrisInstanceGroupPass : public NiRefObject {
public:
    DebrisInstanceGroupPass(BSRenderPass * renderPass);
    virtual ~DebrisInstanceGroupPass();
private:
    void Render(std::function<void __cdecl(unsigned int)> batch);
public:
    void Render();
    void Render(BSShaderAccumulator * apAccumulator, unsigned int aeAccumHint);
    BSRenderPass * QRenderPass();
    const BSRenderPass * QRenderPass() const;
    void SetVisibleInstances(NVFlex::DebrisInstanceData * instances) { m_visibleInstances = instances; }
    NVFlex::DebrisInstanceData * QVisibleInstances();
private:
    BSRenderPass * m_renderPass;  // 0x10
    NiPointer<NVFlex::DebrisInstanceData> m_visibleInstances;  // 0x18
};

}  // namespace NVFlex

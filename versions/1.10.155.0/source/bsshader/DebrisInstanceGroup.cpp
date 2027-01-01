#include "bscore/bstarrayalg.h"
#include "bscore/memorycontexttracker.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsmain/bscullingprocess.h"
#include "bsmain/bstexturedb.h"
#include "bsshader/bsbatchrenderer.h"
#include "bsshader/bsrenderpass.h"
#include "bsshader/bsshader.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/debrisinstancegroup.h"
#include "bsshader/debrisinstancenode.h"
#include "bsshader/shaders/bslightingshaderproperty.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"

namespace BSGraphics { extern Renderer gRenderer; }

namespace NVFlex {

NiImplementRTTI(DebrisInstanceGroup, DebrisInstanceDataOwner);

DebrisInstanceGroup::DebrisInstanceGroup(BSGeometry *geom) {
    ucType = 14;
    NiCloningProcess cloningProcess;
    m_geometry = static_cast<BSGeometry *>(geom->Clone(cloningProcess));
    BSShaderProperty *prop = m_geometry->QShaderProperty();
    SetProperty(prop);

    if (NiIsExactKindOf(BSLightingShaderProperty, prop)) {
        // The debris has its own value in the stencil buffer.
        static_cast<BSLightingShaderProperty *>(prop)->SetStencilRef(1);
    }
}

DebrisInstanceGroup::~DebrisInstanceGroup() {
    RemoveAll();
}

bool DebrisInstanceGroup::CullInstances(BSCullingProcess &culler) {
    return CullInstances([&culler](DebrisInstanceNode &instance) {
        return culler.TestBaseVisibility(instance.QGeom()->GetWorldBound());
    });
}

bool DebrisInstanceGroup::CullInstances(BSCuller &culler) {
    return CullInstances([&culler](DebrisInstanceNode &instance) {
        return culler.TestSingle(*instance.QGeom());
    });
}

void DebrisInstanceGroup::Add(DebrisInstanceNode *instance) {
    m_instanceNodes.Add(instance);
    instance->QGeom()->SetInInstanceGroup(true);
}

void DebrisInstanceGroup::Remove(DebrisInstanceNode *instance) {
    unsigned int index = Find(m_instanceNodes, instance);
    if (index != 0xffffffff) {
        m_instanceNodes.RemoveFast(index);
        instance->QGeom()->SetInInstanceGroup(false);
    }
}

bool DebrisInstanceGroup::CullInstances(std::function<bool(DebrisInstanceNode &)> isVisible) {
    NiPointer<DebrisInstanceData> visibleInstances = CreateInstanceData();
    unsigned int instanceCount = visibleInstances->Write([&](DebrisInstanceData::DebrisDataArray &instances) {
        for (NiPointer<DebrisInstanceNode> instance : m_instanceNodes) {
            if (instance && isVisible(*instance))
                instances.Add(instance->QData());
        }
    });
    m_visibleInstances = visibleInstances;
    return instanceCount != 0;
}

DebrisInstanceGroupPass::DebrisInstanceGroupPass(BSRenderPass *renderPass) : m_renderPass(renderPass) {
}

DebrisInstanceGroupPass::~DebrisInstanceGroupPass() {
}

void DebrisInstanceGroupPass::Render(BSShaderAccumulator *apAccumulator, unsigned int aeAccumHint) {
    if (m_renderPass->eAccumulationHint == aeAccumHint) {
        Render([&apAccumulator](unsigned int batchInstances) {});
    }
}

void DebrisInstanceGroupPass::Render() {
    Render([](unsigned int) {});
}

void DebrisInstanceGroupPass::Render(std::function<void(unsigned int)> batch) {
    NiPointer<DebrisInstanceData> visibleInstances = m_visibleInstances;
    if (m_renderPass && visibleInstances) {
        visibleInstances->Read([&](const DebrisInstanceData::DebrisDataArray &instances) {
            unsigned int startInstance = 0;
            unsigned int instancesRemaining = instances.QSize();
            while (instancesRemaining) {
                // As many as the constants have space for.
                unsigned int batchInstances = BSMIN(instancesRemaining, 455u);
                BSGraphics::gRenderer.SetInstanceTransformConstants(reinterpret_cast<unsigned char *>(const_cast<DebrisData *>(&instances[startInstance])),
                                                                    batchInstances * sizeof(DebrisData));
                batch(batchInstances);
                BSBatchRenderer::RenderPassInstanceGroup(m_renderPass, batchInstances);

                startInstance += batchInstances;
                instancesRemaining = instances.QSize() - startInstance;
            }
        });
    }
}

}  // namespace NVFlex

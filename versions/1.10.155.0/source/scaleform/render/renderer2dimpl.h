#pragma once
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_context.h"
#include "scaleform/render/render_glyphcacheconfig.h"
#include "scaleform/render/render_hal.h"
#include "scaleform/render/render_matrixpool.h"
#include "scaleform/render/render_primitive.h"
#include "scaleform/render/render_tessgen.h"
#include "scaleform/render/render_toleranceparams.h"
#include "scaleform/render/render_viewport.h"

namespace Scaleform { namespace Render { class Color; class GlyphCache; class HAL; class MeshCacheConfig; class MeshKeyManager; class TreeCacheNode; class TreeRoot; template <class T, int U> class PagedItemBuffer; }}
namespace Scaleform { namespace Render { namespace ContextImpl { class Context; class Entry; class EntryChange; }}}

namespace Scaleform {

namespace Render {

class Renderer2DImpl : public Scaleform::NewOverrideBase<65>, public Scaleform::Render::ContextImpl::RenderNotify, public Scaleform::Render::HALNotify {
    void * getThis() { return this; }
public:
    Renderer2DImpl(Scaleform::Render::HAL *);
    virtual ~Renderer2DImpl();
    Scaleform::Render::HAL * GetHAL() const { return pHal; }
    Scaleform::Render::MeshGenerator * GetMeshGen() { return &MeshGen; }
    Scaleform::Render::MeshKeyManager * GetMeshKeyManager() const { return pMeshKeyManager; }
    Scaleform::Render::GlyphCache * GetGlyphCache() const { return pGlyphCache; }
    Scaleform::Render::StrokeGenerator * GetStrokeGen();
    const Scaleform::Render::ToleranceParams & GetToleranceParams() const { return Tolerances; }
    void SetToleranceParams(const Scaleform::Render::ToleranceParams &arToleranceParams) { Tolerances = arToleranceParams; }
    Scaleform::Render::MeshCacheConfig * GetMeshCacheConfig() const;
    void SetGlyphCacheParam(const Scaleform::Render::GlyphCacheParams &);
    bool BeginFrame();
    void EndFrame();
    void FinishFrame();
    bool BeginScene() { return pHal->BeginScene(); }
    void EndScene() { pHal->EndScene(); }
    void BeginDisplay(Scaleform::Render::Color, const Scaleform::Render::Viewport &);
    void EndDisplay();
    void Draw(Scaleform::Render::TreeRoot *);
    Scaleform::Render::PrimitiveFillManager & GetPrimitiveFillManager() { return FillManager; }
    Scaleform::Render::MatrixPoolImpl::MatrixPool & GetMatrixPool() { return MPool; }
    void ForceUpdateImages(Scaleform::Render::ContextImpl::Context *);
protected:
    virtual void EntryDestroy(Scaleform::Render::ContextImpl::Entry *);
    virtual void EntryFlush(Scaleform::Render::ContextImpl::Entry *);
    virtual void EntryChanges(Scaleform::Render::ContextImpl::Context &, Scaleform::Render::PagedItemBuffer<Scaleform::Render::ContextImpl::EntryChange, 63> &, bool);
    virtual void OnHALEvent(Scaleform::Render::HALNotifyType);
    void AddComplexMeshToUpdateList(Scaleform::Render::ComplexMesh::UpdateNode &);
    void UpdateComplexMeshes();
private:
    Scaleform::Ptr<Scaleform::Render::HAL> pHal;  // 0x50
    Scaleform::Render::MeshGenerator MeshGen;  // 0x58
    Scaleform::Render::StrokeGenerator StrokeGen;  // 0xb00
    Scaleform::Render::ToleranceParams Tolerances;  // 0xcd8
    Scaleform::Render::PrimitiveFillManager FillManager;  // 0xd20
    Scaleform::Render::MatrixPoolImpl::MatrixPool MPool;  // 0xd48
    Scaleform::Ptr<Scaleform::Render::MeshKeyManager> pMeshKeyManager;  // 0xdd0
    Scaleform::Ptr<Scaleform::Render::GlyphCache> pGlyphCache;  // 0xdd8
    Scaleform::Render::GlyphCacheParams mGlyphCacheParam;  // 0xde0
    Scaleform::List<Scaleform::Render::ComplexMesh::UpdateNode, Scaleform::Render::ComplexMesh::UpdateNode> mComplexMeshUpdateList;  // 0xe18
protected:
    Scaleform::Render::Viewport VP;  // 0xe28
    Scaleform::List<Scaleform::Render::TreeCacheNode, Scaleform::Render::TreeCacheNode> RenderRoots;  // 0xe58
};

}  // namespace Render

}  // namespace Scaleform

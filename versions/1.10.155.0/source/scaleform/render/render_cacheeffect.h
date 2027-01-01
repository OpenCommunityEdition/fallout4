#pragma once
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/render/render_bundle.h"
#include "scaleform/render/render_matrixpool.h"
#include "scaleform/render/render_statebag.h"

namespace Scaleform { namespace Render { class BlendState; class BundleEntry; class BundleEntryRange; class CacheEffect; class Cxform; class FilterState; class ProjectionMatrix3DState; class State; class TreeCacheNode; class UserDataState; class ViewMatrix3DState; template <class T> class Matrix2x4; }}

namespace Scaleform {

namespace Render {

class CacheEffect : public Scaleform::NewOverrideBase<71> {
public:
    typedef Scaleform::Render::CacheEffect * (*CreateFunc)(Scaleform::Render::TreeCacheNode *, const Scaleform::Render::State *, Scaleform::Render::CacheEffect *);
    virtual ~CacheEffect() {}
    virtual Scaleform::Render::StateType GetType() const = 0;
    virtual Scaleform::Render::TreeCacheNode * GetSourceNode() const = 0;
    virtual bool Update(const Scaleform::Render::State *) = 0;
    virtual void ChainNext(Scaleform::Render::BundleEntryRange *, Scaleform::Render::BundleEntryRange *) = 0;
    virtual void GetRange(Scaleform::Render::BundleEntryRange *) = 0;
    CacheEffect(Scaleform::Render::CacheEffect *apCacheEffect) : pNext(apCacheEffect), Length(0) {}
protected:
    void ChainNextDefault(Scaleform::Render::BundleEntryRange *, Scaleform::Render::BundleEntry &, Scaleform::Render::BundleEntry &);
    Scaleform::Render::CacheEffect * pNext;  // 0x8
    unsigned long Length;  // 0x10
};

class CacheEffectChain {
public:
    CacheEffectChain() : pEffect(0) {}
    ~CacheEffectChain();
    bool IsEmpty() const { return pEffect == 0; }
    bool UpdateEffects(Scaleform::Render::TreeCacheNode *, unsigned int);
    void UpdateBundleChain(Scaleform::Render::BundleEntryRange *apBundleEntryRange, Scaleform::Render::BundleEntryRange *apBundleEntryRange2) {
        if (pEffect)
            updateBundleChain(pEffect, apBundleEntryRange, apBundleEntryRange2);
    }
    bool GetRange(Scaleform::Render::BundleEntryRange *apBundleEntryRange) {
        if (pEffect) {
            pEffect->GetRange(apBundleEntryRange);
            return true;
        }
        return false;
    }
private:
    void updateBundleChain(Scaleform::Render::CacheEffect *, Scaleform::Render::BundleEntryRange *, Scaleform::Render::BundleEntryRange *);
    Scaleform::Render::CacheEffect * pEffect;  // 0x0
};

enum MaskEffectState {
    MES_NoMask,
    MES_Culled,
    MES_Combinable,
    MES_Entry_Count,
};

class MaskEffect : public Scaleform::Render::CacheEffect {
public:
    MaskEffect(Scaleform::Render::TreeCacheNode *, const Scaleform::Render::MaskEffectState, const Scaleform::Render::MatrixPoolImpl::HMatrix &, Scaleform::Render::CacheEffect *);
    Scaleform::Render::MatrixPoolImpl::HMatrix GetBoundsMatrix() const;
    Scaleform::Render::MaskEffectState GetEffectState() const;
    bool UpdateMatrix(const Scaleform::Render::MaskEffectState, const Scaleform::Render::Matrix2x4<float> &);
    virtual Scaleform::Render::StateType GetType() const { return Scaleform::Render::State_MaskNode; }
    virtual Scaleform::Render::TreeCacheNode * GetSourceNode() const { return StartEntry.pSourceNode; }
    virtual bool Update(const Scaleform::Render::State *);
    virtual void ChainNext(Scaleform::Render::BundleEntryRange *, Scaleform::Render::BundleEntryRange *);
    virtual void GetRange(Scaleform::Render::BundleEntryRange *);
    static Scaleform::Render::CacheEffect * Create(Scaleform::Render::TreeCacheNode *, const Scaleform::Render::State *, Scaleform::Render::CacheEffect *);
    Scaleform::Render::BundleEntry StartEntry;  // 0x18
    Scaleform::Render::BundleEntry EndEntry;  // 0x58
    Scaleform::Render::BundleEntry PopEntry;  // 0x98
    Scaleform::Render::MaskEffectState MES;  // 0xd8
    Scaleform::Render::MatrixPoolImpl::HMatrix BoundsMatrix;  // 0xe0
};

class BlendModeEffect : public Scaleform::Render::CacheEffect {
public:
    BlendModeEffect(Scaleform::Render::TreeCacheNode *, const Scaleform::Render::MatrixPoolImpl::HMatrix &, const Scaleform::Render::BlendState &, Scaleform::Render::CacheEffect *);
    Scaleform::Render::MatrixPoolImpl::HMatrix GetBoundsMatrix() const;
    bool UpdateMatrix(const Scaleform::Render::Matrix2x4<float> &);
    void UpdateCxform(const Scaleform::Render::Cxform &);
    virtual Scaleform::Render::StateType GetType() const { return Scaleform::Render::State_BlendMode; }
    virtual Scaleform::Render::TreeCacheNode * GetSourceNode() const { return StartEntry.pSourceNode; }
    virtual bool Update(const Scaleform::Render::State *);
    virtual void ChainNext(Scaleform::Render::BundleEntryRange *, Scaleform::Render::BundleEntryRange *);
    virtual void GetRange(Scaleform::Render::BundleEntryRange *);
    static Scaleform::Render::CacheEffect * Create(Scaleform::Render::TreeCacheNode *, const Scaleform::Render::State *, Scaleform::Render::CacheEffect *);
    Scaleform::Render::BundleEntry StartEntry;  // 0x18
    Scaleform::Render::BundleEntry EndEntry;  // 0x58
    Scaleform::Render::MatrixPoolImpl::HMatrix BoundsMatrix;  // 0x98
};

class FilterEffect : public Scaleform::Render::CacheEffect {
public:
    FilterEffect(Scaleform::Render::TreeCacheNode *, const Scaleform::Render::MatrixPoolImpl::HMatrix &, const Scaleform::Render::FilterState &, Scaleform::Render::CacheEffect *);
    Scaleform::Render::MatrixPoolImpl::HMatrix GetBoundsMatrix() const;
    bool UpdateMatrix(const Scaleform::Render::Matrix2x4<float> &, const Scaleform::Render::Matrix2x4<float> &, bool);
    void UpdateCxform(const Scaleform::Render::Cxform &);
    virtual Scaleform::Render::StateType GetType() const { return Scaleform::Render::State_Filter; }
    virtual Scaleform::Render::TreeCacheNode * GetSourceNode() const { return StartEntry.pSourceNode; }
    virtual bool Update(const Scaleform::Render::State *);
    virtual void ChainNext(Scaleform::Render::BundleEntryRange *, Scaleform::Render::BundleEntryRange *);
    virtual void GetRange(Scaleform::Render::BundleEntryRange *);
    static Scaleform::Render::CacheEffect * Create(Scaleform::Render::TreeCacheNode *, const Scaleform::Render::State *, Scaleform::Render::CacheEffect *);
    bool Contributing;  // 0x18
    Scaleform::Render::BundleEntry StartEntry;  // 0x20
    Scaleform::Render::BundleEntry EndEntry;  // 0x60
    Scaleform::Render::MatrixPoolImpl::HMatrix BoundsMatrix;  // 0xa0
};

class ViewMatrix3DEffect : public Scaleform::Render::CacheEffect {
public:
    ViewMatrix3DEffect(Scaleform::Render::TreeCacheNode *, const Scaleform::Render::ViewMatrix3DState &, Scaleform::Render::CacheEffect *);
    virtual Scaleform::Render::StateType GetType() const { return Scaleform::Render::State_ViewMatrix3D; }
    virtual Scaleform::Render::TreeCacheNode * GetSourceNode() const { return StartEntry.pSourceNode; }
    virtual bool Update(const Scaleform::Render::State *);
    virtual void ChainNext(Scaleform::Render::BundleEntryRange *, Scaleform::Render::BundleEntryRange *);
    virtual void GetRange(Scaleform::Render::BundleEntryRange *);
    static Scaleform::Render::CacheEffect * Create(Scaleform::Render::TreeCacheNode *, const Scaleform::Render::State *, Scaleform::Render::CacheEffect *);
    Scaleform::Render::BundleEntry StartEntry;  // 0x18
    Scaleform::Render::BundleEntry EndEntry;  // 0x58
};

class ProjectionMatrix3DEffect : public Scaleform::Render::CacheEffect {
public:
    ProjectionMatrix3DEffect(Scaleform::Render::TreeCacheNode *, const Scaleform::Render::ProjectionMatrix3DState &, Scaleform::Render::CacheEffect *);
    virtual Scaleform::Render::StateType GetType() const { return Scaleform::Render::State_ProjectionMatrix3D; }
    virtual Scaleform::Render::TreeCacheNode * GetSourceNode() const { return StartEntry.pSourceNode; }
    virtual bool Update(const Scaleform::Render::State *);
    virtual void ChainNext(Scaleform::Render::BundleEntryRange *, Scaleform::Render::BundleEntryRange *);
    virtual void GetRange(Scaleform::Render::BundleEntryRange *);
    static Scaleform::Render::CacheEffect * Create(Scaleform::Render::TreeCacheNode *, const Scaleform::Render::State *, Scaleform::Render::CacheEffect *);
    Scaleform::Render::BundleEntry StartEntry;  // 0x18
    Scaleform::Render::BundleEntry EndEntry;  // 0x58
};

class UserDataEffect : public Scaleform::Render::CacheEffect {
public:
    UserDataEffect(Scaleform::Render::TreeCacheNode *, const Scaleform::Render::UserDataState &, Scaleform::Render::CacheEffect *);
    virtual Scaleform::Render::StateType GetType() const { return Scaleform::Render::State_UserData; }
    virtual Scaleform::Render::TreeCacheNode * GetSourceNode() const { return StartEntry.pSourceNode; }
    virtual bool Update(const Scaleform::Render::State *);
    virtual void ChainNext(Scaleform::Render::BundleEntryRange *, Scaleform::Render::BundleEntryRange *);
    virtual void GetRange(Scaleform::Render::BundleEntryRange *);
    static Scaleform::Render::CacheEffect * Create(Scaleform::Render::TreeCacheNode *, const Scaleform::Render::State *, Scaleform::Render::CacheEffect *);
protected:
    void rebuildBundles(const Scaleform::Render::UserDataState &);
    Scaleform::Render::BundleEntry StartEntry;  // 0x18
    Scaleform::Render::BundleEntry EndEntry;  // 0x58
};

}  // namespace Render

}  // namespace Scaleform

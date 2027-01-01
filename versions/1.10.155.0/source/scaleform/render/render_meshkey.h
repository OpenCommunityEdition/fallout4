#pragma once
#include "scaleform/kernel/sf_atomic.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_primitive.h"

namespace Scaleform { class MemoryHeap; }
namespace Scaleform { namespace Render { class FillData; class MeshBase; class MeshKey; class MeshKeyManager; class MeshKeySet; class MeshKeySetHandle; class MeshProvider_KeySupport; class VertexOutput; struct StrokeGenerator; struct ToleranceParams; template <class T> class Matrix2x4; template <class T> class Rect; }}

namespace Scaleform {

namespace Render {

class MeshKey : public Scaleform::ListNode<Scaleform::Render::MeshKey> {
public:
    enum KeyFlags {
        KF_Fill = 1,
        KF_Stroke,
        KF_StrokeHinted,
        KF_KeyTypeMask = 7,
        KF_Scale9Grid = 16,
        KF_NormalStroke = 32,
        KF_EdgeAA = 64,
        KF_Mask = 128,
        KF_GradientMorph = 256,
        KF_Degenerate = 0x8000,
    };
    MeshKey() :
        pKeySet(0) {
        pMesh = 0;
        Size = 0;
        Flags = 0;
        UseCount = 1;
    }
    static unsigned int GetKeySize(unsigned int);
    static bool CalcMatrixKey(const Scaleform::Render::Matrix2x4<float> &, float *, Scaleform::Render::Matrix2x4<float> *);
    static bool CalcMatrixKey_NonOpt(const Scaleform::Render::Matrix2x4<float> &, float *, Scaleform::Render::Matrix2x4<float> *);
    bool Match(unsigned int, unsigned int, const float *, const Scaleform::Render::ToleranceParams &) const;
    void AddRef() { ++UseCount; }
    void Release();
    bool NotInUse() const { return UseCount == 0; }
    Scaleform::Render::MeshKeySet * GetKeySet() const { return pKeySet; }
    Scaleform::Render::MeshKeySet * pKeySet;  // 0x10
    Scaleform::Ptr<Scaleform::Render::MeshBase> pMesh;  // 0x18
    unsigned short Size;  // 0x20
    unsigned short Flags;  // 0x22
    unsigned int UseCount;  // 0x24
    float Data[1];  // 0x28
};

class MeshKeySetHandle {
    void releaseCache();
    void releaseCache_NoNotify();
public:
    MeshKeySetHandle();
    ~MeshKeySetHandle() { releaseCache(); }
    bool IsEmpty() const;
    bool HasKeySet() const;
private:
    Scaleform::AtomicPtr<Scaleform::Render::MeshKeyManager> pManager;  // 0x0
    Scaleform::Render::MeshKeySet * volatile pKeySet;  // 0x8
};

class MeshProvider_KeySupport : public Scaleform::Render::MeshProvider_RCImpl {
public:
    MeshProvider_KeySupport();
    virtual ~MeshProvider_KeySupport();
    bool IsEmpty() const;
    bool HasKeySet() const;
private:
    Scaleform::Render::MeshKeySetHandle hKeySet;  // 0x18
};

class MeshKeySet : public Scaleform::ListNode<Scaleform::Render::MeshKeySet>, public Scaleform::Render::MeshProvider, public Scaleform::NewOverrideBase<65> {
public:
    MeshKeySet(Scaleform::Render::MeshKeyManager *, Scaleform::Render::MeshProvider_KeySupport *);
    virtual ~MeshKeySet();
    Scaleform::Render::MeshKey * CreateKey(const float *, unsigned int);
    void DestroyKey(Scaleform::Render::MeshKey *);
    void DestroyAllKeys();
    virtual void OnEvict(Scaleform::Render::MeshBase *);
    virtual bool GetData(Scaleform::Render::MeshBase *, Scaleform::Render::VertexOutput *, unsigned int);
    virtual Scaleform::Render::Rect<float> GetIdentityBounds() const { return pDelegate->GetIdentityBounds(); }
    virtual Scaleform::Render::Rect<float> GetBounds(const Scaleform::Render::Matrix2x4<float> &) const;
    virtual Scaleform::Render::Rect<float> GetCorrectBounds(const Scaleform::Render::Matrix2x4<float> &, float, Scaleform::Render::StrokeGenerator *, const Scaleform::Render::ToleranceParams *) const;
    virtual bool HitTestShape(const Scaleform::Render::Matrix2x4<float> &, float, float, float, Scaleform::Render::StrokeGenerator *, const Scaleform::Render::ToleranceParams *) const;
    virtual unsigned int GetLayerCount() const { return pDelegate->GetLayerCount(); }
    virtual unsigned int GetFillCount(unsigned int, unsigned int) const;
    virtual void GetFillData(Scaleform::Render::FillData *, unsigned int, unsigned int, unsigned int);
    virtual void GetFillMatrix(Scaleform::Render::MeshBase *, Scaleform::Render::Matrix2x4<float> *, unsigned int, unsigned int, unsigned int);
    virtual bool IsValid() const { return pDelegate != 0; }
    bool IsEmpty() const;
private:
    Scaleform::Render::MeshKey * findMatchingKey(unsigned int, unsigned int, const float *, const Scaleform::Render::ToleranceParams &);
    void releaseDelegate_RenderThread();
    Scaleform::Ptr<Scaleform::Render::MeshKeyManager> pManager;  // 0x18
    Scaleform::Render::MeshProvider_KeySupport * pDelegate;  // 0x20
    Scaleform::List<Scaleform::Render::MeshKey, Scaleform::Render::MeshKey> Meshes;  // 0x28
};

class MeshKeyManager : public Scaleform::RefCountBase<Scaleform::Render::MeshKeyManager, 65> {
public:
    enum KeySetListType {
        KeySet_LiveList,
        KeySet_KillList,
        KeySet_List_Count,
    };
    MeshKeyManager(Scaleform::MemoryHeap *);
    virtual ~MeshKeyManager() { DestroyAllKeys(); }
    void ProcessKillList();
    void DestroyAllKeys();
    Scaleform::Render::MeshKey * CreateMatchingKey(Scaleform::Render::MeshKeySet *, unsigned int, unsigned int, const float *, const Scaleform::Render::ToleranceParams &);
    Scaleform::Render::MeshKey * CreateMatchingKey(Scaleform::Render::MeshProvider_KeySupport *, unsigned int, unsigned int, const float *, const Scaleform::Render::ToleranceParams &);
private:
    Scaleform::Lock * getLock() { return &KeySetLock; }
    void providerLost(Scaleform::Render::MeshKeySetHandle &);
    void destroyKeySet(Scaleform::Render::MeshKeySet *);
    void destroyKeySetList_NTS(Scaleform::Render::MeshKeyManager::KeySetListType);
    Scaleform::Lock KeySetLock;  // 0x10
    Scaleform::List<Scaleform::Render::MeshKeySet, Scaleform::Render::MeshKeySet> KeySets[2];  // 0x38
    Scaleform::MemoryHeap * pRenderHeap;  // 0x58
};

}  // namespace Render

}  // namespace Scaleform

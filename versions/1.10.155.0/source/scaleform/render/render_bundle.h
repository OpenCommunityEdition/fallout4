#pragma once
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_states.h"

namespace Scaleform { struct ArrayDefaultPolicy; }
namespace Scaleform { namespace Render { class Bundle; class BundleEntry; class BundleEntryRange; class BundleIterator; class FilterSet; class MeshProvider; class PrimitiveFill; class Renderer2DImpl; class SortKey; class TreeCacheNode; class TreeCacheRoot; struct SortKeyInterface; template <class T> class Matrix3x4Ref; template <class T> class Matrix4x4Ref; }}

namespace Scaleform {

namespace Render {

enum SortKeyFlags {
    SKF_RangeStart = 0x1000,
    SKF_MatchNoOverlap = 0x2000,
    SKF_MatchSingleOverlap = 0x4000,
    SKF_MatchNever = 0x8000,
};

enum SortKeyType {
    SortKey_None,
    SortKey_PrimitiveFill,
    SortKey_MeshProvider,
    SortKey_Text,
    SortKey_MaskStart,
    SortKey_MaskEnd,
    SortKey_BlendModeStart,
    SortKey_BlendModeEnd,
    SortKey_FilterStart,
    SortKey_FilterEnd,
    SortKey_ViewMatrix3DStart,
    SortKey_ViewMatrix3DEnd,
    SortKey_ProjectionMatrix3DStart,
    SortKey_ProjectionMatrix3DEnd,
    SortKey_UserDataStart,
    SortKey_UserDataEnd,
};

enum SortKeyMaskType {
    SortKeyMask_Push,
    SortKeyMask_End,
    SortKeyMask_Pop,
    SortKeyMask_Item_Count,
};

enum SortKeyTextType {
    SortKeyText,
};

enum SortKeyTransition {
    SKT_Skip,
    SKT_Replace,
    SKT_End,
};

struct SortKeyInterface {
    virtual ~SortKeyInterface() {}
    virtual void AddRef(void *) {}
    virtual void Release(void *) {}
    virtual Scaleform::Render::SortKeyTransition GetRangeTransition(void *, const Scaleform::Render::SortKey &) {
        return Scaleform::Render::SKT_Skip;
    }
    virtual bool UpdateBundleEntry(void *, Scaleform::Render::BundleEntry *, Scaleform::Render::TreeCacheRoot *, Scaleform::Render::Renderer2DImpl *, const Scaleform::Render::BundleIterator &) {
        return false;
    }
    virtual void DrawBundleEntry(void *, Scaleform::Render::BundleEntry *, Scaleform::Render::Renderer2DImpl *) {}
    SortKeyInterface(Scaleform::Render::SortKeyType aeSortKeyType, unsigned int auiValue) : Type(aeSortKeyType), Flags(auiValue) {}
    static Scaleform::Render::SortKeyInterface NullInterface;
    Scaleform::Render::SortKeyType Type;  // 0x8
    unsigned int Flags;  // 0xc
};

struct SortKeyInterface_RefCountImpl : public Scaleform::Render::SortKeyInterface {
    virtual void AddRef(void *data) {
        if (data)
            ((RefCountImpl *)data)->AddRef();
    }
    virtual void Release(void *data) {
        if (data)
            ((RefCountImpl *)data)->Release();
    }
    SortKeyInterface_RefCountImpl(Scaleform::Render::SortKeyType aeSortKeyType, unsigned int auiValue) :
        Scaleform::Render::SortKeyInterface(aeSortKeyType, auiValue) {
    }
};

class SortKey {
protected:
    void addRef() const { pImpl->AddRef(Data); }
    void release() const { pImpl->Release(Data); }
    void initKey(Scaleform::Render::SortKeyInterface *apSortKeyInterface, void *apBuffer) {
        pImpl = apSortKeyInterface;
        Data = apBuffer;
        apSortKeyInterface->AddRef(apBuffer);
    }
public:
    SortKey(Scaleform::Render::SortKeyType, Scaleform::Render::UserDataState::Data *);
    SortKey(Scaleform::Render::SortKeyType, const Scaleform::Render::Matrix4x4Ref<float> *);
    SortKey(Scaleform::Render::SortKeyType, const Scaleform::Render::Matrix3x4Ref<float> *);
    SortKey(Scaleform::Render::SortKeyType, const Scaleform::Render::FilterSet *);
    SortKey(Scaleform::Render::SortKeyTextType, bool);
    SortKey(Scaleform::Render::SortKeyType, Scaleform::Render::BlendMode);
    SortKey(Scaleform::Render::SortKeyMaskType);
    SortKey(Scaleform::Render::MeshProvider *, bool);
    SortKey(Scaleform::Render::PrimitiveFill *, bool);
    SortKey(const Scaleform::Render::SortKey &arSortKey) {
        Scaleform::Render::SortKeyInterface *pImpl2 = arSortKey.pImpl;
        pImpl = pImpl2;
        void *pData = arSortKey.Data;
        Data = pData;
        pImpl2->AddRef(pData);
    }
    SortKey(Scaleform::Render::SortKeyInterface *, void *);
    SortKey();
    ~SortKey() { pImpl->Release(Data); }
    Scaleform::Render::SortKeyType GetType() const { return pImpl->Type; }
    unsigned int GetFlags() const { return pImpl->Flags; }
    void * GetData() const { return Data; }
    Scaleform::Render::PrimitiveFill * GetPrimitiveFill() const { return static_cast<Scaleform::Render::PrimitiveFill *>(Data); }
    Scaleform::Render::MeshProvider * GetMeshProvider() const;
    Scaleform::Render::SortKey &operator=(const Scaleform::Render::SortKey &arSortKey) {
        arSortKey.pImpl->AddRef(arSortKey.Data);
        pImpl->Release(Data);
        pImpl = arSortKey.pImpl;
        Data = arSortKey.Data;
        return *this;
    }
    bool operator==(const SortKey &other) const { return pImpl == other.pImpl && Data == other.Data; }
    bool operator!=(const SortKey &other) const { return !(*this == other); }
    void SetData(void *);
    bool MatchNoOverlap(const SortKey &key) {
        if (GetFlags() & SKF_MatchNever)
            return false;
        return Data == key.Data && pImpl == key.pImpl && (pImpl->Flags & SKF_MatchNoOverlap);
    }
    bool MatchSingleItemOverlap(const SortKey &key) {
        if (GetFlags() & SKF_MatchNever)
            return false;
        return Data == key.Data && pImpl == key.pImpl && (pImpl->Flags & SKF_MatchSingleOverlap);
    }
    bool IsRangeStartKey() const { return (pImpl->Flags >> 12) & 1; }
    Scaleform::Render::SortKeyTransition GetRangeTransition(const Scaleform::Render::SortKey &arSortKey) const {
        return pImpl->GetRangeTransition(Data, arSortKey);
    }
    bool UpdateBundleEntry(Scaleform::Render::BundleEntry *apBundleEntry, Scaleform::Render::TreeCacheRoot *apTreeCacheRoot, Scaleform::Render::Renderer2DImpl *apRenderer2DImpl, const Scaleform::Render::BundleIterator &arBundleIterator) {
        return pImpl->UpdateBundleEntry(Data, apBundleEntry, apTreeCacheRoot, apRenderer2DImpl, arBundleIterator);
    }
    void DrawBundleEntry(Scaleform::Render::BundleEntry *apBundleEntry, Scaleform::Render::Renderer2DImpl *apRenderer2DImpl) {
        pImpl->DrawBundleEntry(Data, apBundleEntry, apRenderer2DImpl);
    }
protected:
    Scaleform::Render::SortKeyInterface * pImpl;  // 0x0
    void * Data;  // 0x8
};

class BundleEntry {
public:
    void SetBundle(Scaleform::Render::Bundle *, unsigned __int64);
    void ClearBundle();
    BundleEntry(Scaleform::Render::TreeCacheNode *, const Scaleform::Render::SortKey &);
    ~BundleEntry();
    void SetNextPattern(Scaleform::Render::BundleEntry *apBundleEntry) { pNextPattern = apBundleEntry; }
    bool HasNextPattern() const { return pNextPattern != 0; }
    Scaleform::Render::BundleEntry * GetNextPattern() const { return pNextPattern; }
    bool UpdateBundleEntry(Scaleform::Render::TreeCacheRoot *, Scaleform::Render::Renderer2DImpl *, const Scaleform::Render::BundleIterator &);
    void DrawBundleEntry(Renderer2DImpl *prenderer) { Key.DrawBundleEntry(this, prenderer); }
private:
    void clearBundlePtr();
    Scaleform::Render::BundleEntry * pNextPattern;  // 0x0
public:
    Scaleform::Render::BundleEntry * pChain;  // 0x8
    unsigned short ChainHeight;  // 0x10
    unsigned short IndexHint;  // 0x12
    Scaleform::Render::SortKey Key;  // 0x18
    Scaleform::Ptr<Scaleform::Render::Bundle> pBundle;  // 0x28
    bool Removed;  // 0x30
    Scaleform::Render::TreeCacheNode * pSourceNode;  // 0x38
};

class BundleIterator {
public:
    BundleIterator(const Scaleform::Render::BundleIterator &arBundleIterator) :
        pFirst(arBundleIterator.pFirst),
        pLast(arBundleIterator.pLast) {
    }
    BundleIterator(Scaleform::Render::BundleEntry *apBundleEntry, Scaleform::Render::BundleEntry *apBundleEntry2) :
        pFirst(apBundleEntry),
        pLast(apBundleEntry2) {
    }
    BundleIterator();
    Scaleform::Render::BundleEntry * operator->() const { return pFirst; }
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    Scaleform::Render::BundleEntry * GetEntry() const { return pFirst; }
    Scaleform::Render::Bundle * GetBundle() const;
    void operator++(int) {
        if (pFirst == pLast) {
            pLast = 0;
            pFirst = 0;
        } else {
            pFirst = pFirst->GetNextPattern();
        }
    }
private:
    Scaleform::Render::BundleEntry * pFirst;  // 0x0
    Scaleform::Render::BundleEntry * pLast;  // 0x8
};

enum BundleRangeType {
    Range_Empty,
    Range_Invalid = -2147483648,
};

class BundleEntryRange {
public:
    BundleEntryRange(BundleRangeType type = Range_Empty) : pFirst(0), pLast(0), Length(type) { }
    Scaleform::Render::BundleIterator GetIterator() const { return Scaleform::Render::BundleIterator(pFirst, pLast); }
    void Clear(BundleRangeType type = Range_Empty) {
        pFirst = pLast = 0;
        Length = type;
    }
    void Init(Scaleform::Render::BundleEntry *apBundleEntry, Scaleform::Render::BundleEntry *apBundleEntry2, unsigned long aiValue) {
        pFirst = apBundleEntry;
        pLast = apBundleEntry2;
        Length = aiValue;
    }
    bool IsEmpty() const { return pFirst == 0; }
    bool IsValid() const { return Length != 0x80000000; }
    unsigned GetLength() const { return Length & 0x7FFFFFFF; }
    Scaleform::Render::BundleEntry * GetFirst() const { return pFirst; }
    Scaleform::Render::BundleEntry * GetLast() const { return pLast; }
    Scaleform::Render::SortKey & GetFirstKey() const { return pFirst->Key; }
    void SetToEntry(Scaleform::Render::BundleEntry *apBundleEntry) {
        pLast = apBundleEntry;
        pFirst = apBundleEntry;
        Length = 1;
    }
    void VerifyValidChildDepth();
    void StripChainsByDepth(unsigned int);
    void StripChains();
    void Append(BundleEntryRange &chain) {
        if (!chain.IsEmpty()) {
            if (!IsEmpty())
                pLast->SetNextPattern(chain.pFirst);
            else
                pFirst = chain.pFirst;
            pLast = chain.pLast;
            Length += chain.Length;
        }
    }
private:
    Scaleform::Render::BundleEntry * pFirst;  // 0x0
    Scaleform::Render::BundleEntry * pLast;  // 0x8
    unsigned long Length;  // 0x10
};

class BundleEntryRangeMatcher : public Scaleform::Render::BundleEntryRange {
    Scaleform::Render::BundleEntry * getLastEntry(unsigned __int64) const;
    void setLastEntry(unsigned __int64, Scaleform::Render::BundleEntry *) const;
public:
    BundleEntryRangeMatcher(BundleRangeType type = Range_Empty) : BundleEntryRange(type), LastEntryCount(0) { }
    bool Match(Scaleform::Render::BundleEntryRange &, unsigned int *) const;
    void MergeMatchingChains(BundleEntryRange &chain, unsigned matchSize) { Match(chain, &matchSize); }
private:
    Scaleform::Render::BundleEntry * pLastEntries[8];  // 0x18
    unsigned __int64 LastEntryCount;  // 0x58
};

class Bundle : public Scaleform::RefCountBaseNTS<Scaleform::Render::Bundle, 67> {
public:
    virtual void InsertEntry(unsigned __int64, Scaleform::Render::BundleEntry *);
    virtual void RemoveEntries(unsigned __int64, unsigned __int64);
    virtual void UpdateMesh(Scaleform::Render::BundleEntry *);
    Bundle(Scaleform::Render::BundleEntry *apBundleEntry) :
        NeedUpdate(true),
        FrameId(0) {
        UpdateChain(apBundleEntry);
        NeedUpdate = true;
    }
    virtual ~Bundle() {}
    void SetNeedsUpdate() { NeedUpdate = true; }
    bool NeedsUpdate() const { return NeedUpdate; }
    unsigned int GetEntryCount() const;
    void UpdateChain(Scaleform::Render::BundleEntry *);
    void RemoveEntry(Scaleform::Render::BundleEntry *);
    bool findEntryIndex(unsigned __int64 *, Scaleform::Render::BundleEntry *);
protected:
    Scaleform::ArrayLH<Scaleform::Render::BundleEntry *, 2, Scaleform::ArrayDefaultPolicy> Entries;  // 0x10
    Scaleform::Render::BundleEntry * pTop;  // 0x28
    bool NeedUpdate;  // 0x30
public:
    unsigned int FrameId;  // 0x34
};

inline BundleEntry::BundleEntry(TreeCacheNode *pnode, const SortKey &key) :
    pNextPattern(0), pChain(0), ChainHeight(0), IndexHint(0), Key(key), pSourceNode(pnode) {
    Removed = false;
}

inline BundleEntry::~BundleEntry() {
    if (pBundle) {
        Ptr<Bundle> pbundle = pBundle;
        pbundle->RemoveEntry(this);
    }
}

inline void BundleEntry::SetBundle(Bundle *pbundle, UPInt indexHint) {
    if (pBundle && pBundle != pbundle) {
        Ptr<Bundle> poldBundle = pBundle;
        poldBundle->RemoveEntry(this);
    }
    pBundle = pbundle;
    IndexHint = (UInt16)indexHint;
}

inline void BundleEntry::ClearBundle() {
    if (pBundle) {
        Ptr<Bundle> pbundle = pBundle;
        pbundle->RemoveEntry(this);
    }
    clearBundlePtr();
}

inline void BundleEntry::clearBundlePtr() {
    pBundle = 0;
    IndexHint = 0;
}

}  // namespace Render

}  // namespace Scaleform

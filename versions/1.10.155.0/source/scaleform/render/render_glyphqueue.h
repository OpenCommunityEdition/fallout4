#pragma once
#include "scaleform/kernel/sf_arrayunsafe.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_listalloc.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_glyphparam.h"
#include "scaleform/render/render_types2d.h"

namespace Scaleform { template <class T, class U> class HashsetCachedNodeEntry; }
namespace Scaleform { namespace Render { class Fence; class FontCacheHandle; class GlyphEvictNotifier; class GlyphQueueVisitor; class TextMeshProvider; struct GlyphBand; struct GlyphNode; struct GlyphParam; struct GlyphParamHash; struct GlyphSlot; struct GlyphSlot_Active; struct GlyphSlot_Band; struct TextNotifier; template <class T> class Rect; }}

namespace Scaleform {

namespace Render {

struct GlyphRect {
    GlyphRect(unsigned int auiValue, unsigned int auiValue2, unsigned int auiValue3, unsigned int auiValue4) :
        x(static_cast<unsigned short>(auiValue)),
        y(static_cast<unsigned short>(auiValue2)),
        w(static_cast<unsigned short>(auiValue3)),
        h(static_cast<unsigned short>(auiValue4)) {
    }
    GlyphRect();
    unsigned short x;  // 0x0
    unsigned short y;  // 0x2
    unsigned short w;  // 0x4
    unsigned short h;  // 0x6
};

class GlyphEvictNotifier {
public:
    virtual ~GlyphEvictNotifier() {}
    virtual void Evict(Scaleform::Render::TextMeshProvider *) = 0;
    virtual void ApplyInUseList() = 0;
    virtual bool UpdatePinList() = 0;
};

struct TextNotifier : public Scaleform::ListNode<Scaleform::Render::TextNotifier> {
    Scaleform::Render::TextMeshProvider * pText;  // 0x10
    Scaleform::Render::GlyphSlot * pSlot;  // 0x18
};

struct GlyphSlot : public Scaleform::ListNode<Scaleform::Render::GlyphSlot> {
    Scaleform::Render::GlyphNode * pRoot;  // 0x10
    Scaleform::Render::GlyphSlot * pPrevInBand;  // 0x18
    Scaleform::Render::GlyphSlot * pNextInBand;  // 0x20
    Scaleform::Render::GlyphSlot * pPrevActive;  // 0x28
    Scaleform::Render::GlyphSlot * pNextActive;  // 0x30
    Scaleform::Render::GlyphBand * pBand;  // 0x38
    unsigned short TextureId;  // 0x40
    unsigned short x;  // 0x42
    unsigned short w;  // 0x44
    unsigned short Failures;  // 0x46
    unsigned int PinCount;  // 0x48
    Scaleform::List<Scaleform::Render::TextNotifier, Scaleform::Render::TextNotifier> TextFields;  // 0x50
    Scaleform::Ptr<Scaleform::Render::Fence> SlotFence;  // 0x60
};

struct GlyphSlot_Band {
    static void SetPrev(GlyphSlot *self, GlyphSlot *what) { self->pPrevInBand = what; }
    static void SetNext(GlyphSlot *self, GlyphSlot *what) { self->pNextInBand = what; }
    static const GlyphSlot *GetPrev(const GlyphSlot *self) { return self->pPrevInBand; }
    static const GlyphSlot *GetNext(const GlyphSlot *self) { return self->pNextInBand; }
    static GlyphSlot *GetPrev(GlyphSlot *self) { return self->pPrevInBand; }
    static GlyphSlot *GetNext(GlyphSlot *self) { return self->pNextInBand; }
};

struct GlyphSlot_Active {
    static void SetPrev(GlyphSlot *self, GlyphSlot *what) { self->pPrevActive = what; }
    static void SetNext(GlyphSlot *self, GlyphSlot *what) { self->pNextActive = what; }
    static const GlyphSlot *GetPrev(const GlyphSlot *self) { return self->pPrevActive; }
    static const GlyphSlot *GetNext(const GlyphSlot *self) { return self->pNextActive; }
    static GlyphSlot *GetPrev(GlyphSlot *self) { return self->pPrevActive; }
    static GlyphSlot *GetNext(GlyphSlot *self) { return self->pNextActive; }
};

struct GlyphNode {
    Scaleform::Render::GlyphParam Param;  // 0x0
    Scaleform::Render::GlyphSlot * pSlot;  // 0x18
    Scaleform::Render::GlyphNode * pNext;  // 0x20
    Scaleform::Render::GlyphNode * pNex2;  // 0x28
    Scaleform::Render::GlyphRect mRect;  // 0x30
    Scaleform::Render::Point<short> Origin;  // 0x38
    float Scale;  // 0x3c
};

struct GlyphBand {
    unsigned short TextureId;  // 0x0
    unsigned short y;  // 0x2
    unsigned short h;  // 0x4
    unsigned short RightSpace;  // 0x6
    Scaleform::List2<Scaleform::Render::GlyphSlot, Scaleform::Render::GlyphSlot_Band> Slots;  // 0x8
};

class GlyphQueueVisitor {
public:
    enum RectType {
        Rect_Slot,
        Rect_SlotPinned,
        Rect_Glyph,
    };
    virtual ~GlyphQueueVisitor();
    virtual void Visit(const Scaleform::Render::GlyphParam *, const Scaleform::Render::Rect<float> &, Scaleform::Render::GlyphQueueVisitor::RectType) = 0;
};

struct GlyphParamHash {
    GlyphParamHash(const Scaleform::Render::GlyphParam *apGlyphParam) : Param(apGlyphParam) {}
    GlyphParamHash() : Param(0) {}
    unsigned __int64 operator()(const Scaleform::Render::GlyphParamHash &) const;
    bool operator==(const Scaleform::Render::GlyphParamHash &arGlyphParamHash) const {
        return Param->pFont == arGlyphParamHash.Param->pFont && Param->GlyphIndex == arGlyphParamHash.Param->GlyphIndex &&
            Param->FontSize == arGlyphParamHash.Param->FontSize && Param->Flags == arGlyphParamHash.Param->Flags &&
            Param->BlurX == arGlyphParamHash.Param->BlurX && Param->BlurY == arGlyphParamHash.Param->BlurY &&
            Param->BlurStrength == arGlyphParamHash.Param->BlurStrength;
    }
    const Scaleform::Render::GlyphParam * Param;  // 0x0
};

class GlyphQueue {
public:
    typedef Scaleform::HashLH<Scaleform::Render::GlyphParamHash, Scaleform::Render::GlyphNode *, Scaleform::Render::GlyphParamHash, 75, Scaleform::HashNode<Scaleform::Render::GlyphParamHash, Scaleform::Render::GlyphNode *, Scaleform::Render::GlyphParamHash>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::GlyphParamHash, Scaleform::Render::GlyphNode *, Scaleform::Render::GlyphParamHash>, Scaleform::HashNode<Scaleform::Render::GlyphParamHash, Scaleform::Render::GlyphNode *, Scaleform::Render::GlyphParamHash>::NodeHashF> > CachedGlyphsType;
    typedef Scaleform::List2<Scaleform::Render::GlyphSlot, Scaleform::Render::GlyphSlot_Active> ActiveSlotsType;
    GlyphQueue();
    void Clear();
    void Init(Scaleform::Render::GlyphEvictNotifier *, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, bool);
    unsigned int GetMaxSlotHeight() const;
    unsigned int GetNumPacked() const;
    static void PinSlot(Scaleform::Render::GlyphSlot *);
    static void UnpinSlot(Scaleform::Render::GlyphSlot *, Scaleform::Render::Fence *);
    static bool IsPinned(Scaleform::Render::GlyphSlot *, bool);
    Scaleform::Render::TextNotifier * CreateNotifier(Scaleform::Render::GlyphNode *, Scaleform::Render::TextMeshProvider *);
    void RemoveNotifier(Scaleform::Render::TextNotifier *);
    void UnpinAllSlots();
    void CleanUpTexture(unsigned int);
    void CleanUpFont(const Scaleform::Render::FontCacheHandle *);
    void MergeEmptySlots();
    void SendGlyphToBack(Scaleform::Render::GlyphNode *);
    Scaleform::Render::GlyphNode * FindGlyph(const Scaleform::Render::GlyphParam &);
    Scaleform::Render::GlyphNode * AllocateGlyph(const Scaleform::Render::GlyphParam &, unsigned int, unsigned int);
    unsigned int ComputeUsedArea() const;
    void VisitGlyphs(Scaleform::Render::GlyphQueueVisitor *) const;
    void PrintMemStats();
    unsigned __int64 GetBytes() const;
private:
    Scaleform::Render::GlyphNode * packGlyph(unsigned int, unsigned int, Scaleform::Render::GlyphSlot *);
    Scaleform::Render::GlyphNode * packGlyph(unsigned int, unsigned int, Scaleform::Render::GlyphNode *);
    Scaleform::Render::GlyphNode * findSpaceInSlots(unsigned int, unsigned int);
    Scaleform::Render::GlyphSlot * initNewSlot(Scaleform::Render::GlyphBand *, unsigned int, unsigned int);
    Scaleform::Render::GlyphNode * allocateNewSlot(unsigned int, unsigned int);
    void splitSlot(Scaleform::Render::GlyphSlot *, unsigned int);
    void splitGlyph(Scaleform::Render::GlyphSlot *, bool, unsigned int);
    bool checkDistance(Scaleform::Render::GlyphSlot *) const;
    Scaleform::Render::GlyphSlot * mergeSlotWithNeighbor(Scaleform::Render::GlyphSlot *);
    void mergeSlots(Scaleform::Render::GlyphSlot *, Scaleform::Render::GlyphSlot *, unsigned int);
    Scaleform::Render::GlyphNode * evictOldSlot(unsigned int, unsigned int);
    Scaleform::Render::GlyphNode * evictOldSlot(unsigned int, unsigned int, unsigned int);
    void releaseGlyphTree(Scaleform::Render::GlyphNode *);
    void releaseSlot(Scaleform::Render::GlyphSlot *);
    void computeGlyphArea(const Scaleform::Render::GlyphNode *, unsigned int *) const;
    static const Scaleform::Render::GlyphNode * findFontInSlot(Scaleform::Render::GlyphNode *, const Scaleform::Render::FontCacheHandle *);
    static bool slotIsEmpty(const Scaleform::Render::GlyphSlot *);
    static bool slotsAreEmpty(const Scaleform::Render::GlyphSlot *, const Scaleform::Render::GlyphSlot *);
    unsigned int MinSlotSpace;  // 0x0
    unsigned int FirstTexture;  // 0x4
    unsigned int NumTextures;  // 0x8
    unsigned int TextureWidth;  // 0xc
    unsigned int TextureHeight;  // 0x10
    unsigned int MaxSlotHeight;  // 0x14
    unsigned int NumBandsInTexture;  // 0x18
    bool FenceWaitOnFullCache;  // 0x1c
    Scaleform::ListAllocLH_POD<Scaleform::Render::GlyphSlot, 127, 75> Slots;  // 0x20
    Scaleform::List<Scaleform::Render::GlyphSlot, Scaleform::Render::GlyphSlot> SlotQueue;  // 0x48
    unsigned int SlotQueueSize;  // 0x58
    Scaleform::List2<Scaleform::Render::GlyphSlot, Scaleform::Render::GlyphSlot_Active> ActiveSlots;  // 0x60
    Scaleform::ListAllocLH_POD<Scaleform::Render::GlyphNode, 127, 75> Glyphs;  // 0xc8
    Scaleform::ArrayUnsafeLH_POD<Scaleform::Render::GlyphBand, 75> Bands;  // 0xf0
    Scaleform::HashLH<Scaleform::Render::GlyphParamHash, Scaleform::Render::GlyphNode *, Scaleform::Render::GlyphParamHash, 75, Scaleform::HashNode<Scaleform::Render::GlyphParamHash, Scaleform::Render::GlyphNode *, Scaleform::Render::GlyphParamHash>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::GlyphParamHash, Scaleform::Render::GlyphNode *, Scaleform::Render::GlyphParamHash>, Scaleform::HashNode<Scaleform::Render::GlyphParamHash, Scaleform::Render::GlyphNode *, Scaleform::Render::GlyphParamHash>::NodeHashF> > GlyphHTable;  // 0x108
    unsigned int NumUsedBands;  // 0x110
    Scaleform::ListAllocLH_POD<Scaleform::Render::TextNotifier, 127, 75> Notifiers;  // 0x118
    Scaleform::Render::GlyphEvictNotifier * pEvictNotifier;  // 0x140
};

}  // namespace Render

}  // namespace Scaleform

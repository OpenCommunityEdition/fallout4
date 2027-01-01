#pragma once

namespace Scaleform { namespace HeapMH { struct BinNodeMH; struct PageMH; }}

namespace Scaleform {

namespace HeapMH {

struct BinNodeMH {
    unsigned __int64 GetBlocks() const;
    unsigned __int64 GetBytes() const;
    unsigned __int64 GetPrevBlocks() const;
    unsigned __int64 GetPrevBytes() const;
    void SetBlocks(unsigned __int64);
    void SetBytes(unsigned __int64);
    Scaleform::HeapMH::PageMH * GetPage();
    void SetPage(Scaleform::HeapMH::PageMH *);
    Scaleform::HeapMH::BinNodeMH * GetPrev() const { return reinterpret_cast<Scaleform::HeapMH::BinNodeMH *>(Prev & ~0xF); }
    Scaleform::HeapMH::BinNodeMH * GetNext() const { return reinterpret_cast<Scaleform::HeapMH::BinNodeMH *>(Next & ~0xF); }
    void SetPrev(Scaleform::HeapMH::BinNodeMH *);
    void SetNext(Scaleform::HeapMH::BinNodeMH *);
    static Scaleform::HeapMH::BinNodeMH * MakeNode(unsigned char *, unsigned __int64, Scaleform::HeapMH::PageMH *);
    unsigned __int64 Prev;  // 0x0
    unsigned __int64 Next;  // 0x8
    Scaleform::HeapMH::PageMH * Page;  // 0x10
};

struct ListBinMH {
    ListBinMH();
    void Reset();
    void Push(unsigned char *);
    void Pull(unsigned char *);
    Scaleform::HeapMH::BinNodeMH * PullBest(unsigned __int64, unsigned __int64);
    Scaleform::HeapMH::BinNodeMH * PullBest(unsigned __int64);
    void Merge(unsigned char *, unsigned __int64, bool, bool, Scaleform::HeapMH::PageMH *);
    static unsigned char * GetAlignedPtr(unsigned char *, unsigned __int64);
    static bool AlignmentIsOK(const Scaleform::HeapMH::BinNodeMH *, unsigned __int64, unsigned __int64);
private:
    void pushNode(unsigned __int64, Scaleform::HeapMH::BinNodeMH *);
    void pullNode(unsigned __int64, Scaleform::HeapMH::BinNodeMH *);
    Scaleform::HeapMH::BinNodeMH * findAligned(Scaleform::HeapMH::BinNodeMH *, unsigned __int64, unsigned __int64);
    Scaleform::HeapMH::BinNodeMH * getPrevAdjacent(unsigned char *) const;
    Scaleform::HeapMH::BinNodeMH * getNextAdjacent(unsigned char *) const;
    unsigned __int64 Mask;  // 0x0
    Scaleform::HeapMH::BinNodeMH * Roots[64];  // 0x8
};

}  // namespace HeapMH

}  // namespace Scaleform

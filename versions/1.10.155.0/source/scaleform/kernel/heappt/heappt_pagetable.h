#pragma once

namespace Scaleform { namespace Heap { class MemVisitor; struct HeapSegment; }}
namespace Scaleform { namespace HeapPT { class Starter; struct HeapHeader1; template <class T, int U> class HeapHeader; }}

namespace Scaleform {

namespace HeapPT {

template <class T, int U>
class HeapHeader {
public:
    HeapHeader();
    T * GetTable(unsigned __int64) const;
    T * GetTable() const;
    bool HasTable(unsigned __int64) const;
    bool AddRef(Scaleform::HeapPT::Starter *);
    void Release(Scaleform::HeapPT::Starter *);
private:
    T * pTable;
    unsigned __int64 RefCount;
};

struct HeapHeader1 {
    Scaleform::Heap::HeapSegment * pSegment;  // 0x0
};

class PageTable {
public:
    PageTable();
    static void Init();
    void SetStarter(Scaleform::HeapPT::Starter *apStarter) { pStarter = apStarter; }
    Scaleform::HeapPT::Starter * GetStarter();
    Scaleform::Heap::HeapSegment * GetSegment(unsigned __int64) const;
    Scaleform::Heap::HeapSegment * GetSegmentSafe(unsigned __int64) const;
    bool MapRange(void *, unsigned __int64);
    void UnmapRange(void *, unsigned __int64);
    bool RemapRange(void *, unsigned __int64, unsigned __int64);
    void SetSegmentInRange(unsigned __int64, unsigned __int64, Scaleform::Heap::HeapSegment *);
    void VisitMem(Scaleform::Heap::MemVisitor *);
private:
    Scaleform::HeapPT::Starter * pStarter;  // 0x0
    Scaleform::HeapPT::HeapHeader<Scaleform::HeapPT::HeapHeader<Scaleform::HeapPT::HeapHeader<Scaleform::HeapPT::HeapHeader<Scaleform::HeapPT::HeapHeader1, 256>, 256>, 4096>, 4096> RootTable[4096];  // 0x8
};

}  // namespace HeapPT

}  // namespace Scaleform

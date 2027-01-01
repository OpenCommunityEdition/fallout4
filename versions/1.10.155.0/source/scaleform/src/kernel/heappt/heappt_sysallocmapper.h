#pragma once
#include "scaleform/kernel/sf_sysalloc.h"

namespace Scaleform { class SysMemMapper; }

namespace Scaleform {

class SysAllocMapper : public Scaleform::SysAllocPaged {
public:
    struct Segment {
        unsigned char * Memory;  // 0x0
        unsigned __int64 Size;  // 0x8
        unsigned __int64 PageCount;  // 0x10
    };
    SysAllocMapper(Scaleform::SysMemMapper *, unsigned __int64, unsigned __int64, bool);
    virtual void GetInfo(Scaleform::SysAllocPaged::Info *) const;
    virtual void * Alloc(unsigned __int64, unsigned __int64);
    virtual bool ReallocInPlace(void *, unsigned __int64, unsigned __int64, unsigned __int64);
    virtual bool Free(void *, unsigned __int64, unsigned __int64);
    virtual unsigned __int64 GetFootprint() const { return Footprint; }
    virtual unsigned __int64 GetUsedSpace() const { return Footprint; }
    const unsigned long * GetBitSet(unsigned __int64) const;
    virtual unsigned __int64 GetBase() const;
private:
    unsigned __int64 getBitSize(unsigned __int64) const;
    unsigned long * getBitSet(const unsigned char *, unsigned __int64) const;
    unsigned __int64 getEndBit(unsigned __int64) const;
    unsigned char * getAlignedPtr(const unsigned char *, unsigned __int64) const;
    bool alignmentIsOK(const unsigned char *, unsigned __int64, unsigned __int64, unsigned __int64) const;
    void * allocMem(unsigned __int64, unsigned __int64);
    void * allocMem(unsigned __int64, unsigned __int64, unsigned __int64);
    unsigned __int64 freeMem(void *, unsigned __int64);
    bool inRange(const unsigned char *, const Scaleform::SysAllocMapper::Segment *) const;
    unsigned __int64 binarySearch(const unsigned char *) const;
    unsigned __int64 findSegment(const unsigned char *) const;
    bool reserveSegment(unsigned __int64);
    void releaseSegment(unsigned __int64);
    Scaleform::SysMemMapper * pMapper;  // 0x8
    unsigned __int64 PageSize;  // 0x10
    unsigned __int64 PageShift;  // 0x18
    unsigned __int64 SegmSize;  // 0x20
    unsigned __int64 Granularity;  // 0x28
    unsigned __int64 Footprint;  // 0x30
    Scaleform::SysAllocMapper::Segment Segments[32];  // 0x38
    unsigned __int64 NumSegments;  // 0x338
    unsigned __int64 LastSegment;  // 0x340
    bool BestFit;  // 0x348
    unsigned char * LastUsed;  // 0x350
};

}  // namespace Scaleform

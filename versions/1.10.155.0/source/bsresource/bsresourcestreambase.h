#pragma once
#include <intrin.h>
#include "bscore/bsassert.h"
#include "bsresource/bsresourceconstants.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\bsresource\\BSResourceStreamBase.h"

namespace BSResource {

struct Info;

// What all streams have: the size, and in one word the flags (StreamFlags) and the number of references.
class StreamBase {
public:
    StreamBase() : uiTotalSize(0), uiFlags(SF_NONE) {}
    StreamBase(unsigned int auiTotalSize, bool abWritable) :
        uiTotalSize(auiTotalSize), uiFlags(abWritable ? SF_WRITEABLE : SF_NONE) {}
    virtual ~StreamBase() {}

    unsigned int QTotalSize() const { return uiTotalSize; }

    unsigned int IncRef() {
        BSASSERT(55, (uiFlags & SF_REFCOUNT_MASK) < SF_REFCOUNT_MASK, "Bad refcount");
        unsigned int uiNew, uiExpect, uiSeen = uiFlags;
        do {
            uiExpect = uiSeen;
            uiNew = uiExpect + SF_REFCOUNT_INCR;
            uiSeen = _InterlockedCompareExchange(reinterpret_cast<volatile long *>(&uiFlags), uiNew, uiExpect);
        } while (uiSeen != uiExpect);
        return uiNew & SF_REFCOUNT_MASK;
    }

    unsigned int DecRef() {
        BSASSERT(70, (uiFlags & SF_REFCOUNT_MASK) != 0, "Bad refcount");
        unsigned int uiNew, uiExpect, uiSeen = uiFlags;
        do {
            uiExpect = uiSeen;
            uiNew = uiExpect - SF_REFCOUNT_INCR;
            uiSeen = _InterlockedCompareExchange(reinterpret_cast<volatile long *>(&uiFlags), uiNew, uiExpect);
        } while (uiSeen != uiExpect);
        return uiNew & SF_REFCOUNT_MASK;
    }

    unsigned int QFlags() const { return uiFlags; }
    unsigned int QWritable() const { return uiFlags & SF_WRITEABLE; }

    void OrUserFlags(unsigned int auiFlags) {
        _InterlockedOr(reinterpret_cast<volatile long *>(&uiFlags), auiFlags & SF_USER_FLAGS_MASK);
    }
    void AndUserFlags(unsigned int auiFlags) {
        _InterlockedAnd(reinterpret_cast<volatile long *>(&uiFlags), auiFlags | SF_NON_USER_FLAGS_MASK);
    }

    ErrorCode Open(bool abBuffered, bool abFullReadHint) {
        unsigned int uiOpenFlags = SF_OPENED;
        if (abBuffered)
            uiOpenFlags |= SF_BUFFERED;
        if (abFullReadHint)
            uiOpenFlags |= SF_FULL_READ_HINT | SF_BUFFERED;
        unsigned int uiOld;
        do {
            uiOld = uiFlags;
        } while (_InterlockedCompareExchange(reinterpret_cast<volatile long *>(&uiFlags), uiOld | uiOpenFlags, uiOld) != uiOld);
        return DoOpen();
    }

    void Close() {
        unsigned int uiOld;
        do {
            uiOld = uiFlags;
        } while (_InterlockedCompareExchange(reinterpret_cast<volatile long *>(&uiFlags),
                                             uiOld & ~(SF_OPENED | SF_BUFFERED | SF_FULL_READ_HINT), uiOld) != uiOld);
        DoClose();
    }

    ErrorCode GetInfo(Info &arResult) { return DoGetInfo(arResult); }
    unsigned __int64 GetKey() const { return DoGetKey(); }

protected:
    StreamBase(const StreamBase &arRhs) : uiTotalSize(arRhs.uiTotalSize), uiFlags(arRhs.uiFlags & SF_WRITEABLE) {}

    void SetTotalSize(unsigned int auiTotalSize) { uiTotalSize = auiTotalSize; }

private:
    virtual ErrorCode DoOpen() = 0;
    virtual void DoClose() = 0;
    virtual unsigned __int64 DoGetKey() const { return 0xffffffff00000000ull; }
    virtual ErrorCode DoGetInfo(Info &) { return EC_UNSUPPORTED; }

    const StreamBase &operator=(const StreamBase &);

    unsigned int uiTotalSize;
    unsigned int uiFlags;
};

}  // namespace BSResource

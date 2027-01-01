#pragma once
#include "bshavok/bhkworld.h"

// Marks a world for reading or writing for as long as it lives. Inside a step of Havok the marks are empty: the world is ours then.
class bhkAutoWorldMark {
public:
    enum MarkType {
        Read,
        Write,
        Empty,
    };
    bhkAutoWorldMark(const bhkAutoWorldMark &);
    bhkAutoWorldMark(const hknpBSWorld *apWorld, MarkType aeMark) : pWorld(apWorld), eMark(aeMark) {
        if (!UseEmptyMarks) {
            MarkWorld();
        } else {
            pWorld = nullptr;
            eMark = Empty;
        }
    }
    bhkAutoWorldMark(const bhkWorld *apWorld, MarkType aeMark) : eMark(aeMark) {
        if (!UseEmptyMarks) {
            pWorld = apWorld ? apWorld->GetNPWorld() : nullptr;
            MarkWorld();
        } else {
            eMark = Empty;
            pWorld = nullptr;
        }
    }
    bhkAutoWorldMark() : pWorld(0), eMark(Empty) {}
    const bhkAutoWorldMark &operator=(const bhkAutoWorldMark &aRhs);
    ~bhkAutoWorldMark() { UnmarkWorld(); }
    static void SetHavokStepMTSection(bool aUseEmptyMarks) { UseEmptyMarks = aUseEmptyMarks; }
private:
    void MarkWorld() const {
        if (pWorld) {
            if (eMark == Read)
                pWorld->markForRead();
            else
                pWorld->markForWrite();
        }
    }
    void UnmarkWorld() const {
        if (pWorld) {
            if (eMark == Read)
                pWorld->unmarkForRead();
            else
                pWorld->unmarkForWrite();
            pWorld = nullptr;
            eMark = Empty;
        }
    }
    static __declspec(thread) bool UseEmptyMarks;
    mutable const hknpBSWorld *pWorld;
    mutable MarkType eMark;
};

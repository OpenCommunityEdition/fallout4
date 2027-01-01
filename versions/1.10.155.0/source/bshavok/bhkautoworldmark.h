#pragma once

class bhkAutoWorldMark;
class bhkWorld;
class hknpBSWorld;

class bhkAutoWorldMark {
public:
    enum MarkType {
        Read,
        Write,
        Empty,
    };
    bhkAutoWorldMark(const bhkAutoWorldMark &);
    bhkAutoWorldMark(const hknpBSWorld *apWorld, MarkType aeMark);
    bhkAutoWorldMark(const bhkWorld *apWorld, MarkType aeMark);
    bhkAutoWorldMark() : pWorld(0), eMark(Empty) {}
    const bhkAutoWorldMark &operator=(const bhkAutoWorldMark &aRhs);
    ~bhkAutoWorldMark() {}
    static void SetHavokStepMTSection(bool aUseEmptyMarks);
private:
    void MarkWorld() const;
    void UnmarkWorld() const;
    static bool UseEmptyMarks;
    const hknpBSWorld *pWorld;
    MarkType eMark;
};

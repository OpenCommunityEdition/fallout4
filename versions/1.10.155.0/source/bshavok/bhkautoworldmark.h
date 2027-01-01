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
    bhkAutoWorldMark(const hknpBSWorld * apWorld, bhkAutoWorldMark::MarkType aeMark);
    bhkAutoWorldMark(const bhkWorld * apWorld, bhkAutoWorldMark::MarkType aeMark);
    bhkAutoWorldMark();
    const bhkAutoWorldMark & operator=(const bhkAutoWorldMark & aRhs);
    ~bhkAutoWorldMark();
    static void SetHavokStepMTSection(bool aUseEmptyMarks);
private:
    void MarkWorld() const;
    void UnmarkWorld() const;
    static bool UseEmptyMarks;
    const hknpBSWorld * pWorld;  // 0x0
    bhkAutoWorldMark::MarkType eMark;  // 0x8
};

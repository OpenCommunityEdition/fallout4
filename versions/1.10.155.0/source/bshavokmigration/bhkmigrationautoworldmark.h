#pragma once

class bhkMigrationWorld;
class hkpWorld;

class bhkMigrationAutoWorldMark {
public:
    enum MarkType {
        Read,
        Write,
        Empty,
    };
    bhkMigrationAutoWorldMark(const bhkMigrationAutoWorldMark &);
    bhkMigrationAutoWorldMark(hkpWorld *apWorld, MarkType aeMark) : pWorld(apWorld), eMark(aeMark) { MarkWorld(); }
    bhkMigrationAutoWorldMark(const bhkMigrationWorld *apWorld, MarkType aeMark);
    bhkMigrationAutoWorldMark();
    const bhkMigrationAutoWorldMark &operator=(const bhkMigrationAutoWorldMark &);
    ~bhkMigrationAutoWorldMark() { UnmarkWorld(); }
private:
    void MarkWorld() const;
    void UnmarkWorld() const;
    hkpWorld *pWorld;
    MarkType eMark;
};

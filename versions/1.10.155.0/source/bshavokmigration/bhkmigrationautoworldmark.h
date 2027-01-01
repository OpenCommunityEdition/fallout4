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
    bhkMigrationAutoWorldMark(hkpWorld *apWorld, MarkType aeMark);
    bhkMigrationAutoWorldMark(const bhkMigrationWorld *apWorld, MarkType aeMark);
    bhkMigrationAutoWorldMark();
    const bhkMigrationAutoWorldMark &operator=(const bhkMigrationAutoWorldMark &);
    ~bhkMigrationAutoWorldMark();
private:
    void MarkWorld() const;
    void UnmarkWorld() const;
    hkpWorld *pWorld;
    MarkType eMark;
};

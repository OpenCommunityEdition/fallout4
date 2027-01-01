#pragma once

struct PathingCellInfo;

struct PathingCellInfo {
    PathingCellInfo(const PathingCellInfo & aInfo);
    PathingCellInfo();
    const PathingCellInfo & operator=(const PathingCellInfo &);
    bool operator==(const PathingCellInfo & aInfo) const;
    bool operator!=(const PathingCellInfo &) const;
    unsigned int QWorldSpaceID() const;
    int QCellKey() const;
    unsigned int QCellID() const;
    void SetWorldSpaceID(unsigned int aID);
    void SetCellKey(int aiCellKey);
    void SetCellID(unsigned int aiCellID);
private:
    unsigned int WorldSpaceID;  // 0x0
    union {
        int iCellKey;  // 0x4
        unsigned int CellID;  // 0x4
    };
};

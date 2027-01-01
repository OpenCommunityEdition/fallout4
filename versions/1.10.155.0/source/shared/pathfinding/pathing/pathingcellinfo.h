#pragma once

struct PathingCellInfo;

struct PathingCellInfo {
    PathingCellInfo(const PathingCellInfo &aInfo) : WorldSpaceID(aInfo.WorldSpaceID), iCellKey(aInfo.iCellKey) {}
    PathingCellInfo() : WorldSpaceID(0), iCellKey(0) {}
    const PathingCellInfo & operator=(const PathingCellInfo &);
    bool operator==(const PathingCellInfo &aInfo) const { return WorldSpaceID == aInfo.WorldSpaceID && iCellKey == aInfo.iCellKey; }
    bool operator!=(const PathingCellInfo &) const;
    unsigned int QWorldSpaceID() const { return WorldSpaceID; }
    int QCellKey() const { return iCellKey; }
    unsigned int QCellID() const { return iCellKey; }
    void SetWorldSpaceID(unsigned int aID) { WorldSpaceID = aID; }
    void SetCellKey(int aiCellKey) { iCellKey = aiCellKey; }
    void SetCellID(unsigned int aiCellID) { iCellKey = aiCellID; }
private:
    unsigned int WorldSpaceID;  // 0x0
    union {
        int iCellKey;  // 0x4
        unsigned int CellID;  // 0x4
    };
};

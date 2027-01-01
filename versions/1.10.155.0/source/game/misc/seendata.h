#pragma once

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class IntSeenData;
class NiPoint3;

class SeenData {
public:
    virtual ~SeenData();
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    SeenData();
    bool IsSeenBitTrue(unsigned int aiPos);
    bool IsSeenBitTrue(unsigned int aiX, unsigned int aiY);
    bool SetSeenBit(unsigned int aiPos, bool abVal);
    bool SetSeenBit(unsigned int aiX, unsigned int aiY, bool abVal);
    unsigned int * GetBits();
    bool UpdateSeenData(const NiPoint3 & aCoord, const NiPoint3 & aSeenStart);
    static void GetPosOffset(unsigned int aiPos, NiPoint3 & aOutCoord);
    static void ShiftCoordToSeenPos(NiPoint3 & aCoord);
    static float GetSeenPosSize();
    static void GetPosForCoord(const NiPoint3 & aCoord, bool abInterior, int & aiOutX, int & aiOutY);
protected:
    static const float fPosSize;
    static unsigned int iTotalBitCount;
    unsigned int pSeenBits[8];  // 0x8
};

class IntSeenData : public SeenData {
public:
    IntSeenData(char acSectionX, char acSectionY);
    virtual ~IntSeenData();
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    char cSectionX;  // 0x28
    char cSectionY;  // 0x29
    IntSeenData * pNextSection;  // 0x30
};

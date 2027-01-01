#pragma once
#ifdef BETAVERSION
class NiNode;
#endif

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class IntSeenData;
class NiPoint3;

class SeenData {
public:
    virtual ~SeenData();
#ifdef BETAVERSION
    virtual void DrawSeenData(NiNode *, const NiPoint3 &, bool);
#endif
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    SeenData();
    bool IsSeenBitTrue(unsigned int aiPos);
    bool IsSeenBitTrue(unsigned int aiX, unsigned int aiY);
    bool SetSeenBit(unsigned int aiPos, bool abVal);
    bool SetSeenBit(unsigned int aiX, unsigned int aiY, bool abVal);
    unsigned int *GetBits();
    bool UpdateSeenData(const NiPoint3 &aCoord, const NiPoint3 &aSeenStart);
    static void GetPosOffset(unsigned int aiPos, NiPoint3 &aOutCoord);
    static void ShiftCoordToSeenPos(NiPoint3 &aCoord);
    static float GetSeenPosSize();
    static void GetPosForCoord(const NiPoint3 &aCoord, bool abInterior, int &aiOutX, int &aiOutY);
protected:
    static const float fPosSize;
    static unsigned int iTotalBitCount;
    unsigned int pSeenBits[8];
};

class IntSeenData : public SeenData {
public:
    IntSeenData(char acSectionX, char acSectionY);
    virtual ~IntSeenData();
#ifdef BETAVERSION
    virtual void DrawSeenData(NiNode *apDrawNode, const NiPoint3 &aSeenStart, bool abDrawSeen);
#endif
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    char cSectionX;
    char cSectionY;
    IntSeenData *pNextSection;
};

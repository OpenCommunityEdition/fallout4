#pragma once
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstset.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/extradata/extradatalist.h"

class BGSAcousticSpace;
class BGSGodRays;
class BGSMusicType;
class BSTArrayHeapAllocator;
class CellHfCollision;
class NiNode;
class SeenData;
class TESImageSpace;
class TESObjectREFR;
class TESRegion;
class TESRegionList;
class TESWaterForm;
class bhkWorld;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> struct BSTScatterTableDefaultHashPolicy;

class ExtraCell3D : public BSExtraData {
public:
    ExtraCell3D(NiNode * apRoot);
    virtual ~ExtraCell3D();
    NiPointer<NiNode> spCellNode;  // 0x18
};

class ExtraHavok : public BSExtraData {
public:
    ExtraHavok(CellHfCollision * apWorld);
    ExtraHavok(bhkWorld * apWorld);
    virtual ~ExtraHavok();
    NiPointer<bhkWorld> spWorld;  // 0x18
    NiPointer<CellHfCollision> spCellHfCollision;  // 0x20
};

class ExtraCombinedRefs : public BSExtraData {
public:
    ExtraCombinedRefs(unsigned int auiInitialRefCount, unsigned int auiInitialKeyCount);
    void Clear();
    BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> CombinedRefIDMap;  // 0x18
    BSTArray<unsigned int, BSTArrayHeapAllocator> KeyA;  // 0x48
    BSTSet<TESObjectREFR *, BSTScatterTableDefaultHashPolicy> CombinedRefSet;  // 0x60
};

class ExtraPreVisRefs : public BSExtraData {
public:
    ExtraPreVisRefs(unsigned int auiInitialRefCount);
    void Clear();
    BSTSet<unsigned int, BSTScatterTableDefaultHashPolicy> PreVisRefIDSet;  // 0x18
};

class ExtraRegionList : public BSExtraData {
public:
    ExtraRegionList(TESRegionList * apList);
    TESRegionList * pList;  // 0x18
};

class ExtraEditorID : public BSExtraData {
public:
    ExtraEditorID(const char * apEditorID);
    void Set(const char * apEditorID);
    const char * Get();
private:
    BSFixedString cEditorID;  // 0x18
};

class ExtraProcessMiddleLow : public BSExtraData {
public:
    ExtraProcessMiddleLow();
    unsigned int iRefCount;  // 0x18
};

class ExtraTransitionCellCount : public BSExtraData {
public:
    ExtraTransitionCellCount();
    unsigned int uiCount;  // 0x18
};

class ExtraCellMusicType : public BSExtraData {
public:
    ExtraCellMusicType(BGSMusicType * apType);
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    BGSMusicType * pType;  // 0x18
};

class ExtraCellAcousticSpace : public BSExtraData {
public:
    ExtraCellAcousticSpace(BGSAcousticSpace * apSpace);
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    BGSAcousticSpace * pSpace;  // 0x18
};

class ExtraCellSkyRegion : public BSExtraData {
public:
    ExtraCellSkyRegion(TESRegion * apRegion);
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    TESRegion * pSkyRegion;  // 0x18
};

class ExtraCellImageSpace : public BSExtraData {
public:
    ExtraCellImageSpace(TESImageSpace * apImageSpace);
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    TESImageSpace * pImageSpace;  // 0x18
};

class ExtraCellWaterType : public BSExtraData {
public:
    ExtraCellWaterType();
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    TESWaterForm * pWater;  // 0x18
};

class ExtraSeenData : public BSExtraData {
public:
    ExtraSeenData();
    virtual ~ExtraSeenData();
    SeenData * pSeenData;  // 0x18
};

class ExtraNorthRotation : public BSExtraData {
public:
    ExtraNorthRotation();
    float fNorthRot;  // 0x18
};

class ExtraDetachTime : public BSExtraData {
public:
    ExtraDetachTime();
    unsigned int iTime;  // 0x18
};

class ExtraGIDBuffer : public BSExtraData {
public:
    ExtraGIDBuffer();
    virtual ~ExtraGIDBuffer();
    unsigned char * pBuffer;  // 0x18
    unsigned int uiBufferSize;  // 0x20
};

class ExtraCellGodRays : public BSExtraData {
public:
    ExtraCellGodRays(BGSGodRays * apGodRays);
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    BGSGodRays * pGodRays;  // 0x18
};

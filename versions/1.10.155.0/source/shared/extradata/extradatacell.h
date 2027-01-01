#pragma once
#include "bscore/bstscattertable.h"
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
    ExtraCell3D(NiNode *apRoot);
    virtual ~ExtraCell3D();
    NiPointer<NiNode> spCellNode;
};

class ExtraHavok : public BSExtraData {
public:
    ExtraHavok(CellHfCollision *apWorld);
    ExtraHavok(bhkWorld *apWorld);
    virtual ~ExtraHavok();
    NiPointer<bhkWorld> spWorld;
    NiPointer<CellHfCollision> spCellHfCollision;
};

class ExtraCombinedRefs : public BSExtraData {
public:
    ExtraCombinedRefs(unsigned int auiInitialRefCount, unsigned int auiInitialKeyCount)
        : BSExtraData(EXTRA_CELL_COMBINEDREFS), CombinedRefIDMap(auiInitialRefCount), KeyA(auiInitialKeyCount) {}
    void Clear() {
        KeyA.Clear(true);
        CombinedRefIDMap.Clear(false);
    }
    BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> CombinedRefIDMap;
    BSTArray<unsigned int, BSTArrayHeapAllocator> KeyA;
    BSTSet<TESObjectREFR *, BSTScatterTableDefaultHashPolicy> CombinedRefSet;
};

class ExtraPreVisRefs : public BSExtraData {
public:
    ExtraPreVisRefs(unsigned int auiInitialRefCount) : BSExtraData(EXTRA_CELL_PREVISREFS), PreVisRefIDSet(auiInitialRefCount) {}
    void Clear() {
        PreVisRefIDSet.Clear(false);
    }
    BSTSet<unsigned int, BSTScatterTableDefaultHashPolicy> PreVisRefIDSet;
};

class ExtraRegionList : public BSExtraData {
public:
    ExtraRegionList(TESRegionList *apList);
    TESRegionList *pList;
};

class ExtraEditorID : public BSExtraData {
public:
    ExtraEditorID(const char *apEditorID);
    void Set(const char *apEditorID) { cEditorID = BSFixedString(apEditorID); }
    const char *Get() { return cEditorID.QString(); }
private:
    BSFixedString cEditorID;
};

class ExtraProcessMiddleLow : public BSExtraData {
public:
    ExtraProcessMiddleLow();
    unsigned int iRefCount;
};

class ExtraTransitionCellCount : public BSExtraData {
public:
    ExtraTransitionCellCount() : BSExtraData(EXTRA_CELL_TRANSCOUNT), uiCount(0) {}
    unsigned int uiCount;
};

class ExtraCellMusicType : public BSExtraData {
public:
    ExtraCellMusicType(BGSMusicType *apType);
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    BGSMusicType *pType;
};

class ExtraCellAcousticSpace : public BSExtraData {
public:
    ExtraCellAcousticSpace(BGSAcousticSpace *apSpace);
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    BGSAcousticSpace *pSpace;
};

class ExtraCellSkyRegion : public BSExtraData {
public:
    ExtraCellSkyRegion(TESRegion *apRegion);
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    TESRegion *pSkyRegion;
};

class ExtraCellImageSpace : public BSExtraData {
public:
    ExtraCellImageSpace(TESImageSpace *apImageSpace);
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    TESImageSpace *pImageSpace;
};

class ExtraCellWaterType : public BSExtraData {
public:
    ExtraCellWaterType();
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    TESWaterForm *pWater;
};

class ExtraSeenData : public BSExtraData {
public:
    ExtraSeenData();
    virtual ~ExtraSeenData();
    SeenData *pSeenData;
};

class ExtraNorthRotation : public BSExtraData {
public:
    ExtraNorthRotation();
    float fNorthRot;
};

class ExtraDetachTime : public BSExtraData {
public:
    ExtraDetachTime();
    unsigned int iTime;
};

class ExtraGIDBuffer : public BSExtraData {
public:
    ExtraGIDBuffer() : BSExtraData(EXTRA_GID_BUFFER), pBuffer(0), uiBufferSize(0) {}
    virtual ~ExtraGIDBuffer() { delete[] pBuffer; }
    unsigned char *pBuffer;
    unsigned int uiBufferSize;
};

class ExtraCellGodRays : public BSExtraData {
public:
    ExtraCellGodRays(BGSGodRays *apGodRays);
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    BGSGodRays *pGodRays;
};

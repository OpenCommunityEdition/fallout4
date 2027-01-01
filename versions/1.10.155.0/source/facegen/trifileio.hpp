#pragma once
#include "bscore/bstarray.h"
#include "bssystem/bsfixedstring.h"

class BSFixedString;
class BSTArrayHeapAllocator;
struct FffTriDiffMorphS;
struct FffTriMorphS;
struct FffTriStatMorphS;
template <class T> class FR2Vect3TC;
namespace CompactingStore { class Accessor; }

struct FffTriHeaderS {
    FffTriHeaderS() :
        numVtx(0),
        numTri(0),
        numQuad(0),
        numVtxLabel(0),
        numSurfLabel(0),
        numTexPts(0),
        extraInfo(0),
        numDiffMorphs(0),
        numStatMorphs(0),
        numStatMorphVtx(0) {
        reserve[0] = 0;
        reserve[1] = 0;
        reserve[2] = 0;
        reserve[3] = 0;
        reserve[4] = 0;
        reserve[5] = 0;
        reserve[6] = 0;
        reserve[7] = 0;
        reserve[8] = 0;
        reserve[9] = 0;
        reserve[10] = 0;
        reserve[11] = 0;
        reserve[12] = 0;
        reserve[13] = 0;
        reserve[14] = 0;
        reserve[15] = 0;
    }
    unsigned int numVtx;  // 0x0
    unsigned int numTri;  // 0x4
    unsigned int numQuad;  // 0x8
    unsigned int numVtxLabel;  // 0xc
    unsigned int numSurfLabel;  // 0x10
    unsigned int numTexPts;  // 0x14
    unsigned int extraInfo;  // 0x18
    unsigned int numDiffMorphs;  // 0x1c
    unsigned int numStatMorphs;  // 0x20
    unsigned int numStatMorphVtx;  // 0x24
    char reserve[16];  // 0x28
};

template <class T>
class CSArray : public BSTArray<T, BSTArrayHeapAllocator> {
public:
    const T * Access(CompactingStore::Accessor & arAccessor) const;
};

enum MORPH_TYPE {
    MT_DIFF,
    MT_STAT,
    MT_INVALID_MORPH,
};

struct FffTriMorphS {
    FffTriMorphS(const FffTriMorphS &);
    FffTriMorphS() { cType = 2; }
    const BSFixedString & QName() const { return label; }
    unsigned int QType() const { return cType; }
    BSFixedString label;  // 0x0
protected:
    unsigned char cType;  // 0x8
};

struct FffTriDiffMorphS : public FffTriMorphS {
    FffTriDiffMorphS(const FffTriDiffMorphS &);
    FffTriDiffMorphS();
    float QScale() const { return fScale; }
    unsigned int QVertexCount() const { return uiVertCount; }
    unsigned int QDestVertexCount() const { return uiDestVertCount; }
    const short * AccessVertexBuffer(CompactingStore::Accessor & arAccessor) const {
        if (vtxDelta.QSize() != 0)
            return &vtxDelta[0];
        return 0;
    }
    const char * AccessRunBuffer(CompactingStore::Accessor & arAccessor) const;
    unsigned int QRunCount() const { return uiRunCount; }
    CSArray<short> vtxDelta;  // 0x10
    float fScale;  // 0x28
    unsigned int uiVertCount;  // 0x2c
    unsigned int uiDestVertCount;  // 0x30
    unsigned int uiRunCount;  // 0x34
};

struct FffTriStatMorphS : public FffTriMorphS {
    FffTriStatMorphS(const FffTriStatMorphS &);
    FffTriStatMorphS();
    unsigned int QVertexCount() const { return vtxIdxList.QSize(); }
    const unsigned int * AccessVertexBuffer(CompactingStore::Accessor & arAccessor) const {
        if (vtxIdxList.QSize() != 0)
            return &vtxIdxList[0];
        return 0;
    }
    unsigned int QFirstVertex() const { return firstVtxOffset; }
    unsigned int firstVtxOffset;  // 0x10
    CSArray<unsigned int> vtxIdxList;  // 0x18
};

struct FffTriFileDataS {
    FffTriFileDataS();
    ~FffTriFileDataS();
    void clearAll();
    unsigned int NumAdditionalVerts() const;
    const FR2Vect3TC<float> * AccessAdditionalVerts(CompactingStore::Accessor & arAccessor) const;
    const FffTriDiffMorphS * GetDiffMorph(CompactingStore::Accessor & arAccessor, unsigned int auiIndex) const;
    const short * AccessDMVBuffer(CompactingStore::Accessor & arAccessor, unsigned int auiIndex) const;
    const char * AccessDMRunBuffer(CompactingStore::Accessor & arAccessor, unsigned int auiIndex) const;
    unsigned int GetDMVertexCount(unsigned int auiIndex) const;
    unsigned int GetDMRunCount(unsigned int auiIndex) const;
    unsigned int GetDMDestVertexCount(unsigned int auiIndex) const;
    float GetDMScale(unsigned int auiIndex) const;
    const BSFixedString & GetDMName(unsigned int auiIndex) const;
    const FffTriStatMorphS * GetStatMorph(CompactingStore::Accessor & arAccessor, unsigned int auiIndex) const;
    const unsigned int * AccessSMVBuffer(CompactingStore::Accessor & arAccessor, unsigned int auiIndex) const;
    unsigned int GetSMVertexCount(unsigned int auiIndex) const;
    unsigned int GetSMFirstVertex(unsigned int auiIndex) const;
    const BSFixedString & GetSMName(unsigned int auiIndex) const;
    unsigned int numModelVtx(unsigned int) const;
    unsigned int numStatMorphVtx(unsigned int) const;
    bool isPerVertexTexture() const;
    bool isPerFacetTexture() const;
    CSArray<FffTriDiffMorphS> diffMorphList;  // 0x0
    CSArray<FffTriStatMorphS> statMorphList;  // 0x18
    CSArray<FR2Vect3TC<float> > AdditionalVertA;  // 0x30
};

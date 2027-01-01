#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "shared/misc/bgsconstructformsinallfilesmap.h"

class BGSConstructCellBlocksMap;
class BGSConstructFormsInFileMap;
class BGSConstructFormsMap;
class BGSConstructedForms;
class TESFile;
struct ConstructFormData;
struct OffsetData;

namespace {

struct GetFlagFunctor {
private:
    GetFlagFunctor(const GetFlagFunctor &);
public:
    GetFlagFunctor(unsigned int);
    ~GetFlagFunctor();
    template <class Map>
    BSContainer::ForEachResult operator()(unsigned int auiKey, Map *apMap) {
        apMap->ForEach(*this);
        return bFound ? BSContainer::Stop : BSContainer::Continue;
    }
    BSContainer::ForEachResult operator()(unsigned int, BGSConstructCellBlocksMap *);
    BSContainer::ForEachResult operator()(unsigned int, BGSConstructFormsMap *);
private:
    const GetFlagFunctor & operator=(const GetFlagFunctor &);
public:
    unsigned int uiFlags;  // 0x0
    bool bFound;  // 0x4
};

}  // namespace

struct OffsetData {
    OffsetData(unsigned int aiOffset, BGSConstructFormsMap * apFormsMap);
    OffsetData();
    bool IsValid();
    void Clear();
    unsigned int iOffset;  // 0x0
    BGSConstructFormsMap * pFormsMap;  // 0x8
};

class BGSOffsetDataArray : public BSScrapArray<OffsetData> {
public:
    BGSOffsetDataArray();
    void AddOffset(unsigned int aiOffset, BGSConstructFormsMap * apFormsMap);
};

namespace {

struct VerifyFormsFunctor {
private:
    VerifyFormsFunctor(const VerifyFormsFunctor &);
public:
    VerifyFormsFunctor(BGSConstructedForms *);
    BSContainer::ForEachResult operator()(unsigned int, BGSConstructCellBlocksMap *);
    BSContainer::ForEachResult operator()(unsigned int, BGSConstructFormsMap *);
    BSContainer::ForEachResult operator()(unsigned int, const ConstructFormData &);
private:
    VerifyFormsFunctor & operator=(const VerifyFormsFunctor &);
public:
    BGSVerifiedFormData Data;  // 0x0
private:
    BGSConstructedForms * pForms;  // 0x8
    BGSConstructFormsMap * pMap;  // 0x10
};

struct ConstructFormsFunctor {
private:
    ConstructFormsFunctor(const ConstructFormsFunctor &);
public:
    ConstructFormsFunctor(BGSConstructedForms &);
    ~ConstructFormsFunctor();
    BSContainer::ForEachResult operator()(TESFile *, BGSConstructFormsInFileMap *) const;
private:
    const ConstructFormsFunctor & operator=(const ConstructFormsFunctor &);
    BGSConstructedForms & rForms;  // 0x0
};

struct InitReconstructedFormFunctor {
    InitReconstructedFormFunctor(bool);
    BSContainer::ForEachResult operator()(const ConstructFormData &) const;
    bool bStillLoading;  // 0x0
};

}  // namespace

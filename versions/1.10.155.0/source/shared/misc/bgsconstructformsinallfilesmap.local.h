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

namespace `anonymous-namespace' {

struct GetFlagFunctor {
private:
    GetFlagFunctor(const `anonymous-namespace'::GetFlagFunctor &);
public:
    GetFlagFunctor(unsigned int);
    ~GetFlagFunctor();
    BSContainer::ForEachResult operator()(unsigned int, BGSConstructCellBlocksMap *);
    BSContainer::ForEachResult operator()(unsigned int, BGSConstructFormsMap *);
private:
    const `anonymous-namespace'::GetFlagFunctor & operator=(const `anonymous-namespace'::GetFlagFunctor &);
public:
    unsigned int uiFlags;  // 0x0
    bool bFound;  // 0x4
};

}  // namespace `anonymous-namespace'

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

namespace `anonymous-namespace' {

struct VerifyFormsFunctor {
private:
    VerifyFormsFunctor(const `anonymous-namespace'::VerifyFormsFunctor &);
public:
    VerifyFormsFunctor(BGSConstructedForms *);
    BSContainer::ForEachResult operator()(unsigned int, BGSConstructCellBlocksMap *);
    BSContainer::ForEachResult operator()(unsigned int, BGSConstructFormsMap *);
    BSContainer::ForEachResult operator()(unsigned int, const ConstructFormData &);
private:
    `anonymous-namespace'::VerifyFormsFunctor & operator=(const `anonymous-namespace'::VerifyFormsFunctor &);
public:
    BGSVerifiedFormData Data;  // 0x0
private:
    BGSConstructedForms * pForms;  // 0x8
    BGSConstructFormsMap * pMap;  // 0x10
};

struct ConstructFormsFunctor {
private:
    ConstructFormsFunctor(const `anonymous-namespace'::ConstructFormsFunctor &);
public:
    ConstructFormsFunctor(BGSConstructedForms &);
    ~ConstructFormsFunctor();
    BSContainer::ForEachResult operator()(TESFile *, BGSConstructFormsInFileMap *) const;
private:
    const `anonymous-namespace'::ConstructFormsFunctor & operator=(const `anonymous-namespace'::ConstructFormsFunctor &);
    BGSConstructedForms & rForms;  // 0x0
};

struct InitReconstructedFormFunctor {
    InitReconstructedFormFunctor(bool);
    BSContainer::ForEachResult operator()(const ConstructFormData &) const;
    bool bStillLoading;  // 0x0
};

}  // namespace `anonymous-namespace'

#pragma once
#include "bscore/bscoretypes.h"

class BGSReconstructFormsInAllFilesMap;
class BGSSaveGameBuffer;
class TESForm;
class TESGlobal;
template <class T, class U> class BSTScrapHashMap;

namespace {

struct SaveGlobalsFunctor {
    SaveGlobalsFunctor(BGSSaveGameBuffer *);
    BSContainer::ForEachResult operator()(TESForm *);
    BGSSaveGameBuffer * apSaveGameBuffer;  // 0x0
    unsigned int uiSaveGameCount;  // 0x8
};

struct AddToGlobalsMapFunctor {
private:
    AddToGlobalsMapFunctor(const AddToGlobalsMapFunctor &);
public:
    AddToGlobalsMapFunctor(BSTScrapHashMap<TESGlobal *, bool> &);
    BSContainer::ForEachResult operator()(TESForm *);
private:
    AddToGlobalsMapFunctor & operator=(const AddToGlobalsMapFunctor &);
public:
    BSTScrapHashMap<TESGlobal *, bool> & rGlobalsMap;  // 0x0
};

struct RevertGlobalsFunctor {
private:
    RevertGlobalsFunctor(const RevertGlobalsFunctor &);
public:
    RevertGlobalsFunctor(BGSReconstructFormsInAllFilesMap &);
    BSContainer::ForEachResult operator()(TESForm *);
private:
    RevertGlobalsFunctor & operator=(const RevertGlobalsFunctor &);
public:
    BGSReconstructFormsInAllFilesMap & rReconstructForms;  // 0x0
};

}  // namespace

#pragma once
#include "bscore/bscoretypes.h"

class BGSReconstructFormsInAllFilesMap;
class BGSSaveGameBuffer;
class TESForm;
class TESGlobal;
template <class T, class U> class BSTScrapHashMap;

namespace `anonymous-namespace' {

struct SaveGlobalsFunctor {
    SaveGlobalsFunctor(BGSSaveGameBuffer *);
    BSContainer::ForEachResult operator()(TESForm *);
    BGSSaveGameBuffer * apSaveGameBuffer;  // 0x0
    unsigned int uiSaveGameCount;  // 0x8
};

struct AddToGlobalsMapFunctor {
private:
    AddToGlobalsMapFunctor(const `anonymous-namespace'::AddToGlobalsMapFunctor &);
public:
    AddToGlobalsMapFunctor(BSTScrapHashMap<TESGlobal *, bool> &);
    BSContainer::ForEachResult operator()(TESForm *);
private:
    `anonymous-namespace'::AddToGlobalsMapFunctor & operator=(const `anonymous-namespace'::AddToGlobalsMapFunctor &);
public:
    BSTScrapHashMap<TESGlobal *, bool> & rGlobalsMap;  // 0x0
};

struct RevertGlobalsFunctor {
private:
    RevertGlobalsFunctor(const `anonymous-namespace'::RevertGlobalsFunctor &);
public:
    RevertGlobalsFunctor(BGSReconstructFormsInAllFilesMap &);
    BSContainer::ForEachResult operator()(TESForm *);
private:
    `anonymous-namespace'::RevertGlobalsFunctor & operator=(const `anonymous-namespace'::RevertGlobalsFunctor &);
public:
    BGSReconstructFormsInAllFilesMap & rReconstructForms;  // 0x0
};

}  // namespace `anonymous-namespace'

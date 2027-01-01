#pragma once
#include "bscore/bscoretypes.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/misc/bgsprimitive.h"
#include "shared/tesforms/world/tesobjectrefrdef.h"

class BGSKeyword;
class BGSRefAlias;
class BGSVoiceType;
class TESObjectREFR;
namespace TESObjectREFRDef { class ILinkedReferenceFunctor; }

namespace {

struct PRIMITIVE_DATA {
    void Copy(PRIMITIVE_DATA *);
    NiPoint3 aRadii;
    NiColorA aColor;
    BGSPrimitive::PRIMITIVE_TYPE eType;
};

struct REFR_LOCK_SAVE {
    unsigned char cBaseLevel;
    unsigned int uiKey;
    char cFlags;
    unsigned int uiNumTries;
};

struct NAVMESH_PORTAL_SAVE {
    unsigned int uiNavMeshID;
    short iTriIndex;
};

struct ExtraLinkedRefLoadStruct {
    unsigned int uiKeyword;
    unsigned int uiRef;
};

struct ForEachLinkedRefChildFunctor {
    ForEachLinkedRefChildFunctor(TESObjectREFRDef::ILinkedReferenceFunctor &);
    BSContainer::ForEachResult operator()(const ExtraLinkedRefChildren::LinkedRefChild &);
    TESObjectREFRDef::ILinkedReferenceFunctor *pFunc;
};

class LinkedRefFinder : public TESObjectREFRDef::IAliasFunctor {
    LinkedRefFinder(const LinkedRefFinder &);
public:
    LinkedRefFinder(BGSKeyword *);
    virtual BSContainer::ForEachResult operator()(const BGSRefAlias &);
    TESObjectREFR *QRef() const;
private:
    LinkedRefFinder &operator=(const LinkedRefFinder &);
    TESObjectREFR *pRef;
    BGSKeyword *pKeyword;
};

class SearchLinkedRefChildrenFunctor : public TESObjectREFRDef::ILinkedReferenceFunctor {
public:
    SearchLinkedRefChildrenFunctor(BGSKeyword *, TESObjectREFR *);
    virtual BSContainer::ForEachResult operator()(BGSKeyword *, TESObjectREFR *) const;
    BGSKeyword *pKeyword;
    TESObjectREFR *pFindAfter;
    TESObjectREFR *pChild;
};

class VoiceTypeFinder : public TESObjectREFRDef::IAliasFunctor {
public:
    VoiceTypeFinder();
    virtual BSContainer::ForEachResult operator()(const BGSRefAlias &);
    BGSVoiceType *QForcedVoice() const;
private:
    BGSVoiceType *pForced;
};

}

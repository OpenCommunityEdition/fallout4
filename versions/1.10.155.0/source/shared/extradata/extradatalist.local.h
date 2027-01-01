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

namespace `anonymous-namespace' {

struct PRIMITIVE_DATA {
    void Copy(`anonymous-namespace'::PRIMITIVE_DATA *);
    NiPoint3 aRadii;  // 0x0
    NiColorA aColor;  // 0xc
    BGSPrimitive::PRIMITIVE_TYPE eType;  // 0x1c
};

struct REFR_LOCK_SAVE {
    unsigned char cBaseLevel;  // 0x0
    unsigned int uiKey;  // 0x4
    char cFlags;  // 0x8
    unsigned int uiNumTries;  // 0xc
};

struct NAVMESH_PORTAL_SAVE {
    unsigned int uiNavMeshID;  // 0x0
    short iTriIndex;  // 0x4
};

struct ExtraLinkedRefLoadStruct {
    unsigned int uiKeyword;  // 0x0
    unsigned int uiRef;  // 0x4
};

struct ForEachLinkedRefChildFunctor {
    ForEachLinkedRefChildFunctor(TESObjectREFRDef::ILinkedReferenceFunctor &);
    BSContainer::ForEachResult operator()(const ExtraLinkedRefChildren::LinkedRefChild &);
    TESObjectREFRDef::ILinkedReferenceFunctor * pFunc;  // 0x0
};

class LinkedRefFinder : public TESObjectREFRDef::IAliasFunctor {
    LinkedRefFinder(const `anonymous-namespace'::LinkedRefFinder &);
public:
    LinkedRefFinder(BGSKeyword *);
    virtual BSContainer::ForEachResult operator()(const BGSRefAlias &);
    TESObjectREFR * QRef() const;
private:
    `anonymous-namespace'::LinkedRefFinder & operator=(const `anonymous-namespace'::LinkedRefFinder &);
    TESObjectREFR * pRef;  // 0x8
    BGSKeyword * pKeyword;  // 0x10
};

class SearchLinkedRefChildrenFunctor : public TESObjectREFRDef::ILinkedReferenceFunctor {
public:
    SearchLinkedRefChildrenFunctor(BGSKeyword *, TESObjectREFR *);
    virtual BSContainer::ForEachResult operator()(BGSKeyword *, TESObjectREFR *) const;
    BGSKeyword * pKeyword;  // 0x8
    TESObjectREFR * pFindAfter;  // 0x10
    TESObjectREFR * pChild;  // 0x18
};

class VoiceTypeFinder : public TESObjectREFRDef::IAliasFunctor {
public:
    VoiceTypeFinder();
    virtual BSContainer::ForEachResult operator()(const BGSRefAlias &);
    BGSVoiceType * QForcedVoice() const;
private:
    BGSVoiceType * pForced;  // 0x8
};

}  // namespace `anonymous-namespace'

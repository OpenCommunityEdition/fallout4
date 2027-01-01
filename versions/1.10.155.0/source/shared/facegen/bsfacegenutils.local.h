#pragma once
#include "bscore/bscoretypes.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/gamebryoenums.h"

class Actor;
class BGSHeadPart;
class BSFixedString;
class BSGeometry;
class NiAVObject;
class NiColor;
class NiColorA;
class NiNode;
class TESNPC;
template <class T> class BSScrapArray;
namespace BSFaceGenUtils { class CopyToBackBufferFunctor; class DoUpdateBodyTint; class RemoveHeadPartFromNodeFunctor; class UpdateFaceCustomizationTexturesFunctor; class UpdateHairColorFunctor; }

namespace `anonymous-namespace' {

struct CacheBoneNamesFunctor {
private:
    CacheBoneNamesFunctor(const `anonymous-namespace'::CacheBoneNamesFunctor &);
public:
    CacheBoneNamesFunctor();
    BSVisit::BSVisitControl operator()(BSGeometry *) const;
private:
    `anonymous-namespace'::CacheBoneNamesFunctor & operator=(const `anonymous-namespace'::CacheBoneNamesFunctor &);
};

}  // namespace `anonymous-namespace'

namespace BSFaceGenUtils {

class CopyToBackBufferFunctor {
public:
    CopyToBackBufferFunctor(bool abCopyBaseVerts);
    BSVisit::BSVisitControl operator()(BSGeometry * apGeometry);
private:
    BSFaceGenUtils::CopyToBackBufferFunctor & operator=(const BSFaceGenUtils::CopyToBackBufferFunctor &);
    bool bCopyBaseVerts;  // 0x0
};

class DoUpdateBodyTint {
public:
    DoUpdateBodyTint(const NiColorA & arTintColor);
    BSVisit::BSVisitControl operator()(BSGeometry * apGeometry);
private:
    BSFaceGenUtils::DoUpdateBodyTint & operator=(const BSFaceGenUtils::DoUpdateBodyTint &);
    const NiColorA & rTintColor;  // 0x0
};

class UpdateFaceCustomizationTexturesFunctor {
    UpdateFaceCustomizationTexturesFunctor(const BSFaceGenUtils::UpdateFaceCustomizationTexturesFunctor &);
public:
    UpdateFaceCustomizationTexturesFunctor(TESNPC * apNPC, const bool abForceNewTextures, bool abUpdateTextureFilenamesOnly);
    BSVisit::BSVisitControl operator()(BSGeometry * apGeometry);
private:
    BSFaceGenUtils::UpdateFaceCustomizationTexturesFunctor & operator=(const BSFaceGenUtils::UpdateFaceCustomizationTexturesFunctor &);
    TESNPC * pNPC;  // 0x0
    const bool bForceNewTextures;  // 0x8
    const bool bUpdateTextureFilenamesOnly;  // 0x9
};

class UpdateHairColorFunctor {
public:
    UpdateHairColorFunctor(const NiColor & arTintColor);
    BSVisit::BSVisitControl operator()(BSGeometry * apGeometry);
private:
    BSFaceGenUtils::UpdateHairColorFunctor & operator=(const BSFaceGenUtils::UpdateHairColorFunctor &);
    const NiColor & rTintColor;  // 0x0
};

class RemoveHeadPartFromNodeFunctor {
public:
    RemoveHeadPartFromNodeFunctor(TESNPC * apNPC, NiNode * apNode, BGSHeadPart * apHeadPart);
    BSVisit::BSVisitControl operator()(NiAVObject * apAVObject);
private:
    BSFaceGenUtils::RemoveHeadPartFromNodeFunctor & operator=(const BSFaceGenUtils::RemoveHeadPartFromNodeFunctor &);
    TESNPC * pNPC;  // 0x0
    NiNode * pNode;  // 0x8
    BGSHeadPart * pHeadPartToRemove;  // 0x10
};

struct AddHeadPartOnActorFunctor {
    AddHeadPartOnActorFunctor(Actor * apActor);
    BSContainer::ForEachResult operator()(BGSHeadPart * apPart) const;
private:
    Actor * pActor;  // 0x0
};

struct RemoveHeadPartOnActorFunctor {
    RemoveHeadPartOnActorFunctor(Actor * apActor);
    BSContainer::ForEachResult operator()(BGSHeadPart * apPart) const;
private:
    Actor * pActor;  // 0x0
};

namespace `anonymous-namespace' {

struct CopyOutHeadParts {
    CopyOutHeadParts(const BSFaceGenUtils::`anonymous-namespace'::CopyOutHeadParts &);
    CopyOutHeadParts(BSScrapArray<BGSHeadPart *> &, unsigned int);
    BSContainer::ForEachResult operator()(BGSHeadPart *) const;
    BSFaceGenUtils::`anonymous-namespace'::CopyOutHeadParts & operator=(const BSFaceGenUtils::`anonymous-namespace'::CopyOutHeadParts &);
    BSScrapArray<BGSHeadPart *> & rIntoArray;  // 0x0
};

struct BoneData {
    BoneData();
    unsigned int uiindex;  // 0x0
    float ftotalweight;  // 0x4
    const BSFixedString * pname;  // 0x8
};

struct SortFunctor {
    SortFunctor();
    int operator()(const BSFaceGenUtils::`anonymous-namespace'::BoneData &, const BSFaceGenUtils::`anonymous-namespace'::BoneData &) const;
private:
    NiPoint3 kCameraLoc;  // 0x0
};

}  // namespace `anonymous-namespace'

}  // namespace BSFaceGenUtils

#pragma once
#include "bsanimation/bsanimationgraphvisitation.h"
#include "bscore/bsscraparray.h"
#include "bssystem/bstsmartpointer.h"

class BSLookAtModifier;
class BShkbAnimationGraph;
class NiTransform;
class hkbNode;

namespace {

class FindLookAtModifiersVisitor : public BSAnimGraphVisit::BShkbVisitor {
public:
    FindLookAtModifiersVisitor(BSScrapArray<const BSLookAtModifier *> &);
    virtual BSAnimGraphVisit::BSVisitControl Visit(hkbNode *);
    BSScrapArray<const BSLookAtModifier *> &rLookAtModifiersA;
};

class GetCharacterTransformFunctor {
    GetCharacterTransformFunctor(const GetCharacterTransformFunctor &);
public:
    GetCharacterTransformFunctor(NiTransform &);
    void operator()(const BSTSmartPointer<BShkbAnimationGraph> &) const;
private:
    GetCharacterTransformFunctor &operator=(const GetCharacterTransformFunctor &);
public:
    NiTransform &rCharacterRootTransform;
};

}  // namespace

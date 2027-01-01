#pragma once
#include "bscore/bscoretypes.h"
#include "shared/tesforms/character/bgsentrypoint.h"

class Actor;
class BShkbAnimationGraph;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

namespace {

struct OldActivateChoiceData {
    unsigned short usFlags;
    unsigned short usID;
};

class ApplyOnAddAnimationGraphVisitor {
public:
    ApplyOnAddAnimationGraphVisitor(Actor *, BGSEntryPoint::ENTRY_POINT);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> &);
private:
    Actor *pOwner;
    BGSEntryPoint::ENTRY_POINT eEntryPoint;
};

}

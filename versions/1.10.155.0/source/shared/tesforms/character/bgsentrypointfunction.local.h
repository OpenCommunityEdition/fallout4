#pragma once
#include "bscore/bscoretypes.h"
#include "shared/tesforms/character/bgsentrypoint.h"

class Actor;
class BShkbAnimationGraph;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

namespace `anonymous-namespace' {

struct OldActivateChoiceData {
    unsigned short usFlags;  // 0x0
    unsigned short usID;  // 0x2
};

class ApplyOnAddAnimationGraphVisitor {
public:
    ApplyOnAddAnimationGraphVisitor(Actor *, BGSEntryPoint::ENTRY_POINT);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> &);
private:
    Actor * pOwner;  // 0x0
    BGSEntryPoint::ENTRY_POINT eEntryPoint;  // 0x8
};

}  // namespace `anonymous-namespace'

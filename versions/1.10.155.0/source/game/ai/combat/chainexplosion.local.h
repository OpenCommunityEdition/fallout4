#pragma once
#include "game/ai/processlists.h"

class Actor;
class BSTArrayHeapAllocator;
class NiPoint3;
template <class T, class U> class BSPointerHandle;
template <class T, class U> class BSTArray;
template <int T, int U> class BSUntypedPointerHandle;

namespace `anonymous-namespace' {

class ActorTargetCheck : public ProcessLists::GetActorsFilter {
public:
    ActorTargetCheck(const NiPoint3 &, Actor *, BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> *);
    virtual bool IsValid(Actor *);
private:
    `anonymous-namespace'::ActorTargetCheck & operator=(const `anonymous-namespace'::ActorTargetCheck &);
    const NiPoint3 & rOrigin;  // 0x8
    Actor * pCaster;  // 0x10
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> * phPastTargetsA;  // 0x18
};

}  // namespace `anonymous-namespace'

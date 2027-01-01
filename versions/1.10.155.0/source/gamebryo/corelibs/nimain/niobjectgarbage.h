#pragma once
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSSpinLock;
class NiRefObject;
struct BSTObjectArenaHeapAlloc;
template <class T, class U, int V> class BSTObjectArena;

class NiObjectGarbage {
public:
    static void Init(float afTime);
    static bool Add(const NiPointer<NiRefObject> &apObject);
    static void Update();
    static void ClearAll(bool abTryLock);
    static bool IsEmpty();
    static unsigned int GetCount();
    static void EnterCrit();
    static bool TryEnterCrit();
    static void LeaveCrit();
protected:
    static float fMaxTime;
    static BSTObjectArena<NiPointer<NiRefObject>, BSTObjectArenaHeapAlloc, 256> ObjectGarbageA;
    static BSSpinLock CritSec;
    static bool bClearing;
};

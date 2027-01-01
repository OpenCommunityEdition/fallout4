// The inline functions and templates of headers that the original's compiler wrote out for HandleManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsmain/bshandlerefobject.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template BSHandleRefObject & NiPointer<BSHandleRefObject>::operator*() const;
template void BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::KillSDM();

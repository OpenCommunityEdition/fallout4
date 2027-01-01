// The inline functions and templates of headers that the original's compiler wrote out for TextureManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiTexture;
class __declspec(dllexport) NiAVObject;
class __declspec(dllexport) ProcessObjectsCheck;
class __declspec(dllexport) MemoryLevelManager;

#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "bsshader/bsfadenode.h"
#include "game/misc/main.h"
#include "game/misc/memorylevelmanager.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nitexture.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template NiBound const & BSTArray<NiBound, BSTAlignedHeapArrayAllocator<16>::Allocator>::operator[](unsigned int) const;
template struct Emit<const BSTArray<NiBound, BSTAlignedHeapArrayAllocator<16>::Allocator> & (BSFadeNode::*)(), &BSFadeNode::QMergedGeomBounds>;

// The inline functions and templates of headers that the original's compiler wrote out for NiOBBLeaf.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiOBBNode;
class __declspec(dllexport) NiOBBRoot;
class __declspec(dllexport) NiPick;
class __declspec(dllexport) NiOBBLeaf;

#include "gamebryo/corelibs/nicollision/niobbleaf.h"
#include "gamebryo/corelibs/nicollision/niobbnode.h"
#include "gamebryo/corelibs/nicollision/niobbroot.h"
#include "gamebryo/corelibs/nicollision/nipick.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<void (NiPick::Record::*)(const NiPoint3 &), &NiPick::Record::SetNormal>;

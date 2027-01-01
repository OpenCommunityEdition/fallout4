// The inline functions and templates of headers that the original's compiler wrote out for NiSkinData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiSkinData;
class __declspec(dllexport) NiMessageBox;
class __declspec(dllexport) NiStream;

#include "gamebryo/corelibs/nimain/niskindata.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nimessagebox.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<unsigned int (*)(const char *, const char *, void *), &NiMessageBox>;

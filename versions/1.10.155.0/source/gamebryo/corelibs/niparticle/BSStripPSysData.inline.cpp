// The inline functions and templates of headers that the original's compiler wrote out for BSStripPSysData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSStripPSysData;

#include "gamebryo/corelibs/niparticle/bsstrippsysdata.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<void (BSStripPSysData::StripData::*)(), &BSStripPSysData::StripData::DecLastIndex>;
template struct Emit<void (BSStripPSysData::StripData::*)(), &BSStripPSysData::StripData::IncFirstIndex>;
template struct Emit<void (BSStripPSysData::StripData::*)(), &BSStripPSysData::StripData::IncLastIndex>;
template struct Emit<int (BSStripPSysData::StripData::*)(int), &BSStripPSysData::StripData::PrevIndex>;

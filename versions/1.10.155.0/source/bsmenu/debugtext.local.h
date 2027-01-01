#pragma once
#include "bscore/bsstring.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class NiNode;
template <class T, int U> class DynamicMemoryManagementPol;
namespace Scaleform { namespace GFx { class DrawText; }}

struct DebugTextData {
    DebugTextData();
    ~DebugTextData();
    float fX;  // 0x0
    float fY;  // 0x4
    int iJustify;  // 0x8
    NiPointer<NiNode> spNode;  // 0x10
    BSStringT<char, -1, DynamicMemoryManagementPol> pText;  // 0x18
    float fDie;  // 0x28
    NiColorA Color;  // 0x2c
    Scaleform::GFx::DrawText * pDrawText;  // 0x40
};

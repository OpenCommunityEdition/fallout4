#pragma once
#include "bscore/bsstring.h"
#include "bsmain/bsutilities.h"
#include "gamebryo/corelibs/nimain/nicolor.h"

class CombatDebugText;
class IDebugText;

class CombatDebugText {
public:
    enum LOCATION {
        LEFT,
        CENTER,
        RIGHT,
    };
protected:
    CombatDebugText(CombatDebugText &);
public:
    CombatDebugText(IDebugText *apDebugText, CombatDebugText::LOCATION aeLocation, CombatDebugText::LOCATION aeJustify);
    void SetLocation(CombatDebugText::LOCATION aeLocation) {
        eLocation = aeLocation;
        eJustify = aeLocation;
    }
    void SetLocation(CombatDebugText::LOCATION aeLocation, CombatDebugText::LOCATION aeJustify) {
        eLocation = aeLocation;
        eJustify = aeJustify;
    }
    void SetColor(const NiColorA &arColor) { Color = arColor; }
    void ClearColor() { Color = DEFAULT_COLOR; }
    void Indent(int aiIndent) const { iIndent = BSMAX(iIndent + aiIndent, 0); }
    void Print(const char *apText, ...) const;
    void PrintLine(const NiColorA &arColor, const char *apText, ...) const;
    void PrintLine(const char *apText, ...) const;
    void Append(const char *apText, ...) const;
    void AppendLine(const char *apText, ...) const;
    void FlushLine() const;
    void SkipLine() const { PrintLine(""); }
    void SkipLines(unsigned int auiCount) const {
        for (unsigned int i = 0; i < auiCount; i++)
            PrintLine("");
    }
    unsigned int GetCurrentLine() const;
    unsigned int GetMaxLines() const;
protected:
    void AddText(const char *apText, char *aArgs) const;
    void SetupIndentation() const;
public:
    static const NiColorA DEFAULT_COLOR;
protected:
    IDebugText *pDebugText;
    CombatDebugText::LOCATION eLocation;
    CombatDebugText::LOCATION eJustify;
    mutable int iIndent;
    NiColorA Color;
    BSStringT<char, -1, DynamicMemoryManagementPol> CurrentLine;
};

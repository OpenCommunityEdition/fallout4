#pragma once
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/idebugtextdefs.h"

class NiColorA;

class IDebugText {
public:
    virtual ~IDebugText() {}
    virtual void Reset() = 0;
    virtual void SkipLine(DEBUGTEXT_LOCATION, int) = 0;
    virtual int PrintX(int, const char *, ...) = 0;
    virtual int PrintX(int, DEBUGTEXT_LOCATION, DEBUGTEXT_JUSTIFY, const char *, ...) = 0;
    virtual int VAPrintX(int, DEBUGTEXT_LOCATION, DEBUGTEXT_JUSTIFY, const char *, char *, const NiColorA *) = 0;
    virtual int PrintLine(DEBUGTEXT_LOCATION, DEBUGTEXT_JUSTIFY, const char *, ...) = 0;
    virtual int VAPrintLine(DEBUGTEXT_LOCATION, DEBUGTEXT_JUSTIFY, const char *, char *, const NiColorA *) = 0;
    virtual int PrintXC(int, const NiColorA &, const char *, ...) = 0;
    virtual int PrintXC(int, const NiColorA &, DEBUGTEXT_LOCATION, DEBUGTEXT_JUSTIFY, const char *, ...) = 0;
    virtual int PrintLineC(const NiColorA &, DEBUGTEXT_LOCATION, DEBUGTEXT_JUSTIFY, const char *, ...) = 0;
    virtual int GetCurrentLine(DEBUGTEXT_LOCATION) = 0;
    virtual void SetCurrentLine(DEBUGTEXT_LOCATION, int) = 0;
    virtual int GetLineHeight() const = 0;
    virtual const char * GetText(DEBUGTEXT_LOCATION, DEBUGTEXT_JUSTIFY, int) = 0;
    virtual bool ClearText(int, int, DEBUGTEXT_JUSTIFY) = 0;
};

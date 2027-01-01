#pragma once
#include "bscore/win32/bsstring_win32.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmenu/idebugtext.h"
#define BS_ALT_DEBUGTEXTMANAGER   // the pages found that header by another path
#include "game/debug/debugtextmanager.h"

class TESObjectREFR;

typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > TESObjectREFRPtr;

// A page of the debug text. Each one registers itself with the DebugTextManager under a name, through the factory that these two macros make.
#define DECLARE_DEBUG_TEXT_PAGE()                                       \
    struct _DTPFactory {                                                \
        _DTPFactory();                                                  \
        static IDebugTextPage *_FactoryNew(TESObjectREFR *apRefr);      \
    };                                                                  \
private:                                                                \
    static _DTPFactory _TheFactory;                                     \
public:

#define IMPLEMENT_DEBUG_TEXT_PAGE(CLASS, NAME)                                              \
    CLASS::_DTPFactory CLASS::_TheFactory;                                                  \
    CLASS::_DTPFactory::_DTPFactory() {                                                     \
        DebugTextManager::Instance()->RegisterDebugPage(NAME, &_FactoryNew);                \
    }                                                                                       \
    IDebugTextPage *CLASS::_DTPFactory::_FactoryNew(TESObjectREFR *apRefr) {                \
        return new CLASS(apRefr);                                                           \
    }

class IDebugTextPage {
public:
    virtual ~IDebugTextPage() {}
    virtual int GetNumSubPages() { return 1; }
    virtual void RenderPage(IDebugText *, int) = 0;
protected:
    virtual void PrepareToRender(IDebugText *apDebugText, int aiScreenSubPage) {
        apDebugText->Reset();
        if (GetNumSubPages() > 1) {
            char pstring[64];
            BSsprintf(pstring, sizeof(pstring), "Page %d of %d", aiScreenSubPage + 1, GetNumSubPages());
            apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, pstring);
        }
    }
public:
    static void ClearRemainingLines(IDebugText &arDebugText);
};

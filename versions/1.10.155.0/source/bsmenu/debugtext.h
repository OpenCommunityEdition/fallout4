#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/idebugtext.h"
#include "bsmenu/idebugtextdefs.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/nitlist.h"

class BSTArrayHeapAllocator;
class DebugText;
class DebugTextExtraData;
class NiAVObject;
class NiColorA;
class NiNode;
class NiRTTI;
struct DebugTextData;
template <class T, int U> class DynamicMemoryManagementPol;

class DebugTextExtraData : public NiExtraData {
public:
    virtual const NiRTTI * GetRTTI() const;
    DebugTextExtraData(NiNode *, const char *, int, int);
    DebugTextExtraData();
    static const NiRTTI ms_RTTI;
    NiNode * pBillboard;  // 0x18
    BSStringT<char, -1, DynamicMemoryManagementPol> xString;  // 0x20
    int iHeight;  // 0x30
    int iOldCenter;  // 0x34
};

class DebugText : public IDebugText {
public:
    enum DEBUG_TEXT_PRINT_TYPE {
        DTPT_BY_INDEX,
        DTPT_SPECIFIED,
    };
    struct sPrintData {
        DebugTextData * pTextData;  // 0x0
        DebugText::DEBUG_TEXT_PRINT_TYPE eType;  // 0x8
        int iIndex;  // 0xc
        int iLineNumber;  // 0x10
        float fDie;  // 0x14
        int iFont;  // 0x18
    };
    typedef BSTArray<DebugText::sPrintData *, BSTArrayHeapAllocator> PrintData;
    DebugText();
    virtual ~DebugText();
    static DebugText * Instance(bool abCreate);
    static void Free();
    static void ToggleDebugPages();
    static bool QDebugPagesShown() { return bDebugPages; }
    static void ToggleFullHelp();
    static bool QFullHelpShown() { return bFullHelp; }
    static void ResetDebugMenu();
    static float GetDebugTextFontHeight();
    virtual void Reset();
    virtual void SkipLine(DEBUGTEXT_LOCATION aeLocation, int aiSkip);
    virtual int PrintX(int aiX, DEBUGTEXT_LOCATION aeLocation, DEBUGTEXT_JUSTIFY aeJustify, const char * apFormatString, ...);
    virtual int PrintX(int aiX, const char * apFormatString, ...);
    virtual int VAPrintX(int aiX, DEBUGTEXT_LOCATION aeLocation, DEBUGTEXT_JUSTIFY aeJustify, const char * apFormatString, char * aArgs, const NiColorA * apColor);
    virtual int PrintLine(DEBUGTEXT_LOCATION aeLocation, DEBUGTEXT_JUSTIFY aeJustify, const char * apFormatString, ...);
    virtual int VAPrintLine(DEBUGTEXT_LOCATION aeLocation, DEBUGTEXT_JUSTIFY aeJustify, const char * apFormatString, char * aArgs, const NiColorA * apColor);
    virtual int PrintXC(int aiX, const NiColorA & aColor, DEBUGTEXT_LOCATION aeLocation, DEBUGTEXT_JUSTIFY aeJustify, const char * apFormatString, ...);
    virtual int PrintXC(int aiX, const NiColorA & aColor, const char * apFormatString, ...);
    virtual int PrintLineC(const NiColorA & aColor, DEBUGTEXT_LOCATION aeLocation, DEBUGTEXT_JUSTIFY aeJustify, const char * apFormatString, ...);
    virtual int GetCurrentLine(DEBUGTEXT_LOCATION aeLocation);
    virtual void SetCurrentLine(DEBUGTEXT_LOCATION aeLoc, int aiLine) { iHeight[aeLoc] = aiLine; }
    virtual int GetLineHeight() const;
    virtual const char * GetText(DEBUGTEXT_LOCATION aeLocation, DEBUGTEXT_JUSTIFY aeJustify, int aiLine);
    virtual bool ClearText(int aiXPos, int aiYPos, DEBUGTEXT_JUSTIFY aeJustify);
    int Print(const char * apText, float afX, float afY, int aiJustify, int aiLine_num, float afDie, int aiFont, const NiColorA * apColor);
    int Print(const char * apText, int aiIndex);
    void DeleteAllDebugText();
protected:
    NiNode * CreateDebugText(const char *, float, float, int, int, const NiColorA *);
public:
    const char * GetDebugText(float afX, float afY, int aiJustify);
    bool GetDebugText(char * apBuf, float afX, float afY, int aiJustify);
    static void ScaleformDisplayDebugText();
    void HandleQueuedPrints();
    static void SetColor(DebugTextData & arText, const NiColorA * apColor);
    static void ClearFloatingText(NiNode * apTarget, int aiHeight);
    static void ClearFloatingText(NiAVObject * apTarget, int aiHeight);
    static bool AddFloatingText(NiNode * apTarget, const char * apString, int aiHeight, float afDie);
    static bool AddFloatingText(NiAVObject * apTarget, const char * apString, int aiHeight, float afDie);
    static DebugTextExtraData * GetFloatingText(NiNode *, const char *, int, int &);
    void ClearPrintQueue();
private:
    static DebugText * pInstance;
    static bool bFullHelp;
    static bool bDebugPages;
    static float fFontHeight;
    NiTList<DebugTextData *> xFloatingTextList;  // 0x8
    BSTArray<DebugText::sPrintData *, BSTArrayHeapAllocator> xPrintData;  // 0x20
    BSSpinLock PrintLock;  // 0x38
    int iFontHeight;  // 0x40
    int iHeight[3];  // 0x44
    int iXLocation[3];  // 0x50
};

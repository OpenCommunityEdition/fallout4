#pragma once
#include "bscore/bsstring.h"
#include "bscore/bstsingleton.h"

class ConsoleLog;
template <class T, int U> class DynamicMemoryManagementPol;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class ConsoleLog : public BSTSingletonSDM<ConsoleLog, BSTSingletonSDMOpStaticBuffer> {
public:
    ConsoleLog() : bUseConsoleOverlay(false) {}
    void PrintLine(const char *apFormat, ...);
    void Print(const char *apFormat, char *aArgList);
    void AddString(const char *apString);
    const char *QBuffer() const { return Buffer.QLength() > 0 ? Buffer.QString() : nullptr; }
    void ClearBuffer() { Buffer.Set("", 0); }
    void SetUseConsoleOverlay(bool abValue) { bUseConsoleOverlay = abValue; }
protected:
    BSStringT<char, -1, DynamicMemoryManagementPol> Buffer;
    bool bUseConsoleOverlay;
};

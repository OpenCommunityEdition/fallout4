#pragma once
#include "bscore/bsstring.h"
#include "bscore/bstsingleton.h"

class ConsoleLog;
template <class T, int U> class DynamicMemoryManagementPol;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class ConsoleLog : public BSTSingletonSDM<ConsoleLog, BSTSingletonSDMOpStaticBuffer> {
public:
    ConsoleLog();
    void PrintLine(const char * apFormat, ...);
    void Print(const char * apFormat, char * aArgList);
    void AddString(const char * apString);
    const char * QBuffer() const;
    void ClearBuffer();
    void SetUseConsoleOverlay(bool abValue);
protected:
    BSStringT<char, -1, DynamicMemoryManagementPol> Buffer;  // 0x8
    bool bUseConsoleOverlay;  // 0x18
};

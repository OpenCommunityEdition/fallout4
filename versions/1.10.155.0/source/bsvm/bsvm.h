#pragma once
#include <functional>
#include "bscore/bseventflags.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bsthread.h"
#include "bssystem/bsfixedstring.h"

class BSTArrayHeapAllocator;

namespace BSVM {

enum CHARS {
    LEFT = 1,
    RIGHT,
    UP,
    DOWN,
    DEL,
    BACKSPACE = 8,
    RET = 13,
    ESC = 27,
};

class VMBase : public BSThread {
public:
    virtual bool HasTerminal();
    virtual void SetTerminal(unsigned int, unsigned int, void *) = 0;
    virtual const char *GetPath() const;
protected:
    virtual void ExecuteCommands() = 0;
    virtual char *TerminalMem() const = 0;
public:
    VMBase(const char *apName);
    virtual ~VMBase();
    void SetActive(bool abTF) { bActive = abTF; }
    bool QActive() const { return bActive; }
    void SetIdle(bool abTF) { bIdle = abTF; }
    bool QIdle() const { return bIdle; }
    void SetOutputFunc(void (*apFunc)(const char *));
    void OutputString(const char *apString) const {
        if (pOutputFunc)
            pOutputFunc(apString);
    }
    void ClearInputBuffer();
    void AddChar(unsigned int auiValue);
    unsigned char GetChar();
    void Start(void (*apFunc)(const char *), BSThread::StackSize aeStackSize, int aiPriority);
    void AddCommand(const char *apCommand);
    void SetShutDown() {
        bShutDown = true;
        ExeEvent.Signal();
        while (bRunning)
            Sleep(0);
    }
    bool QShutDown() const { return bShutDown; }
    unsigned int QRows() const { return Rows; }
    unsigned int QCols() const { return Cols; }
    unsigned int GetScreenSize() const { return Cols * Rows; }
    bool QDirty() const { return bDirty; }
    void SetDirty() { bDirty = true; }
    char GetTerminalChar(unsigned int auiCol, unsigned int auiRow) const;
    void SetTerminalChar(unsigned int auiCol, unsigned int auiRow, char aChar) const;
    char *GetTerminalRow(unsigned int auiRow) const;
    void ComposeScreen(std::function<void __cdecl(char const *)> &apOutput);
protected:
    const char *GetCommand();
    void ClearCommands();
    virtual unsigned int ThreadProc();
public:
    static const unsigned int uiMAXCHARS;
protected:
    BSSpinLock InputLock;
    BSTArray<char *> InputA;
    BSFixedString ThreadName;
    void (*pOutputFunc)(const char *);
    BSEventFlag ExeEvent;
    BSTArray<unsigned char> CharA;
    unsigned int Rows;
    unsigned int Cols;
    volatile bool bShutDown;
    volatile bool bRunning;
    volatile bool bActive;
    volatile bool bIdle;
    volatile bool bDirty;
};

}  // namespace BSVM

#pragma once
#include "bscore/bsscraparray.h"
#include "bscore/bstsingleton.h"
#include "bscore/memoryheap.h"
#include "bsvm/bsvm.h"

class BSFixedString;
struct lua_State;
struct luaL_Reg;
namespace BSVM { namespace Lua { class LuaMemory; class LuaThread; struct LuaLibrary; struct TerminalBuffer; }}

namespace BSVM {

namespace Lua {

class LuaMemory : public MemoryHeap, public BSTSingletonSDM<BSVM::Lua::LuaMemory, BSTSingletonSDMOpStaticBuffer> {
public:
    LuaMemory();
    void *ReAllocate(void *apOldMem, unsigned __int64 aNewSize);
    void Init();
private:
    static const unsigned int TotalMemoryC;
    static const unsigned int StartupMemoryC;
};

struct TerminalBuffer {
    unsigned int Size;
    char pData[1];
};

class LuaThread : public BSVM::VMBase, public BSTSingletonSDM<BSVM::Lua::LuaThread, BSTSingletonSDMOpStaticBuffer> {
public:
    LuaThread();
    virtual ~LuaThread();
    void SetFormatFunc(void *apFunc);
    bool QFormatOn() const;
    void SetFormatOn(bool abTF);
    void RegisterLibraries(const BSVM::Lua::LuaLibrary *apLibraries);
    virtual const char *GetPath() const;
    void SetPaths();
    int MakeList(const BSScrapArray<float> &arFrom);
    int MakeList(const BSScrapArray<unsigned int> &arFrom);
    int MakeList(const BSScrapArray<const char *> &arFrom);
    int MakeList(const BSScrapArray<BSFixedString> &arFrom);
protected:
    virtual char *TerminalMem() const;
    const char *FormatLine(const char *apInput);
    void ExecuteCommand(const char *apCommand);
    virtual void ExecuteCommands();
    virtual void SetTerminal(unsigned int aRows, unsigned int aCols, void *apMemoryView);
    virtual unsigned int ThreadProc();
    virtual bool HasTerminal();
    void RegisterDefaultFuncs();
public:
    static luaL_Reg FunctionDefA[];
    static BSVM::Lua::LuaLibrary *pLibraries;
    char PathA[260];
    lua_State *pLState;
    void *pFormatFunc;
    BSVM::Lua::TerminalBuffer *pScreen;
    bool bFormatOn;
};

}  // namespace Lua

}  // namespace BSVM

#include "bscore/bsscraparray.h"
#include "bscore/bstscraphashmap.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bslua/lua.hpp"
#include "bsmenu/bsguioverlay.h"
#include "bsmenu/bsoverlaymanager.h"
#include "bsmenu/interfacestrings.h"
#include "bsmenu/iuimessagedata.h"
#include "bsmenu/uimessagequeue.h"
#include "bssystem/bssystemdir.h"
#include "bssystem/bssystemfile.h"
#include "bsvm/bsvm.h"
#include "bsvm/lua/bslua.h"
#include "game/ai/playercharacter.h"
#include "game/interface/menus/console.h"
#include "game/interface/menus/consolelog.h"
#include "game/interface/menus/luaconsole.h"
#include "game/interface/uimessagedata.h"
#include "gamebryo/corelibs/nisystem/nifilename.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/tesform.h"

#undef BS_FILE
#define BS_FILE "Interface\\Menus\\LuaConsole.cpp"
namespace BSVM { namespace Lua { bool GetFormatOn(); }}
namespace BSVM { namespace Lua { void SetFormatOn(bool abTF); }}
namespace BSVM { namespace Lua { BSVM::VMBase *GetVM(); }}
namespace BSVM { namespace Lua { BSVM::VMBase *Start(void (*apFunc)(const char *), BSThread::StackSize aStackSize, int aPriority, BSVM::Lua::LuaLibrary *apLibraries); }}
namespace BSVM { namespace Lua { void Stop(); }}
namespace BSVM { namespace Lua { int bsfixedstringnewset(lua_State *arSource, const BSFixedString &pstring); }}
void SetLuaTerminalDims(const BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int> > &arDims);
void RunBatch(const char *apFileName);
namespace ScriptUtil { BSPointerHandle<TESObjectREFR> PlaceAtMeFunctionBase(TESObjectREFR *apPlaceAtRef, TESObject *apObject, int aiCount, int aiDistance, int aiDirection, float afHealthPerc, bool abForcePersist); }
namespace ScriptUtil { BSPointerHandle<TESObjectREFR> PlaceAtMeFunctionBase(TESObjectREFR *apPlaceAtRef, TESObject *apObject, unsigned int aiCount, const NiPoint3 &arCenter, const NiPoint3 &arRotation, float afHealthPerc, bool abForcePersist, bool abForceZ); }
namespace BSGraphics { extern BSGraphics::State gState; }
extern NiPointer<PlayerCharacter> pPlayer;
namespace BSVM { namespace Lua { 
const float fLUATERMINAL_COLSCALE = 8.0f;
const float fLUATERMINAL_ROWSCALE = 18.5f;
bool bCompileMode = false;
int bs(lua_State *apState);
int ttsize(lua_State *apState);
int setterminal(lua_State *apState);
int allcells(lua_State *apState);
int coc(lua_State *apState);
int allspawnables(lua_State *apState);
int spawnobj(lua_State *apState);
int allbats(lua_State *apState);
int runbat(lua_State *apState);
luaL_Reg MethodA[] = {{"bs", bs}, {"ttsize", ttsize}, {"setterminal", setterminal}, {"allcells", allcells}, {"coc", coc}, {"allspawnables", allspawnables}, {"spawnobj", spawnobj}, {"allbats", allbats}, {"runbat", runbat}, {nullptr, nullptr}};
LuaLibrary GameLibraryA[] = {{"bsgame", MethodA}, {nullptr, nullptr}};
}}
namespace BSVM { namespace Lua { 

}}

namespace BSVM { namespace Lua {

BSString QueuedInput;

void OutputFunc(const char *apInput) {
    BSCoreMessage::DebugString(apInput);
    if (ConsoleLog::QInitialized())
        ConsoleLog::QInstance().AddString(apInput);
}

void Bridge::SetPrompt() {
    bool bformatMode = GetFormatOn();
    const char *pprompt = GetOn() ? (bCompileMode ? "... " : bformatMode ? "=)) " : "))) ") : "--- ";
    Console::SetPrompt(pprompt);
    UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QConsole(), UIMT_UPDATE);
}

bool Bridge::GetOn() {
    VMBase *pvm = GetVM();
    return pvm && pvm->QActive();
}

void Bridge::SetOn(bool abTF) {
    VMBase *pvm = Start(OutputFunc, BSThread::SS_64K, 0, GameLibraryA);
    if (pvm)
        pvm->SetActive(abTF);
    SetPrompt();
}

void Bridge::Kill() { Stop(); }

int bs(lua_State *) {
    Bridge::QInstance().SetOn(false);
    return 0;
}

int ttsize(lua_State *apState) {
    unsigned int icols = static_cast<unsigned int>(BSGraphics::gState.uiBackBufferWidth / fLUATERMINAL_COLSCALE);
    float frows = BSMAX(BSGraphics::gState.uiBackBufferHeight / fLUATERMINAL_ROWSCALE - 2.0f, 1.0f);
    lua_pushinteger(apState, icols);
    lua_pushinteger(apState, static_cast<unsigned int>(frows));
    return 2;
}

int setterminal(lua_State *apState) {
    BSTPoint2<unsigned int> pos;
    BSTPoint2<unsigned int> dim;
    pos.x = luaL_checkinteger(apState, 1);
    pos.y = luaL_checkinteger(apState, 2);
    dim.y = luaL_checkinteger(apState, 3);
    dim.x = luaL_checkinteger(apState, 4);
    void *pbuffer = lua_touserdata(apState, 5);
    GetVM()->SetTerminal(dim.y, dim.x, pbuffer);
    BSTSmartPointer<BSGUIOverlay> spoverlay;
    BSFixedString name("LuaTerminal0");
    BSOverlayManager::QInstance().GetOverlay(name, spoverlay);
    auto activatefn = [](const char *apName) {
        std::unique_ptr<ConsoleData> pdata = UIMessageDataFactory::CreateT<ConsoleData>();
        pdata->Type = ConsoleData::ActiveOverlay;
        pdata->pString = apName ? new BSString(apName) : nullptr;
        UIMessageQueue::QInstance().AddMessage<ConsoleData>(InterfaceStrings::QConsole(), UIMT_UPDATE, pdata);
    };
    if (dim.y > 0) {
        SetLuaTerminalDims(dim);
        if (!spoverlay)
            BSOverlayManager::QInstance().AddOverlay(BSFixedString("LuaTerminal"), spoverlay);
        pos.x *= 10;
        pos.y *= 10;
        spoverlay->SetPosition(pos);
        activatefn(name);
    } else
        activatefn(nullptr);
    return 0;
}

int allcells(lua_State *apState) {
    BSTScrapHashMap<BSFixedString, unsigned int> destMap(0x4000);
    lua_createtable(apState, 0, 0);
    unsigned int i = 1;
    auto fn = [&apState, &i, &destMap](const BSFixedString &arName, const TESForm *apForm) -> BSContainer::ForEachResult {
        if (apForm && apForm->GetFormType() == CELL_ID) {
            lua_pushinteger(apState, i++);
            bsfixedstringnewset(apState, arName);
            lua_settable(apState, -3);
            destMap.SetAt(arName, 1);
        }
        return BSContainer::Continue;
    };
    TESForm::ForEachNamedForm(fn);
    std::function<void(const char *, const char *)> fn2 = [&destMap, &apState, &i](const char *apCell, const char *) {
        if (apCell) {
            BSFixedString cell(apCell);
            unsigned int uivalue;
            if (!destMap.GetAt(cell, uivalue)) {
                lua_pushinteger(apState, i++);
                bsfixedstringnewset(apState, cell);
                lua_settable(apState, -3);
            }
        }
    };
    TESDataHandler::QInstance().RunCellEditorIDLookUp(fn2, true);
    return 1;
}

int coc(lua_State *apState) {
    const char *pstring = luaL_checklstring(apState, 1, 0);
    if (pstring)
        pPlayer->CenterOnCell(pstring, nullptr);
    return 0;
}

int allspawnables(lua_State *apState) {
    lua_createtable(apState, 0, 0);
    unsigned int i = 1;
    auto fn = [&apState, &i](const BSFixedString &arName, const TESForm *apForm) -> BSContainer::ForEachResult {
        if (apForm && (apForm->GetFormType() == 0x2e || apForm->GetFormType() == 0x38 || apForm->IsBoundObject())) {
            lua_pushinteger(apState, i++);
            bsfixedstringnewset(apState, arName);
            lua_settable(apState, -3);
        }
        return BSContainer::Continue;
    };
    TESForm::ForEachNamedForm(fn);
    return 1;
}

int spawnobj(lua_State *apState) {
    const char *pstring = luaL_checklstring(apState, 1, 0);
    if (pstring) {
        NiPoint3 origin;
        NiPoint3 direction;
        pPlayer->GetEyeVector(origin, direction, true);
        origin += direction * 256.0f;
        TESObject *pitem = static_cast<TESObject *>(TESForm::GetFormByEditorID(pstring));
        ScriptUtil::PlaceAtMeFunctionBase(pPlayer, pitem, 1, origin, pPlayer->GetAngleOnReference(), 1.0f, false, false);
    }
    return 0;
}

}}  // namespace BSVM::Lua

namespace BSVM { namespace Lua { namespace {

void ReadComment(const char *apFilePath, BSStaticStringT<128> &arDest) {
    BSSystemFile f(apFilePath, BSSystemFile::AM_RDONLY, BSSystemFile::OM_NONE, false, 0, false);
    char buffer[2] = " ";
    bool bfirst = true;
    unsigned __int64 read;
    while (true) {
        BSSystemFile::ErrorCode res = f.Read(buffer, 1, read);
        if (res != BSSystemFile::EC_NONE) {
            arDest += "!Error";
            break;
        }
        if (read == 0 || buffer[0] == '\r')
            break;
        if (bfirst) {
            bfirst = false;
            arDest += buffer[0] != ';' ? " - " : " ";
        }
        arDest += buffer;
        if (arDest.QLength() == arDest.QMaxLength() - 1)
            break;
    }
}

}}}  // namespace BSVM::Lua

namespace BSVM { namespace Lua {

int allbats(lua_State *apState) {
    BSScrapArray<BSFixedString> destA(0x10000);
    const char *ppath = luaL_checklstring(apState, 1, 0);
    lua_createtable(apState, 0, 0);
    unsigned int i = 1;
    auto fn = [&apState, &i](const char *apFilePath) -> BSContainer::ForEachResult {
        NiFilename name(apFilePath);
        if (BSstricmp(name.GetExt(), ".txt") == 0) {
            BSStaticStringT<128> line(name.GetFilename());
            ReadComment(apFilePath, line);
            line.MakeLower();
            lua_pushinteger(apState, i++);
            lua_pushstring(apState, line.QString());
            lua_settable(apState, -3);
        }
        return BSContainer::Continue;
    };
    BSSystemDir::ForEachFile(ppath, fn, true);
    return 1;
}

int runbat(lua_State *apState) {
    const char *pstring = luaL_checklstring(apState, 1, 0);
    if (pstring)
        RunBatch(pstring);
    return 0;
}

}}  // namespace BSVM::Lua

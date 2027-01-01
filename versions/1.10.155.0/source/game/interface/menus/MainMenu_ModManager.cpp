#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include "MemoryManager.h"
#include <stdlib.h>
#include "BSSimpleList.h"
#include <functional>
#include <new>
#include <windows.h>
#include <stdint.h>
#include "BSScrapArray.h"
#include <vector>
#include <memory>
#include <type_traits>
#include <intrin.h>

// @f4 0x140b5f3f0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_140b5f400 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140b5f400

// @f4 0x140b5f410
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_140b5f420 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140b5f420

// @f4 0x140b5f450
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_140b5f460 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140b5f460

// @f4 0x140b5f460
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b5f470 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_3917b636_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140b5f470

// @f4 0x140b5f4b0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b5f4c0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140b5f4c0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140b5f4c0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140b5f4c0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140b5f4c0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140b5f4c0** item)
{
    EntryManager140b5f4c0* manager = DAT_1458cd0a0;
    Entry140b5f4c0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140b5f4c0

// @f4 0x140b5fad0
// StartMenuBase::ModManager_MapCodeObjectFunctions   mainmenu_modmanager.cpp:4444
namespace f4m_140b5fae0 {
class SWFToCodeFunctionHandler {
public:
    void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(const char* name, unsigned id);
};

void StartMenuBase_ModManager_MapCodeObjectFunctions(SWFToCodeFunctionHandler* handler)
{
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("InitModManager", 67);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("FollowMod", 68);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("UnfollowMod", 69);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("RateMod", 70);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("DownloadMod", 72);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("UpdateMod", 73);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("DeleteMod", 74);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("DeleteModFromLibrary", 75);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("onDisabledLibraryPress", 76);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("onBlacklistLibraryPress", 77);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("ReportMod", 71);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("InstallMod", 78);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("UninstallMod", 79);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("InstallMod_NonBnet", 80);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("UninstallMod_NonBnet", 81);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("searchForMods", 82);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("onInitEULAAccepted", 84);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("StartCategoryRefresh", 85);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("populateDetails", 86);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("confirmCloseManager", 90);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("attemptCloseManager", 91);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("LoadThumbnail", 92);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("UnregisterImage", 93);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("onDisplayImage", 94);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("DeleteAllMods", 87);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("DisableAllMods", 88);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("UnlinkFromThirdParty", 89);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("onLibraryReorderComplete", 95);
}
}   // namespace f4m_140b5fae0

// @f4 0x140b5fd30
// StartMenuBase::ModManager_Call   mainmenu_modmanager.cpp:4480
namespace f4m_140b5fd40 {
namespace Scaleform {
namespace GFx {
class ObjectInterface;
class Value;
bool GFx_Value_op_equals(const Value *self, const Value &other);
void Value_ObjectInterface_ObjectRelease(ObjectInterface *self, Value *value, void *data);

class Value {
public:
  enum ValueType {
    VT_Undefined = 0,
    VT_Boolean = 2,
    VT_String = 6,
    VTC_ManagedBit = 0x40,
    VTC_ConvertBit = 0x80,
    VTC_TypeMask = VTC_ConvertBit | 0x0f
  };
  union ValueUnion {
    bool BValue;
    int IValue;
    double NValue;
    const char *pString;
    const char **pStringManaged;
    void *pData;
  };

  Value() : pObjectInterface(0), Type(VT_Undefined) {}
  ~Value() {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = VT_Undefined;
  }
  bool IsManagedValue() const {
    return ((static_cast<uint32_t>(Type) >> 6) & 1) != 0;
  }
  bool IsBool() const { return (Type & VTC_TypeMask) == VT_Boolean; }
  bool IsString() const { return (Type & VTC_TypeMask) == VT_String; }
  bool GetBool() const { return mValue.BValue; }
  int GetInt() const { return mValue.IValue; }
  double GetNumber() const { return mValue.NValue; }
  const char *GetString() const {
    return IsManagedValue() ? *mValue.pStringManaged : mValue.pString;
  }
  void ReleaseManagedValue() {
    Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
    pObjectInterface = 0;
  }
  __forceinline void SetBoolean(bool b) {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = VT_Boolean;
    mValue.BValue = b;
  }
  bool operator==(const Value &other) const { return GFx_Value_op_equals(this, other); }

  ObjectInterface *pObjectInterface;
  ValueType Type;
  ValueUnion mValue;
  uint64_t DataAux;
};

class FunctionHandler {
public:
  struct Params {
    Value *retVal;
    void *movie;
    Value *self;
    Value *argsWithThisRef;
    Value *args;
    unsigned argCount;
    void *userData;
  };
};
} // namespace GFx
} // namespace Scaleform
using Scaleform::GFx::Value;

class BSInputDeviceManager;
class ControlMap;
class MessageMenuManager;
class IMessageBoxCallback;

struct VirtualKeyboardInfo {
  const char *text;
  void (*done)(void *, const char *);
  void *reserved0;
  void *reserved1;
  unsigned maxLength;
  unsigned type;
  bool flagA;
  bool flagB;
  VirtualKeyboardInfo()
      : text(0), done(0), reserved0(0), reserved1(0), maxLength(0x40), type(0),
        flagA(false), flagB(false) {}
};

class BSVirtualKeyboardDevice {
public:
  virtual void Unk00();
  virtual void Unk01();
  virtual void Unk02();
  virtual void Unk03();
  virtual void Unk04();
  virtual void Unk05();
  virtual void Open(VirtualKeyboardInfo &info);
};

extern void MessageMenuManager_CreateOKMessage(MessageMenuManager *self, const char *apHeaderText,
                          const char *apBodyText,
                          IMessageBoxCallback *apCallback, int aWarningContext,
                          bool aEnsureUnique);
extern void ControlMap_SetTextEntryMode(ControlMap *self, bool abAllow);
extern BSVirtualKeyboardDevice *BSInputDeviceManager_QVkeyboard(BSInputDeviceManager *self);
extern void ModManager_ShowSpinnerText(const char *astrText);
extern bool ModManager_AttemptToCloseManager(Value &arMenuObj);
extern void ModManager_VirtualKeyboardDone(void *, const char *);

extern void ModManager_StartInitModManager(Value &, Value &, Value &);
extern void ModManager_FollowMod(Value &);
extern void ModManager_UnfollowMod(Value &);
extern void ModManager_RateMod(Value &, float);
extern void ModManager_StartModDownload(Value &);
extern void ModManager_UpdateMod(Value &);
extern void ModManager_DeleteMod(Value &);
extern void ModManager_DeleteModFromLibrary(Value &);
extern void ModManager_ReportMod(Value &);
extern void ModManager_InstallMod(Value &);
extern void ModManager_UninstallMod(Value &);
extern void ModManager_InstallMod_NonBNet(Value &);
extern void ModManager_UninstallMod_NonBNet(Value &);
extern void ModManager_SearchForMods(const char *);
extern void ModManager_AttemptLogin(const char *, const char *, bool);
extern void ModManager_EnterEulaScreen();
extern void ModManager_AcceptLegalDocument(int);
extern void ModManager_CreateQuickAccount(Value &, bool, bool);
extern void ModManager_StartCategoryRefresh(unsigned);
extern void ModManager_PopulateDetailedInfo(Value &);
extern void ModManager_ConfirmCloseManager();
extern void ModManager_LoadThumbnail(Value &);
extern void ModManager_UnregisterImage(Value &);
extern void ModManager_OnDisplayImage(Value &);
extern void ModManager_DeleteAllMods();
extern void ModManager_DisableAllMods();
extern void ModManager_SetLoadedPlugins(bool);

extern bool DAT_1438ad930;
extern unsigned ModManager_QueuedActions;
extern MessageMenuManager *DAT_1458d0ae8;
extern ControlMap *DAT_1459da210;
extern BSInputDeviceManager *DAT_145a5f668;
extern Value ModManager_LoginObj;
extern Value ModManager_ManagerObj;
extern const char DAT_142c4bb83[];

class IMenu {
public:
  virtual void Unk00();
  char pad08[0x18];
  Value menuObj;
  char pad40[0x228 - 0x40];
};

class StartMenuBase : public IMenu {
protected:
  void ModManager_Call(const Scaleform::GFx::FunctionHandler::Params &params);
};

// src: PC_PDB_2019 0x140b5fd40
void StartMenuBase::ModManager_Call(
    const Scaleform::GFx::FunctionHandler::Params &params) {
  switch ((int)(uintptr_t)params.userData) {
  case 31: {
    bool flag = DAT_1438ad930;
    params.retVal->SetBoolean(flag);
    break;
  }
  case 67:
    ModManager_StartInitModManager(params.args[0], params.args[1], params.args[2]);
    break;
  case 68:
    ModManager_FollowMod(params.args[0]);
    break;
  case 69:
    ModManager_UnfollowMod(params.args[0]);
    break;
  case 70:
    ModManager_RateMod(params.args[0], (float)params.args[1].GetNumber());
    break;
  case 72:
    ModManager_StartModDownload(params.args[0]);
    break;
  case 73:
    ModManager_UpdateMod(params.args[0]);
    break;
  case 74:
    ModManager_DeleteMod(params.args[0]);
    break;
  case 75:
    ModManager_DeleteModFromLibrary(params.args[0]);
    break;
  case 76:
    MessageMenuManager_CreateOKMessage(DAT_1458d0ae8, DAT_142c4bb83, "$CantInstallMod_Dependency", 0,
                  0x14, false);
    break;
  case 77:
    MessageMenuManager_CreateOKMessage(DAT_1458d0ae8, DAT_142c4bb83, "$CantInstallMod_Invalid", 0,
                  0x14, false);
    break;
  case 71:
    ModManager_ReportMod(params.args[0]);
    break;
  case 78:
    ModManager_InstallMod(params.args[0]);
    break;
  case 79:
    ModManager_UninstallMod(params.args[0]);
    break;
  case 80:
    ModManager_InstallMod_NonBNet(params.args[0]);
    break;
  case 81:
    ModManager_UninstallMod_NonBNet(params.args[0]);
    break;
  case 82:
    ModManager_SearchForMods(params.args[0].GetString());
    break;
  case 48:
    if (params.args[params.argCount - 1] == ModManager_LoginObj ||
        params.args[params.argCount - 1] == ModManager_ManagerObj) {
      ControlMap_SetTextEntryMode(DAT_1459da210, true);
      VirtualKeyboardInfo info;
      if (params.argCount >= 1 && params.args[0].IsString())
        info.text = params.args[0].GetString();
      if (params.argCount >= 2 && params.args[1].IsBool())
        info.flagB = params.args[1].GetBool();
      info.maxLength = 0x40;
      info.done = ModManager_VirtualKeyboardDone;
      info.type = 0x15e;
      BSInputDeviceManager_QVkeyboard(DAT_145a5f668)->Open(info);
    }
    break;
  case 49:
    if (params.args[0] == ModManager_LoginObj)
      ControlMap_SetTextEntryMode(DAT_1459da210, false);
    break;
  case 46:
    if (params.args[2] == ModManager_LoginObj)
      ModManager_AttemptLogin(params.args[0].GetString(), params.args[1].GetString(), false);
    break;
  case 47:
    if (params.args[0] == ModManager_LoginObj)
      ModManager_EnterEulaScreen();
    break;
  case 84:
    ModManager_ShowSpinnerText("$Waiting for data...");
    ModManager_QueuedActions |= 2;
    break;
  case 51:
    if (params.args[1] == ModManager_LoginObj)
      ModManager_AcceptLegalDocument(params.args[0].GetInt());
    break;
  case 50:
    if (params.args[3] == ModManager_LoginObj)
      ModManager_CreateQuickAccount(params.args[0], params.args[1].GetBool(), params.args[2].GetBool());
    break;
  case 85:
    ModManager_StartCategoryRefresh(params.args[0].GetInt());
    break;
  case 86:
    ModManager_PopulateDetailedInfo(params.args[0]);
    break;
  case 90:
    ModManager_ConfirmCloseManager();
    break;
  case 91: {
    bool closed = ModManager_AttemptToCloseManager(menuObj);
    params.retVal->SetBoolean(closed);
    break;
  }
  case 92:
    ModManager_LoadThumbnail(params.args[0]);
    break;
  case 93:
    ModManager_UnregisterImage(params.args[0]);
    break;
  case 94:
    ModManager_OnDisplayImage(params.args[0]);
    break;
  case 87:
    ModManager_DeleteAllMods();
    break;
  case 88:
    ModManager_DisableAllMods();
    break;
  case 95:
    ModManager_SetLoadedPlugins(false);
    break;
  case 42:
    params.retVal->SetBoolean(false);
    break;
  }
}
}   // namespace f4m_140b5fd40

// @f4 0x140b60430
// StartMenuBase::UpdateModManager_RenderLock   mainmenu_modmanager.cpp:4714
namespace f4m_140b60440 {
// src: reasoned name

void ModManager_ProcessPendingImageLoads();
void* ModManager_CleanUpTextureData();

void* StartMenuBase_UpdateModManager_RenderLock()
{
    ModManager_ProcessPendingImageLoads();
    return ModManager_CleanUpTextureData();
}
}   // namespace f4m_140b60440

// @f4 0x140b60450
// StartMenuBase::ShouldUpdateModManager   mainmenu_modmanager.cpp:4721
namespace f4m_140b60460 {
extern uint32_t DAT_145a67a48;

bool StartMenuBase_ShouldUpdateModManager()
{
    return (DAT_145a67a48 & 143) == 10;
}
}   // namespace f4m_140b60460

// @f4 0x140b60470
// StartMenuBase::AttemptCloseModManager   mainmenu_modmanager.cpp:4726
namespace f4m_140b60480 {
void ModManager_AttemptToCloseManager(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void StartMenuBase_AttemptCloseModManager(char* arg0)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x28));
    uint32_t value2 = value1 & 0x8f;
    if (value2 == 0xA) {
        ModManager_AttemptToCloseManager((arg0 + 0x20));
    }
}
}   // namespace f4m_140b60480

// @f4 0x140b60490
// StartMenuBase::HasModPluginOrderChanged   mainmenu_modmanager.cpp:4732
namespace f4m_140b604a0 {
extern uint8_t ModManager_ChangedPluginOrder;

int StartMenuBase_HasModPluginOrderChanged() { return ModManager_ChangedPluginOrder; }
}   // namespace f4m_140b604a0

// @f4 0x140b604a0
// stbi_load_from_memory   stb_image.h:1054
namespace f4m_140b604b0 {
// stb_image read callbacks.  src: stb_image (public domain library)
struct stbi_io_callbacks
{
    int (*read)(void* user, char* data, int size);
    void (*skip)(void* user, int n);
    int (*eof)(void* user);
};

// stb_image decoder input state.  src: stb_image
struct stbi__context
{
    uint32_t img_x;
    uint32_t img_y;
    int img_n;
    int img_out_n;
    stbi_io_callbacks io;          // 0x10
    void* io_user_data;            // 0x28
    int read_from_callbacks;       // 0x30
    int buflen;                    // 0x34
    uint8_t buffer_start[128];     // 0x38
    uint8_t* img_buffer;           // 0xb8
    uint8_t* img_buffer_end;       // 0xc0
    uint8_t* img_buffer_original;  // 0xc8
};

// stb_image PNG decoder state.  src: stb_image
struct stbi__png
{
    stbi__context* s;
    uint8_t* idata;     // 0x08
    uint8_t* expanded;  // 0x10
    uint8_t* out;       // 0x18
};

uint8_t* stbi_load_flip(stbi__context* s, int* x, int* y, int* comp, int req_comp);  // stbi__load_flip

// stbi__start_mem: reads from a memory buffer.
inline void StartMem(stbi__context* s, const uint8_t* buffer, int len)
{
    s->io.read = 0;
    s->read_from_callbacks = 0;
    s->img_buffer = s->img_buffer_original = (uint8_t*)buffer;
    s->img_buffer_end = (uint8_t*)buffer + len;
}

// stbi_load_from_memory
uint8_t* stbi_load_from_memory_f(const uint8_t* buffer, int len, int* x, int* y, int* comp, int req_comp)
{
    stbi__context s;
    StartMem(&s, buffer, len);
    return stbi_load_flip(&s, x, y, comp, req_comp);
}
}   // namespace f4m_140b604b0

// @f4 0x140b60510
// stbi_image_free   stb_image.h:908
namespace f4m_140b60520 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// stbi_image_free: releases an image returned by the loader (STBI_FREE is the game heap).  src: stb_image (public domain library)
void stbi_image_free_f(void* retval_from_stbi_load)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, retval_from_stbi_load, false);
}
}   // namespace f4m_140b60520

// @f4 0x140b60560
// stbi_zlib_decode_malloc_guesssize_headerflag   stb_image.h:3832
namespace f4m_140b60570 {
// src: PC_PDB_2019 0x140b60570

extern "C" {
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980;
}

class MemoryManager {
    friend char* stbi_zlib_decode_malloc_guesssize_headerflag(const char* buffer, int len, int initial_size, int* outlen, int parse_header);
protected:
    static void UpdateInitState(char* mgr, uint32_t* state);
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    void Deallocate(void* ptr, bool aligned);
};

struct stbi_zbuf_140b60570 {
    const char* zbuffer;     // +0x00
    const char* zbuffer_end; // +0x08
    uint64_t unk10;          // +0x10
    char* zout;              // +0x18
    char* zout_start;        // +0x20
    char* zout_end;          // +0x28
    int z_expandable;        // +0x30
    uint8_t unk34[0xfcc];    // total 0x1000
};

extern int stbi_parse_zlib(stbi_zbuf_140b60570* a, int parse_header);

char* stbi_zlib_decode_malloc_guesssize_headerflag(const char* buffer, int len, int initial_size, int* outlen, int parse_header)
{
    stbi_zbuf_140b60570 a;
    if (DAT_1438cce00 != 2) {
        MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    char* p = static_cast<char*>(reinterpret_cast<MemoryManager*>(&DAT_1438cc980)->Allocate(initial_size, 0, false));
    if (!p) {
        return 0;
    }
    a.zbuffer = buffer;
    a.zbuffer_end = buffer + len;
    a.zout_start = p;
    a.zout = p;
    a.zout_end = p + initial_size;
    a.z_expandable = 1;
    if (stbi_parse_zlib(&a, parse_header)) {
        if (outlen) {
            *outlen = static_cast<int>(a.zout - a.zout_start);
        }
        return a.zout_start;
    }
    if (DAT_1438cce00 != 2) {
        MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    reinterpret_cast<MemoryManager*>(&DAT_1438cc980)->Deallocate(a.zout_start, false);
    return 0;
}
}   // namespace f4m_140b60570

// @f4 0x140b60670
// stbi__refill_buffer   stb_image.h:1200
namespace f4m_140b60680 {
// stb_image read callbacks.  src: stb_image (public domain library)
struct stbi_io_callbacks
{
    int (*read)(void* user, char* data, int size);
    void (*skip)(void* user, int n);
    int (*eof)(void* user);
};

// stb_image decoder input state.  src: stb_image
struct stbi__context
{
    uint32_t img_x;
    uint32_t img_y;
    int img_n;
    int img_out_n;
    stbi_io_callbacks io;          // 0x10
    void* io_user_data;            // 0x28
    int read_from_callbacks;       // 0x30
    int buflen;                    // 0x34
    uint8_t buffer_start[128];     // 0x38
    uint8_t* img_buffer;           // 0xb8
    uint8_t* img_buffer_end;       // 0xc0
    uint8_t* img_buffer_original;  // 0xc8
};

// stb_image PNG decoder state.  src: stb_image
struct stbi__png
{
    stbi__context* s;
    uint8_t* idata;     // 0x08
    uint8_t* expanded;  // 0x10
    uint8_t* out;       // 0x18
};

// stbi__refill_buffer: reads the next block from the callbacks; at end of input, supplies a single zero byte.
void stbi_refill_buffer(stbi__context* s)
{
    int n = (s->io.read)(s->io_user_data, (char*)s->buffer_start, s->buflen);
    if (n == 0)
    {
        s->read_from_callbacks = 0;
        s->img_buffer = s->buffer_start;
        s->img_buffer_end = s->buffer_start + 1;
        *s->img_buffer = 0;
    }
    else
    {
        s->img_buffer = s->buffer_start;
        s->img_buffer_end = s->buffer_start + n;
    }
}
}   // namespace f4m_140b60680

// @f4 0x140b60730
// stbi__png_test   stb_image.h:4488
namespace f4m_140b60740 {
// stb_image read callbacks.  src: stb_image (public domain library)
struct stbi_io_callbacks
{
    int (*read)(void* user, char* data, int size);
    void (*skip)(void* user, int n);
    int (*eof)(void* user);
};

// stb_image decoder input state.  src: stb_image
struct stbi__context
{
    uint32_t img_x;
    uint32_t img_y;
    int img_n;
    int img_out_n;
    stbi_io_callbacks io;          // 0x10
    void* io_user_data;            // 0x28
    int read_from_callbacks;       // 0x30
    int buflen;                    // 0x34
    uint8_t buffer_start[128];     // 0x38
    uint8_t* img_buffer;           // 0xb8
    uint8_t* img_buffer_end;       // 0xc0
    uint8_t* img_buffer_original;  // 0xc8
};

// stb_image PNG decoder state.  src: stb_image
struct stbi__png
{
    stbi__context* s;
    uint8_t* idata;     // 0x08
    uint8_t* expanded;  // 0x10
    uint8_t* out;       // 0x18
};

int stbi_check_png_header(stbi__context* s);  // stbi__check_png_header

// stbi__rewind: back to the start of the input.
inline void Rewind(stbi__context* s)
{
    s->img_buffer = s->img_buffer_original;
}

// stbi__png_test: whether the input starts with a PNG signature (the input is rewound either way).
int stbi_png_test(stbi__context* s)
{
    int r = stbi_check_png_header(s);
    Rewind(s);
    return r;
}
}   // namespace f4m_140b60740

// @f4 0x140b60760
// stbi__png_load   stb_image.h:4481
namespace f4m_140b60770 {
// stb_image read callbacks.  src: stb_image (public domain library)
struct stbi_io_callbacks
{
    int (*read)(void* user, char* data, int size);
    void (*skip)(void* user, int n);
    int (*eof)(void* user);
};

// stb_image decoder input state.  src: stb_image
struct stbi__context
{
    uint32_t img_x;
    uint32_t img_y;
    int img_n;
    int img_out_n;
    stbi_io_callbacks io;          // 0x10
    void* io_user_data;            // 0x28
    int read_from_callbacks;       // 0x30
    int buflen;                    // 0x34
    uint8_t buffer_start[128];     // 0x38
    uint8_t* img_buffer;           // 0xb8
    uint8_t* img_buffer_end;       // 0xc0
    uint8_t* img_buffer_original;  // 0xc8
};

// stb_image PNG decoder state.  src: stb_image
struct stbi__png
{
    stbi__context* s;
    uint8_t* idata;     // 0x08
    uint8_t* expanded;  // 0x10
    uint8_t* out;       // 0x18
};

uint8_t* stbi_do_png(stbi__png* p, int* x, int* y, int* comp, int req_comp);  // stbi__do_png

// stbi__png_load
uint8_t* stbi_png_load(stbi__context* s, int* x, int* y, int* comp, int req_comp)
{
    stbi__png p;
    p.s = s;
    return stbi_do_png(&p, x, y, comp, req_comp);
}
}   // namespace f4m_140b60770

// @f4 0x140b607a0
// stbi__malloc   stb_image.h:888
namespace f4m_140b607b0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// stbi__malloc: allocates from the game heap (STBI_MALLOC).  src: stb_image (public domain library)
void* stbi_malloc_f(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}
}   // namespace f4m_140b607b0

// @f4 0x140b607f0
// stbi__load_main   stb_image.h:928
namespace f4m_140b60800 {
// stb_image read callbacks.  src: stb_image (public domain library)
struct stbi_io_callbacks
{
    int (*read)(void* user, char* data, int size);
    void (*skip)(void* user, int n);
    int (*eof)(void* user);
};

// stb_image decoder input state.  src: stb_image
struct stbi__context
{
    uint32_t img_x;
    uint32_t img_y;
    int img_n;
    int img_out_n;
    stbi_io_callbacks io;          // 0x10
    void* io_user_data;            // 0x28
    int read_from_callbacks;       // 0x30
    int buflen;                    // 0x34
    uint8_t buffer_start[128];     // 0x38
    uint8_t* img_buffer;           // 0xb8
    uint8_t* img_buffer_end;       // 0xc0
    uint8_t* img_buffer_original;  // 0xc8
};

// stb_image PNG decoder state.  src: stb_image
struct stbi__png
{
    stbi__context* s;
    uint8_t* idata;     // 0x08
    uint8_t* expanded;  // 0x10
    uint8_t* out;       // 0x18
};

extern const char* stbi_g_failure_reason;  // stbi__g_failure_reason

int stbi_check_png_header(stbi__context* s);                                                       // stbi__check_png_header
uint8_t* stbi_do_png(stbi__png* p, int* x, int* y, int* comp, int req_comp);             // stbi__do_png

// stbi__rewind: back to the start of the input.
inline void Rewind(stbi__context* s)
{
    s->img_buffer = s->img_buffer_original;
}

// stbi__png_test: whether the input starts with a PNG signature (the input is rewound either way).
inline int PngTest(stbi__context* s)
{
    int r = stbi_check_png_header(s);
    Rewind(s);
    return r;
}

// stbi__png_load
inline uint8_t* PngLoad(stbi__context* s, int* x, int* y, int* comp, int req_comp)
{
    stbi__png p;
    p.s = s;
    return stbi_do_png(&p, x, y, comp, req_comp);
}

// stbi__load_main (PNG only): decodes the image, or fails with "unknown image type".
uint8_t* stbi_load_main(stbi__context* s, int* x, int* y, int* comp, int req_comp)
{
    if (PngTest(s))
        return PngLoad(s, x, y, comp, req_comp);
    stbi_g_failure_reason = "unknown image type";
    return 0;
}
}   // namespace f4m_140b60800

// @f4 0x140b60880
// stbi__load_flip   stb_image.h:968
namespace f4m_140b60890 {
// stb_image read callbacks.  src: stb_image (public domain library)
struct stbi_io_callbacks
{
    int (*read)(void* user, char* data, int size);
    void (*skip)(void* user, int n);
    int (*eof)(void* user);
};

// stb_image decoder input state.  src: stb_image
struct stbi__context
{
    uint32_t img_x;
    uint32_t img_y;
    int img_n;
    int img_out_n;
    stbi_io_callbacks io;          // 0x10
    void* io_user_data;            // 0x28
    int read_from_callbacks;       // 0x30
    int buflen;                    // 0x34
    uint8_t buffer_start[128];     // 0x38
    uint8_t* img_buffer;           // 0xb8
    uint8_t* img_buffer_end;       // 0xc0
    uint8_t* img_buffer_original;  // 0xc8
};

// stb_image PNG decoder state.  src: stb_image
struct stbi__png
{
    stbi__context* s;
    uint8_t* idata;     // 0x08
    uint8_t* expanded;  // 0x10
    uint8_t* out;       // 0x18
};

extern int stbi_vertically_flip_on_load;  // stbi__vertically_flip_on_load

uint8_t* stbi_load_main(stbi__context* s, int* x, int* y, int* comp, int req_comp);  // stbi__load_main

// stbi__load_flip: loads the image, flipping it vertically when that option is set.
uint8_t* stbi_load_flip(stbi__context* s, int* x, int* y, int* comp, int req_comp)
{
    uint8_t* result = stbi_load_main(s, x, y, comp, req_comp);

    if (stbi_vertically_flip_on_load && result != 0)
    {
        int w = *x, h = *y;
        int depth = req_comp ? req_comp : *comp;
        int row, col, z;
        uint8_t temp;

        for (row = 0; row < (h >> 1); row++)
        {
            for (col = 0; col < w; col++)
            {
                for (z = 0; z < depth; z++)
                {
                    temp = result[(row * w + col) * depth + z];
                    result[(row * w + col) * depth + z] = result[((h - row - 1) * w + col) * depth + z];
                    result[((h - row - 1) * w + col) * depth + z] = temp;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140b60890

// @f4 0x140b60970
// stbi__get8   stb_image.h:1216
namespace f4m_140b60980 {
// stb_image read callbacks.  src: stb_image (public domain library)
struct stbi_io_callbacks
{
    int (*read)(void* user, char* data, int size);
    void (*skip)(void* user, int n);
    int (*eof)(void* user);
};

// stb_image decoder input state.  src: stb_image
struct stbi__context
{
    uint32_t img_x;
    uint32_t img_y;
    int img_n;
    int img_out_n;
    stbi_io_callbacks io;          // 0x10
    void* io_user_data;            // 0x28
    int read_from_callbacks;       // 0x30
    int buflen;                    // 0x34
    uint8_t buffer_start[128];     // 0x38
    uint8_t* img_buffer;           // 0xb8
    uint8_t* img_buffer_end;       // 0xc0
    uint8_t* img_buffer_original;  // 0xc8
};

// stb_image PNG decoder state.  src: stb_image
struct stbi__png
{
    stbi__context* s;
    uint8_t* idata;     // 0x08
    uint8_t* expanded;  // 0x10
    uint8_t* out;       // 0x18
};

void stbi_refill_buffer(stbi__context* s);  // stbi__refill_buffer

// stbi__get8: the next input byte, or 0 past the end.
uint8_t stbi_get8(stbi__context* s)
{
    if (s->img_buffer < s->img_buffer_end)
        return *s->img_buffer++;
    if (s->read_from_callbacks)
    {
        stbi_refill_buffer(s);
        return *s->img_buffer++;
    }
    return 0;
}
}   // namespace f4m_140b60980

// @f4 0x140b609d0
// stbi__skip   stb_image.h:1239
namespace f4m_140b609e0 {
// stb_image read callbacks.  src: stb_image (public domain library)
struct stbi_io_callbacks
{
    int (*read)(void* user, char* data, int size);
    void (*skip)(void* user, int n);
    int (*eof)(void* user);
};

// stb_image decoder input state.  src: stb_image
struct stbi__context
{
    uint32_t img_x;
    uint32_t img_y;
    int img_n;
    int img_out_n;
    stbi_io_callbacks io;          // 0x10
    void* io_user_data;            // 0x28
    int read_from_callbacks;       // 0x30
    int buflen;                    // 0x34
    uint8_t buffer_start[128];     // 0x38
    uint8_t* img_buffer;           // 0xb8
    uint8_t* img_buffer_end;       // 0xc0
    uint8_t* img_buffer_original;  // 0xc8
};

// stb_image PNG decoder state.  src: stb_image
struct stbi__png
{
    stbi__context* s;
    uint8_t* idata;     // 0x08
    uint8_t* expanded;  // 0x10
    uint8_t* out;       // 0x18
};

// stbi__skip: skips n input bytes (to the end when n is negative).
void stbi_skip(stbi__context* s, int n)
{
    if (n < 0)
    {
        s->img_buffer = s->img_buffer_end;
        return;
    }
    if (s->io.read)
    {
        int blen = (int)(s->img_buffer_end - s->img_buffer);
        if (blen < n)
        {
            s->img_buffer = s->img_buffer_end;
            (s->io.skip)(s->io_user_data, n - blen);
            return;
        }
    }
    s->img_buffer += n;
}
}   // namespace f4m_140b609e0

// @f4 0x140b60a30
// stbi__getn   stb_image.h:1256
namespace f4m_140b60a40 {
// stb_image read callbacks.  src: stb_image (public domain library)
struct stbi_io_callbacks
{
    int (*read)(void* user, char* data, int size);
    void (*skip)(void* user, int n);
    int (*eof)(void* user);
};

// stb_image decoder input state.  src: stb_image
struct stbi__context
{
    uint32_t img_x;
    uint32_t img_y;
    int img_n;
    int img_out_n;
    stbi_io_callbacks io;          // 0x10
    void* io_user_data;            // 0x28
    int read_from_callbacks;       // 0x30
    int buflen;                    // 0x34
    uint8_t buffer_start[128];     // 0x38
    uint8_t* img_buffer;           // 0xb8
    uint8_t* img_buffer_end;       // 0xc0
    uint8_t* img_buffer_original;  // 0xc8
};

// stb_image PNG decoder state.  src: stb_image
struct stbi__png
{
    stbi__context* s;
    uint8_t* idata;     // 0x08
    uint8_t* expanded;  // 0x10
    uint8_t* out;       // 0x18
};

// stbi__getn: reads n bytes into buffer; returns whether all of them were available.
int stbi_getn(stbi__context* s, uint8_t* buffer, int n)
{
    if (s->io.read)
    {
        int blen = (int)(s->img_buffer_end - s->img_buffer);
        if (blen < n)
        {
            int res, count;
            memcpy(buffer, s->img_buffer, blen);
            count = (s->io.read)(s->io_user_data, (char*)buffer + blen, n - blen);
            res = (count == (n - blen));
            s->img_buffer = s->img_buffer_end;
            return res;
        }
    }
    if (s->img_buffer + n <= s->img_buffer_end)
    {
        memcpy(buffer, s->img_buffer, n);
        s->img_buffer += n;
        return 1;
    }
    else
        return 0;
}
}   // namespace f4m_140b60a40

// @f4 0x140b60b00
// stbi__get16be   stb_image.h:1280
namespace f4m_140b60b10 {
// stb_image read callbacks.  src: stb_image (public domain library)
struct stbi_io_callbacks
{
    int (*read)(void* user, char* data, int size);
    void (*skip)(void* user, int n);
    int (*eof)(void* user);
};

// stb_image decoder input state.  src: stb_image
struct stbi__context
{
    uint32_t img_x;
    uint32_t img_y;
    int img_n;
    int img_out_n;
    stbi_io_callbacks io;          // 0x10
    void* io_user_data;            // 0x28
    int read_from_callbacks;       // 0x30
    int buflen;                    // 0x34
    uint8_t buffer_start[128];     // 0x38
    uint8_t* img_buffer;           // 0xb8
    uint8_t* img_buffer_end;       // 0xc0
    uint8_t* img_buffer_original;  // 0xc8
};

// stb_image PNG decoder state.  src: stb_image
struct stbi__png
{
    stbi__context* s;
    uint8_t* idata;     // 0x08
    uint8_t* expanded;  // 0x10
    uint8_t* out;       // 0x18
};

void stbi_refill_buffer(stbi__context* s);  // stbi__refill_buffer

// stbi__get8 (stbi_inline): the next input byte, or 0 past the end.
__forceinline uint8_t Get8(stbi__context* s)
{
    if (s->img_buffer < s->img_buffer_end)
        return *s->img_buffer++;
    if (s->read_from_callbacks)
    {
        stbi_refill_buffer(s);
        return *s->img_buffer++;
    }
    return 0;
}

// stbi__get16be: a big-endian 16-bit value.
int stbi_get16be(stbi__context* s)
{
    int z = Get8(s);
    return (z << 8) + Get8(s);
}
}   // namespace f4m_140b60b10

// @f4 0x140b60bc0
// stbi__get32be   stb_image.h:1286
namespace f4m_140b60bd0 {
struct stbi__context;

int stbi_get16be(stbi__context* s);  // stbi__get16be

// stbi__get32be: a big-endian 32-bit value.  src: stb_image (public domain library)
uint32_t stbi_get32be(stbi__context* s)
{
    uint32_t z = stbi_get16be(s);
    return (z << 16) + stbi_get16be(s);
}
}   // namespace f4m_140b60bd0

// @f4 0x140b60c20
// stbi__convert_format   stb_image.h:1323
namespace f4m_140b60c30 {
// src: stb_image (public domain / MIT, Sean Barrett), convert_format: converts
// an 8-bit image between 1-4 channels, using the game's memory manager.

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern const char* stbi_g_failure_reason;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

static inline void* stbi_malloc(uint64_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

static inline void stbi_free(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(memory, false);
}

static inline uint8_t compute_y(int r, int g, int b)
{
    return (uint8_t)(((r * 77) + (g * 150) + (29 * b)) >> 8);
}

uint8_t* convert_format(uint8_t* data, int img_n, int req_comp, unsigned int x, unsigned int y)
{
    int i, j;
    uint8_t* good;

    if (req_comp == img_n)
        return data;

    good = (uint8_t*)stbi_malloc(req_comp * x * y);
    if (good == 0) {
        stbi_free(data);
        stbi_g_failure_reason = "outofmem";
        return 0;
    }

    for (j = 0; j < (int)y; ++j) {
        uint8_t* src = data + j * x * img_n;
        uint8_t* dest = good + j * x * req_comp;

        switch (img_n * 8 + req_comp) {
        case 1 * 8 + 2:
            for (i = x - 1; i >= 0; --i, src += 1, dest += 2) dest[0] = src[0], dest[1] = 255;
            break;
        case 1 * 8 + 3:
            for (i = x - 1; i >= 0; --i, src += 1, dest += 3) dest[0] = dest[1] = dest[2] = src[0];
            break;
        case 1 * 8 + 4:
            for (i = x - 1; i >= 0; --i, src += 1, dest += 4) dest[0] = dest[1] = dest[2] = src[0], dest[3] = 255;
            break;
        case 2 * 8 + 1:
            for (i = x - 1; i >= 0; --i, src += 2, dest += 1) dest[0] = src[0];
            break;
        case 2 * 8 + 3:
            for (i = x - 1; i >= 0; --i, src += 2, dest += 3) dest[0] = dest[1] = dest[2] = src[0];
            break;
        case 2 * 8 + 4:
            for (i = x - 1; i >= 0; --i, src += 2, dest += 4) dest[0] = dest[1] = dest[2] = src[0], dest[3] = src[1];
            break;
        case 3 * 8 + 4:
            for (i = x - 1; i >= 0; --i, src += 3, dest += 4) dest[0] = src[0], dest[1] = src[1], dest[2] = src[2], dest[3] = 255;
            break;
        case 3 * 8 + 1:
            for (i = x - 1; i >= 0; --i, src += 3, dest += 1) dest[0] = compute_y(src[0], src[1], src[2]);
            break;
        case 3 * 8 + 2:
            for (i = x - 1; i >= 0; --i, src += 3, dest += 2) dest[0] = compute_y(src[0], src[1], src[2]), dest[1] = 255;
            break;
        case 4 * 8 + 1:
            for (i = x - 1; i >= 0; --i, src += 4, dest += 1) dest[0] = compute_y(src[0], src[1], src[2]);
            break;
        case 4 * 8 + 2:
            for (i = x - 1; i >= 0; --i, src += 4, dest += 2) dest[0] = compute_y(src[0], src[1], src[2]), dest[1] = src[3];
            break;
        case 4 * 8 + 3:
            for (i = x - 1; i >= 0; --i, src += 4, dest += 3) dest[0] = src[0], dest[1] = src[1], dest[2] = src[2];
            break;
        default:
            break;
        }
    }

    stbi_free(data);
    return good;
}
}   // namespace f4m_140b60c30

// @f4 0x140b61190
// stbi__zbuild_huffman   stb_image.h:3473
namespace f4m_140b611a0 {
// stb_image Huffman table (9-bit fast lookup).  src: stb_image by Sean Barrett (public domain / MIT licence)
struct stbi__zhuffman
{
    uint16_t fast[1 << 9];
    uint16_t firstcode[16];    // 0x400
    int maxcode[17];           // 0x420
    uint16_t firstsymbol[16];  // 0x464
    uint8_t size[288];         // 0x484
    uint16_t value[288];       // 0x5a4
};

// stb_image zlib decoder state.  src: stb_image

extern const char* stbi_g_failure_reason;  // stbi__g_failure_reason

// stbi__bitreverse16 (stbi_inline)
static inline int BitReverse16(int n)
{
    n = ((n & 0xAAAA) >> 1) | ((n & 0x5555) << 1);
    n = ((n & 0xCCCC) >> 2) | ((n & 0x3333) << 2);
    n = ((n & 0xF0F0) >> 4) | ((n & 0x0F0F) << 4);
    n = ((n & 0xFF00) >> 8) | ((n & 0x00FF) << 8);
    return n;
}

// stbi__bit_reverse (stbi_inline)
static inline int BitReverse(int v, int bits)
{
    return BitReverse16(v) >> (16 - bits);
}

// Records why decoding failed and returns 0.
inline int Fail(const char* reason)
{
    stbi_g_failure_reason = reason;
    return 0;
}

// stbi__zbuild_huffman: builds the canonical Huffman table (and the 9-bit fast table) from code lengths.
int stbi_zbuild_huffman(stbi__zhuffman* z, uint8_t* sizelist, int num)
{
    int i, k = 0;
    int code, next_code[16], sizes[17];

    // memset(sizes, 0, sizeof(sizes)) in stb; split in two so it is expanded inline here.
    memset(sizes, 0, 32);
    memset(sizes + 8, 0, 36);
    memset(z->fast, 0, sizeof(z->fast));
    for (i = 0; i < num; ++i)
        ++sizes[sizelist[i]];
    sizes[0] = 0;
    for (i = 1; i < 16; ++i)
        if (sizes[i] > (1 << i))
            return Fail("bad sizes");
    code = 0;
    for (i = 1; i < 16; ++i)
    {
        next_code[i] = code;
        z->firstcode[i] = (uint16_t)code;
        z->firstsymbol[i] = (uint16_t)k;
        code = (code + sizes[i]);
        if (sizes[i])
            if (code - 1 >= (1 << i))
                return Fail("bad codelengths");
        z->maxcode[i] = code << (16 - i);
        code <<= 1;
        k += sizes[i];
    }
    z->maxcode[16] = 0x10000;
    for (i = 0; i < num; ++i)
    {
        int s = sizelist[i];
        if (s)
        {
            int c = next_code[s] - z->firstcode[s] + z->firstsymbol[s];
            uint16_t fastv = (uint16_t)((s << 9) | i);
            z->size[c] = (uint8_t)s;
            z->value[c] = (uint16_t)i;
            if (s <= 9)
            {
                int j = BitReverse(next_code[s], s);
                while (j < (1 << 9))
                {
                    z->fast[j] = fastv;
                    j += (1 << s);
                }
            }
            ++next_code[s];
        }
    }
    return 1;
}
}   // namespace f4m_140b611a0

// @f4 0x140b614f0
// stbi__zhuffman_decode_slowpath   stb_image.h:3565
namespace f4m_140b61500 {
// stb_image zlib decoder state.  src: stb_image (public domain library)
struct stbi__zbuf
{
    uint8_t* zbuffer;
    uint8_t* zbuffer_end;   // 0x08
    int num_bits;           // 0x10
    uint32_t code_buffer;   // 0x14
    char* zout;             // 0x18
    char* zout_start;       // 0x20
    char* zout_end;         // 0x28
    int z_expandable;       // 0x30
};

// stb_image Huffman table (9-bit fast lookup).  src: stb_image
struct stbi__zhuffman
{
    uint16_t fast[1 << 9];
    uint16_t firstcode[16];    // 0x400
    int maxcode[17];           // 0x420
    uint16_t firstsymbol[16];  // 0x464
    uint8_t size[288];         // 0x484
    uint16_t value[288];       // 0x5a4
};

// stbi__bitreverse16 (stbi_inline)
__forceinline int BitReverse16(int n)
{
    n = ((n & 0xAAAA) >> 1) | ((n & 0x5555) << 1);
    n = ((n & 0xCCCC) >> 2) | ((n & 0x3333) << 2);
    n = ((n & 0xF0F0) >> 4) | ((n & 0x0F0F) << 4);
    n = ((n & 0xFF00) >> 8) | ((n & 0x00FF) << 8);
    return n;
}

// stbi__bit_reverse (stbi_inline)
__forceinline int BitReverse(int v, int bits)
{
    return BitReverse16(v) >> (16 - bits);
}

// stbi__zhuffman_decode_slowpath: decodes a code longer than the fast table covers.
int stbi_zhuffman_decode_slowpath(stbi__zbuf* a, stbi__zhuffman* z)
{
    int b, s, k;
    k = BitReverse(a->code_buffer, 16);
    for (s = 9 + 1;; ++s)
        if (k < z->maxcode[s])
            break;
    if (s == 16)
        return -1;
    b = (k >> (16 - s)) - z->firstcode[s] + z->firstsymbol[s];
    a->code_buffer >>= s;
    a->num_bits -= s;
    return z->value[b];
}
}   // namespace f4m_140b61500

// @f4 0x140b61660
// stbi__zexpand   stb_image.h:3597
namespace f4m_140b61670 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern const char* stbi_g_failure_reason;  // stbi__g_failure_reason

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Reallocate(MemoryManager* manager, void* memory, size_t size, uint32_t alignment, bool aligned);

// Resizes a game-heap block, setting the heap up first if needed (STBI_REALLOC).
inline void* GameHeapRealloc(void* memory, size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Reallocate(&DAT_1438cc980, memory, size, 0, false);
}

// stb_image zlib decoder state.  src: stb_image (public domain library)
struct stbi__zbuf
{
    uint8_t* zbuffer;
    uint8_t* zbuffer_end;   // 0x08
    int num_bits;           // 0x10
    uint32_t code_buffer;   // 0x14
    char* zout;             // 0x18
    char* zout_start;       // 0x20
    char* zout_end;         // 0x28
    int z_expandable;       // 0x30
};

// stbi__zexpand: makes room for n more output bytes, doubling the buffer as needed.
int stbi_zexpand(stbi__zbuf* z, char* zout, int n)
{
    char* q;
    int cur, limit;
    z->zout = zout;
    if (!z->z_expandable)
    {
        stbi_g_failure_reason = "output buffer limit";
        return 0;
    }
    cur = (int)(z->zout - z->zout_start);
    limit = (int)(z->zout_end - z->zout_start);
    while (cur + n > limit)
        limit *= 2;
    q = (char*)GameHeapRealloc(z->zout_start, limit);
    if (q == 0)
    {
        stbi_g_failure_reason = "outofmem";
        return 0;
    }
    z->zout_start = q;
    z->zout = q + cur;
    z->zout_end = q + limit;
    return 1;
}
}   // namespace f4m_140b61670

// @f4 0x140b61760
// stbi__parse_huffman_block   stb_image.h:3629
namespace f4m_140b61770 {
// stb_image Huffman table (9-bit fast lookup).  src: stb_image (public domain library)
struct stbi__zhuffman
{
    uint16_t fast[1 << 9];
    uint16_t firstcode[16];    // 0x400
    int maxcode[17];           // 0x420
    uint16_t firstsymbol[16];  // 0x464
    uint8_t size[288];         // 0x484
    uint16_t value[288];       // 0x5a4
};

// stb_image zlib decoder state.  src: stb_image
struct stbi__zbuf
{
    uint8_t* zbuffer;
    uint8_t* zbuffer_end;   // 0x08
    int num_bits;           // 0x10
    uint32_t code_buffer;   // 0x14
    char* zout;             // 0x18
    char* zout_start;       // 0x20
    char* zout_end;         // 0x28
    int z_expandable;       // 0x30
    stbi__zhuffman z_length;    // 0x34
    stbi__zhuffman z_distance;
};

extern const char* stbi_g_failure_reason;  // stbi__g_failure_reason
extern int stbi_zlength_base[31];      // stbi__zlength_base
extern int stbi_zlength_extra[31];      // stbi__zlength_extra
extern int stbi_zdist_base[32];      // stbi__zdist_base
extern int stbi_zdist_extra[32];      // stbi__zdist_extra

int stbi_zhuffman_decode_slowpath(stbi__zbuf* a, stbi__zhuffman* z);   // stbi__zhuffman_decode_slowpath
int stbi_zexpand(stbi__zbuf* z, char* zout, int n);  // stbi__zexpand

// stbi__zget8 (stbi_inline)
__forceinline uint8_t ZGet8(stbi__zbuf* z)
{
    if (z->zbuffer >= z->zbuffer_end)
        return 0;
    return *z->zbuffer++;
}

// stbi__fill_bits
static void FillBits(stbi__zbuf* z)
{
    do
    {
        z->code_buffer |= (uint32_t)ZGet8(z) << z->num_bits;
        z->num_bits += 8;
    } while (z->num_bits <= 24);
}

// stbi__zreceive (stbi_inline)
__forceinline uint32_t ZReceive(stbi__zbuf* z, int n)
{
    uint32_t k;
    if (z->num_bits < n)
        FillBits(z);
    k = z->code_buffer & ((1 << n) - 1);
    z->code_buffer >>= n;
    z->num_bits -= n;
    return k;
}

// stbi__zhuffman_decode (stbi_inline)
__forceinline int ZHuffmanDecode(stbi__zbuf* a, stbi__zhuffman* z)
{
    int b, s;
    if (a->num_bits < 16)
        FillBits(a);
    b = z->fast[a->code_buffer & ((1 << 9) - 1)];
    if (b)
    {
        s = b >> 9;
        a->code_buffer >>= s;
        a->num_bits -= s;
        return b & 511;
    }
    return stbi_zhuffman_decode_slowpath(a, z);
}

// Records why decoding failed and returns 0.
inline int Fail(const char* reason)
{
    stbi_g_failure_reason = reason;
    return 0;
}

// stbi__parse_huffman_block: decodes one Huffman-coded deflate block into the output.
int stbi_parse_huffman_block(stbi__zbuf* a)
{
    char* zout = a->zout;
    for (;;)
    {
        int z = ZHuffmanDecode(a, &a->z_length);
        if (z < 256)
        {
            if (z < 0)
                return Fail("bad huffman code");
            if (zout >= a->zout_end)
            {
                if (!stbi_zexpand(a, zout, 1))
                    return 0;
                zout = a->zout;
            }
            *zout++ = (char)z;
        }
        else
        {
            uint8_t* p;
            int len, dist;
            if (z == 256)
            {
                a->zout = zout;
                return 1;
            }
            z -= 257;
            len = stbi_zlength_base[z];
            if (stbi_zlength_extra[z])
                len += ZReceive(a, stbi_zlength_extra[z]);
            z = ZHuffmanDecode(a, &a->z_distance);
            if (z < 0)
                return Fail("bad huffman code");
            dist = stbi_zdist_base[z];
            if (stbi_zdist_extra[z])
                dist += ZReceive(a, stbi_zdist_extra[z]);
            if (zout - a->zout_start < dist)
                return Fail("bad dist");
            if (zout + len > a->zout_end)
            {
                if (!stbi_zexpand(a, zout, len))
                    return 0;
                zout = a->zout;
            }
            p = (uint8_t*)(zout - dist);
            if (dist == 1)
            {
                uint8_t v = *p;
                if (len)
                {
                    do
                        *zout++ = v;
                    while (--len);
                }
            }
            else
            {
                if (len)
                {
                    do
                        *zout++ = *p++;
                    while (--len);
                }
            }
        }
    }
}
}   // namespace f4m_140b61770

// @f4 0x140b61a80
// stbi__compute_huffman_codes   stb_image.h:3671
#pragma push_macro("STBI__ZFAST_BITS")
#pragma push_macro("STBI__ZFAST_MASK")
#pragma push_macro("stbi__err")
namespace f4m_140b61a90 {
// stb_image's zlib decoder: reads the dynamic Huffman code lengths of a deflate block.
// src: the "bad codelengths" string in the executable; this is stb_image's stbi__compute_huffman_codes.

typedef unsigned char stbi_uc;
typedef unsigned short stbi__uint16;

#define STBI__ZFAST_BITS 9
#define STBI__ZFAST_MASK ((1 << STBI__ZFAST_BITS) - 1)

struct stbi__zhuffman
{
    stbi__uint16 fast[1 << STBI__ZFAST_BITS];  // 000
    stbi__uint16 firstcode[16];                // 400
    int maxcode[17];                           // 420
    stbi__uint16 firstsymbol[16];              // 464
    stbi_uc size[288];                         // 484
    stbi__uint16 value[288];                   // 5A4
};

struct stbi__zbuf
{
    stbi_uc* zbuffer;          // 00
    stbi_uc* zbuffer_end;      // 08
    int num_bits;              // 10
    unsigned int code_buffer;  // 14
    char* zout;                // 18
    char* zout_start;          // 20
    char* zout_end;            // 28
    int z_expandable;          // 30
    stbi__zhuffman z_length;   // 34
    stbi__zhuffman z_distance; // 818
};

extern const char* stbi_g_failure_reason;  // stbi__g_failure_reason
// length_dezigzag: { 16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15 }
extern stbi_uc length_dezigzag_f[19];

int stbi_zbuild_huffman(stbi__zhuffman* z, stbi_uc* sizelist, int num);  // stbi__zbuild_huffman
int stbi_zhuffman_decode_slowpath(stbi__zbuf* a, stbi__zhuffman* z);               // stbi__zhuffman_decode_slowpath

static int stbi__err(const char* str)
{
    stbi_g_failure_reason = str;
    return 0;
}

#define stbi__err(x, y) stbi__err(x)

__forceinline static stbi_uc stbi__zget8(stbi__zbuf* z)
{
    if (z->zbuffer >= z->zbuffer_end) return 0;
    return *z->zbuffer++;
}

static void stbi__fill_bits(stbi__zbuf* z)
{
    do {
        z->code_buffer |= (unsigned int)stbi__zget8(z) << z->num_bits;
        z->num_bits += 8;
    } while (z->num_bits <= 24);
}

__forceinline static unsigned int stbi__zreceive(stbi__zbuf* z, int n)
{
    unsigned int k;
    if (z->num_bits < n) stbi__fill_bits(z);
    k = z->code_buffer & ((1 << n) - 1);
    z->code_buffer >>= n;
    z->num_bits -= n;
    return k;
}

__forceinline static int stbi__zhuffman_decode(stbi__zbuf* a, stbi__zhuffman* z)
{
    int b, s;
    if (a->num_bits < 16) stbi__fill_bits(a);
    b = z->fast[a->code_buffer & STBI__ZFAST_MASK];
    if (b) {
        s = b >> 9;
        a->code_buffer >>= s;
        a->num_bits -= s;
        return b & 511;
    }
    return stbi_zhuffman_decode_slowpath(a, z);
}

int stbi_compute_huffman_codes(stbi__zbuf* a)
{
    stbi__zhuffman z_codelength;
    stbi_uc lencodes[286 + 32 + 137];  // padding for maximum single op
    stbi_uc codelength_sizes[19];
    int i, n;

    int hlit = stbi__zreceive(a, 5) + 257;
    int hdist = stbi__zreceive(a, 5) + 1;
    int hclen = stbi__zreceive(a, 4) + 4;

    memset(codelength_sizes, 0, sizeof(codelength_sizes));
    for (i = 0; i < hclen; ++i) {
        int s = stbi__zreceive(a, 3);
        codelength_sizes[length_dezigzag_f[i]] = (stbi_uc)s;
    }
    if (!stbi_zbuild_huffman(&z_codelength, codelength_sizes, 19)) return 0;

    n = 0;
    while (n < hlit + hdist) {
        int c = stbi__zhuffman_decode(a, &z_codelength);
        if (c >= 19 || c < 0) return stbi__err("bad codelengths", "Corrupt PNG");
        if (c < 16)
            lencodes[n++] = (stbi_uc)c;
        else if (c == 16) {
            c = stbi__zreceive(a, 2) + 3;
            memset(lencodes + n, lencodes[n - 1], c);
            n += c;
        } else if (c == 17) {
            c = stbi__zreceive(a, 3) + 3;
            memset(lencodes + n, 0, c);
            n += c;
        } else {
            c = stbi__zreceive(a, 7) + 11;
            memset(lencodes + n, 0, c);
            n += c;
        }
    }
    if (n != hlit + hdist) return stbi__err("bad codelengths", "Corrupt PNG");
    if (!stbi_zbuild_huffman(&a->z_length, lencodes, hlit)) return 0;
    if (!stbi_zbuild_huffman(&a->z_distance, lencodes + hlit, hdist)) return 0;
    return 1;
}
}   // namespace f4m_140b61a90
#pragma pop_macro("STBI__ZFAST_BITS")
#pragma pop_macro("STBI__ZFAST_MASK")
#pragma pop_macro("stbi__err")

// @f4 0x140b61eb0
// stbi__parse_uncomperssed_block   stb_image.h:3717
namespace f4m_140b61ec0 {
// stb_image zlib decoder state.  src: stb_image (public domain library)
struct stbi__zbuf
{
    uint8_t* zbuffer;
    uint8_t* zbuffer_end;   // 0x08
    int num_bits;           // 0x10
    uint32_t code_buffer;   // 0x14
    char* zout;             // 0x18
    char* zout_start;       // 0x20
    char* zout_end;         // 0x28
    int z_expandable;       // 0x30
};

extern const char* stbi_g_failure_reason;  // stbi__g_failure_reason

int stbi_zexpand(stbi__zbuf* z, char* zout, int n);  // stbi__zexpand

// stbi__zget8 (stbi_inline): the next compressed byte, or 0 past the end.
__forceinline uint8_t ZGet8(stbi__zbuf* z)
{
    if (z->zbuffer >= z->zbuffer_end)
        return 0;
    return *z->zbuffer++;
}

// stbi__fill_bits: tops the bit buffer up to more than 24 bits.
static void FillBits(stbi__zbuf* z)
{
    do
    {
        z->code_buffer |= (uint32_t)ZGet8(z) << z->num_bits;
        z->num_bits += 8;
    } while (z->num_bits <= 24);
}

// stbi__zreceive (stbi_inline): takes the next n bits.
__forceinline uint32_t ZReceive(stbi__zbuf* z, int n)
{
    uint32_t k;
    if (z->num_bits < n)
        FillBits(z);
    k = z->code_buffer & ((1 << n) - 1);
    z->code_buffer >>= n;
    z->num_bits -= n;
    return k;
}

// Records why decoding failed and returns 0.
inline int Fail(const char* reason)
{
    stbi_g_failure_reason = reason;
    return 0;
}

// stbi__parse_uncompressed_block: copies a stored deflate block to the output.
int stbi_parse_uncomperssed_block(stbi__zbuf* a)
{
    uint8_t header[4];
    int len, nlen, k;
    if (a->num_bits & 7)
        ZReceive(a, a->num_bits & 7);
    k = 0;
    while (a->num_bits > 0)
    {
        header[k++] = (uint8_t)(a->code_buffer & 255);
        a->code_buffer >>= 8;
        a->num_bits -= 8;
    }
    while (k < 4)
        header[k++] = ZGet8(a);
    len = header[1] * 256 + header[0];
    nlen = header[3] * 256 + header[2];
    if (nlen != (len ^ 0xffff))
        return Fail("zlib corrupt");
    if (a->zbuffer + len > a->zbuffer_end)
        return Fail("read past buffer");
    if (a->zout + len > a->zout_end)
        if (!stbi_zexpand(a, a->zout, len))
            return 0;
    memcpy(a->zout, a->zbuffer, len);
    a->zbuffer += len;
    a->zout += len;
    return 1;
}
}   // namespace f4m_140b61ec0

// @f4 0x140b62030
// stbi__parse_zlib_header   stb_image.h:3746
namespace f4m_140b62040 {
// stb_image zlib input state; only the input window is used here.  src: stb_image (public domain library)
struct stbi__zbuf
{
    uint8_t* zbuffer;
    uint8_t* zbuffer_end;  // 0x08
};

extern const char* stbi_g_failure_reason;  // stbi__g_failure_reason

// stbi__zget8: the next compressed byte, or 0 past the end.
inline uint8_t ZGet8(stbi__zbuf* z)
{
    if (z->zbuffer >= z->zbuffer_end)
        return 0;
    return *z->zbuffer++;
}

// Records why decoding failed and returns 0.
inline int Fail(const char* reason)
{
    stbi_g_failure_reason = reason;
    return 0;
}

// stbi__parse_zlib_header: checks the CMF/FLG pair of a zlib stream.
int stbi_parse_zlib_header(stbi__zbuf* a)
{
    int cmf = ZGet8(a);
    int cm = cmf & 15;
    int flg = ZGet8(a);
    if ((cmf * 256 + flg) % 31 != 0)
        return Fail("bad zlib header");
    if (flg & 32)
        return Fail("no preset dict");
    if (cm != 8)
        return Fail("bad compression");
    return 1;
}
}   // namespace f4m_140b62040

// @f4 0x140b620e0
// stbi__init_zdefaults   stb_image.h:3761
namespace f4m_140b620f0 {
extern uint8_t stbi_zdefault_length[288];  // stbi__zdefault_length
extern uint8_t stbi_zdefault_distance[32];   // stbi__zdefault_distance

// stbi__init_zdefaults: code lengths of the fixed deflate Huffman tables.  src: stb_image (public domain library)
void stbi_init_zdefaults()
{
    int i;
    for (i = 0; i <= 143; ++i) stbi_zdefault_length[i] = 8;
    for (; i <= 255; ++i) stbi_zdefault_length[i] = 9;
    for (; i <= 279; ++i) stbi_zdefault_length[i] = 7;
    for (; i <= 287; ++i) stbi_zdefault_length[i] = 8;

    for (i = 0; i <= 31; ++i) stbi_zdefault_distance[i] = 5;
}
}   // namespace f4m_140b620f0

// @f4 0x140b621a0
// stbi__parse_zlib   stb_image.h:3772
namespace f4m_140b621b0 {
// stb_image Huffman table (9-bit fast lookup).  src: stb_image (public domain library)
struct stbi__zhuffman
{
    uint16_t fast[1 << 9];
    uint16_t firstcode[16];    // 0x400
    int maxcode[17];           // 0x420
    uint16_t firstsymbol[16];  // 0x464
    uint8_t size[288];         // 0x484
    uint16_t value[288];       // 0x5a4
};

// stb_image zlib decoder state.  src: stb_image
struct stbi__zbuf
{
    uint8_t* zbuffer;
    uint8_t* zbuffer_end;   // 0x08
    int num_bits;           // 0x10
    uint32_t code_buffer;   // 0x14
    char* zout;             // 0x18
    char* zout_start;       // 0x20
    char* zout_end;         // 0x28
    int z_expandable;       // 0x30
    stbi__zhuffman z_length;    // 0x34
    stbi__zhuffman z_distance;
};

extern uint8_t stbi_zdefault_length[288];  // stbi__zdefault_length
extern uint8_t stbi_zdefault_distance[32];   // stbi__zdefault_distance

int stbi_parse_zlib_header(stbi__zbuf* a);                                         // stbi__parse_zlib_header
int stbi_parse_uncomperssed_block(stbi__zbuf* a);                                         // stbi__parse_uncompressed_block
void stbi_init_zdefaults();                                                     // stbi__init_zdefaults
int stbi_zbuild_huffman(stbi__zhuffman* z, uint8_t* sizelist, int num);        // stbi__zbuild_huffman
int stbi_compute_huffman_codes(stbi__zbuf* a);                                         // stbi__compute_huffman_codes
int stbi_parse_huffman_block(stbi__zbuf* a);                                         // stbi__parse_huffman_block

// stbi__zget8 (stbi_inline)
__forceinline uint8_t ZGet8(stbi__zbuf* z)
{
    if (z->zbuffer >= z->zbuffer_end)
        return 0;
    return *z->zbuffer++;
}

// stbi__fill_bits
static void FillBits(stbi__zbuf* z)
{
    do
    {
        z->code_buffer |= (uint32_t)ZGet8(z) << z->num_bits;
        z->num_bits += 8;
    } while (z->num_bits <= 24);
}

// stbi__zreceive (stbi_inline)
__forceinline uint32_t ZReceive(stbi__zbuf* z, int n)
{
    uint32_t k;
    if (z->num_bits < n)
        FillBits(z);
    k = z->code_buffer & ((1 << n) - 1);
    z->code_buffer >>= n;
    z->num_bits -= n;
    return k;
}

// stbi__parse_zlib: inflates every deflate block of the stream.
int stbi_parse_zlib(stbi__zbuf* a, int parse_header)
{
    int final, type;
    if (parse_header)
        if (!stbi_parse_zlib_header(a))
            return 0;
    a->num_bits = 0;
    a->code_buffer = 0;
    do
    {
        final = ZReceive(a, 1);
        type = ZReceive(a, 2);
        if (type == 0)
        {
            if (!stbi_parse_uncomperssed_block(a))
                return 0;
        }
        else if (type == 3)
        {
            return 0;
        }
        else
        {
            if (type == 1)
            {
                if (!stbi_zdefault_distance[31])
                    stbi_init_zdefaults();
                if (!stbi_zbuild_huffman(&a->z_length, stbi_zdefault_length, 288))
                    return 0;
                if (!stbi_zbuild_huffman(&a->z_distance, stbi_zdefault_distance, 32))
                    return 0;
            }
            else
            {
                if (!stbi_compute_huffman_codes(a))
                    return 0;
            }
            if (!stbi_parse_huffman_block(a))
                return 0;
        }
    } while (!final);
    return 1;
}
}   // namespace f4m_140b621b0

// @f4 0x140b62330
// stbi__get_chunk_header   stb_image.h:3904
namespace f4m_140b62340 {
struct stbi__context;

// PNG chunk header.  src: stb_image (public domain library)
struct stbi__pngchunk
{
    uint32_t length;
    uint32_t type;
};

int stbi_get16be(stbi__context* s);  // stbi__get16be

// stbi__get32be: a big-endian 32-bit value.
static uint32_t Get32be(stbi__context* s)
{
    uint32_t z = stbi_get16be(s);
    return (z << 16) + stbi_get16be(s);
}

// stbi__get_chunk_header: reads a chunk's length and type.
stbi__pngchunk stbi_get_chunk_header(stbi__context* s)
{
    stbi__pngchunk c;
    c.length = Get32be(s);
    c.type = Get32be(s);
    return c;
}
}   // namespace f4m_140b62340

// @f4 0x140b62390
// stbi__check_png_header   stb_image.h:3912
namespace f4m_140b623a0 {
// stb_image read callbacks.  src: stb_image (public domain library)
struct stbi_io_callbacks
{
    int (*read)(void* user, char* data, int size);
    void (*skip)(void* user, int n);
    int (*eof)(void* user);
};

// stb_image decoder input state.  src: stb_image
struct stbi__context
{
    uint32_t img_x;
    uint32_t img_y;
    int img_n;
    int img_out_n;
    stbi_io_callbacks io;          // 0x10
    void* io_user_data;            // 0x28
    int read_from_callbacks;       // 0x30
    int buflen;                    // 0x34
    uint8_t buffer_start[128];     // 0x38
    uint8_t* img_buffer;           // 0xb8
    uint8_t* img_buffer_end;       // 0xc0
};

extern const char* stbi_g_failure_reason;          // stbi__g_failure_reason
extern const uint8_t png_sig_f[8];     // png_sig: 137 80 78 71 13 10 26 10

// stbi__refill_buffer: reads the next block from the callbacks; at end of input, supplies a single zero byte.
static void RefillBuffer(stbi__context* s)
{
    int n = (s->io.read)(s->io_user_data, (char*)s->buffer_start, s->buflen);
    if (n == 0)
    {
        s->read_from_callbacks = 0;
        s->img_buffer = s->buffer_start;
        s->img_buffer_end = s->buffer_start + 1;
        *s->img_buffer = 0;
    }
    else
    {
        s->img_buffer = s->buffer_start;
        s->img_buffer_end = s->buffer_start + n;
    }
}

// stbi__get8: the next input byte, or 0 past the end.
inline uint8_t Get8(stbi__context* s)
{
    if (s->img_buffer < s->img_buffer_end)
        return *s->img_buffer++;
    if (s->read_from_callbacks)
    {
        RefillBuffer(s);
        return *s->img_buffer++;
    }
    return 0;
}

// stbi__check_png_header: verifies the eight-byte PNG signature.
int stbi_check_png_header(stbi__context* s)
{
    for (int i = 0; i < 8; ++i)
    {
        if (Get8(s) != png_sig_f[i])
        {
            stbi_g_failure_reason = "bad png sig";
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_140b623a0

// @f4 0x140b62490
// stbi__paeth   stb_image.h:3948
namespace f4m_140b624a0 {
// stbi__paeth: the PNG Paeth predictor.  src: stb_image (public domain library)
int stbi_paeth(int a, int b, int c)
{
    int p = a + b - c;
    int pa = abs(p - a);
    int pb = abs(p - b);
    int pc = abs(p - c);
    if (pa <= pb && pa <= pc)
        return a;
    if (pb <= pc)
        return b;
    return c;
}
}   // namespace f4m_140b624a0

// @f4 0x140b62500
// stbi__create_png_image_raw   stb_image.h:3962
namespace f4m_140b62510 {
// src: PC_PDB_2019 0x140b62510 (stb_image, included by Game/Interface/Menus/MainMenu_ModManager.cpp)
typedef unsigned char stbi_uc;
typedef unsigned int stbi__uint32;

extern const char* stbi_g_failure_reason;   // stbi__g_failure_reason

// src: reasoned (stb_image stbi__context, leading fields)
struct stbi__context {
    stbi__uint32 img_x;
    stbi__uint32 img_y;
    int img_n;
    int img_out_n;
};

// src: reasoned (stb_image stbi__png)
struct stbi__png {
    stbi__context* s;
    stbi_uc* idata;
    stbi_uc* expanded;
    stbi_uc* out;
};

enum {
    STBI__F_none = 0,
    STBI__F_sub = 1,
    STBI__F_up = 2,
    STBI__F_avg = 3,
    STBI__F_paeth = 4,
    STBI__F_avg_first,
    STBI__F_paeth_first
};

extern stbi_uc first_row_filter_f[5];   // src: reasoned (stb_image first_row_filter)
extern stbi_uc stbi_depth_scale_table[9];   // src: reasoned (stb_image stbi__depth_scale_table)

static inline int stbi__err(const char* str)
{
    stbi_g_failure_reason = str;
    return 0;
}

static inline void* stbi__malloc(size_t size)
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

static int stbi__paeth(int a, int b, int c)
{
    int p = a + b - c;
    int pa = abs(p - a);
    int pb = abs(p - b);
    int pc = abs(p - c);
    if (pa <= pb && pa <= pc) return a;
    if (pb <= pc) return b;
    return c;
}

int stbi_create_png_image_raw(stbi__png* a, stbi_uc* raw, stbi__uint32 raw_len, int out_n, stbi__uint32 x, stbi__uint32 y, int depth, int color)
{
    stbi__context* s = a->s;
    stbi__uint32 i, j, stride = x * out_n;
    stbi__uint32 img_len, img_width_bytes;
    int k;
    int img_n = s->img_n;

    a->out = (stbi_uc*)stbi__malloc(x * y * out_n);
    if (!a->out) return stbi__err("outofmem");

    img_width_bytes = (((img_n * x * depth) + 7) >> 3);
    img_len = (img_width_bytes + 1) * y;
    if (s->img_x == x && s->img_y == y) {
        if (raw_len != img_len) return stbi__err("not enough pixels");
    } else {
        if (raw_len < img_len) return stbi__err("not enough pixels");
    }

    for (j = 0; j < y; ++j) {
        stbi_uc* cur = a->out + stride * j;
        stbi_uc* prior = cur - stride;
        int filter = *raw++;
        int filter_bytes = img_n;
        int width = x;
        if (filter > 4)
            return stbi__err("invalid filter");

        if (depth < 8) {
            cur += x * out_n - img_width_bytes;
            filter_bytes = 1;
            width = img_width_bytes;
        }

        if (j == 0) filter = first_row_filter_f[filter];

        for (k = 0; k < filter_bytes; ++k) {
            switch (filter) {
            case STBI__F_none: cur[k] = raw[k]; break;
            case STBI__F_sub: cur[k] = raw[k]; break;
            case STBI__F_up: cur[k] = (stbi_uc)((raw[k] + prior[k]) & 255); break;
            case STBI__F_avg: cur[k] = (stbi_uc)((raw[k] + (prior[k] >> 1)) & 255); break;
            case STBI__F_paeth: cur[k] = (stbi_uc)((raw[k] + stbi__paeth(0, prior[k], 0)) & 255); break;
            case STBI__F_avg_first: cur[k] = raw[k]; break;
            case STBI__F_paeth_first: cur[k] = raw[k]; break;
            }
        }

        if (depth == 8) {
            if (img_n != out_n)
                cur[img_n] = 255;
            raw += img_n;
            cur += out_n;
            prior += out_n;
        } else {
            raw += 1;
            cur += 1;
            prior += 1;
        }

        if (depth < 8 || img_n == out_n) {
            int nk = (width - 1) * img_n;
            switch (filter) {
            case STBI__F_none: memcpy(cur, raw, nk); break;
            case STBI__F_sub:
                for (k = 0; k < nk; ++k)
                    cur[k] = (stbi_uc)((raw[k] + cur[k - filter_bytes]) & 255);
                break;
            case STBI__F_up:
                for (k = 0; k < nk; ++k)
                    cur[k] = (stbi_uc)((raw[k] + prior[k]) & 255);
                break;
            case STBI__F_avg:
                for (k = 0; k < nk; ++k)
                    cur[k] = (stbi_uc)((raw[k] + ((prior[k] + cur[k - filter_bytes]) >> 1)) & 255);
                break;
            case STBI__F_paeth:
                for (k = 0; k < nk; ++k)
                    cur[k] = (stbi_uc)((raw[k] + stbi__paeth(cur[k - filter_bytes], prior[k], prior[k - filter_bytes])) & 255);
                break;
            case STBI__F_avg_first:
                for (k = 0; k < nk; ++k)
                    cur[k] = (stbi_uc)((raw[k] + (cur[k - filter_bytes] >> 1)) & 255);
                break;
            case STBI__F_paeth_first:
                for (k = 0; k < nk; ++k)
                    cur[k] = (stbi_uc)((raw[k] + stbi__paeth(cur[k - filter_bytes], 0, 0)) & 255);
                break;
            }
            raw += nk;
        } else {
            switch (filter) {
            case STBI__F_none:
                for (i = x - 1; i >= 1; --i, cur[img_n] = 255, raw += img_n, cur += out_n, prior += out_n)
                    for (k = 0; k < img_n; ++k)
                        cur[k] = raw[k];
                break;
            case STBI__F_sub:
                for (i = x - 1; i >= 1; --i, cur[img_n] = 255, raw += img_n, cur += out_n, prior += out_n)
                    for (k = 0; k < img_n; ++k)
                        cur[k] = (stbi_uc)((raw[k] + cur[k - out_n]) & 255);
                break;
            case STBI__F_up:
                for (i = x - 1; i >= 1; --i, cur[img_n] = 255, raw += img_n, cur += out_n, prior += out_n)
                    for (k = 0; k < img_n; ++k)
                        cur[k] = (stbi_uc)((raw[k] + prior[k]) & 255);
                break;
            case STBI__F_avg:
                for (i = x - 1; i >= 1; --i, cur[img_n] = 255, raw += img_n, cur += out_n, prior += out_n)
                    for (k = 0; k < img_n; ++k)
                        cur[k] = (stbi_uc)((raw[k] + ((prior[k] + cur[k - out_n]) >> 1)) & 255);
                break;
            case STBI__F_paeth:
                for (i = x - 1; i >= 1; --i, cur[img_n] = 255, raw += img_n, cur += out_n, prior += out_n)
                    for (k = 0; k < img_n; ++k)
                        cur[k] = (stbi_uc)((raw[k] + stbi__paeth(cur[k - out_n], prior[k], prior[k - out_n])) & 255);
                break;
            case STBI__F_avg_first:
                for (i = x - 1; i >= 1; --i, cur[img_n] = 255, raw += img_n, cur += out_n, prior += out_n)
                    for (k = 0; k < img_n; ++k)
                        cur[k] = (stbi_uc)((raw[k] + (cur[k - out_n] >> 1)) & 255);
                break;
            case STBI__F_paeth_first:
                for (i = x - 1; i >= 1; --i, cur[img_n] = 255, raw += img_n, cur += out_n, prior += out_n)
                    for (k = 0; k < img_n; ++k)
                        cur[k] = (stbi_uc)((raw[k] + stbi__paeth(cur[k - out_n], 0, 0)) & 255);
                break;
            }
        }
    }

    if (depth < 8) {
        for (j = 0; j < y; ++j) {
            stbi_uc* cur = a->out + stride * j;
            stbi_uc* in = a->out + stride * j + x * out_n - img_width_bytes;
            stbi_uc scale = (color == 0) ? stbi_depth_scale_table[depth] : 1;

            if (depth == 4) {
                for (k = x * img_n; k >= 2; k -= 2, ++in) {
                    *cur++ = scale * ((*in >> 4));
                    *cur++ = scale * ((*in) & 0x0f);
                }
                if (k > 0) *cur++ = scale * ((*in >> 4));
            } else if (depth == 2) {
                for (k = x * img_n; k >= 4; k -= 4, ++in) {
                    *cur++ = scale * ((*in >> 6));
                    *cur++ = scale * ((*in >> 4) & 0x03);
                    *cur++ = scale * ((*in >> 2) & 0x03);
                    *cur++ = scale * ((*in) & 0x03);
                }
                if (k > 0) *cur++ = scale * ((*in >> 6));
                if (k > 1) *cur++ = scale * ((*in >> 4) & 0x03);
                if (k > 2) *cur++ = scale * ((*in >> 2) & 0x03);
            } else if (depth == 1) {
                for (k = x * img_n; k >= 8; k -= 8, ++in) {
                    *cur++ = scale * ((*in >> 7));
                    *cur++ = scale * ((*in >> 6) & 0x01);
                    *cur++ = scale * ((*in >> 5) & 0x01);
                    *cur++ = scale * ((*in >> 4) & 0x01);
                    *cur++ = scale * ((*in >> 3) & 0x01);
                    *cur++ = scale * ((*in >> 2) & 0x01);
                    *cur++ = scale * ((*in >> 1) & 0x01);
                    *cur++ = scale * ((*in) & 0x01);
                }
                if (k > 0) *cur++ = scale * ((*in >> 7));
                if (k > 1) *cur++ = scale * ((*in >> 6) & 0x01);
                if (k > 2) *cur++ = scale * ((*in >> 5) & 0x01);
                if (k > 3) *cur++ = scale * ((*in >> 4) & 0x01);
                if (k > 4) *cur++ = scale * ((*in >> 3) & 0x01);
                if (k > 5) *cur++ = scale * ((*in >> 2) & 0x01);
                if (k > 6) *cur++ = scale * ((*in >> 1) & 0x01);
            }
            if (img_n != out_n) {
                int q;
                cur = a->out + stride * j;
                if (img_n == 1) {
                    for (q = x - 1; q >= 0; --q) {
                        cur[q * 2 + 1] = 255;
                        cur[q * 2 + 0] = cur[q];
                    }
                } else {
                    for (q = x - 1; q >= 0; --q) {
                        cur[q * 4 + 3] = 255;
                        cur[q * 4 + 2] = cur[q * 3 + 2];
                        cur[q * 4 + 1] = cur[q * 3 + 1];
                        cur[q * 4 + 0] = cur[q * 3 + 0];
                    }
                }
            }
        }
    }

    return 1;
}
}   // namespace f4m_140b62510

// @f4 0x140b63240
// stbi__create_png_image   stb_image.h:4140
namespace f4m_140b63250 {
struct ImageHeader {
    unsigned int width;
    unsigned int height;
    int bitsPerPixel;
};

struct Image {
    ImageHeader* header;
    uint8_t field_08[16];
    uint8_t* pixels;
};

struct HeapManager;

extern int DAT_1438cce00;
extern HeapManager DAT_1438cc980;

void MemoryManager_UpdateInitState(HeapManager* heap, int* initState);
void* MemoryManager_Allocate(HeapManager* heap, size_t size, unsigned int alignment, bool flag);
void MemoryManager_Deallocate(HeapManager* heap, void* memory, int alignment);
int stbi_create_png_image_raw(Image* image, uint8_t* source, int remaining, int elementSize, int columns, int rows, int param5, int param6);

static inline void* AllocMemory(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

static inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
}

// Interlaced image: decode seven passes and scatter each into the full-size buffer.
int stbi_create_png_image(Image* image, uint8_t* source, int remaining, int elementSize, int param5, int param6, int interlaced)
{
    if (interlaced == 0)
        return stbi_create_png_image_raw(image, source, remaining, elementSize, image->header->width, image->header->height, param5, param6);

    size_t totalSize = image->header->height * image->header->width * elementSize;
    uint8_t* buffer = static_cast<uint8_t*>(AllocMemory(totalSize));

    for (int pass = 0; pass < 7; ++pass) {
        const int startColumn[7] = { 0, 4, 0, 2, 0, 1, 0 };
        const int startRow[7] = { 0, 0, 4, 0, 2, 0, 1 };
        const int columnStep[7] = { 8, 8, 4, 4, 2, 2, 1 };
        const int rowStep[7] = { 8, 8, 8, 4, 4, 2, 2 };

        int columns = (image->header->width - startColumn[pass] + columnStep[pass] - 1) / columnStep[pass];
        int rows = (image->header->height - startRow[pass] + rowStep[pass] - 1) / rowStep[pass];
        if (columns && rows) {
            unsigned int passSize = (((image->header->bitsPerPixel * columns * param5 + 7) >> 3) + 1) * rows;
            if (!stbi_create_png_image_raw(image, source, remaining, elementSize, columns, rows, param5, param6)) {
                FreeMemory(buffer);
                return 0;
            }

            for (int row = 0; row < rows; ++row) {
                for (int column = 0; column < columns; ++column) {
                    memcpy(
                        buffer + (row * rowStep[pass] + startRow[pass]) * image->header->width * elementSize + (column * columnStep[pass] + startColumn[pass]) * elementSize,
                        image->pixels + (row * columns + column) * elementSize,
                        elementSize);
                }
            }

            FreeMemory(image->pixels);
            source += passSize;
            remaining -= passSize;
        }
    }
    image->pixels = buffer;
    return 1;
}
}   // namespace f4m_140b63250

// @f4 0x140b635f0
// stbi__compute_transparency   stb_image.h:4182
namespace f4m_140b63600 {
// stb_image read callbacks.  src: stb_image (public domain library)
struct stbi_io_callbacks
{
    int (*read)(void* user, char* data, int size);
    void (*skip)(void* user, int n);
    int (*eof)(void* user);
};

// stb_image decoder input state.  src: stb_image
struct stbi__context
{
    uint32_t img_x;
    uint32_t img_y;
    int img_n;
    int img_out_n;
    stbi_io_callbacks io;          // 0x10
    void* io_user_data;            // 0x28
    int read_from_callbacks;       // 0x30
    int buflen;                    // 0x34
    uint8_t buffer_start[128];     // 0x38
    uint8_t* img_buffer;           // 0xb8
    uint8_t* img_buffer_end;       // 0xc0
    uint8_t* img_buffer_original;  // 0xc8
};

// stb_image PNG decoder state.  src: stb_image
struct stbi__png
{
    stbi__context* s;
    uint8_t* idata;     // 0x08
    uint8_t* expanded;  // 0x10
    uint8_t* out;       // 0x18
};

// stbi__compute_transparency: clears alpha where the pixel equals the tRNS colour tc.
int stbi_compute_transparency(stbi__png* z, uint8_t tc[3], int out_n)
{
    stbi__context* s = z->s;
    uint32_t i, pixel_count = s->img_x * s->img_y;
    uint8_t* p = z->out;

    if (out_n == 2)
    {
        for (i = 0; i < pixel_count; ++i)
        {
            p[1] = (p[0] == tc[0] ? 0 : 255);
            p += 2;
        }
    }
    else
    {
        for (i = 0; i < pixel_count; ++i)
        {
            if (p[0] == tc[0] && p[1] == tc[1] && p[2] == tc[2])
                p[3] = 0;
            p += 4;
        }
    }
    return 1;
}
}   // namespace f4m_140b63600

// @f4 0x140b63670
// stbi__expand_png_palette   stb_image.h:4207
namespace f4m_140b63680 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern const char* stbi_g_failure_reason;  // stbi__g_failure_reason

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Allocates from the game heap, setting the heap up first if needed (STBI_MALLOC).
inline void* GameHeapAlloc(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

// Returns memory to the game heap, setting the heap up first if needed (STBI_FREE).
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

// stb_image decoder input state; only the image size is used here.  src: stb_image (public domain library)
struct stbi__context
{
    uint32_t img_x;
    uint32_t img_y;
};

// stb_image PNG decoder state.  src: stb_image
struct stbi__png
{
    stbi__context* s;
    uint8_t* idata;     // 0x08
    uint8_t* expanded;  // 0x10
    uint8_t* out;       // 0x18
};

// stbi__expand_png_palette: replaces the palette indices in out with 3- or 4-byte palette colours.
int stbi_expand_png_palette(stbi__png* a, uint8_t* palette, int len, int pal_img_n)
{
    uint32_t i, pixel_count = a->s->img_x * a->s->img_y;
    uint8_t *p, *temp_out, *orig = a->out;

    p = (uint8_t*)GameHeapAlloc(pixel_count * pal_img_n);
    if (p == 0)
    {
        stbi_g_failure_reason = "outofmem";
        return 0;
    }

    temp_out = p;

    if (pal_img_n == 3)
    {
        for (i = 0; i < pixel_count; ++i)
        {
            int n = orig[i] * 4;
            p[0] = palette[n];
            p[1] = palette[n + 1];
            p[2] = palette[n + 2];
            p += 3;
        }
    }
    else
    {
        for (i = 0; i < pixel_count; ++i)
        {
            int n = orig[i] * 4;
            p[0] = palette[n];
            p[1] = palette[n + 1];
            p[2] = palette[n + 2];
            p[3] = palette[n + 3];
            p += 4;
        }
    }
    GameHeapFree(a->out);
    a->out = temp_out;

    (void)len;

    return 1;
}
}   // namespace f4m_140b63680

// @f4 0x140b637e0
// stbi__de_iphone   stb_image.h:4257
namespace f4m_140b637f0 {
// stb_image read callbacks.  src: stb_image (public domain library)
struct stbi_io_callbacks
{
    int (*read)(void* user, char* data, int size);
    void (*skip)(void* user, int n);
    int (*eof)(void* user);
};

// stb_image decoder input state.  src: stb_image
struct stbi__context
{
    uint32_t img_x;
    uint32_t img_y;
    int img_n;
    int img_out_n;
    stbi_io_callbacks io;          // 0x10
    void* io_user_data;            // 0x28
    int read_from_callbacks;       // 0x30
    int buflen;                    // 0x34
    uint8_t buffer_start[128];     // 0x38
    uint8_t* img_buffer;           // 0xb8
    uint8_t* img_buffer_end;       // 0xc0
    uint8_t* img_buffer_original;  // 0xc8
};

// stb_image PNG decoder state.  src: stb_image
struct stbi__png
{
    stbi__context* s;
    uint8_t* idata;     // 0x08
    uint8_t* expanded;  // 0x10
    uint8_t* out;       // 0x18
};

extern int stbi_unpremultiply_on_load;  // stbi__unpremultiply_on_load

// stbi__de_iphone: turns Apple's BGR(A) PNGs into RGB(A), unpremultiplying alpha when asked.
void stbi_de_iphone(stbi__png* z)
{
    stbi__context* s = z->s;
    uint32_t i, pixel_count = s->img_x * s->img_y;
    uint8_t* p = z->out;

    if (s->img_out_n == 3)
    {
        for (i = 0; i < pixel_count; ++i)
        {
            uint8_t t = p[0];
            p[0] = p[2];
            p[2] = t;
            p += 3;
        }
    }
    else
    {
        if (stbi_unpremultiply_on_load)
        {
            for (i = 0; i < pixel_count; ++i)
            {
                uint8_t a = p[3];
                uint8_t t = p[0];
                if (a)
                {
                    p[0] = p[2] * 255 / a;
                    p[1] = p[1] * 255 / a;
                    p[2] = t * 255 / a;
                }
                else
                {
                    p[0] = p[2];
                    p[2] = t;
                }
                p += 4;
            }
        }
        else
        {
            for (i = 0; i < pixel_count; ++i)
            {
                uint8_t t = p[0];
                p[0] = p[2];
                p[2] = t;
                p += 4;
            }
        }
    }
}
}   // namespace f4m_140b637f0

// @f4 0x140b638b0
// stbi__parse_png_file   stb_image.h:4301
namespace f4m_140b638c0 {
// PNG header and chunk parser from the image loader.
// src: stb_image (public domain), stbi__parse_png_file

typedef unsigned char stbi_uc;
typedef unsigned int stbi__uint32;

struct stbi__context {
    stbi__uint32 img_x, img_y;
    int img_n, img_out_n;
    struct {
        void *read;
        void *skip;
        void *eof;
    } io;
    void *io_user_data;
    int read_from_callbacks;
    int buflen;
    stbi_uc buffer_start[128];
    stbi_uc *img_buffer, *img_buffer_end;
    stbi_uc *img_buffer_original, *img_buffer_original_end;
};

struct stbi__png {
    stbi__context *s;
    stbi_uc *idata, *expanded, *out;
};

struct stbi__pngchunk {
    stbi__uint32 length;
    stbi__uint32 type;
};

extern const char *stbi_g_failure_reason;
extern int stbi_de_iphone_flag;
extern const unsigned char stbi_depth_scale_table[9];
extern char DAT_14377ff38[];

void stbi_refill_buffer(stbi__context *s);
unsigned int stbi_get16be(stbi__context *s);
int stbi_getn(stbi__context *s, stbi_uc *out, int len);
void stbi_skip(stbi__context *s, int n);
int stbi_check_png_header(stbi__context *s);
void *stbi_zlib_decode_malloc_guesssize_headerflag_f(void *data, int len, int raw_len, int *out_len, int flag);
int stbi_create_png_image(stbi__png *z, stbi_uc *expanded, stbi__uint32 raw_len, int out_n, int depth, int color, int interlace);
int stbi_compute_transparency(stbi__png *z, stbi_uc *tc, int out_n);
int stbi_de_iphone(stbi__png *z);
int stbi_expand_png_palette(stbi__png *z, stbi_uc *palette, stbi__uint32 pal_len, int out_n);
void *ourRealloc(void *p, unsigned int size);
void ourFree(void *p);

static inline stbi__uint32 stbi__get16be(stbi__context *s)
{
    return stbi_get16be(s);
}

static inline stbi__uint32 stbi__get32be(stbi__context *s)
{
    stbi__uint32 z = stbi__get16be(s);
    return (z << 16) + stbi__get16be(s);
}

static inline stbi__pngchunk stbi__get_chunk_header(stbi__context *s)
{
    stbi__pngchunk c;
    c.length = stbi__get32be(s);
    c.type = stbi__get32be(s);
    return c;
}

static inline void stbi__skip_local(stbi__context *s, int n)
{
    if (n < 0) {
        s->img_buffer = s->img_buffer_end;
        return;
    }
    if (s->io.read) {
        int blen = (int)(s->img_buffer_end - s->img_buffer);
        if (blen < n) {
            s->img_buffer = s->img_buffer_end;
            ((void (*)(void *, int))s->io.skip)(s->io_user_data, n - blen);
            return;
        }
    }
    s->img_buffer += n;
}

static inline int stbi__err(const char *str, const char *detail)
{
    stbi_g_failure_reason = str;
    return 0;
}

int stbi_parse_png_file(stbi__png *z, int scan, int req_comp)
{
    stbi_uc palette[1024], pal_img_n = 0;
    stbi_uc has_trans = 0, tc[3];
    stbi__uint32 ioff = 0, idata_limit = 0, i, pal_len = 0;
    int first = 1, k, interlace = 0, color = 0, depth = 0, is_iphone = 0;
    stbi__context *s = z->s;

    z->expanded = 0;
    z->idata = 0;
    z->out = 0;

    if (!stbi_check_png_header(s)) return 0;

    if (scan == 1) return 1;

    for (;;) {
        stbi__pngchunk c = stbi__get_chunk_header(s);
        switch (c.type) {
        case 0x43674249u: // CgBI
            is_iphone = 1;
            stbi__skip_local(s, c.length);
            break;
        case 0x49484452u: { // IHDR
            int comp, filter;
            if (!first) return stbi__err("multiple IHDR", "Corrupt PNG");
            first = 0;
            if (c.length != 13) return stbi__err("bad IHDR len", "Corrupt PNG");
            s->img_x = stbi__get32be(s);
            if (s->img_x > (1u << 24)) return stbi__err("too large", "Very large image (corrupt?)");
            s->img_y = stbi__get32be(s);
            if (s->img_y > (1u << 24)) return stbi__err("too large", "Very large image (corrupt?)");
            {
                stbi_uc value;
                if (s->img_buffer < s->img_buffer_end) {
                    value = *s->img_buffer++;
                } else if (s->read_from_callbacks) {
                    stbi_refill_buffer(s);
                    value = *s->img_buffer++;
                } else {
                    value = 0;
                }
                depth = value;
            }
            if (depth != 1 && depth != 2 && depth != 4 && depth != 8)
                return stbi__err("1/2/4/8-bit only", "PNG not supported: 1/2/4/8-bit only");
            {
                stbi_uc value;
                if (s->img_buffer < s->img_buffer_end) {
                    value = *s->img_buffer++;
                } else if (s->read_from_callbacks) {
                    stbi_refill_buffer(s);
                    value = *s->img_buffer++;
                } else {
                    value = 0;
                }
                color = value;
            }
            if (color > 6) return stbi__err("bad ctype", "Corrupt PNG");
            if (color == 3) pal_img_n = 3;
            else if (color & 1) return stbi__err("bad ctype", "Corrupt PNG");
            {
                stbi_uc value;
                if (s->img_buffer < s->img_buffer_end) {
                    value = *s->img_buffer++;
                } else if (s->read_from_callbacks) {
                    stbi_refill_buffer(s);
                    value = *s->img_buffer++;
                } else {
                    value = 0;
                }
                comp = value;
            }
            if (comp) return stbi__err("bad comp method", "Corrupt PNG");
            {
                stbi_uc value;
                if (s->img_buffer < s->img_buffer_end) {
                    value = *s->img_buffer++;
                } else if (s->read_from_callbacks) {
                    stbi_refill_buffer(s);
                    value = *s->img_buffer++;
                } else {
                    value = 0;
                }
                filter = value;
            }
            if (filter) return stbi__err("bad filter method", "Corrupt PNG");
            {
                stbi_uc value;
                if (s->img_buffer < s->img_buffer_end) {
                    value = *s->img_buffer++;
                } else if (s->read_from_callbacks) {
                    stbi_refill_buffer(s);
                    value = *s->img_buffer++;
                } else {
                    value = 0;
                }
                interlace = value;
            }
            if (interlace > 1) return stbi__err("bad interlace method", "Corrupt PNG");
            if (!s->img_x || !s->img_y) return stbi__err("0-pixel image", "Corrupt PNG");
            if (!pal_img_n) {
                s->img_n = (color & 2 ? 3 : 1) + (color & 4 ? 1 : 0);
                if ((1u << 30) / s->img_x / s->img_n < s->img_y)
                    return stbi__err("too large", "Image too large to decode");
                if (scan == 2) return 1;
            } else {
                s->img_n = 1;
                if ((1u << 30) / s->img_x / 4 < s->img_y)
                    return stbi__err("too large", "Corrupt PNG");
            }
            break;
        }
        case 0x504c5445u: { // PLTE
            if (first) return stbi__err("first not IHDR", "Corrupt PNG");
            if (c.length > 256 * 3) return stbi__err("invalid PLTE", "Corrupt PNG");
            pal_len = c.length / 3;
            if (pal_len * 3 != c.length) return stbi__err("invalid PLTE", "Corrupt PNG");
            for (i = 0; i < pal_len; ++i) {
                stbi_uc *p = palette + i * 4;
                stbi_uc *greenInput, *blueInput;
                {
                    stbi_uc value;
                    if (s->img_buffer < s->img_buffer_end) {
                        value = *s->img_buffer++;
                    } else if (s->read_from_callbacks) {
                        stbi_refill_buffer(s);
                        value = *s->img_buffer++;
                    } else {
                        value = 0;
                    }
                    greenInput = s->img_buffer;
                    p[0] = value;
                }
                {
                    stbi_uc value;
                    if (greenInput < s->img_buffer_end) {
                        value = *greenInput;
                        s->img_buffer = greenInput + 1;
                    } else if (s->read_from_callbacks) {
                        stbi_refill_buffer(s);
                        value = *s->img_buffer++;
                    } else {
                        value = 0;
                    }
                    blueInput = s->img_buffer;
                    p[1] = value;
                }
                {
                    stbi_uc value;
                    if (blueInput < s->img_buffer_end) {
                        value = *blueInput;
                        s->img_buffer = blueInput + 1;
                    } else if (s->read_from_callbacks) {
                        stbi_refill_buffer(s);
                        value = *s->img_buffer++;
                    } else {
                        value = 0;
                    }
                    p[2] = value;
                }
                p[3] = 255;
            }
            break;
        }
        case 0x74524e53u: { // tRNS
            if (first) return stbi__err("first not IHDR", "Corrupt PNG");
            if (z->idata) return stbi__err("tRNS after IDAT", "Corrupt PNG");
            if (pal_img_n) {
                if (scan == 2) { s->img_n = 4; return 1; }
                if (pal_len == 0) return stbi__err("tRNS before PLTE", "Corrupt PNG");
                if (c.length > pal_len) return stbi__err("bad tRNS len", "Corrupt PNG");
                pal_img_n = 4;
                for (i = 0; i < c.length; ++i)
                    {
                        stbi_uc value;
                        if (s->img_buffer < s->img_buffer_end) {
                            value = *s->img_buffer++;
                        } else if (s->read_from_callbacks) {
                            stbi_refill_buffer(s);
                            value = *s->img_buffer++;
                        } else {
                            value = 0;
                        }
                        palette[i * 4 + 3] = value;
                    }
            } else {
                if (!(s->img_n & 1)) return stbi__err("tRNS with alpha", "Corrupt PNG");
                if (c.length != (stbi__uint32)s->img_n * 2)
                    return stbi__err("bad tRNS len", "Corrupt PNG");
                has_trans = 1;
                for (k = 0; k < s->img_n; ++k)
                    tc[k] = (stbi_uc)(stbi_get16be(s) & 255) * stbi_depth_scale_table[depth];
            }
            break;
        }
        case 0x49444154u: { // IDAT
            if (first) return stbi__err("first not IHDR", "Corrupt PNG");
            if (pal_img_n && !pal_len) return stbi__err("no PLTE", "Corrupt PNG");
            if (scan == 2) { s->img_n = pal_img_n; return 1; }
            if ((int)(ioff + c.length) < (int)ioff) return 0;
            if (ioff + c.length > idata_limit) {
                stbi_uc *p;
                if (idata_limit == 0) idata_limit = c.length > 4096 ? c.length : 4096;
                while (ioff + c.length > idata_limit)
                    idata_limit *= 2;
                p = (stbi_uc *)ourRealloc(z->idata, idata_limit);
                if (p == 0) return stbi__err("outofmem", "Out of memory");
                z->idata = p;
            }
            if (!stbi_getn(s, z->idata + ioff, c.length))
                return stbi__err("outofdata", "Corrupt PNG");
            ioff += c.length;
            break;
        }
        case 0x49454e44u: { // IEND
            stbi__uint32 raw_len, bpl;
            if (first) return stbi__err("first not IHDR", "Corrupt PNG");
            if (scan != 0) return 1;
            if (z->idata == 0) return stbi__err("no IDAT", "Corrupt PNG");
            bpl = (s->img_x * depth + 7) / 8;
            raw_len = bpl * s->img_y * s->img_n + s->img_y;
            z->expanded = (stbi_uc *)stbi_zlib_decode_malloc_guesssize_headerflag_f(z->idata, ioff, raw_len, (int *)&raw_len, !is_iphone);
            if (z->expanded == 0) return 0;
            ourFree(z->idata);
            z->idata = 0;
            if ((req_comp == s->img_n + 1 && req_comp != 3 && !pal_img_n) || has_trans)
                s->img_out_n = s->img_n + 1;
            else
                s->img_out_n = s->img_n;
            if (!stbi_create_png_image(z, z->expanded, raw_len, s->img_out_n, depth, color, interlace))
                return 0;
            if (has_trans)
                if (!stbi_compute_transparency(z, tc, s->img_out_n)) return 0;
            if (is_iphone && stbi_de_iphone_flag && s->img_out_n > 2)
                stbi_de_iphone(z);
            if (pal_img_n) {
                s->img_n = pal_img_n;
                s->img_out_n = pal_img_n;
                if (req_comp >= 3) s->img_out_n = req_comp;
                if (!stbi_expand_png_palette(z, palette, pal_len, s->img_out_n))
                    return 0;
            }
            ourFree(z->expanded);
            z->expanded = 0;
            return 1;
        }
        default:
            if (first) return stbi__err("first not IHDR", "Corrupt PNG");
            if ((c.type & (1u << 29)) == 0) {
                DAT_14377ff38[0] = (char)(c.type >> 24);
                DAT_14377ff38[1] = (char)(c.type >> 16);
                DAT_14377ff38[2] = (char)(c.type >> 8);
                DAT_14377ff38[3] = (char)(c.type >> 0);
                return stbi__err(DAT_14377ff38, "PNG not supported: unknown PNG chunk type");
            }
            stbi_skip(s, c.length);
            break;
        }
        stbi__get32be(s);
    }
}
}   // namespace f4m_140b638c0

// @f4 0x140b642c0
// stbi__do_png   stb_image.h:4458
namespace f4m_140b642d0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern const char* stbi_g_failure_reason;  // stbi__g_failure_reason

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed (STBI_FREE).
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

// stb_image decoder input state; only the image description is used here.  src: stb_image (public domain library)
struct stbi__context
{
    uint32_t img_x;
    uint32_t img_y;
    int img_n;      // 0x08
    int img_out_n;  // 0x0c
};

// stb_image PNG decoder state.  src: stb_image
struct stbi__png
{
    stbi__context* s;
    uint8_t* idata;     // 0x08
    uint8_t* expanded;  // 0x10
    uint8_t* out;       // 0x18
};

enum
{
    STBI__SCAN_load = 0
};

int stbi_parse_png_file(stbi__png* z, int scan, int req_comp);                                          // stbi__parse_png_file
uint8_t* stbi_convert_format(uint8_t* data, int img_n, int req_comp, uint32_t x, uint32_t y);           // stbi__convert_format

// stbi__do_png: decodes the PNG, converting it to req_comp channels when asked.
uint8_t* stbi_do_png(stbi__png* p, int* x, int* y, int* n, int req_comp)
{
    uint8_t* result = 0;
    if (req_comp < 0 || req_comp > 4)
    {
        stbi_g_failure_reason = "bad req_comp";
        return 0;
    }
    if (stbi_parse_png_file(p, STBI__SCAN_load, req_comp))
    {
        result = p->out;
        p->out = 0;
        if (req_comp && req_comp != p->s->img_out_n)
        {
            result = stbi_convert_format(result, p->s->img_out_n, req_comp, p->s->img_x, p->s->img_y);
            p->s->img_out_n = req_comp;
            if (result == 0)
                return result;
        }
        *x = p->s->img_x;
        *y = p->s->img_y;
        if (n)
            *n = p->s->img_out_n;
    }
    GameHeapFree(p->out);
    p->out = 0;
    GameHeapFree(p->expanded);
    p->expanded = 0;
    GameHeapFree(p->idata);
    p->idata = 0;

    return result;
}
}   // namespace f4m_140b642d0

// @f4 0x140b64450
// ModManagerPluginUtility::GetManifestFilepath   mainmenu_modmanager.cpp:96
namespace f4m_140b64460 {
struct GFxValue;

struct GFxObjectInterface
{
    bool Value_ObjectInterface_GetMember(void* object, const char* name, GFxValue* value, bool isDisplayObject) const throw();
    void Value_ObjectInterface_ObjectRelease(GFxValue* value, void* object) throw();
};

struct GFxValue
{
    GFxObjectInterface* objectInterface;
    uint32_t type;
    union
    {
        void* object;
        int32_t intValue;
        const char* string;
        const char** managedString;
    };
    uint64_t dataAux;

    GFxValue() : objectInterface(0), type(0)
    {
    }

    ~GFxValue()
    {
        if (IsManaged())
        {
            objectInterface->Value_ObjectInterface_ObjectRelease(this, object);
            objectInterface = 0;
        }
        type = 0;
    }

    bool IsManaged() const
    {
        return (type & 0x40) != 0;
    }

    uint32_t GetType() const
    {
        return type & 0x8F;
    }

    bool IsDisplayObject() const
    {
        return GetType() == 10;
    }

    int32_t GetInt() const
    {
        return intValue;
    }

    const char* GetString() const
    {
        return IsManaged() ? *managedString : string;
    }

    bool GetMember(const char* name, GFxValue* value) const
    {
        return objectInterface->Value_ObjectInterface_GetMember(object, name, value, IsDisplayObject());
    }
};

struct ManifestMembers
{
    GFxValue contentId;
    GFxValue version;
};

struct BSFixedString
{
    const void* entry;

    BSFixedString& BSFixedString_op_shift_left(const char* text) throw();
};

struct ManifestPathString
{
    char buffer[0x104];
    char* data;
    uint16_t size;
    uint16_t capacity;

    ManifestPathString() : data(0), size(0), capacity(0)
    {
    }

    void BSStringT_SPrintF(const char* format, ...) throw();

    const char* c_str() const
    {
        return data ? data : "";
    }
};

struct BSGameDataSystemUtility
{
    void** vtable;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint32_t unk448;
    char dataPath[0x104];
};

BSGameDataSystemUtility* BSGameDataSystemUtility_QInstance() throw();

extern const char* DAT_14377fe48;

// Builds the manifest path of a Creation Club entry from its contentId and version members.
void ModManagerPluginUtility_GetManifestFilepath(const GFxValue* entry, BSFixedString* manifestPath)
{
    ManifestPathString path;
    ManifestMembers members;
    const char* id = 0;
    int32_t number = 0;
    bool found = false;
    if (entry->GetMember("contentId", &members.contentId) && entry->GetMember("localVersion", &members.version) && members.version.GetType() == 3)
    {
        number = members.version.GetInt();
        id = members.contentId.GetString();
        found = true;
    }
    else if (entry->GetMember("contentId", &members.contentId) && entry->GetMember("version", &members.version) && members.version.GetType() == 3)
    {
        number = members.version.GetInt();
        id = members.contentId.GetString();
        found = true;
    }
    if (found)
    {
        const char* prefix = DAT_14377fe48;
        const char* dataPath = BSGameDataSystemUtility_QInstance()->dataPath;
        path.BSStringT_SPrintF("%s%s/%s-%d.manifest", dataPath, prefix, id, number);
    }
    manifestPath->BSFixedString_op_shift_left(path.c_str());
}
}   // namespace f4m_140b64460

// @f4 0x140b64c70
// ModManagerPluginUtility::GetNumberOfModsInDataFolder   mainmenu_modmanager.cpp:230
namespace f4m_140b64c80 {
// src: PC_PDB_2019 0x140b64c80
// unsigned int ModManagerPluginUtility::GetNumberOfModsInDataFolder() (Game/Interface/Menus/MainMenu_ModManager.cpp):
// counts the loaded files that are neither DLC masters nor Creation Club files, minus the game master.

// src: PC_PDB_2019 (TESFile, reduced)
class TESFile
{
public:
    char unk00[0x70];
    char cFileName[260];   // 70
};

// src: PC_PDB_2019 (TESDataHandler, reduced)
class TESDataHandler
{
public:
    char unk000[0xfb0];
    BSSimpleList<TESFile*> listFiles;   // fb0
};

extern TESDataHandler* DAT_1458cf080;   // TESDataHandler::pinstanceS

// src: PC_PDB_2019 (BSGameDataSystemUtility)
class BSGameDataSystemUtility
{
public:
    static bool IsDLCMasterOrCCFile(const char* apFileName);
};

// src: PC_PDB_2019 (ModManagerPluginUtility)
class ModManagerPluginUtility
{
public:
    static unsigned int GetNumberOfModsInDataFolder();
};

unsigned int ModManagerPluginUtility::GetNumberOfModsInDataFolder()
{
    unsigned int count = 0;
    for (BSSimpleList<TESFile*>* node = &DAT_1458cf080->listFiles; node; node = node->m_pkNext) {
        if (!node->m_pkNext && !node->m_item)
            break;
        if (!BSGameDataSystemUtility::IsDLCMasterOrCCFile(node->m_item->cFileName))
            ++count;
    }
    if (count)
        --count;
    return count;
}
}   // namespace f4m_140b64c80

// @f4 0x140b64ce0
// ModManager::CanInstallPlugin   mainmenu_modmanager.cpp:516
namespace f4m_140b64cf0 {
// src: modding community
class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    bool operator==(const BSFixedString& arString) const { return pString == arString.pString; }

    const char* pString;
};

// src: PC_PDB_2019 (layout: listMasters at +0x338)
class TESFile {
public:
    bool HasAllMasters() const;

    char unk000[0x338];
    BSSimpleList<char*> listMasters;
};

// The names of the plugins already installed (a BSTArray<BSFixedString>: data, then the count at +0x10).
extern BSFixedString* ModManager_BlacklistedPluginFiles;
extern uint32_t DAT_145a67ba8;

inline int FindInstalledPlugin(const BSFixedString& arName) {
    int index = -1;
    for (uint32_t i = 0; i < DAT_145a67ba8 && index == -1; ++i) {
        if (ModManager_BlacklistedPluginFiles[i] == arName)
            index = i;
    }
    return index;
}

namespace ModManager {

// A plugin can be installed when all its masters are present and none of them is already installed.
// src: PC_PDB_2019 0x140b64cf0
bool CanInstallPlugin(TESFile* apPluginFile) {
    if (!apPluginFile || !apPluginFile->HasAllMasters())
        return false;
    BSSimpleList<char*>* pNode = &apPluginFile->listMasters;
    if (pNode) {
        while (pNode->m_pkNext || pNode->m_item) {
            if (FindInstalledPlugin(BSFixedString(pNode->m_item)) != -1)
                return false;
            pNode = pNode->m_pkNext;
            if (!pNode)
                break;
        }
        return true;
    }
    return true;
}

}
}   // namespace f4m_140b64cf0

// @f4 0x140b64db0
// ModManager::StartInitModManager   mainmenu_modmanager.cpp:1103
namespace f4m_140b64dc0 {
class Unknown140b64dc0Value;

// The interface a managed value calls to hold or release its data.
class Unknown140b64dc0ObjectInterface {
public:
    void Value_ObjectInterface_ObjectAddRef(Unknown140b64dc0Value* value, void* data);
    void Value_ObjectInterface_ObjectRelease(Unknown140b64dc0Value* value, void* data);
};

// A user-interface value: an interface, a type whose bit 6 marks managed data, the data and one more field.
class Unknown140b64dc0Value {
public:
    bool IsManaged() const
    {
        return ((type >> 6) & 1) != 0;
    }

    Unknown140b64dc0Value& operator=(const Unknown140b64dc0Value& other)
    {
        if (this != &other) {
            if (IsManaged()) {
                objectInterface->Value_ObjectInterface_ObjectRelease(this, data);
                objectInterface = nullptr;
            }
            type = other.type;
            data = other.data;
            unk18 = other.unk18;
            if (other.IsManaged()) {
                objectInterface = other.objectInterface;
                objectInterface->Value_ObjectInterface_ObjectAddRef(this, data);
            }
        }
        return *this;
    }

    Unknown140b64dc0ObjectInterface* objectInterface;
    uint32_t type;
    void* data;
    uint64_t unk18;
};

struct Unknown145a679f0 {
    uint64_t unk00;
    uint16_t unk08;
    bool unk0A;
};

extern Unknown145a679f0* DAT_145a679f0;
void BSPlatform_BSBethesdaPlatform_SubmitBizIntClientTrackingEvent(Unknown145a679f0* object, uint32_t mode);
void BSPlatform_BSBethesdaPlatform_Initialize(Unknown145a679f0* object, void* unknown1, void* unknown2);

extern Unknown140b64dc0Value ModManager_ManagerObj;
extern Unknown140b64dc0Value ModManager_LoginObj;
extern Unknown140b64dc0Value ModManager_LibraryPluginArray;
extern uint32_t ModManager_ModDataInitState;
extern uint32_t ModManager_QueuedActions;

void ModManager_ShowSpinnerText(const char* text);

// Stores the three values, clears the counter and starts with the initializing text.
void ModManager_StartInitModManager(const Unknown140b64dc0Value& first, const Unknown140b64dc0Value& second, const Unknown140b64dc0Value& third)
{
    BSPlatform_BSBethesdaPlatform_SubmitBizIntClientTrackingEvent(DAT_145a679f0, 2);
    if (!DAT_145a679f0->unk0A) {
        BSPlatform_BSBethesdaPlatform_Initialize(DAT_145a679f0, nullptr, nullptr);
    }
    ModManager_ManagerObj = first;
    ModManager_LoginObj = second;
    ModManager_LibraryPluginArray = third;
    ModManager_ModDataInitState = 0;
    ModManager_ShowSpinnerText("$Initializing...");
    ModManager_QueuedActions |= 1;
}
}   // namespace f4m_140b64dc0

// @f4 0x140b65720
// ModManager::onLoginSuccess   mainmenu_modmanager.cpp:1281
namespace f4m_140b65730 {

extern uint32_t ModManager_QueuedActions;

void ModManager_ShowSpinnerText(const char*);

void ModManager_onLoginSuccess()
{
    ModManager_ShowSpinnerText("$Waiting for data...");
    ModManager_QueuedActions |= 2;
}
}   // namespace f4m_140b65730

// @f4 0x140b65b30
// ModManager::onInitEULAAccepted   mainmenu_modmanager.cpp:1330
namespace f4m_140b65b40 {

extern uint32_t ModManager_QueuedActions;

void ModManager_ShowSpinnerText(const char*);

void ModManager_onInitEULAAccepted()
{
    ModManager_ShowSpinnerText("$Waiting for data...");
    ModManager_QueuedActions |= 2;
}
}   // namespace f4m_140b65b40

// @f4 0x140b67a10
// ModManager::InitModsStagingFolders   mainmenu_modmanager.cpp:1083
namespace f4m_140b67a20 {
class BSString;

// Fixed-size text buffer that formats into itself.
struct PathString_140b67a20 {
	char buffer[0x104];
	char* data;
	uint16_t size;
	uint16_t capacity;

	PathString_140b67a20() : data(0), size(0), capacity(0) {}

	void BSStringT_SPrintF(const char* format, ...) throw();

	const char* c_str() const { return data ? data : ""; }
};

struct DataSystem_140b67a20 {
	uint8_t unk000[0x44c];
	char dataPath[0x104]; // 44c
};

DataSystem_140b67a20* BSGameDataSystemUtility_QInstance() throw();
void BSSystemDir_MakeDir(const char* path);
void BSStringT_SPrintF_2(BSString* string, const char* format, ...);

extern const char* DAT_14377fe48;
extern BSString ModManager_strCKMDownloadFolder;

void ModManager_InitModsStagingFolders()
{
	const char* prefix = DAT_14377fe48;
	PathString_140b67a20 path;
	path.BSStringT_SPrintF("%s%s", BSGameDataSystemUtility_QInstance()->dataPath, prefix);
	BSSystemDir_MakeDir(path.c_str());
	path.BSStringT_SPrintF("%sdata", BSGameDataSystemUtility_QInstance()->dataPath);
	BSSystemDir_MakeDir(path.c_str());
	prefix = DAT_14377fe48;
	BSStringT_SPrintF_2(&ModManager_strCKMDownloadFolder, "%s%s/", BSGameDataSystemUtility_QInstance()->dataPath, prefix);
}
}   // namespace f4m_140b67a20

// @f4 0x140b67ae0
// ModManager::StringStringBnetCallbackFn   mainmenu_modmanager.cpp:819
#pragma push_macro("SF_INLINE")
namespace f4m_140b67af0 {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform




// The engine's reader-writer lock.  src: PC_PDB_2019 (class name)
class BSReadWriteLock {
public:
    // src: PC_PDB_2019 (bound names)
    void LockForRead();
    void UnlockRead();
    uint32_t threadID;
    volatile int lockValue;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
};

class DynamicMemoryManagementPol;
// The engine's string.  src: PC_PDB_2019 (class name)
template <class C, int N, class Policy>
class BSStringT {
public:
    BSStringT& operator=(const C* string)
    {
        Set(string, 0);
        return *this;
    }
    // src: PC_PDB_2019 (bound name)
    bool Set(const C* string, size_t length);
    C* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {};
}

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // What a pending request was for.  src: PC_PDB_2019 (enum name)
    enum ASYNC_REQUEST_TYPE {};

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct AsyncModRequest {
        virtual ~AsyncModRequest();
        uint64_t handle;
        ASYNC_REQUEST_TYPE type;
        BSPlatform::BNetResult result;
        const char* contentId;
    };

    // A request whose answer is two strings.  src: reasoned (the strings at +0x20 and +0x30)
    struct StringStringRequest : AsyncModRequest {
        BSString first;    // +20
        BSString second;   // +30
    };

    // The pending requests and their lock.  src: reasoned
    extern BSTArray<AsyncModRequest*> ModManager_AsyncRequestLog;
    extern BSReadWriteLock ModManager_AsyncLogLock;

    // src: PC_PDB_2019 (bound name)
    void StringStringBnetCallbackFn(BSPlatform::BNetResult aeResult, uint64_t aRequestID, const char* apString1, const char* apString2);
}

// Stores Bethesda.net's answer of two strings in the pending request it belongs to.  src: PC_PDB_2019 0x140b67af0
void ModManager::StringStringBnetCallbackFn(BSPlatform::BNetResult aeResult, uint64_t aRequestID, const char* apString1, const char* apString2)
{
    ModManager_AsyncLogLock.LockForRead();
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < ModManager_AsyncRequestLog.size; ++i) {
        if (index != (uint32_t)-1) {
            break;
        }
        if (ModManager_AsyncRequestLog[i]->handle == aRequestID) {
            index = i;
        }
    }
    if (index != (uint32_t)-1) {
        StringStringRequest* request = static_cast<StringStringRequest*>(ModManager_AsyncRequestLog[index]);
        request->result = aeResult;
        request->first = apString1;
        request->second = apString2;
    }
    ModManager_AsyncLogLock.UnlockRead();
}
}   // namespace f4m_140b67af0
#pragma pop_macro("SF_INLINE")

// @f4 0x140b69ec0
// ModManager::InstallMod   mainmenu_modmanager.cpp:3589
namespace f4m_140b69ed0 {

extern void* ModManager_ManagerObj;
extern uint32_t DAT_145a67a48;
extern void* DAT_145a67a50;

uint8_t ModManager_InstallMod_NoUpdate(void*);
void ModManager_SetLoadedPlugins(bool);
void Value_ObjectInterface_Invoke(void*, void*, int, const char*, void*, int64_t, bool);

void ModManager_InstallMod(void* object)
{
    if (ModManager_InstallMod_NoUpdate(object) != 0) {
        Value_ObjectInterface_Invoke(ModManager_ManagerObj, DAT_145a67a50, 0, "onDataObjectChange", object, 1, (DAT_145a67a48 & 143) == 10);
        ModManager_SetLoadedPlugins(true);
    }
}
}   // namespace f4m_140b69ed0

// @f4 0x140b6a370
// ModManager::UninstallMod   mainmenu_modmanager.cpp:3631
namespace f4m_140b6a380 {
extern void* ModManager_ManagerObj;
extern uint32_t DAT_145a67a48;
extern void* DAT_145a67a50;

void ModManager_UninstallMod_NoUpdate(void*);
void ModManager_SetLoadedPlugins(bool);
void Value_ObjectInterface_Invoke(void*, void*, int, const char*, void*, uint64_t, bool);

void ModManager_UninstallMod(void* object)
{
    ModManager_UninstallMod_NoUpdate(object);
    Value_ObjectInterface_Invoke(ModManager_ManagerObj, DAT_145a67a50, 0, "onDataObjectChange", object, 1, (DAT_145a67a48 & 143) == 10);
    ModManager_SetLoadedPlugins(true);
}
}   // namespace f4m_140b6a380

// @f4 0x140b6a670
// ModManager::UninstallMod_NonBNet   mainmenu_modmanager.cpp:3655
namespace f4m_140b6a680 {
// A loaded value: the tag word at +8 carries the pointer/reference bit 0x40,
// the payload is at +0x10.  src: reasoned name
struct LoadedValue {
    void* object;    // +0x00
    uint32_t type;   // +0x08
    char pad0c[4];   // +0x0c
    void* payload;   // +0x10
    void* extra;     // +0x18
};

// The object whose loaded state is being refreshed.  src: reasoned name
struct Holder {
    void* resource;   // +0x00
    uint32_t flags;   // +0x08
    char pad0c[4];    // +0x0c
    void* argument;   // +0x10
};

// The manager that owns the named-entry table used by the string lookup.
// src: reasoned name
struct AssetManager {
    char pad00[0xfb0];
    void* entries;  // +0xfb0
};

extern "C" AssetManager* DAT_1458cf080;

extern "C" void Value_ObjectInterface_GetMember(void* resource, void* argument, const char* name,
                              LoadedValue* value, bool flag);
extern "C" void* TESDataHandler_GetListFile(AssetManager* manager, const char* name);
extern "C" void TESFile_SetChecked(void* entry, bool flag);
extern "C" void ModManager_SetLoadedPlugins(bool flag);
extern "C" void Value_ObjectInterface_ObjectRelease(void* object, LoadedValue* value, void* payload);

// Loads the named value for the holder, clears the matching table entry and
// releases the temporary value.  src: reasoned name
extern "C" void ModManager_UninstallMod_NonBNet(Holder* self)
{
    LoadedValue value;
    value.object = NULL;
    value.type = 0;

    bool flag = (self->flags & 0x8f) == 0xa;
    Value_ObjectInterface_GetMember(self->resource, self->argument, "filename", &value, flag);

    unsigned char indirect = (unsigned char)(value.type >> 6);
    const char* name;
    if ((indirect & 1) != 0)
        name = *(const char**)value.payload;
    else
        name = (const char*)value.payload;

    void* entry = TESDataHandler_GetListFile(DAT_1458cf080, name);
    if (entry != NULL)
        TESFile_SetChecked(entry, false);

    ModManager_SetLoadedPlugins(true);

    indirect = (unsigned char)(value.type >> 6);
    if ((indirect & 1) != 0)
        Value_ObjectInterface_ObjectRelease(value.object, &value, value.payload);
}
}   // namespace f4m_140b6a680

// @f4 0x140b6a710
// ModManager::SearchForMods   mainmenu_modmanager.cpp:2191
namespace f4m_140b6a720 {
struct TextStorage
{
    char* pString; // +0x0
    uint32_t lenMax; // +0x8
    uint32_t padC; // +0xc
};

struct CategoriesStorage
{
    void* data; // +0x0
    uint32_t capacity; // +0x8
    uint32_t padC; // +0xc
    uint32_t size; // +0x10
    uint32_t pad14; // +0x14
};

struct SearchParamsStorage
{
    int iPage; // +0x0
    int iCount; // +0x4
    int searchOrder; // +0x8
    uint32_t padC; // +0xc
    TextStorage sSearchText; // +0x10
    TextStorage sSearchAuthor; // +0x20
    CategoriesStorage Categories; // +0x30
};

struct ValueStorage
{
    void* pObject; // +0x0
    int type; // +0x8
    uint32_t padC; // +0xc
    uint64_t mValue; // +0x10
    uint64_t dataAux; // +0x18
};

struct FuncStorage
{
    volatile char* pString; // +0x0
    uint32_t lenMax; // +0x8
    uint32_t padC; // +0xc
    void* unused10; // +0x10
    void* funcPtr; // +0x18
};

struct AsyncRequest
{
    uint8_t pad0[0x20];
    int32_t field20; // +0x20
};

struct MovieHolder
{
    void* pad0; // +0x0
    volatile void* movie; // +0x8
};

extern int DAT_1438add90;
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern unsigned char ModManager_AsyncLogLock[];
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_142d20da8[];
extern void* DAT_145a679f0;
extern void* ModManager_ModsCategoryArray;
extern void* DAT_145a67ab0;
extern MovieHolder* volatile ModManager_ManagerObj;

void BSReadWriteLock_LockForWrite(void*);
void BSTArrayHeapAllocator_ctor(void*);
void BSTArrayBase_ctor(void*);
void BSStringT_Set(void*, void*, int);
int BSStringT_SPrintF_2(void*, const char*, ...);
void UIUtils_CreateManagedString(void*, void*, const char*);
bool Value_ObjectInterface_GetElement(void*, void*, unsigned int, void*);
void Value_ObjectInterface_SetMember(void*, uint64_t, const char*, void*, bool) throw();
extern "C" void* op_new(int);
void* ModManager_CategorySearchRequest_ctor(void*, int, uint64_t, const char*);
void ModManager_AddAsyncRequest_NoCreate(AsyncRequest*);
void ModManager_SearchContentCallbackFn();
uint64_t BSPlatform_BSBethesdaPlatform_SearchContentAsync(void*, void*, void*);
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void* Value_ObjectInterface_ObjectRelease(void*, void*, void*);
void* BSTArray_dtor(void*);
void BSReadWriteLock_UnlockWrite(void*);

static inline void FreeMemoryBlock(void* ptr)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

static inline void DestroyValue(ValueStorage* value)
{
    if ((((uint8_t)((unsigned int)value->type >> 6)) & 1) != 0)
    {
        Value_ObjectInterface_ObjectRelease(value->pObject, value, (void*)value->mValue);
        value->pObject = 0;
    }
    value->type = 0;
}

void ModManager_SearchForMods(const char* astrSearchText)
{
    BSReadWriteLock_LockForWrite(ModManager_AsyncLogLock);
    SearchParamsStorage searchParams;
    searchParams.iPage = 1;
    searchParams.iCount = 500;
    searchParams.searchOrder = 0;
    searchParams.sSearchText.pString = 0;
    searchParams.sSearchText.lenMax = 0;
    searchParams.sSearchAuthor.pString = 0;
    searchParams.sSearchAuthor.lenMax = 0;
    BSTArrayHeapAllocator_ctor(&searchParams.Categories);
    BSTArrayBase_ctor((uint8_t*)&searchParams.Categories + 0x10);
    searchParams.iPage = 1;
    searchParams.iCount = DAT_1438add90 > 0 ? DAT_1438add90 : 1;
    BSStringT_Set(&searchParams.sSearchText, (void*)astrSearchText, 0);

    ValueStorage categoryObj;
    ValueStorage categoryTitle;
    FuncStorage strCategoryTitle;
    categoryObj.pObject = 0;
    categoryObj.type = 0;
    categoryTitle.pObject = 0;
    categoryTitle.type = 0;
    strCategoryTitle.pString = 0;
    strCategoryTitle.lenMax = 0;
    BSStringT_SPrintF_2(&strCategoryTitle, "$$ResultsFor '%s'", astrSearchText);
    MovieHolder* holder = (&ModManager_ManagerObj)[0];
    void* strPtr = (void*)strCategoryTitle.pString;
    void* movie = (void*)(&holder->movie)[0];
    UIUtils_CreateManagedString(movie, &categoryTitle, strPtr != 0 ? (const char*)strPtr : (const char*)DAT_142c4bb83);
    Value_ObjectInterface_GetElement(ModManager_ModsCategoryArray, DAT_145a67ab0, 1, &categoryObj);
    Value_ObjectInterface_SetMember(categoryObj.pObject, categoryObj.mValue, "text", &categoryTitle, (categoryObj.type & 0x8f) == 10);

    strCategoryTitle.pString = (char*)DAT_142d20da8;
    *(void**)&strCategoryTitle.lenMax = (void*)&ModManager_SearchContentCallbackFn;
    strCategoryTitle.funcPtr = &strCategoryTitle;
    uint64_t requestId = BSPlatform_BSBethesdaPlatform_SearchContentAsync(DAT_145a679f0, &searchParams, &strCategoryTitle);
    AsyncRequest* pRequest;
    if (requestId == (uint64_t)-1)
    {
        pRequest = 0;
    }
    else
    {
        void* mem = op_new(0x40);
        if (mem != 0)
        {
            pRequest = (AsyncRequest*)ModManager_CategorySearchRequest_ctor(mem, 15, requestId, 0);
        }
        else
        {
            pRequest = 0;
        }
        ModManager_AddAsyncRequest_NoCreate(pRequest);
    }
    pRequest->field20 = 1;

    if (strPtr != 0)
    {
        FreeMemoryBlock(strPtr);
    }
    DestroyValue(&categoryTitle);
    DestroyValue(&categoryObj);
    BSTArray_dtor(&searchParams.Categories);
    if (searchParams.sSearchAuthor.pString != 0)
    {
        FreeMemoryBlock(searchParams.sSearchAuthor.pString);
        searchParams.sSearchAuthor.pString = 0;
    }
    if (searchParams.sSearchText.pString != 0)
    {
        FreeMemoryBlock(searchParams.sSearchText.pString);
        searchParams.sSearchText.pString = 0;
    }
    BSReadWriteLock_UnlockWrite(ModManager_AsyncLogLock);
}
}   // namespace f4m_140b6a720

// @f4 0x140b6af50
// ModManager::DoDeleteModFromLibrary   mainmenu_modmanager.cpp:3792
namespace f4m_140b6af60 {
// Handles the "uninstall" request for a downloaded creation: when the creation is
// still listed it is handed to the mod service, otherwise its archive folder is
// searched for the plugin, the plugin and its archives are removed and the load
// order is refreshed.

struct Movie;
struct MovieValue;
struct ObjectInterface { void* methods; Movie* movie; };
bool Value_ObjectInterface_GetMember(ObjectInterface*, void*, const char*, MovieValue*, bool);
void Value_ObjectInterface_ObjectRelease(ObjectInterface*, MovieValue*, void*);

struct MovieValue {
    ObjectInterface* objectInterface;
    enum ValueType { Undefined, DisplayObject = 10, Mask = 0x8f };
    ValueType type;
    union {
        const char* string;
        const char** managedString;
        void* object;
    } data;
    void* movieState;

    MovieValue() : objectInterface(0), type(Undefined) {}
    bool IsManaged() const { return (static_cast<uint8_t>(static_cast<uint32_t>(type) >> 6) & 1) != 0; }
    const char* String() const { return IsManaged() ? *data.managedString : data.string; }
    bool Get(const char* member, MovieValue& result) const {
        return Value_ObjectInterface_GetMember(objectInterface, data.object, member, &result, (type & Mask) == DisplayObject);
    }
    void Clear() {
        if (IsManaged()) {
            Value_ObjectInterface_ObjectRelease(objectInterface, this, data.object);
            objectInterface = 0;
        }
        type = Undefined;
    }
};

class FixedStringBuffer260 {
public:
    char inlineBuffer[260];
    char* text;
    uint16_t length;
    uint16_t capacity;
    FixedStringBuffer260() : text(0), length(0), capacity(0) {}
    const char* Get() const { return text ? text : ""; }
    void Release() { text = 0; }
};
int FormatFixedString260(FixedStringBuffer260*, const char*, ...);
int FormatTextBuffer(char*, size_t, const char*, ...);

struct FileFinder {
    char pattern[260];
    void* handle;
    uint32_t attributes;
    uint32_t creationTime[2];
    uint32_t accessTime[2];
    uint32_t writeTime[2];
    uint32_t sizeHigh;
    uint32_t sizeLow;
    uint32_t reserved[2];
    char name[260];
    char alternateName[14];
    uint32_t entryCount;
    int32_t status;
    void* owner;
};
void BSSystemDir_ctor(FileFinder*, const char*);
int BSSystemDir_NextEntry(FileFinder*, bool*);
void BSSystemDir_dtor(FileFinder*);

struct SearchContext {
    char* pluginName;
    bool* found;
    MovieValue* filename;
    FixedStringBuffer260* folder;
};
int lambda_9caea990_op_call(SearchContext*, const char*);

struct UserPaths {
    char settings[0x44c];
    char documents[260];
};
UserPaths* BSGameDataSystemUtility_QInstance();
inline const char* Documents() { return BSGameDataSystemUtility_QInstance()->documents; }

struct BSFixedString { const char* data; };
void BSFixedString_ctor(BSFixedString*, const char*);
void BSFixedString_op_shift_left(BSFixedString*, const char*);
void BSFixedString_dtor(BSFixedString*);

struct DataHandler;
struct ModFile;
extern DataHandler* DAT_1458cf080;
ModFile* TESDataHandler_GetListFile(DataHandler*, const char*);
void TESFile_SetChecked(ModFile*, bool);
void TESFile_CloseTES(ModFile*, bool);
void TESDataHandler_RemoveListFile(DataHandler*, ModFile*);
void TESDataHandler_CloseRegisteredArchive(DataHandler*, BSFixedString*);

struct ModService;
extern ModService* DAT_145a679f0;
bool BSPlatform_BSBethesdaPlatform_IsLoggedIn(ModService*, bool);

extern bool ModManager_ChangedPluginOrder;
extern MovieValue ModManager_ModsDataMap;
extern MovieValue ModManager_BlacklistedMods;
extern const char* DAT_14377fe48;
extern const char* const TESDataHandler_pMainArchiveSuffixC[2];

void ModManager_DoDeleteMod(MovieValue*);
void ModManagerPluginUtility_DeleteFilesUsingManifest(const char*);
void BSSystemFile_DeleteFileA(const char*);
void FilePathUtilities_SplitExt(const char*, FixedStringBuffer260*, FixedStringBuffer260*);
void ModManager_FixModDependencies();
void ModManager_SetLoadedPlugins(bool);

void ModManager_DoDeleteModFromLibrary(MovieValue* args) {
    ModManager_ChangedPluginOrder = true;
    MovieValue dataObj;
    MovieValue contentId;
    MovieValue entry;
    if (args->Get("dataObj", dataObj) && dataObj.Get("contentId", contentId) &&
        (ModManager_ModsDataMap.Get(contentId.String(), entry) || ModManager_BlacklistedMods.Get(contentId.String(), entry)) &&
        BSPlatform_BSBethesdaPlatform_IsLoggedIn(DAT_145a679f0, true)) {
        ModManager_DoDeleteMod(&entry);
    } else {
        MovieValue filename;
        FixedStringBuffer260 folder;
        bool found = false;
        char pluginName[260];
        memset(pluginName, 0, sizeof(pluginName));
        args->Get("filename", filename);
        const char* modsFolder = DAT_14377fe48;
        FixedStringBuffer260 path;
        FormatFixedString260(&path, "%s%s", BSGameDataSystemUtility_QInstance()->documents, modsFolder);

        {
        SearchContext context = { pluginName, &found, &filename, &folder };
        const char* directory = path.Get();
        int result = 1;
        FileFinder finder;
        BSSystemDir_ctor(&finder, directory);
        if (finder.status == 0) {
            bool done = false;
            while (result == 1 && !done && finder.status == 0) {
                if (BSSystemDir_NextEntry(&finder, &done) == 0 && !done && (finder.attributes & 0x2a0)) {
                    char entryPath[260];
                    FormatTextBuffer(entryPath, sizeof(entryPath), "%s/%s", directory, finder.name);
                    result = lambda_9caea990_op_call(&context, entryPath);
                }
            }
        }
        BSSystemDir_dtor(&finder);
        }

        if (found) {
            ModManagerPluginUtility_DeleteFilesUsingManifest(folder.Get());
            BSSystemFile_DeleteFileA(folder.Get());
        } else {
            ModFile* file = TESDataHandler_GetListFile(DAT_1458cf080, filename.String());
            if (file) {
                TESFile_SetChecked(file, false);
                TESFile_CloseTES(file, true);
                TESDataHandler_RemoveListFile(DAT_1458cf080, file);
            }
            ModManager_FixModDependencies();
            FormatFixedString260(&path, "%sdata/%s", BSGameDataSystemUtility_QInstance()->documents, filename.String());
            BSSystemFile_DeleteFileA(path.Get());

            FixedStringBuffer260 baseName;
            FixedStringBuffer260 extension;
            FilePathUtilities_SplitExt(filename.String(), &baseName, &extension);
            FixedStringBuffer260 archiveName;
            FormatFixedString260(&archiveName, "%s%s", baseName.Get(), TESDataHandler_pMainArchiveSuffixC[0]);
            BSFixedString archive;
            BSFixedString_ctor(&archive, archiveName.Get());
            TESDataHandler_CloseRegisteredArchive(DAT_1458cf080, &archive);
            FormatFixedString260(&archiveName, "%s%s", baseName.Get(), TESDataHandler_pMainArchiveSuffixC[1]);
            BSFixedString_op_shift_left(&archive, archiveName.Get());
            TESDataHandler_CloseRegisteredArchive(DAT_1458cf080, &archive);
            FormatFixedString260(&path, "%sdata/%s%s", Documents(), baseName.Get(), TESDataHandler_pMainArchiveSuffixC[0]);
            BSSystemFile_DeleteFileA(path.Get());
            FormatFixedString260(&path, "%sdata/%s%s", Documents(), baseName.Get(), TESDataHandler_pMainArchiveSuffixC[1]);
            BSSystemFile_DeleteFileA(path.Get());
            BSFixedString_dtor(&archive);
        }
        ModManager_SetLoadedPlugins(true);
        path.Release();
        folder.Release();
        filename.Clear();
    }
    entry.Clear();
    contentId.Clear();
    dataObj.Clear();
}
}   // namespace f4m_140b6af60

// @f4 0x140b6be50
// ModManager::EnterEulaScreen   mainmenu_modmanager.cpp:2266
#pragma push_macro("EulaArray_140b6be60")
#pragma push_macro("ObjectInterface_140b6be60")
#pragma push_macro("Value_140b6be60")
namespace f4m_140b6be60 {
// addr: 0x140b6be60
// src: RTTI, PC_PDB_2019 0x140b6be60

#define Value_140b6be60 Value
#define ObjectInterface_140b6be60 ObjectInterface
#define EulaArray_140b6be60 EulaArray

namespace Scaleform {
namespace GFx {
class Value_140b6be60 {
public:
    class ObjectInterface_140b6be60 {
    public:
        bool Invoke(void* data, Value_140b6be60* result, const char* name, const Value_140b6be60* args, size_t argCount, bool isDisplayObject);
    };

    bool IsDisplayObject() const { return (Type & 0x8f) == 10; }
    bool Invoke(const char* name) { return pObjectInterface->Invoke(pData, 0, name, 0, 0, IsDisplayObject()); }

    ObjectInterface_140b6be60* pObjectInterface;
    uint32_t Type;
    void* pData;
};
}
}

// BSTArrayBase::SetAllocSize
bool BSTArrayBase_SetAllocSize(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

extern uint32_t DAT_145a67b10;
extern Scaleform::GFx::Value_140b6be60 ModManager_LoginObj;

struct EulaArray_140b6be60 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    void AddZeros(uint32_t n)
    {
        uint32_t newSize = base.size + n;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        if (BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newSize, 1)) {
            char* text = static_cast<char*>(alloc.data) + base.size;
            for (uint32_t i = 0; i < n; ++i)
                new (&text[i]) char();
            base.size += n;
        }
    }
};
extern EulaArray_140b6be60 ModManager_DocsAcceptedA;

namespace ModManager {
void ModManager_EnterEulaScreen();
}

void ModManager::ModManager_EnterEulaScreen()
{
    if (ModManager_DocsAcceptedA.alloc.data) {
        ModManager_DocsAcceptedA.alloc.Deallocate();
        ModManager_DocsAcceptedA.base.size = 0;
    }
    ModManager_DocsAcceptedA.AddZeros(DAT_145a67b10);
    ModManager_LoginObj.Invoke("onEULAPopulated");
}
}   // namespace f4m_140b6be60
#pragma pop_macro("EulaArray_140b6be60")
#pragma pop_macro("ObjectInterface_140b6be60")
#pragma pop_macro("Value_140b6be60")

// @f4 0x140b6cf90
// ModManager::IsPluginBlacklisted   mainmenu_modmanager.cpp:1768
namespace f4m_140b6cfa0 {
const char* BSFixedString_QString(void* name);

extern void** ModManager_BlacklistedPluginFiles;
extern uint32_t DAT_145a67ba8;
struct Range {
    void** last;
    void** first;
    Range(void** data, uint32_t size) : last(0), first(size == 0 ? 0 : data)
    {
        if (size)
            last = data + size;
    }
};

bool ModManager_IsPluginBlacklisted(const char* name)
{
    Range r(ModManager_BlacklistedPluginFiles, DAT_145a67ba8);
    void** it = r.first;
    bool found = false;
    for (; it != r.last; ++it) {
        found = strcmp(BSFixedString_QString(it), name) == 0;
        if (found)
            break;
    }
    return found;
}
}   // namespace f4m_140b6cfa0

// @f4 0x140b6d8f0
// ModManager::OnDisplayImage   mainmenu_modmanager.cpp:4141
namespace f4m_140b6d900 {
struct MovieValue_140b6d900 {
    void* objectInterface; 
    uint32_t type;         
    union {
        bool boolean;
        const char* string;
    } data;                
};

struct MenuState_140b6d900 {
    void* movie;           
    uint32_t flags;        
    uint32_t unk0c;
    void* root;            
};

struct TextureEntry_140b6d900 {
    uint8_t unk00[0x18];
    uint32_t unk18;        
    uint32_t unk1c;
    uint32_t id;           
};

extern int ModManager_DownloadedTextureData_AgeCounter_S;

void Value_ObjectInterface_GetMember(void* movie, void* root, const char* name, MovieValue_140b6d900* value, bool isDisplayObject);
void Value_ObjectInterface_ObjectRelease(void* objectInterface, MovieValue_140b6d900* value, const char* data);
TextureEntry_140b6d900* ModManager_GetDownloadedTexture(const char* name);

void ModManager_OnDisplayImage(MenuState_140b6d900* menu)
{
    MovieValue_140b6d900 value;
    value.objectInterface = 0;
    value.type = 0;
    Value_ObjectInterface_GetMember(menu->movie, menu->root, "imageTextureName", &value, (menu->flags & 0x8F) == 0xA);

    if ((value.type & 0x8F) == 6)
    {
        const char* name;
        if ((uint8_t)(value.type >> 6) & 1)
            name = *(const char**)value.data.string;
        else
            name = value.data.string;

        TextureEntry_140b6d900* entry = ModManager_GetDownloadedTexture(name);
        if (entry != 0)
        {
            entry->unk18 = 0;
            entry->id = ModManager_DownloadedTextureData_AgeCounter_S;
            ++ModManager_DownloadedTextureData_AgeCounter_S;
        }
    }

    if ((uint8_t)(value.type >> 6) & 1)
        Value_ObjectInterface_ObjectRelease(value.objectInterface, &value, value.data.string);
}
}   // namespace f4m_140b6d900

// @f4 0x140b6d9a0
// ModManager::GetFreeDownloadedTexture   mainmenu_modmanager.cpp:4157
namespace f4m_140b6d9b0 {
struct Slot_140b6d9b0
{
    char pad00[0x18];
    int state;              // 0x18
    int pad1c;
    uint32_t priority;      // 0x20
    uint32_t pad24;
};

extern Slot_140b6d9b0* ModManager_DownloadedTexturesA;

Slot_140b6d9b0* ModManager_DownloadedTextureData_GetBestDataToUse(Slot_140b6d9b0* previous, Slot_140b6d9b0* candidate);
void ModManager_DownloadedTextureData_FreeTexture(Slot_140b6d9b0* slot);

Slot_140b6d9b0* ModManager_GetFreeDownloadedTexture()
{
    Slot_140b6d9b0* slots = ModManager_DownloadedTexturesA;
    Slot_140b6d9b0* found = 0;
    uint32_t best = 0;
    for (uint32_t i = 0; i < 0x7d; ++i)
    {
        found = ModManager_DownloadedTextureData_GetBestDataToUse(found, &slots[i]);
        if (found && found->state == 3)
            break;
        if (slots[best].state == 2 && slots[best].priority > slots[i].priority)
            best = i;
    }
    if (!found)
        found = &slots[best];
    if (found)
        ModManager_DownloadedTextureData_FreeTexture(found);
    return found;
}
}   // namespace f4m_140b6d9b0

// @f4 0x140b6da60
// ModManager::GetDownloadedTexture   mainmenu_modmanager.cpp:4193
namespace f4m_140b6da70 {
struct Entry {
    uint8_t data[0x28];
};

extern Entry* ModManager_DownloadedTexturesA;
const char* BSScaleformExternalTexture_GetTextureName(Entry* entry);
extern "C" __declspec(dllimport) int __stdcall _stricmp(const char* str1, const char* str2);

static inline bool IsEmpty(const char* s)
{
    return !s || !*s;
}

Entry* ModManager_GetDownloadedTexture(const char* str)
{
    Entry* result = nullptr;
    for (uint32_t i = 0; !result && i < 0x7d; ++i) {
        Entry* entry = &ModManager_DownloadedTexturesA[i];
        if ((!IsEmpty(BSScaleformExternalTexture_GetTextureName(entry)) && _stricmp(BSScaleformExternalTexture_GetTextureName(entry), str) == 0) ||
            (IsEmpty(BSScaleformExternalTexture_GetTextureName(entry)) && (!str || !*str)))
        {
            result = &ModManager_DownloadedTexturesA[i];
        }
    }
    return result;
}
}   // namespace f4m_140b6da70

// @f4 0x140b6db20
// ModManager::ProcessPendingImageLoads   mainmenu_modmanager.cpp:4204
namespace f4m_140b6db30 {
class BSReadWriteLock { public: void LockForWrite(); void UnlockWrite(); };
struct ImageReceiver;
struct ImageDownloadRequest { char unk00[0x3c]; int state; };
extern BSTArrayHeapAllocator ModManager_PendingImageLoads;
extern unsigned int DAT_145a67bc8;
extern BSReadWriteLock ModManager_LoadImageLock;
void LoadDownloadedPngTexture(ImageDownloadRequest*, ImageReceiver*);
namespace ModManager
{
class DownloadedTextureData { public: char unk00[0x18]; int unk18; int unk1c; };
DownloadedTextureData* GetFreeDownloadedTexture();
// src: PC_PDB_2019 0x140b6db30
void ModManager_ProcessPendingImageLoads()
{
    ModManager_LoadImageLock.LockForWrite();
    ImageDownloadRequest** data = (ImageDownloadRequest**)ModManager_PendingImageLoads.data;
    ImageDownloadRequest** it = data;
    unsigned int n = DAT_145a67bc8;
    if (n == 0)
        it = 0;
    ImageDownloadRequest** end = 0;
    if (n)
        end = data + n;
    for (; it != end; ++it)
    {
        ImageDownloadRequest* req = *it;
        DownloadedTextureData* tex = GetFreeDownloadedTexture();
        if (tex)
        {
            LoadDownloadedPngTexture(req, (ImageReceiver*)tex);
            ++tex->unk1c;
            tex->unk18 = 1;
            req->state = 2;
        }
        else
            req->state = 3;
    }
    if (ModManager_PendingImageLoads.data)
    {
        ModManager_PendingImageLoads.Deallocate();
        DAT_145a67bc8 = 0;
    }
    ModManager_LoadImageLock.UnlockWrite();
}
}
}   // namespace f4m_140b6db30

// @f4 0x140b6dc00
// ModManager::CleanUpTextureData   mainmenu_modmanager.cpp:4335
namespace f4m_140b6dc10 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

struct CellSlot {
    uint8_t unk00[0x28];
};

void ModManager_DownloadedTextureData_FreeTexture(CellSlot* slot);
void BSScaleformExternalTexture_dtor(CellSlot* slot);

extern CellSlot* ModManager_DownloadedTexturesA;
extern int32_t ModManager_NumFramesBeforeImageRelease;
struct GridFlags {
    bool IsLoaded() const { return ((bits >> 4) & 1) != 0; }

    uint32_t bits;
};

extern GridFlags ModManager_QueuedActions;
extern uint32_t ModManager_DownloadedTextureData_AgeCounter_S;

// Releases one reference to the cell grid; the last one destroys it.
void ModManager_CleanUpTextureData() {
    if (!ModManager_QueuedActions.IsLoaded()) {
        return;
    }
    if (ModManager_NumFramesBeforeImageRelease == 0) {
    ModManager_DownloadedTextureData_AgeCounter_S = 0;
    for (int32_t i = 0; i < 125; ++i) {
        ModManager_DownloadedTextureData_FreeTexture(&ModManager_DownloadedTexturesA[i]);
    }
    CellSlot* slots = ModManager_DownloadedTexturesA;
    if (slots) {
        int64_t* cookie = reinterpret_cast<int64_t*>(slots) - 1;
        int32_t count = static_cast<int32_t>(*cookie);
        CellSlot* slot = slots + count;
        while (--count >= 0) {
            --slot;
            BSScaleformExternalTexture_dtor(slot);
        }
        GetMemoryManager().Deallocate(cookie, false);
    }
    ModManager_QueuedActions.bits &= ~0x10u;
    ModManager_DownloadedTexturesA = 0;
    } else {
        --ModManager_NumFramesBeforeImageRelease;
    }
}
}   // namespace f4m_140b6dc10

// @f4 0x140b6dd00
// ModManager::AttemptToCloseManager   mainmenu_modmanager.cpp:4268
#pragma push_macro("SF_INLINE")
namespace f4m_140b6dd10 {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform




// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // The menu's movie root, its queued actions, and three states of the menu.  src: reasoned
    extern Scaleform::GFx::Value ModManager_ManagerObj;
    extern uint32_t ModManager_QueuedActions;
    extern bool ModManager_ChangedPluginOrder;
    extern bool ModManager_DeletingMod;
    extern bool Main_bGameDataLoaded;

    // src: PC_PDB_2019 (bound names)
    void ShowSpinnerText(const char* text);
    void CloseModManager();
    bool AttemptToCloseManager(Scaleform::GFx::Value& arMenuObj);
}

// Closes the menu, unless it is still waiting for data: then the close is queued for later.
// src: PC_PDB_2019 0x140b6dd10
bool ModManager::AttemptToCloseManager(Scaleform::GFx::Value& arMenuObj)
{
    if ((Main_bGameDataLoaded || !ModManager_ChangedPluginOrder) && !ModManager_DeletingMod) {
        ModManager_ManagerObj.Invoke("BackToLogin", 0, 0, 0);
        arMenuObj.Invoke("onCancelPress", 0, 0, 0);
        CloseModManager();
        return true;
    }
    ShowSpinnerText("$Waiting for data...");
    ModManager_QueuedActions |= 4;
    return false;
}
}   // namespace f4m_140b6dd10
#pragma pop_macro("SF_INLINE")

// @f4 0x140b6e180
// ModManager::DeleteAllMods   mainmenu_modmanager.cpp:3980
namespace f4m_140b6e190 {
struct Result1;

struct Result1
{
	void** pVtable;
	unsigned int u8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern unsigned __int64 DAT_1458d0ae8;
extern char DAT_142c4bb83[];
extern char DAT_142d20aa0[];
extern void* DAT_142d20a90[];
void MemoryManager_UpdateInitState(void*, void*);
void MessageMenuManager_CreateYesNoMessage(unsigned __int64, void*, void*, Result1*, unsigned int, unsigned char, unsigned char);

void ModManager_DeleteAllMods()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x10, 0, false));
	if (r1)
	{
	r1->u8 = 0;
	r1->pVtable = DAT_142d20a90;
	}
	MessageMenuManager_CreateYesNoMessage(DAT_1458d0ae8, DAT_142c4bb83, DAT_142d20aa0, r1, 0x14, 1, 0);
}
}   // namespace f4m_140b6e190

// @f4 0x140b6e460
// ModManager::LoadPNGIntoScaleformTexture   mainmenu_modmanager.cpp:4012
namespace f4m_140b6e470 {
// src: reasoned name from the downloaded image name and encoded payload.
struct ImageDownloadRequest {
    const void* vtable;
    uintptr_t reservedRequestHeader1;
    uintptr_t reservedRequestHeader2;
    uintptr_t reservedRequestHeader3;
    const char* name;
    uintptr_t reservedRequestHeader4;
    unsigned char* data;
    int size;
};

struct ImageReceiver;
struct TextureRenderer;
struct RendererTexture;

// src: reasoned name from the renderer texture stored in this object.
struct LoadedTexture {
    const void* vtable;
    uintptr_t reservedTextureHeader1;
    uintptr_t reservedTextureHeader2;
    uintptr_t reservedTextureHeader3;
    uintptr_t reservedTextureHeader4;
    uintptr_t reservedTextureHeader5;
    uintptr_t reservedTextureHeader6;
    RendererTexture* rendererTexture;
};

// src: reasoned names from the decoder's memory stream and PNG work buffers.
struct ImageCallbacks {
    int (*read)(void*, char*, int);
    void (*skip)(void*, int);
    int (*eof)(void*);
};

struct ImageDecodeContext {
    unsigned int width;
    unsigned int height;
    int inputComponents;
    int outputComponents;
    ImageCallbacks callbacks;
    void* callbackUserData;
    int readFromCallbacks;
    int bufferLength;
    unsigned char callbackBuffer[128];
    const unsigned char* next;
    const unsigned char* end;
    const unsigned char* start;
};

struct PngDecodeState {
    ImageDecodeContext* context;
    unsigned char* compressed;
    unsigned char* expanded;
    unsigned char* pixels;
};

// src: reasoned name from the aligned allocation holding the pixel copy.
typedef unsigned char* AlignedPixelBuffer;

// src: reasoned name from the BSFixedString constructor and destructor.
typedef const char* FixedStringStorage;

// src: RTTI.
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern int stbi_vertically_flip_on_load;
extern const char* stbi_g_failure_reason;
extern const char DAT_142c4bb83[];
extern const char DAT_142d1f038[];
extern TextureRenderer BSGraphics_gRenderer;

int stbi_check_png_header(ImageDecodeContext* context);
int stbi_parse_png_file(PngDecodeState* png, int scan, int requestedComponents);
void MemoryManager_AutoScrapBuffer_ctor(AlignedPixelBuffer* buffer, size_t size, int alignment);
void MemoryManager_AutoScrapBuffer_dtor(AlignedPixelBuffer* buffer);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
FixedStringStorage* BSFixedString_ctor(FixedStringStorage* name, const char* text);
void BSFixedString_dtor(FixedStringStorage* name);
LoadedTexture* NiTexture_CreateEmpty(const FixedStringStorage* name, void* source, bool dynamic);
RendererTexture* BSGraphics_Renderer_CreateTextureFromBuffer(TextureRenderer* renderer, int width, int height, const void* pixels,
                              bool generateMipmaps, bool renderTarget, int mipLevels, int format, bool dynamic);
void BSScaleformExternalTexture_SetTexture(ImageReceiver* receiver, LoadedTexture* texture);
void BSScaleformExternalTexture_QGamebryoTexture(ImageReceiver* receiver);

// src: reasoned name from the decoder's row count and pixel component count.
struct DecodedImageInfo {
    int height;
    int components;
};

// src: reasoned name from decoding an in-memory PNG and passing the texture to the receiver.
void LoadDownloadedPngTexture(ImageDownloadRequest* request, ImageReceiver* receiver) {
    if (!request || !receiver) {
        return;
    }

    int width = 0;
    ImageDecodeContext context;
    const unsigned char* data = request->data;
    context.start = data;
    DecodedImageInfo info;
    info.height = 0;
    info.components = 0;
    context.callbacks.read = nullptr;
    context.readFromCallbacks = 0;
    context.end = data + request->size;
    context.next = data;

    const int isPng = stbi_check_png_header(&context);
    context.next = context.start;
    unsigned char* pixels = nullptr;
    if (isPng) {
        PngDecodeState png;
        png.context = &context;
        unsigned char* unusedPixels;
        if (stbi_parse_png_file(&png, 0, 0)) {
            pixels = png.pixels;
            unusedPixels = nullptr;
            width = png.context->width;
            int& components = info.components;
            components = png.context->outputComponents;
            info.height = png.context->height;
        } else {
            unusedPixels = png.pixels;
        }

        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, unusedPixels, false);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, png.expanded, false);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, png.compressed, false);
    } else {
        stbi_g_failure_reason = DAT_142d1f038;
    }

    const int height = info.height;
    const int components = info.components;

    if (stbi_vertically_flip_on_load && pixels) {
        const int halfHeight = height >> 1;
        for (int row = 0; row < halfHeight; ++row) {
            for (int column = 0; column < width; ++column) {
                for (int channel = 0; channel < components; ++channel) {
                    const ptrdiff_t bottom =
                        ((static_cast<ptrdiff_t>(height) - row - 1) * width + column) * components + channel;
                    const ptrdiff_t top = (static_cast<ptrdiff_t>(row) * width + column) * components + channel;
                    const unsigned char sample = pixels[top];
                    pixels[top] = pixels[bottom];
                    pixels[bottom] = sample;
                }
            }
        }
    }

    const size_t size = components * height * width;
    AlignedPixelBuffer buffer;
    MemoryManager_AutoScrapBuffer_ctor(&buffer, size, 8);
    memcpy_s(buffer, size, pixels, size);

    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, pixels, false);

    LoadedTexture* texture;
    {
        FixedStringStorage name;
        const char* textureName = request->name ? request->name : DAT_142c4bb83;
        texture = NiTexture_CreateEmpty(BSFixedString_ctor(&name, textureName), nullptr, false);
        BSFixedString_dtor(&name);
    }

    const int rgbaComponents = 4;
    const int rgba8UnormFormat = 28;
    if (components == rgbaComponents) {
        texture->rendererTexture =
            BSGraphics_Renderer_CreateTextureFromBuffer(&BSGraphics_gRenderer, width, height, buffer, false, false, 0, rgba8UnormFormat, false);
    }

    BSScaleformExternalTexture_SetTexture(receiver, texture);
    BSScaleformExternalTexture_QGamebryoTexture(receiver);

    void* encodedData = request->data;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, encodedData, false);
    MemoryManager_AutoScrapBuffer_dtor(&buffer);
}
}   // namespace f4m_140b6e470

// @f4 0x140b6e8b0
// ModManager::AddAsyncRequest_NoCreate   mainmenu_modmanager.cpp:741
#pragma push_macro("SF_INLINE")
namespace f4m_140b6e8c0 {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform




// The engine's reader-writer lock.  src: PC_PDB_2019 (class name)
class BSReadWriteLock {
public:
    // src: PC_PDB_2019 (bound names)
    void LockForWrite();
    void UnlockWrite();
    bool IsWritingThread();
    bool IsLocked() const { return (lockValue & 0x0FFFFFFF) != 0; }
    uint32_t threadID;
    volatile int lockValue;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        if (index != (uint32_t)-1) {
            new (&static_cast<T*>(data)[index]) T(item);
        }
        return index;
    }
};

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name)
    struct AsyncModRequest;

    // The pending requests, the requests added while the list is being walked, and their lock.  src: reasoned
    extern BSTArray<AsyncModRequest*> ModManager_AsyncRequestLog;
    extern BSTArray<AsyncModRequest*> ModManager_PendingRequests;
    extern BSReadWriteLock ModManager_AsyncLogLock;

    // src: PC_PDB_2019 (bound name)
    void AddAsyncRequest_NoCreate(AsyncModRequest* apAddRequest);
}

// Adds a request to the pending list; when this thread already holds the list's lock for writing, the request waits
// in the second list.  src: PC_PDB_2019 0x140b54a80
void ModManager::AddAsyncRequest_NoCreate(AsyncModRequest* apAddRequest)
{
    if (ModManager_AsyncLogLock.IsLocked() && ModManager_AsyncLogLock.IsWritingThread()) {
        ModManager_PendingRequests.Add(apAddRequest);
    } else {
        ModManager_AsyncLogLock.LockForWrite();
        ModManager_AsyncRequestLog.Add(apAddRequest);
        ModManager_AsyncLogLock.UnlockWrite();
    }
}
}   // namespace f4m_140b6e8c0
#pragma pop_macro("SF_INLINE")

// @f4 0x140b6e9b0
// ModManager::AddAsyncRequest   mainmenu_modmanager.cpp:755
namespace f4m_140b6e9c0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);    // src: symbol map (MemoryManager::Allocate)
void* op_new(size_t size);

struct Text_140b6e9c0 {
    Text_140b6e9c0() : data(0), size(0), capacity(0) {}
    char* data;
    uint16_t size;
    uint16_t capacity;
};

namespace ModManager {

// Base of the mod manager's requests; the vtable names are src: RTTI.
struct AsyncModRequest {
    AsyncModRequest(uint64_t id, int kind, void* callback) : unk08(id), kind(kind), unk14(0x145), unk18(callback) {}
    virtual void Unk00();
    void* operator new(size_t size) throw() { return op_new(size); }
    void* operator new(size_t, void* where) throw() { return where; }
    uint64_t unk08;
    int kind;
    int unk14;
    void* unk18;
};

struct DownloadModRequest : AsyncModRequest {
    DownloadModRequest(uint64_t id, int kind, void* callback) : AsyncModRequest(id, kind, callback) {}
    virtual void Unk00();
    Text_140b6e9c0 unk20;
};

struct GetIntRequest : AsyncModRequest {
    GetIntRequest(uint64_t id, int kind, void* callback) : AsyncModRequest(id, kind, callback) {}
    virtual void Unk00();
    int unk20;
};

struct StringStringRequest : AsyncModRequest {
    StringStringRequest(uint64_t id, int kind, void* callback) : AsyncModRequest(id, kind, callback) {}
    virtual void Unk00();
    Text_140b6e9c0 unk20;
    Text_140b6e9c0 unk30;
};

}

struct Request_140b6e9c0;

Request_140b6e9c0* ModManager_CategorySearchRequest_ctor(void* memory, int kind, uint64_t id, void* callback);
Request_140b6e9c0* ModManager_GetDetailsRequest_ctor(void* memory, int kind, uint64_t id, void* callback);
struct Pending_140b6e9c0 {
    Pending_140b6e9c0(void* callback) : unk00(0), flags(6), callback(callback) {}
    void* unk00;
    int flags;
    void* callback;
};

Request_140b6e9c0* ModManager_SavedGFxValueRequest_ctor(void* memory, int kind, uint64_t id, Pending_140b6e9c0* pending, void* extra);
void ModManager_AddAsyncRequest_NoCreate(Request_140b6e9c0* request);

Request_140b6e9c0* ModManager_AddAsyncRequest(int kind, uint64_t id, void* callback)
{
    if (id == (uint64_t)-1)
        return 0;
    Request_140b6e9c0* request;
    switch ((uint32_t)kind) {
    case 11:
        request = (Request_140b6e9c0*)new ModManager::DownloadModRequest(id, kind, callback);
        break;
    case 15:
        {
            void* memory = op_new(0x40);
            request = memory ? ModManager_CategorySearchRequest_ctor(memory, kind, id, callback) : 0;
        }
        break;
    case 16:
    case 17:
        {
            void* memory = op_new(0x180);
            request = memory ? ModManager_GetDetailsRequest_ctor(memory, kind, id, callback) : 0;
        }
        break;
    case 14:
        {
            void* memory = op_new(0x40);
            if (memory) {
                Pending_140b6e9c0 pending(callback);
                request = ModManager_SavedGFxValueRequest_ctor(memory, kind, id, &pending, 0);
            } else {
                request = 0;
            }
        }
        break;
    case 22:
        request = (Request_140b6e9c0*)new ModManager::GetIntRequest(id, kind, callback);
        break;
    case 24:
        request = (Request_140b6e9c0*)new ModManager::StringStringRequest(id, kind, callback);
        break;
    default:
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, false);
            request = (Request_140b6e9c0*)new (memory) ModManager::AsyncModRequest(id, kind, callback);
        }
        break;
    }
    ModManager_AddAsyncRequest_NoCreate(request);
    return request;
}
}   // namespace f4m_140b6e9c0

// @f4 0x140b6ed30
// ModManager::StandardBnetCallbackFn   mainmenu_modmanager.cpp:810
namespace f4m_140b6ed40 {
struct Entry
{
    uint8_t unknown000[8];
    void* value;
    uint8_t unknown010[4];
    uint32_t index;
};

extern uint32_t DAT_145a67be0;
extern Entry** ModManager_AsyncRequestLog;
extern unsigned char ModManager_AsyncLogLock[];

void BSReadWriteLock_LockForRead(void* object);
void BSReadWriteLock_UnlockRead(void* object);

void ModManager_StandardBnetCallbackFn(uint32_t index, void* value)
{
    BSReadWriteLock_LockForRead(&ModManager_AsyncLogLock);
    uint32_t count = DAT_145a67be0;
    uint32_t found = -1;
    uint32_t i = 0;
    if (count != 0)
    {
        Entry** entries = ModManager_AsyncRequestLog;
        Entry** it = entries;
        do
        {
            if (found != -1)
                break;
            Entry* entry = *it;
            if (entry->value == value)
                found = i;
            ++i;
            ++it;
        } while (i < count);
        if (found != -1)
        {
            Entry* result = entries[found];
            result->index = index;
        }
    }
    BSReadWriteLock_UnlockRead(&ModManager_AsyncLogLock);
}
}   // namespace f4m_140b6ed40

// @f4 0x140b6ee60
// ModManager::SearchContentCallbackFn   mainmenu_modmanager.cpp:845
namespace f4m_140b6ee70 {
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};



template <class T, class Allocator>
class BSTArray : public Allocator
{
public:
    uint32_t uiSize;

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDest) const;
};

namespace BSPlatform
{
    enum BNetResult { BNET_RESULT_OK };
    class BSUserContent
    {
    public:
        uint64_t uiID;
    };
}

struct SearchContentRequest
{
    void* pVTable;
    uint64_t uiRequestID;
    uint32_t eType;
    BSPlatform::BNetResult eResult;
    const char* pKey;
    const char* pText;
    BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator> ContentList;
};

extern BSReadWriteLock ModManager_AsyncLogLock;
extern SearchContentRequest** ModManager_AsyncRequestLog;
extern uint32_t DAT_145a67be0;

class ModManager
{
public:
    static void SearchContentCallbackFn(BSPlatform::BNetResult aeResult, unsigned __int64 aRequestID, const BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator>& arContentList);
};

static inline uint32_t FindRequest(uint64_t aRequestID)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < DAT_145a67be0 && index == (uint32_t)-1; ++i)
    {
        if (ModManager_AsyncRequestLog[i]->uiRequestID == aRequestID)
            index = i;
    }
    return index;
}

// src: PC_PDB_2019 0x140b6ee70
void ModManager::SearchContentCallbackFn(BSPlatform::BNetResult aeResult, unsigned __int64 aRequestID, const BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator>& arContentList)
{
    ModManager_AsyncLogLock.LockForRead();
    uint32_t index = FindRequest(aRequestID);
    if (index != (uint32_t)-1)
    {
        arContentList.CopyTo(ModManager_AsyncRequestLog[index]->ContentList);
        ModManager_AsyncRequestLog[index]->eResult = aeResult;
    }
    ModManager_AsyncLogLock.UnlockRead();
}
}   // namespace f4m_140b6ee70

// @f4 0x140b6ef10
// ModManager::GetUGCCallbackFn   mainmenu_modmanager.cpp:857
#pragma push_macro("SF_INLINE")
namespace f4m_140b6ef20 {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform




// The engine's reader-writer lock.  src: PC_PDB_2019 (class name)
class BSReadWriteLock {
public:
    // src: PC_PDB_2019 (bound names)
    void LockForRead();
    void UnlockRead();
    uint32_t threadID;
    volatile int lockValue;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
    // src: PC_PDB_2019 (bound name)
    template <class U, class A>
    bool CopyTo(BSTArray<U, A>& destination) const;
};

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {};
    // A mod's details from Bethesda.net.  src: PC_PDB_2019 (class name)
    class BSUserContent {
    public:
        // src: PC_PDB_2019 (bound name)
        BSUserContent& operator=(const BSUserContent& other);
        uint64_t pad00[0x2c];
    };
    // A legal document from Bethesda.net.  src: PC_PDB_2019 (class name); layout src: reasoned (0x40 bytes)
    class BSLegalDocument {
    public:
        uint64_t pad00[8];
    };
}

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // What a pending request was for.  src: PC_PDB_2019 (enum name)
    enum ASYNC_REQUEST_TYPE {};

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct AsyncModRequest {
        virtual ~AsyncModRequest();
        uint64_t handle;
        ASYNC_REQUEST_TYPE type;
        BSPlatform::BNetResult result;
        const char* contentId;
    };

    // A request that keeps a mod's details for its answer.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct GetDetailsRequest : AsyncModRequest {
        BSPlatform::BSUserContent details;   // +20
    };

    // The pending requests and their lock.  src: reasoned
    extern BSTArray<AsyncModRequest*> ModManager_AsyncRequestLog;
    extern BSReadWriteLock ModManager_AsyncLogLock;

    // src: PC_PDB_2019 (bound name)
    void GetUGCCallbackFn(BSPlatform::BNetResult aeResult, uint64_t aRequestID, const BSPlatform::BSUserContent& arContent);
}

// Stores a mod's details from Bethesda.net in the pending request they belong to.  src: PC_PDB_2019 0x140b6ef20
void ModManager::GetUGCCallbackFn(BSPlatform::BNetResult aeResult, uint64_t aRequestID, const BSPlatform::BSUserContent& arContent)
{
    ModManager_AsyncLogLock.LockForRead();
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < ModManager_AsyncRequestLog.size; ++i) {
        if (index != (uint32_t)-1) {
            break;
        }
        if (ModManager_AsyncRequestLog[i]->handle == aRequestID) {
            index = i;
        }
    }
    if (index != (uint32_t)-1) {
        static_cast<GetDetailsRequest*>(ModManager_AsyncRequestLog[index])->details = arContent;
        ModManager_AsyncRequestLog[index]->result = aeResult;
    }
    ModManager_AsyncLogLock.UnlockRead();
}
}   // namespace f4m_140b6ef20
#pragma pop_macro("SF_INLINE")

// @f4 0x140b6efc0
// ModManager::GetLegalDocsCallbackFn   mainmenu_modmanager.cpp:869
#pragma push_macro("SF_INLINE")
namespace f4m_140b6efd0 {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform




// The engine's reader-writer lock.  src: PC_PDB_2019 (class name)
class BSReadWriteLock {
public:
    // src: PC_PDB_2019 (bound names)
    void LockForRead();
    void UnlockRead();
    uint32_t threadID;
    volatile int lockValue;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
    // src: PC_PDB_2019 (bound name)
    template <class U, class A>
    bool CopyTo(BSTArray<U, A>& destination) const;
};

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {};
    // A mod's details from Bethesda.net.  src: PC_PDB_2019 (class name)
    class BSUserContent {
    public:
        // src: PC_PDB_2019 (bound name)
        BSUserContent& operator=(const BSUserContent& other);
        uint64_t pad00[0x2c];
    };
    // A legal document from Bethesda.net.  src: PC_PDB_2019 (class name); layout src: reasoned (0x40 bytes)
    class BSLegalDocument {
    public:
        uint64_t pad00[8];
    };
}

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // What a pending request was for.  src: PC_PDB_2019 (enum name)
    enum ASYNC_REQUEST_TYPE {};

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct AsyncModRequest {
        virtual ~AsyncModRequest();
        uint64_t handle;
        ASYNC_REQUEST_TYPE type;
        BSPlatform::BNetResult result;
        const char* contentId;
    };

    // A request that keeps a mod's details for its answer.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct GetDetailsRequest : AsyncModRequest {
        BSPlatform::BSUserContent details;   // +20
    };

    // The pending requests and their lock.  src: reasoned
    extern BSTArray<AsyncModRequest*> ModManager_AsyncRequestLog;
    extern BSReadWriteLock ModManager_AsyncLogLock;

    // The legal documents shown on the EULA screen.  src: reasoned
    extern BSTArray<BSPlatform::BSLegalDocument> ModManager_LegalDocsA;

    // src: PC_PDB_2019 (bound name)
    void GetLegalDocsCallbackFn(BSPlatform::BNetResult aeResult, uint64_t aRequestID,
                                const BSTArray<BSPlatform::BSLegalDocument>& arDocumentList);
}

// Keeps the legal documents from Bethesda.net and marks their pending request answered.  src: PC_PDB_2019 0x140b6efd0
void ModManager::GetLegalDocsCallbackFn(BSPlatform::BNetResult aeResult, uint64_t aRequestID,
                                        const BSTArray<BSPlatform::BSLegalDocument>& arDocumentList)
{
    ModManager_AsyncLogLock.LockForRead();
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < ModManager_AsyncRequestLog.size; ++i) {
        if (index != (uint32_t)-1) {
            break;
        }
        if (ModManager_AsyncRequestLog[i]->handle == aRequestID) {
            index = i;
        }
    }
    if (index != (uint32_t)-1) {
        if (arDocumentList.size) {
            arDocumentList.CopyTo(ModManager_LegalDocsA);
        }
        ModManager_AsyncRequestLog[index]->result = aeResult;
    }
    ModManager_AsyncLogLock.UnlockRead();
}
}   // namespace f4m_140b6efd0
#pragma pop_macro("SF_INLINE")

// @f4 0x140b6f660
// ModManager::ShowDetailsPageError   mainmenu_modmanager.cpp:4046
namespace f4m_140b6f670 {
struct CCManager
{
    uint8_t pad0[0x8];
    void* movie;
};

struct BSString
{
    void* m0;
    uint32_t m8;
};

struct GFxValue
{
    void* m0;
    uint32_t m8;
    uint8_t padc[0x4];
    void* m10;
};

extern CCManager* volatile ModManager_ManagerObj;
extern int DAT_145a67a48;
extern void* DAT_145a67a50;
extern unsigned char DAT_142c4bb83[];
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void BSStringT_Set(void* str, const char* src, int len);
void UIUtils_CreateManagedString(void* movie, void* value, const char* str);
void Value_ObjectInterface_Invoke(void* self, void* a, void* b, const char* name, void* value, int64_t count, uint8_t flag);
void MemoryManager_Deallocate(void* mgr, void* ptr, int flag);
void MemoryManager_UpdateInitState(void* mgr, void* ptr);
void Value_ObjectInterface_ObjectRelease(void* obj, void* value, void* data);

void ModManager_ShowDetailsPageError(const char* astrErrorText, int aErrorType, int aErrorResult)
{
    BSString errorText;
    GFxValue errorTextVal;
    errorTextVal.m0 = 0;
    (&errorTextVal.m8)[0] = 0;
    errorText.m0 = 0;
    errorText.m8 = 0;
    BSStringT_Set(&errorText, astrErrorText, 0);

    const char* text = (const char*)errorText.m0;
    UIUtils_CreateManagedString(ModManager_ManagerObj->movie, &errorTextVal,
                  text ? text : (const char*)DAT_142c4bb83);

    uint8_t flag = (uint8_t)((DAT_145a67a48 & 0x8f) == 0xa);
    Value_ObjectInterface_Invoke(ModManager_ManagerObj, DAT_145a67a50, 0, "ShowDetailsPageError", &errorTextVal, 1, flag);

    if (text != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, (void*)text, 0);
    }
    if ((uint8_t)(errorTextVal.m8 >> 6) & 1)
    {
        Value_ObjectInterface_ObjectRelease(errorTextVal.m0, &errorTextVal, (&errorTextVal.m10)[0]);
    }
}
}   // namespace f4m_140b6f670

// @f4 0x140b6f760
// ModManager::DoLinkedLogin   mainmenu_modmanager.cpp:1126
namespace f4m_140b6f770 {
extern "C" void* DAT_145a679f0;
extern "C" void BSPlatform_BSBethesdaPlatform_Logout(void* self);
extern "C" void ModManager_ShowSpinnerText(const char* text);
extern "C" void* BSSystemUtility_QInstance();
extern "C" void ModManager_SteamAuthLoginCallback();
extern "C" void BSSystemUtility_AuthenticateUser(void* self);

extern "C" void ModManager_DoLinkedLogin()
{
    BSPlatform_BSBethesdaPlatform_Logout(DAT_145a679f0);
    ModManager_ShowSpinnerText("$Logging you in...");
    void* obj = BSSystemUtility_QInstance();
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0xA8) = reinterpret_cast<void*>(&ModManager_SteamAuthLoginCallback);
    void* obj2 = BSSystemUtility_QInstance();
    BSSystemUtility_AuthenticateUser(obj2);
}
}   // namespace f4m_140b6f770

// @f4 0x140b6f7d0
// <lambda_a4f87ba90c1e5abfb4602d434db4eac5>::operator()   mainmenu_modmanager.cpp:1530
namespace f4m_140b6f7e0 {
namespace Scaleform { namespace GFx {
class Value
{
public:
    class ObjectInterface
    {
    public:
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        void ObjectRelease(Value* value, void* data);
    };

    enum ValueType
    {
        VT_Undefined = 0,
        VT_DisplayObject = 0x0a,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f
    };

    Value() : pObjectInterface(0), type(VT_Undefined) {}
    ~Value()
    {
        if (static_cast<bool>((type >> 6) & 1))
            pObjectInterface->ObjectRelease(this, pData);
    }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(pData, name, value, (type & VTC_TypeMask) == VT_DisplayObject);
    }

private:
    ObjectInterface* pObjectInterface;
    unsigned int type;
    void* pData;
    void* pNext;
};
} }

namespace BSPlatform {
enum BNetResult : int;

class BSUserContent
{
public:
    BSUserContent();
    ~BSUserContent();

private:
    uint64_t contentData[0x158 / sizeof(uint64_t)];
};

class BSBethesdaPlatform
{
public:
    uint64_t GetUGCAsync(const char* name, std::function<void(BNetResult, uint64_t, const BSUserContent&)> callback);
};
}

void* AllocateDefaultAlignedBytes(size_t size);

namespace ModManager {
struct __declspec(novtable) AsyncModRequest
{
    AsyncModRequest(uint64_t requestID, unsigned int requestType, unsigned int requestFlags)
        : requestID(requestID), requestType(requestType), requestFlags(requestFlags), context(0) {}

    virtual ~AsyncModRequest();

    uint64_t requestID;
    unsigned int requestType;
    unsigned int requestFlags;
    void* context;
};

struct GetDetailsRequest : AsyncModRequest
{
    static void* operator new(size_t size) throw() { return AllocateDefaultAlignedBytes(size); }
    static void operator delete(void* memory);

    __forceinline GetDetailsRequest(uint64_t requestID) : AsyncModRequest(requestID, 0x10, 0x145) {}
    virtual ~GetDetailsRequest();

    BSPlatform::BSUserContent userContent;
    int manifestVersion;
};

void AddAsyncRequest_NoCreate(AsyncModRequest* request);
void GetUGCCallbackFn(BSPlatform::BNetResult result, uint64_t requestID, const BSPlatform::BSUserContent& content);
}

extern "C" BSPlatform::BSBethesdaPlatform* DAT_145a679f0;
extern "C" Scaleform::GFx::Value ModManager_ModsDataMap;
extern "C" Scaleform::GFx::Value ModManager_BlacklistedMods;
extern "C" const char DAT_142d1f8a8[];

inline void CopyManifestPart(char* destination, const char* source, const size_t& length)
{
    strncpy_s(destination, length + 1, source, length);
}

struct ManifestVisitor
{
    char (&nameBuffer)[260];
    bool& foundManifest;
};

// src: PC_PDB_2019 0x140b6f7e0
extern "C" int lambda_a4f87ba9_op_call(const ManifestVisitor* captures, const char* apFilePath)
{
    Scaleform::GFx::Value modDataObj;
    const char* name = strrchr(apFilePath, '/') + 1;
    const char* dash = strchr(apFilePath, '-');
    const char* extension = strrchr(apFilePath, '.');
    memset(captures->nameBuffer, 0, sizeof(captures->nameBuffer));

    if (dash && extension && _stricmp(extension, DAT_142d1f8a8) == 0)
    {
        const size_t nameLength = dash - name;
        CopyManifestPart(captures->nameBuffer, name, nameLength);
        if (!ModManager_ModsDataMap.GetMember(captures->nameBuffer, &modDataObj) &&
            !ModManager_BlacklistedMods.GetMember(captures->nameBuffer, &modDataObj))
        {
            const uint64_t requestID = DAT_145a679f0->GetUGCAsync(captures->nameBuffer, ModManager::GetUGCCallbackFn);
            if (requestID != UINT64_MAX)
            {
                ModManager::GetDetailsRequest* request = new ModManager::GetDetailsRequest(requestID);
                ModManager::AddAsyncRequest_NoCreate(request);
                if (request != 0)
                {
                    memset(captures->nameBuffer, 0, sizeof(captures->nameBuffer));
                    CopyManifestPart(captures->nameBuffer, 1 + dash, (extension - (dash + 1)));
                    request->manifestVersion = atoi(captures->nameBuffer);
                }
            }
            captures->foundManifest = true;
        }
    }
    return 1;
}
}   // namespace f4m_140b6f7e0

// @f4 0x140b6fa10
// <lambda_9e1d48c8375b24871271f05e02f14956>::operator()   mainmenu_modmanager.cpp:1564
namespace f4m_140b6fa20 {
// Deletes a Creation Kit module file when the given path ends in ".ckm".
void BSSystemFile_DeleteFileA(const char* path);

int lambda_9e1d48c8_op_call(void* owner, const char* path) {
    const char* extension = strrchr(path, '.');
    if (extension != nullptr && _stricmp(extension, ".ckm") == 0) {
        BSSystemFile_DeleteFileA(path);
    }
    return 1;
}
}   // namespace f4m_140b6fa20

// @f4 0x140b6fa60
// <lambda_9e1d48c8375b24871271f05e02f14956>::<helper_func_cdecl>   mainmenu_modmanager.cpp:1571
namespace f4m_140b6fa70 {
void BSSystemFile_DeleteFileA(char*);
extern void* imp_strrchr;
extern void* imp_stricmp;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_9e1d48c8(char* arg0)
{
    char* result1 = reinterpret_cast<char* (*)(char*, uint32_t)>(imp_strrchr)(arg0, 0x2E);
    if (result1 != 0) {
        uint32_t result2 = reinterpret_cast<uint32_t (*)(char*, const char*)>(imp_stricmp)(result1, ".ckm");
        if (result2 == 0) {
            BSSystemFile_DeleteFileA(arg0);
        }
    }
    return 1;
}
}   // namespace f4m_140b6fa70

// @f4 0x140b70350
// ModManager::LinkAccount   mainmenu_modmanager.cpp:2516
namespace f4m_140b70360 {
void* BSSystemUtility_QInstance();
void ModManager_SteamAuthLinkCallback();
void BSSystemUtility_AuthenticateUser(void* object);

struct Object
{
    uint8_t unknown000[0xa8];
    void* handler;
};

void ModManager_LinkAccount()
{
    Object* first = static_cast<Object*>(BSSystemUtility_QInstance());
    first->handler = ModManager_SteamAuthLinkCallback;
    Object* second = static_cast<Object*>(BSSystemUtility_QInstance());
    BSSystemUtility_AuthenticateUser(second);
}
}   // namespace f4m_140b70360

// @f4 0x140b74040
// ModManager::FixModDependencies   mainmenu_modmanager.cpp:3669
namespace f4m_140b74050 {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString destructor)
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

const char* BSFixedString_QString(const BSFixedString* string);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140b74050Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
void BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown140b74050Functor& functor, uint32_t count, uint32_t itemSize);

static const uint32_t kUnknown140b74050NameReserve = 32;

template <class T>
inline void Unknown140b74050Destroy(T* items, uint32_t count)
{
    for (uint32_t i = 0; i < count; ++i) {
        items[i].~T();
    }
}

// A position in a BSTArray.
template <class T>
class Unknown140b74050Iterator {
public:
    explicit Unknown140b74050Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown140b74050Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140b74050Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray<BSFixedString>.
struct Unknown140b74050Names {
    Unknown140b74050Names()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSFixedString* Data() const { return static_cast<BSFixedString*>(allocator.data); }

    void Reserve(uint32_t count)
    {
        Unknown140b74050Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(BSFixedString));
        functor.vtable = DAT_142c496c8;
    }

    Unknown140b74050Iterator<BSFixedString> begin() const
    {
        BSFixedString* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = Data();
        }
        return Unknown140b74050Iterator<BSFixedString>(first);
    }

    Unknown140b74050Iterator<BSFixedString> end() const
    {
        BSFixedString* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown140b74050Iterator<BSFixedString>(last);
    }

    void Release()
    {
        BSFixedString* items = Data();
        if (items) {
            Unknown140b74050Destroy(items, base.size);
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class Unknown140b74050Form;

// A BSTArray of forms.
struct Unknown140b74050Forms {
    Unknown140b74050Forms()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    Unknown140b74050Form** Data() const { return static_cast<Unknown140b74050Form**>(allocator.data); }

    void Push(Unknown140b74050Form* form)
    {
        Unknown140b74050Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown140b74050Form*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&Data()[index]) Unknown140b74050Form*(form);
        }
    }

    void Release()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A form found by name.
class Unknown140b74050Form {
public:
    bool TESFile_CheckMastersPresent();
    bool TESFile_GetChecked();
    void TESFile_SetChecked(bool value);
};

// The table that finds forms by editor name.
class Unknown140b74050Table {
public:
    Unknown140b74050Form* TESDataHandler_GetListFile(const char* name);
};

extern Unknown140b74050Table* DAT_1458cf080;

void PluginsFile_CollectFiles(Unknown140b74050Names* names, uint32_t flags);
void PluginsFile_WriteOut(Unknown140b74050Forms* forms);
bool PluginsFile_SupportsBackup();
void PluginsFile_Backup(uint32_t value);

namespace ModManager {

// Looks up the forms named in the list and hands them on.  src: PC_PDB_2019 0x140b74050
void FixModDependencies()
{
    Unknown140b74050Names names;
    names.Reserve(kUnknown140b74050NameReserve);
    Unknown140b74050Forms forms;
    PluginsFile_CollectFiles(&names, 0);
    for (auto& name : names) {
        Unknown140b74050Table* table = DAT_1458cf080;
        Unknown140b74050Form* form = table->TESDataHandler_GetListFile(BSFixedString_QString(&name));
        if (form) {
            if (!form->TESFile_CheckMastersPresent() && form->TESFile_GetChecked()) {
                form->TESFile_SetChecked(false);
            }
            forms.Push(form);
        }
    }
    PluginsFile_WriteOut(&forms);
    if (PluginsFile_SupportsBackup()) {
        PluginsFile_Backup(0);
    }
    forms.Release();
    names.Release();
}

} // namespace ModManager
}   // namespace f4m_140b74050

// @f4 0x140b74240
// <lambda_62b8d407030e50810453455d6c549fd9>::operator()   mainmenu_modmanager.cpp:3675
namespace f4m_140b74250 {
// src: PC_PDB_2019 0x140b74250 (declaration types; members are read and written at byte offsets)

extern uint64_t DAT_1458cf080;
extern uint8_t DAT_142c4a948[];
bool TESFile_CheckMastersPresent(uint8_t*);
bool TESFile_GetChecked(uint8_t*);
uint32_t BSTArrayBase_AddUninitialized(uint8_t*, uint8_t*, uint32_t, uint32_t);
uint8_t* TESDataHandler_GetListFile(uint8_t*, uint8_t*);
uint8_t* BSFixedString_QString(uint8_t*);
void TESFile_SetChecked(uint8_t*, bool);

uint32_t lambda_62b8d407_op_call(uint64_t a0, uint64_t a1)
{
    uint64_t l18[2];
    uint64_t t0;
    uint8_t* r1;
    uint8_t* r2;
    bool r3;
    bool r4;
    uint64_t t5;
    uint32_t t6;
    uint32_t r7;
    t0 = DAT_1458cf080;
    r1 = BSFixedString_QString((uint8_t*)a1);
    r2 = TESDataHandler_GetListFile((uint8_t*)t0, r1);
    if (((uint64_t)r2 != (uint64_t)0)) {
        r3 = TESFile_CheckMastersPresent(r2);
        if (((uint8_t)r3 == (uint8_t)0x0)) {
            r4 = TESFile_GetChecked(r2);
            if (((uint8_t)r4 != (uint8_t)0x0)) {
                TESFile_SetChecked(r2, false);
            }
        }
        t5 = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
        t6 = *(uint32_t*)((uint8_t*)(uint8_t*)t5 + 0x8);
        *(uint64_t*)((uint8_t*)l18) = (uint64_t)DAT_142c4a948;
        *(uint64_t*)((uint8_t*)l18 + 0x8) = t5;
        r7 = BSTArrayBase_AddUninitialized((uint8_t*)(t5 + (uint64_t)0x10), ((uint8_t*)l18), t6, 8);
        if ((r7 != 0xffffffffu)) {
            if (((*(uint64_t*)((uint8_t*)(uint8_t*)t5) + ((uint64_t)r7 * (uint64_t)8)) != (uint64_t)0)) {
                *(uint64_t*)((uint8_t*)(uint8_t*)(*(uint64_t*)((uint8_t*)(uint8_t*)t5) + ((uint64_t)r7 * (uint64_t)8))) = (uint64_t)r2;
                return 1;
            } else {
                return 1;
            }
        } else {
            return 1;
        }
    } else {
        return 1;
    }
}
}   // namespace f4m_140b74250

// @f4 0x140b74880
// ModManager::VirtualKeyboardDone   mainmenu_modmanager.cpp:4231
namespace f4m_140b74890 {
extern unsigned int ModManager_QueuedActions;
extern char ModManager_strEnteredText[];
unsigned __int64 BSStringT_Set(void*, unsigned __int64, unsigned int);

void ModManager_VirtualKeyboardDone(void*, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = BSStringT_Set(ModManager_strEnteredText, auiArg1, 0);
	unsigned __int64 v0 = r0;
	ModManager_QueuedActions = ModManager_QueuedActions | 8;
}
}   // namespace f4m_140b74890

// @f4 0x140b748b0
// ModManager::ConfirmCloseManager   mainmenu_modmanager.cpp:4255
#pragma push_macro("SF_INLINE")
namespace f4m_140b748c0 {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform




// A receiver of a message box's answer.  src: PC_PDB_2019 (class name)
class IMessageBoxCallback {
public:
    virtual ~IMessageBoxCallback();
};

// How a message box warns.  src: PC_PDB_2019 (enum name)
enum WARNING_TYPES {
    kWarning_ModManager = 0x14,
};

// Shows the game's message boxes.  src: PC_PDB_2019 (class name)
class MessageMenuManager {
public:
    // src: PC_PDB_2019 (bound name)
    void CreateYesNoMessage(const char* title, const char* body, IMessageBoxCallback* callback, WARNING_TYPES type,
                            bool flag1, bool flag2);
};

// The message box singleton.  src: reasoned
extern MessageMenuManager* DAT_1458d0ae8;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // What a pending request was for.  src: PC_PDB_2019 (enum name)
    enum ASYNC_REQUEST_TYPE {
        kInstallMod = 0xb,
    };

    // Closes the menu when the user answers yes.  src: PC_PDB_2019 (class name); layout src: reasoned (0x10 bytes)
    class CloseModManager_ConfirmCallback : public IMessageBoxCallback {
    public:
        static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
        CloseModManager_ConfirmCallback() : answer(0) {}
        int answer;
    };

    // The menu's movie root.  src: reasoned
    extern Scaleform::GFx::Value ModManager_ManagerObj;

    // src: PC_PDB_2019 (bound names)
    bool WaitingOnAsyncTask(ASYNC_REQUEST_TYPE type);
    void ConfirmCloseManager();
}

// Asks the user to confirm closing the menu while an install is still running; otherwise closes it.
// src: PC_PDB_2019 0x140b748c0
void ModManager::ConfirmCloseManager()
{
    if (WaitingOnAsyncTask(kInstallMod)) {
        DAT_1458d0ae8->CreateYesNoMessage("", "$CloseModManager_Confirm", new CloseModManager_ConfirmCallback(),
                                          kWarning_ModManager, true, false);
    } else {
        ModManager_ManagerObj.Invoke("onConfirmCloseManager", 0, 0, 0);
    }
}
}   // namespace f4m_140b748c0
#pragma pop_macro("SF_INLINE")

// @f4 0x140b749b0
// <lambda_e7ce949c65c3367ae9684deb9dd4b73b>::operator()   mainmenu_modmanager.cpp:4755
namespace f4m_140b749c0 {
// src: PC_PDB_2019 0x140b749c0

struct FileEntry_140b749c0 {
    const char* name;              
    uint64_t unk08;                
};

struct FileList_140b749c0 {
    FileEntry_140b749c0* entries;  
    uint64_t unk08;                
    uint32_t count;                
    bool empty() const { return count == 0; }
    FileEntry_140b749c0* begin() const { return empty() ? 0 : entries; }
    FileEntry_140b749c0* end() const { return empty() ? 0 : entries + count; }
};

struct LoadContext_140b749c0 {
    char* nameBuffer;              
    FileList_140b749c0* files;     
    void* extra;                   
};

struct Parser_140b749c0 {
    uint64_t unk00;   
    uint64_t unk08;   
    uint64_t unk10;   
    uint64_t unk18;   
    uint64_t unk20;   
    uint64_t unk28;   
    uint64_t unk30;   
    uint64_t unk38;   
};

extern char DAT_142c4bb83[];

void BSSystemFileStorage_ctor(Parser_140b749c0* parser, const char* path, uint32_t first, uint32_t second);
bool BSSystemFileStorage_IsGood(Parser_140b749c0* parser);
void BSSystemFileStorage_dtor(Parser_140b749c0* parser);
void ModManagerPluginUtility_GetPluginFilesFromManifest(Parser_140b749c0* parser, void* extra);

uint32_t lambda_e7ce949c_op_call(LoadContext_140b749c0* context, const char* path)
{
    const char* baseName = strrchr(path, '/') + 1;
    const char* dash = strchr(path, '-');
    const char* dot = strrchr(path, '.');

    memset(context->nameBuffer, 0, 0x104);

    if (dash != 0 && dot != 0 && _stricmp(dot, ".manifest") == 0) {
        size_t length = (size_t)(dash - baseName);
        strncpy_s(context->nameBuffer, length + 1, baseName, length);

        FileList_140b749c0* files = context->files;
        FileEntry_140b749c0* entry = files->begin();
        FileEntry_140b749c0* end = files->end();
        for (; entry != end; ++entry) {
            const char* name = entry->name;
            if (_stricmp(name != 0 ? name : "", context->nameBuffer) == 0) {
                Parser_140b749c0 parser;
                BSSystemFileStorage_ctor(&parser, path, 0, 0);
                if (BSSystemFileStorage_IsGood(&parser)) {
                    ModManagerPluginUtility_GetPluginFilesFromManifest(&parser, context->extra);
                    BSSystemFileStorage_dtor(&parser);
                    break;
                }
                BSSystemFileStorage_dtor(&parser);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140b749c0

// @f4 0x140b74b20
// <lambda_feb02213b88611073079c19a376bdea5>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b74b30 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_feb02213_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140b74b30

// @f4 0x140b74ba0
// <lambda_e627598885fcd4721bd5a2643ddc95c8>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b74bb0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_e6275988_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b74bb0

// @f4 0x140b74c30
// <lambda_264e59af9359cbdd897d5d709bd17099>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b74c40 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_264e59af_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140b74c40

// @f4 0x140b74c50
// <lambda_264e59af9359cbdd897d5d709bd17099>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b74c60 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_264e59af(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140b74c60

// @f4 0x140b74ca0
// <lambda_f5fed94e2750c7dc6a316ca251faedb4>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b74cb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f5fed94e_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140b74cb0

// @f4 0x140b74cf0
// <lambda_f5fed94e2750c7dc6a316ca251faedb4>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b74d00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f5fed94e(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140b74d00

// @f4 0x140b74eb0
// BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSScrapArrayAllocator>::Add<char const *>   bstarray.inl:629
namespace f4m_140b74ec0 {
extern void* DAT_142c49db8;
extern void* DAT_142c496c8;

extern uint32_t BSTArrayBase_AddUninitialized(void*, void*, uint32_t, uint32_t);
extern void BSStringT_Set(void*, void*, uint32_t);

struct Functor_140b74ec0 {
    void* vftable;
    void* allocator;
};

struct Elem_140b74ec0 {
    uint64_t m_o0;
    uint32_t m_o8;
    uint32_t m_oc;
};

struct Obj_140b74ec0 {
    uint64_t m_o0;
    Elem_140b74ec0* m_o8;
    uint32_t m_o10;
    uint32_t m_o14;
    uint8_t m_o18[1];
};

uint32_t BSTArray_Add(Obj_140b74ec0* self, void* src) {
    Functor_140b74ec0 functor;
    functor.vftable = &DAT_142c49db8;
    functor.allocator = self;
    uint32_t idx = BSTArrayBase_AddUninitialized(self->m_o18, &functor, self->m_o10, 0x10);
    functor.vftable = &DAT_142c496c8;
    if (idx != 0xFFFFFFFF) {
        Elem_140b74ec0* elem = self->m_o8 + idx;
        if (elem) {
            elem->m_o0 = 0;
            elem->m_o8 = 0;
            BSStringT_Set(elem, src, 0);
        }
    }
    return idx;
}
}   // namespace f4m_140b74ec0

// @f4 0x140b74f40
// AddUnique<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator>   bstarrayalg.h:351
namespace f4m_140b74f50 {
void BSTArray_Add_2(void*, void*);
uint32_t Find_f();

void AddUnique_f(void* object, void* object2)
{
    if (Find_f() == -1) {
        BSTArray_Add_2(object, object2);
    }
}
}   // namespace f4m_140b74f50

// @f4 0x140b74ff0
// ClearArray<ModManager::AsyncModRequest,BSTArrayHeapAllocator>   bstarrayalg.h:137
namespace f4m_140b75000 {
// ClearArray_f: deletes every item an array points to; then, when the array has a buffer, empties it and, when asked,
// also gives the buffer back. The items are a private polymorphic stand-in; the array uses the shared include/ types.

class Item
{
public:
    virtual ~Item();
};

struct ItemArray
{
    Item** begin() { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    void ClearArray_f(bool release);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void ItemArray::ClearArray_f(bool release)
{
    for (Item* item : *this)
        delete item;
    if (allocator.data)
    {
        if (release)
            allocator.Deallocate();
        base.size = 0;
    }
}
}   // namespace f4m_140b75000

// @f4 0x140b75520
// BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSScrapArrayAllocator>::ConstructItems<char const *>   bstarray.inl:1352
namespace f4m_140b75530 {
class DynamicMemoryManagementPol;
template<class Char, int MaxLength, class Policy>
class BSStringT {
    Char* data;
    unsigned short length, capacity;
public:
    BSStringT() : data(0), length(0), capacity(0) {}
    void BSStringT_Set(const Char*, size_t);
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> String;

class ScrapHeap;
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<>
template<>
// src: PC_PDB_2019 0x140b75530
void BSTArray<String, BSScrapArrayAllocator>::ConstructItems<const char*>(
    unsigned aiStartIndex, unsigned aiCount, const char* aP0)
{
    String* next = static_cast<String*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        if (next) {
            new (next) String;
            next->BSStringT_Set(aP0, 0);
        }
}
}   // namespace f4m_140b75530

// @f4 0x140b75710
// Find<ModManager::AsyncModRequest *,<lambda_e175790a01c142abfdc8e037b42fbfcc>,BSTArrayHeapAllocator,unsigned __int64>   bstarrayalg.h:197
namespace f4m_140b75720 {
struct Entry
{
    uint8_t unknown000[8];
    void* value;
};

struct SearchArray
{
    Entry** entries;
    uint8_t unknown008[8];
    uint32_t count;
};

struct SearchValue
{
    void* value;
};

int Find_2(SearchArray* array, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = array->count;
    int found = -1;
    for (uint64_t index = startIndex; startIndex < count; ++startIndex, ++index)
    {
        if (found != -1)
            break;
        Entry* entry = array->entries[index];
        if (entry->value == target->value)
            found = (int)startIndex;
    }
    return found;
}
}   // namespace f4m_140b75720

// @f4 0x140b75760
// Find<ModManager::DownloadImageRequest *,ArrayEqualFunctor<ModManager::DownloadImageRequest *,ModManager::DownloadImageRequest *>,BSTArrayHeapAllocator,ModManager::DownloadImageRequest *>   bstarrayalg.h:197
namespace f4m_140b75770 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_3(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140b75770

// @f4 0x140b757b0
// Find<ModManager::DownloadImageRequest *,BSTArrayHeapAllocator,ModManager::DownloadImageRequest *>   bstarrayalg.h:220
namespace f4m_140b757c0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_4(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140b757c0

// @f4 0x140b75800
// Find<BSStringT<char,-1,DynamicMemoryManagementPol>,ArrayEqualFunctor<BSStringT<char,-1,DynamicMemoryManagementPol>,BSStringT<char,-1,DynamicMemoryManagementPol> >,BSTArrayHeapAllocator,BSStringT<char,   bstarrayalg.h:197
namespace f4m_140b75810 {
template<class Char, int Max> class DynamicMemoryManagementPol {};
template<class Char, int Max, template<class, int> class Policy>
class BSStringT : public Policy<Char, Max> {
    Char* pString;
    unsigned short sLen, sMaxLen;
public:
    const Char* c_str() const { return pString ? pString : ""; }

    int StrCmp(const BSStringT& arString, bool abIgnoreCase) const {
        const Char* rhs = arString.c_str();
        const Char* lhs = c_str();
        int result = 0;
        if (rhs)
            result = abIgnoreCase ? _stricmp(lhs, rhs) : strcmp(lhs, rhs);
        else if (pString)
            result = 1;
        return result;
    }

    bool operator==(const BSStringT& other) const {
        return !StrCmp(other, true);
    }
};

template<class T, class U> struct ArrayEqualFunctor {
    bool operator()(const T& lhs, const U& rhs) const { return lhs == rhs; }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned i) const { return static_cast<const T*>(this->data)[i]; }
};

template<class T, class Functor, class Allocator, class Value>
// src: PC_PDB_2019 0x140b75810
unsigned Find(const BSTArray<T, Allocator>& arArray, const Value& arValue,
              unsigned aiStartIndex, const Functor& arFunctor)
{
    unsigned found = ~0u;
    unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        if (arFunctor(arArray[i], arValue))
            found = i;
    }
    return found;
}

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;
typedef ArrayEqualFunctor<BSString, BSString> StringEqual;
template unsigned Find<BSString, StringEqual, BSTArrayHeapAllocator, BSString>(
    const BSTArray<BSString, BSTArrayHeapAllocator>&, const BSString&, unsigned, const StringEqual&);
}   // namespace f4m_140b75810

// @f4 0x140b758a0
// Find<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator,BSStringT<char,-1,DynamicMemoryManagementPol> >   bstarrayalg.h:220
namespace f4m_140b758b0 {
template<class Char, int Max> class DynamicMemoryManagementPol {};
template<class Char, int Max, template<class, int> class Policy>
class BSStringT : public Policy<Char, Max> {
    Char* pString;
    unsigned short sLen, sMaxLen;
public:
    const Char* c_str() const { return pString ? pString : ""; }

    int StrCmp(const BSStringT& arString, bool abIgnoreCase) const {
        const Char* rhs = arString.c_str();
        const Char* lhs = c_str();
        int result = 0;
        if (rhs)
            result = abIgnoreCase ? _stricmp(lhs, rhs) : strcmp(lhs, rhs);
        else if (pString)
            result = 1;
        return result;
    }

    bool operator==(const BSStringT& other) const {
        return !StrCmp(other, true);
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned i) const { return static_cast<const T*>(this->data)[i]; }
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;
template<class T, class Allocator, class Value>
unsigned Find(const BSTArray<T, Allocator>& arArray, const Value& arValue);

template<>
// src: PC_PDB_2019 0x140b758b0
unsigned Find<BSString, BSTArrayHeapAllocator, BSString>(const BSTArray<BSString, BSTArrayHeapAllocator>& arArray, const BSString& arValue)
{
    unsigned found = ~0u;
    unsigned size = arArray.size;
    for (unsigned i = 0; i < size && found == ~0u; ++i) {
        if (arArray[i] == arValue)
            found = i;
    }
    return found;
}
}   // namespace f4m_140b758b0

// @f4 0x140b75940
// BSTArray<ModManager::AsyncModRequest *,BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<ModManager::AsyncModRequest> >   bstarray.h:676
namespace f4m_140b75950 {
class Object_140b75950
{
public:
    virtual void* Destroy(uint32_t flags);
};

struct PointerArray_140b75950
{
    Object_140b75950** data;    // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    BSTArrayBase base;          // 0x10

    Object_140b75950** begin() { return base.size == 0 ? 0 : data; }
    Object_140b75950** end() { return base.size == 0 ? 0 : data + base.size; }
};

int BSTArray_ForEach(PointerArray_140b75950* array)
{
    Object_140b75950** it = array->begin();
    Object_140b75950** last = array->end();
    for (; it != last; ++it)
    {
        if (*it)
            (*it)->Destroy(1);
    }
    return 1;
}
}   // namespace f4m_140b75950

// @f4 0x140b759a0
// BSTArray<BSFixedString,BSTArrayHeapAllocator>::ForEach<<lambda_62b8d407030e50810453455d6c549fd9> >   bstarray.h:700
namespace f4m_140b759b0 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_62b8d407_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_2(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_62b8d407_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140b759b0

// @f4 0x140b75a10
// BSSystemDir::ForEachFile<<lambda_9a1c741bfada78049310d1077689a9ab> >   bssystemdir.h:94
namespace f4m_140b75a20 {
struct DirEntryIter_140b75a20 {
    uint64_t stateStorage[34];
    uint32_t fileAttributes;
    uint32_t metadataFields[10];
    char entryName[0x104];
    uint32_t tailFields[5];
    uint32_t errorCode;
    uint32_t alignTail;
};

struct DirPathBuf_140b75a20 {
    char inlineChars[0x108];
    const char* dataPtr;
    uint32_t length;
};

extern void BSSystemDir_ctor(DirEntryIter_140b75a20* self, const char* path);
extern uint32_t BSSystemDir_NextEntry(DirEntryIter_140b75a20* self, bool* outDone);
extern void BSSystemDir_dtor(DirEntryIter_140b75a20* self);
extern void FilePathUtilities_Join(const char* dir, const char* sub, DirPathBuf_140b75a20* outPath);
extern int FormatTextBuffer(char* dst, size_t dstSize, const char* fmt, ...);
extern int lambda_9a1c741b_op_call(void* ctx, const char* path);

static inline bool TestFileAttrBit(uint32_t attrs, uint32_t bit) {
    return ((attrs >> bit) & 1u) != 0;
}

// src: reasoned name (recursive directory entry walker with per-file callback)
int WalkDirectoryEntries_140b75a20(const char* dirPath, void* ctx, bool recurse) {
    int result = 1;
    DirEntryIter_140b75a20 iter;
    BSSystemDir_ctor(&iter, dirPath);
    if (iter.errorCode == 0) {
        bool done = false;
        while (result == 1 && !done && iter.errorCode == 0) {
            if (BSSystemDir_NextEntry(&iter, &done) == 0 && !done) {
                uint32_t attrs = iter.fileAttributes;
                if (TestFileAttrBit(attrs, 4) && recurse) {
                    if (_stricmp(iter.entryName, ".") != 0 && _stricmp(iter.entryName, "..") != 0) {
                        DirPathBuf_140b75a20 subBuf;
                        subBuf.dataPtr = 0;
                        subBuf.length = 0;
                        FilePathUtilities_Join(dirPath, iter.entryName, &subBuf);
                        const char* subPath = subBuf.dataPtr ? subBuf.dataPtr : "";
                        result = WalkDirectoryEntries_140b75a20(subPath, ctx, true);
                    }
                } else if ((attrs & 0x2a0) != 0) {
                    char fullPath[0x104];
                    FormatTextBuffer(fullPath, 0x104, "%s/%s", dirPath, iter.entryName);
                    result = lambda_9a1c741b_op_call(ctx, fullPath);
                }
            }
        }
    }
    BSSystemDir_dtor(&iter);
    return result;
}
}   // namespace f4m_140b75a20

// @f4 0x140b75bc0
// BSSystemDir::ForEachFile<<lambda_9caea9902f222048b7f7ec37146e8aba> >   bssystemdir.h:94
namespace f4m_140b75bd0 {
struct DirEntryIter_140b75bd0 {
    uint64_t stateStorage[34];
    uint32_t fileAttributes;
    uint32_t metadataFields[10];
    char entryName[0x104];
    uint32_t tailFields[5];
    uint32_t errorCode;
    uint32_t alignTail;
};

struct DirPathBuf_140b75bd0 {
    char inlineChars[0x108];
    const char* dataPtr;
    uint32_t length;
};

extern void BSSystemDir_ctor(DirEntryIter_140b75bd0* self, const char* path);
extern uint32_t BSSystemDir_NextEntry(DirEntryIter_140b75bd0* self, bool* outDone);
extern void BSSystemDir_dtor(DirEntryIter_140b75bd0* self);
extern void FilePathUtilities_Join(const char* dir, const char* sub, DirPathBuf_140b75bd0* outPath);
extern int FormatTextBuffer(char* dst, size_t dstSize, const char* fmt, ...);
extern int lambda_9caea990_op_call(void* ctx, const char* path);

static inline bool TestFileAttrBit(uint32_t attrs, uint32_t bit) {
    return ((attrs >> bit) & 1u) != 0;
}

// src: reasoned name (recursive directory entry walker with per-file callback)
int WalkDirectoryEntries_140b75bd0(const char* dirPath, void* ctx, bool recurse) {
    int result = 1;
    DirEntryIter_140b75bd0 iter;
    BSSystemDir_ctor(&iter, dirPath);
    if (iter.errorCode == 0) {
        bool done = false;
        while (result == 1 && !done && iter.errorCode == 0) {
            if (BSSystemDir_NextEntry(&iter, &done) == 0 && !done) {
                uint32_t attrs = iter.fileAttributes;
                if (TestFileAttrBit(attrs, 4) && recurse) {
                    if (_stricmp(iter.entryName, ".") != 0 && _stricmp(iter.entryName, "..") != 0) {
                        DirPathBuf_140b75bd0 subBuf;
                        subBuf.dataPtr = 0;
                        subBuf.length = 0;
                        FilePathUtilities_Join(dirPath, iter.entryName, &subBuf);
                        const char* subPath = subBuf.dataPtr ? subBuf.dataPtr : "";
                        result = WalkDirectoryEntries_140b75bd0(subPath, ctx, true);
                    }
                } else if ((attrs & 0x2a0) != 0) {
                    char fullPath[0x104];
                    FormatTextBuffer(fullPath, 0x104, "%s/%s", dirPath, iter.entryName);
                    result = lambda_9caea990_op_call(ctx, fullPath);
                }
            }
        }
    }
    BSSystemDir_dtor(&iter);
    return result;
}
}   // namespace f4m_140b75bd0

// @f4 0x140b75d70
// BSSystemDir::ForEachFile<<lambda_9e1d48c8375b24871271f05e02f14956> >   bssystemdir.h:94
namespace f4m_140b75d80 {
extern "C" char DAT_142c4bb83;
extern "C" char DAT_142c4bb84;
extern "C" char DAT_142d20040;

struct Functor_140b75d80
{
    void* unk00;                     
};

struct Object_140b75d80
{
    char path[260];                  
    uint32_t unk104;                 
    void* handle;                    
    uint32_t attributes;             
    uint8_t unk114[0x28];            
    char fileName[260];              
    uint8_t unk240[0x10];            
    bool firstFile;                  
    uint32_t lastError;              
    uint64_t entryPos;               
};

struct PathBuffer_140b75d80
{
    char data[260];                  
    uint32_t unk104;                 
    const char* ptr;                 
    uint32_t length;                 
};

void BSSystemDir_ctor(Object_140b75d80* dir, const char* path);
int BSSystemDir_NextEntry(Object_140b75d80* dir, bool& completed);
bool FilePathUtilities_Join(const char* path, const char* name, PathBuffer_140b75d80& result);
void BSSystemDir_dtor(Object_140b75d80* dir);
int BSSystemFile_DeleteFileA(const char* path);
int FormatTextBuffer(char* buffer, uint64_t size, const char* format, ...);

// src: PC_PDB_2019 0x140b75d80
int BSSystemDir_ForEachFile(const char* path, Functor_140b75d80 functor, bool recurse)
{
    int result = 1;
    Object_140b75d80 dir;
    BSSystemDir_ctor(&dir, path);
    if (dir.lastError == 0)
    {
        bool completed = false;
        while (!completed && dir.lastError == 0)
        {
            PathBuffer_140b75d80 fullPath;
            int error = BSSystemDir_NextEntry(&dir, completed);
            if (error == 0 && !completed)
            {
                uint32_t attributes = dir.attributes;
                if (((uint8_t)(attributes >> 4) & 1) != 0 && recurse)
                {
                    if (_stricmp(dir.fileName, &DAT_142c4bb84) != 0 &&
                        _stricmp(dir.fileName, &DAT_142d20040) != 0)
                    {
                        fullPath.ptr = 0;
                        fullPath.length = 0;
                        FilePathUtilities_Join(path, dir.fileName, fullPath);
                        const char* target = fullPath.ptr != 0 ? fullPath.ptr : &DAT_142c4bb83;
                        result = BSSystemDir_ForEachFile(target, functor, true);
                    }
                }
                else if ((attributes & 0x2a0) != 0)
                {
                    FormatTextBuffer(fullPath.data, 0x104, "%s/%s", path, dir.fileName);
                    char* dot = strrchr(fullPath.data, '.');
                    if (dot != 0 && _stricmp(dot, ".ckm") == 0)
                        BSSystemFile_DeleteFileA(fullPath.data);
                    result = 1;
                }
            }
            if (result == 1)
                continue;
            break;
        }
    }
    BSSystemDir_dtor(&dir);
    return result;
}
}   // namespace f4m_140b75d80

// @f4 0x140b75f20
// BSSystemDir::ForEachFile<<lambda_a4f87ba90c1e5abfb4602d434db4eac5> >   bssystemdir.h:94
namespace f4m_140b75f30 {
struct DirEntryIter_140b75f30 {
    uint64_t stateStorage[34];
    uint32_t fileAttributes;
    uint32_t metadataFields[10];
    char entryName[0x104];
    uint32_t tailFields[5];
    uint32_t errorCode;
    uint32_t alignTail;
};

struct DirPathBuf_140b75f30 {
    char inlineChars[0x108];
    const char* dataPtr;
    uint32_t length;
};

extern void BSSystemDir_ctor(DirEntryIter_140b75f30* self, const char* path);
extern uint32_t BSSystemDir_NextEntry(DirEntryIter_140b75f30* self, bool* outDone);
extern void BSSystemDir_dtor(DirEntryIter_140b75f30* self);
extern void FilePathUtilities_Join(const char* dir, const char* sub, DirPathBuf_140b75f30* outPath);
extern int FormatTextBuffer(char* dst, size_t dstSize, const char* fmt, ...);
extern int lambda_a4f87ba9_op_call(void* ctx, const char* path);

static inline bool TestFileAttrBit(uint32_t attrs, uint32_t bit) {
    return ((attrs >> bit) & 1u) != 0;
}

// src: reasoned name (recursive directory entry walker with per-file callback)
int WalkDirectoryEntries_140b75f30(const char* dirPath, void* ctx, bool recurse) {
    int result = 1;
    DirEntryIter_140b75f30 iter;
    BSSystemDir_ctor(&iter, dirPath);
    if (iter.errorCode == 0) {
        bool done = false;
        while (result == 1 && !done && iter.errorCode == 0) {
            if (BSSystemDir_NextEntry(&iter, &done) == 0 && !done) {
                uint32_t attrs = iter.fileAttributes;
                if (TestFileAttrBit(attrs, 4) && recurse) {
                    if (_stricmp(iter.entryName, ".") != 0 && _stricmp(iter.entryName, "..") != 0) {
                        DirPathBuf_140b75f30 subBuf;
                        subBuf.dataPtr = 0;
                        subBuf.length = 0;
                        FilePathUtilities_Join(dirPath, iter.entryName, &subBuf);
                        const char* subPath = subBuf.dataPtr ? subBuf.dataPtr : "";
                        result = WalkDirectoryEntries_140b75f30(subPath, ctx, true);
                    }
                } else if ((attrs & 0x2a0) != 0) {
                    char fullPath[0x104];
                    FormatTextBuffer(fullPath, 0x104, "%s/%s", dirPath, iter.entryName);
                    result = lambda_a4f87ba9_op_call(ctx, fullPath);
                }
            }
        }
    }
    BSSystemDir_dtor(&iter);
    return result;
}
}   // namespace f4m_140b75f30

// @f4 0x140b760d0
// BSSystemDir::ForEachFile<<lambda_aab07fd17b7a864ed4f41b5f1033cba3> >   bssystemdir.h:94
namespace f4m_140b760e0 {
struct DirEntryIter_140b760e0 {
    uint64_t stateStorage[34];
    uint32_t fileAttributes;
    uint32_t metadataFields[10];
    char entryName[0x104];
    uint32_t tailFields[5];
    uint32_t errorCode;
    uint32_t alignTail;
};

struct DirPathBuf_140b760e0 {
    char inlineChars[0x108];
    const char* dataPtr;
    uint32_t length;
};

extern void BSSystemDir_ctor(DirEntryIter_140b760e0* self, const char* path);
extern uint32_t BSSystemDir_NextEntry(DirEntryIter_140b760e0* self, bool* outDone);
extern void BSSystemDir_dtor(DirEntryIter_140b760e0* self);
extern void FilePathUtilities_Join(const char* dir, const char* sub, DirPathBuf_140b760e0* outPath);
extern int FormatTextBuffer(char* dst, size_t dstSize, const char* fmt, ...);
extern int lambda_aab07fd1_op_call(void* ctx, const char* path);

static inline bool TestFileAttrBit(uint32_t attrs, uint32_t bit) {
    return ((attrs >> bit) & 1u) != 0;
}

// src: reasoned name (recursive directory entry walker with per-file callback)
int WalkDirectoryEntries_140b760e0(const char* dirPath, void* ctx, bool recurse) {
    int result = 1;
    DirEntryIter_140b760e0 iter;
    BSSystemDir_ctor(&iter, dirPath);
    if (iter.errorCode == 0) {
        bool done = false;
        while (result == 1 && !done && iter.errorCode == 0) {
            if (BSSystemDir_NextEntry(&iter, &done) == 0 && !done) {
                uint32_t attrs = iter.fileAttributes;
                if (TestFileAttrBit(attrs, 4) && recurse) {
                    if (_stricmp(iter.entryName, ".") != 0 && _stricmp(iter.entryName, "..") != 0) {
                        DirPathBuf_140b760e0 subBuf;
                        subBuf.dataPtr = 0;
                        subBuf.length = 0;
                        FilePathUtilities_Join(dirPath, iter.entryName, &subBuf);
                        const char* subPath = subBuf.dataPtr ? subBuf.dataPtr : "";
                        result = WalkDirectoryEntries_140b760e0(subPath, ctx, true);
                    }
                } else if ((attrs & 0x2a0) != 0) {
                    char fullPath[0x104];
                    FormatTextBuffer(fullPath, 0x104, "%s/%s", dirPath, iter.entryName);
                    result = lambda_aab07fd1_op_call(ctx, fullPath);
                }
            }
        }
    }
    BSSystemDir_dtor(&iter);
    return result;
}
}   // namespace f4m_140b760e0

// @f4 0x140b76280
// BSSystemDir::ForEachFile<<lambda_e7ce949c65c3367ae9684deb9dd4b73b> >   bssystemdir.h:94
namespace f4m_140b76290 {
struct DirEntryIter_140b76290 {
    uint64_t stateStorage[34];
    uint32_t fileAttributes;
    uint32_t metadataFields[10];
    char entryName[0x104];
    uint32_t tailFields[5];
    uint32_t errorCode;
    uint32_t alignTail;
};

struct DirPathBuf_140b76290 {
    char inlineChars[0x108];
    const char* dataPtr;
    uint32_t length;
};

extern void BSSystemDir_ctor(DirEntryIter_140b76290* self, const char* path);
extern uint32_t BSSystemDir_NextEntry(DirEntryIter_140b76290* self, bool* outDone);
extern void BSSystemDir_dtor(DirEntryIter_140b76290* self);
extern void FilePathUtilities_Join(const char* dir, const char* sub, DirPathBuf_140b76290* outPath);
extern int FormatTextBuffer(char* dst, size_t dstSize, const char* fmt, ...);
extern int lambda_e7ce949c_op_call(void* ctx, const char* path);

static inline bool TestFileAttrBit(uint32_t attrs, uint32_t bit) {
    return ((attrs >> bit) & 1u) != 0;
}

// src: reasoned name (recursive directory entry walker with per-file callback)
int WalkDirectoryEntries_140b76290(const char* dirPath, void* ctx, bool recurse) {
    int result = 1;
    DirEntryIter_140b76290 iter;
    BSSystemDir_ctor(&iter, dirPath);
    if (iter.errorCode == 0) {
        bool done = false;
        while (result == 1 && !done && iter.errorCode == 0) {
            if (BSSystemDir_NextEntry(&iter, &done) == 0 && !done) {
                uint32_t attrs = iter.fileAttributes;
                if (TestFileAttrBit(attrs, 4) && recurse) {
                    if (_stricmp(iter.entryName, ".") != 0 && _stricmp(iter.entryName, "..") != 0) {
                        DirPathBuf_140b76290 subBuf;
                        subBuf.dataPtr = 0;
                        subBuf.length = 0;
                        FilePathUtilities_Join(dirPath, iter.entryName, &subBuf);
                        const char* subPath = subBuf.dataPtr ? subBuf.dataPtr : "";
                        result = WalkDirectoryEntries_140b76290(subPath, ctx, true);
                    }
                } else if ((attrs & 0x2a0) != 0) {
                    char fullPath[0x104];
                    FormatTextBuffer(fullPath, 0x104, "%s/%s", dirPath, iter.entryName);
                    result = lambda_e7ce949c_op_call(ctx, fullPath);
                }
            }
        }
    }
    BSSystemDir_dtor(&iter);
    return result;
}
}   // namespace f4m_140b76290

// @f4 0x140b76430
// std::_Allocate<std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> const &),0>,std::allocator   xmemory0:22
namespace f4m_140b76440 {
// std_Allocate: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_140b76440 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_140b76440(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_140b76440* std_Allocate(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_140b76440) < a_count ||
               (block = HeapAllocate_140b76440(a_count * sizeof(Item_140b76440))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_140b76440*>(block);
}
}   // namespace f4m_140b76440

// @f4 0x140b764a0
// std::_Allocate<std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSUserContent const &),0>,std::allocator<std::_Func_class<void,enum BSPl   xmemory0:22
namespace f4m_140b764b0 {
// std_Allocate_2: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_140b764b0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_140b764b0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_140b764b0* std_Allocate_2(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_140b764b0) < a_count ||
               (block = HeapAllocate_140b764b0(a_count * sizeof(Item_140b764b0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_140b764b0*>(block);
}
}   // namespace f4m_140b764b0

// @f4 0x140b76750
// BSTArray<ModManager::AsyncModRequest *,BSTArrayHeapAllocator>::BSTArray<ModManager::AsyncModRequest *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140b76760 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140b76760

// @f4 0x140b76770
// BSTArray<ModManager::DownloadImageRequest *,BSTArrayHeapAllocator>::BSTArray<ModManager::DownloadImageRequest *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140b76780 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140b76780

// @f4 0x140b76790
// BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator>::BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_140b767a0 {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor10ByteEntries_140b767a0(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, count, 0x10);
    return fields;
}
}   // namespace f4m_140b767a0

// @f4 0x140b767f0
// BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator>::BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140b76800 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140b76800

// @f4 0x140b76810
// BSTArray<BSPlatform::BSUserContent::ReleaseNote,BSTArrayHeapAllocator>::BSTArray<BSPlatform::BSUserContent::ReleaseNote,BSTArrayHeapAllocator>   bstarray.inl:102
namespace f4m_140b76820 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140b76820Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.
// src: f4decomp_symbols.json
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown140b76820Functor& functor, uint32_t count, uint32_t itemSize);

// A heap string (BSStringT<char>).  src: PC_PDB_2019 (layout)
struct Unknown140b76820String {
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

namespace BSPlatform {
namespace BSUserContent {

// The release notes of a piece of user content.  src: PC_PDB_2019 (layout)
class ReleaseNote {
public:
    Unknown140b76820String sDescription;
    Unknown140b76820String sVersionName;
    Unknown140b76820String sPublished;
    Unknown140b76820String sUpdated;
    Unknown140b76820String sId;
    int iVersion;
};

}
}

// A BSTArray<BSPlatform::BSUserContent::ReleaseNote> on the heap allocator.  src: PC_PDB_2019 0x140b76820
class Unknown140b76820 {
public:
    // The copy constructor.  src: PC_PDB_2019 0x140b76820
    Unknown140b76820* BSTArray_ctor_4(const Unknown140b76820& aCopy);

    // ConstructItems: copy-constructs count items at index.  src: PC_PDB_2019 0x140b753a0
    void BSTArray_ConstructItems(uint32_t index, uint32_t count, const BSPlatform::BSUserContent::ReleaseNote& item);

    const BSPlatform::BSUserContent::ReleaseNote* begin() const
    {
        const BSPlatform::BSUserContent::ReleaseNote* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = static_cast<const BSPlatform::BSUserContent::ReleaseNote*>(allocator.data);
        }
        return first;
    }
    const BSPlatform::BSUserContent::ReleaseNote* end() const
    {
        const BSPlatform::BSUserContent::ReleaseNote* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const BSPlatform::BSUserContent::ReleaseNote*>(allocator.data) + base.size;
        }
        return last;
    }

    void InitialReserve(uint32_t count)
    {
        Unknown140b76820Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(BSPlatform::BSUserContent::ReleaseNote));
    }

    void Add(const BSPlatform::BSUserContent::ReleaseNote& item)
    {
        Unknown140b76820Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(BSPlatform::BSUserContent::ReleaseNote));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            BSTArray_ConstructItems(index, 1, item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Unknown140b76820* Unknown140b76820::BSTArray_ctor_4(const Unknown140b76820& aCopy)
{
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
    InitialReserve(aCopy.base.size);
    const BSPlatform::BSUserContent::ReleaseNote* item = aCopy.begin();
    const BSPlatform::BSUserContent::ReleaseNote* last = aCopy.end();
    for (; item != last; ++item) {
        Add(*item);
    }
    return this;
}
}   // namespace f4m_140b76820

// @f4 0x140b76900
// BSTArray<enum BSPlatform::BNetPlatform,BSTArrayHeapAllocator>::BSTArray<enum BSPlatform::BNetPlatform,BSTArrayHeapAllocator>   bstarray.inl:102
namespace f4m_140b76910 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140b76910Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class Unknown140b76910;

void BSTArrayHeapAllocator_ctor(Unknown140b76910* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown140b76910Functor& functor, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown140b76910Iterator {
public:
    explicit Unknown140b76910Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown140b76910Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140b76910Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of 32-bit values on the heap allocator.
class Unknown140b76910 {
public:
    Unknown140b76910(const Unknown140b76910& other);

    Unknown140b76910Iterator<const uint32_t> begin() const
    {
        const uint32_t* first = nullptr;
        if (base.size) {
            first = static_cast<const uint32_t*>(allocator.data);
        }
        return Unknown140b76910Iterator<const uint32_t>(first);
    }
    Unknown140b76910Iterator<const uint32_t> end() const
    {
        const uint32_t* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const uint32_t*>(allocator.data) + base.size;
        }
        return Unknown140b76910Iterator<const uint32_t>(last);
    }

    void Reserve(uint32_t count)
    {
        Unknown140b76910Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, 4);
        functor.vtable = DAT_142c496c8;
    }

    void Push(const uint32_t& item)
    {
        Unknown140b76910Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 4);
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            new (static_cast<uint32_t*>(allocator.data) + index) uint32_t(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Copies another array: reserves its count, then adds its items one by one.
Unknown140b76910::Unknown140b76910(const Unknown140b76910& other)
{
    BSTArrayHeapAllocator_ctor(this);
    BSTArrayBase_ctor(&base);
    Reserve(other.base.size);
    for (auto& item : other) {
        Push(item);
    }
}
}   // namespace f4m_140b76910

// @f4 0x140b769f0
// BSTArray<enum BSPlatform::BSUserContent::DLC,BSTArrayHeapAllocator>::BSTArray<enum BSPlatform::BSUserContent::DLC,BSTArrayHeapAllocator>   bstarray.inl:102
namespace f4m_140b76a00 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140b76a00Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class Unknown140b76a00;

void BSTArrayHeapAllocator_ctor(Unknown140b76a00* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown140b76a00Functor& functor, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown140b76a00Iterator {
public:
    explicit Unknown140b76a00Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown140b76a00Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140b76a00Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of 32-bit values on the heap allocator.
class Unknown140b76a00 {
public:
    Unknown140b76a00(const Unknown140b76a00& other);

    Unknown140b76a00Iterator<const uint32_t> begin() const
    {
        const uint32_t* first = nullptr;
        if (base.size) {
            first = static_cast<const uint32_t*>(allocator.data);
        }
        return Unknown140b76a00Iterator<const uint32_t>(first);
    }
    Unknown140b76a00Iterator<const uint32_t> end() const
    {
        const uint32_t* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const uint32_t*>(allocator.data) + base.size;
        }
        return Unknown140b76a00Iterator<const uint32_t>(last);
    }

    void Reserve(uint32_t count)
    {
        Unknown140b76a00Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, 4);
        functor.vtable = DAT_142c496c8;
    }

    void Push(const uint32_t& item)
    {
        Unknown140b76a00Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 4);
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            new (static_cast<uint32_t*>(allocator.data) + index) uint32_t(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Copies another array: reserves its count, then adds its items one by one.
Unknown140b76a00::Unknown140b76a00(const Unknown140b76a00& other)
{
    BSTArrayHeapAllocator_ctor(this);
    BSTArrayBase_ctor(&base);
    Reserve(other.base.size);
    for (auto& item : other) {
        Push(item);
    }
}
}   // namespace f4m_140b76a00

// @f4 0x140b76ae0
// BSTArray<enum BSPlatform::BSUserContent::DLC,BSTArrayHeapAllocator>::BSTArray<enum BSPlatform::BSUserContent::DLC,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_140b76af0 {
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void* DAT_142c4a948;

struct BSTArray_1400a7ca0 {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
    void* allocator;
};

extern "C" BSTArray_1400a7ca0* BSTArray_ctor_5(BSTArray_1400a7ca0* self, uint32_t count)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->size);
    struct {
        void* vtable;
        void* allocator;
    } functor;
    functor.vtable = &DAT_142c4a948;
    functor.allocator = self;
    BSTArrayBase_InitialReserve(&self->size, &functor, count, 4);
    return self;
}
}   // namespace f4m_140b76af0

// @f4 0x140b76d10
// BSPlatform::BSUserContent::BSUserContent
namespace f4m_140b76d20 {
struct CreationText {

  char *data;
  unsigned short length, capacity;
  void BSStringT_Set(const char *value, unsigned length);
  CreationText(const CreationText &other) throw()
      : data(0), length(0), capacity(0) {
    BSStringT_Set(other.data ? other.data : "", 0);
  }
};

struct CreationFileList {
  BSTArrayHeapAllocator storage;
  BSTArrayBase count;
  void BSTArray_ctor_6(const CreationFileList &other);
  CreationFileList(const CreationFileList &other) throw() {
    BSTArray_ctor_6(other);
  }
};
struct CreationCategoryList {
  BSTArrayHeapAllocator storage;
  BSTArrayBase count;
  void BSTArray_ctor_7(const CreationCategoryList &other);
  CreationCategoryList(const CreationCategoryList &other) throw() {
    BSTArray_ctor_7(other);
  }
};

struct CreationImageList {
  BSTArrayHeapAllocator storage;
  BSTArrayBase count;
  void BSTArray_ctor_8(const CreationImageList &other);
  CreationImageList(const CreationImageList &other) throw() {
    BSTArray_ctor_8(other);
  }
};
struct CreationAttachmentList {
  BSTArrayHeapAllocator storage;
  BSTArrayBase count;
  void BSTArray_ctor_9(const CreationAttachmentList &other);
  CreationAttachmentList(const CreationAttachmentList &other) throw() {
    BSTArray_ctor_9(other);
  }
};
struct CreationVersionList {
  BSTArrayHeapAllocator storage;
  BSTArrayBase count;
  void BSTArray_ctor_4(const CreationVersionList &other);
  CreationVersionList(const CreationVersionList &other) throw() {
    BSTArray_ctor_4(other);
  }
};

struct ReleaseInfo {
  CreationText version;
  unsigned __int64 published;
};
struct CreationEntry {
  unsigned char type;
  CreationText title;
  CreationText description;
  CreationText author;
  CreationText identifier;
  CreationText thumbnail;
  unsigned category;
  unsigned revision;
  bool enabled;
  bool available;
  bool featured;
  CreationText platform;
  unsigned rating;
  unsigned ratingCount;
  unsigned price;
  unsigned __int64 contentId;
  unsigned credits;
  unsigned size;
  unsigned downloads;
  unsigned endorsements;
  unsigned major;
  unsigned minor;
  unsigned patch;
  ReleaseInfo release;
  CreationFileList files;
  CreationImageList images;
  CreationCategoryList categories;
  CreationCategoryList tags;
  CreationAttachmentList attachments;
  CreationVersionList versions;
  CreationEntry(const CreationEntry &);
};
// src: REASONED, creation catalog entry with version and publication metadata.
CreationEntry::CreationEntry(const CreationEntry &other)
    : type(other.type), title(other.title), description(other.description),
      author(other.author), identifier(other.identifier),
      thumbnail(other.thumbnail), category(other.category),
      revision(other.revision), enabled(other.enabled),
      available(other.available), featured(other.featured),
      platform(other.platform), rating(other.rating),
      ratingCount(other.ratingCount), price(other.price),
      contentId(other.contentId), credits(other.credits), size(other.size),
      downloads(other.downloads), endorsements(other.endorsements),
      major(other.major), minor(other.minor), patch(other.patch),
      release(other.release), files(other.files), images(other.images),
      categories(other.categories), tags(other.tags),
      attachments(other.attachments), versions(other.versions) {}
}   // namespace f4m_140b76d20

// @f4 0x140b76f80
// ModManager::CategorySearchRequest::CategorySearchRequest   mainmenu_modmanager.cpp:649
namespace f4m_140b76f90 {
struct ArrayHeap;
struct ArrayCount;
struct Query;
struct Callback;
void BSTArrayHeapAllocator_ctor(ArrayHeap* heap) throw();
void BSTArrayBase_ctor(ArrayCount* count) throw();

// src: RTTI ModManager::CategorySearchRequest
extern void* DAT_142d204c8[];

// src: BSTArray.h note
struct ArrayHeap {
    void* data;
    uint32_t capacity;
    ArrayHeap() { BSTArrayHeapAllocator_ctor(this); }
};

// src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ArrayCount() { BSTArrayBase_ctor(this); }
};

// src: reasoned name
struct Array {
    ArrayHeap heap;
    ArrayCount count;
};

// The base request: query, category, request code and callback.  src: reasoned name
struct Request {
    void** vtable;
    Query* query;
    int category;
    uint32_t code;
    Callback* callback;
    Request(int c, Query* q, Callback* cb) : query(q), category(c), code(0x145), callback(cb) {}
};

// src: RTTI ModManager::CategorySearchRequest
struct CategorySearchRequestHead : Request {
    CategorySearchRequestHead(int c, Query* q, Callback* cb) : Request(c, q, cb) { vtable = DAT_142d204c8; }
};

// src: RTTI ModManager::CategorySearchRequest
struct CategorySearchRequest : CategorySearchRequestHead {
    uint32_t page;
    Array results;

    CategorySearchRequest(int category, Query* query, Callback* callback);
};

CategorySearchRequest::CategorySearchRequest(int category, Query* query, Callback* callback)
    : CategorySearchRequestHead(category, query, callback), page(0)
{
}
}   // namespace f4m_140b76f90

// @f4 0x140b77070
// ModManager::DeleteMod_ConfirmCallback::DeleteMod_ConfirmCallback   mainmenu_modmanager.cpp:3749
namespace f4m_140b77080 {
extern void* DAT_142d20a18[];

void Value_ObjectInterface_ObjectAddRef(void* first, void* second, void* third);

struct Handle_140b77080
{
    void* unk00;                       
    uint32_t flags;                    
    uint32_t unk0C;                    
    void* unk10;                       
    void* unk18;                       
};

struct Object_140b77080
{
    void* vptr;                        
    uint32_t unk08;                    
    uint32_t unk0C;                    
    Handle_140b77080 handle;           
};

Object_140b77080* ModManager_DeleteMod_ConfirmCallback_ctor(Object_140b77080* self, Handle_140b77080* source)
{
    self->unk08 = 0;
    (&self->vptr)[0] = DAT_142d20a18;
    Handle_140b77080* handle = &self->handle;
    handle->unk00 = 0;
    handle->flags = source->flags;
    (&handle->unk10)[0] = source->unk10;
    handle->unk18 = source->unk18;
    if ((uint8_t)(source->flags >> 6) & 1)
    {
        void* object = source->unk00;
        handle->unk00 = object;
        Value_ObjectInterface_ObjectAddRef(object, handle, handle->unk10);
    }
    return self;
}
}   // namespace f4m_140b77080

// @f4 0x140b77140
// ModManager::DownloadedTextureData::DownloadedTextureData   mainmenu_modmanager.cpp:394
namespace f4m_140b77150 {
// A texture the game gives to Scaleform movies by name.  src: PC_PDB_2019 (class name)
class BSScaleformExternalTexture {
public:
    // src: PC_PDB_2019 (bound names)
    BSScaleformExternalTexture();
    ~BSScaleformExternalTexture();

    void* pad00[3];
};

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // A texture downloaded for the menu.  src: PC_PDB_2019 (class name and layout)
    class DownloadedTextureData {
    public:
        // How the texture is used.  src: PC_PDB_2019 (enum name); values src: reasoned
        enum USAGE {
            kFreed = 3,
        };

        // src: PC_PDB_2019 (bound name)
        DownloadedTextureData();

        BSScaleformExternalTexture _SFTexture;  // +00
        USAGE _Usage;                           // +18
        unsigned int _UserCount;                // +1C
        unsigned int _CurrAge;                  // +20
    };
}

// An empty texture slot, not used by anything.  src: PC_PDB_2019 0x140b77150
ModManager::DownloadedTextureData::DownloadedTextureData() : _Usage(kFreed), _UserCount(0), _CurrAge(0)
{
}
}   // namespace f4m_140b77150

// @f4 0x140b77170
// ModManager::GetDependencyRequest::GetDependencyRequest   mainmenu_modmanager.cpp:668
namespace f4m_140b77180 {
struct Object;

struct Member20_Object
{
	char data[0x160];
};

struct Member180_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
	unsigned __int64 u18;
	Member20_Object k20;
	Member180_Object k180;
};

extern void* DAT_142d204d8[];
extern void* DAT_142d204e8[];
void BSPlatform_BSUserContent_ctor(void*);
void BSPlatform_BSUserContent_ctor_2(void*, unsigned __int64);
void BSPlatform_BSUserContent_dtor(unsigned __int64);

Object* ModManager_GetDependencyRequest_ctor(Object* apThis, unsigned int auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	apThis->u8 = auiArg2;
	apThis->u18 = auiArg4;
	apThis->u10 = (unsigned int)auiArg1;
	apThis->u14 = 0x145;
	apThis->pVtable = DAT_142d204d8;
	BSPlatform_BSUserContent_ctor(&apThis->k20);
	apThis->pVtable = DAT_142d204e8;
	BSPlatform_BSUserContent_ctor_2(&apThis->k180, auiArg3);
	BSPlatform_BSUserContent_dtor(auiArg3);
	return apThis;
}
}   // namespace f4m_140b77180

// @f4 0x140b771e0
// ModManager::GetDetailsRequest::GetDetailsRequest   mainmenu_modmanager.cpp:659
namespace f4m_140b771f0 {
void BSPlatform_BSUserContent_ctor(char*);
extern char DAT_142d204d8[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* ModManager_GetDetailsRequest_ctor(char* arg0, uint32_t arg1, char* arg2, char* arg3)
{
    *reinterpret_cast<char**>((arg0 + 0x8)) = arg2;
    *reinterpret_cast<uint32_t*>((arg0 + 0x10)) = arg1;
    *reinterpret_cast<uint32_t*>((arg0 + 0x14)) = 0x145;
    *reinterpret_cast<char**>((arg0 + 0x18)) = arg3;
    *reinterpret_cast<char**>(arg0) = DAT_142d204d8;
    BSPlatform_BSUserContent_ctor((arg0 + 0x20));
    return arg0;
}
}   // namespace f4m_140b771f0

// @f4 0x140b77260
// BSPlatform::BSUserContent::ReleaseNote::ReleaseNote
namespace f4m_140b77270 {
extern "C" void BSStringT_Set(void* self, const char* str, uint32_t flags);
extern "C" const char DAT_142c4bb83;

struct Src_140b77270 {
    uint8_t unk00[0x50];
    uint32_t unk50;
};

struct Dst_140b77270 {
    uint8_t unk00[0x50];
    uint32_t unk50;
};

extern "C" Dst_140b77270* BSUserContent_ReleaseNote_ctor(Dst_140b77270* self, Src_140b77270* src)
{
    const char* empty = &DAT_142c4bb83;

    *reinterpret_cast<void**>(self) = nullptr;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 8) = 0;
    const char* s0 = *reinterpret_cast<const char**>(src);
    BSStringT_Set(self, s0 != nullptr ? s0 : empty, 0);

    uint8_t* p10 = reinterpret_cast<uint8_t*>(self) + 0x10;
    *reinterpret_cast<void**>(p10) = nullptr;
    *reinterpret_cast<uint32_t*>(p10 + 8) = 0;
    const char* s1 = *reinterpret_cast<const char**>(reinterpret_cast<uint8_t*>(src) + 0x10);
    BSStringT_Set(p10, s1 != nullptr ? s1 : empty, 0);

    uint8_t* p20 = reinterpret_cast<uint8_t*>(self) + 0x20;
    *reinterpret_cast<void**>(p20) = nullptr;
    *reinterpret_cast<uint32_t*>(p20 + 8) = 0;
    const char* s2 = *reinterpret_cast<const char**>(reinterpret_cast<uint8_t*>(src) + 0x20);
    BSStringT_Set(p20, s2 != nullptr ? s2 : empty, 0);

    uint8_t* p30 = reinterpret_cast<uint8_t*>(self) + 0x30;
    *reinterpret_cast<void**>(p30) = nullptr;
    *reinterpret_cast<uint32_t*>(p30 + 8) = 0;
    const char* s3 = *reinterpret_cast<const char**>(reinterpret_cast<uint8_t*>(src) + 0x30);
    BSStringT_Set(p30, s3 != nullptr ? s3 : empty, 0);

    uint8_t* p40 = reinterpret_cast<uint8_t*>(self) + 0x40;
    *reinterpret_cast<void**>(p40) = nullptr;
    *reinterpret_cast<uint32_t*>(p40 + 8) = 0;
    const char* s4 = *reinterpret_cast<const char**>(reinterpret_cast<uint8_t*>(src) + 0x40);
    BSStringT_Set(p40, s4 != nullptr ? s4 : empty, 0);

    self->unk50 = src->unk50;
    return self;
}
}   // namespace f4m_140b77270

// @f4 0x140b77340
// ModManager::ReportMod_CategoryCallback::ReportMod_CategoryCallback   mainmenu_modmanager.cpp:2018
namespace f4m_140b77350 {
namespace Scaleform { namespace GFx {
class Value
{
public:
    class ObjectInterface
    {
    public:
        void ObjectAddRef(Value* val, void* pobj);
    };

    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue())
            AcquireManagedValue(src);
    }

    bool IsManagedValue() const { return (Type >> 6) & 1; }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    union ValueUnion { double NValue; void* pData; const char* pString; } mValue;
    uint64_t DataAux;
};
}}

struct CallbackRefCount
{
    CallbackRefCount() : uiRefCount(0) {}
    uint32_t uiRefCount;
};

namespace ModManager {
class ReportMod_CategoryCallback : public CallbackRefCount
{
public:
    ReportMod_CategoryCallback(const Scaleform::GFx::Value& aReportMod);
    virtual ~ReportMod_CategoryCallback();

    Scaleform::GFx::Value kReportMod;
};

// src: PC_PDB_2019 0x140b77350
ReportMod_CategoryCallback::ReportMod_CategoryCallback(const Scaleform::GFx::Value& aReportMod) : kReportMod(aReportMod)
{
}
}
}   // namespace f4m_140b77350

// @f4 0x140b773a0
// ModManager::ReportMod_ConfirmCallback::ReportMod_ConfirmCallback   mainmenu_modmanager.cpp:2039
namespace f4m_140b773b0 {
// ModManager::ReportMod_ConfirmCallback's constructor: the intrusive reference count is zeroed,
// then the derived vtable is installed and the Scaleform value argument is copied, taking a managed
// reference through its object interface when the value is a managed type.
// src: RTTI (??_7ReportMod_ConfirmCallback@ModManager@@6B@)

struct Value140b773b0;

// Scaleform object interface of a managed value.
struct ObjectInterface140b773b0 {
    void Value_ObjectInterface_ObjectAddRef(Value140b773b0* value, void* data);   // add a reference to the managed object
};

// Scaleform value: object interface, type tag, payload, auxiliary data.
struct Value140b773b0 {
    Value140b773b0(const Value140b773b0& src)
        : objectInterface(0), type(src.type), data(src.data), dataAux(src.dataAux)
    {
        if (src.IsManaged()) {
            objectInterface = src.objectInterface;
            objectInterface->Value_ObjectInterface_ObjectAddRef(this, data.pData);
        }
    }

    bool IsManaged() const { return ((type >> 6) & 1) != 0; }

    ObjectInterface140b773b0* objectInterface;   // 00
    uint32_t type;                               // 08
    union {
        void* pData;
        double number;
        int32_t int32;
        uint32_t uint32;
        bool boolean;
        const char* string;
    } data;                                      // 10
    uint64_t dataAux;                            // 18
};

// Intrusive reference count.
struct RefCounted140b773b0 {
    RefCounted140b773b0() : refCount(0) {}

    uint32_t refCount;   // 00
};

// Reference-counted message-box callback base; the count sits after the vtable pointer.
struct MessageBoxCallback140b773b0 : public RefCounted140b773b0 {
    virtual void Run(uint8_t button) = 0;
};

namespace ModManager {

struct ReportMod_ConfirmCallback : public MessageBoxCallback140b773b0 {
    ReportMod_ConfirmCallback(const Value140b773b0& a_value);
    virtual void Run(uint8_t button);

    Value140b773b0 value;   // 10
};

ReportMod_ConfirmCallback::ReportMod_ConfirmCallback(const Value140b773b0& a_value) : value(a_value) {}


}
}   // namespace f4m_140b773b0

// @f4 0x140b774e0
// BSTArray<ModManager::AsyncModRequest *,BSTArrayHeapAllocator>::~BSTArray<ModManager::AsyncModRequest *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140b774f0 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BSTArray_dtor_2(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_140b774f0

// @f4 0x140b77520
// BSTArray<ModManager::DownloadImageRequest *,BSTArrayHeapAllocator>::~BSTArray<ModManager::DownloadImageRequest *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140b77530 {
struct ModManager_DownloadImageRequest;  // ModManager::DownloadImageRequest
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<ModManager::DownloadImageRequest*, BSTArrayHeapAllocator>
struct ModManager_DownloadImageRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void ModManager_DownloadImageRequestPtrArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140b77530

// @f4 0x140b77560
// BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator>::~BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140b77570 {
extern void BSPlatform_BSUserContent_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_dtor_4(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSPlatform_BSUserContent_dtor(data);
                data += 0x158;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_140b77570

// @f4 0x140b775d0
// BSTArray<BSPlatform::BSUserContent::ReleaseNote,BSTArrayHeapAllocator>::~BSTArray<BSPlatform::BSUserContent::ReleaseNote,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140b775e0 {
extern void BSUserContent_ReleaseNote_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_dtor_5(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSUserContent_ReleaseNote_dtor(data);
                data += 0x58;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_140b775e0

// @f4 0x140b77640
// BSTArray<enum BSPlatform::BNetPlatform,BSTArrayHeapAllocator>::~BSTArray<enum BSPlatform::BNetPlatform,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140b77650 {
struct BSPlatform_BNetPlatform;  // BSPlatform::BNetPlatform
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSPlatform::BNetPlatform, BSTArrayHeapAllocator>
struct BSPlatform_BNetPlatformArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_6();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSPlatform_BNetPlatformArray::BSTArray_dtor_6()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140b77650

// @f4 0x140b77680
// BSTArray<enum BSPlatform::BSUserContent::DLC,BSTArrayHeapAllocator>::~BSTArray<enum BSPlatform::BSUserContent::DLC,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140b77690 {
struct BSPlatform_BSUserContent_DLC;  // BSPlatform::BSUserContent::DLC
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator>
struct BSPlatform_BSUserContent_DLCArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_7();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSPlatform_BSUserContent_DLCArray::BSTArray_dtor_7()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140b77690

// @f4 0x140b77790
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::~_Func_class<void,enum BS   functional:516
namespace f4m_140b777a0 {
struct Callable
{
    virtual void Copy();
    virtual void Move();
    virtual void Invoke();
    virtual void TargetType();
    virtual void DeleteThis(bool deallocate);
};

struct FunctionStorage
{
    void* inlineStorage[3];
    Callable* callable;
};

void std_Func_class_dtor(FunctionStorage* storage)
{
    Callable* callable = storage->callable;
    if (callable)
    {
        callable->DeleteThis(callable != reinterpret_cast<Callable*>(storage->inlineStorage));
        storage->callable = 0;
    }
}
}   // namespace f4m_140b777a0

// @f4 0x140b777c0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSUserContent const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::~_Func_class<void,enum BSPlatform::BNetResult,unsigned __   functional:516
namespace f4m_140b777d0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_2(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140b777d0

// @f4 0x140b77810
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> const &)>::~function<void __cdecl(enum BSPlatform::BNetResult,unsigned   functional:637
namespace f4m_140b77820 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor();
};

void ObjectStub::std_function_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_140b77820

// @f4 0x140b77860
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSUserContent const &)>::~function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSUserConte   functional:637
namespace f4m_140b77870 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor_2();
};

void ObjectStub::std_function_dtor_2()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_140b77870

// @f4 0x140b778c0
// BSPlatform::BSUserContent::~BSUserContent
namespace f4m_140b778d0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct BSUserContent;
struct Object2_140b778d0;

struct BSUserContent
{
    ~BSUserContent();
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    void* m28; // +0x28
    uint8_t pad30[0x8];
    void* m38; // +0x38
    uint8_t pad40[0x8];
    void* m48; // +0x48
    uint8_t pad50[0x18];
    void* m68; // +0x68
    uint8_t pad70[0x40];
    void* mb0; // +0xb0
    uint8_t padb8[0x10];
    unsigned char mc8; // +0xc8
    uint8_t padc9[0x17];
    void* me0; // +0xe0
    uint8_t pade8[0x8];
    int mf0; // +0xf0
    uint8_t padf4[0x4];
    unsigned char mf8; // +0xf8
    uint8_t padf9[0x17];
    unsigned char m110; // +0x110
    uint8_t pad111[0x17];
    void* m128; // +0x128
    uint8_t pad130[0x8];
    int m138; // +0x138
    uint8_t pad13c[0x4];
    unsigned char m140; // +0x140
};

struct Object2_140b778d0
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* BSTArray_dtor(void*);
void* BSTArray_dtor_8(void*);
void* BSUserContent_ReleaseNote_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);

// src: PC_PDB_2019 0x140b778d0
BSUserContent::~BSUserContent()
{
    Object2_140b778d0* sub = (Object2_140b778d0*)&this->m140;
    void* value9 = sub->m0;
    if (sub->m0 != 0)
    {
        void* value7 = sub->m0;
        if (sub->m10 != 0)
        {
            void* value2 = sub->m0;
            int value3 = sub->m10;
            void* cur = value2;
            unsigned __int64 cur2 = (unsigned int)value3;
            do
            {
                BSUserContent_ReleaseNote_dtor(cur);
                cur = (uint8_t*)cur + 0x58;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value7 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(sub);
        sub->m10 = 0;
        value9 = value7;
    }
    BSTArrayBase_dtor(&sub->m10);
    BSTArrayHeapAllocator_dtor(sub);
    if (this->m128 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&this->m128);
        this->m138 = 0;
    }
    BSTArrayBase_dtor(&this->m138);
    BSTArrayHeapAllocator_dtor(&this->m128);
    BSTArray_dtor(&this->m110);
    BSTArray_dtor(&this->mf8);
    if (this->me0 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&this->me0);
        this->mf0 = 0;
    }
    BSTArrayBase_dtor(&this->mf0);
    BSTArrayHeapAllocator_dtor(&this->me0);
    BSTArray_dtor_8(&this->mc8);
    void* value25 = this->mb0;
    if (this->mb0 != 0)
    {
        void* value23 = this->mb0;
        if (DAT_1438cce00 != 2)
        {
            void* value21 = this->mb0;
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            value23 = value21;
        }
        MemoryManager_Deallocate(DAT_1438cc980, value23, 0);
        this->mb0 = 0;
        value25 = value23;
    }
    void* value30 = this->m68;
    if (this->m68 != 0)
    {
        void* value28 = this->m68;
        if (DAT_1438cce00 != 2)
        {
            void* value26 = this->m68;
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            value28 = value26;
        }
        MemoryManager_Deallocate(DAT_1438cc980, value28, 0);
        this->m68 = 0;
        value30 = value28;
    }
    void* value35 = this->m48;
    if (this->m48 != 0)
    {
        void* value33 = this->m48;
        if (DAT_1438cce00 != 2)
        {
            void* value31 = this->m48;
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            value33 = value31;
        }
        MemoryManager_Deallocate(DAT_1438cc980, value33, 0);
        this->m48 = 0;
        value35 = value33;
    }
    void* value40 = this->m38;
    if (this->m38 != 0)
    {
        void* value38 = this->m38;
        if (DAT_1438cce00 != 2)
        {
            void* value36 = this->m38;
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            value38 = value36;
        }
        MemoryManager_Deallocate(DAT_1438cc980, value38, 0);
        this->m38 = 0;
        value40 = value38;
    }
    void* value45 = this->m28;
    if (this->m28 != 0)
    {
        void* value43 = this->m28;
        if (DAT_1438cce00 != 2)
        {
            void* value41 = this->m28;
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            value43 = value41;
        }
        MemoryManager_Deallocate(DAT_1438cc980, value43, 0);
        this->m28 = 0;
        value45 = value43;
    }
    void* value50 = this->m18;
    if (this->m18 != 0)
    {
        void* value48 = this->m18;
        if (DAT_1438cce00 != 2)
        {
            void* value46 = this->m18;
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            value48 = value46;
        }
        MemoryManager_Deallocate(DAT_1438cc980, value48, 0);
        this->m18 = 0;
        value50 = value48;
    }
    void* value55 = this->m8;
    if (this->m8 != 0)
    {
        void* value53 = this->m8;
        if (DAT_1438cce00 != 2)
        {
            void* value51 = this->m8;
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            value53 = value51;
        }
        MemoryManager_Deallocate(DAT_1438cc980, value53, 0);
        this->m8 = 0;
        value55 = value53;
    }
}
}   // namespace f4m_140b778d0

// @f4 0x140b77b70
// ModManager::CategorySearchRequest::~CategorySearchRequest   mainmenu_modmanager.cpp:650
namespace f4m_140b77b80 {
void BSTArray_dtor_4(void* member);
extern char DAT_142d204c8[];
extern char DAT_142d204a8[];

// src: reasoned name (a destructor body written out: stores its own vtable DAT_142d204c8, destroys the member at offset 0x28
// with BSTArray_dtor_4, then restores the base vtable DAT_142d204a8).
void ModManager_CategorySearchRequest_dtor(void** object)
{
    object[0] = DAT_142d204c8;
    BSTArray_dtor_4(reinterpret_cast<char*>(object) + 0x28);
    object[0] = DAT_142d204a8;
}
}   // namespace f4m_140b77b80

// @f4 0x140b77bc0
// ModManager::DeleteLibraryMod_ConfirmCallback::~DeleteLibraryMod_ConfirmCallback
namespace f4m_140b77bd0 {
// IMessageBoxCallback's vtable. src: RTTI (??_7IMessageBoxCallback@@6B@ at DAT_142c632f8)
extern const void* DAT_142c632f8;

struct MessageBoxValue;

// Scaleform-style object interface: releases a managed value's payload.
struct MessageBoxObjectInterface
{
	void Value_ObjectInterface_ObjectRelease(MessageBoxValue* a_value, void* a_data);
};

// Scaleform-style value: object interface, type tag (bit 6 = managed), payload.
struct MessageBoxValue
{
	MessageBoxObjectInterface* m_objectInterface;  // 00
	unsigned int               m_type;             // 08
	unsigned int               m_pad0C;            // 0C
	void*                      m_data;             // 10

	bool IsManaged() const { return (m_type >> 6) & 1; }

	void Clear()
	{
		if (IsManaged())
		{
			m_objectInterface->Value_ObjectInterface_ObjectRelease(this, m_data);
			m_objectInterface = 0;
		}
		m_type = 0;
	}
};

// A message box callback holding one value at +0x10.
struct MessageBoxValueCallback
{
	const void*     m_vtable;  // 00
	void*           m_unk08;   // 08
	MessageBoxValue m_value;   // 10

	void ModManager_DeleteLibraryMod_ConfirmCallback_dtor();
};

// Destructor body: release the value if it is managed, clear its type, then the base class's vtable.
void MessageBoxValueCallback::ModManager_DeleteLibraryMod_ConfirmCallback_dtor()
{
	m_value.Clear();
	m_vtable = &DAT_142c632f8;
}
}   // namespace f4m_140b77bd0

// @f4 0x140b77c10
// ModManager::DeleteMod_ConfirmCallback::~DeleteMod_ConfirmCallback
namespace f4m_140b77c20 {
// IMessageBoxCallback's vtable. src: RTTI (??_7IMessageBoxCallback@@6B@ at DAT_142c632f8)
extern const void* DAT_142c632f8;

struct MessageBoxValue;

// Scaleform-style object interface: releases a managed value's payload.
struct MessageBoxObjectInterface
{
	void Value_ObjectInterface_ObjectRelease(MessageBoxValue* a_value, void* a_data);
};

// Scaleform-style value: object interface, type tag (bit 6 = managed), payload.
struct MessageBoxValue
{
	MessageBoxObjectInterface* m_objectInterface;  // 00
	unsigned int               m_type;             // 08
	unsigned int               m_pad0C;            // 0C
	void*                      m_data;             // 10

	bool IsManaged() const { return (m_type >> 6) & 1; }

	void Clear()
	{
		if (IsManaged())
		{
			m_objectInterface->Value_ObjectInterface_ObjectRelease(this, m_data);
			m_objectInterface = 0;
		}
		m_type = 0;
	}
};

// A message box callback holding one value at +0x10.
struct MessageBoxValueCallback77c20
{
	const void*     m_vtable;  // 00
	void*           m_unk08;   // 08
	MessageBoxValue m_value;   // 10

	void ModManager_DeleteMod_ConfirmCallback_dtor();
};

// Destructor body: release the value if it is managed, clear its type, then the base class's vtable.
void MessageBoxValueCallback77c20::ModManager_DeleteMod_ConfirmCallback_dtor()
{
	m_value.Clear();
	m_vtable = &DAT_142c632f8;
}
}   // namespace f4m_140b77c20

// @f4 0x140b77c60
// ModManager::DownloadImageRequest::~DownloadImageRequest   mainmenu_modmanager.cpp:690
namespace f4m_140b77c70 {
extern uint8_t DAT_142d204a8[];
extern uint8_t DAT_142d204f8[];
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);

void ModManager_DownloadImageRequest_dtor(uint64_t *argument1)

{
  int64_t value1;
  
  *argument1 = (uint64_t)DAT_142d204f8;
  value1 = argument1[4];
  if (value1 != 0) {
    if (DAT_1438cce00 != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
    argument1[4] = 0;
    *argument1 = (uint64_t)DAT_142d204a8;
    return;
  }
  *argument1 = (uint64_t)DAT_142d204a8;
  return;
}
}   // namespace f4m_140b77c70

// @f4 0x140b77ce0
// ModManager::DownloadModRequest::~DownloadModRequest   mainmenu_modmanager.cpp:640
namespace f4m_140b77cf0 {
extern uint8_t DAT_142d204a8[];
extern uint8_t DAT_142d204b8[];
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);

void ModManager_DownloadModRequest_dtor(uint64_t *argument1)

{
  int64_t value1;
  
  *argument1 = (uint64_t)DAT_142d204b8;
  value1 = argument1[4];
  if (value1 != 0) {
    if (DAT_1438cce00 != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
    argument1[4] = 0;
    *argument1 = (uint64_t)DAT_142d204a8;
    return;
  }
  *argument1 = (uint64_t)DAT_142d204a8;
  return;
}
}   // namespace f4m_140b77cf0

// @f4 0x140b77d70
// ModManager::GetDependencyRequest::~GetDependencyRequest   mainmenu_modmanager.cpp:669
namespace f4m_140b77d80 {
uint64_t BSPlatform_BSUserContent_dtor(uint64_t);

extern unsigned char DAT_142d204e8[];
extern unsigned char DAT_142d204d8[];
extern unsigned char DAT_142d204a8[];

uint64_t ModManager_GetDependencyRequest_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 0x180) - 0x180) = reinterpret_cast<uintptr_t>(DAT_142d204e8);
    BSPlatform_BSUserContent_dtor((arg1 + 0x180));
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d204d8);
    BSPlatform_BSUserContent_dtor(arg1 + 0x20);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d204a8);
    return reinterpret_cast<uintptr_t>(DAT_142d204a8);
}
}   // namespace f4m_140b77d80

// @f4 0x140b77dc0
// ModManager::GetDetailsRequest::~GetDetailsRequest   mainmenu_modmanager.cpp:660
namespace f4m_140b77dd0 {
void BSPlatform_BSUserContent_dtor(void* member);
extern char DAT_142d204d8[];
extern char DAT_142d204a8[];

// src: reasoned name (a destructor body written out: stores its own vtable DAT_142d204d8, destroys the member at offset 0x20
// with BSPlatform_BSUserContent_dtor, then restores the base vtable DAT_142d204a8).
void ModManager_GetDetailsRequest_dtor(void** object)
{
    object[0] = DAT_142d204d8;
    BSPlatform_BSUserContent_dtor(reinterpret_cast<char*>(object) + 0x20);
    object[0] = DAT_142d204a8;
}
}   // namespace f4m_140b77dd0

// @f4 0x140b77e10
// BSPlatform::BSUserContent::ReleaseNote::~ReleaseNote
namespace f4m_140b77e20 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSUserContent_ReleaseNote_dtor(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x40));
    if (value1 != 0) {
        int value2 = DAT_1438cce00;
        if (value2 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value1, false);
        *reinterpret_cast<char**>((arg0 + 0x40)) = 0;
    }
    char* value5 = *reinterpret_cast<char**>((arg0 + 0x30));
    if (value5 != 0) {
        int value6 = DAT_1438cce00;
        if (value6 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value5, false);
        *reinterpret_cast<char**>((arg0 + 0x30)) = 0;
    }
    char* value9 = *reinterpret_cast<char**>((arg0 + 0x20));
    if (value9 != 0) {
        int value10 = DAT_1438cce00;
        if (value10 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value9, false);
        *reinterpret_cast<char**>((arg0 + 0x20)) = 0;
    }
    char* value13 = *reinterpret_cast<char**>((arg0 + 0x10));
    if (value13 != 0) {
        int value14 = DAT_1438cce00;
        if (value14 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value13, false);
        *reinterpret_cast<char**>((arg0 + 0x10)) = 0;
    }
    char* value17 = *reinterpret_cast<char**>(arg0);
    if (value17 != 0) {
        int value18 = DAT_1438cce00;
        if (value18 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value17, false);
        *reinterpret_cast<char**>(arg0) = 0;
    }
}
}   // namespace f4m_140b77e20

// @f4 0x140b77f60
// ModManager::ReportMod_CategoryCallback::~ReportMod_CategoryCallback
namespace f4m_140b77f70 {
// IMessageBoxCallback's vtable. src: RTTI (??_7IMessageBoxCallback@@6B@ at DAT_142c632f8)
extern const void* DAT_142c632f8;

struct MessageBoxValue;

// Scaleform-style object interface: releases a managed value's payload.
struct MessageBoxObjectInterface
{
	void Value_ObjectInterface_ObjectRelease(MessageBoxValue* a_value, void* a_data);
};

// Scaleform-style value: object interface, type tag (bit 6 = managed), payload.
struct MessageBoxValue
{
	MessageBoxObjectInterface* m_objectInterface;  // 00
	unsigned int               m_type;             // 08
	unsigned int               m_pad0C;            // 0C
	void*                      m_data;             // 10

	bool IsManaged() const { return (m_type >> 6) & 1; }

	void Clear()
	{
		if (IsManaged())
		{
			m_objectInterface->Value_ObjectInterface_ObjectRelease(this, m_data);
			m_objectInterface = 0;
		}
		m_type = 0;
	}
};

// A message box callback holding one value at +0x10.
struct MessageBoxValueCallback77f70
{
	const void*     m_vtable;  // 00
	void*           m_unk08;   // 08
	MessageBoxValue m_value;   // 10

	void ModManager_ReportMod_CategoryCallback_dtor();
};

// Destructor body: release the value if it is managed, clear its type, then the base class's vtable.
void MessageBoxValueCallback77f70::ModManager_ReportMod_CategoryCallback_dtor()
{
	m_value.Clear();
	m_vtable = &DAT_142c632f8;
}
}   // namespace f4m_140b77f70

// @f4 0x140b77fb0
// ModManager::ReportMod_ConfirmCallback::~ReportMod_ConfirmCallback
namespace f4m_140b77fc0 {
// IMessageBoxCallback's vtable. src: RTTI (??_7IMessageBoxCallback@@6B@ at DAT_142c632f8)
extern const void* DAT_142c632f8;

struct MessageBoxValue;

// Scaleform-style object interface: releases a managed value's payload.
struct MessageBoxObjectInterface
{
	void Value_ObjectInterface_ObjectRelease(MessageBoxValue* a_value, void* a_data);
};

// Scaleform-style value: object interface, type tag (bit 6 = managed), payload.
struct MessageBoxValue
{
	MessageBoxObjectInterface* m_objectInterface;  // 00
	unsigned int               m_type;             // 08
	unsigned int               m_pad0C;            // 0C
	void*                      m_data;             // 10

	bool IsManaged() const { return (m_type >> 6) & 1; }

	void Clear()
	{
		if (IsManaged())
		{
			m_objectInterface->Value_ObjectInterface_ObjectRelease(this, m_data);
			m_objectInterface = 0;
		}
		m_type = 0;
	}
};

// A message box callback holding one value at +0x10.
struct MessageBoxValueCallback77fc0
{
	const void*     m_vtable;  // 00
	void*           m_unk08;   // 08
	MessageBoxValue m_value;   // 10

	void ModManager_ReportMod_ConfirmCallback_dtor();
};

// Destructor body: release the value if it is managed, clear its type, then the base class's vtable.
void MessageBoxValueCallback77fc0::ModManager_ReportMod_ConfirmCallback_dtor()
{
	m_value.Clear();
	m_vtable = &DAT_142c632f8;
}
}   // namespace f4m_140b77fc0

// @f4 0x140b78060
// ModManager::StringStringRequest::~StringStringRequest   mainmenu_modmanager.cpp:717
namespace f4m_140b78070 {
extern uint8_t DAT_142d204a8[];
extern uint8_t DAT_142d20528[];
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);

void ModManager_StringStringRequest_dtor(uint64_t *argument1)

{
  int64_t value1;
  
  *argument1 = (uint64_t)DAT_142d20528;
  value1 = argument1[6];
  if (value1 != 0) {
    if (DAT_1438cce00 != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
    argument1[6] = 0;
  }
  value1 = argument1[4];
  if (value1 != 0) {
    if (DAT_1438cce00 != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
    argument1[4] = 0;
  }
  *argument1 = (uint64_t)DAT_142d204a8;
  return;
}
}   // namespace f4m_140b78070

// @f4 0x140b78310
// BSContainer::ArrayElementDeleter<ModManager::AsyncModRequest>::operator()   bstarrayalg.h:114
namespace f4m_140b78320 {
struct Interface
{
    virtual void unknown000(int value) = 0;
};

int BSContainer_ArrayElementDeleter_op_call(void* owner, Interface* object)
{
    if (object != NULL)
    {
        object->unknown000(1);
    }
    return 1;
}
}   // namespace f4m_140b78320

// @f4 0x140b78350
// ArrayEqualFunctor<BSStringT<char,-1,DynamicMemoryManagementPol>,BSStringT<char,-1,DynamicMemoryManagementPol> >::operator()   bstarrayalg.h:184
namespace f4m_140b78360 {
extern const char DAT_142c4bb83[];
template<class T,int Limit>class DynamicMemoryManagementPol {};
template<class T,int Limit,template<class,int>class Policy>class BSStringT:public Policy<T,Limit> {
public:
 T* pString;unsigned short sLen,sMaxLen;
 const T* c_str()const{return pString?pString:DAT_142c4bb83;}
  static int CompareValues(const T* safe,const T* text,const T* current) {
  int result=0;if(text)result=_stricmp(safe,text);else result=current!=0;return result;
 }
 int Compare(const T* text)const {return CompareValues(c_str(),text,pString);}
 bool operator==(const BSStringT& other)const {return Compare(other.c_str())==0;}
};
template<class A,class B>struct ArrayEqualFunctor {bool operator()(const A&,const B&)const;};
// src: PC_PDB_2019 0x140b78360
template<>
bool ArrayEqualFunctor<BSStringT<char,-1,DynamicMemoryManagementPol>,BSStringT<char,-1,DynamicMemoryManagementPol> >::operator()(const BSStringT<char,-1,DynamicMemoryManagementPol>& arOne,const BSStringT<char,-1,DynamicMemoryManagementPol>& arTwo)const {
 return arOne==arTwo;
}
}   // namespace f4m_140b78360

// @f4 0x140b78410
// ModManager::DeleteLibraryMod_ConfirmCallback::operator()   mainmenu_modmanager.cpp:3775
namespace f4m_140b78420 {
extern "C" {
    extern void ModManager_DoDeleteModFromLibrary(void* rcx);
}

extern "C" void ModManager_DeleteLibraryMod_ConfirmCallback_op_call(void* rcx, uint8_t dl)
{
    if (dl == 1)
    {
        void* next_rcx = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(rcx) + 0x10);
        ModManager_DoDeleteModFromLibrary(next_rcx);
    }
}
}   // namespace f4m_140b78420

// @f4 0x140b78420
// ModManager::DeleteMod_ConfirmCallback::operator()   mainmenu_modmanager.cpp:3754
namespace f4m_140b78430 {
extern "C" {
    extern void ModManager_DoDeleteMod(void* rcx);
}

extern "C" void ModManager_DeleteMod_ConfirmCallback_op_call(void* rcx, uint8_t dl)
{
    if (dl == 1)
    {
        void* next_rcx = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(rcx) + 0x10);
        ModManager_DoDeleteMod(next_rcx);
    }
}
}   // namespace f4m_140b78430

// @f4 0x140b78430
// ModManager::ModsChanged_ConfirmResetCallback::operator()   mainmenu_modmanager.cpp:1069
namespace f4m_140b78440 {
struct FUN_140b78440_Settings
{
    uint8_t unk00[0x25];
    bool    a; // 0x25
    bool    b; // 0x26
};

extern FUN_140b78440_Settings* appMain;
void LooksMenuUtils_ResetLooksMenuUtilsOnModGameReset();

// Reasoned: unless skipped, refreshes and turns both settings on.
struct FUN_140b78440_Object
{
    void ModManager_ModsChanged_ConfirmResetCallback_op_call(bool skip);
};

void FUN_140b78440_Object::ModManager_ModsChanged_ConfirmResetCallback_op_call(bool skip)
{
    if (!skip)
    {
        LooksMenuUtils_ResetLooksMenuUtilsOnModGameReset();
        FUN_140b78440_Settings* settings = appMain;
        settings->a = true;
        settings->b = true;
    }
}
}   // namespace f4m_140b78440

// @f4 0x140b78450
// ModManager::ReportMod_CategoryCallback::operator()   mainmenu_modmanager.cpp:2023
namespace f4m_140b78460 {
uint64_t ModManager_DoReportMod(uint64_t, uint32_t);

void ModManager_ReportMod_CategoryCallback_op_call(uint64_t arg1, uint64_t arg2)
{
    if (!(static_cast<uint8_t>(arg2) != 7)) {
        ModManager_DoReportMod((arg1 + 16), 0);
        return;
    }
    if (!(static_cast<uint8_t>(arg2) == 8)) {
        ModManager_DoReportMod((arg1 + 16), (static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(static_cast<uint8_t>(arg2)))) + 1));
        return;
    }
    return;
}
}   // namespace f4m_140b78460

// @f4 0x140b78750
// ModManager::DownloadedTextureData::`vector deleting destructor'
namespace f4m_140b78760 {
// DestroyAndFreeBlock: destroys one object or a counted run of objects, then releases the
// storage through the global manager.  // src: reasoned name
void BSScaleformExternalTexture_dtor(void* object);
void MemoryManager_UpdateInitState(void* manager, BSSpinLock* lock);
void MemoryManager_Deallocate(void* manager, void* block, bool aligned);

extern char DAT_1438cc980[];
extern BSSpinLock DAT_1438cce00;

void* DestroyAndFreeBlock(void* ptr, uint32_t flags)
{
    char* objects = static_cast<char*>(ptr);
    if (flags & 2) {
        int count = *reinterpret_cast<int*>(objects - 8);
        char* end = objects + static_cast<int64_t>(count) * 40;
        char* base = objects - 8;
        while (--count >= 0) {
            end -= 40;
            BSScaleformExternalTexture_dtor(end);
        }
        if (flags & 1) {
            if (DAT_1438cce00.owningThread != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(DAT_1438cc980, base, false);
        }
        return base;
    }
    BSScaleformExternalTexture_dtor(objects);
    if (flags & 1) {
        if (DAT_1438cce00.owningThread != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, objects, false);
    }
    return objects;
}
}   // namespace f4m_140b78760

// @f4 0x140b78830
// std::_Func_base<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::`scalar deleting destructo
namespace f4m_140b78840 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d20d28[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_base_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142d20d28;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140b78840

// @f4 0x140b78880
// std::_Func_base<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSUserContent const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::`scalar deleting destructor'
namespace f4m_140b78890 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d20ce8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_base_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    *self = DAT_142d20ce8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140b78890

// @f4 0x140b788d0
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> const &),0>,std::allocator<std::_Func_cla
namespace f4m_140b788e0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d20d28[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142d20d28;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140b788e0

// @f4 0x140b78920
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSUserContent const &),0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetRes
namespace f4m_140b78930 {
// vtable installed while destruction is in progress.
extern const unsigned char DAT_142d20ce8[];
// MemoryManager singleton state: allocation buffer and init fence.
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void MemoryManager_UpdateInitState(unsigned char* aBuffer, unsigned* aInitFence);
void MemoryManager_Deallocate(unsigned char* aBuffer, void* aObject, bool aFree);

// A callable wrapper holding a function object; offset 0 is its vtable pointer.
struct CallableImpl {
    const unsigned char* vtable;
};

// std::_Func_impl<...>::`scalar deleting destructor'  // src: PDB 1.10.155
CallableImpl* std_Func_impl_scalar_deleting_destructor_2(CallableImpl* self, char flags) {
    self->vtable = DAT_142d20ce8;
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140b78930

// @f4 0x140b78970
// ModManager::AsyncModRequest::`scalar deleting destructor'
namespace f4m_140b78980 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUAsyncModRequest@ModManager@@)
namespace ModManager {
    struct AsyncModRequest {
    public:
        virtual ~AsyncModRequest() {}
    };
}

// src: RTTI (slot 0 of ModManager::AsyncModRequest's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ModManager::AsyncModRequest* object, unsigned int flags)
{
    object->ModManager::AsyncModRequest::~AsyncModRequest();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b78980

// @f4 0x140b789c0
// BSPlatform::BSUserContent::`scalar deleting destructor'
namespace f4m_140b789d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSPlatform_BSUserContent_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSPlatform_BSUserContent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSPlatform_BSUserContent_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140b789d0

// @f4 0x140b78a20
// ModManager::CategorySearchRequest::`scalar deleting destructor'
namespace f4m_140b78a30 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member28
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x20];
	Member28 k28;
};
extern void* DAT_142d204c8[];
void BSTArray_dtor_4(void* apThis);
extern void* DAT_142d204a8[];

Object* ModManager_CategorySearchRequest_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142d204c8;
	BSTArray_dtor_4(&apThis->k28);
	apThis->pVtable = DAT_142d204a8;
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140b78a30

// @f4 0x140b78a90
// ModManager::CloseModManager_ConfirmCallback::`scalar deleting destructor'
namespace f4m_140b78aa0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AUCloseModManager_ConfirmCallback@ModManager@@)
namespace ModManager {
    struct CloseModManager_ConfirmCallback : public IMessageBoxCallback {
    public:
        virtual ~CloseModManager_ConfirmCallback() {}
    };
}

// src: RTTI (slot 0 of ModManager::CloseModManager_ConfirmCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ModManager::CloseModManager_ConfirmCallback* object, unsigned int flags)
{
    object->ModManager::CloseModManager_ConfirmCallback::~CloseModManager_ConfirmCallback();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b78aa0

// @f4 0x140b78ae0
// ModManager::DeleteAllMods_ConfirmCallback::`scalar deleting destructor'
namespace f4m_140b78af0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AUDeleteAllMods_ConfirmCallback@ModManager@@)
namespace ModManager {
    struct DeleteAllMods_ConfirmCallback : public IMessageBoxCallback {
    public:
        virtual ~DeleteAllMods_ConfirmCallback() {}
    };
}

// src: RTTI (slot 0 of ModManager::DeleteAllMods_ConfirmCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ModManager::DeleteAllMods_ConfirmCallback* object, unsigned int flags)
{
    object->ModManager::DeleteAllMods_ConfirmCallback::~DeleteAllMods_ConfirmCallback();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b78af0

// @f4 0x140b78b30
// ModManager::DeleteLibraryMod_ConfirmCallback::`scalar deleting destructor'
namespace f4m_140b78b40 {
namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    class ObjectInterface
    {
    public:
        void ObjectRelease(Value* value, void* object);
    };

    bool IsManaged() const { return ((type >> 6) & 1) != 0; }

    void Reset()
    {
        if (IsManaged())
        {
            objectInterface->ObjectRelease(this, object);
            objectInterface = 0;
        }
        type = 0;
    }

    ObjectInterface* objectInterface;
    uint32_t type;
    void* object;
};
}
}

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern const void* const DAT_142c632f8[];

class MemoryManager
{
public:
    static MemoryManager* GetInstance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* object, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

struct IMessageBoxCallback
{
    const void* const* callbackVtable;
    uint64_t callbackState;
};

namespace ModManager
{
struct DeleteLibraryMod_ConfirmCallback : IMessageBoxCallback
{
    Scaleform::GFx::Value deleteMod;

    void* Destroy(unsigned int flags);
};
}

// src: PC_PDB_2019 0x140b78b40 (DeleteLibraryMod_ConfirmCallback scalar deleting destructor)
void* ModManager::DeleteLibraryMod_ConfirmCallback::Destroy(unsigned int flags)
{
    deleteMod.Reset();
    callbackVtable = DAT_142c632f8;

    if ((flags & 1) != 0)
        MemoryManager::GetInstance()->Deallocate(this, false);

    return this;
}
}   // namespace f4m_140b78b40

// @f4 0x140b78bc0
// ModManager::DeleteMod_ConfirmCallback::`scalar deleting destructor'
namespace f4m_140b78bd0 {
namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    class ObjectInterface
    {
    public:
        void ObjectRelease(Value* value, void* object);
    };

    bool IsManaged() const { return ((type >> 6) & 1) != 0; }

    void Reset()
    {
        if (IsManaged())
        {
            objectInterface->ObjectRelease(this, object);
            objectInterface = 0;
        }
        type = 0;
    }

    ObjectInterface* objectInterface;
    uint32_t type;
    void* object;
};
}
}

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern const void* const DAT_142c632f8[];

class MemoryManager
{
public:
    static MemoryManager* GetInstance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* object, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

struct IMessageBoxCallback
{
    const void* const* callbackVtable;
    uint64_t callbackState;
};

namespace ModManager
{
struct DeleteMod_ConfirmCallback : IMessageBoxCallback
{
    Scaleform::GFx::Value deleteMod;

    void* Destroy(unsigned int flags);
};
}

// src: PC_PDB_2019 0x140b78bd0 (DeleteMod_ConfirmCallback scalar deleting destructor)
void* ModManager::DeleteMod_ConfirmCallback::Destroy(unsigned int flags)
{
    deleteMod.Reset();
    callbackVtable = DAT_142c632f8;

    if ((flags & 1) != 0)
        MemoryManager::GetInstance()->Deallocate(this, false);

    return this;
}
}   // namespace f4m_140b78bd0

// @f4 0x140b78c50
// ModManager::DownloadImageRequest::`scalar deleting destructor'
namespace f4m_140b78c60 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace ModManager {
    struct DownloadImageRequest;
}

void ModManager_DownloadImageRequest_dtor(ModManager::DownloadImageRequest* object);  // ModManager::DownloadImageRequest's destructor

// src: RTTI (slot 0 of ModManager::DownloadImageRequest's vtable, .?AUDownloadImageRequest@ModManager@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ModManager::DownloadImageRequest* object, unsigned int flags)
{
    ModManager_DownloadImageRequest_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b78c60

// @f4 0x140b78cb0
// ModManager::DownloadModRequest::`scalar deleting destructor'
namespace f4m_140b78cc0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace ModManager {
    struct DownloadModRequest;
}

void ModManager_DownloadModRequest_dtor(ModManager::DownloadModRequest* object);  // ModManager::DownloadModRequest's destructor

// src: RTTI (slot 0 of ModManager::DownloadModRequest's vtable, .?AUDownloadModRequest@ModManager@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ModManager::DownloadModRequest* object, unsigned int flags)
{
    ModManager_DownloadModRequest_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b78cc0

// @f4 0x140b78d10
// ModManager::GetDependencyRequest::`scalar deleting destructor'
namespace f4m_140b78d20 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member20
{
	char data[0x160];
};

struct Member180
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x18];
	Member20 k20;
	Member180 k180;
};
extern void* DAT_142d204e8[];
void BSPlatform_BSUserContent_dtor(void* apThis);
extern void* DAT_142d204d8[];
extern void* DAT_142d204a8[];

Object* ModManager_GetDependencyRequest_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142d204e8;
	BSPlatform_BSUserContent_dtor(&apThis->k180);
	apThis->pVtable = DAT_142d204d8;
	BSPlatform_BSUserContent_dtor(&apThis->k20);
	apThis->pVtable = DAT_142d204a8;
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140b78d20

// @f4 0x140b78da0
// ModManager::GetDetailsRequest::`scalar deleting destructor'
namespace f4m_140b78db0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member20
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x18];
	Member20 k20;
};
extern void* DAT_142d204d8[];
void BSPlatform_BSUserContent_dtor(void* apThis);
extern void* DAT_142d204a8[];

Object* ModManager_GetDetailsRequest_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142d204d8;
	BSPlatform_BSUserContent_dtor(&apThis->k20);
	apThis->pVtable = DAT_142d204a8;
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140b78db0

// @f4 0x140b78e10
// ModManager::GetIntRequest::`scalar deleting destructor'
namespace f4m_140b78e20 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUAsyncModRequest@ModManager@@)
namespace ModManager {
    struct AsyncModRequest {
    public:
        virtual ~AsyncModRequest() {}
    };
}

// src: RTTI (.?AUGetIntRequest@ModManager@@)
namespace ModManager {
    struct GetIntRequest : public ModManager::AsyncModRequest {
    public:
        virtual ~GetIntRequest() {}
    };
}

// src: RTTI (slot 0 of ModManager::GetIntRequest's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ModManager::GetIntRequest* object, unsigned int flags)
{
    object->ModManager::GetIntRequest::~GetIntRequest();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b78e20

// @f4 0x140b78e60
// ModManager::ModsChanged_ConfirmResetCallback::`scalar deleting destructor'
namespace f4m_140b78e70 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AUModsChanged_ConfirmResetCallback@ModManager@@)
namespace ModManager {
    struct ModsChanged_ConfirmResetCallback : public IMessageBoxCallback {
    public:
        virtual ~ModsChanged_ConfirmResetCallback() {}
    };
}

// src: RTTI (slot 0 of ModManager::ModsChanged_ConfirmResetCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ModManager::ModsChanged_ConfirmResetCallback* object, unsigned int flags)
{
    object->ModManager::ModsChanged_ConfirmResetCallback::~ModsChanged_ConfirmResetCallback();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b78e70

// @f4 0x140b78eb0
// BSPlatform::BSUserContent::ReleaseNote::`scalar deleting destructor'
namespace f4m_140b78ec0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSUserContent_ReleaseNote_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSUserContent_ReleaseNote_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSUserContent_ReleaseNote_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140b78ec0

// @f4 0x140b78f10
// ModManager::ReportMod_CategoryCallback::`scalar deleting destructor'
namespace f4m_140b78f20 {
namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    class ObjectInterface
    {
    public:
        void ObjectRelease(Value* value, void* object);
    };

    bool IsManaged() const { return ((type >> 6) & 1) != 0; }

    void Reset()
    {
        if (IsManaged())
        {
            objectInterface->ObjectRelease(this, object);
            objectInterface = 0;
        }
        type = 0;
    }

    ObjectInterface* objectInterface;
    uint32_t type;
    void* object;
};
}
}

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern const void* const DAT_142c632f8[];

class MemoryManager
{
public:
    static MemoryManager* GetInstance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* object, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

struct IMessageBoxCallback
{
    const void* const* callbackVtable;
    uint64_t callbackState;
};

namespace ModManager
{
struct ReportMod_CategoryCallback : IMessageBoxCallback
{
    Scaleform::GFx::Value reportMod;

    void* Destroy(unsigned int flags);
};
}

// src: PC_PDB_2019 0x140b78f20 (ReportMod_CategoryCallback scalar deleting destructor)
void* ModManager::ReportMod_CategoryCallback::Destroy(unsigned int flags)
{
    reportMod.Reset();
    callbackVtable = DAT_142c632f8;

    if ((flags & 1) != 0)
        MemoryManager::GetInstance()->Deallocate(this, false);

    return this;
}
}   // namespace f4m_140b78f20

// @f4 0x140b78fa0
// ModManager::ReportMod_ConfirmCallback::`scalar deleting destructor'
namespace f4m_140b78fb0 {
namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    class ObjectInterface
    {
    public:
        void ObjectRelease(Value* value, void* object);
    };

    bool IsManaged() const { return ((type >> 6) & 1) != 0; }

    void Reset()
    {
        if (IsManaged())
        {
            objectInterface->ObjectRelease(this, object);
            objectInterface = 0;
        }
        type = 0;
    }

    ObjectInterface* objectInterface;
    uint32_t type;
    void* object;
};
}
}

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern const void* const DAT_142c632f8[];

class MemoryManager
{
public:
    static MemoryManager* GetInstance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* object, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

struct IMessageBoxCallback
{
    const void* const* callbackVtable;
    uint64_t callbackState;
};

namespace ModManager
{
struct ReportMod_ConfirmCallback : IMessageBoxCallback
{
    Scaleform::GFx::Value reportMod;

    void* Destroy(unsigned int flags);
};
}

// src: PC_PDB_2019 0x140b78fb0 (ReportMod_ConfirmCallback scalar deleting destructor)
void* ModManager::ReportMod_ConfirmCallback::Destroy(unsigned int flags)
{
    reportMod.Reset();
    callbackVtable = DAT_142c632f8;

    if ((flags & 1) != 0)
        MemoryManager::GetInstance()->Deallocate(this, false);

    return this;
}
}   // namespace f4m_140b78fb0

// @f4 0x140b79030
// ModManager::SavedGFxValueRequest::`scalar deleting destructor'
namespace f4m_140b79040 {
namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    class ObjectInterface
    {
    public:
        void ObjectRelease(Value* value, void* object);
    };

    bool IsManaged() const { return ((type >> 6) & 1) != 0; }

    void Reset()
    {
        if (IsManaged())
        {
            objectInterface->ObjectRelease(this, object);
            objectInterface = 0;
        }
        type = 0;
    }

    ObjectInterface* objectInterface;
    uint32_t type;
    void* object;
};
}
}

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern const void* const DAT_142d20508[];
extern const void* const DAT_142d204a8[];

class MemoryManager
{
public:
    static MemoryManager* GetInstance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* object, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

namespace ModManager
{
struct AsyncModRequest
{
    const void* const* requestVtable;
    unsigned char requestState[24];
};

struct SavedGFxValueRequest : AsyncModRequest
{
    Scaleform::GFx::Value _Value;

    void* Destroy(unsigned int flags);
};
}

// src: PC_PDB_2019 0x140b79040 (SavedGFxValueRequest scalar deleting destructor)
void* ModManager::SavedGFxValueRequest::Destroy(unsigned int flags)
{
    requestVtable = DAT_142d20508;
    _Value.Reset();
    requestVtable = DAT_142d204a8;

    if ((flags & 1) != 0)
        MemoryManager::GetInstance()->Deallocate(this, false);

    return this;
}
}   // namespace f4m_140b79040

// @f4 0x140b790d0
// ModManager::StringStringRequest::`scalar deleting destructor'
namespace f4m_140b790e0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace ModManager {
    struct StringStringRequest;
}

void ModManager_StringStringRequest_dtor(ModManager::StringStringRequest* object);  // ModManager::StringStringRequest's destructor

// src: RTTI (slot 0 of ModManager::StringStringRequest's vtable, .?AUStringStringRequest@ModManager@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ModManager::StringStringRequest* object, unsigned int flags)
{
    ModManager_StringStringRequest_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b790e0

// @f4 0x140b79130
// BSTArray<ModManager::AsyncModRequest *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140b79140 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_3(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140b79140

// @f4 0x140b79190
// BSTArray<ModManager::DownloadImageRequest *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140b791a0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_4(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140b791a0

// @f4 0x140b791f0
// BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140b79200 {
extern void BSTArray_ConstructItems_2(uint8_t*, uint32_t, uint32_t, const void*);

// src: REASONED adds a slot, copies one entry into it on success, and returns the index.
uint32_t InsertHeapArrayValueOfSize158(uint8_t* fields, const void* value) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(callback, heap->capacity, 0x158);
    if (index != UINT32_MAX) {
        BSTArray_ConstructItems_2(fields, index, 1, value);
    }
    return index;
}
}   // namespace f4m_140b79200

// @f4 0x140b79260
// BSTArray<BSPlatform::BSUserContent::ReleaseNote,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140b79270 {
extern void BSTArray_ConstructItems(uint8_t*, uint32_t, uint32_t, const void*);

// src: REASONED adds a slot, copies one entry into it on success, and returns the index.
uint32_t InsertHeapArrayValueOfSize58(uint8_t* fields, const void* value) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(callback, heap->capacity, 0x58);
    if (index != UINT32_MAX) {
        BSTArray_ConstructItems(fields, index, 1, value);
    }
    return index;
}
}   // namespace f4m_140b79270

// @f4 0x140b792d0
// BSTArray<enum BSPlatform::BNetPlatform,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140b792e0 {
// A growable array of 32-bit values: the heap block plus the element count.
struct UInt32ArrayFirst
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    inline uint32_t PushBack(const uint32_t& item)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(uint32_t));
        if (index != 0xFFFFFFFF)
            new (&static_cast<uint32_t*>(allocator.data)[index]) uint32_t(item);
        return index;
    }
};

// Appends one value to the array, growing it through the heap allocator when it is full.
uint32_t BSTArray_Add_5(UInt32ArrayFirst* array, const uint32_t* value)
{
    return array->PushBack(*value);
}
}   // namespace f4m_140b792e0

// @f4 0x140b79330
// BSTArray<enum BSPlatform::BSUserContent::DLC,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140b79340 {
// A growable array of 32-bit values: the heap block plus the element count.
struct UInt32ArraySecond
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    inline uint32_t PushBack(const uint32_t& item)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(uint32_t));
        if (index != 0xFFFFFFFF)
            new (&static_cast<uint32_t*>(allocator.data)[index]) uint32_t(item);
        return index;
    }
};

// Appends one value to the array, growing it through the heap allocator when it is full.
uint32_t BSTArray_Add_6(UInt32ArraySecond* array, const uint32_t* value)
{
    return array->PushBack(*value);
}
}   // namespace f4m_140b79340

// @f4 0x140b79390
// BSTArray<ModManager::AsyncModRequest *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140b793a0 {
struct ModManager_AsyncModRequest;  // ModManager::AsyncModRequest

// BSTArray<ModManager::AsyncModRequest*, BSTArrayHeapAllocator>
struct ModManager_AsyncModRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ModManager_AsyncModRequestPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(ModManager_AsyncModRequest*));
}
}   // namespace f4m_140b793a0

// @f4 0x140b793d0
// BSTArray<ModManager::DownloadImageRequest *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140b793e0 {
struct ModManager_DownloadImageRequest;  // ModManager::DownloadImageRequest

// BSTArray<ModManager::DownloadImageRequest*, BSTArrayHeapAllocator>
struct ModManager_DownloadImageRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ModManager_DownloadImageRequestPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(ModManager_DownloadImageRequest*));
}
}   // namespace f4m_140b793e0

// @f4 0x140b79410
// BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140b79420 {
struct BSStringTChar1DynamicMemoryManagementPol;  // BSStringT<char,-1,DynamicMemoryManagementPol>
class ScrapHeap;

// BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>, BSScrapArrayAllocator>
struct BSStringTChar1DynamicMemoryManagementPolArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSStringTChar1DynamicMemoryManagementPolArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSStringT<char,-1,DynamicMemoryManagementPol>) */);
}
}   // namespace f4m_140b79420

// @f4 0x140b79450
// BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140b79460 {
struct BSPlatform_BSUserContent;  // BSPlatform::BSUserContent

// BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator>
struct BSPlatform_BSUserContentArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPlatform_BSUserContentArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 344  /* sizeof(BSPlatform::BSUserContent) */);
}
}   // namespace f4m_140b79460

// @f4 0x140b79490
// BSTArray<BSPlatform::BSUserContent::ReleaseNote,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140b794a0 {
struct BSPlatform_BSUserContent_ReleaseNote;  // BSPlatform::BSUserContent::ReleaseNote

// BSTArray<BSPlatform::BSUserContent::ReleaseNote, BSTArrayHeapAllocator>
struct BSPlatform_BSUserContent_ReleaseNoteArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPlatform_BSUserContent_ReleaseNoteArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 88  /* sizeof(BSPlatform::BSUserContent::ReleaseNote) */);
}
}   // namespace f4m_140b794a0

// @f4 0x140b794d0
// BSTArray<enum BSPlatform::BNetPlatform,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140b794e0 {
struct BSPlatform_BNetPlatform;  // BSPlatform::BNetPlatform

// BSTArray<BSPlatform::BNetPlatform, BSTArrayHeapAllocator>
struct BSPlatform_BNetPlatformArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPlatform_BNetPlatformArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(BSPlatform::BNetPlatform) */);
}
}   // namespace f4m_140b794e0

// @f4 0x140b79510
// BSTArray<enum BSPlatform::BSUserContent::DLC,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140b79520 {
struct BSPlatform_BSUserContent_DLC;  // BSPlatform::BSUserContent::DLC

// BSTArray<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator>
struct BSPlatform_BSUserContent_DLCArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPlatform_BSUserContent_DLCArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(BSPlatform::BSUserContent::DLC) */);
}
}   // namespace f4m_140b79520

// @f4 0x140b79550
// BSTArray<ModManager::AsyncModRequest *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140b79560 {
struct ModManager_AsyncModRequest;  // ModManager::AsyncModRequest

// BSTArray<ModManager::AsyncModRequest*, BSTArrayHeapAllocator>
struct ModManager_AsyncModRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void ModManager_AsyncModRequestPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b79560

// @f4 0x140b79580
// BSTArray<ModManager::DownloadImageRequest *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140b79590 {
struct ModManager_DownloadImageRequest;  // ModManager::DownloadImageRequest

// BSTArray<ModManager::DownloadImageRequest*, BSTArrayHeapAllocator>
struct ModManager_DownloadImageRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void ModManager_DownloadImageRequestPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b79590

// @f4 0x140b795b0
// BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140b795c0 {
// BSPlatform::BSUserContent (344 bytes)
struct BSPlatform_BSUserContent {
    // BSPlatform::BSUserContent::~BSUserContent  // src: modding community (Buffout 4 PDB)
    void BSPlatform_BSUserContent_dtor();

    uint8_t bytes[344];
};

// BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator>
struct BSPlatform_BSUserContentArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array: destroys every item; frees the block too when freeMemory is set.
void BSPlatform_BSUserContentArray::Clear(bool freeMemory)
{
    if (data) {
        BSPlatform_BSUserContent* items = static_cast<BSPlatform_BSUserContent*>(data);
        uint32_t count = size;
        for (uint32_t i = 0; i < count; i++) {
            items[i].BSPlatform_BSUserContent_dtor();
        }
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b795c0

// @f4 0x140b79620
// BSTArray<BSPlatform::BSUserContent::ReleaseNote,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140b79630 {
extern "C" void BSUserContent_ReleaseNote_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
    uint64_t v7;
    uint64_t v8;
    uint64_t v9;
    uint64_t v10;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Clear(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BSUserContent_ReleaseNote_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_140b79630

// @f4 0x140b79690
// BSTArray<enum BSPlatform::BNetPlatform,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140b796a0 {
struct BSPlatform_BNetPlatform;  // BSPlatform::BNetPlatform

// BSTArray<BSPlatform::BNetPlatform, BSTArrayHeapAllocator>
struct BSPlatform_BNetPlatformArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSPlatform_BNetPlatformArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b796a0

// @f4 0x140b796c0
// BSTArray<enum BSPlatform::BSUserContent::DLC,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140b796d0 {
struct BSPlatform_BSUserContent_DLC;  // BSPlatform::BSUserContent::DLC

// BSTArray<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator>
struct BSPlatform_BSUserContent_DLCArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSPlatform_BSUserContent_DLCArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b796d0

// @f4 0x140b79700
// BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_140b79710 {
// BSPlatform::BSUserContent (344 bytes)
struct BSPlatform_BSUserContent {
    // BSPlatform::BSUserContent::BSUserContent  // src: modding community (Buffout 4 PDB)
    void BSPlatform_BSUserContent_ctor();

    uint8_t bytes[344];
};

// BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator>
struct BSPlatform_BSUserContentArray : BSTArrayHeapAllocator, BSTArrayBase {
    void ConstructDefaultItems(uint32_t start, uint32_t count);  // BSTArray::ConstructDefaultItems  // src: modding community (Buffout 4 PDB)
};

// Default-constructs count items from start, in place (placement new: the address is tested for null first).
void BSPlatform_BSUserContentArray::ConstructDefaultItems(uint32_t start, uint32_t count)
{
    BSPlatform_BSUserContent* item = &static_cast<BSPlatform_BSUserContent*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        if (item) {
            item->BSPlatform_BSUserContent_ctor();
        }
        ++item;
    }
}
}   // namespace f4m_140b79710

// @f4 0x140b79750
// BSTArray<ModManager::AsyncModRequest *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140b79760 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_140b79760

// @f4 0x140b79760
// BSTArray<ModManager::DownloadImageRequest *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140b79770 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_140b79770

// @f4 0x140b79770
// BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140b79780 {
void BSPlatform_BSUserContent_dtor(void* element);

struct Element_140b79780
{
    uint8_t unk00[0x158];
};

struct ElementOwner_140b79780
{
    Element_140b79780* elements;
};

void BSTArray_DestructItems_3(ElementOwner_140b79780* owner, uint32_t index, uint32_t count)
{
    Element_140b79780* element = &owner->elements[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        BSPlatform_BSUserContent_dtor(element);
        ++element;
    }
}
}   // namespace f4m_140b79780

// @f4 0x140b797b0
// BSTArray<BSPlatform::BSUserContent::ReleaseNote,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140b797c0 {
// BSPlatform::BSUserContent::ReleaseNote (88 bytes)
struct BSPlatform_BSUserContent_ReleaseNote {
    // BSPlatform::BSUserContent::ReleaseNote::~ReleaseNote  // src: modding community (Buffout 4 PDB)
    void BSUserContent_ReleaseNote_dtor();

    uint8_t bytes[88];
};

// BSTArray<BSPlatform::BSUserContent::ReleaseNote, BSTArrayHeapAllocator>
struct BSPlatform_BSUserContent_ReleaseNoteArray : BSTArrayHeapAllocator, BSTArrayBase {
    void DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSPlatform_BSUserContent_ReleaseNoteArray::DestructItems(uint32_t start, uint32_t count)
{
    BSPlatform_BSUserContent_ReleaseNote* item = &static_cast<BSPlatform_BSUserContent_ReleaseNote*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->BSUserContent_ReleaseNote_dtor();
        ++item;
    }
}
}   // namespace f4m_140b797c0

// @f4 0x140b79940
// ModManager::DownloadedTextureData::GetBestDataToUse   mainmenu_modmanager.cpp:451
namespace f4m_140b79950 {
class ModManager {
public:
    class DownloadedTextureData {
    public:
        enum USAGE : uint32_t {
            USAGE_0,
            USAGE_1,
            USAGE_2,
            USAGE_3,
        };

        static DownloadedTextureData* GetBestDataToUse(DownloadedTextureData* apData1, DownloadedTextureData* apData2);

        void* _SFTexture[3];   // +0x00
        USAGE _Usage;          // +0x18
        uint32_t _UserCount;   // +0x1C
        uint32_t _CurrAge;     // +0x20
    };
};

// Picks which of two downloaded textures to keep using: by usage first, then the one with fewer users, then the
// younger one.
ModManager::DownloadedTextureData* ModManager::DownloadedTextureData::GetBestDataToUse(DownloadedTextureData* apData1,
                                                                                         DownloadedTextureData* apData2)
// src: PC_PDB_2019 0x140b79950
{
    DownloadedTextureData* result = 0;
    if (apData1) {
        if (apData2) {
            if (apData1->_Usage <= USAGE_1 && apData2->_Usage < USAGE_2) {
                return 0;
            }
            if (apData2->_Usage == USAGE_0 && apData1->_Usage != USAGE_0) {
                result = apData1;
            } else if (apData1->_Usage == USAGE_0 && apData2->_Usage != USAGE_0) {
                result = apData2;
            }
            if (apData2->_Usage == USAGE_1 && apData1->_Usage != USAGE_1) {
                return apData1;
            }
            if (apData1->_Usage == USAGE_1 && apData2->_Usage != USAGE_1) {
                return apData2;
            }
            if (apData1->_Usage == USAGE_3 && apData2->_Usage == USAGE_2) {
                return apData1;
            }
            if (apData1->_Usage == USAGE_2 && apData2->_Usage == USAGE_3) {
                return apData2;
            }
            if (!result) {
                if (apData1->_UserCount < apData2->_UserCount) {
                    return apData1;
                }
                if (apData2->_UserCount < apData1->_UserCount) {
                    return apData2;
                }
                if (apData1->_CurrAge < apData2->_CurrAge) {
                    return apData1;
                }
                result = apData2->_CurrAge < apData1->_CurrAge ? apData2 : apData1;
            }
        } else {
            result = apData1;
        }
    } else if (apData2) {
        return apData2;
    }
    return result;
}
}   // namespace f4m_140b79950

// @f4 0x140b799f0
// BSTArray<ModManager::AsyncModRequest *,BSTArrayHeapAllocator>::GetIndex   bstarray.inl:865
namespace f4m_140b79a00 {
int64_t BSTArray_GetIndex(uintptr_t rcx, uintptr_t rdx)
{
    int64_t a = *reinterpret_cast<int64_t*>(rdx);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}
}   // namespace f4m_140b79a00

// @f4 0x140b79a00
// ModManager::DownloadedTextureData::GetUsage   mainmenu_modmanager.cpp:432
namespace f4m_140b79a10 {
// The 32-bit value the object keeps at +0x18.
struct UnkObject_140b7a1a0 {
    int32_t unk00;  // +0x00
    int32_t unk04;  // +0x04
    int32_t unk08;  // +0x08
    int32_t unk0c;  // +0x0c
    int32_t unk10;  // +0x10
    int32_t unk14;  // +0x14
    int32_t unk18;  // +0x18
};

int32_t ModManager_DownloadedTextureData_GetUsage(UnkObject_140b7a1a0 *object)
{
    return object->unk18;
}
}   // namespace f4m_140b79a10

// @f4 0x140b79a10
// BSTArray<BSPlatform::BSUserContent::ReleaseNote,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140b79a20 {
struct ArrayBaseInit_FUN_141b10d50 : public BSTArrayBase
{
    void BSTArrayBase_InitialReserve(BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize) throw();
};

struct Array_140b79a20 : public BSTArrayHeapAllocator
{
    ArrayBaseInit_FUN_141b10d50 base;   // 0x10
};

// Reserves room for the given number of 0x58-byte items.
void BSTArray_InitialReserve(Array_140b79a20* array, uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    array->base.BSTArrayBase_InitialReserve(functor, capacity, 0x58);
}
}   // namespace f4m_140b79a20

// @f4 0x140b79a50
// BSTArray<enum BSPlatform::BNetPlatform,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140b79a60 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_2(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_2(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 4);
}
}   // namespace f4m_140b79a60

// @f4 0x140b79a90
// BSTArray<enum BSPlatform::BSUserContent::DLC,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140b79aa0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_3(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_3(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 4);
}
}   // namespace f4m_140b79aa0

// @f4 0x140b79ae0
// ModManager::DownloadedTextureData::IsTextureNameMatch   mainmenu_modmanager.cpp:489
namespace f4m_140b79af0 {
extern "C" char* BSScaleformExternalTexture_GetTextureName(void* self);
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char* a, const char* b);

extern "C" bool ModManager_DownloadedTextureData_IsTextureNameMatch(void* self, const char* other)
{
    char* a = BSScaleformExternalTexture_GetTextureName(self);
    if (a != nullptr && *a != '\0') {
        char* b = BSScaleformExternalTexture_GetTextureName(self);
        if (_stricmp(b, other) == 0) {
            return true;
        }
    }
    char* c = BSScaleformExternalTexture_GetTextureName(self);
    if (c == nullptr || *c == '\0') {
        if (other == nullptr || *other == '\0') {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140b79af0

// @f4 0x140b79b60
// BSTArray<ModManager::AsyncModRequest *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140b79b70 {
struct ModManager_AsyncModRequest;  // ModManager::AsyncModRequest

// BSTArray<ModManager::AsyncModRequest*, BSTArrayHeapAllocator>
struct ModManager_AsyncModRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void ModManager_AsyncModRequestPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(ModManager_AsyncModRequest*));
}
}   // namespace f4m_140b79b70

// @f4 0x140b79d20
// BSTArray<ModManager::AsyncModRequest *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140b79d30 {
void BSTArray_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_140b79d30

// @f4 0x140b79d80
// BSTArray<ModManager::AsyncModRequest *,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_140b79d90 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_RemoveAt(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_RemoveAt(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_140b79d90

// @f4 0x140b79e20
// BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140b79e30 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 344);
}
}   // namespace f4m_140b79e30

// @f4 0x140b79e80
// BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140b79e90 {
// src: PC_PDB_2019 0x140b79e90 (Game/Interface/Menus/MainMenu_ModManager.cpp)
// BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator>::SetSize: size 0 destroys every element; growing past
// the capacity allocates or reallocates (returning false when that fails), then constructs the new elements;
// shrinking destroys the extra ones.

namespace BSPlatform
{
// src: PC_PDB_2019 (BSPlatform::BSUserContent, 0x158 bytes; only its destructor is used here)
class BSUserContent
{
public:
    ~BSUserContent();

    char cContent[0x158];
};
}

// BSTArrayHeapAllocator::Allocate / Reallocate (bound members; the shared header does not declare them yet).
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiCount, uint32_t auiItemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiMinCount, uint32_t auiFrontCount,
    uint32_t auiShiftCount, uint32_t auiBackCount, uint32_t auiItemSize);

template <class T, class Allocator>
class BSTArray;

// BSTArray<BSUserContent, BSTArrayHeapAllocator>::ConstructDefaultItems (called by address).
void BSTArray_ConstructDefaultItems(BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator>* apArray, uint32_t auiStart,
    uint32_t auiCount);

// src: PC_PDB_2019 (BSTArray<T, Allocator>, the members used here)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t aiNewSize);

    T* GetData() const { return (T*)this->data; }
    uint32_t GetCapacity() const { return this->capacity; }

private:
    void DestructItems(uint32_t auiStart, uint32_t auiCount);
};

// src: PC_PDB_2019 0x140b79e90
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t aiNewSize)
{
    bool bResult = true;
    if (aiNewSize == 0)
    {
        T* pData = GetData();
        if (pData)
        {
            uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i)
                pData[i].~T();
            size = 0;
        }
    }
    else if (aiNewSize == size)
    {
        bResult = true;
    }
    else
    {
        uint32_t uiCapacity = GetCapacity();
        if (aiNewSize > uiCapacity)
        {
            if (uiCapacity == 0)
                bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(T));
            else
                bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(T));
            if (bResult)
                BSTArray_ConstructDefaultItems(this, size, aiNewSize - size);
        }
        else if (aiNewSize < size)
        {
            DestructItems(aiNewSize, size - aiNewSize);
        }
        else
        {
            BSTArray_ConstructDefaultItems(this, size, aiNewSize - size);
        }
    }
    if (bResult)
        size = aiNewSize;
    return bResult;
}

template bool BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator>::SetSize(uint32_t aiNewSize);
}   // namespace f4m_140b79e90

// @f4 0x140b79f70
// ModManager::DownloadedTextureData::SetTexture   mainmenu_modmanager.cpp:442
namespace f4m_140b79f80 {
void BSScaleformExternalTexture_SetTexture(void*);
void BSScaleformExternalTexture_QGamebryoTexture(void*);

void ModManager_DownloadedTextureData_SetTexture(void* apArg1)
{
    BSScaleformExternalTexture_SetTexture(apArg1);
    BSScaleformExternalTexture_QGamebryoTexture(apArg1);
}
}   // namespace f4m_140b79f80

// @f4 0x140b79fb0
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> const &),0>,std::allocator<std::_Func_cla   functional:239
namespace f4m_140b79fc0 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_142d20da8;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Copy(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_142d20da8;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_140b79fc0

// @f4 0x140b7a020
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSUserContent const &),0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetRes   functional:239
namespace f4m_140b7a030 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_142d20d68;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Copy_2(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_142d20d68;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_140b7a030

// @f4 0x140b7a090
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> const &),0>,std::allocator<std::_Func_cla   functional:239
namespace f4m_140b7a0a0 {
// src: RTTI. std::_Func_impl<std::_Callable_fun<void (*)(BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSPlatform::BSUserContent>&)>, std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSPlatform::BSUserContent>&)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct BNetUserContentArrayCallbackFuncImpl
{
    virtual BNetUserContentArrayCallbackFuncImpl* _Copy(void* where) = 0;
    virtual BNetUserContentArrayCallbackFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, const void* contents) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~BNetUserContentArrayCallbackFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void BNetUserContentArrayCallbackFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_140b7a0a0

// @f4 0x140b7a0f0
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSUserContent const &),0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetRes   functional:239
namespace f4m_140b7a100 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

extern void MemoryManager_UpdateInitState(unsigned char* initState, unsigned* fence);
extern void MemoryManager_Deallocate(unsigned char* buffer, void* object, bool deallocate);

struct FuncImpl {
	virtual void slot0() = 0;
	virtual void slot1() = 0;
	virtual void slot2() = 0;
	virtual void slot3() = 0;
	virtual void slot4() = 0;
	virtual void destroy(int flag) = 0;

	void std_Func_impl_Delete_this(bool deallocate);
};

void FuncImpl::std_Func_impl_Delete_this(bool deallocate)
{
	destroy(0);
	if (deallocate)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(DAT_1438cc980, this, false);
	}
}
}   // namespace f4m_140b7a100

// @f4 0x140b7a150
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> const &),0>,std::allocator<std::_Func_cla   functional:239
namespace f4m_140b7a160 {
struct Thunk
{
	void* pA;
	void (*pFunc)(int, void*, void*);
};

void std_Func_impl_Do_call(Thunk* apThis, int* apA, void** apB, void* apC)
{
	apThis->pFunc(*apA, *apB, apC);
}
}   // namespace f4m_140b7a160

// @f4 0x140b7a170
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSUserContent const &),0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetRes   functional:239
namespace f4m_140b7a180 {
struct Thunk
{
	void* pA;
	void (*pFunc)(int, void*, void*);
};

void std_Func_impl_Do_call_2(Thunk* apThis, int* apA, void** apB, void* apC)
{
	apThis->pFunc(*apA, *apB, apC);
}
}   // namespace f4m_140b7a180

// @f4 0x140b7a190
// std::_Callable_base<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> const &),0>::_Get   xrefwrap:321
namespace f4m_140b7a1a0 {
// Returns the object pointer handed to it.
// src: reasoned name from the instruction sequence (returns its first argument)
struct UnkObject_140b7a1a0;

UnkObject_140b7a1a0* std_Callable_base_Get(UnkObject_140b7a1a0* self)
{
    return self;
}
}   // namespace f4m_140b7a1a0

// @f4 0x140b7a1a0
// std::_Callable_base<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSUserContent const &),0>::_Get   xrefwrap:321
namespace f4m_140b7a1b0 {
// Returns the object pointer handed to it.
// src: reasoned name from the instruction sequence (returns its first argument)
struct UnkObject_140b7a1a0;

UnkObject_140b7a1a0* std_Callable_base_Get_2(UnkObject_140b7a1a0* self)
{
    return self;
}
}   // namespace f4m_140b7a1b0

// @f4 0x140b7a1b0
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> const &),0>,std::allocator<std::_Func_cla   functional:239
namespace f4m_140b7a1c0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140b7a1c0

// @f4 0x140b7a1c0
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSUserContent const &),0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetRes   functional:239
namespace f4m_140b7a1d0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140b7a1d0

// @f4 0x140b7a1d0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Local   functional:516
namespace f4m_140b7a1e0 {
// std::_Func_class<void, BSPlatform::BNetResult, unsigned __int64,
//     BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator> const &>::_Local
// The stored callable pointer (_Impl, at offset 0x18) still points at the
// wrapper itself while the wrapper is empty.
struct FuncClassImpl { // src: PDB 1.10.155
    void* cqEmpty0;
    void* cqEmpty8;
    void* cqEmpty10;
    void* impl; // src: PDB 1.10.155
};

// src: PDB 1.10.155
bool std_Func_class_Local(const FuncClassImpl* wrapper)
{
    return wrapper->impl == wrapper;
}
}   // namespace f4m_140b7a1e0

// @f4 0x140b7a1e0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSUserContent const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Local   functional:516
namespace f4m_140b7a1f0 {
class NiPointer {
public:
    bool std_Func_class_Local_2();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_2()
{
    return pointer == this;
}
}   // namespace f4m_140b7a1f0

// @f4 0x140b7a1f0
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> const &),0>,std::allocator<std::_Func_cla   functional:239
namespace f4m_140b7a200 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_142d20da8;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_142d20da8;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_140b7a200

// @f4 0x140b7a260
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSUserContent const &),0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetRes   functional:239
namespace f4m_140b7a270 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_142d20d68;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move_2(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_142d20d68;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_140b7a270

// @f4 0x140b7a2f0
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> const &),0>,std::allocator<std::_Func_cla   functional:239
namespace f4m_140b7a300 {
extern char DAT_14377ffb0;

class BGSProcedureRangeExecState
{
public:
    const void* std_Func_impl_Target_type() const;
};

const void* BGSProcedureRangeExecState::std_Func_impl_Target_type() const
{
    return &DAT_14377ffb0;
}
}   // namespace f4m_140b7a300

// @f4 0x140b7a300
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSUserContent const &),0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetRes   functional:239
namespace f4m_140b7a310 {
extern char DAT_14377ff60;

class BGSProcedureRangeExecState
{
public:
    const void* std_Func_impl_Target_type_2() const;
};

const void* BGSProcedureRangeExecState::std_Func_impl_Target_type_2() const
{
    return &DAT_14377ff60;
}
}   // namespace f4m_140b7a310

// @f4 0x140b7a310
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tidy   functional:516
namespace f4m_140b7a320 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140b7a320

// @f4 0x140b7a340
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSUserContent const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tidy   functional:516
namespace f4m_140b7a350 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_2(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140b7a350

// @f4 0x140b7a370
// std::allocator<std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> const &),0>,std::allocator   xmemory0:590
namespace f4m_140b7a380 {
class MemoryManager;
class GameAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements_140b7a380(GameAllocator*, size_t count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (count != 0) {
        if (count <= SIZE_MAX / elementSize) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            memory = MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace f4m_140b7a380

// @f4 0x140b7a3e0
// std::allocator<std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSUserContent const &),0>,std::allocator<std::_Func_class<void,enum BSPl   xmemory0:590
namespace f4m_140b7a3f0 {
class MemoryManager;
class GameAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements_140b7a3f0(GameAllocator*, size_t count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (count != 0) {
        if (count <= SIZE_MAX / elementSize) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            memory = MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace f4m_140b7a3f0

// @f4 0x140b7a490
// BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator>::begin   bstarray.inl:286
namespace f4m_140b7a4a0 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_140b7a4a0 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_begin(Owner_140b7a4a0* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_140b7a4a0

// @f4 0x140b7a4b0
// BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator>::begin   bstarray.inl:286
namespace f4m_140b7a4c0 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_140b7a4c0 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_begin_2(Owner_140b7a4c0* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_140b7a4c0

// @f4 0x140b7a4d0
// BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator>::begin   bstarray.inl:276
namespace f4m_140b7a4e0 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_140b7a4e0 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_begin_3(Owner_140b7a4e0* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_140b7a4e0

// @f4 0x140b7a4f0
// BSTArray<BSPlatform::BSUserContent::ReleaseNote,BSTArrayHeapAllocator>::begin   bstarray.inl:276
namespace f4m_140b7a500 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_140b7a500 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_begin_4(Owner_140b7a500* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_140b7a500

// @f4 0x140b7a510
// BSTArray<enum BSPlatform::BNetPlatform,BSTArrayHeapAllocator>::begin   bstarray.inl:276
namespace f4m_140b7a520 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_140b7a520 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_begin_5(Owner_140b7a520* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_140b7a520

// @f4 0x140b7a530
// BSTArray<enum BSPlatform::BSUserContent::DLC,BSTArrayHeapAllocator>::begin   bstarray.inl:286
namespace f4m_140b7a540 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_140b7a540 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_begin_6(Owner_140b7a540* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_140b7a540

// @f4 0x140b7a550
// BSTArray<enum BSPlatform::BSUserContent::DLC,BSTArrayHeapAllocator>::begin   bstarray.inl:276
namespace f4m_140b7a560 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_140b7a560 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_begin_7(Owner_140b7a560* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_140b7a560

// @f4 0x140b7a570
// std::allocator<std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> const &),0>,std::allocator   xmemory0:585
namespace f4m_140b7a580 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140b7a580

// @f4 0x140b7a5b0
// std::allocator<std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSUserContent const &),0>,std::allocator<std::_Func_class<void,enum BSPl   xmemory0:585
namespace f4m_140b7a5c0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140b7a5c0

// @f4 0x140b7a650
// BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator>::end   bstarray.inl:308
namespace f4m_140b7a660 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t offset = static_cast<uint64_t>(count) << 4;
        *dest = self->unk_0x00 + offset;
    }

    return dest;
}
}   // namespace f4m_140b7a660

// @f4 0x140b7a670
// BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator>::end   bstarray.inl:308
namespace f4m_140b7a680 {
struct SourceContainer
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
};

extern "C" uint64_t* BSTArray_end_2(SourceContainer* self, uint64_t* dest)
{
    if (self->unk10 == 0)
    {
        *dest = 0;
        return dest;
    }

    uint64_t val = self->unk00 + (static_cast<uint64_t>(self->unk10) * 0x158);
    *dest = val;
    return dest;
}
}   // namespace f4m_140b7a680

// @f4 0x140b7a6a0
// BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator>::end   bstarray.inl:297
namespace f4m_140b7a6b0 {
struct SourceContainer
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
};

extern "C" uint64_t* BSTArray_end_3(SourceContainer* self, uint64_t* dest)
{
    if (self->unk10 == 0)
    {
        *dest = 0;
        return dest;
    }

    uint64_t val = self->unk00 + (static_cast<uint64_t>(self->unk10) * 0x158);
    *dest = val;
    return dest;
}
}   // namespace f4m_140b7a6b0

// @f4 0x140b7a6d0
// BSTArray<BSPlatform::BSUserContent::ReleaseNote,BSTArrayHeapAllocator>::end   bstarray.inl:297
namespace f4m_140b7a6e0 {
uint64_t BSTArray_end_4(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if (!(value1 != 0)) {
        *reinterpret_cast<uint64_t*>(arg2) = 0;
        return arg2;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint64_t*>(arg2) = ((static_cast<uint64_t>(value1) * 0x58) + value2);
    return arg2;
}
}   // namespace f4m_140b7a6e0

// @f4 0x140b7a6f0
// BSTArray<enum BSPlatform::BNetPlatform,BSTArrayHeapAllocator>::end   bstarray.inl:297
namespace f4m_140b7a700 {
struct SourceStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" uint64_t* BSTArray_end_5(SourceStruct* self, uint64_t* dest) {
    if (self->unk10 == 0) {
        *dest = 0;
    } else {
        
        
        
        
        
        
        
        
        
        
        
        
        uint32_t count = self->unk10;
        uintptr_t* base = (uintptr_t*)self;
        uintptr_t first_element = base[0];
        
        *dest = (uint64_t)(first_element + (uint64_t)count * 4);
    }

    return dest;
}
}   // namespace f4m_140b7a700

// @f4 0x140b7a720
// BSTArray<enum BSPlatform::BSUserContent::DLC,BSTArrayHeapAllocator>::end   bstarray.inl:308
namespace f4m_140b7a730 {
struct SourceStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" uint64_t* BSTArray_end_6(SourceStruct* self, uint64_t* dest) {
    if (self->unk10 == 0) {
        *dest = 0;
    } else {
        
        
        
        
        
        
        
        
        
        
        
        
        uint32_t count = self->unk10;
        uintptr_t* base = (uintptr_t*)self;
        uintptr_t first_element = base[0];
        
        *dest = (uint64_t)(first_element + (uint64_t)count * 4);
    }

    return dest;
}
}   // namespace f4m_140b7a730

// @f4 0x140b7a750
// BSTArray<enum BSPlatform::BSUserContent::DLC,BSTArrayHeapAllocator>::end   bstarray.inl:297
namespace f4m_140b7a760 {
struct SourceStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" uint64_t* BSTArray_end_7(SourceStruct* self, uint64_t* dest) {
    if (self->unk10 == 0) {
        *dest = 0;
    } else {
        
        
        
        
        
        
        
        
        
        
        
        
        uint32_t count = self->unk10;
        uintptr_t* base = (uintptr_t*)self;
        uintptr_t first_element = base[0];
        
        *dest = (uint64_t)(first_element + (uint64_t)count * 4);
    }

    return dest;
}
}   // namespace f4m_140b7a760

// @f4 0x142a86010
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a86020 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a86020

// @f4 0x142a86040
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a86050 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a86050

// @f4 0x142a86050
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a86060 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a86060()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a86060

// @f4 0x142a860a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a860b0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a860b0

// @f4 0x142a860b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a860c0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a860c0

// @f4 0x142a860c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a860d0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a860d0

// @f4 0x142a860d0
// ModManager::`dynamic initializer for 'AsyncLogLock''   mainmenu_modmanager.cpp:728
namespace f4m_142a860e0 {
extern unsigned char ModManager_AsyncLogLock[];
void BSReadWriteLock_ctor(void*);

void ModManager_init_AsyncLogLock()
{
    BSReadWriteLock_ctor(ModManager_AsyncLogLock);
}
}   // namespace f4m_142a860e0

// @f4 0x142a860e0
// ModManager::`dynamic initializer for 'AsyncRequestLog''   mainmenu_modmanager.cpp:726
namespace f4m_142a860f0 {
extern unsigned char ModManager_AsyncRequestLog[];
extern unsigned char DAT_145a67be0[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void ModManager_destroy_AsyncRequestLog();

void ModManager_init_AsyncRequestLog()
{
    BSTArrayHeapAllocator_ctor(ModManager_AsyncRequestLog);
    BSTArrayBase_ctor(DAT_145a67be0);
    atexit_f(ModManager_destroy_AsyncRequestLog);
}
}   // namespace f4m_142a860f0

// @f4 0x142a86110
// ModManager::`dynamic initializer for 'BlacklistedMods''   mainmenu_modmanager.cpp:265
namespace f4m_142a86120 {
void atexit_f(void (*)());
void ModManager_destroy_BlacklistedMods();

void ModManager_init_BlacklistedMods()
{
    atexit_f(ModManager_destroy_BlacklistedMods);
}
}   // namespace f4m_142a86120

// @f4 0x142a86120
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a86130 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a86130

// @f4 0x142a86130
// ModManager::`dynamic initializer for 'LibraryPluginArray''   mainmenu_modmanager.cpp:261
namespace f4m_142a86140 {
void atexit_f(void (*)());
void ModManager_destroy_LibraryPluginArray();

void ModManager_init_LibraryPluginArray()
{
    atexit_f(ModManager_destroy_LibraryPluginArray);
}
}   // namespace f4m_142a86140

// @f4 0x142a86140
// ModManager::`dynamic initializer for 'LoadImageLock''   mainmenu_modmanager.cpp:720
namespace f4m_142a86150 {
extern unsigned char ModManager_LoadImageLock[];
void BSReadWriteLock_ctor(void*);

void ModManager_init_LoadImageLock()
{
    BSReadWriteLock_ctor(ModManager_LoadImageLock);
}
}   // namespace f4m_142a86150

// @f4 0x142a86150
// ModManager::`dynamic initializer for 'LoginObj''   mainmenu_modmanager.cpp:260
namespace f4m_142a86160 {
void atexit_f(void (*)());
void ModManager_destroy_LoginObj();

void ModManager_init_LoginObj()
{
    atexit_f(ModManager_destroy_LoginObj);
}
}   // namespace f4m_142a86160

// @f4 0x142a86160
// ModManager::`dynamic initializer for 'ManagerObj''   mainmenu_modmanager.cpp:259
namespace f4m_142a86170 {
void atexit_f(void (*)());
void ModManager_destroy_ManagerObj();

void ModManager_init_ManagerObj()
{
    atexit_f(ModManager_destroy_ManagerObj);
}
}   // namespace f4m_142a86170

// @f4 0x142a86170
// ModManager::`dynamic initializer for 'ModsCategoryArray''   mainmenu_modmanager.cpp:262
namespace f4m_142a86180 {
void atexit_f(void (*)());
void ModManager_destroy_ModsCategoryArray();

void ModManager_init_ModsCategoryArray()
{
    atexit_f(ModManager_destroy_ModsCategoryArray);
}
}   // namespace f4m_142a86180

// @f4 0x142a86180
// ModManager::`dynamic initializer for 'ModsDataMap''   mainmenu_modmanager.cpp:263
namespace f4m_142a86190 {
void atexit_f(void (*)());
void ModManager_destroy_ModsDataMap();

void ModManager_init_ModsDataMap()
{
    atexit_f(ModManager_destroy_ModsDataMap);
}
}   // namespace f4m_142a86190

// @f4 0x142a86190
// ModManager::`dynamic initializer for 'PendingImageLoads''   mainmenu_modmanager.cpp:721
namespace f4m_142a861a0 {
extern unsigned char ModManager_PendingImageLoads[];
extern unsigned char DAT_145a67bc8[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void ModManager_destroy_PendingImageLoads();

void ModManager_init_PendingImageLoads()
{
    BSTArrayHeapAllocator_ctor(ModManager_PendingImageLoads);
    BSTArrayBase_ctor(DAT_145a67bc8);
    atexit_f(ModManager_destroy_PendingImageLoads);
}
}   // namespace f4m_142a861a0

// @f4 0x142a861c0
// ModManager::`dynamic initializer for 'PendingRequests''   mainmenu_modmanager.cpp:727
namespace f4m_142a861d0 {
extern unsigned char ModManager_PendingRequests[];
extern unsigned char DAT_145a67bf8[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void ModManager_destroy_PendingRequests();

void ModManager_init_PendingRequests()
{
    BSTArrayHeapAllocator_ctor(ModManager_PendingRequests);
    BSTArrayBase_ctor(DAT_145a67bf8);
    atexit_f(ModManager_destroy_PendingRequests);
}
}   // namespace f4m_142a861d0

// @f4 0x142a861f0
// ModManager::`dynamic initializer for '_BlacklistedModsA''   mainmenu_modmanager.cpp:512
namespace f4m_142a86200 {
extern unsigned char ModManager_BlacklistedModsA[];
extern unsigned char DAT_145a67b90[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void ModManager_destroy_BlacklistedModsA();

void ModManager_init_BlacklistedModsA()
{
    BSTArrayHeapAllocator_ctor(ModManager_BlacklistedModsA);
    BSTArrayBase_ctor(DAT_145a67b90);
    atexit_f(ModManager_destroy_BlacklistedModsA);
}
}   // namespace f4m_142a86200

// @f4 0x142a86220
// ModManager::`dynamic initializer for '_BlacklistedPluginFiles''   mainmenu_modmanager.cpp:513
namespace f4m_142a86230 {
extern unsigned char ModManager_BlacklistedPluginFiles[];
extern unsigned char DAT_145a67ba8[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void ModManager_destroy_BlacklistedPluginFiles();

void ModManager_init_BlacklistedPluginFiles()
{
    BSTArrayHeapAllocator_ctor(ModManager_BlacklistedPluginFiles);
    BSTArrayBase_ctor(DAT_145a67ba8);
    atexit_f(ModManager_destroy_BlacklistedPluginFiles);
}
}   // namespace f4m_142a86230

// @f4 0x142a86250
// ModManager::`dynamic initializer for '_DocsAcceptedA''   mainmenu_modmanager.cpp:268
namespace f4m_142a86260 {
extern unsigned char ModManager_DocsAcceptedA[];
extern unsigned char DAT_145a67b28[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void ModManager_destroy_DocsAcceptedA();

void ModManager_init_DocsAcceptedA()
{
    BSTArrayHeapAllocator_ctor(ModManager_DocsAcceptedA);
    BSTArrayBase_ctor(DAT_145a67b28);
    atexit_f(ModManager_destroy_DocsAcceptedA);
}
}   // namespace f4m_142a86260

// @f4 0x142a86280
// ModManager::`dynamic initializer for '_LegalDocsA''   mainmenu_modmanager.cpp:267
namespace f4m_142a86290 {
extern unsigned char ModManager_LegalDocsA[];
extern unsigned char DAT_145a67b10[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void ModManager_destroy_LegalDocsA();

void ModManager_init_LegalDocsA()
{
    BSTArrayHeapAllocator_ctor(ModManager_LegalDocsA);
    BSTArrayBase_ctor(DAT_145a67b10);
    atexit_f(ModManager_destroy_LegalDocsA);
}
}   // namespace f4m_142a86290

// @f4 0x142a86570
// ModManager::`dynamic initializer for 'strCKMDownloadFolder''   mainmenu_modmanager.cpp:270
namespace f4m_142a86580 {
void atexit_f(void (*)());
void ModManager_destroy_strCKMDownloadFolder();

void ModManager_init_strCKMDownloadFolder()
{
    atexit_f(ModManager_destroy_strCKMDownloadFolder);
}
}   // namespace f4m_142a86580

// @f4 0x142a86580
// ModManager::`dynamic initializer for 'strDefaultEmail''   mainmenu_modmanager.cpp:291
namespace f4m_142a86590 {
void atexit_f(void (*)());
void ModManager_destroy_strDefaultEmail();

void ModManager_init_strDefaultEmail()
{
    atexit_f(ModManager_destroy_strDefaultEmail);
}
}   // namespace f4m_142a86590

// @f4 0x142a86590
// ModManager::`dynamic initializer for 'strEnteredText''   mainmenu_modmanager.cpp:269
namespace f4m_142a865a0 {
void atexit_f(void (*)());
void ModManager_destroy_strEnteredText();

void ModManager_init_strEnteredText()
{
    atexit_f(ModManager_destroy_strEnteredText);
}
}   // namespace f4m_142a865a0

// @f4 0x142a865a0
// ModManager::`dynamic initializer for 'strLastPassword''   mainmenu_modmanager.cpp:281
namespace f4m_142a865b0 {
void atexit_f(void (*)());
void ModManager_destroy_strLastPassword();

void ModManager_init_strLastPassword()
{
    atexit_f(ModManager_destroy_strLastPassword);
}
}   // namespace f4m_142a865b0

// @f4 0x142a865b0
// ModManager::`dynamic initializer for 'strLastUsername''   mainmenu_modmanager.cpp:280
namespace f4m_142a865c0 {
void atexit_f(void (*)());
void ModManager_destroy_strLastUsername();

void ModManager_init_strLastUsername()
{
    atexit_f(ModManager_destroy_strLastUsername);
}
}   // namespace f4m_142a865c0

// @f4 0x142bcda40
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bcda50 {
struct HandleObject {
    virtual ~HandleObject();
    virtual void DeleteThis();
    volatile long flagsAndReferences;
};

struct HandleEntry {
    HandleObject* object;
    uint64_t state;
};

static const int handleCount = 0x200000;
extern HandleEntry DAT_1438cd038[handleCount];

void destroy_HandleEntries()
{
    int remaining = handleCount - 1;
    const HandleEntry* entry = DAT_1438cd038 + handleCount;
    do {
        HandleObject* object = (--entry)->object;
        if (object && ((static_cast<uint32_t>(_InterlockedExchangeAdd(&object->flagsAndReferences, -1)) - 1) & 0x3ff) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142bcda50

// @f4 0x142bcdaa0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bcdab0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bcdab0

// @f4 0x142bcdab0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bcdac0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bcdac0

// @f4 0x142bcdac0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bcdad0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bcdad0

// @f4 0x142bcdad0
// ModManager::`dynamic atexit destructor for 'AsyncRequestLog''
namespace f4m_142bcdae0 {
void BSTArrayBase_dtor(BSTArrayBase* base);               // destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator); // destructor

struct Array_142bcdae0 : BSTArrayHeapAllocator, BSTArrayBase
{
    void BSTArray_DestructItems(uint32_t first, uint32_t count); // destroys a range of elements
};

extern Array_142bcdae0 ModManager_AsyncRequestLog;

// Static destructor of the array: destroys the elements and frees the storage.
void ModManager_destroy_AsyncRequestLog()
{
    if (ModManager_AsyncRequestLog.data)
    {
        ModManager_AsyncRequestLog.BSTArray_DestructItems(0, ModManager_AsyncRequestLog.size);
        ModManager_AsyncRequestLog.Deallocate();
        ModManager_AsyncRequestLog.size = 0;
    }
    BSTArrayBase_dtor(&ModManager_AsyncRequestLog);
    BSTArrayHeapAllocator_dtor(&ModManager_AsyncRequestLog);
}
}   // namespace f4m_142bcdae0

// @f4 0x142bcdb30
// ModManager::`dynamic atexit destructor for 'BlacklistedMods''
namespace f4m_142bcdb40 {
extern void* ModManager_BlacklistedMods;
extern uint32_t DAT_145a67ae8;
extern void* DAT_145a67af0;

void Value_ObjectInterface_ObjectRelease(void*, void*, void*);

void ModManager_destroy_BlacklistedMods()
{
    const bool isSet = (DAT_145a67ae8 >> 6 & 1) != 0;
    if (isSet) {
        Value_ObjectInterface_ObjectRelease(ModManager_BlacklistedMods, &ModManager_BlacklistedMods, DAT_145a67af0);
        ModManager_BlacklistedMods = 0;
    }
    DAT_145a67ae8 = 0;
}
}   // namespace f4m_142bcdb40

// @f4 0x142bcdb80
// ModManager::`dynamic atexit destructor for 'LibraryPluginArray''
namespace f4m_142bcdb90 {
extern void* ModManager_LibraryPluginArray;
extern uint32_t DAT_145a67a88;
extern void* DAT_145a67a90;

void Value_ObjectInterface_ObjectRelease(void*, void*, void*);

void ModManager_destroy_LibraryPluginArray()
{
    const bool isSet = (DAT_145a67a88 >> 6 & 1) != 0;
    if (isSet) {
        Value_ObjectInterface_ObjectRelease(ModManager_LibraryPluginArray, &ModManager_LibraryPluginArray, DAT_145a67a90);
        ModManager_LibraryPluginArray = 0;
    }
    DAT_145a67a88 = 0;
}
}   // namespace f4m_142bcdb90

// @f4 0x142bcdbd0
// ModManager::`dynamic atexit destructor for 'LoginObj''
namespace f4m_142bcdbe0 {
struct Value_142bcdbe0;

class ObjectInterface_142bcdbe0
{
public:
    void Value_ObjectInterface_ObjectRelease(Value_142bcdbe0* value, void* data) throw();     // ObjectRelease
};

struct Value_142bcdbe0
{
    ObjectInterface_142bcdbe0* pObjectInterface;    // 0x00
    uint32_t Type;                                  // 0x08
    void* pData;                                    // 0x10
};

extern ObjectInterface_142bcdbe0* ModManager_LoginObj;    // pObjectInterface
extern uint32_t DAT_145a67a68;                      // Type
extern void* DAT_145a67a70;                         // mValue

inline bool IsManagedValue(uint32_t type) { return (type >> 6) & 1; }

// Destroys the global Value.
void ModManager_destroy_LoginObj()
{
    if (IsManagedValue(DAT_145a67a68))
    {
        ModManager_LoginObj->Value_ObjectInterface_ObjectRelease((Value_142bcdbe0*)&ModManager_LoginObj, DAT_145a67a70);
        ModManager_LoginObj = 0;
    }
    DAT_145a67a68 = 0;
}
}   // namespace f4m_142bcdbe0

// @f4 0x142bcdc20
// ModManager::`dynamic atexit destructor for 'ManagerObj''
namespace f4m_142bcdc30 {
// src: reasoned name — releases a globally cached block, then clears its state word.
extern void* ModManager_ManagerObj;
extern volatile uint32_t DAT_145a67a48;   // shared state: bit 6 says the block is live
extern void* DAT_145a67a50;

extern "C" void Value_ObjectInterface_ObjectRelease(void* block, void* slot, void* allocator);

void CleanupGlobalState()
{
  if (((static_cast<uint8_t>(DAT_145a67a48 >> 6)) & 1) != 0) {
    Value_ObjectInterface_ObjectRelease(ModManager_ManagerObj, &ModManager_ManagerObj, DAT_145a67a50);
    ModManager_ManagerObj = nullptr;
    DAT_145a67a48 = 0;
  } else {
    DAT_145a67a48 = 0;
  }
}
}   // namespace f4m_142bcdc30

// @f4 0x142bcdc70
// ModManager::`dynamic atexit destructor for 'ModsCategoryArray''
namespace f4m_142bcdc80 {
extern void* ModManager_ModsCategoryArray;
extern uint32_t DAT_145a67aa8;
extern void* DAT_145a67ab0;

void Value_ObjectInterface_ObjectRelease(void*, void*, void*);

void ModManager_destroy_ModsCategoryArray()
{
    const bool isSet = (DAT_145a67aa8 >> 6 & 1) != 0;
    if (isSet) {
        Value_ObjectInterface_ObjectRelease(ModManager_ModsCategoryArray, &ModManager_ModsCategoryArray, DAT_145a67ab0);
        ModManager_ModsCategoryArray = 0;
    }
    DAT_145a67aa8 = 0;
}
}   // namespace f4m_142bcdc80

// @f4 0x142bcdcc0
// ModManager::`dynamic atexit destructor for 'ModsDataMap''
namespace f4m_142bcdcd0 {
extern void* ModManager_ModsDataMap;
extern uint32_t DAT_145a67ac8;
extern void* DAT_145a67ad0;

void Value_ObjectInterface_ObjectRelease(void*, void*, void*);

void ModManager_destroy_ModsDataMap()
{
    const bool isSet = (DAT_145a67ac8 >> 6 & 1) != 0;
    if (isSet) {
        Value_ObjectInterface_ObjectRelease(ModManager_ModsDataMap, &ModManager_ModsDataMap, DAT_145a67ad0);
        ModManager_ModsDataMap = 0;
    }
    DAT_145a67ac8 = 0;
}
}   // namespace f4m_142bcdcd0

// @f4 0x142bcdd10
// ModManager::`dynamic atexit destructor for 'PendingImageLoads''
namespace f4m_142bcdd20 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray ModManager_PendingImageLoads;
void BSTArray_DestructItems_2(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void ModManager_destroy_PendingImageLoads()
{
    if (ModManager_PendingImageLoads.heap.data) {
        BSTArray_DestructItems_2(&ModManager_PendingImageLoads, 0, ModManager_PendingImageLoads.base.size);
        ModManager_PendingImageLoads.heap.Deallocate();
        ModManager_PendingImageLoads.base.size = 0;
    }
    BSTArrayBase_dtor(&ModManager_PendingImageLoads.base);
    BSTArrayHeapAllocator_dtor(&ModManager_PendingImageLoads.heap);
}
}   // namespace f4m_142bcdd20

// @f4 0x142bcdd70
// ModManager::`dynamic atexit destructor for 'PendingRequests''
namespace f4m_142bcdd80 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray ModManager_PendingRequests;
void BSTArray_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void ModManager_destroy_PendingRequests()
{
    if (ModManager_PendingRequests.heap.data) {
        BSTArray_DestructItems(&ModManager_PendingRequests, 0, ModManager_PendingRequests.base.size);
        ModManager_PendingRequests.heap.Deallocate();
        ModManager_PendingRequests.base.size = 0;
    }
    BSTArrayBase_dtor(&ModManager_PendingRequests.base);
    BSTArrayHeapAllocator_dtor(&ModManager_PendingRequests.heap);
}
}   // namespace f4m_142bcdd80

// @f4 0x142bcddd0
// ModManager::`dynamic atexit destructor for '_BlacklistedModsA''
namespace f4m_142bcdde0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ModManager_BlacklistedModsA;
void BSTArray_dtor(void *object);

void ModManager_destroy_BlacklistedModsA() { BSTArray_dtor(&ModManager_BlacklistedModsA); }
}   // namespace f4m_142bcdde0

// @f4 0x142bcdde0
// ModManager::`dynamic atexit destructor for '_BlacklistedPluginFiles''
namespace f4m_142bcddf0 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);

extern "C" void* ModManager_BlacklistedPluginFiles;
extern "C" uint32_t DAT_145a67ba8;

extern "C" void ModManager_destroy_BlacklistedPluginFiles()
{
    void* data = ModManager_BlacklistedPluginFiles;
    if (data != nullptr) {
        uint32_t size = DAT_145a67ba8;
        if (size != 0) {
            uint8_t* p = static_cast<uint8_t*>(data);
            for (uint32_t i = 0; i < size; ++i) {
                BSFixedString_dtor(p);
                p += 8;
            }
        }
        reinterpret_cast<BSTArrayHeapAllocator*>(&ModManager_BlacklistedPluginFiles)->Deallocate();
        DAT_145a67ba8 = 0;
    }
    BSTArrayBase_dtor(&DAT_145a67ba8);
    BSTArrayHeapAllocator_dtor(&ModManager_BlacklistedPluginFiles);
}
}   // namespace f4m_142bcddf0

// @f4 0x142bcde50
// ModManager::`dynamic atexit destructor for '_DocsAcceptedA''
namespace f4m_142bcde60 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray ModManager_DocsAcceptedA;
void BSTArray_DestructItems_4(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void ModManager_destroy_DocsAcceptedA()
{
    if (ModManager_DocsAcceptedA.heap.data) {
        BSTArray_DestructItems_4(&ModManager_DocsAcceptedA, 0, ModManager_DocsAcceptedA.base.size);
        ModManager_DocsAcceptedA.heap.Deallocate();
        ModManager_DocsAcceptedA.base.size = 0;
    }
    BSTArrayBase_dtor(&ModManager_DocsAcceptedA.base);
    BSTArrayHeapAllocator_dtor(&ModManager_DocsAcceptedA.heap);
}
}   // namespace f4m_142bcde60

// @f4 0x142bcdeb0
// ModManager::`dynamic atexit destructor for '_LegalDocsA''
namespace f4m_142bcdec0 {
extern BSTArrayHeapAllocator ModManager_LegalDocsA;
extern BSTArrayBase DAT_145a67b10;
void BSPlatform_BSLegalDocument_dtor(void* item);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the global array at 0x145a67b00: its items (BSPlatform_BSLegalDocument_dtor), its block, then the base and allocator.
void ModManager_destroy_LegalDocsA()
{
    char* item = static_cast<char*>(ModManager_LegalDocsA.data);
    if (item) {
        uint32_t count = DAT_145a67b10.size;
        if (count) {
            size_t n = count;
            do {
                BSPlatform_BSLegalDocument_dtor(item);
                item += 0x40;
            } while (--n);
        }
        ModManager_LegalDocsA.Deallocate();
        DAT_145a67b10.size = 0;
    }
    BSTArrayBase_dtor(&DAT_145a67b10);
    BSTArrayHeapAllocator_dtor(&ModManager_LegalDocsA);
}
}   // namespace f4m_142bcdec0

// @f4 0x142bce0e0
// ModManager::`dynamic atexit destructor for 'strCKMDownloadFolder''
namespace f4m_142bce0f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* ModManager_strCKMDownloadFolder;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void ModManager_destroy_strCKMDownloadFolder()
{
    void* rbx = ModManager_strCKMDownloadFolder;
    if (rbx != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, rbx, 0);
        ModManager_strCKMDownloadFolder = 0;
    }
}
}   // namespace f4m_142bce0f0

// @f4 0x142bce140
// ModManager::`dynamic atexit destructor for 'strDefaultEmail''
namespace f4m_142bce150 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* ModManager_strDefaultEmail;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void ModManager_destroy_strDefaultEmail()
{
    void* rbx = ModManager_strDefaultEmail;
    if (rbx != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, rbx, 0);
        ModManager_strDefaultEmail = 0;
    }
}
}   // namespace f4m_142bce150

// @f4 0x142bce1a0
// ModManager::`dynamic atexit destructor for 'strEnteredText''
namespace f4m_142bce1b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* ModManager_strEnteredText;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void ModManager_destroy_strEnteredText()
{
    void* rbx = ModManager_strEnteredText;
    if (rbx != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, rbx, 0);
        ModManager_strEnteredText = 0;
    }
}
}   // namespace f4m_142bce1b0

// @f4 0x142bce200
// ModManager::`dynamic atexit destructor for 'strLastPassword''
namespace f4m_142bce210 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* ModManager_strLastPassword;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void ModManager_destroy_strLastPassword()
{
    void* rbx = ModManager_strLastPassword;
    if (rbx != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, rbx, 0);
        ModManager_strLastPassword = 0;
    }
}
}   // namespace f4m_142bce210

// @f4 0x142bce260
// ModManager::`dynamic atexit destructor for 'strLastUsername''
namespace f4m_142bce270 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* ModManager_strLastUsername;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void ModManager_destroy_strLastUsername()
{
    void* rbx = ModManager_strLastUsername;
    if (rbx != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, rbx, 0);
        ModManager_strLastUsername = 0;
    }
}
}   // namespace f4m_142bce270

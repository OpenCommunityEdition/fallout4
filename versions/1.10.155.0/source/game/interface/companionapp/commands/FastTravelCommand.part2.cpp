#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x1409f8780
// FastTravelCommand::DoExecute   fasttravelcommand.cpp:75
namespace f4m_1409f8790 {
extern "C" char DAT_1438cc980;
extern "C" unsigned int DAT_1438cce00;
void MemoryManager_UpdateInitState(char *apBuffer, unsigned int *apInitFence);

inline MemoryManager &GetMemoryManager() {
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
  return *(MemoryManager *)&DAT_1438cc980;
}

class DynamicMemoryManagementPol;

template <class T, int N, class Policy> class BSStringT {
public:
  BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
  ~BSStringT() {
    T *pData = pString;
    if (pData)
      GetMemoryManager().Deallocate(pData, false);
  }

  T *pString;
  unsigned short sLen;
  unsigned short sMaxLen;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

template <unsigned int A, unsigned int B> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iHandle(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &arOther)
      : iHandle(arOther.iHandle) {}
  unsigned int iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class TESObjectREFR;

extern "C" BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_hNull;

class PipboyMapData {
public:
  BSPointerHandle<TESObjectREFR> GetTravelLocationRefr(unsigned int auiMarkerId) const;
};

class PipboyDataManager {
public:
  char pad0[0x7f0];
  PipboyMapData MapData;
};

extern "C" PipboyDataManager *DAT_1458d0af0;

class PlayerCharacter {
public:
  void QueueFastTravel(BSPointerHandle<TESObjectREFR> ahTarget, bool abAllowAutoSave);
};

extern "C" PlayerCharacter *pPlayer;

class PipboyCommandResult {
public:
  virtual ~PipboyCommandResult();

  static void *operator new(size_t aSize) {
    return GetMemoryManager().Allocate(aSize, 0, false);
  }
  static void operator delete(void *apMemory) {
    GetMemoryManager().Deallocate(apMemory, false);
  }

  const unsigned int uiCommandId;
  const bool bSucceeded;
  const bool bShouldReply;
};

class FastTravelCommandResult : public PipboyCommandResult {
public:
  FastTravelCommandResult(unsigned int auiCommandId, bool abSucceeded,
                          bool abShouldReply, const BSString &arError);
  char pad10[0x18];
};

class PipboyCommand {
public:
  virtual ~PipboyCommand();
  virtual const PipboyCommandResult *DoExecute() = 0;

  unsigned int uiCommandId;
  char padC[0x1c];
};

class FastTravelCommand : public PipboyCommand {
public:
  virtual const PipboyCommandResult *DoExecute();

  unsigned int uiMarkerId;
};

// src: PC_PDB_2019 0x1409f8790
const PipboyCommandResult *FastTravelCommand::DoExecute() {
  BSPointerHandle<TESObjectREFR> locationHandle =
      DAT_1458d0af0->MapData.GetTravelLocationRefr(uiMarkerId);
  if (locationHandle.iHandle != BSUntypedPointerHandle_hNull.iHandle)
    pPlayer->QueueFastTravel(locationHandle, true);
  return new FastTravelCommandResult(uiCommandId, true, true, BSString());
}
}   // namespace f4m_1409f8790

// @f4 0x1409f8900
// CheckHardcoreFastTravelCommand::DoExecute   fasttravelcommand.cpp:109
namespace f4m_1409f8910 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

inline void FreeHeapMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(memory, false);
}

class BSStringT
{
public:
    BSStringT() : data(0), size(0), capacity(0) {}
    ~BSStringT()
    {
        if (data)
            FreeHeapMemory(data);
    }

    void BSStringT_Set(const char* text, uint32_t maxLength);

    char* data;
    uint16_t size;
    uint16_t capacity;
};

extern const char* DAT_14372f050;

bool nsPipboyMenu_CheckHardcoreFastTravel(uint32_t formID);

class FastTravelCommandResult
{
public:
    FastTravelCommandResult* FastTravelCommandResult_ctor(uint32_t commandID, bool succeeded, bool allowed, const BSStringT& message);
};

class CheckHardcoreFastTravelCommand
{
public:
    FastTravelCommandResult* CheckHardcoreFastTravelCommand_DoExecute();

    void* vtable;
    uint32_t unk08;
    uint32_t unk0C;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

FastTravelCommandResult* CheckHardcoreFastTravelCommand::CheckHardcoreFastTravelCommand_DoExecute()
{
    BSStringT message;
    bool allowed = nsPipboyMenu_CheckHardcoreFastTravel(unk28);
    if (!allowed)
        message.BSStringT_Set(DAT_14372f050, 0);
    FastTravelCommandResult* result = 0;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = DAT_1438cc980.Allocate(0x28, 0, false);
    if (memory)
        result = static_cast<FastTravelCommandResult*>(memory)->FastTravelCommandResult_ctor(unk08, true, allowed, message);
    return result;
}
}   // namespace f4m_1409f8910

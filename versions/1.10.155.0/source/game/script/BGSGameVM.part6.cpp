// @f4 0x1413765d0
// GameVM::SaveGameImpl   bgsgamevm.cpp:2583
#include "BSFixedString.h"
class GameVM;
void BSFixedString_ctor(BSFixedString *) throw();
void BSFixedString_dtor(BSFixedString *) throw();
struct CachedString : BSFixedString {
  CachedString() throw() { BSFixedString_ctor(this); }
  ~CachedString() throw() { BSFixedString_dtor(this); }
};
namespace BSScript {
class ICachedErrorMessage;
}
void BSScript_ICachedErrorMessage_ctor(BSScript::ICachedErrorMessage *) throw();
void BSScript_ICachedErrorMessage_dtor(BSScript::ICachedErrorMessage *) throw();
namespace BSScript {
class __declspec(novtable) ICachedErrorMessage {
public:
  ICachedErrorMessage() throw() { BSScript_ICachedErrorMessage_ctor(this); }
  virtual ~ICachedErrorMessage() throw() { BSScript_ICachedErrorMessage_dtor(this); }
  virtual void GetErrorMsg(BSFixedString &) const = 0;
};
namespace Internal {
template <class T> class CachedErrorMessageImpl : public ICachedErrorMessage {
  T message;
  CachedString cache;

public:
  explicit CachedErrorMessageImpl(T text) throw() : message(text) {}
  virtual void GetErrorMsg(BSFixedString &) const;
};
} // namespace Internal
class ErrorLogger {
public:
  enum Severity { kInfo, kWarning, kError, kFatal };

private:
  void PostCachedError(const ICachedErrorMessage &aErrorFunctor, Severity aeSeverity) throw();
  friend class ::GameVM;
  char state[0xa0];
};
} // namespace BSScript

enum StorageError { Written, NoSpace };
typedef unsigned __int64 StorageSize;
struct ScratchMemory {
  char *memory;
  char *data() const { return memory; }
};
struct StreamBuffer {
  StorageSize capacity;
  ScratchMemory storage;
  char *cursor;
  StorageSize used() const { return cursor - storage.data(); }
  StorageSize remaining() const { return capacity - used(); }
  void rewind() { cursor = storage.data(); }
};
class BSStorage;
extern StorageError BSStorage_PrepareStreamBuffer(BSStorage *, StorageSize) throw();
class BSStorage {
public:
  virtual ~BSStorage();
  virtual StorageSize getSize() const = 0;
  virtual StorageSize getPosition() const = 0;
  virtual StorageError seek(StorageSize, unsigned) const = 0;
  virtual StorageError read(StorageSize, void *) const = 0;
  virtual StorageError write(StorageSize, const void *) = 0;
  unsigned refs, flags;
  StreamBuffer *buffer;
  bool buffered;
  template <class T> StorageError put(T value) throw() {
    StorageError error;
    if (buffered && buffer) {
      error = BSStorage_PrepareStreamBuffer(this, sizeof(T));
      if (error == Written) {
        StreamBuffer *active = buffer;
        *reinterpret_cast<T *>(active->cursor) = value;
        active->cursor += sizeof(T);
      }
    } else {
      error = write(sizeof(T), &value);
    }
    return error;
  }
};

struct SaveFileHandleReaderWriter;
void GameScript_SaveFileHandleReaderWriter_ctor(SaveFileHandleReaderWriter *, const void *) throw();
void BSScript_IHandleReaderWriter_dtor(SaveFileHandleReaderWriter *) throw();
namespace BSScript { struct IHandleReaderWriter {}; }
struct SaveFileHandleReaderWriter : BSScript::IHandleReaderWriter {
  void *vtable;
  const void *policy;
  explicit SaveFileHandleReaderWriter(const void *handlePolicy) throw() { GameScript_SaveFileHandleReaderWriter_ctor(this, handlePolicy); }
  ~SaveFileHandleReaderWriter() throw() { BSScript_IHandleReaderWriter_dtor(this); }
};
namespace BSScript { class IVMSaveLoadInterface {
public:
  virtual ~IVMSaveLoadInterface();
  virtual bool SaveGame(BSStorage &, SaveFileHandleReaderWriter &, bool);
  bool Save(BSStorage &storage, SaveFileHandleReaderWriter &handles, bool counting) throw() {
    return SaveGame(storage, handles, counting);
  }
};
}
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned context) throw() : previous(etMemContextS) { etMemContextS = context; }
  ~MemoryContext() throw() { etMemContextS = previous; }
};
class GameVM {
  char vmState[0xb8];
  BSScript::IVMSaveLoadInterface *pSaveLoadInterface;
  char vmPolicies[0x70];
  BSScript::ErrorLogger kLogger;
  char loggerState[0x10];
  char kHandlePolicy[0xa8];
  bool SaveUserLogs(BSStorage &) throw();
  bool GameVM_SaveDelayedFunctors(BSStorage &) throw();
  bool SaveGameImpl(BSStorage &, bool) throw();
};

namespace GameScript {
class TimerEventHandler { public: bool SaveGame(const BSScript::IVMSaveLoadInterface &, BSStorage &) const throw(); };
class LOSEventHandler { public: bool SaveGame(const BSScript::IVMSaveLoadInterface &, const BSScript::IHandleReaderWriter &, BSStorage &) const throw(); };
class SleepEventHandler { public: bool GameScript_SleepEventHandler_SaveGame(void * aSaveLoadInterface, BSStorage &) const throw(); };
class TrackedStatsEventHandler { public: bool SaveGame(const BSScript::IVMSaveLoadInterface &, const BSScript::IHandleReaderWriter &, BSStorage &) const throw(); };
class InventoryEventHandler { public: bool SaveGame(const BSScript::IVMSaveLoadInterface &, BSStorage &) const throw(); };
class CustomEventHandler { public: bool SaveGame(const BSScript::IVMSaveLoadInterface &, BSStorage &) const throw(); };
class CombatEventHandler { public: bool SaveGame(const BSScript::IVMSaveLoadInterface &, const BSScript::IHandleReaderWriter &, BSStorage &) const throw(); };
class DistanceEventHandler { public: bool SaveGame(const BSScript::IVMSaveLoadInterface &, const BSScript::IHandleReaderWriter &, BSStorage &) const throw(); };
class MenuEventHandler { public: bool SaveGame(const BSScript::IVMSaveLoadInterface &, const BSScript::IHandleReaderWriter &, BSStorage &) const throw(); };
class WaitEventHandler { public: bool GameScript_WaitEventHandler_SaveGame(void * aSaveLoadInterface, BSStorage &) const throw(); };
class TeleportEventHandler { public: bool GameScript_TeleportEventHandler_SaveGame(void * aSaveLoadInterface, BSStorage &) const throw(); };
bool SaveAllBindingData(BSStorage &) throw();
class AnimCallbackMgr { public: bool SaveGame(const BSScript::IVMSaveLoadInterface &, BSStorage &) const throw(); };
class PathingCallbackMgr { public: bool SaveGame(BSStorage &) const throw(); };
class QuestCallbackMgr { public: bool SaveGame(BSStorage &) const throw(); };
class SoundCallbackMgr { public: bool SaveGame(BSStorage &) const throw(); };
}
extern GameScript::TimerEventHandler *DAT_1459da230;
extern GameScript::LOSEventHandler *DAT_1459da228;
extern GameScript::SleepEventHandler *DAT_145add090;
extern GameScript::TrackedStatsEventHandler *DAT_145add3c8;
extern GameScript::InventoryEventHandler *DAT_145adcde0;
extern GameScript::CustomEventHandler *DAT_145adccc0;
extern GameScript::CombatEventHandler *DAT_145adcbb0;
extern GameScript::DistanceEventHandler *DAT_1459da220;
extern GameScript::MenuEventHandler *DAT_145adcf00;
extern GameScript::WaitEventHandler *DAT_145add3d0;
extern GameScript::TeleportEventHandler *DAT_145add3c0;
extern GameScript::AnimCallbackMgr *DAT_145adc8f8;
extern GameScript::PathingCallbackMgr *DAT_145adcf30;
extern GameScript::QuestCallbackMgr *DAT_145adcff0;
extern GameScript::SoundCallbackMgr *DAT_145add0c8;
extern const char DAT_142d931b8[], DAT_142d931d8[];

// src: PC_PDB_2019 0x1413765e0
bool GameVM::SaveGameImpl(BSStorage &arStorage, bool abCalculatingFileSize) throw() {
  typedef BSScript::Internal::CachedErrorMessageImpl<const char *> Message;
  if (abCalculatingFileSize)
    kLogger.PostCachedError(Message(DAT_142d931b8), BSScript::ErrorLogger::kInfo);
  else
    kLogger.PostCachedError(Message(DAT_142d931d8), BSScript::ErrorLogger::kInfo);
  SaveFileHandleReaderWriter handleReaderWriter(kHandlePolicy);
  bool saved = pSaveLoadInterface->Save(arStorage, handleReaderWriter, abCalculatingFileSize);
  MemoryContext context(0x12);
  return saved && arStorage.put<unsigned short>(17) == Written
      && DAT_1459da230->SaveGame(*pSaveLoadInterface, arStorage)
      && SaveUserLogs(arStorage)
      && GameVM_SaveDelayedFunctors(arStorage)
      && DAT_1459da228->SaveGame(*pSaveLoadInterface, handleReaderWriter, arStorage)
      && DAT_145add090->GameScript_SleepEventHandler_SaveGame(pSaveLoadInterface, arStorage)
      && DAT_145add3c8->SaveGame(*pSaveLoadInterface, handleReaderWriter, arStorage)
      && DAT_145adcde0->SaveGame(*pSaveLoadInterface, arStorage)
      && DAT_145adccc0->SaveGame(*pSaveLoadInterface, arStorage)
      && DAT_145adcbb0->SaveGame(*pSaveLoadInterface, handleReaderWriter, arStorage)
      && DAT_1459da220->SaveGame(*pSaveLoadInterface, handleReaderWriter, arStorage)
      && DAT_145adcf00->SaveGame(*pSaveLoadInterface, handleReaderWriter, arStorage)
      && DAT_145add3d0->GameScript_WaitEventHandler_SaveGame(pSaveLoadInterface, arStorage)
      && DAT_145add3c0->GameScript_TeleportEventHandler_SaveGame(pSaveLoadInterface, arStorage)
      && GameScript::SaveAllBindingData(arStorage)
      && DAT_145adc8f8->SaveGame(*pSaveLoadInterface, arStorage)
      && DAT_145adcf30->SaveGame(arStorage)
      && DAT_145adcff0->SaveGame(arStorage)
      && DAT_145add0c8->SaveGame(arStorage);
}

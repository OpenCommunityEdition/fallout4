#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include "BSTArray.h"
#include <utility>

// @f4 0x14271d9f0
// BSScript::CompiledScriptLoader::Clone   bsscriptcompiledscriptloader.cpp:42
namespace f4m_14271da00 {
// src: PC_PDB_2019 0x14271da00

// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

class BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld) {
            if (pNew) {
                _InterlockedIncrement(reinterpret_cast<long*>(&pNew->uiRefCount));
            }
            pPtr = pNew;
            if (pOld && _InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0) {
                delete pOld;
            }
        }
        return *this;
    }

    T* pPtr;
};

namespace BSScript {
class ErrorLogger;

class IStore {
public:
    virtual ~IStore();

    unsigned int uiRefCount;
};

namespace Internal {
class ReadableStringTable {
public:
    ReadableStringTable();

    unsigned char unknown0[0x18];
};
}

struct ILoader {
    virtual ILoader* Clone() const = 0;
};

class CompiledScriptLoader : public ILoader {
public:
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    CompiledScriptLoader(ErrorLogger& arErrorHandler, bool abLoadDebugInfo, bool abLoadDocStrings)
        : rErrorHandler(arErrorHandler), ucFileMajorVersion(0), ucFileMinorVersion(0), ucLoadFlags(0)
    {
        if (abLoadDebugInfo) {
            ucLoadFlags |= 1;
        }
        if (abLoadDocStrings) {
            ucLoadFlags |= 2;
        }
    }
    virtual ILoader* Clone() const;
    bool GetLoadDebugInformation() const { return (ucLoadFlags & 1) != 0; }
    bool GetLoadDocStrings() const { return GetLoadDebugInformation() && (ucLoadFlags & 2) != 0; }

    ErrorLogger& rErrorHandler;                                                // 0x08
    BSTSmartPointer<IStore, BSTSmartPointerIntrusiveRefCount> pScriptStore;    // 0x10
    Internal::ReadableStringTable StringTable;                                 // 0x18
    unsigned char ucFileMajorVersion;                                          // 0x30
    unsigned char ucFileMinorVersion;                                          // 0x31
    unsigned char ucLoadFlags;                                                 // 0x32
};

ILoader* CompiledScriptLoader::Clone() const
{
    MemoryContextScope Context(0x15);
    CompiledScriptLoader* pClone = new CompiledScriptLoader(rErrorHandler, GetLoadDebugInformation(), GetLoadDocStrings());
    pClone->pScriptStore = pScriptStore;
    return pClone;
}
}
}   // namespace f4m_14271da00

// @f4 0x14271db60
// BSScript::CompiledScriptLoader::GetClass   bsscriptcompiledscriptloader.cpp:61
namespace f4m_14271db70 {
// BSScript::CompiledScriptLoader::GetClass: loads the named compiled script into arUnlinkedClass under the script
// loader memory context. Notes the thread's error/fatal counts, clears the class, opens the script through the
// store (fatal error if there is no store or it cannot be opened), reads header, string table, debug info, user
// flags and the object, then clears the string table and closes the store. Succeeds only if every step worked and
// no new errors or fatal errors were posted meanwhile.
// No exception frame in the game: builds without /EHsc.
// Q14: the CachedErrorMessageImpl<lambda_de202769c8cb78fbd5d5b701638899ab> / <lambda_2f1b5f214f0a62905ff748180067474c>
// vtables cannot bind by name (VC2012 lambda hashes depend on the source path), so novtable stand-ins install
// extern DAT_14307d2c0 / DAT_14307d2d8 as the vptr (user OK 2026-12-03).

extern __declspec(thread) int etMemContextS;   // current memory context

// stand-in for the scoped memory-context switch (as verified 0x14066dc80)
struct AutoMemContext {
    AutoMemContext(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
    ~AutoMemContext() { etMemContextS = iOld; }
    int iOld;
};

namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
    T* ptr;
public:
    T* operator->() const { return ptr; }
    operator bool() const { return ptr != 0; }
};

namespace BSScript {
class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMessage(BSFixedString& arMessage) const = 0;
};

namespace Internal {
template <class T>
class __declspec(novtable) CachedErrorMessageVtable : public ICachedErrorMessage {
protected:
    // Q14: stand-in vptr store for the lambda-named vtable (see file header)
    CachedErrorMessageVtable() { *reinterpret_cast<const void* const**>(this) = T::Vtable(); }
};

template <class T>
class __declspec(novtable) CachedErrorMessageImpl : public CachedErrorMessageVtable<T> {
public:
    CachedErrorMessageImpl(const T& arFunctor) : rFunctor(arFunctor) {}
    virtual void GetErrorMessage(BSFixedString& arMessage) const;

    const T& rFunctor;                     // 08
    mutable BSFixedString sCachedMessage;  // 10
};

class ReadableStringTable {
public:
    void Clear();

    void* pData[3];   // 00
};
}

class ErrorLogger {
public:
    enum Severity { kInfo = 0, kWarning, kError, kFatal };

    unsigned int GetThreadErrorCount() const;
    unsigned int GetThreadFatalCount() const;

    template <class T>
    void PostError(const T& arFunctor, Severity aeSeverity) {
        PostCachedError(Internal::CachedErrorMessageImpl<T>(arFunctor), aeSeverity);
    }

private:
    void PostCachedError(const ICachedErrorMessage& arError, Severity aeSeverity);
};

class IStore {
public:
    virtual ~IStore();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual bool Open(const char* apFileName);   // 30
    virtual void Close();                        // 38
};

namespace UnlinkedTypes {
struct Object {
    void ClearClassInfo();
};
}

class ILoader {
public:
    virtual ~ILoader();
};

class CompiledScriptLoader : public ILoader {
public:
    virtual bool GetClass(const char* asName, UnlinkedTypes::Object& arUnlinkedClass);

protected:
    bool ReadHeader(UnlinkedTypes::Object& arUnlinkedClass);
    bool ReadStringTable();
    bool ReadDebuggingInfo(UnlinkedTypes::Object& arUnlinkedClass, const BSFixedString& asName);
    bool ReadUserFlagInfo(UnlinkedTypes::Object& arUnlinkedClass);
    bool FindObject(UnlinkedTypes::Object& arUnlinkedClass, const BSFixedString& asName);

    ErrorLogger& rErrorHandler;                    // 08
    BSTSmartPointer<IStore> pScriptStore;          // 10
    Internal::ReadableStringTable StringTable;     // 18
    unsigned char ucFileMajorVersion;              // 30
    unsigned char ucFileMinorVersion;              // 31
    unsigned char ucLoadFlags;                     // 32
};
}

extern const void* const DAT_14307d2c0[];   // vtable of CachedErrorMessageImpl<lambda_de202769c8cb78fbd5d5b701638899ab>
extern const void* const DAT_14307d2d8[];   // vtable of CachedErrorMessageImpl<lambda_2f1b5f214f0a62905ff748180067474c>

namespace BSScript {
// the "no script store" lambda's closure: [&asName]
struct NoStoreErrorClosure_14271db70 {
    NoStoreErrorClosure_14271db70(const char*& arName) : asName(arName) {}
    static const void* const* Vtable() { return DAT_14307d2c0; }
    const char*& asName;
};
// the "cannot open" lambda's closure: [&asName]
struct OpenErrorClosure_14271db70 {
    OpenErrorClosure_14271db70(const char*& arName) : asName(arName) {}
    static const void* const* Vtable() { return DAT_14307d2d8; }
    const char*& asName;
};
}

// src: PC_PDB_2019 0x14271db70
bool BSScript::CompiledScriptLoader::GetClass(const char* asName, UnlinkedTypes::Object& arUnlinkedClass) {
    AutoMemContext kContext(0x15);
    const unsigned int uiErrorCount = rErrorHandler.GetThreadErrorCount();
    const unsigned int uiFatalCount = rErrorHandler.GetThreadFatalCount();
    arUnlinkedClass.ClearClassInfo();
    bool bResult = true;
    if (!pScriptStore) {
        rErrorHandler.PostError(NoStoreErrorClosure_14271db70(asName), ErrorLogger::kFatal);
        bResult = false;
    } else if (!pScriptStore->Open(asName)) {
        rErrorHandler.PostError(OpenErrorClosure_14271db70(asName), ErrorLogger::kFatal);
        bResult = false;
    }
    BSFixedString sName(asName);
    bResult = bResult && ReadHeader(arUnlinkedClass) && ReadStringTable() && ReadDebuggingInfo(arUnlinkedClass, sName) &&
              ReadUserFlagInfo(arUnlinkedClass) && FindObject(arUnlinkedClass, sName);
    StringTable.Clear();
    if (pScriptStore)
        pScriptStore->Close();
    bResult = bResult && rErrorHandler.GetThreadErrorCount() == uiErrorCount && rErrorHandler.GetThreadFatalCount() == uiFatalCount;
    return bResult;
}
}   // namespace f4m_14271db70

// @f4 0x1427203f0
// BSScript::CompiledScriptLoader::ReadUserFlagInfo   bsscriptcompiledscriptloader.cpp:656
namespace f4m_142720400 {
struct BSFixedString;
void BSFixedString_ctor(BSFixedString *);
void BSFixedString_dtor(BSFixedString *);
void BSFixedString_ctor_2(BSFixedString *, const BSFixedString *);

struct BSFixedString
{
    const char *entry;
    BSFixedString()
    {
        BSFixedString_ctor(this);
    }
    ~BSFixedString()
    {
        BSFixedString_dtor(this);
    }
};

namespace BSScript
{
class ICachedErrorMessage;
class ErrorLogger;
namespace Internal
{
struct ReadableStringTable
{
    void *scrapPages;
    void *entries;
    int indexSize;
};
} // namespace Internal
} // namespace BSScript

void BSScript_ICachedErrorMessage_ctor(BSScript::ICachedErrorMessage *);
void BSScript_ICachedErrorMessage_dtor(BSScript::ICachedErrorMessage *);
void BSScript_ErrorLogger_PostCachedError(BSScript::ErrorLogger *, const BSScript::ICachedErrorMessage &, const char *,
                   unsigned);

namespace BSScript
{
class __declspec(novtable) ICachedErrorMessage
{
  public:
    ICachedErrorMessage()
    {
        BSScript_ICachedErrorMessage_ctor(this);
    }
    virtual ~ICachedErrorMessage()
    {
        BSScript_ICachedErrorMessage_dtor(this);
    }
    virtual void GetErrorMsg(BSFixedString &) const = 0;
};

namespace Internal
{
template <class T> class CachedErrorMessageImpl : public ICachedErrorMessage
{
    T message;
    BSFixedString cache;

  public:
    explicit CachedErrorMessageImpl(T text) : message(text)
    {
    }
    virtual void GetErrorMsg(BSFixedString &) const;
};
} // namespace Internal
class IStore
{
  public:
    virtual ~IStore();
    virtual size_t GetSize() const = 0;
    virtual size_t GetPosition() const = 0;
    virtual unsigned Seek(size_t offset, unsigned origin) const = 0;
    virtual unsigned Read(size_t size, void *out) const = 0;
    virtual unsigned Write(size_t, const void *) = 0;
    virtual void StoreSlot6() = 0;
    virtual void StoreSlot7() = 0;
    virtual const BSFixedString &GetName() const = 0;
    template <class T> bool ReadValue(T &value) const
    {
        T temp;
        if (Read(sizeof(T), &temp))
            return false;
        value = temp;
        return true;
    }
};
} // namespace BSScript
typedef BSScript::Internal::ReadableStringTable StringTable;
typedef BSScript::IStore Store;
typedef BSScript::ErrorLogger Logger;
bool Internal_ReadableStringTable_ReadString(StringTable *, Store *, BSFixedString *);

extern const char *BSFixedString_QString(const BSFixedString *);

extern void BSCRC32_GenerateCRC(unsigned *, const char *, unsigned);
struct FlagMap;
extern void BSTScatterTableBase_Rehash(FlagMap *);
struct FlagEntry
{
    BSFixedString name;
    unsigned char index;
    FlagEntry *next;
    void construct(const BSFixedString &key, const unsigned char &value, FlagEntry *tail)
    {
        BSFixedString_ctor_2(&name, &key);
        index = value;
        next = tail;
    }
};
struct FlagMap
{
    unsigned flags, capacity, freeCount, lastFree;
    FlagEntry *sentinel;
    void *allocator;
    FlagEntry *entries;
    bool updateExisting(FlagEntry *home, const BSFixedString &name,
                        const unsigned char &index) const
    {
        FlagEntry *entry = home;
        do
        {
            if (entry->name.entry == name.entry)
            {
                entry->index = index;
                return true;
            }
            entry = entry->next;
        } while (entry != sentinel);
        return false;
    }
    void insertCollision(FlagEntry *base, FlagEntry *home, FlagEntry *spare,
                         const BSFixedString &name, const unsigned char &index)
    {
        FlagEntry *owner = base + (hash(home->name) & (capacity - 1));
        if (home == owner)
        {
            spare->construct(name, index, home->next);
            home->next = spare;
        }
        else
        {
            while (owner->next != home)
                owner = owner->next;
            memcpy_s(spare, sizeof(FlagEntry), home, sizeof(FlagEntry));
            owner->next = spare;
            home->construct(name, index, sentinel);
        }
    }
    bool tryInsert(unsigned hashValue, const BSFixedString &name, const unsigned char &index)
    {
        FlagEntry *base = entries;
        if (base)
        {
            unsigned mask = capacity - 1;
            FlagEntry *home = base + (hashValue & mask);
            if (!home->next)
            {
                home->construct(name, index, sentinel);
                --freeCount;
                return true;
            }
            if (updateExisting(home, name, index))
                return true;
            FlagEntry *spare = 0;
            unsigned available = freeCount;
            if (available)
            {
                while (!spare)
                {
                    lastFree = (lastFree - 1) & mask;
                    if (!entries[lastFree].next)
                        spare = entries + lastFree;
                }
                freeCount = available - 1;
                insertCollision(base, home, spare, name, index);
                return true;
            }
        }
        return false;
    }
    static unsigned hash(const BSFixedString &name)
    {
        unsigned result;
        BSCRC32_GenerateCRC(&result, name.entry, 0);
        return result;
    }
};
struct UnlinkedScriptObject
{
    unsigned char objectMetadata[0x98];
    FlagMap userFlags;
};
struct CompiledScriptLoader
{
    void *vtable;
    Logger *logger;
    Store *store;
    StringTable stringTable;
};
bool BSScript_CompiledScriptLoader_ReadUserFlagInfo(CompiledScriptLoader *reader, UnlinkedScriptObject *object)
{
    bool ok = true;
    unsigned short count = 0;
    if (!reader->store->ReadValue(count))
    {
        const char *source = BSFixedString_QString(&reader->store->GetName());
        Logger *logger = reader->logger;
        BSScript_ErrorLogger_PostCachedError(logger,
                      BSScript::Internal::CachedErrorMessageImpl<const char *>(
                          "Error reading user flag info count from store."),
                      source, 3);
        ok = false;
    }
    for (unsigned i = 0; ok && i < count; ++i)
    {
        BSFixedString name;
        if (!Internal_ReadableStringTable_ReadString(&reader->stringTable, reader->store, &name))
        {
            const char *source = BSFixedString_QString(&reader->store->GetName());
            Logger *logger = reader->logger;
            BSScript_ErrorLogger_PostCachedError(logger,
                          BSScript::Internal::CachedErrorMessageImpl<const char *>(
                              "Error reading user flag name from store."),
                          source, 3);
            ok = false;
        }
        if (ok)
        {
            unsigned char index;
            if (!reader->store->ReadValue(index))
            {
                const char *source = BSFixedString_QString(&reader->store->GetName());
                Logger *logger = reader->logger;
                BSScript_ErrorLogger_PostCachedError(logger,
                              BSScript::Internal::CachedErrorMessageImpl<const char *>(
                                  "Error reading user flag index from store."),
                              source, 3);
                ok = false;
            }
            else
            {
                FlagMap &map = object->userFlags;
                unsigned hashValue = FlagMap::hash(name);
                while (!map.tryInsert(hashValue, name, index))
                    BSTScatterTableBase_Rehash(&map);
            }
        }
    }
    return ok;
}
}   // namespace f4m_142720400

// @f4 0x142720750
// BSScript::CompiledScriptLoader::FindObject   bsscriptcompiledscriptloader.cpp:692
namespace f4m_142720760 {
class BSFixedString;
void BSFixedString_ctor(BSFixedString *);
void BSFixedString_dtor(BSFixedString *);

class BSFixedString {
public:
  const char *entry;
  BSFixedString() { BSFixedString_ctor(this); }
  ~BSFixedString() { BSFixedString_dtor(this); }
};

namespace BSScript {
class ICachedErrorMessage;
class ErrorLogger;
namespace Internal {
struct ReadableStringTable {
  void *scrapPages;
  void *entries;
  int indexSize;
};
} // namespace Internal
} // namespace BSScript

void BSScript_ICachedErrorMessage_ctor(BSScript::ICachedErrorMessage *);
void BSScript_ICachedErrorMessage_dtor(BSScript::ICachedErrorMessage *);
void BSScript_ErrorLogger_PostCachedError(BSScript::ErrorLogger *,
                   const BSScript::ICachedErrorMessage &, const char *,
                   unsigned);

namespace BSScript {
class __declspec(novtable) ICachedErrorMessage {
public:
  ICachedErrorMessage() { BSScript_ICachedErrorMessage_ctor(this); }
  virtual ~ICachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }
  virtual void GetErrorMsg(BSFixedString &) const = 0;
};

namespace Internal {
template <class T> class CachedErrorMessageImpl : public ICachedErrorMessage {
  T message;
  BSFixedString cache;

public:
  explicit CachedErrorMessageImpl(T text) : message(text) {}
  virtual void GetErrorMsg(BSFixedString &) const;
};
} // namespace Internal
class IStore {
public:
  virtual ~IStore();
  virtual size_t GetSize() const = 0;
  virtual size_t GetPosition() const = 0;
  virtual unsigned Seek(size_t offset, unsigned origin) const = 0;
  virtual unsigned Read(size_t size, void *out) const = 0;
  virtual unsigned Write(size_t, const void *) = 0;
  virtual void StoreSlot6() = 0;
  virtual void StoreSlot7() = 0;
  virtual const BSFixedString &GetName() const = 0;
  template <class T> bool ReadValue(T &value) const {
    T temp;
    if (Read(sizeof(T), &temp))
      return false;
    value = temp;
    return true;
  }
};
} // namespace BSScript
typedef BSScript::Internal::ReadableStringTable StringTable;
typedef BSScript::IStore Store;
typedef BSScript::ErrorLogger Logger;
bool Internal_ReadableStringTable_ReadString(StringTable *, Store *, BSFixedString *);

extern const char *BSFixedString_QString(const BSFixedString *);

extern const char DAT_14307d398;
namespace BSScript {
namespace UnlinkedTypes {
struct Object {
  char classInfo[0xc0];
  BSFixedString name;
};
} // namespace UnlinkedTypes
struct NameCapture {
  const BSFixedString &name;
};
struct ErrorMessageBase {
  const void *methods;
  ErrorMessageBase(const void *vt) {
    BSScript_ICachedErrorMessage_ctor(reinterpret_cast<ICachedErrorMessage *>(this));
    methods = vt;
  }
  ~ErrorMessageBase() {
    BSScript_ICachedErrorMessage_dtor(reinterpret_cast<ICachedErrorMessage *>(this));
  }
};
struct MissingNameMessage : ErrorMessageBase {
  const NameCapture *message;
  BSFixedString cache;
  MissingNameMessage(const NameCapture &n)
      : ErrorMessageBase(&DAT_14307d398), message(&n) {}
};
} // namespace BSScript
extern void UnlinkedTypes_Object_ClearClassInfo(BSScript::UnlinkedTypes::Object *);
namespace BSScript {
class CompiledScriptLoader {
  void *loaderMethods;
  ErrorLogger &rErrorHandler;
  IStore *pScriptStore;
  Internal::ReadableStringTable StringTable;
  unsigned char ucFileMajorVersion, ucFileMinorVersion, ucLoadFlags;

protected:
  bool ReadObject(UnlinkedTypes::Object &);

protected:
  bool FindObject(UnlinkedTypes::Object &, const BSFixedString &);
};
// src: PC_PDB_2019 0x142720760
bool CompiledScriptLoader::FindObject(UnlinkedTypes::Object &arUnlinkedClass,
                                      const BSFixedString &asObjectName) {
  bool ok = true;
  unsigned short count = 0;
  if (!pScriptStore->ReadValue(count)) {
    const char *source = BSFixedString_QString(&pScriptStore->GetName());
    ErrorLogger &logger = rErrorHandler;
    BSScript_ErrorLogger_PostCachedError(&logger,
                  Internal::CachedErrorMessageImpl<const char *>(
                      "Error reading object count from store."),
                  source, 3);
    ok = false;
  }
  bool found = false;
  for (int i = 0; ok && !found && i < count; ++i) {
    UnlinkedTypes_Object_ClearClassInfo(&arUnlinkedClass);
    if (!Internal_ReadableStringTable_ReadString(&StringTable, pScriptStore, &arUnlinkedClass.name)) {
      const char *source = BSFixedString_QString(&pScriptStore->GetName());
      ErrorLogger &logger = rErrorHandler;
      BSScript_ErrorLogger_PostCachedError(&logger,
                    Internal::CachedErrorMessageImpl<const char *>(
                        "Error reading object name from store."),
                    source, 3);
      ok = false;
    }
    if (ok) {
      int size;
      if (!pScriptStore->ReadValue(size)) {
        const char *source = BSFixedString_QString(&pScriptStore->GetName());
        ErrorLogger &logger = rErrorHandler;
        BSScript_ErrorLogger_PostCachedError(&logger,
                      Internal::CachedErrorMessageImpl<const char *>(
                          "Error reading object size from store."),
                      source, 3);
        ok = false;
      } else if (arUnlinkedClass.name.entry != asObjectName.entry) {
        pScriptStore->Seek(size, 1);
      } else {
        ok = ReadObject(arUnlinkedClass);
        found = true;
      }
    }
  }
  if (ok && !found) {
    const char *source = BSFixedString_QString(&pScriptStore->GetName());
    NameCapture capture = {asObjectName};
    ErrorLogger &logger = rErrorHandler;
    MissingNameMessage error(capture);
    BSScript_ErrorLogger_PostCachedError(&logger, reinterpret_cast<const ICachedErrorMessage &>(error),
                  source, 2);
  }
  return ok;
}
} // namespace BSScript
}   // namespace f4m_142720760

// @f4 0x142723ba0
// BSScript::CompiledScriptLoader::ReadFunctionData   bsscriptcompiledscriptloader.cpp:1339
namespace f4m_142723bb0 {
// MemoryManager::GetSingleton's storage and its initialization fence.
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

// The vtables of BSScript::Internal::CachedErrorMessageImpl<lambda> for the two messages of this function.  src: RTTI
// The closure types' names hash the original source path, so the vtables are stored by address.
extern const void* DAT_14307d4b8[];
extern const void* DAT_14307d4d0[];

class ScrapHeap
{
public:
    void* Allocate(uint64_t auiSize, uint64_t auiAlignment);
};

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
        {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    const char* QString() const;

    const char* data;
};

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual int Seek(uint64_t auiOffset, int aiOrigin) const;
    virtual int Read(uint64_t auiNumBytes, char* apBytes) const;
    virtual int Write(uint64_t auiNumBytes, const char* apBytes);
};

template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }
    T& operator*() const { return *pObject; }

    T* pObject;
};

// ICachedErrorMessage's constructor and destructor (0x14270a120, 0x14270a140).
void BSScript_ICachedErrorMessage_ctor(void* apMessage);
void BSScript_ICachedErrorMessage_dtor(void* apMessage);

namespace BSScript
{
class CompiledScriptLoader;

class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
};

class ErrorLogger
{
public:
    enum Severity
    {
        kInfo = 0,
        kWarning = 1,
        kError = 2,
        kFatal = 3
    };

    template <class T>
    void PostCachedError(const void* const* apVtable, const T& arFunctor, const char* apFileName, Severity aeSeverity);

private:
    void PostCachedError(const ICachedErrorMessage& arMessage, const char* apFileName, Severity aeSeverity);
};

class IStore : public BSStorage
{
public:
    virtual bool Open(const char* apFileName) = 0;
    virtual void Close() = 0;
    virtual const BSFixedString& GetRelPath() = 0;
};

namespace Internal
{
class ReadableStringTable
{
public:
    void* pStringTable;
    void* pEntries;
    uint64_t uiCount;
};

// ICachedErrorMessage as seen by the impl classes: constructed and destroyed by the real functions, then given the
// impl's vtable.
struct CachedErrorMessageBase
{
    CachedErrorMessageBase(const void* const* apVtable)
    {
        BSScript_ICachedErrorMessage_ctor(this);
        vtable = apVtable;
    }
    ~CachedErrorMessageBase() { BSScript_ICachedErrorMessage_dtor(this); }

    operator const ICachedErrorMessage&() const { return *reinterpret_cast<const ICachedErrorMessage*>(this); }

    const void* const* vtable;
};

// CachedErrorMessageImpl<T>: keeps a reference to the functor that formats the message, and the message once built.
template <class T>
struct CachedErrorMessageImpl : public CachedErrorMessageBase
{
    CachedErrorMessageImpl(const void* const* apVtable, const T& arFunctor)
        : CachedErrorMessageBase(apVtable), rFunctor(arFunctor)
    {
    }

    const T& rFunctor;
    BSFixedString kCachedMessage;
};

// The closure of the message lambdas: the function name, captured by reference.
struct NameCapture
{
    NameCapture(const BSFixedString& arName) : rName(arName) {}

    const BSFixedString& rName;
};
}

template <class T>
inline void ErrorLogger::PostCachedError(const void* const* apVtable, const T& arFunctor, const char* apFileName,
                                         Severity aeSeverity)
{
    PostCachedError(Internal::CachedErrorMessageImpl<T>(apVtable, arFunctor), apFileName, aeSeverity);
}

namespace UnlinkedTypes
{
class Function
{
public:
    Function();
    ~Function();

    static void* operator new(size_t stSize)
    {
        ScrapHeap* pHeap = MemoryManager::GetSingleton().GetThreadScrapHeap();
        ScrapHeap** ppBlock = static_cast<ScrapHeap**>(pHeap->Allocate(stSize + sizeof(ScrapHeap*), 8));
        if (ppBlock)
        {
            *ppBlock = pHeap;
            ++ppBlock;
        }
        return ppBlock;
    }

    bool ReadFromStorage(const Internal::ReadableStringTable& arStringTable, const BSStorage& arStorage,
                         uint8_t aucMajorVersion, uint8_t aucMinorVersion, bool abDebugInfo, const char* apFileName,
                         ErrorLogger& arErrorLogger);
    void Swap(Function& arOther);

    char pad00[0x10];
    bool bIsNative;
    char pad11[0x78 - 0x11];
    uint32_t uiInstructionCount;
    char pad7c[0xa8 - 0x7c];
    uint32_t uiLocalCount;
    char padac[0xe8 - 0xac];
};
}

class ILoader
{
public:
    virtual ~ILoader();
};

class CompiledScriptLoader : public ILoader
{
protected:
    bool ReadFunctionData(const BSFixedString& asName, UnlinkedTypes::Function*& arpResult);

    ErrorLogger& rErrorHandler;
    BSTSmartPointer<IStore> pScriptStore;
    Internal::ReadableStringTable StringTable;
    uint8_t ucFileMajorVersion;
    uint8_t ucFileMinorVersion;
    uint8_t ucLoadFlags;
};

// Reads one function's data from the store into a new scrap-heap Function; native functions that carry code or
// locals are reported as errors.
// src: PC_PDB_2019 0x142723bb0
bool CompiledScriptLoader::ReadFunctionData(const BSFixedString& asName, UnlinkedTypes::Function*& arpResult)
{
    UnlinkedTypes::Function kfunction;
    const char* pFileName = pScriptStore->GetRelPath().QString();
    // Debug information is read only when both load flags are set; the int-valued select keeps the two bit tests as
    // branches (a plain && or a bool ternary is lowered differently).
    bool bResult = kfunction.ReadFromStorage(StringTable, *pScriptStore, ucFileMajorVersion, ucFileMinorVersion,
                                             ((ucLoadFlags & 1) && (ucLoadFlags & 2)) ? 1 : 0, pFileName, rErrorHandler);
    if (bResult)
    {
        if (kfunction.bIsNative)
        {
            if (kfunction.uiInstructionCount > 0)
            {
                // The file name is fetched before the message object (and its closure) is built.
                const char* pErrorFileName = pScriptStore->GetRelPath().QString();
                rErrorHandler.PostCachedError(DAT_14307d4b8, Internal::NameCapture(asName), pErrorFileName,
                                              ErrorLogger::kError);
            }
            if (kfunction.uiLocalCount > 0)
            {
                const char* pErrorFileName = pScriptStore->GetRelPath().QString();
                rErrorHandler.PostCachedError(DAT_14307d4d0, Internal::NameCapture(asName), pErrorFileName,
                                              ErrorLogger::kError);
            }
        }
        arpResult = new UnlinkedTypes::Function;
        arpResult->Swap(kfunction);
    }
    else
    {
        arpResult = 0;
    }
    return bResult;
}
}
}   // namespace f4m_142723bb0

// @f4 0x142723df0
// BSScript::CompiledScriptLoader::VerifyFunctionSignatures   bsscriptcompiledscriptloader.cpp:1383
namespace f4m_142723e00 {
// src: PC_PDB_2019 0x142723e00 BSScript::CompiledScriptLoader::VerifyFunctionSignatures (BSScript/BSScriptCompiledScriptLoader.cpp)

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString& aRHS);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& aRHS);
    const char* QString() const;
    bool operator==(const BSFixedString& aRHS) const { return pData == aRHS.pData; }
    const char* pData;
};

namespace BSCRC32 {
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiStart);
}

extern BSFixedString sEmptyStateNameC;
extern const void* const DAT_14307d4e8;

template <class K, class V>
struct BSTScatterTableKV {
    BSTScatterTableKV(const K& aKey, const V& aValue) : key(aKey), value(aValue) {}
    K key;
    V value;
};

struct BSTScatterTableDefaultKVStorage {};
template <class K, class V, class Storage = BSTScatterTableDefaultKVStorage>
struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> class BSTScatterTableScrapAllocator {};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {};

template <class Traits>
class BSTScatterTableBase;

template <class K, class V>
class BSTScatterTableBase<
    BSTScatterTableTraits<
        K, V,
        BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableScrapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >,
        8> >
{
public:
    typedef BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableKV<K, V> KV;

    struct const_iterator {
        const_iterator() : pCurr(0), pEnd(0) {}
        const_iterator(Entry* apCurr, Entry* apEnd) : pCurr(apCurr), pEnd(apEnd) {}

        bool operator!=(const const_iterator& aRHS) const { return pCurr != aRHS.pCurr; }

        void operator++()
        {
            do {
                ++pCurr;
            } while (pCurr < pEnd && !pCurr->pNext);
        }

        void SkipEmpty()
        {
            for (bool b = true; b; ) {
                if (pCurr < pEnd && !pCurr->pNext)
                    ++pCurr;
                else
                    b = false;
            }
        }
        Entry* pCurr;
        Entry* pEnd;
    };

    static __forceinline unsigned int HashKey(const K& aKey)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(aKey.pData), 0);
        return uiCRC;
    }

    __forceinline const_iterator begin() const
    {
        const_iterator it;
        if (pEntries) {
            it.pCurr = pEntries;
            it.pEnd = pEntries + uiSize;
            const_iterator& rit = it;
            rit.SkipEmpty();
        }
        return it;
    }

    __forceinline const_iterator end() const
    {
        Entry* pEnd = pEntries ? pEntries + uiSize : 0;
        return const_iterator(pEnd, pEnd);
    }

    __forceinline Entry* FindEntry(const K& aKey) const
    {
        unsigned int uiHash = HashKey(aKey);
        Entry* pResult = 0;
        if (pEntries) {
            Entry* pEntry = pEntries + (uiHash & (uiSize - 1));
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key == aKey) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    __forceinline bool GetAt(const K& aKey, V& arOut) const
    {
        Entry* pEntry = FindEntry(aKey);
        bool bFound = (pEntry != 0);
        if (bFound)
            arOut = pEntry->value;
        return bFound;
    }

    __forceinline void SetAt(const K& aKey, const V& aValue)
    {
        unsigned int uiHash = HashKey(aKey);
        for (;;) {
            if (pEntries) {
                Entry* pEntry = &pEntries[uiHash & (uiSize - 1)];
                unsigned int uiMask = uiSize - 1;
                if (!pEntry->pNext) {
                    new (pEntry) KV(aKey, aValue);
                    --uiFreeCount;
                    pEntry->pNext = pSentinel;
                    return;
                }
                Entry* pCurr = pEntry;
                for (;;) {
                    if (pCurr->key == aKey) {
                        pCurr->value = aValue;
                        return;
                    }
                    pCurr = pCurr->pNext;
                    if (pCurr == pSentinel)
                        break;
                }
                Entry* pFree = 0;
                if (uiFreeCount) {
                    unsigned int uiIdx = uiLastFreeIndex;
                    do {
                        uiIdx = (uiIdx - 1) & uiMask;
                        Entry* pCand = pEntries + uiIdx;
                        if (!pCand->pNext)
                            pFree = pCand;
                    } while (!pFree);
                    uiLastFreeIndex = uiIdx;
                    --uiFreeCount;

                    unsigned int uiHomeHash = HashKey(pEntry->key);
                    Entry* pHome = pEntries + (uiHomeHash & (uiSize - 1));
                    if (pEntry == pHome) {
                        Entry* pOldNext = pEntry->pNext;
                        new (pFree) KV(aKey, aValue);
                        pFree->pNext = pOldNext;
                        pEntry->pNext = pFree;
                    } else {
                        Entry* pPrev = pHome;
                        while (pPrev->pNext != pEntry)
                            pPrev = pPrev->pNext;
                        memcpy_s(pFree, sizeof(Entry), pEntry, sizeof(Entry));
                        pPrev->pNext = pFree;
                        new (pEntry) KV(aKey, aValue);
                        pEntry->pNext = pSentinel;
                    }
                    return;
                }
            }
            Rehash();
        }
    }

    __forceinline void Insert(const K& aKey, const V& aValue)
    {
        unsigned int uiHash = HashKey(aKey);
        for (;;) {
            if (pEntries) {
                unsigned int uiMask = uiSize - 1;
                Entry* pEntry = pEntries + (uiHash & uiMask);
                if (!pEntry->pNext) {
                    new (pEntry) KV(aKey, aValue);
                    --uiFreeCount;
                    pEntry->pNext = pSentinel;
                    return;
                }
                Entry* pCurr = pEntry;
                for (;;) {
                    if (pCurr->key == aKey) {
                        pCurr->value = aValue;
                        return;
                    }
                    pCurr = pCurr->pNext;
                    if (pCurr == pSentinel)
                        break;
                }
                Entry* pFree = 0;
                if (uiFreeCount) {
                    unsigned int uiIdx = uiLastFreeIndex;
                    do {
                        uiIdx = (uiIdx - 1) & uiMask;
                        Entry* pCand = pEntries + uiIdx;
                        if (!pCand->pNext)
                            pFree = pCand;
                    } while (!pFree);
                    uiLastFreeIndex = uiIdx;
                    --uiFreeCount;

                    unsigned int uiHomeHash = HashKey(pEntry->key);
                    Entry* pHome = pEntries + (uiHomeHash & (uiSize - 1));
                    if (pEntry == pHome) {
                        Entry* pOldNext = pEntry->pNext;
                        new (pFree) KV(aKey, aValue);
                        pFree->pNext = pOldNext;
                        pEntry->pNext = pFree;
                    } else {
                        Entry* pPrev = pHome;
                        while (pPrev->pNext != pEntry)
                            pPrev = pPrev->pNext;
                        memcpy_s(pFree, sizeof(Entry), pEntry, sizeof(Entry));
                        pPrev->pNext = pFree;
                        new (pEntry) KV(aKey, aValue);
                        pEntry->pNext = pSentinel;
                    }
                    return;
                }
            }
            Rehash();
        }
    }

protected:
    __declspec(noalias) BSTScatterTableBase(unsigned int auiSize);
    __declspec(noalias) ~BSTScatterTableBase();

private:
    void Rehash();

public:
    unsigned int uiPad00;
    unsigned int uiSize;
    unsigned int uiFreeCount;
    unsigned int uiLastFreeIndex;
    Entry* pSentinel;
    void* pScrapHeap;
    Entry* pEntries;
};

template <class K, class V>
void BSTScatterTableBase<
    BSTScatterTableTraits<
        K, V,
        BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableScrapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >,
        8> >::Rehash()
{
    unsigned int uiNewSize = uiSize ? (uiSize * 2) : 8;
    Entry* pOld = pEntries;
    unsigned int uiOldSize = uiSize;
    Entry* pNew = static_cast<Entry*>(MemoryManager::Instance().Allocate(uiNewSize * sizeof(Entry), 0, false));
    if (!pNew)
        return;
    for (unsigned int i = 0; i < uiNewSize; ++i)
        pNew[i].pNext = 0;
    pEntries = pNew;
    uiSize = uiNewSize;
    uiFreeCount = uiNewSize;
    uiLastFreeIndex = uiNewSize;
    if (pOld) {
        for (unsigned int i = 0; i < uiOldSize; ++i) {
            if (pOld[i].pNext) {
                unsigned int h = HashKey(pOld[i].key);
                unsigned int idx = h & (uiNewSize - 1);
                Entry* dst = pNew + idx;
                if (!dst->pNext) {
                    memcpy_s(dst, sizeof(Entry), &pOld[i], sizeof(Entry));
                    dst->pNext = pSentinel;
                    --uiFreeCount;
                } else {
                    unsigned int freeIdx = uiLastFreeIndex;
                    Entry* pFree = 0;
                    do {
                        freeIdx = (freeIdx - 1) & (uiNewSize - 1);
                        if (!pNew[freeIdx].pNext)
                            pFree = &pNew[freeIdx];
                    } while (!pFree);
                    uiLastFreeIndex = freeIdx;
                    memcpy_s(pFree, sizeof(Entry), &pOld[i], sizeof(Entry));
                    pFree->pNext = dst->pNext;
                    dst->pNext = pFree;
                    --uiFreeCount;
                }
            }
        }
        MemoryManager::Instance().Deallocate(pOld, false);
    }
}

template <class K, class V>
class BSTScrapHashMap
{
public:
    typedef BSTScatterTableBase<
        BSTScatterTableTraits<
            K, V,
            BSTScatterTableDefaultKVStorage,
            BSTScatterTableDefaultHashPolicy<K>,
            BSTScatterTableScrapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >,
            8> > Base;

    class Inner : public Base {
    public:
        Inner(unsigned int auiSize) : Base(auiSize) {}
    };

    BSTScrapHashMap(unsigned int auiSize) : kTable(auiSize) {}

    uint64_t uiPadHeader;
    Inner kTable;
};

namespace BSScript {
class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& arMsg) const = 0;
};

namespace Internal {
struct VerifySigLambda {
    VerifySigLambda(const BSFixedString& s1, const BSFixedString& s2, const BSFixedString& s3)
        : pStateName(&s1), pOtherState(&s2), pFuncName(&s3) {}
    const BSFixedString* pStateName;
    const BSFixedString* pOtherState;
    const BSFixedString* pFuncName;
};

class __declspec(novtable) LambdaErrorHead : public ICachedErrorMessage {
public:
    LambdaErrorHead(const void* const* apVtable, const VerifySigLambda& arLambda)
        : pLambda(&arLambda)
    {
        *reinterpret_cast<const void* const**>(this) = apVtable;
    }
    const VerifySigLambda* pLambda;
};

class __declspec(novtable) LambdaErrorMessage : public LambdaErrorHead {
public:
    LambdaErrorMessage(const void* const* apVtable, const VerifySigLambda& arLambda)
        : LambdaErrorHead(apVtable, arLambda)
    {}
    virtual void GetErrorMsg(BSFixedString& arMsg) const;
    BSFixedString sCachedValue;
};
}

class CompiledScriptLoader;

class ErrorLogger {
public:
    enum Severity { ERR_INFO, ERR_WARNING, ERR_ERROR, ERR_FATAL };
    __forceinline void PostError(const Internal::VerifySigLambda& arLambda, const char* apFile, Severity aeSeverity)
    {
        Internal::LambdaErrorMessage msg(&DAT_14307d4e8, arLambda);
        PostCachedError(msg, apFile, aeSeverity);
    }
private:
    friend class CompiledScriptLoader;
    void PostCachedError(const ICachedErrorMessage& arMessage, const char* apFile, Severity aeSeverity);
};

class IStore {
public:
    virtual ~IStore();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual const BSFixedString& GetSourceName(); // +0x40
};

namespace UnlinkedTypes {
class Function {
public:
    bool SignatureMatches(const Function& aOther) const;
};

struct Object {
    uint8_t pad00[0x1a0];
    BSTScrapHashMap<BSFixedString, Function*> EmptyState;                                   // 0x1a0
    BSTScrapHashMap<BSFixedString, BSTScrapHashMap<BSFixedString, Function*>*> States;      // 0x1d0
    unsigned int uiTotalStateFunctions;                                                     // 0x200
};
}

class CompiledScriptLoader {
protected:
    void VerifyFunctionSignatures(UnlinkedTypes::Object& arUnlinkedClass);

    void* pVtable;
    ErrorLogger& rErrorHandler; // +0x08
    IStore* pScriptStore;       // +0x10
};

void CompiledScriptLoader::VerifyFunctionSignatures(UnlinkedTypes::Object& arUnlinkedClass)
{
    BSTScrapHashMap<BSFixedString, BSFixedString> functionNames(arUnlinkedClass.uiTotalStateFunctions);

    typedef BSTScrapHashMap<BSFixedString, UnlinkedTypes::Function*>::Base FuncMapBase;
    typedef BSTScrapHashMap<BSFixedString, BSTScrapHashMap<BSFixedString, UnlinkedTypes::Function*>*>::Base StateMapBase;

    for (FuncMapBase::const_iterator it = arUnlinkedClass.EmptyState.kTable.begin();
         it != arUnlinkedClass.EmptyState.kTable.end();
         ++it)
    {
        BSFixedString sfunctionName;
        if (it.pCurr)
            sfunctionName = it.pCurr->key;
        functionNames.kTable.SetAt(sfunctionName, sEmptyStateNameC);
    }

    for (StateMapBase::const_iterator it = arUnlinkedClass.States.kTable.begin();
         it != arUnlinkedClass.States.kTable.end();
         ++it)
    {
        BSFixedString sstateName;
        BSTScrapHashMap<BSFixedString, UnlinkedTypes::Function*>* pState = 0;
        if (it.pCurr) {
            sstateName = it.pCurr->key;
            pState = it.pCurr->value;
        }

        for (FuncMapBase::const_iterator it2 = pState->kTable.begin();
             it2 != pState->kTable.end();
             ++it2)
        {
            BSFixedString sfuncName;
            UnlinkedTypes::Function* pFunc = 0;
            if (it2.pCurr) {
                sfuncName = it2.pCurr->key;
                pFunc = it2.pCurr->value;
            }

            BSFixedString sotherState;
            if (functionNames.kTable.GetAt(sfuncName, sotherState)) {
                UnlinkedTypes::Function* pOtherFunc = 0;
                if (sotherState == sEmptyStateNameC) {
                    if (FuncMapBase::Entry* p = arUnlinkedClass.EmptyState.kTable.FindEntry(sfuncName))
                        pOtherFunc = p->value;
                } else {
                    if (StateMapBase::Entry* ps = arUnlinkedClass.States.kTable.FindEntry(sotherState)) {
                        if (ps->value) {
                            if (FuncMapBase::Entry* p = ps->value->kTable.FindEntry(sfuncName))
                                pOtherFunc = p->value;
                        }
                    }
                }
                if (!pFunc->SignatureMatches(*pOtherFunc)) {
                    const char* pFile = pScriptStore->GetSourceName().QString();
                    rErrorHandler.PostError(
                        Internal::VerifySigLambda(sstateName, sotherState, sfuncName),
                        pFile,
                        ErrorLogger::ERR_ERROR);
                }
            } else {
                functionNames.kTable.Insert(sfuncName, sstateName);
            }
        }
    }
}
}
}   // namespace f4m_142723e00

// @f4 0x14272ad90
// BSScript::UnlinkedTypes::PropertyGroupInfo::~PropertyGroupInfo
namespace f4m_14272ada0 {
class BSFixedString
{
public:
    ~BSFixedString();

    const char* pString;
};

// The scrap-heap block of a BSScrapArray.
class BSScrapArrayAllocator
{
public:
    void Deallocate();

    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

extern "C" void BSTArrayBase_dtor(BSTArrayBase* apBase);  // BSTArrayBase::~BSTArrayBase

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    ~BSScrapArray()
    {
        T* pItems = static_cast<T*>(pBuffer);
        if (pItems)
        {
            uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i)
            {
                pItems[i].~T();
            }
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

namespace BSScript
{
    namespace UnlinkedTypes
    {
        struct PropertyGroupInfo
        {
            ~PropertyGroupInfo();

            BSFixedString sObjName;                     // 0x00
            BSFixedString sGroupName;                   // 0x08
            BSFixedString sDocString;                   // 0x10
            uint32_t uiUserFlags;                       // 0x18
            BSScrapArray<BSFixedString> PropertyNamesA; // 0x20
        };
    }
}

// src: PC_PDB_2019 0x14272ada0
BSScript::UnlinkedTypes::PropertyGroupInfo::~PropertyGroupInfo()
{
}
}   // namespace f4m_14272ada0

// @f4 0x14272c3d0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::Property *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloca   bstscattertable.h:209
namespace f4m_14272c3e0 {
// Placement-constructs a named entry: a BSFixedString name, a copied 8-byte value and an owner pointer.

class BSFixedString
{
public:
    BSFixedString(const BSFixedString& a_rhs);

    const char* data;
};

struct NamedEntry
{
    NamedEntry(void* a_owner, const BSFixedString& a_name, const uint64_t& a_value) :
        name(a_name),
        value(a_value),
        owner(a_owner)
    {
    }

    BSFixedString name;
    uint64_t value;
    void* owner;
};

void BSTScatterTableKernel_ConstructEntry(void* a_memory, void* a_owner, const BSFixedString& a_name, const uint64_t& a_value)
{
    new (a_memory) NamedEntry(a_owner, a_name, a_value);
}
}   // namespace f4m_14272c3e0

// @f4 0x14272c420
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function *> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedS   bstscattertable.h:209
namespace f4m_14272c430 {
// Placement-constructs a named entry: a BSFixedString name, a copied 8-byte value and an owner pointer.

class BSFixedString
{
public:
    BSFixedString(const BSFixedString& a_rhs);

    const char* data;
};

struct NamedEntry
{
    NamedEntry(void* a_owner, const BSFixedString& a_name, const uint64_t& a_value) :
        name(a_name),
        value(a_value),
        owner(a_owner)
    {
    }

    BSFixedString name;
    uint64_t value;
    void* owner;
};

void BSTScatterTableKernel_ConstructEntry_2(void* a_memory, void* a_owner, const BSFixedString& a_name, const uint64_t& a_value)
{
    new (a_memory) NamedEntry(a_owner, a_name, a_value);
}
}   // namespace f4m_14272c430

// @f4 0x14272c470
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::Function *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloca   bstscattertable.h:209
namespace f4m_14272c480 {
// Placement-constructs a named entry: a BSFixedString name, a copied 8-byte value and an owner pointer.

class BSFixedString
{
public:
    BSFixedString(const BSFixedString& a_rhs);

    const char* data;
};

struct NamedEntry
{
    NamedEntry(void* a_owner, const BSFixedString& a_name, const uint64_t& a_value) :
        name(a_name),
        value(a_value),
        owner(a_owner)
    {
    }

    BSFixedString name;
    uint64_t value;
    void* owner;
};

void BSTScatterTableKernel_ConstructEntry_3(void* a_memory, void* a_owner, const BSFixedString& a_name, const uint64_t& a_value)
{
    new (a_memory) NamedEntry(a_owner, a_name, a_value);
}
}   // namespace f4m_14272c480

// @f4 0x14272c4c0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::ObjVariable,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloc   bstscattertable.h:209
namespace f4m_14272c4d0 {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arRhs);
    const char* pData;
};

namespace BSScript { namespace UnlinkedTypes {
struct ObjVariable
{
    BSFixedString kName;
    uint32_t uiType;
    bool bFlag;
};
}}


struct ObjVariableEntry
{
    ObjVariableEntry(ObjVariableEntry* apNext, const BSFixedString& aKey, const BSScript::UnlinkedTypes::ObjVariable& aValue)
        : kKey(aKey), kValue(aValue), pNext(apNext) {}

    BSFixedString kKey;
    BSScript::UnlinkedTypes::ObjVariable kValue;
    ObjVariableEntry* pNext;
};

struct ObjVariableTableKernel
{
    static void BSTScatterTableKernel_ConstructEntry_4(ObjVariableEntry* apEntry, ObjVariableEntry* apNext, const BSFixedString& aKey, const BSScript::UnlinkedTypes::ObjVariable& aValue);
};

void ObjVariableTableKernel::BSTScatterTableKernel_ConstructEntry_4(ObjVariableEntry* apEntry, ObjVariableEntry* apNext, const BSFixedString& aKey, const BSScript::UnlinkedTypes::ObjVariable& aValue)
{
    new (apEntry) ObjVariableEntry(apNext, aKey, aValue);
}
}   // namespace f4m_14272c4d0

// @f4 0x14272ce10
// BSScript::Internal::CachedErrorMessageImpl<<lambda_48fabceb832c00704fba06b82487f8cc> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_14272ce20 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// Internal_CachedErrorMessageImpl_GetErrorMsg: when the value's text is still the empty string (a static built on first use), replaces it with a
// message formatted from the name of the value's owner; then hands the text to BSFixedString_op_assign with the destination. The
// value, its owner and the destination are private stand-ins in own words; BSFixedString's members and
// FormatTextBuffer are bound by name, the format text is a placeholder global.

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    BSFixedString& operator=(const char* text);

    bool operator==(const BSFixedString& other) const { return data == other.data; }

    const void* data;
};

extern const char DAT_142c4bb83[];   // an empty text

extern uint32_t DAT_1458d4178;        // guard bit of the empty text
extern BSFixedString DAT_1458d4170;   // the empty text
void QEmptyString_2_destroy_empty();                  // its destructor, run at exit
int atexit_f(void (*function)()); // atexit

static inline const BSFixedString& EmptyString()
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    return DAT_1458d4170;
}

class Owner;

struct OwnerLink
{
    Owner* owner;
};

struct ErrorValue
{
    uint8_t unknown000[0x8];
    OwnerLink* link;
    BSFixedString text;
};

class Destination;

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
extern const char DAT_14307d248[];   // the message format
const char* BSFixedString_QString(Owner* owner);
void BSFixedString_op_assign(Destination* destination, const BSFixedString* text);

void Internal_CachedErrorMessageImpl_GetErrorMsg(ErrorValue* value, Destination* destination)
{
    if (value->text == EmptyString())
    {
        char buffer[0x400];
        Owner* owner = value->link->owner;
        FormatTextBuffer(buffer, sizeof(buffer), DAT_14307d248, BSFixedString_QString(owner));
        value->text = buffer;
    }
    BSFixedString_op_assign(destination, &value->text);
}
}   // namespace f4m_14272ce20

// @f4 0x14272cec0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_495adafd421f29bc0da99c01b7e1121e> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_14272ced0 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// Internal_CachedErrorMessageImpl_GetErrorMsg_2: when the value's text is still the empty string (a static built on first use), replaces it with a
// message formatted from the name of the value's owner; then hands the text to BSFixedString_op_assign with the destination. The
// value, its owner and the destination are private stand-ins in own words; BSFixedString's members and
// FormatTextBuffer are bound by name, the format text is a placeholder global.

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    BSFixedString& operator=(const char* text);

    bool operator==(const BSFixedString& other) const { return data == other.data; }

    const void* data;
};

extern const char DAT_142c4bb83[];   // an empty text

extern uint32_t DAT_1458d4178;        // guard bit of the empty text
extern BSFixedString DAT_1458d4170;   // the empty text
void QEmptyString_2_destroy_empty();                  // its destructor, run at exit
int atexit_f(void (*function)()); // atexit

static inline const BSFixedString& EmptyString()
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    return DAT_1458d4170;
}

class Owner;

struct OwnerLink
{
    Owner* owner;
};

struct ErrorValue
{
    uint8_t unknown000[0x8];
    OwnerLink* link;
    BSFixedString text;
};

class Destination;

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
extern const char DAT_14307d1d8[];   // the message format
const char* BSFixedString_QString(Owner* owner);
void BSFixedString_op_assign(Destination* destination, const BSFixedString* text);

void Internal_CachedErrorMessageImpl_GetErrorMsg_2(ErrorValue* value, Destination* destination)
{
    if (value->text == EmptyString())
    {
        char buffer[0x400];
        Owner* owner = value->link->owner;
        FormatTextBuffer(buffer, sizeof(buffer), DAT_14307d1d8, BSFixedString_QString(owner));
        value->text = buffer;
    }
    BSFixedString_op_assign(destination, &value->text);
}
}   // namespace f4m_14272ced0

// @f4 0x14272d2f0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_7ebb8ff6d1f3641795600d5299d81842> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_14272d300 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// Internal_CachedErrorMessageImpl_GetErrorMsg_3: when the value's text is still the empty string (a static built on first use), replaces it with a
// message formatted from the name of the value's owner; then hands the text to BSFixedString_op_assign with the destination. The
// value, its owner and the destination are private stand-ins in own words; BSFixedString's members and
// FormatTextBuffer are bound by name, the format text is a placeholder global.

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    BSFixedString& operator=(const char* text);

    bool operator==(const BSFixedString& other) const { return data == other.data; }

    const void* data;
};

extern const char DAT_142c4bb83[];   // an empty text

extern uint32_t DAT_1458d4178;        // guard bit of the empty text
extern BSFixedString DAT_1458d4170;   // the empty text
void QEmptyString_2_destroy_empty();                  // its destructor, run at exit
int atexit_f(void (*function)()); // atexit

static inline const BSFixedString& EmptyString()
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    return DAT_1458d4170;
}

class Owner;

struct OwnerLink
{
    Owner* owner;
};

struct ErrorValue
{
    uint8_t unknown000[0x8];
    OwnerLink* link;
    BSFixedString text;
};

class Destination;

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
extern const char DAT_14307cad0[];   // the message format
const char* BSFixedString_QString(Owner* owner);
void BSFixedString_op_assign(Destination* destination, const BSFixedString* text);

void Internal_CachedErrorMessageImpl_GetErrorMsg_3(ErrorValue* value, Destination* destination)
{
    if (value->text == EmptyString())
    {
        char buffer[0x400];
        Owner* owner = value->link->owner;
        FormatTextBuffer(buffer, sizeof(buffer), DAT_14307cad0, BSFixedString_QString(owner));
        value->text = buffer;
    }
    BSFixedString_op_assign(destination, &value->text);
}
}   // namespace f4m_14272d300

// @f4 0x142730210
// BSScript::UnlinkedTypes::PropertyGroupInfo::Swap   bsscriptunlinkedtypes.h:454
namespace f4m_142730220 {
// BSFixedString: a pooled engine string, one pointer wide. The members the unit's other functions use, then the
// destructor (bound by name) and the move construction and move assignment, called by their addresses.
class BSFixedString
{
public:
	BSFixedString(const char* a_string);
	BSFixedString& operator=(const char* a_string);

	BSFixedString() {}
	~BSFixedString();
	BSFixedString* BSFixedString_ctor_3(BSFixedString* a_other);
	BSFixedString* BSFixedString_op_assign_2(BSFixedString* a_other);

	const char* m_data;
};

// A record of three strings, then 4-byte values and two pointers.
struct StringRecord
{
	BSFixedString m_name00;   // 00
	BSFixedString m_name08;   // 08
	BSFixedString m_name10;   // 10
	uint32_t      m_value18;  // 18
	uint32_t      unk1C;      // 1C
	void*         m_ptr20;    // 20
	void*         m_ptr28;    // 28
	uint32_t      m_value30;  // 30
	uint32_t      unk34;      // 34
	uint32_t      m_value38;  // 38

	void UnlinkedTypes_PropertyGroupInfo_Swap(StringRecord* a_other);
};

// Swaps two records member by member; the strings are swapped by moves through a temporary.
void StringRecord::UnlinkedTypes_PropertyGroupInfo_Swap(StringRecord* a_other)
{
	{
		BSFixedString temp;
		temp.BSFixedString_ctor_3(&a_other->m_name00);
		a_other->m_name00.BSFixedString_op_assign_2(&m_name00);
		m_name00.BSFixedString_op_assign_2(&temp);
	}
	{
		BSFixedString temp;
		temp.BSFixedString_ctor_3(&a_other->m_name08);
		a_other->m_name08.BSFixedString_op_assign_2(&m_name08);
		m_name08.BSFixedString_op_assign_2(&temp);
	}
	{
		BSFixedString temp;
		temp.BSFixedString_ctor_3(&a_other->m_name10);
		a_other->m_name10.BSFixedString_op_assign_2(&m_name10);
		m_name10.BSFixedString_op_assign_2(&temp);
	}
	std::swap(a_other->m_value18, m_value18);
	std::swap(a_other->m_value38, m_value38);
	std::swap(a_other->m_ptr20, m_ptr20);
	std::swap(a_other->m_ptr28, m_ptr28);
	std::swap(a_other->m_value30, m_value30);
}
}   // namespace f4m_142730220

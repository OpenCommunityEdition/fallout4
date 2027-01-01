#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSFixedString.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <type_traits>
#include <intrin.h>

// @f4 0x141b27820
// ControlMap::ControlMap   controlmap.cpp:51
namespace f4m_141b27830 {
class ControlMap;

extern __declspec(thread) uint32_t etMemContextS;
extern ControlMap* DAT_1459da210;
extern const char ControlMapString[];

extern "C" void BSTArrayHeapAllocator_ctor(void* allocator);
extern "C" void BSTArrayBase_ctor(void* array);
extern "C" bool BSTArrayBase_SetAllocSize(void* array, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize, uint32_t growth);

class ControlMap {
public:
    class InputContext;
    struct ArrayStorage {
        BSTArrayHeapAllocator heap;
        BSTArrayBase base;
    };
    ControlMap() throw();
    void LoadRemappingsFromFile();
    void RefreshLinkedMappings();
protected:
    void DoLoadControlMapFile(const char* fileName);
public:
    uint64_t singletonBase;
    InputContext* pControlMapA[33];
    ArrayStorage LinkedMappingsA;
    ArrayStorage ContextPriorityStack;
    unsigned char byTextEntryCount;
    bool bIgnoreKeyboardMouse;
    bool bIgnoreActivateDisabledEvents;
    int pcGamePadMapType;
};

// Saves the thread-local context word and restores it at end of scope.
class ControlMapContextGuard {
public:
    ControlMapContextGuard() : m_saved(etMemContextS) { etMemContextS = 0x56; }
    ~ControlMapContextGuard() throw() { etMemContextS = m_saved; }
private:
    uint32_t m_saved;
};

// src: PC_PDB_2019 0x141b27830
ControlMap::ControlMap() throw()
{
    DAT_1459da210 = this;
    BSTArrayHeapAllocator_ctor(&LinkedMappingsA.heap);
    BSTArrayBase_ctor(&LinkedMappingsA.base);
    ArrayStorage* contextStack = &ContextPriorityStack;
    BSTArrayHeapAllocator_ctor(&contextStack->heap);
    BSTArrayBase_ctor(&contextStack->base);
    byTextEntryCount = 0;
    bIgnoreKeyboardMouse = false;
    bIgnoreActivateDisabledEvents = false;
    ControlMapContextGuard guard;
    memset(pControlMapA, 0, sizeof(pControlMapA));
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&contextStack->heap);
    BSTArrayBase_SetAllocSize(&contextStack->base, functor, contextStack->heap.capacity, 0x10, 4);
    DoLoadControlMapFile(ControlMapString);
    if (pControlMapA[0]) {
        LoadRemappingsFromFile();
    }
    RefreshLinkedMappings();
    pcGamePadMapType = 0;
}
}   // namespace f4m_141b27830

// @f4 0x141b27950
// ControlMap::~ControlMap   controlmap.cpp:85
namespace f4m_141b27960 {
// Destructor of a singleton manager (class name unknown): shuts it down (ControlMap_ClearControlMap), destroys its array (+0x128)
// and its member at +0x110 (BSTArray_dtor), then the singleton base clears the instance pointer (DAT_1459da210).

void BSTArrayBase_dtor(BSTArrayBase* base) throw();                     // ~BSTArrayBase
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();       // ~BSTArrayHeapAllocator

struct Manager141b27960;
extern Manager141b27960* DAT_1459da210;   // the singleton instance

// src: modding community (BSTSingletonSDM-style base: forgets the instance when destroyed)
struct SingletonBase141b27960
{
    ~SingletonBase141b27960() throw() { DAT_1459da210 = 0; }
};

struct Member141b27960
{
    ~Member141b27960() throw() { BSTArray_dtor(); }
    void BSTArray_dtor() throw();

    char unk00[0x18];
};

struct PodArray141b27960
{
    ~PodArray141b27960() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};

struct Manager141b27960 : SingletonBase141b27960
{
    ~Manager141b27960();
    void ControlMap_ClearControlMap() throw();

    char unk000[0x110];
    Member141b27960 member;   // 110
    PodArray141b27960 items;  // 128
};

Manager141b27960::~Manager141b27960()
{
    ControlMap_ClearControlMap();
}
}   // namespace f4m_141b27960

// @f4 0x141b27d40
// ControlMap::RemapButton   controlmap.cpp:632
namespace f4m_141b27d50 {
struct Scratch_141b27d50
{
    uint64_t unk00;
    uint64_t unk08;
};

void     BSFixedString_ctor(Scratch_141b27d50* scratch); // constructor
void     BSFixedString_dtor(Scratch_141b27d50* scratch); // destructor
uint32_t BSFixedString_QLength(Scratch_141b27d50* scratch);

struct Source_141b27d50;

struct Owner_141b27d50
{
    bool ControlMap_DoRemapButton(const void* source, uint32_t pass, uint32_t limit, Scratch_141b27d50* scratch, uint32_t* next);
    bool ControlMap_RemapButton(Source_141b27d50* source, uint32_t pass, uint32_t limit);
};

// Runs one pass over the source.  For passes 0 and 1 a successful run is followed by the opposite pass, and
// then by a pass over whatever that left in the scratch buffer.
bool Owner_141b27d50::ControlMap_RemapButton(Source_141b27d50* source, uint32_t pass, uint32_t limit)
{
    Scratch_141b27d50 scratch;
    BSFixedString_ctor(&scratch);
    uint32_t next = 0xFF;
    bool result;
    if (pass > 1)
    {
        result = ControlMap_DoRemapButton(source, pass, limit, &scratch, &next);
    }
    else
    {
        uint32_t other = pass == 0;
        result = ControlMap_DoRemapButton(source, pass, limit, &scratch, &next);
        if (result)
        {
            ControlMap_DoRemapButton(source, other, 0xFF, &scratch, &next);
            if (BSFixedString_QLength(&scratch) && next != 0xFF)
            {
                ControlMap_DoRemapButton(&scratch, other, next, &scratch, &next);
            }
        }
    }
    BSFixedString_dtor(&scratch);
    return result;
}
}   // namespace f4m_141b27d50

// @f4 0x141b28070
// ControlMap::LoadRemappingsFromFile   controlmap.cpp:494
namespace f4m_141b28080 {
struct UserEventMapping
{
    BSFixedString EventID;             // +0x00
    int iInputKey;                     // +0x08
    unsigned __int8 byIndexInContext;  // +0x0C
    bool bRemappable;                  // +0x0D
    bool bLinked;                      // +0x0E
    int eUserEventGroupFlag;           // +0x10
};

// BSTArray<ControlMap::UserEventMapping, BSTArrayHeapAllocator>: the allocator block first, then the element count.
struct UserEventMappingArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct ControlMapInputContext
{
    UserEventMappingArray DeviceMappings[3];  // +0x00
};

struct ControlMap
{
    char singletonGap;                        // +0x00, storage of the singleton base
    ControlMapInputContext* pControlMapA[33]; // +0x08
};

// BSFile: an NiBinaryStream/NiFile specialized for the game's files.  src: PDB 1.10.155
struct BSFile;

struct BSFileVtbl
{
    void* dtr;                                                                          // +0x00
    void* isValid;                                                                      // +0x08
    void* Seek;                                                                         // +0x10
    void* GetPosition;                                                                  // +0x18
    void* GetBufferInfo;                                                                // +0x20
    unsigned __int64 (*DoRead)(BSFile* file, void* buffer, unsigned __int64 bytes);      // +0x28
    unsigned __int64 (*DoWrite)(BSFile* file, const void* buffer, unsigned __int64 bytes); // +0x30
};

struct BSFile
{
    const BSFileVtbl* vtable;                 // +0x00
    unsigned __int64 m_uiAbsoluteCurrentPos;  // +0x08
    char m_fileState[0x1A0];                  // +0x10, the rest of the NiFile/BSFile state
};

typedef int (*UserEventMappingCompare)(const UserEventMapping& left, const UserEventMapping& right);

// Callees.  src: PDB 1.10.155
void BSFile_ctor(BSFile* file, const char* fileName, int mode, unsigned int flags, bool async);
unsigned __int64 BSFile_GetFileSize(BSFile* file);
void BSFile_Close(BSFile* file);
void BSFile_dtor(BSFile* file);
void ControlMap_SetMappings(ControlMap* controlMap, int device, const unsigned __int8* buffer, unsigned int size);
void ControlMap_RefreshLinkedMappings(ControlMap* controlMap);
int ControlMap_MappingsValueCompFunc(const UserEventMapping& left, const UserEventMapping& right);
unsigned int ArrayPartitionRecursive_f(UserEventMappingArray* mappings, UserEventMappingCompare* compare, unsigned int first, unsigned int last);
void ArrayQuickSortRecursive_f(UserEventMappingArray* mappings, UserEventMappingCompare* compare, unsigned int first, unsigned int last);
void memset_f(void* dest, int value, unsigned __int64 count);

// Globals.  src: PDB 1.10.155
extern char BSUtilities_pPersonalPath[];          // BSUtilities::pPersonalPath
extern const char* DAT_143846328;     // sControlsRemapFile.uValue.str

// ControlMap::LoadRemappingsFromFile  // src: PDB 1.10.155
void __fastcall ControlMap_LoadRemappingsFromFile(ControlMap* controlMap)
{
    BSFile remapFile;
    unsigned __int8 pbufferA[512];
    char customMappingFile[272];
    UserEventMappingCompare compare;

    strcpy_s(customMappingFile, 0x104, BSUtilities_pPersonalPath);
    strcat_s(customMappingFile, 0x104, DAT_143846328);

    BSFile_ctor(&remapFile, customMappingFile, 0, 0x2800, false);
    if (BSFile_GetFileSize(&remapFile) != 0)
    {
        pbufferA[0] = 0;
        memset_f(&pbufferA[1], 0, 0x1FF);

        unsigned int device = 0;
        do
        {
            remapFile.m_uiAbsoluteCurrentPos += remapFile.vtable->DoRead(&remapFile, pbufferA, 3);
            unsigned __int16 length = (unsigned __int16)((pbufferA[1] << 8) | pbufferA[2]);
            remapFile.m_uiAbsoluteCurrentPos += remapFile.vtable->DoRead(&remapFile, &pbufferA[3], length - 3);

            ControlMap_SetMappings(controlMap, device, pbufferA, 0x200);
            ControlMap_RefreshLinkedMappings(controlMap);

            ControlMapInputContext* context = controlMap->pControlMapA[0];
            compare = ControlMap_MappingsValueCompFunc;
            UserEventMappingArray* mappings = &context->DeviceMappings[device];
            unsigned int size = mappings->size;
            if (size > 1)
            {
                unsigned int last = size - 1;
                if (last != 0)
                {
                    unsigned int pivot = ArrayPartitionRecursive_f(mappings, &compare, 0, last);
                    if (pivot != 0)
                        ArrayQuickSortRecursive_f(mappings, &compare, 0, pivot - 1);
                    if (pivot < mappings->size - 1)
                        ArrayQuickSortRecursive_f(mappings, &compare, pivot + 1, last);
                }
            }
            ++device;
        } while (device < 3);

        BSFile_Close(&remapFile);
    }
    BSFile_dtor(&remapFile);
}
}   // namespace f4m_141b28080

// @f4 0x141b282a0
// ControlMap::ClearRemappings   controlmap.cpp:619
namespace f4m_141b282b0 {
extern unsigned char ControlMapString[];
void ControlMap_DoLoadControlMapFile(void*, void*);

void ControlMap_ClearRemappings(void* apArg1)
{
    ControlMap_DoLoadControlMapFile(apArg1, ControlMapString);
}
}   // namespace f4m_141b282b0

// @f4 0x141b28590
// ControlMap::PushInputContext   controlmap.cpp:809
namespace f4m_141b285a0 {
// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;   // 0x0
    unsigned int uiLock;           // 0x4
};

extern BSReadWriteLock nsControlMap_ContextArrayLock;   // guards the input context stack

namespace UserEvents
{
    enum INPUT_CONTEXT_ID
    {
        ICID_MAIN_GAMEPLAY = 0,
        ICID_CONSOLE = 6,
        ICID_COUNT = 0x21,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    __declspec(noalias) bool Insert(unsigned int auiIndex, const T& arItem);

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }
    T& Last() { return (*this)[size - 1]; }

    void Push(const T& arItem)
    {
        const T kItem = arItem;
        BSTArrayAllocatorFunctor<Allocator> kAllocFunctor(this);
        const uint32_t uiIndex = AddUninitialized(kAllocFunctor, Allocator::capacity, sizeof(T));
        if (uiIndex != (uint32_t)-1)
            new (&static_cast<T*>(Allocator::data)[uiIndex]) T(kItem);
    }
};

// src: PC_PDB_2019 (ControlMap: ContextPriorityStack at 0x128)
class ControlMap
{
public:
    enum
    {
        MAX_CONTEXT_DEPTH = 16,
    };

    void PushInputContext(UserEvents::INPUT_CONTEXT_ID aeNewActiveContext);

    char cData000[0x128];
    BSTArray<UserEvents::INPUT_CONTEXT_ID> ContextPriorityStack;   // 0x128
};

// Pushes an input context (at most 16 deep). Main gameplay goes to the bottom, and a context pushed while the console
// is on top goes beneath the console.
// src: PC_PDB_2019 0x141b285a0
void ControlMap::PushInputContext(UserEvents::INPUT_CONTEXT_ID aeNewActiveContext)
{
    const UserEvents::INPUT_CONTEXT_ID eNewContext = aeNewActiveContext;
    nsControlMap_ContextArrayLock.LockForWrite();
    if (ContextPriorityStack.size < MAX_CONTEXT_DEPTH && eNewContext < UserEvents::ICID_COUNT)
    {
        if (ContextPriorityStack.size && eNewContext == UserEvents::ICID_MAIN_GAMEPLAY)
            ContextPriorityStack.Insert(0, aeNewActiveContext);
        else if (ContextPriorityStack.size && ContextPriorityStack.Last() == UserEvents::ICID_CONSOLE)
            ContextPriorityStack.Insert(ContextPriorityStack.size - 1, aeNewActiveContext);
        else
            ContextPriorityStack.Push(eNewContext);
    }
    nsControlMap_ContextArrayLock.UnlockWrite();
}
}   // namespace f4m_141b285a0

// @f4 0x141b287a0
// ControlMap::SetInputContext   controlmap.cpp:868
namespace f4m_141b287b0 {
void ControlMap_PushInputContext(void* a, void* b);
void ControlMap_PopInputContext(void* a, void* b);

// src: reasoned; picks ControlMap_PushInputContext or ControlMap_PopInputContext by the flag. Name unknown.
void ControlMap_SetInputContext(void* a, void* b, bool flag)
{
    if (flag) {
        ControlMap_PushInputContext(a, b);
    } else {
        ControlMap_PopInputContext(a, b);
    }
}
}   // namespace f4m_141b287b0

// @f4 0x141b287c0
// ControlMap::IsEventDefined   controlmap.cpp:947
namespace f4m_141b287d0 {
// src: PC_PDB_2019
namespace BSStringPool {
class Entry;
}

// src: PC_PDB_2019
class BSFixedString {
public:
    BSFixedString() throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(const BSFixedString& rhs) throw();

    BSStringPool::Entry* pData;
};

// src: PC_PDB_2019
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead() throw();
};

extern BSReadWriteLock nsControlMap_ContextArrayLock;

// src: PC_PDB_2019 (scoped read lock type)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock& lock) : lock(lock) { lock.LockForRead(); }
    ~BSAutoReadLock() { lock.UnlockRead(); }

private:
    BSReadWriteLock& lock;
};

// src: PC_PDB_2019
template <class T>
struct BSTSingletonSDMOpStaticBuffer {};

template <class T, class Storage>
struct BSTSDMTraits : Storage {};

template <class Traits>
struct BSTSingletonSDMBase : Traits {};

template <class T, template <class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T>>> {
    static T* GetSingleton();
};

// src: PC_PDB_2019
namespace UserEvents {
enum INPUT_CONTEXT_ID : int;
}

// src: PC_PDB_2019 (array iterator type)
template <class T>
class BSTArrayConstIterator {
public:
    explicit BSTArrayConstIterator(const T* current) : current(current) {}
    ~BSTArrayConstIterator() {}

    const T& operator*() const { return *current; }
    bool operator!=(const BSTArrayConstIterator& rhs) const { return current != rhs.current; }
    BSTArrayConstIterator& operator++() {
        ++current;
        return *this;
    }

private:
    const T* current;
};

// src: PC_PDB_2019 (array type); reasoned iterator names
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class reverse_iterator {
    public:
        explicit reverse_iterator(T* current) : current(current) {}
        ~reverse_iterator() {}

        bool operator!=(const reverse_iterator& rhs) const { return current != rhs.current; }
        const T& operator*() const { return *current; }
        reverse_iterator& operator++() {
            --current;
            return *this;
        }

    private:
        T* current;
    };

    T* begin() const {
        if (!size) {
            return 0;
        }
        return static_cast<T*>(this->data);
    }

    T* end() const {
        if (!size) {
            return 0;
        }
        return static_cast<T*>(this->data) + size;
    }

    T* last() const {
        if (!size) {
            return 0;
        }
        return static_cast<T*>(this->data) + (size - 1);
    }

    T* beforeBegin() const {
        if (!size) {
            return 0;
        }
        return static_cast<T*>(this->data) - 1;
    }
};

// src: PC_PDB_2019 (class and member names); reasoned mapping fields
class ControlMap {
public:
    bool IsEventDefined(const BSFixedString& arSearchString);

private:
    struct UserEventMapping {
        BSFixedString eventID;
        uint32_t inputKey;
        bool remappable;
        bool linked;
        bool userEventCombo;
        int32_t userEventGroupFlag;

        UserEventMapping()
            : inputKey(UINT32_MAX), remappable(false), linked(false), userEventCombo(false), userEventGroupFlag(-1) {}
    };

    struct InputContext {
        BSTArray<UserEventMapping> deviceMappings[3];
    };

    static bool FindMapping(const InputContext* context, int device, const BSFixedString& searchString,
                            UserEventMapping& result) {
        if (context) {
            const BSTArray<UserEventMapping>* mappings = &context->deviceMappings[device];
            typedef BSTArrayConstIterator<UserEventMapping> Iterator;
            for (Iterator mapping(mappings->begin()), end(mappings->end()); mapping != end; ++mapping) {
                if ((*mapping).eventID.pData == searchString.pData) {
                    result = *mapping;
                    return true;
                }
            }
        }
        return false;
    }

    struct LinkedMapping;

    BSTSingletonSDM<ControlMap, BSTSingletonSDMOpStaticBuffer> singleton;
    InputContext* pControlMapA[33];
    BSTArray<LinkedMapping> LinkedMappingsA;
    BSTArray<UserEvents::INPUT_CONTEXT_ID> ContextPriorityStack;
};

// src: PC_PDB_2019 0x141b287d0
bool ControlMap::IsEventDefined(const BSFixedString& arSearchString) {
    BSAutoReadLock lock(nsControlMap_ContextArrayLock);
    UserEventMapping unused;
    bool found = false;
    for (unsigned int device = 0; !found && device < 3; ++device) {
        typedef BSTArray<UserEvents::INPUT_CONTEXT_ID>::reverse_iterator ReverseIterator;
        for (ReverseIterator context(ContextPriorityStack.last());
             !found && context != ReverseIterator(ContextPriorityStack.beforeBegin()); ++context) {
            found = FindMapping(pControlMapA[*context], device, arSearchString, unused);
        }
    }
    return found;
}
}   // namespace f4m_141b287d0

// @f4 0x141b28960
// ControlMap::SetTextEntryMode   controlmap.cpp:963
namespace f4m_141b28970 {
void ControlMap_SetTextEntryMode(uint64_t arg1, uint64_t arg2)
{
    if (!(static_cast<uint8_t>(arg2) == 0)) {
        *reinterpret_cast<uint8_t*>(arg1 + 0x140) = (*reinterpret_cast<const uint8_t*>(arg1 + 0x140) + 1);
        return;
    }
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x140);
    if (!(static_cast<uint8_t>(static_cast<uint32_t>(value1)) == 0)) {
        *reinterpret_cast<uint8_t*>(arg1 + 0x140) = (static_cast<uint8_t>(static_cast<uint32_t>(value1)) - 1);
        return;
    }
    return;
}
}   // namespace f4m_141b28970

// @f4 0x141b28990
// ControlMap::GetButtonNameFromUserEvent   controlmap.cpp:976
namespace f4m_141b289a0 {
class BSFixedString {
public:
  BSFixedString() throw();
  ~BSFixedString() throw();
  BSFixedString &operator=(const BSFixedString &aRhs) throw();
  bool operator==(const BSFixedString &aRhs) const { return pData == aRhs.pData; }
  const char *pData;
};
class BSFixedStringCS : public BSFixedString {};
enum INPUT_DEVICE {};
namespace UserEvents {
enum INPUT_CONTEXT_ID {};
}
class BSInputDeviceManager {
public:
  bool GetButtonNameFromID(INPUT_DEVICE aeDevice, int aiButtonID,
                           BSFixedStringCS &arOutName) const throw();
};
extern BSInputDeviceManager *DAT_145a5f668;

class ControlMap {
public:
  struct UserEventMapping {
    BSFixedString eventID;
    int inputKey;
    unsigned char byIndexInContext;
    bool remappable;
    bool linked;
    int userEventGroupFlag;
    UserEventMapping()
        : inputKey(-1), byIndexInContext(0), remappable(false), linked(false),
          userEventGroupFlag(-1) {}
  };
  struct MappingArray : BSTArrayHeapAllocator, BSTArrayBase {
    UserEventMapping *begin() const {
      return size == 0 ? 0 : static_cast<UserEventMapping *>(data);
    }
    UserEventMapping *end() const {
      return size == 0 ? 0 : static_cast<UserEventMapping *>(data) + size;
    }
  };
  struct InputContext {
    MappingArray deviceMappings[3];
  };
  char singleton[8];
  InputContext *pControlMapA[33];
  __forceinline bool GetMappingFromEventName(const BSFixedString &arEventID,
                               INPUT_DEVICE aeDevice,
                               UserEvents::INPUT_CONTEXT_ID aeContext,
                               UserEventMapping &arMapping) const {
    InputContext *pContext = pControlMapA[aeContext];
    if (pContext) {
      for (UserEventMapping &mapping : pContext->deviceMappings[aeDevice]) {
        if (mapping.eventID == arEventID) {
          arMapping = mapping;
          if (arMapping.inputKey != 0xFF)
            return true;
          break;
        }
      }
    }
    return false;
  }
  bool GetButtonNameFromUserEvent(const BSFixedString &arUserEvent,
                                  INPUT_DEVICE aeDevice,
                                  unsigned int aInputContextIdx,
                                  BSFixedStringCS &arButtonName);
};

// src: PC_PDB_2019 0x141b289a0
bool ControlMap::GetButtonNameFromUserEvent(const BSFixedString &arUserEvent,
                                            INPUT_DEVICE aeDevice,
                                            unsigned int aInputContextIdx,
                                            BSFixedStringCS &arButtonName) {
  UserEventMapping foundMapping;
  bool bFound = false;
  if (aInputContextIdx <= 32)
    bFound = GetMappingFromEventName(
        arUserEvent, aeDevice, (UserEvents::INPUT_CONTEXT_ID)aInputContextIdx,
        foundMapping);
  if (!bFound) {
    for (unsigned int i = 0; !bFound && i < 33; ++i)
      bFound = GetMappingFromEventName(arUserEvent, aeDevice,
                                       (UserEvents::INPUT_CONTEXT_ID)i,
                                       foundMapping);
  }
  if (bFound)
    DAT_145a5f668->GetButtonNameFromID(aeDevice, foundMapping.inputKey,
                                       arButtonName);
  return bFound;
}
}   // namespace f4m_141b289a0

// @f4 0x141b28b80
// ControlMap::RefreshLinkedMappings   controlmap.cpp:241
namespace f4m_141b28b90 {
struct InputName {
  const char *text;
};
extern void BSFixedString_ctor(InputName *);
extern void BSFixedString_op_assign(InputName *, const InputName *);
extern void BSFixedString_dtor(InputName *);
template <class T> struct InputArray {
  BSTArrayHeapAllocator storage;
  BSTArrayBase entries;
  bool empty() const { return entries.size == 0; }
  T *begin() const { return empty() ? 0 : static_cast<T *>(storage.data); }
  T *end() const {
    return empty() ? 0 : static_cast<T *>(storage.data) + entries.size;
  }
};
struct UserEventMapping {
  InputName event;
  int key;
  unsigned char index, remappable;
  bool linked;
  int group;
  void init() {
    BSFixedString_ctor(&event);
    key = -1;
    index = remappable = 0;
    linked = false;
    group = -1;
  }
  void assign(const UserEventMapping &rhs) {
    BSFixedString_op_assign(&event, &rhs.event);
    key = rhs.key;
    index = rhs.index;
    remappable = rhs.remappable;
    linked = rhs.linked;
    group = rhs.group;
  }
};
struct LinkedMapping {
  InputName destination;
  int context, device, sourceContext;
  InputName source;
};
typedef InputArray<UserEventMapping> MappingArray;
typedef int (*MappingCompare)(const UserEventMapping &,
                              const UserEventMapping &);
extern int ControlMap_MappingsValueCompFunc(const UserEventMapping &, const UserEventMapping &);
extern unsigned ArrayPartitionRecursive_f(MappingArray *, MappingCompare &, unsigned,
                              unsigned);
extern void ArrayQuickSortRecursive_f(MappingArray *, MappingCompare &, unsigned, unsigned);
static inline void sortMappings(MappingArray &mappings,
                                MappingCompare compare) {
  if (mappings.entries.size > 1) {
    unsigned last = mappings.entries.size - 1;
    if (last > 0) {
      unsigned pivot = ArrayPartitionRecursive_f(&mappings, compare, 0, last);
      if (pivot > 0)
        ArrayQuickSortRecursive_f(&mappings, compare, 0, pivot - 1);
      if (pivot < mappings.entries.size - 1)
        ArrayQuickSortRecursive_f(&mappings, compare, pivot + 1, last);
    }
  }
}
struct InputContext {
  MappingArray device[3];
};
struct ControlMap {
  void *eventState;
  InputContext *contexts[33];
  InputArray<LinkedMapping> links;
  bool find(UserEventMapping &result, const LinkedMapping &link) const {
    InputContext *context = contexts[link.sourceContext];
    if (context) {
      for (UserEventMapping &mapping : context->device[link.device]) {
        if (mapping.event.text == link.source.text) {
          result.assign(mapping);
          return true;
        }
      }
    }
    return false;
  }
  void RefreshLinkedMappings();
};
// src: REASONED, resolve linked user events for each input context and device.
void ControlMap::RefreshLinkedMappings() {
  for (unsigned i = 0; i < 33; ++i) {
    for (unsigned short device = 0; device < 3; ++device) {
      if (contexts[i]) {
        for (UserEventMapping &mapping : contexts[i]->device[device]) {
          if (mapping.linked)
            mapping.key = 0x7fffffff;
        }
      }
    }
  }
  for (LinkedMapping &link : links) {
    for (UserEventMapping &mapping :
         contexts[link.context]->device[link.device]) {
      UserEventMapping source;
      source.init();
      if (mapping.event.text == link.destination.text &&
          mapping.key == 0x7fffffff && find(source, link)) {
        mapping.key = source.key;
        sortMappings(contexts[link.context]->device[link.device],
                     ControlMap_MappingsValueCompFunc);
        BSFixedString_dtor(&source.event);
        break;
      }
      BSFixedString_dtor(&source.event);
    }
  }
}
}   // namespace f4m_141b28b90

// @f4 0x141b28e50
// ControlMap::ClearControlMap   controlmap.cpp:605
namespace f4m_141b28e60 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);
extern void BSTArrayHeapAllocator_Deallocate(uint64_t);
extern void ControlMap_InputContext_dtor(uint64_t);
extern void BSFixedString_dtor(uint64_t);

void ControlMap_ClearControlMap(int64_t argument1)
{
  int64_t *value1;
  int64_t value2;
  int64_t value3;
  uint64_t value4;
  int64_t *value5;

  value3 = 0x21;
  value5 = (int64_t *)(argument1 + 8);
  do {
    value1 = (int64_t *)*value5;
    if (value1 != (int64_t *)0x0) {
      value2 = *value1;
      if (value2 != 0) {
        if (*(uint32_t *)(value1 + 2) != 0) {
          value4 = (uint64_t)*(uint32_t *)(value1 + 2);
          do {
            BSFixedString_dtor((uint64_t)(value2));
            value2 = value2 + 0x18;
            value4 = value4 - 1;
          } while (value4 != 0);
        }
        BSTArrayHeapAllocator_Deallocate((uint64_t)(value1));
        *(uint32_t *)(value1 + 2) = 0;
      }
      value2 = *value5;
      if (value2 != 0) {
        ControlMap_InputContext_dtor((uint64_t)(value2));
        if (DAT_1438cce00 != 2) {
          MemoryManager_UpdateInitState((uint64_t)(DAT_1438cc980), (uint64_t)(&DAT_1438cce00));
        }
        MemoryManager_Deallocate((uint64_t)(DAT_1438cc980), (uint64_t)(value2), (uint64_t)(0));
      }
    }
    value5 = value5 + 1;
    value3 = value3 + -1;
  } while (value3 != 0);
  memset((void *)((int64_t *)(argument1 + 8)), (int)(0), (size_t)(0x108));
  return;
}
}   // namespace f4m_141b28e60

// @f4 0x141b29a80
// ControlMap::IsValidUserEvent   controlmap.cpp:776
namespace f4m_141b29a90 {
// ControlMap_IsValidUserEvent: 250 bytes. ControlMap::IsValidUserEvent
// src: PDB 1.10.155 (ControlMap::IsValidUserEvent)

extern const char DAT_142d27534[];         // "Cursor"
extern unsigned __int64 DAT_1458d0780;
extern unsigned __int64 DAT_145a69010;
extern unsigned DAT_145a69018;

void __fastcall BSFixedString_ctor_2(unsigned __int64* a1, const char* a2);
bool __fastcall BSInputEnableManager_UserEventEnabled(unsigned __int64 a1, unsigned int a2);
bool __fastcall BSInputEnableManager_OtherEventEnabled(unsigned __int64 a1, unsigned int a2);
extern "C" void QCursor_2_destroy_CursorStr(void);
extern "C" int atexit_f(void (*func)(void));

struct BSFixedString
{
    unsigned __int64 pData;
    unsigned int length;
    unsigned int pad;
};

struct ControlMap
{
    char pad_000[0x140];
    unsigned char byTextEntryCount;
    bool bIgnoreKeyboardMouse;
    bool bIgnoreActivateDisabledEvents;
};

struct UserEventMapping
{
    BSFixedString EventID;
    unsigned int eUserEventGroupFlag;
};

bool __fastcall ControlMap_IsValidUserEvent(  // src: PDB 1.10.155 (ControlMap::IsValidUserEvent)
    ControlMap* pControlMap,
    const UserEventMapping* arMapping,
    unsigned int aeDevice)
{
    if ((DAT_145a69018 & 1) == 0)
    {
        DAT_145a69018 |= 1;
        BSFixedString_ctor_2(&DAT_145a69010, DAT_142d27534);
        atexit_f(QCursor_2_destroy_CursorStr);
    }

    if (arMapping->EventID.pData == DAT_145a69010)
    {
        return BSInputEnableManager_OtherEventEnabled(DAT_1458d0780, 0x200);
    }

    unsigned int eUserEventGroupFlag = arMapping->eUserEventGroupFlag;

    bool result = ((eUserEventGroupFlag & 0x10) == eUserEventGroupFlag)
        ? true
        : (pControlMap->bIgnoreActivateDisabledEvents && (eUserEventGroupFlag & 4) != 0)
            ? false
            : (pControlMap->bIgnoreKeyboardMouse && aeDevice <= 1)
                ? (eUserEventGroupFlag == 0xFFFFFFFF)
                : ((pControlMap->byTextEntryCount <= 0 || aeDevice != 0)
                   && (eUserEventGroupFlag == 0xFFFFFFFF
                    || BSInputEnableManager_UserEventEnabled(DAT_1458d0780, eUserEventGroupFlag)));
    return result;
}
}   // namespace f4m_141b29a90

// @f4 0x141b29b80
// ControlMap::GetMappingFromEventName   controlmap.cpp:923
namespace f4m_141b29b90 {
struct BSFixedString;
void BSFixedString_op_assign(BSFixedString* string, const BSFixedString* source) throw();

// A pooled, shared string; two equal strings share one entry.  src: modding community
struct BSFixedString {
    BSFixedString& operator=(const BSFixedString& other) throw()
    {
        BSFixedString_op_assign(this, &other);
        return *this;
    }
    bool operator==(const BSFixedString& other) const throw() { return data == other.data; }

    void* data;
};

// A named item.
struct NamedItem {
    BSFixedString name;
    uint32_t value;
    uint8_t flag0;
    uint8_t flag1;
    uint8_t flag2;
    uint32_t extra;
};

struct NamedItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    NamedItem* begin() throw()
    {
        NamedItem* result = 0;
        if (size) {
            result = static_cast<NamedItem*>(data);
        }
        return result;
    }
    NamedItem* end() throw()
    {
        NamedItem* result = 0;
        if (size) {
            result = static_cast<NamedItem*>(data) + size;
        }
        return result;
    }
};

struct ItemTable {
    bool ControlMap_GetMappingFromEventName(const BSFixedString& name, int32_t group, int32_t list, NamedItem* result) throw();

    uint64_t unk00;
    NamedItemArray* groups[1];
};

// Finds the item with the given name in one list of one group and copies it out; false when it is not there.
bool ItemTable::ControlMap_GetMappingFromEventName(const BSFixedString& name, int32_t group, int32_t list, NamedItem* result) throw()
{
    NamedItemArray* lists = groups[group];
    if (lists) {
        NamedItemArray& items = lists[list];
        NamedItem* item = items.begin();
        NamedItem* last = items.end();
        for (; item != last; ++item) {
            if (item->name == name) {
                *result = *item;
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_141b29b90

// @f4 0x141b29c20
// ControlMap::GetMappings   controlmap.cpp:381
namespace f4m_141b29c30 {
enum INPUT_DEVICE {
    kInputDevice_Keyboard = 0,
    kInputDevice_Mouse = 1,
    kInputDevice_Gamepad = 2,
    kInputDevice_Total = 4
};

class ControlMap {
public:
    struct UserEventMapping {
        uint64_t eventID;
        int32_t inputKey;
        uint8_t indexInContext;
        bool remappable;
        bool linked;
        uint8_t pad0F;
        int32_t userEventGroupFlag;
        uint32_t pad14;
    };

    template <class T>
    struct MappingArray : public BSTArrayHeapAllocator, public BSTArrayBase {
        T* begin() {
            T* result = 0;
            if (size != 0) {
                result = static_cast<T*>(data);
            }
            return result;
        }
        T* end() {
            T* result = 0;
            if (size != 0) {
                result = static_cast<T*>(data) + size;
            }
            return result;
        }
    };

    struct InputContext {
        MappingArray<UserEventMapping> deviceMappings[kInputDevice_Total];
    };

    uint64_t singletonPad;
    InputContext* pControlMapA[33];

protected:
    unsigned short GetMappings(INPUT_DEVICE aeDevice, unsigned char* apDataArray, unsigned int auiNumBytes);
};

// src: PC_PDB_2019 0x141b29c30
unsigned short ControlMap::GetMappings(INPUT_DEVICE aeDevice, unsigned char* apDataArray, unsigned int auiNumBytes) {
    apDataArray[0] = 5;
    unsigned short length = 3;

    MappingArray<UserEventMapping>& mappings = pControlMapA[0]->deviceMappings[aeDevice];
    UserEventMapping* it = mappings.begin();
    UserEventMapping* end = mappings.end();
    for (; it != end; ++it) {
        if (length >= auiNumBytes) {
            break;
        }
        if (it->remappable) {
            apDataArray[length++] = it->indexInContext;
            apDataArray[length++] = static_cast<unsigned char>((it->inputKey >> 24) & 0xFF);
            apDataArray[length++] = static_cast<unsigned char>((it->inputKey >> 16) & 0xFF);
            apDataArray[length++] = static_cast<unsigned char>((it->inputKey >> 8) & 0xFF);
            apDataArray[length++] = static_cast<unsigned char>(it->inputKey & 0xFF);
        }
    }

    apDataArray[2] = static_cast<unsigned char>(length & 0xFF);
    apDataArray[1] = static_cast<unsigned char>((length >> 8) & 0xF0);
    return length;
}
}   // namespace f4m_141b29c30

// @f4 0x141b2a160
// ControlMap::MappingsNameEqualsFunc   controlmap.cpp:884
namespace f4m_141b2a170 {
class NiObject {
public:
    bool ControlMap_MappingsNameEqualsFunc(const NiObject* other);

    void* vtable;
};

bool NiObject::ControlMap_MappingsNameEqualsFunc(const NiObject* other)
{
    return vtable == other->vtable;
}
}   // namespace f4m_141b2a170

// @f4 0x141b2a170
// ControlMap::MappingsIndexEqualsFunc   controlmap.cpp:894
namespace f4m_141b2a180 {
struct Record_141b2a180
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
};
bool ControlMap_MappingsIndexEqualsFunc(const Record_141b2a180* record, unsigned char expected)
{
    return record->unk0c == expected;
}
}   // namespace f4m_141b2a180

// @f4 0x141b2a180
// ControlMap::MappingsValueCompFunc   controlmap.cpp:904
namespace f4m_141b2a190 {
// src: reasoned layout: an ordering key at +8
struct Item_141b2a190 {
    void* unk00;  // 00
    int key;      // 08
};

// src: reasoned; three-way comparison of the two keys (-1, 0, 1). Name unknown.
int ControlMap_MappingsValueCompFunc(const Item_141b2a190* a, const Item_141b2a190* b)
{
    int result = 0;
    if (a->key < b->key) {
        result = -1;
    } else if (a->key > b->key) {
        result = 1;
    }
    return result;
}
}   // namespace f4m_141b2a190

// @f4 0x141b2a1b0
// ControlMap::DoPS3AcceptButtonSwap   controlmap.cpp:593
namespace f4m_141b2a1c0 {
// Does nothing (an empty override or callback).
void ControlMap_DoPS3AcceptButtonSwap()
{
}
}   // namespace f4m_141b2a1c0

// @f4 0x141b2a720
// ArrayPartitionRecursive<ControlMap::UserEventMapping,int (__cdecl*)(ControlMap::UserEventMapping const &,ControlMap::UserEventMapping const &),BSTArrayHeapAllocator>   bstarrayalg.inl:49
namespace f4m_141b2a730 {
class BSFixedString { const char* data; };

class ControlMap {
public:
    struct UserEventMapping {
        BSFixedString eventID;
        int inputKey;
        signed char byIndexInContext;
        bool remappable;
        bool linked;
        int userEventGroupFlag;
    };
};

typedef ControlMap::UserEventMapping Mapping;

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

extern void BSTArrayInternal_SwapElements(void* apBuffer1, void* apBuffer2, void* apBufferTemp, unsigned int aiElemSize);

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T, A>&, const F&, unsigned, unsigned);

typedef int (*MappingOrder)(const Mapping&, const Mapping&);

template <>
// src: PC_PDB_2019 0x141b2a730
unsigned ArrayPartitionRecursive(BSTArray<Mapping, BSTArrayHeapAllocator>& arArray,
                                 const MappingOrder& arFunctor, unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const Mapping& pivot = arArray[aiLowIndex];
    unsigned char temporary[sizeof(Mapping)];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot) > 0)
            --last;
        while (left < last && arFunctor(arArray[left], pivot) <= 0)
            ++left;
        if (left < last)
            BSTArrayInternal_SwapElements(&arArray[left], &arArray[last], temporary, sizeof(temporary));
    }
    BSTArrayInternal_SwapElements(&arArray[aiLowIndex], &arArray[last], temporary, sizeof(temporary));
    return last;
}
}   // namespace f4m_141b2a730

// @f4 0x141b2a810
// ArrayQuickSortRecursive<ControlMap::UserEventMapping,int (__cdecl*)(ControlMap::UserEventMapping const &,ControlMap::UserEventMapping const &),BSTArrayHeapAllocator>   bstarrayalg.inl:75
namespace f4m_141b2a820 {
struct SortRecord {
    uint64_t sortData[3];
};

typedef int (*CompareRecords)(const SortRecord*, const SortRecord*);

struct RecordArray {
    SortRecord* records;
    uint64_t allocation;
    uint32_t count;

    uint32_t ArrayPartitionRecursive_f(CompareRecords compare, uint32_t first, uint32_t last);
    void ArrayQuickSortRecursive_f(CompareRecords compare, uint32_t first, uint32_t last);
};

void RecordArray::ArrayQuickSortRecursive_f(CompareRecords compare, uint32_t first, uint32_t last)
{
    while (first < last) {
        uint32_t pivot = ArrayPartitionRecursive_f(compare, first, last);
        if (pivot)
            ArrayQuickSortRecursive_f(compare, first, pivot - 1);
        if (pivot >= count - 1)
            break;
        first = pivot + 1;
    }
}
}   // namespace f4m_141b2a820

// @f4 0x141b2a8a0
// BSTArray<ControlMap::LinkedMapping,BSTArrayHeapAllocator>::ConstructItems<ControlMap::LinkedMapping const &>   bstarray.inl:1352
namespace f4m_141b2a8b0 {
class BSFixedString;
extern void BSFixedString_ctor_3(BSFixedString* destination, const BSFixedString& source) throw();

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) { BSFixedString_ctor_3(this, other); }
private:
    const char* data;
};

class ControlMap {
public:
    struct LinkedMapping {
        BSFixedString linkedMappingName;
        int linkedMappingContext;
        int device;
        int linkFromContext;
        BSFixedString linkFromName;
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<class T, class Allocator>
template<class P>
// src: PC_PDB_2019 0x141b2a8b0
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T(aP0);
}

template void BSTArray<ControlMap::LinkedMapping, BSTArrayHeapAllocator>::ConstructItems<const ControlMap::LinkedMapping&>(
    unsigned, unsigned, const ControlMap::LinkedMapping&);
}   // namespace f4m_141b2a8b0

// @f4 0x141b2a9c0
// Find<ControlMap::UserEventMapping,bool (__cdecl*)(ControlMap::UserEventMapping const &,BSFixedString const &),BSTArrayHeapAllocator,BSFixedString>   bstarrayalg.h:197
namespace f4m_141b2a9d0 {
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class BSFixedString { const char* data; };

class ControlMap {
public:
    struct UserEventMapping {
        BSFixedString eventID;
        int inputKey;
        signed char byIndexInContext;
        bool remappable;
        bool linked;
        int userEventGroupFlag;
    };
};

template<class T, class Predicate, class Allocator, class Value>
// src: PC_PDB_2019 0x141b2a9d0
unsigned Find(const BSTArray<T, Allocator>& arArray, const Value& arValue,
              unsigned aiStartIndex, const Predicate& arFunctor) {
    unsigned found = ~0u;
    const unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        const T* entries = static_cast<const T*>(arArray.data);
        if (arFunctor(entries[i], arValue))
            found = i;
    }
    return found;
}

typedef bool (*MappingPredicate)(const ControlMap::UserEventMapping&, const BSFixedString&);
template unsigned Find<ControlMap::UserEventMapping, MappingPredicate, BSTArrayHeapAllocator, BSFixedString>(
    const BSTArray<ControlMap::UserEventMapping, BSTArrayHeapAllocator>&, const BSFixedString&, unsigned, const MappingPredicate&);
}   // namespace f4m_141b2a9d0

// @f4 0x141b2aa30
// Find<ControlMap::UserEventMapping,bool (__cdecl*)(ControlMap::UserEventMapping const &,unsigned char),BSTArrayHeapAllocator,unsigned char>   bstarrayalg.h:197
namespace f4m_141b2aa40 {
// A 0x18-byte array element.
struct ArrayRecord
{
    uint8_t recordData[0x18];
};

typedef bool (*RecordMatch)(ArrayRecord* record, bool value);

// BSTArray<ArrayRecord>.
struct RecordArray : BSTArrayHeapAllocator, BSTArrayBase
{
    ArrayRecord* items() const { return static_cast<ArrayRecord*>(data); }

    uint32_t Find_f(const bool& value, uint32_t start, const RecordMatch& match) const;
};

// Index of the first record from start on that matches, or 0xffffffff.
uint32_t RecordArray::Find_f(const bool& value, uint32_t start, const RecordMatch& match) const
{
    uint32_t index = 0xffffffff;
    uint32_t count = size;
    for (uint32_t i = start; i < count && index == 0xffffffff; ++i)
    {
        if (match(&items()[i], value))
            index = i;
    }
    return index;
}
}   // namespace f4m_141b2aa40

// @f4 0x141b2aaa0
// FindFirstGreaterEqualSorted<ControlMap::UserEventMapping,int (__cdecl*)(ControlMap::UserEventMapping const &,ControlMap::UserEventMapping const &),BSTArrayHeapAllocator,ControlMap::UserEventMapping>   bstarrayalg.inl:262
namespace f4m_141b2aab0 {
namespace UserEvents {
    // Which group of user events a mapping belongs to.  src: PC_PDB_2019 (name)
    enum USER_EVENT_FLAG {
    };
}

class ControlMap {
public:
    // One user event bound to an input key.  src: PC_PDB_2019 (layout)
    struct UserEventMapping {
        BSFixedString EventID;                          // 00
        int iInputKey;                                  // 08
        unsigned char byIndexInContext;                 // 0C
        bool bRemappable;                               // 0D
        bool bLinked;                                   // 0E
        UserEvents::USER_EVENT_FLAG eUserEventGroupFlag; // 10
    };
};

// The engine's dynamic array: the allocator holds the buffer, BSTArrayBase the element count.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    const T* QData() const { return static_cast<const T*>(this->data); }
};

template <class T, class Functor, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Key& arValue, const Functor& arFunctor);

typedef int (*UserEventMappingCompare)(const ControlMap::UserEventMapping&, const ControlMap::UserEventMapping&);

// Binary search of a sorted array: the index of an element equal to arValue, otherwise the index of the first
// element greater than arValue (the array's size when there is none). The result doubles as the found index while
// the search runs.
// src: PC_PDB_2019 0x141b2aab0
template <>
unsigned int FindFirstGreaterEqualSorted<ControlMap::UserEventMapping, UserEventMappingCompare, BSTArrayHeapAllocator, ControlMap::UserEventMapping>(
    const BSTArray<ControlMap::UserEventMapping, BSTArrayHeapAllocator>& arArray, const ControlMap::UserEventMapping& arValue,
    const UserEventMappingCompare& arFunctor)
{
    unsigned int uiResult = (unsigned int)-1;
    int iLow = 0;
    if (arArray.GetSize() == 0) {
        uiResult = iLow;
    } else {
        int iHigh = arArray.GetSize() - 1;
        while (iLow <= iHigh && uiResult == (unsigned int)-1) {
            unsigned int uiMid = iLow + ((iHigh - iLow) >> 1);
            int iCmp = arFunctor(arValue, arArray.QData()[uiMid]);
            if (iCmp > 0) {
                iLow = uiMid + 1;
            } else if (iCmp < 0) {
                iHigh = uiMid - 1;
            } else {
                uiResult = uiMid;
            }
        }
        if (uiResult == (unsigned int)-1) {
            uiResult = iLow;
        }
    }
    return uiResult;
}
}   // namespace f4m_141b2aab0

// @f4 0x141b2ab40
// FindFirstGreaterEqualSorted<ControlMap::UserEventMapping,int (__cdecl*)(ControlMap::UserEventMapping const &,ControlMap::UserEventMapping const &),BSTArrayHeapAllocator,ControlMap::UserEventMapping>   bstarrayalg.inl:210
namespace f4m_141b2ab50 {
// Types used by ControlMap::UserEventMapping that the shared headers do not declare.
class BSFixedString
{
public:
    const char* data; // 0x00
};

namespace UserEvents
{
    enum USER_EVENT_FLAG
    {
        kFlag_None = 0
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

namespace ControlMap
{
    struct UserEventMapping
    {
        BSFixedString EventID;                           // 0x00
        int iInputKey;                                   // 0x08
        unsigned char byIndexInContext;                  // 0x0C
        bool bRemappable;                                // 0x0D
        bool bLinked;                                    // 0x0E
        UserEvents::USER_EVENT_FLAG eUserEventGroupFlag; // 0x10
    };
}

typedef int (*UserEventMappingCompare)(const ControlMap::UserEventMapping&, const ControlMap::UserEventMapping&);

// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return static_cast<unsigned int>(iLow);
    }
    int iHigh = static_cast<int>(arArray.QSize()) - 1;
    while (iLow <= iHigh) {
        if (iFound != -1) return static_cast<unsigned int>(iFound);
        const T* items = static_cast<const T*>(arArray.data);
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        int comparison = arFunctor(arValue, items[static_cast<uint32_t>(iMid)]);
        if (comparison > 0) {
            iLow = iMid + 1;
        } else if (comparison < 0) {
            iHigh = iMid - 1;
        } else {
            iFound = iMid;
            arbFoundExact = true;
        }
    }
    if (iFound != -1) {
        return static_cast<unsigned int>(iFound);
    }
    return static_cast<unsigned int>(iLow);
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}

// src: PC_PDB_2019 0x141b2ab50
template <>
unsigned int FindFirstGreaterEqualSorted<ControlMap::UserEventMapping, UserEventMappingCompare, BSTArrayHeapAllocator, ControlMap::UserEventMapping>(
    const BSTArray<ControlMap::UserEventMapping, BSTArrayHeapAllocator>& arArray,
    const ControlMap::UserEventMapping& arValue,
    UserEventMappingCompare const& arFunctor,
    bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}
}   // namespace f4m_141b2ab50

// @f4 0x141b2abf0
// QuickSort<ControlMap::UserEventMapping,int (__cdecl*)(ControlMap::UserEventMapping const &,ControlMap::UserEventMapping const &),BSTArrayHeapAllocator>   bstarrayalg.inl:99
namespace f4m_141b2ac00 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_f(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_f(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_f(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_f(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_141b2ac00

// @f4 0x141b2ac70
// SortedFind<ControlMap::UserEventMapping,int (__cdecl*)(ControlMap::UserEventMapping const &,ControlMap::UserEventMapping const &),BSTArrayHeapAllocator,ControlMap::UserEventMapping>   bstarrayalg.inl:372
namespace f4m_141b2ac80 {
struct UserEventMapping {
    uint64_t a;
    uint64_t b;
    uint64_t c;
};

class MappingArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

typedef int (__cdecl* CompareFunc)(const UserEventMapping&, const UserEventMapping&);

static inline bool SortedFindIndex(const MappingArray& arr, const UserEventMapping& key, const CompareFunc& cmp, uint32_t& outIndex)
{
    bool found = false;
    outIndex = 0xffffffff;
    int32_t low = 0;
    if (arr.size == 0) {
        outIndex = 0;
    } else {
        int32_t high = (int32_t)arr.size - 1;
        while (low <= high && outIndex == 0xffffffff) {
            int32_t mid = ((high - low) >> 1) + low;
            const UserEventMapping* data = static_cast<const UserEventMapping*>(arr.data);
            int res = cmp(key, data[(uint32_t)mid]);
            if (res > 0) {
                low = mid + 1;
            } else if (res < 0) {
                high = mid - 1;
            } else {
                outIndex = (uint32_t)mid;
                found = true;
            }
        }
        if (outIndex == 0xffffffff) {
            outIndex = (uint32_t)low;
        }
    }
    return found;
}

uint32_t SortedFind_f(const MappingArray& arr, const UserEventMapping& key, const CompareFunc& cmp)
{
    uint32_t index;
    return SortedFindIndex(arr, key, cmp, index) ? index : 0xffffffff;
}
}   // namespace f4m_141b2ac80

// @f4 0x141b2ad30
// SortedInsert<ControlMap::UserEventMapping,int (__cdecl*)(ControlMap::UserEventMapping const &,ControlMap::UserEventMapping const &),BSTArrayHeapAllocator>   bstarrayalg.inl:336
namespace f4m_141b2ad40 {
class SortedPointerArray;
class ArrayEntry;
typedef int (*EntryCompare)(const ArrayEntry*, const ArrayEntry*);

extern int32_t FindFirstGreaterEqualSorted_f(const SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare);
extern void BSTArray_Insert(SortedPointerArray* entries, uint32_t index, ArrayEntry* const& entry);

int32_t SortedInsert_f(SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare)
{
    const int32_t index = FindFirstGreaterEqualSorted_f(entries, entry, compare);
    if (index != -1)
        BSTArray_Insert(entries, index, entry);
    return index;
}
}   // namespace f4m_141b2ad40

// @f4 0x141b2ad70
// BSTArray<ControlMap::LinkedMapping,BSTArrayHeapAllocator>::BSTArray<ControlMap::LinkedMapping,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141b2ad80 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor: construct the array allocator and base, then return it.
void* BSTArray_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141b2ad80

// @f4 0x141b2ad90
// BSTArray<ControlMap::UserEventMapping,BSTArrayHeapAllocator>::BSTArray<ControlMap::UserEventMapping,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141b2ada0 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_2: construct the array allocator and base, then return it.
void* BSTArray_ctor_2(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141b2ada0

// @f4 0x141b2adb0
// BSTArray<enum UserEvents::INPUT_CONTEXT_ID,BSTArrayHeapAllocator>::BSTArray<enum UserEvents::INPUT_CONTEXT_ID,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141b2adc0 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_3: construct the array allocator and base, then return it.
void* BSTArray_ctor_3(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141b2adc0

// @f4 0x141b2ae60
// ControlMap::InputContext::InputContext
namespace f4m_141b2ae70 {
void BSTArrayHeapAllocator_ctor(uint8_t* field);
void BSTArrayBase_ctor(uint8_t* field);

struct Item
{
    uint8_t unknown000[0x10];
    uint8_t unknown010[8];
};

Item* ControlMap_InputContext_ctor(Item* object)
{
    Item* current = object;
    for (int count = 2; count >= 0; --count)
    {
        BSTArrayHeapAllocator_ctor(current->unknown000);
        BSTArrayBase_ctor(current->unknown010);
        ++current;
    }
    return object;
}
}   // namespace f4m_141b2ae70

// @f4 0x141b2aeb0
// ControlMap::LinkedMapping::LinkedMapping
namespace f4m_141b2aec0 {
struct StringEntry;

struct FixedString
{
    StringEntry* entry;
};

void BSFixedString_ctor_3(FixedString* destination, const FixedString* source);

struct NamedRecord
{
    FixedString name;
    uint32_t category;
    uint32_t flags;
    uint32_t priority;
    FixedString description;

    NamedRecord* ControlMap_LinkedMapping_ctor(const NamedRecord& source);
};

NamedRecord* NamedRecord::ControlMap_LinkedMapping_ctor(const NamedRecord& source)
{
    BSFixedString_ctor_3(&name, &source.name);
    category = source.category;
    flags = source.flags;
    priority = source.priority;
    BSFixedString_ctor_3(&description, &source.description);
    return this;
}
}   // namespace f4m_141b2aec0

// @f4 0x141b2af00
// ControlMap::LinkedMapping::LinkedMapping
namespace f4m_141b2af10 {
// ControlMap_LinkedMapping_ctor_2: runs BSFixedString_ctor on itself and BSFixedString_ctor on its part at +0x18; returns itself.
// src: reasoned (name unknown)
struct Part_141b2af10 {
    uint64_t unk00;  // 00

    void BSFixedString_ctor();
};

struct Object_141b2af10 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    Part_141b2af10 part;  // 18

    void BSFixedString_ctor();
    Object_141b2af10* ControlMap_LinkedMapping_ctor_2();
};

Object_141b2af10* Object_141b2af10::ControlMap_LinkedMapping_ctor_2()
{
    BSFixedString_ctor();
    part.BSFixedString_ctor();
    return this;
}
}   // namespace f4m_141b2af10

// @f4 0x141b2af20
// ControlMap::UserEventMapping::UserEventMapping
namespace f4m_141b2af30 {
extern "C" void BSFixedString_ctor_3(void* self, const void* other);

struct BSFixedString_141b2af30 {
    void* unk00;
    uint32_t unk08;
    uint8_t unk0c;
    uint8_t unk0d;
    uint8_t unk0e;
    uint8_t pad0f;
    uint32_t unk10;
};

extern "C" BSFixedString_141b2af30* ControlMap_UserEventMapping_ctor(BSFixedString_141b2af30* self, const BSFixedString_141b2af30* other)
{
    BSFixedString_ctor_3(self, other);
    self->unk08 = other->unk08;
    self->unk0c = other->unk0c;
    self->unk0d = other->unk0d;
    self->unk0e = other->unk0e;
    self->unk10 = other->unk10;
    return self;
}
}   // namespace f4m_141b2af30

// @f4 0x141b2af70
// ControlMap::UserEventMapping::UserEventMapping   controlmap.h:106
namespace f4m_141b2af80 {
extern "C" void BSFixedString_ctor(void* string);

struct Self
{
    void*    m_pString;    // 0x00
    uint32_t m_uField08;   // 0x08
    uint8_t  m_b0c;        // 0x0c
    uint8_t  m_b0d;        // 0x0d
    uint8_t  m_b0e;        // 0x0e
    uint8_t  m_auGap0f[1];
    uint32_t m_uField10;   // 0x10
};

Self* ControlMap_UserEventMapping_ctor_2(Self* self)
{
    BSFixedString_ctor(self);
    self->m_uField08 = 0xffffffff;
    self->m_b0c = 0;
    self->m_b0d = 0;
    self->m_b0e = 0;
    self->m_uField10 = 0xffffffff;
    return self;
}
}   // namespace f4m_141b2af80

// @f4 0x141b2afa0
// BSTArray<ControlMap::LinkedMapping,BSTArrayHeapAllocator>::~BSTArray<ControlMap::LinkedMapping,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141b2afb0 {
void BSFixedString_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSTArray_dtor(int64_t *argument1)

{
  int64_t value1;
  uint64_t value2;
  
  value1 = *argument1;
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        BSFixedString_dtor((uint64_t)(value1 + 0x18));
        BSFixedString_dtor((uint64_t)(value1));
        value1 = value1 + 0x20;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1));
  return;
}
}   // namespace f4m_141b2afb0

// @f4 0x141b2b010
// BSTArray<ControlMap::UserEventMapping,BSTArrayHeapAllocator>::~BSTArray<ControlMap::UserEventMapping,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141b2b020 {
void BSFixedString_dtor(void* item);
void BSTArrayBase_dtor(void* p);
void BSTArrayHeapAllocator_dtor(void* p);

struct Array141b2b020 : BSTArrayHeapAllocator {
    uint32_t size;
};

void BSTArray_dtor_2(Array141b2b020* self) {
    char* data = (char*)self->data;
    if (data) {
        uint32_t count = self->size;
        char* p = data;
        for (uint32_t i = 0; i < count; ++i) {
            BSFixedString_dtor(p);
            p += 0x18;
        }
        self->Deallocate();
        self->size = 0;
    }
    BSTArrayBase_dtor(&self->size);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_141b2b020

// @f4 0x141b2b080
// BSTArray<enum UserEvents::INPUT_CONTEXT_ID,BSTArrayHeapAllocator>::~BSTArray<enum UserEvents::INPUT_CONTEXT_ID,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141b2b090 {
struct UserEvents_INPUT_CONTEXT_ID;  // UserEvents::INPUT_CONTEXT_ID
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<UserEvents::INPUT_CONTEXT_ID, BSTArrayHeapAllocator>
struct UserEvents_INPUT_CONTEXT_IDArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void UserEvents_INPUT_CONTEXT_IDArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141b2b090

// @f4 0x141b2b130
// ControlMap::InputContext::~InputContext
namespace f4m_141b2b140 {
struct BSFixedString {
    void* data;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
};

struct UserEventMapping {
    BSFixedString name;
};

extern "C" void BSFixedString_dtor(BSFixedString* str);
extern "C" void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* allocator);
extern "C" void BSTArrayBase_dtor(BSTArrayBase* base);
extern "C" void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

namespace ControlMap {

struct InputContext {
    char pad00[0x18];
    BSTArrayHeapAllocator DeviceMappings[3];

    ~InputContext();
};

// src: PC_PDB_2019 0x141b2b140
InputContext::~InputContext()
{
    uint8_t* array = (uint8_t*)&DeviceMappings[3];
    for (int i = 2; i >= 0; --i) {
        array -= 0x18;
        UserEventMapping* data = *(UserEventMapping**)array;
        if (data) {
            uint32_t count = *(uint32_t*)(array + 0x10);
            if (count) {
                UserEventMapping* item = data;
                for (uint32_t j = 0; j < count; ++j) {
                    BSFixedString_dtor(&item->name);
                    ++item;
                }
            }
            BSTArrayHeapAllocator_Deallocate((BSTArrayHeapAllocator*)array);
            *(uint32_t*)(array + 0x10) = 0;
        }
        BSTArrayBase_dtor((BSTArrayBase*)(array + 0x10));
        BSTArrayHeapAllocator_dtor((BSTArrayHeapAllocator*)array);
    }
}

}
}   // namespace f4m_141b2b140

// @f4 0x141b2b1d0
// ControlMap::LinkedMapping::~LinkedMapping
namespace f4m_141b2b1e0 {
void BSFixedString_dtor(void* object);

// src: reasoned layout: a member at +0x18 torn down first
struct Object_141b2b1e0 {
    char unk00[0x18];
    char member[8];  // 18
};

// src: reasoned; BSFixedString_dtor on the +0x18 member, then on the object (a destructor-like teardown). Name unknown.
void ControlMap_LinkedMapping_dtor(Object_141b2b1e0* object)
{
    BSFixedString_dtor(object->member);
    BSFixedString_dtor(object);
}
}   // namespace f4m_141b2b1e0

// @f4 0x141b2b200
// ControlMap::UserEventMapping::operator=
namespace f4m_141b2b210 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x8];
	unsigned int u8;
	unsigned char uc;
	unsigned char ud;
	unsigned char ue;
	char pad0f[0x1];
	unsigned int u10;
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	unsigned char uc;
	unsigned char ud;
	unsigned char ue;
	char pad0f[0x1];
	unsigned int u10;
};

void BSFixedString_op_assign();

Object* ControlMap_UserEventMapping_op_assign(Object* apThis, Arg1* apArg1)
{
	BSFixedString_op_assign();
	apThis->u8 = apArg1->u8;
	apThis->uc = (unsigned char)apArg1->uc;
	apThis->ud = (unsigned char)apArg1->ud;
	apThis->ue = (unsigned char)apArg1->ue;
	apThis->u10 = apArg1->u10;
	return apThis;
}
}   // namespace f4m_141b2b210

// @f4 0x141b2b2f0
// ControlMap::InputContext::`scalar deleting destructor'
namespace f4m_141b2b300 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ControlMap_InputContext_dtor(void*, int);

void* ControlMap_InputContext_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    ControlMap_InputContext_dtor(apArg1, apArg2);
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
}   // namespace f4m_141b2b300

// @f4 0x141b2b350
// ControlMap::LinkedMapping::`scalar deleting destructor'
namespace f4m_141b2b360 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void BSFixedString_dtor(void* ptr);
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* ControlMap_LinkedMapping_scalar_deleting_destructor(uint8_t* self, uint32_t flags) {
    BSFixedString_dtor(self + 24);
    BSFixedString_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141b2b360

// @f4 0x141b2b3c0
// ControlMap::UserEventMapping::`scalar deleting destructor'
namespace f4m_141b2b3d0 {
struct HeapManager;

extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
void MemoryManager_Deallocate(HeapManager* manager, void* memory, bool aligned);

struct BSFixedString
{
    const char* data;  // 00

    void BSFixedString_dtor();
};

// Object whose only owned member is a pooled string at the start.
struct NamedEntry
{
    BSFixedString name;  // 00

    NamedEntry* ControlMap_UserEventMapping_scalar_deleting_destructor(uint32_t flags);
};

// Deleting destructor: releases the name, then frees the block when bit 0 of flags is set.
NamedEntry* NamedEntry::ControlMap_UserEventMapping_scalar_deleting_destructor(uint32_t flags)
{
    name.BSFixedString_dtor();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141b2b3d0

// @f4 0x141b2b420
// BSTArray<ControlMap::LinkedMapping,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_141b2b430 {
extern void* DAT_142c4a948;
extern void* DAT_142c496c8;

extern uint32_t BSTArrayBase_AddUninitialized(void* pArrayBase, void* pFunctor, uint32_t uiCapacity, uint32_t uiElemSize);
extern void BSFixedString_ctor_3(void* pDst, const void* pSrc);

struct BSTArrayAllocatorFunctor_Heap_141b2b430 {
    void* m_o00;
    void* m_o08;
};

struct Elem_141b2b430 {
    uint64_t m_o00;
    uint32_t m_o08;
    uint32_t m_o0c;
    uint32_t m_o10;
    uint32_t m_o14;
    uint64_t m_o18;
};

struct Array_141b2b430 {
    Elem_141b2b430* m_o00;
    uint32_t m_o08;
    uint32_t m_o0c;
    uint8_t m_o10[8];
};

uint32_t BSTArray_Add(Array_141b2b430* pThis, const Elem_141b2b430* pItem) {
    BSTArrayAllocatorFunctor_Heap_141b2b430 functor;
    functor.m_o00 = &DAT_142c4a948;
    functor.m_o08 = pThis;
    uint32_t idx = BSTArrayBase_AddUninitialized(pThis->m_o10, &functor, pThis->m_o08, 0x20);
    functor.m_o00 = &DAT_142c496c8;
    if (idx != (uint32_t)-1) {
        Elem_141b2b430* pElem = &pThis->m_o00[(uint64_t)idx];
        if (pElem) {
            BSFixedString_ctor_3(&pElem->m_o00, &pItem->m_o00);
            pElem->m_o08 = pItem->m_o08;
            pElem->m_o0c = pItem->m_o0c;
            pElem->m_o10 = pItem->m_o10;
            BSFixedString_ctor_3(&pElem->m_o18, &pItem->m_o18);
        }
    }
    return idx;
}
}   // namespace f4m_141b2b430

// @f4 0x141b2b4e0
// BSTArray<enum UserEvents::INPUT_CONTEXT_ID,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_141b2b4f0 {
struct UInt32Array
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t PushBack(const uint32_t& item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(uint32_t));
		if (index != 0xFFFFFFFF)
			new (&static_cast<uint32_t*>(allocator.data)[index]) uint32_t(item);
		return index;
	}
};

// Appends one value to the array, growing it through the heap allocator when needed; returns the new index.
uint32_t BSTArray_Add_2(UInt32Array* array, const uint32_t* value)
{
	return array->PushBack(*value);
}
}   // namespace f4m_141b2b4f0

// @f4 0x141b2b540
// BSTArray<ControlMap::LinkedMapping,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141b2b550 {
struct ControlMap_LinkedMapping;  // ControlMap::LinkedMapping

// BSTArray<ControlMap::LinkedMapping, BSTArrayHeapAllocator>
struct ControlMap_LinkedMappingArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ControlMap_LinkedMappingArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(ControlMap::LinkedMapping) */);
}
}   // namespace f4m_141b2b550

// @f4 0x141b2b580
// BSTArray<enum UserEvents::INPUT_CONTEXT_ID,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141b2b590 {
struct UserEvents_INPUT_CONTEXT_ID;  // UserEvents::INPUT_CONTEXT_ID

// BSTArray<UserEvents::INPUT_CONTEXT_ID, BSTArrayHeapAllocator>
struct UserEvents_INPUT_CONTEXT_IDArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t UserEvents_INPUT_CONTEXT_IDArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(UserEvents::INPUT_CONTEXT_ID) */);
}
}   // namespace f4m_141b2b590

// @f4 0x141b2b5c0
// BSTArray<ControlMap::LinkedMapping,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141b2b5d0 {
struct StringPoolEntry;

struct FixedString
{
    StringPoolEntry* entry;
};

void BSFixedString_dtor(FixedString* string);

struct StringRecord
{
    FixedString name;
    std::aligned_storage<0x10, 8>::type value;
    FixedString label;
};

struct ArrayStorage
{
    StringRecord* entries;
    uint32_t capacity;
};

struct StringRecordArray : ArrayStorage
{
    uint32_t count;
};

void BSTArrayHeapAllocator_Deallocate(ArrayStorage* storage);

void BSTArray_Clear(StringRecordArray* array, bool releaseStorage)
{
    StringRecord* entry = array->entries;
    if (entry)
    {
        const uint32_t count = array->count;
        if (count)
        {
            size_t remaining = count;
            do
            {
                BSFixedString_dtor(&entry->label);
                BSFixedString_dtor(&entry->name);
                ++entry;
            } while (--remaining);
        }
        if (releaseStorage)
        {
            BSTArrayHeapAllocator_Deallocate(array);
        }
        array->count = 0;
    }
}
}   // namespace f4m_141b2b5d0

// @f4 0x141b2b640
// BSTArray<ControlMap::UserEventMapping,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141b2b650 {
extern "C" void BSFixedString_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Clear_2(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BSFixedString_dtor(p);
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
}   // namespace f4m_141b2b650

// @f4 0x141b2b6b0
// BSTArray<enum UserEvents::INPUT_CONTEXT_ID,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141b2b6c0 {
struct UserEvents_INPUT_CONTEXT_ID;  // UserEvents::INPUT_CONTEXT_ID

// BSTArray<UserEvents::INPUT_CONTEXT_ID, BSTArrayHeapAllocator>
struct UserEvents_INPUT_CONTEXT_IDArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void UserEvents_INPUT_CONTEXT_IDArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141b2b6c0

// @f4 0x141b2b6e0
// BSTArray<ControlMap::LinkedMapping,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141b2b6f0 {
struct Handle;
void BSFixedString_dtor(Handle* handle) throw();

// A reference that releases what it holds when destroyed.
struct Handle {
    ~Handle() { BSFixedString_dtor(this); }

    void* value;
};

struct Element {
    Handle first;
    uint64_t unk08;
    uint64_t unk10;
    Handle second;
};

struct ElementArray {
    void BSTArray_DestructItems(uint32_t start, uint32_t count);

    Element* data;
};

// Destroys `count` elements starting at index `start`.
void ElementArray::BSTArray_DestructItems(uint32_t start, uint32_t count)
{
    Element* elements = &data[start];
    for (uint32_t i = 0; i < count; ++i) {
        elements[i].~Element();
    }
}
}   // namespace f4m_141b2b6f0

// @f4 0x141b2b730
// BSTArray<ControlMap::UserEventMapping,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141b2b740 {
void BSFixedString_dtor(void* element);

struct Element24
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct ElementTable
{
    Element24* items;
};

void BSTArray_DestructItems_2(ElementTable* table, uint32_t index, uint32_t count)
{
    Element24* item = &table->items[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        BSFixedString_dtor(item);
        ++item;
    }
}
}   // namespace f4m_141b2b740

// @f4 0x141b2b7a0
// BSTArray<ControlMap::UserEventMapping,BSTArrayHeapAllocator>::Insert   bstarray.inl:745
namespace f4m_141b2b7b0 {
// Rehashes an existing entry: the intrusive reference count is kept in a
// separate count object, so copying the handle needs an interlocked update.
extern "C" void* BSFixedString_ctor_3(void* dest, const void* src);

// Grows or shifts an array so that an element can be inserted at index.
// Returns false when the backing block could not be resized.
extern "C" bool BSTArrayBase_InsertUninitialized(uint32_t* capacity, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t size, uint32_t index, uint32_t itemSize);

// An element with a string handle followed by plain scalar fields.
struct Entry {
    void* name;
    uint32_t field08;
    uint8_t field0C;
    uint8_t field0D;
    uint8_t field0E;
    uint32_t field10;
};

// The array header: data pointer, element count, spare word, capacity word.
struct EntryArray {
    void* data;
    uint32_t size;
    uint32_t reserved0C;
    uint32_t capacity;
};

bool BSTArray_Insert(EntryArray* self, uint32_t index, const Entry* value, int unused)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(reinterpret_cast<BSTArrayHeapAllocator*>(self));
    bool ok = BSTArrayBase_InsertUninitialized(&self->capacity, functor, self->data, self->size, index, sizeof(Entry));
    if (ok) {
        Entry* dest = reinterpret_cast<Entry*>(self->data) + index;
        if (dest) {
            BSFixedString_ctor_3(dest, value);
            dest->field08 = value->field08;
            dest->field0C = value->field0C;
            dest->field0D = value->field0D;
            dest->field0E = value->field0E;
            dest->field10 = value->field10;
        }
    }
    return ok;
}
}   // namespace f4m_141b2b7b0

// @f4 0x141b2b860
// BSTArray<enum UserEvents::INPUT_CONTEXT_ID,BSTArrayHeapAllocator>::Insert   bstarray.inl:745
namespace f4m_141b2b870 {
// src: PDB 1.10.155
enum class INPUT_CONTEXT_ID : uint32_t {};

// BSTArray<INPUT_CONTEXT_ID, BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct InputContextArray
{
    INPUT_CONTEXT_ID* pBuffer; // +0x00
    uint32_t iAllocSize;       // +0x08
    uint32_t pad;              // +0x0c
    BSTArrayBase base;         // +0x10
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct InputContextFunctor
{
    const void* vftable;
    InputContextArray* owner;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::`vftable'  // src: PDB 1.10.155
extern const unsigned char DAT_142c4a948[];

// BSTArrayBase::InsertUninitialized  // src: PDB 1.10.155
bool BSTArrayBase_InsertUninitialized(BSTArrayBase* pBase, InputContextFunctor* pFunctor, void* pBuffer, uint32_t uiAllocSize, uint32_t uiIndex, uint32_t uiItemSize);

// BSTArray<INPUT_CONTEXT_ID, BSTArrayHeapAllocator>::Insert  // src: PDB 1.10.155
bool BSTArray_Insert_2(InputContextArray* pArray, uint32_t uiIndex, const INPUT_CONTEXT_ID* pValue)
{
    uint32_t uiAllocSize = pArray->iAllocSize;
    void* pBuffer = pArray->pBuffer;
    InputContextFunctor functor;
    functor.vftable = (const void*)DAT_142c4a948;
    functor.owner = pArray;
    bool result = BSTArrayBase_InsertUninitialized(&pArray->base, &functor, pBuffer, uiAllocSize, uiIndex, 4u);
    if (result)
    {
        INPUT_CONTEXT_ID* pDest = &((INPUT_CONTEXT_ID*)pArray->pBuffer)[uiIndex];
        if (pDest != nullptr)
        {
            *pDest = *pValue;
        }
    }
    return result;
}
}   // namespace f4m_141b2b870

// @f4 0x141b2b8d0
// BSTArray<ControlMap::UserEventMapping,BSTArrayHeapAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_141b2b8e0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, count, 24);
}
}   // namespace f4m_141b2b8e0

// @f4 0x141b2b910
// BSTArray<enum UserEvents::INPUT_CONTEXT_ID,BSTArrayHeapAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_141b2b920 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized_2(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized_2(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, count, 4);
}
}   // namespace f4m_141b2b920

// @f4 0x141b2b950
// BSTArray<enum UserEvents::INPUT_CONTEXT_ID,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_141b2b960 {
struct UserEvents_INPUT_CONTEXT_ID;  // UserEvents::INPUT_CONTEXT_ID

// BSTArray<UserEvents::INPUT_CONTEXT_ID, BSTArrayHeapAllocator>
struct UserEvents_INPUT_CONTEXT_IDArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void UserEvents_INPUT_CONTEXT_IDArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 4  /* sizeof(UserEvents::INPUT_CONTEXT_ID) */);
}
}   // namespace f4m_141b2b960

// @f4 0x141b2b9d0
// BSTArray<enum UserEvents::INPUT_CONTEXT_ID,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_141b2b9e0 {
struct BSTArrayContext : BSTArrayHeapAllocator, BSTArrayBase {};

// BSTArray<enum UserEvents::INPUT_CONTEXT_ID,BSTArrayHeapAllocator>::Remove  // src: PDB 1.10.155
void BSTArray_Remove(BSTArrayContext* a_this, uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t iSize = a_this->size;
    BSTArrayBase* base = a_this;
    if (aiHowMany == iSize) {
        if (a_this->data != nullptr) {
            base->size = 0;
        }
    } else {
        base->MoveItems(a_this->data, aiIndex, aiIndex + aiHowMany, iSize - aiIndex - aiHowMany, sizeof(uint32_t));
        base->size -= aiHowMany;
    }
}
}   // namespace f4m_141b2b9e0

// @f4 0x141b2ba30
// BSTArray<enum UserEvents::INPUT_CONTEXT_ID,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_141b2ba40 {
namespace UserEvents {
// Stand-in: its values are not used here.
enum INPUT_CONTEXT_ID {
};
}

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Destroys count elements from index and closes the gap.
    void Remove(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data);
        if (count == size) {
            if (items) {
                for (uint32_t i = 0; i < size; ++i) {
                    items[i].~T();
                }
                size = 0;
            }
        } else {
            for (uint32_t i = 0; i < count; ++i) {
                items[index + i].~T();
            }
            MoveItems(items, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x141b2ba40
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<UserEvents::INPUT_CONTEXT_ID> BSTArray<UserEvents::INPUT_CONTEXT_ID, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<UserEvents::INPUT_CONTEXT_ID>);
}   // namespace f4m_141b2ba40

// @f4 0x141b2bad0
// BSTArray<enum UserEvents::INPUT_CONTEXT_ID,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_141b2bae0 {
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
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 4);
}
}   // namespace f4m_141b2bae0

// @f4 0x141b2bb20
// BSTArray<ControlMap::UserEventMapping,BSTArrayHeapAllocator>::Swap   bstarray.inl:1300
namespace f4m_141b2bb30 {
struct Entry
{
    uint8_t unknown000[0x18];
};

struct Container
{
    Entry* entries;
};

void BSTArrayInternal_SwapElements(const Entry* first, const Entry* second, uint8_t* result, uint32_t size);

void BSTArray_Swap(Container* object, uint32_t firstIndex, uint32_t secondIndex)
{
    uint8_t result[0x18];
    BSTArrayInternal_SwapElements(&object->entries[firstIndex], &object->entries[secondIndex], result, 0x18);
}
}   // namespace f4m_141b2bb30

// @f4 0x141b2bb60
// BSTArrayInternal::SwapItems<ControlMap::UserEventMapping,24>::Swap   bstarray.inl:1231
namespace f4m_141b2bb70 {
void BSTArrayInternal_SwapElements(void* apA, void* apB, void* apBuffer, unsigned int auiSize);

void BSTArrayInternal_SwapItems_Swap(void* apA, void* apB)
{
	char acBuffer[24];
	BSTArrayInternal_SwapElements(apA, apB, acBuffer, 24);
}
}   // namespace f4m_141b2bb70

// @f4 0x142aed260
// nsControlMap::`dynamic initializer for 'ContextArrayLock''   controlmap.cpp:46
namespace f4m_142aed270 {
extern unsigned char nsControlMap_ContextArrayLock[];
void BSReadWriteLock_ctor(void*);

void nsControlMap_init_ContextArrayLock()
{
    BSReadWriteLock_ctor(nsControlMap_ContextArrayLock);
}
}   // namespace f4m_142aed270

// @f4 0x142aed270
// `dynamic initializer for 'sControlsRemapFile''   controlmap.cpp:39
namespace f4m_142aed280 {
// dynamic initializer for 'sControlsRemapFile'  // src: PDB 1.10.155

extern unsigned tls_index;                        // _tls_index
extern unsigned __int64 SettingT_pCollection;                // INISettingCollection instance
extern unsigned char sControlsRemapFile_f[];                 // sControlsRemapFile setting
extern "C" __declspec(thread) int etMemContextS;      // dynamic-initialization guard

void SettingT_InitCollection();                    // initialize the INI settings collection
__int64 atexit_f(__int64);          // register an atexit callback
void destroy_sControlsRemapFile();                    // atexit destructor for the setting

typedef void (*AddSettingFn)(void* collection, void* setting);

__int64 init_sControlsRemapFile()
{
    int savedGuard = etMemContextS;
    etMemContextS = 99;

    SettingT_InitCollection();

    void* collection = (void*)SettingT_pCollection;
    AddSettingFn* vtable = *(AddSettingFn**)collection;
    vtable[1](collection, sControlsRemapFile_f);

    etMemContextS = savedGuard;

    return atexit_f((__int64)destroy_sControlsRemapFile);
}
}   // namespace f4m_142aed280

// @f4 0x142bfd6e0
// `dynamic atexit destructor for 'sControlsRemapFile''
namespace f4m_142bfd6f0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* sControlsRemapFile_f;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "sControlsRemapFile" (the key of the setting at sControlsRemapFile_f)
void DestroyINISetting_sControlsRemapFile()
{
	sControlsRemapFile_f = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&sControlsRemapFile_f));
	Setting_dtor(&sControlsRemapFile_f);
}
}   // namespace f4m_142bfd6f0

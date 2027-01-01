#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <atomic>
#include <stdint.h>
#include "BSFixedString.h"
#include <new>
#include <string.h>
#include "MemoryManager.h"
#include "TESForm.h"
#include "NiPoint3.h"

// @f4 0x1401b2ce0
// BGSLocalizedString::BGSLocalizedString   bgslocalizedstring.cpp:2334
namespace f4m_1401b2cf0 {
extern int DAT_1458d0688;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d0680[];
void BSFixedStringCS_ctor(void*, void*);
void BSFixedStringCS_ctor_2(void*, void*);
void atexit_f(void (*)());
void QEmptyString_2_destroy_empty();

void* BGSLocalizedString_ctor(void* apArg1)
{
    if ((DAT_1458d0688 & 1) == 0)
    {
        DAT_1458d0688 = DAT_1458d0688 | 1;
        BSFixedStringCS_ctor(DAT_1458d0680, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    BSFixedStringCS_ctor_2(apArg1, DAT_1458d0680);
    return apArg1;
}
}   // namespace f4m_1401b2cf0

// @f4 0x1401b2d40
// BGSLocalizedString::BGSLocalizedString   bgslocalizedstring.cpp:2338
namespace f4m_1401b2d50 {
class BSFixedStringCS
{
public:
    void* pData;
    BSFixedStringCS() throw();
    BSFixedStringCS(const char* apString) throw();
    BSFixedStringCS& operator=(const BSFixedStringCS& arhs) throw();
    BSFixedStringCS& operator<<(const char* apString) throw();
};

extern "C" {
void atexit_f(void* arg) throw();
extern const char DAT_142c4bb83[];
extern uint8_t QEmptyString_2_destroy_empty_2;
extern BSFixedStringCS DAT_1458d0680;
extern uint32_t DAT_1458d0688;
extern __declspec(thread) unsigned int etMemContextS;
}

class BGSLocalizedString
{
public:
    BSFixedStringCS StringData;
    BGSLocalizedString(const char* apString) throw();
};

struct ScopedFlag
{
    unsigned int savedFlag;
    ScopedFlag() : savedFlag(etMemContextS) { etMemContextS = 0x61; }
    ~ScopedFlag() { etMemContextS = savedFlag; }
};

// src: PC_PDB_2019 0x1401b2d50
BGSLocalizedString::BGSLocalizedString(const char* apString) : StringData()
{
    ScopedFlag guard;

    if (apString && *apString) {
        StringData << apString;
    } else {
        uint32_t flags = DAT_1458d0688;
        if (!(flags & 1)) {
            DAT_1458d0688 = flags | 1;
            new (&DAT_1458d0680) BSFixedStringCS(DAT_142c4bb83);
            atexit_f(&QEmptyString_2_destroy_empty_2);
        }
        StringData = DAT_1458d0680;
    }
}
}   // namespace f4m_1401b2d50

// @f4 0x1401b2e00
// BGSLocalizedString::QString   bgslocalizedstring.cpp:2353
namespace f4m_1401b2e10 {
namespace detail {
    template <class CharT, bool CaseSensitive> class BSFixedString;
}
typedef detail::BSFixedString<char, true> BSFixedStringCS;
const char* BSFixedStringCS_QString(const BSFixedStringCS& text);

// src: strips the 13-character localization ID when the string starts with "<ID=".
const char* GetTextAfterLocalizationId_1401b2e10(const BSFixedStringCS& text)
{
    const char* data = BSFixedStringCS_QString(text);
    bool hasID = false;
    if (data)
        hasID = strncmp(data, "<ID=", 4) == 0;
    if (hasID)
        data += 13;
    return data;
}
}   // namespace f4m_1401b2e10

// @f4 0x1401b2ea0
// BGSLocalizedString::QLength   bgslocalizedstring.cpp:2372
namespace f4m_1401b2eb0 {
namespace detail {
    template <class CharT, bool CaseSensitive> class BSFixedString;
}
typedef detail::BSFixedString<char, true> BSFixedStringCS;
uint32_t BSFixedStringCS_QLength(const BSFixedStringCS& text);
const char* BSFixedStringCS_QString(const BSFixedStringCS& text);

// src: full-name length callers and the localized string's 13-character ID prefix.
uint32_t GetLocalizedFullNameLength(const BSFixedStringCS& text)
{
    uint32_t length = BSFixedStringCS_QLength(text);
    const char* data = BSFixedStringCS_QString(text);
    bool hasID = false;
    if (data)
        hasID = strncmp(data, "<ID=", 4) == 0;
    if (hasID)
        length -= 13;
    return length;
}
}   // namespace f4m_1401b2eb0

// @f4 0x1401b2f00
// BGSLocalizedString::QEmpty   bgslocalizedstring.cpp:2381
namespace f4m_1401b2f10 {
// src: PC_PDB_2019 0x1401b2f10

// Prefix of a localized-string token: "<ID=".
extern const char pTagPrefixC[];

class BSFixedStringCS
{
public:
    unsigned int QLength() const;
    const char * QString() const;
};

class BGSLocalizedString
{
public:
    bool QEmpty() const;

    BSFixedStringCS StringData;     // 0x00
};

bool BGSLocalizedString::QEmpty() const
{
    unsigned int length = StringData.QLength();
    const char *pString = StringData.QString();

    // A token of the form "<ID=xxxxxxxx>" (13 characters) carries no text.
    bool isTagged = false;
    if (pString)
        isTagged = strncmp(pString, pTagPrefixC, 4) == 0;
    if (isTagged)
        length -= 13;
    return length == 0;
}
}   // namespace f4m_1401b2f10

// @f4 0x1401b2f60
// BGSLocalizedString::GetEquals   bgslocalizedstring.cpp:2387
namespace f4m_1401b2f70 {
// Pooled string handle: equal handles mean equal strings.
struct FixedString
{
    const void* data;

    const char* BSFixedStringCS_QString() const;

    bool operator==(const FixedString& rhs) const { return data == rhs.data; }
};

// Localized strings start with a 13-character "<ID=xxxxxxxx>" prefix.
inline const char* SkipLocalizationId(const FixedString& string)
{
    const char* text = string.BSFixedStringCS_QString();
    bool hasId = false;
    if (text)
        hasId = strncmp(text, "<ID=", 4) == 0;
    if (hasId)
        text += 13;
    return text;
}

// Compares two strings, ignoring any localization id prefix.
bool BGSLocalizedString_GetEquals(const FixedString& lhs, const FixedString& rhs)
{
    bool equal = lhs == rhs;
    if (!equal)
        equal = strcmp(SkipLocalizationId(lhs), SkipLocalizationId(rhs)) == 0;
    return equal;
}
}   // namespace f4m_1401b2f70

// @f4 0x1401b3020
// BGSLocalizedString::GetEquals   bgslocalizedstring.cpp:2397
namespace f4m_1401b3030 {
// src: PC_PDB_2019 0x1401b3030
class BSFixedStringCS {
public:
    const char* QString() const;
    const char* pData;
};
class BGSLocalizedString {
public:
    BSFixedStringCS StringData;
    bool GetEquals(const char* apOtherString) const;
};
bool BGSLocalizedString::GetEquals(const char* apOtherString) const
{
    bool bEqual = false;
    if (apOtherString) {
        const char* pcThis = StringData.QString();
        bool bHasID = false;
        if (pcThis) bHasID = strncmp(pcThis, "<ID=", 4) == 0;
        if (bHasID) pcThis += 13;
        bEqual = strcmp(pcThis, apOtherString) == 0;
    }
    return bEqual;
}
}   // namespace f4m_1401b3030

// @f4 0x1401b30a0
// BGSLocalizedString::LoadChunk   bgslocalizedstring.cpp:2406
namespace f4m_1401b30b0 {
class TESFile {
public:
  char fileState[0x70], filename[260];
  char recordState[0x2b8 - 0x174];
  unsigned actualChunkSize;
  bool GetChunkData(void *, unsigned) throw();
  bool GetChunkData(char *) throw();
};
extern void BSFixedString_ctor(BSFixedString *, const char *) throw();
extern void BSFixedString_dtor(BSFixedString *) throw();
extern const char *BSFixedString_QString(const BSFixedString *) throw();
extern __declspec(thread) unsigned etMemContextS;
class ScopedMemoryContext {
public:
  ScopedMemoryContext(unsigned context) : previous(etMemContextS) {
    etMemContextS = context;
  }
  void Restore() { etMemContextS = previous; }

private:
  unsigned previous;
};
extern void BSCRC32_GenerateCRC(unsigned &, unsigned __int64, unsigned) throw();
static inline unsigned Hash(const BSFixedString &key) {
  unsigned hash;
  BSCRC32_GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key.pData), 0);
  return hash;
}
struct PersistentStringInfo;
template <class T> struct Entry {
  BSStringPool::Entry *key;
  T *value;
  Entry *next;
};
struct NoOpPreviousValueFunctor {};
extern bool BSTScatterTableKernel_SetAt(void *, void *, unsigned, const BSFixedString &,
                          PersistentStringInfo *const &,
                          NoOpPreviousValueFunctor &) throw();
extern void BSTScatterTableBase_Rehash(void *) throw();
template <class T> struct Table {
  unsigned flags, capacity, freeCount, lastFree;
  Entry<T> *sentinel;
  void *allocator;
  Entry<T> *entries;
  __forceinline Entry<T> *Find(const BSFixedString &key, unsigned hash) const {
    Entry<T> *found = 0;
    if (entries) {
      Entry<T> *entry = entries + (hash & (capacity - 1));
      if (entry && entry->next) {
        do {
          if (entry->key == key.pData) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return found;
  }
  __forceinline void SetAt(const BSFixedString &key, T *const &value);
};
template <>
__forceinline void
Table<PersistentStringInfo>::SetAt(const BSFixedString &key,
                                   PersistentStringInfo *const &value) {
  NoOpPreviousValueFunctor prev;
  unsigned hash = Hash(key);
  while (!BSTScatterTableKernel_SetAt(this, entries, hash, key, value, prev))
    BSTScatterTableBase_Rehash(this);
}
extern Table<PersistentStringInfo> DAT_1436d9538;
extern void *DAT_1436d9508;
extern PersistentStringInfo *PersistentStringInfo_ctor(void *, const char *,
                                           void *) throw();
class BSFixedStringCS {
public:
  BSStringPool::Entry *pData;
  static const BSFixedStringCS &QEmptyString() throw();
  BSFixedStringCS &operator=(const BSFixedStringCS &) throw();
  BSFixedStringCS &operator<<(const char *) throw();
};
extern void PersistentStringInfo_ResolveID(PersistentStringInfo *, unsigned,
                          BSFixedStringCS &) throw();
extern bool TESFile_QDelocalized(const TESFile *) throw();
class BGSLocalizedString {
public:
  BSFixedStringCS StringData;
  void LoadChunk(TESFile &arFile);
};

// src: PC_PDB_2019 0x1401b30b0
void BGSLocalizedString::LoadChunk(TESFile &arFile) {
  ScopedMemoryContext context(97);
  if (TESFile_QDelocalized(&arFile)) {
    unsigned uiid;
    arFile.GetChunkData(&uiid, sizeof(uiid));
    if (uiid == 0) {
      StringData = BSFixedStringCS::QEmptyString();
    } else {
      BSFixedString filename;
      BSFixedString_ctor(&filename, arFile.filename);
      PersistentStringInfo *info;
      Entry<PersistentStringInfo> *entry;
      {
        unsigned hash;
        BSCRC32_GenerateCRC(hash, reinterpret_cast<unsigned __int64>(filename.pData),
                      0);
        entry = DAT_1436d9538.Find(filename, hash);
      }
      bool valid = entry != 0;
      if (valid)
        info = entry->value;
      if (!valid || !info) {
        void *storage = MemoryManager::Instance().Allocate(0x38, 0, false);
        PersistentStringInfo *created;
        if (storage) {
          info =
              PersistentStringInfo_ctor(storage, BSFixedString_QString(&filename), DAT_1436d9508);
          created = info;
        } else {
          info = 0;
          created = info;
        }
        DAT_1436d9538.SetAt(filename, created);
      }
      PersistentStringInfo_ResolveID(info, uiid, StringData);
      BSFixedString_dtor(&filename);
    }
  } else if (arFile.actualChunkSize) {
    char tmp[2048];
    if (arFile.actualChunkSize > sizeof(tmp)) {
      MemoryManager::AutoScrapBuffer buf(arFile.actualChunkSize, 8);
      char *text = static_cast<char *>(buf.pPtr);
      arFile.GetChunkData(text);
      StringData << text;
    } else {
      arFile.GetChunkData(tmp);
      StringData << tmp;
    }
  }
  context.Restore();
}
}   // namespace f4m_1401b30b0

// @f4 0x1401b3870
// BGSLocalizedStringIL::QString   bgslocalizedstring.cpp:2991
namespace f4m_1401b3880 {
namespace detail {
    template <class CharT, bool CaseSensitive> class BSFixedString;
}
typedef detail::BSFixedString<char, true> BSFixedStringCS;
const char* BSFixedStringCS_QString(const BSFixedStringCS& text);

// src: strips the 13-character localization ID when the string starts with "<ID=".
const char* GetTextAfterLocalizationId_1401b3880(const BSFixedStringCS& text)
{
    const char* data = BSFixedStringCS_QString(text);
    bool hasID = false;
    if (data)
        hasID = strncmp(data, "<ID=", 4) == 0;
    if (hasID)
        data += 13;
    return data;
}
}   // namespace f4m_1401b3880

// @f4 0x1401b38c0
// BGSLocalizedStringIL::QLength   bgslocalizedstring.cpp:3000
namespace f4m_1401b38d0 {
namespace detail {
    template <class CharT, bool CaseSensitive> class BSFixedString;
}
typedef detail::BSFixedString<char, true> BSFixedStringCS;
uint32_t BSFixedStringCS_QLength(const BSFixedStringCS& text);
const char* BSFixedStringCS_QString(const BSFixedStringCS& text);

// src: stored text length and the localized string's 13-character ID prefix.
uint32_t GetLocalizedTextLength(const BSFixedStringCS& text)
{
    uint32_t length = BSFixedStringCS_QLength(text);
    const char* data = BSFixedStringCS_QString(text);
    bool hasID = false;
    if (data)
        hasID = strncmp(data, "<ID=", 4) == 0;
    if (hasID)
        length -= 13;
    return length;
}
}   // namespace f4m_1401b38d0

// @f4 0x1401b3ba0
// BGSLocalizedStrings::KillSDM   bgslocalizedstring.cpp:2521
namespace f4m_1401b3bb0 {
class MemoryManager;
extern unsigned DAT_1438cce00;
extern char DAT_1438cc980[];
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();
extern void MemoryManager_Deallocate(MemoryManager* self, void* apMem, bool abAlignmentRequired) throw();

static __forceinline void Free(void* p) throw() {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(reinterpret_cast<MemoryManager*>(DAT_1438cc980), p, false);
}

class BSFixedString {
    const char* data;
public:
    ~BSFixedString() throw();
};
class BSFixedStringCS {
    const char* data;
public:
    ~BSFixedStringCS() throw();
};

struct BSTScatterTableDefaultKVStorage {};
template<class K> struct BSTScatterTableDefaultHashPolicy {};
template<class E> struct BSTScatterTableHeapAllocator {};
template<class K, class V, class S> struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* next;
};
template<class K, class V, class S, class H, class A, unsigned N> struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<K, V, S> Entry;
};
template<class Traits> class BSTScatterTableBase {
public:
    typedef typename Traits::Entry Entry;
    unsigned traits, capacity, freeCount, lastFree;
    Entry* sentinel;
    void* allocator;
    Entry* entries;
protected:
    ~BSTScatterTableBase() throw();
};
template<class K, class V> struct HashTraits {
    typedef BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<Entry>, 8> Type;
};
template<class K, class V> class BSTHashMap {
public:
    void* hashPolicy;
    class Table : public BSTScatterTableBase<typename HashTraits<K, V>::Type> {} table;
};

struct LocalizedStringFile {
    static void operator delete(void* p) throw() { Free(p); }
    BSTHashMap<unsigned, BSFixedStringCS> strings;
    BSFixedString fileName;
};
class StringFileTable;
extern void StringFileInfo_dtor(StringFileTable* self) throw();  // StringFileTable::~StringFileTable

template<class V> struct StringMap {
    typedef BSTScatterTableEntry<BSFixedString, V*, BSTScatterTableDefaultKVStorage> Entry;
    unsigned traits, capacity, freeCount, lastFree;
    Entry* sentinel;
    void* allocator;
    Entry* entries;
};
static __forceinline void DeleteValue(LocalizedStringFile* p) throw() { delete p; }
static __forceinline void DeleteValue(StringFileTable* p) throw() {
    if (p) {
        StringFileInfo_dtor(p);
        Free(p);
    }
}
template<class V> static __forceinline void Clear(StringMap<V>& map) throw() {
    if (map.entries) {
        typename StringMap<V>::Entry* entry = map.entries;
        for (unsigned remaining = map.capacity; remaining--; ++entry) {
            if (entry->next) {
                DeleteValue(entry->value);
                entry->next = 0;
                entry->key.~BSFixedString();
            }
        }
    } else {
        map.capacity = 0;
    }
    map.freeCount = map.capacity;
    map.lastFree = map.capacity;
}

extern StringMap<LocalizedStringFile> DAT_1436d9538;
extern StringMap<StringFileTable> DAT_1436d9568;
extern StringMap<StringFileTable> DAT_1436d9598;

namespace BGSLocalizedStrings {
// src: PC_PDB_2019 0x1401b3bb0
void KillSDM() {
    Clear(DAT_1436d9538);
    Clear(DAT_1436d9568);
    Clear(DAT_1436d9598);
}
}
}   // namespace f4m_1401b3bb0

// @f4 0x1401b3da0
// BGSLocalizedStrings::Precache   bgslocalizedstring.cpp:2531
namespace f4m_1401b3db0 {
class TESFile {
public:
    char fileState[0x70], filename[260];
};
class BSFixedString {
public:
    explicit BSFixedString(const char*) throw();
    ~BSFixedString() throw();
    const char* QString() const throw();
    const char* data;
};
extern __declspec(thread) unsigned etMemContextS;
class ScopedMemoryContext {
public:
    ScopedMemoryContext(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = previous; }
private:
    unsigned previous;
};
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char*, unsigned*) throw();
extern void* MemoryManager_Allocate(MemoryManager*, unsigned __int64, unsigned, bool) throw();
static inline void* AllocateStringInfo() {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, 56, 0, false);
}
extern void BSCRC32_GenerateCRC(unsigned&, unsigned __int64, unsigned) throw();
static inline unsigned Hash(const BSFixedString& key) {
    unsigned hash;
    BSCRC32_GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key.data), 0);
    return hash;
}
struct PersistentStringInfo;
struct StringFileInfo;
template<class T> struct Entry {
    const char* key;
    T* value;
    Entry* next;
};
struct NoOpPreviousValueFunctor {};
extern bool BSTScatterTableKernel_SetAt(void*, void*, unsigned, const BSFixedString&, PersistentStringInfo* const&, NoOpPreviousValueFunctor&) throw();
extern bool BSTScatterTableKernel_SetAt_2(void*, void*, unsigned, const BSFixedString&, StringFileInfo* const&, NoOpPreviousValueFunctor&) throw();
extern void BSTScatterTableBase_Rehash(void*) throw();
extern void BSTScatterTableBase_Rehash_2(void*) throw();
template<class T> struct Table {
    unsigned flags, capacity, freeCount, lastFree;
    Entry<T>* sentinel;
    void* allocator;
    Entry<T>* entries;
    __forceinline Entry<T>* Find(const BSFixedString& key) const {
        unsigned hash = Hash(key);
        Entry<T>* found = 0;
        if (entries) {
            Entry<T>* entry = entries + (hash & (capacity - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key == key.data) { found = entry; break; }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }
    __forceinline bool GetAt(const BSFixedString& key, T*& value) const {
        Entry<T>* entry = Find(key);
        bool valid = entry != 0;
        if (valid) value = entry->value;
        return valid;
    }
    __forceinline void SetAt(const BSFixedString& key, T* const& value);
};
template<> __forceinline void Table<PersistentStringInfo>::SetAt(const BSFixedString& key, PersistentStringInfo* const& value) {
    NoOpPreviousValueFunctor prev;
    unsigned hash = Hash(key);
    while (!BSTScatterTableKernel_SetAt(this, entries, hash, key, value, prev))
        BSTScatterTableBase_Rehash(this);
}
template<> __forceinline void Table<StringFileInfo>::SetAt(const BSFixedString& key, StringFileInfo* const& value) {
    NoOpPreviousValueFunctor prev;
    unsigned hash = Hash(key);
    while (!BSTScatterTableKernel_SetAt_2(this, entries, hash, key, value, prev))
        BSTScatterTableBase_Rehash_2(this);
}
extern Table<PersistentStringInfo> DAT_1436d9538;
extern Table<StringFileInfo> DAT_1436d9568, DAT_1436d9598;
extern void *DAT_1436d9508, *DAT_1436d9510, *DAT_1436d9518;
extern bool DAT_1436d95c8, DAT_1436d95e0;
extern PersistentStringInfo* PersistentStringInfo_ctor(void*, const char*, void*) throw();
extern StringFileInfo* StringFileInfo_ctor(void*, const char*, void*, bool) throw();

namespace BGSLocalizedStrings {
// src: PC_PDB_2019 0x1401b3db0
void Precache(const TESFile& arFile) {
    ScopedMemoryContext context(97);
    BSFixedString filename(arFile.filename);
    PersistentStringInfo* ppsi;
    if (!DAT_1436d9538.GetAt(filename, ppsi) || !ppsi) {
        void* mem = AllocateStringInfo();
        DAT_1436d9538.SetAt(filename, mem ? PersistentStringInfo_ctor(mem, filename.QString(), DAT_1436d9508) : 0);
    }
    StringFileInfo* psfi;
    if (!DAT_1436d9568.GetAt(filename, psfi) || !psfi) {
        void* mem = AllocateStringInfo();
        StringFileInfo* info;
        if (mem) {
            bool localized = DAT_1436d95c8;
            info = StringFileInfo_ctor(mem, filename.QString(), DAT_1436d9510, localized);
        } else {
            info = 0;
        }
        DAT_1436d9568.SetAt(filename, info);
    }
    if (!DAT_1436d9598.GetAt(filename, psfi) || !psfi) {
        void* mem = AllocateStringInfo();
        StringFileInfo* info;
        if (mem) {
            bool localized = DAT_1436d95e0;
            info = StringFileInfo_ctor(mem, filename.QString(), DAT_1436d9518, localized);
        } else {
            info = 0;
        }
        DAT_1436d9598.SetAt(filename, info);
    }
}
}
}   // namespace f4m_1401b3db0

// @f4 0x1401b4260
// `anonymous namespace'::ErrorScrapString   bgslocalizedstring.cpp:1291
namespace f4m_1401b4270 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

extern char DAT_1458d4ad8[];
unsigned int BSFixedStringCS_QLength(void*);
unsigned __int64 BSFixedStringCS_QString(void*);
void MemoryManager_AutoScrapBuffer_ctor(Object*, unsigned __int64, unsigned int);
extern "C" __declspec(dllimport) int __cdecl strcpy_s(char*, size_t, const char*);

Object* ErrorScrapString_f(Object* apThis)
{
	unsigned int r0 = BSFixedStringCS_QLength(DAT_1458d4ad8);
	unsigned int v0 = (unsigned int)r0 + 1;
	unsigned __int64 r1 = BSFixedStringCS_QString(DAT_1458d4ad8);
	MemoryManager_AutoScrapBuffer_ctor(apThis, v0, 8);
	unsigned __int64 v1 = apThis->u0;
	apThis->u8 = 0;
	strcpy_s((char*)v1, v0, (const char*)r1);
	return apThis;
}
}   // namespace f4m_1401b4270

// @f4 0x1401b42d0
// `anonymous namespace'::EmptyScrapString   bgslocalizedstring.cpp:1298
namespace f4m_1401b42e0 {
extern "C" void MemoryManager_AutoScrapBuffer_ctor(void* self, int a, int b);
extern "C" __declspec(dllimport) int __stdcall strcpy_s(char* dest, size_t size, const char* src);
extern "C" char DAT_142c4bb83;

struct Cls_1401b42e0 {
    char* str;
    uint64_t unk08;
};

extern "C" Cls_1401b42e0* EmptyScrapString_f(Cls_1401b42e0* self)
{
    MemoryManager_AutoScrapBuffer_ctor(self, 1, 8);
    self->unk08 = 0;
    strcpy_s(self->str, 1, &DAT_142c4bb83);
    return self;
}
}   // namespace f4m_1401b42e0

// @f4 0x1401b45d0
// `anonymous namespace'::GetStringsFilePath   bgslocalizedstring.cpp:1404
namespace f4m_1401b45e0 {
int BSsprintf(char* buffer, size_t size, const char* format, ...);

extern const char* DAT_1436d4b40;
extern const char* DAT_1436d9520;

// Writes "<root>/<name without extension>_<middle><last>" into the buffer, optionally under Data/.
void GetStringsFilePath_f(char* buffer, uint32_t size, const char* fileName, const char* last, const char* middle, bool underData)
{
    char baseName[0x104];
    if (!middle)
        middle = DAT_1436d4b40;
    const char* dot = strrchr(fileName, '.');
    const char* name = fileName;
    if (dot)
    {
        size_t length = dot - fileName;
        strncpy_s(baseName, length + 1, fileName, length);
        baseName[length] = 0;
        name = baseName;
    }
    if (underData)
        BSsprintf(buffer, size, "Data/%s/%s_%s%s", DAT_1436d9520, name, middle, last);
    else
        BSsprintf(buffer, size, "%s/%s_%s%s", DAT_1436d9520, name, middle, last);
}
}   // namespace f4m_1401b45e0

// @f4 0x1401b46a0
// `anonymous namespace'::LoadTextFromTESFile   bgslocalizedstring.cpp:2277
namespace f4m_1401b46b0 {
struct ScrapStringBuffer
{
    char* Buffer;
    uint64_t Offset;
};

struct ScrapAllocation
{
    char* pPtr;
    uint64_t Size;
};

struct TESFile
{
    uint8_t pad[0x2b8];
    uint32_t m_actualChunkSize;
};

extern "C" void MemoryManager_AutoScrapBuffer_ctor_2(char** buffer);
extern "C" void MemoryManager_AutoScrapBuffer_ctor(ScrapAllocation* buffer, uint64_t count, uint64_t alignment);
extern "C" void MemoryManager_AutoScrapBuffer_dtor(ScrapAllocation* buffer);
extern "C" bool TESFile_GetChunkData_2(TESFile* file, char* data);
extern "C" const char DAT_142c4bb83[];
extern "C" errno_t(__cdecl* imp_strcpy_s)(char*, size_t, const char*);

// src: PC_PDB_2019 0x1401b46b0
ScrapStringBuffer LoadTextFromTESFile(TESFile& arFile)
{
    ScrapStringBuffer result;
    unsigned int chunkSize = arFile.m_actualChunkSize;
    ScrapAllocation temp;

    MemoryManager_AutoScrapBuffer_ctor_2(&result.Buffer);
    size_t zero = 0;
    result.Offset = zero;

    if (chunkSize != 0)
    {
        MemoryManager_AutoScrapBuffer_ctor(&temp, chunkSize, zero + 8);
        char* pPtr = temp.pPtr;
        temp.Size = zero;
        temp.pPtr = result.Buffer;
        result.Buffer = pPtr;
        result.Offset = zero;
        MemoryManager_AutoScrapBuffer_dtor(&temp);
        TESFile_GetChunkData_2(&arFile, result.Buffer);
    }
    else
    {
        MemoryManager_AutoScrapBuffer_ctor(&temp, 1, zero + 8);
        temp.Size = zero;
        imp_strcpy_s(temp.pPtr, 1, DAT_142c4bb83);
        char** bufferSlot = &result.Buffer;
        uint64_t* offsetSlot = &result.Offset;
        char* pPtr = temp.pPtr;
        temp.pPtr = *bufferSlot;
        *bufferSlot = pPtr;
        *offsetSlot = temp.Size;
        MemoryManager_AutoScrapBuffer_dtor(&temp);
    }
    return result;
}
}   // namespace f4m_1401b46b0

// @f4 0x1401b5d30
// BGSLocalizedStrings::ScrapStringBuffer::ScrapStringBuffer   bgslocalizedstring.h:222
namespace f4m_1401b5d40 {
// The object holds a heap string buffer and a second word used as a length cache.
struct StringBuffer {
    char* data;
    uint64_t cachedLength;
};

// Reserves storage for a copy of the source text and installs it in the buffer.
// src: reasoned name (string assignment helper with a sentinel empty representation)
void MemoryManager_AutoScrapBuffer_ctor(StringBuffer* self, size_t size, size_t elementSize);

StringBuffer* AssignStringBuffer(StringBuffer* self, size_t size, const char* source)
{
    MemoryManager_AutoScrapBuffer_ctor(self, size, 8);
    self->cachedLength = 0;
    strcpy_s(self->data, size, source);
    return self;
}
}   // namespace f4m_1401b5d40

// @f4 0x1401b65d0
// `anonymous namespace'::StringFileInfo::~StringFileInfo   bgslocalizedstring.cpp:1542
namespace f4m_1401b65e0 {
extern uint8_t DAT_1438cc980[];   // the block allocator
extern int32_t DAT_1438cce00;     // its init state, 2 once ready

void MemoryManager_UpdateInitState(void* allocator, int32_t* state);
void MemoryManager_Deallocate(void* allocator, void* block, int flags);
void BSFixedString_dtor(void* str); // releases a fixed string

// src: reasoned (a shared resource: the reference count lives in the upper 20 bits of the flags)
class SharedResource_1401b65e0
{
public:
    virtual void DeleteThis(uint32_t free); // slot 0 (a deleting destructor)
    virtual void Unk01();
    virtual void OnDetach();            // slot 2

    uint32_t      unk08;
    volatile long flags; // 0x0C
};

// Frees a block back to the shared allocator.
inline void FreeBlock_1401b65e0(void* block)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, block, 0);
}

// src: reasoned
struct Owner_1401b65e0
{
    void StringFileInfo_dtor();

    void*                     block00;  // 0x00
    uint64_t                  unk08;
    void*                     block10;  // 0x10
    uint64_t                  unk18;
    SharedResource_1401b65e0* resource; // 0x20
    uint64_t                  unk28;
    uint8_t                   name[8];  // 0x30
};

// Detaches the resource, frees both blocks and the name, then drops the resource reference.
void Owner_1401b65e0::StringFileInfo_dtor()
{
    SharedResource_1401b65e0* detached = resource;
    if (detached)
    {
        long old;
        do
        {
            old = detached->flags;
        } while (_InterlockedCompareExchange(&detached->flags, old & ~0xE, old) != old);
        detached->OnDetach();
    }
    FreeBlock_1401b65e0(block00);
    FreeBlock_1401b65e0(block10);
    BSFixedString_dtor(name);
    SharedResource_1401b65e0* r = resource;
    if (r)
    {
        long current = r->flags;
        long expected;
        long count;
        do
        {
            expected = current;
            count = expected - 0x1000;
            current = _InterlockedCompareExchange(&r->flags, count, expected);
        } while (current != expected);
        if ((count & 0xFFFFF000) == 0)
        {
            r->DeleteThis(1);
        }
    }
}
}   // namespace f4m_1401b65e0

// @f4 0x1401b6d20
// `anonymous namespace'::ExtractID   bgslocalizedstring.cpp:1346
namespace f4m_1401b6d30 {
extern "C" __declspec(dllimport) int __stdcall strncmp(const char* str1, const char* str2, size_t count);
extern "C" __declspec(dllimport) unsigned long long __stdcall _strtoui64(const char* nptr, char** endptr, int base);

unsigned int ExtractID_f(const char* apString)
{
    unsigned int result = (unsigned int)-1;
    bool same = false;
    if (apString != nullptr)
    {
        same = strncmp(apString, "<ID=", 4) == 0;
    }
    if (same)
    {
        char* pstop = nullptr;
        unsigned long long value = _strtoui64(apString + 4, &pstop, 16);
        if (*pstop != '>')
        {
            result = (unsigned int)-1;
        }
        else
        {
            result = (unsigned int)value;
        }
    }
    return result;
}
}   // namespace f4m_1401b6d30

// @f4 0x1401b70d0
// `anonymous namespace'::StringFileInfo::GetIndexForID   bgslocalizedstring.cpp:1723
namespace f4m_1401b70e0 {
struct SortedEntry {
    uint32_t key;
    uint32_t value;
};

struct SortedArray {
    uint32_t StringFileInfo_GetIndexForID(uint32_t key);

    SortedEntry* data;
    uint32_t size;
};

// Binary search; index of key or -1.
uint32_t SortedArray::StringFileInfo_GetIndexForID(uint32_t key) {
    uint32_t found = 0xffffffff;
    if (size) {
        uint32_t low = 0;
        uint32_t high = size;
        do {
            uint32_t mid = (high + low) >> 1;
            uint32_t current = data[mid].key;
            if (key < current) {
                high = mid;
            } else if (key > current) {
                low = mid + 1;
            } else {
                found = mid;
            }
        } while (low < high && found == 0xffffffff);
    }
    return found;
}
}   // namespace f4m_1401b70e0

// @f4 0x1401b7930
// `anonymous namespace'::PersistentStringInfo::ResolveID   bgslocalizedstring.cpp:1834
namespace f4m_1401b7940 {
extern unsigned char QEmptyString_2_destroy_empty_2[];
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d0680[];
extern unsigned char DAT_1458d0688[];
extern unsigned char DAT_1458d4ad8[];
__declspec(noalias) unsigned char BSTScatterTableBase_GetAtImpl(__int64, void* __restrict);
void BSFixedStringCS_ctor(__int64, __int64);
void BSFixedStringCS_op_assign(__int64, __int64);
void atexit_f(__int64);

void PersistentStringInfo_ResolveID(__int64 a0, int a1, __int64 a2)
{
    __int64 v1002;
    unsigned int v1003;
    unsigned int v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1020;
    __int64 v1034;
    __int64 v1035;
    __int64 v1037;
    __int64 v1038;
    unsigned char v1043;
    __int64 v1052;
    __int64 v1053;
    unsigned char t2;
    v1002 = (__int64)((__int64)(a2));
    if ((unsigned int)(a1) == (unsigned int)0) {
        v1003 = (unsigned int)((int)(*(int*)DAT_1458d0688));
        t2 = (unsigned char)((unsigned char)(v1003) & (unsigned char)1);
        if (t2 == (unsigned char)0) {
            v1004 = (unsigned int)(v1003 | (unsigned int)1);
            v1005 = (__int64)((__int64)DAT_142c4bb83);
            v1006 = (__int64)((__int64)DAT_1458d0680);
            *(int*)DAT_1458d0688 = (int)(v1004);
            BSFixedStringCS_ctor((__int64)(v1006), (__int64)(v1005));
            v1020 = (__int64)((__int64)QEmptyString_2_destroy_empty_2);
            atexit_f((__int64)(v1020));
        }
        v1034 = (__int64)((__int64)DAT_1458d0680);
        v1035 = (__int64)(v1002);
        BSFixedStringCS_op_assign((__int64)(v1035), (__int64)(v1034));
        return;
    }
    v1037 = (__int64)((__int64)&a1);
    v1038 = (__int64)((__int64)(a0) + (__int64)8);
    v1043 = (unsigned char)BSTScatterTableBase_GetAtImpl((__int64)(v1038), (void*)((__int64)(v1037)));
    if (v1043 == (unsigned char)0) {
        v1052 = (__int64)((__int64)DAT_1458d4ad8);
        v1053 = (__int64)(v1002);
        BSFixedStringCS_op_assign((__int64)(v1053), (__int64)(v1052));
        return;
    }
    return;
}
}   // namespace f4m_1401b7940

// @f4 0x1429af290
// `anonymous namespace'::`dynamic initializer for 'DLInfoMap''   bgslocalizedstring.cpp:58
namespace f4m_1429af2a0 {
extern uint8_t destroy_DLInfoMap;
void* atexit_f(void*);

void* init_DLInfoMap(void) {
    return atexit_f(&destroy_DLInfoMap);
}
}   // namespace f4m_1429af2a0

// @f4 0x1429af2a0
// `anonymous namespace'::`dynamic initializer for 'ErrorStringC''   bgslocalizedstring.cpp:48
namespace f4m_1429af2b0 {
struct BSFixedString;
extern BSFixedString DAT_1458d4ad8;
void BSFixedStringCS_ctor(BSFixedString* string, const char* text);
void destroy_ErrorStringC();
int atexit_f(void (*function)());

// Builds the global "LOOKUP FAILED!" string and schedules its release.  src: STRING "LOOKUP FAILED!"
int init_ErrorStringC()
{
    BSFixedStringCS_ctor(&DAT_1458d4ad8, "LOOKUP FAILED!");
    return atexit_f(destroy_ErrorStringC);
}
}   // namespace f4m_1429af2b0

// @f4 0x1429af2d0
// `anonymous namespace'::`dynamic initializer for 'ILInfoMap''   bgslocalizedstring.cpp:59
namespace f4m_1429af2e0 {
extern uint8_t destroy_ILInfoMap;
void* atexit_f(void*);

void* init_ILInfoMap(void) {
    return atexit_f(&destroy_ILInfoMap);
}
}   // namespace f4m_1429af2e0

// @f4 0x1429af2e0
// `anonymous namespace'::`dynamic initializer for 'PLInfoMap''   bgslocalizedstring.cpp:57
namespace f4m_1429af2f0 {
extern uint8_t destroy_PLInfoMap;
void* atexit_f(void*);

void* init_PLInfoMap(void) {
    return atexit_f(&destroy_PLInfoMap);
}
}   // namespace f4m_1429af2f0

// @f4 0x142b59820
// `anonymous namespace'::`dynamic atexit destructor for 'DLInfoMap''
namespace f4m_142b59830 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436d9568;
void BSTScatterTableBase_dtor_3(void *object);

void destroy_DLInfoMap_2() { BSTScatterTableBase_dtor_3(&DAT_1436d9568); }
}   // namespace f4m_142b59830

// @f4 0x142b59830
// `anonymous namespace'::`dynamic atexit destructor for 'ErrorStringC''
namespace f4m_142b59840 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d4ad8;
void BSFixedStringCS_dtor(void *object);

void destroy_ErrorStringC() { BSFixedStringCS_dtor(&DAT_1458d4ad8); }
}   // namespace f4m_142b59840

// @f4 0x142b59840
// `anonymous namespace'::`dynamic atexit destructor for 'ILInfoMap''
namespace f4m_142b59850 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436d9598;
void BSTScatterTableBase_dtor_3(void *object);

void destroy_ILInfoMap_2() { BSTScatterTableBase_dtor_3(&DAT_1436d9598); }
}   // namespace f4m_142b59850

// @f4 0x142b59850
// `anonymous namespace'::`dynamic atexit destructor for 'PLInfoMap''
namespace f4m_142b59860 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436d9538;
void BSTScatterTableBase_dtor_2(void *object);

void destroy_PLInfoMap_2() { BSTScatterTableBase_dtor_2(&DAT_1436d9538); }
}   // namespace f4m_142b59860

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

// @f4 0x1401b2e50
// BGSLocalizedString::SetString   bgslocalizedstring.cpp:2365
namespace f4m_1401b2e60 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

void UpdateTaggedString(void* a, void* b);

void BGSLocalizedString_SetString(void* a, void* b)
{
    uint32_t saved = etMemContextS;
    etMemContextS = 0x61;
    UpdateTaggedString(a, b);
    etMemContextS = saved;
}
}   // namespace f4m_1401b2e60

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

// @f4 0x1401b3360
// BGSLocalizedStringDL::BGSLocalizedStringDL   bgslocalizedstring.cpp:2770
namespace f4m_1401b3370 {
struct Integer {
    int value;
};

Integer* BGSLocalizedStringDL_ctor(Integer* integer)
{
    integer->value = 0;
    return integer;
}
}   // namespace f4m_1401b3370

// @f4 0x1401b3370
// BGSLocalizedStringDL::LoadChunk   bgslocalizedstring.cpp:2778
namespace f4m_1401b3380 {
extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct Stream;

bool TESFile_QDelocalized(Stream* stream);
void TESFile_GetChunkData(Stream* stream, void* value, uint32_t size);

void BGSLocalizedStringDL_LoadChunk(void* value, Stream* stream)
{
    ContextSave context(0x61);
    if (TESFile_QDelocalized(stream))
        TESFile_GetChunkData(stream, value, 4);
    context.Restore();
}
}   // namespace f4m_1401b3380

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

// @f4 0x1401b3b90
// BGSLocalizedStrings::InitSDM   bgslocalizedstring.cpp:2512
namespace f4m_1401b3ba0 {
extern unsigned char DAT_1458d4ad0;

void BGSLocalizedStrings_InitSDM()
{
    DAT_1458d4ad0 = 0;
}
}   // namespace f4m_1401b3ba0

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

// @f4 0x1401b47b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,`anonymous namespace'::PersistentStringInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableH   bstscattertable.h:342
namespace f4m_1401b47c0 {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool BSTScatterTableKernel_GetAt(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace f4m_1401b47c0

// @f4 0x1401b4820
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,`anonymous namespace'::StringFileInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAll   bstscattertable.h:342
namespace f4m_1401b4830 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_2(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_2(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_1401b4830

// @f4 0x1401b4890
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSFixedStringCS,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:342
namespace f4m_1401b48a0 {
struct HashEntry
{
    uint32_t key;
    uint8_t unknown004[0x4];
    uint8_t unknown008[0x8];
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint8_t unknown008[0x8];
    HashEntry* endEntry;
};

void BSFixedStringCS_op_assign(void* context, void* value);

bool BSTScatterTableKernel_GetAt_3(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, void* context)
{
    HashEntry* found = NULL;
    if (entries != NULL)
    {
        uint32_t index = (table->capacity - 1) & hash;
        HashEntry* entry = &entries[index];
        if (entry != NULL && entry->next != NULL)
        {
            uint32_t wanted = *key;
            HashEntry* current = entry;
            do
            {
                if (current->key == wanted)
                {
                    found = current;
                    break;
                }
                current = current->next;
            } while (current != NULL && current != table->endEntry);
        }
    }

    bool result = (found != NULL);
    if (result)
        BSFixedStringCS_op_assign(context, &found->unknown008);
    return result;
}
}   // namespace f4m_1401b48a0

// @f4 0x1401b4900
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSFixedStringCS,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:962
namespace f4m_1401b4910 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

struct HashMapValue_1401b4910 {
    uint64_t data;
};

void BSFixedStringCS_dtor(HashMapValue_1401b4910* value);

struct HashMapEntry_1401b4910 {
    uint64_t key;
    HashMapValue_1401b4910 value;
    HashMapEntry_1401b4910* next;
};

struct HashMap_1401b4910 {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    uint64_t unk10;
    HashMapEntry_1401b4910* sentinel;
    HashMapEntry_1401b4910* entries;
};

typedef void (*HashMapEntryVisitor)(HashMapEntry_1401b4910* entry, HashMapValue_1401b4910* value);

void BSTScatterTableBase_KillTable(HashMap_1401b4910* map, HashMapEntryVisitor visitor, bool freeEntries)
{
    HashMapEntry_1401b4910* entries = map->entries;
    if (entries) {
        uint32_t count = map->capacity;
        while (count != 0) {
            --count;
            if (entries->next) {
                visitor(entries, &entries->value);
                entries->next = 0;
                BSFixedStringCS_dtor(&entries->value);
            }
            ++entries;
        }
        if (freeEntries) {
            HashMapEntry_1401b4910* block = map->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(block, false);
            map->capacity = 0;
            map->entries = 0;
        }
    } else {
        map->capacity = 0;
    }
    map->freeCount = map->capacity;
    map->freeOffset = map->capacity;
}
}   // namespace f4m_1401b4910

// @f4 0x1401b49e0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,`anonymous namespace'::PersistentStringInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHea   bstscattertable.h:962
namespace f4m_1401b49f0 {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void BSFixedString_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_2(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSFixedString_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_1401b49f0

// @f4 0x1401b4aa0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,`anonymous namespace'::StringFileInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAlloc   bstscattertable.h:962
namespace f4m_1401b4ab0 {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void BSFixedString_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_3(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSFixedString_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_1401b4ab0

// @f4 0x1401b4b60
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,`anonymous namespace'::PersistentStringInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHea   bstscattertable.h:962
namespace f4m_1401b4b70 {
struct RefSlot;
struct HouseRefEntry;
struct HouseRefObject;

void BSTScatterTableBase_dtor(void*);
void MemoryManager_Deallocate(uint64_t*, void*, int);
void MemoryManager_UpdateInitState(uint64_t*, int*);
void BSFixedString_dtor(RefSlot*);

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

struct HouseRefTable {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    HouseRefEntry* entries;
};

struct HouseRefEntry {
    void* slot;
    HouseRefObject* object;
    int64_t unk10;
};

struct HouseRefObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

int BSTScatterTableBase_KillTable_4(HouseRefTable* self, void* unused, bool freeAll)
{
    HouseRefEntry* entry = self->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = self->count;
        while (remaining--)
        {
            if (entry->unk10 != 0)
            {
                HouseRefObject* object = entry->object;
                if (object != nullptr)
                {
                    BSFixedString_dtor((RefSlot*)&object->unk30);
                    BSTScatterTableBase_dtor(&object->unk08);
                    if (DAT_1438cce00 != 2)
                    {
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    }
                    MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
                }
                entry->unk10 = 0;
                BSFixedString_dtor((RefSlot*)&entry->slot);
            }
            ++entry;
        }
        if (freeAll)
        {
            HouseRefEntry* released = self->entries;
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, released, 0);
            self->count = 0;
            self->entries = nullptr;
        }
    }
    else
    {
        self->count = 0;
    }
    self->unk08 = self->count;
    self->unk0c = self->count;
    return self->count;
}
}   // namespace f4m_1401b4b70

// @f4 0x1401b4c70
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,`anonymous namespace'::StringFileInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAlloc   bstscattertable.h:962
namespace f4m_1401b4c80 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

class BSFixedString
{
public:
    ~BSFixedString();

    void* data;
};

struct EntryData;
void StringFileInfo_dtor(EntryData* a_data);

inline void HeapFree(void* a_ptr)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    DAT_1438cc980.Deallocate(a_ptr, false);
}

// A named slot; the slot is in use while unk10 is set.
struct Entry
{
    BSFixedString name;
    EntryData* data;
    uint64_t unk10;
};

struct EntryTable
{
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0C;
    uint64_t unk10;
    uint64_t unk18;
    Entry* entries;
};

void BSTScatterTableBase_KillTable_5(EntryTable* a_this, void* a_unused, bool a_freeMemory)
{
    Entry* entry = a_this->entries;
    if (entry) {
        for (uint32_t remaining = a_this->count; remaining; ) {
            --remaining;
            if (entry->unk10) {
                EntryData* data = entry->data;
                if (data) {
                    StringFileInfo_dtor(data);
                    HeapFree(data);
                }
                entry->unk10 = 0;
                entry->name.~BSFixedString();
            }
            ++entry;
        }
        if (a_freeMemory) {
            HeapFree(a_this->entries);
            a_this->count = 0;
            a_this->entries = 0;
        }
    } else {
        a_this->count = 0;
    }
    a_this->unk08 = a_this->count;
    a_this->unk0C = a_this->count;
}
}   // namespace f4m_1401b4c80

// @f4 0x1401b4d70
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSFixedStringCS,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:438
namespace f4m_1401b4d80 {
struct FixedStr_1401b4d80 { void* pData; };
extern "C" {
void BSFixedStringCS_ctor_2(FixedStr_1401b4d80* dst, const FixedStr_1401b4d80* src);
void BSFixedStringCS_op_assign(FixedStr_1401b4d80* dst, const FixedStr_1401b4d80* src);
}

struct ScatterEntry_1401b4d80;
extern "C" void BSTScatterTableKernel_ConstructEntry(ScatterEntry_1401b4d80* dst, ScatterEntry_1401b4d80* next, const uint32_t* key, const FixedStr_1401b4d80* value);

struct ScatterEntry_1401b4d80 {
    uint32_t key;
    FixedStr_1401b4d80 value;
    ScatterEntry_1401b4d80* next;
    __forceinline ScatterEntry_1401b4d80(ScatterEntry_1401b4d80* nextEntry, const uint32_t& newKey, const FixedStr_1401b4d80& newValue) {
        key = newKey;
        BSFixedStringCS_ctor_2(&value, &newValue);
        next = nextEntry;
    }
};

struct ScatterTable_1401b4d80;
extern ScatterEntry_1401b4d80* BSTScatterTableKernel_GetNewEntry(ScatterTable_1401b4d80* table, ScatterEntry_1401b4d80* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_1401b4d80 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1401b4d80* sentinel;
    bool SetAt(ScatterEntry_1401b4d80* entries, uint32_t hash, const uint32_t* key, const FixedStr_1401b4d80* value);
};

// src: PC_PDB_2019 0x1401b4d80
bool ScatterTable_1401b4d80::SetAt(ScatterEntry_1401b4d80* entries, uint32_t hash, const uint32_t* key, const FixedStr_1401b4d80* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1401b4d80* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1401b4d80(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1401b4d80* cur = entry;
            do {
                if (cur->key == *key) {
                    BSFixedStringCS_op_assign(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1401b4d80* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry_1401b4d80* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1401b4d80), entry, sizeof(ScatterEntry_1401b4d80));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1401b4d80

// @f4 0x1401b4ee0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,`anonymous namespace'::PersistentStringInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableH   bstscattertable.h:438
namespace f4m_1401b4ef0 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_1401b4ef0
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_1401b4ef0* m_next;     // 10

	ScatterEntry_1401b4ef0(const BSFixedString& a_key, void* const& a_value, ScatterEntry_1401b4ef0* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_2(ScatterEntry_1401b4ef0* a_entry, ScatterEntry_1401b4ef0* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_1401b4ef0
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_1401b4ef0* m_eolPtr;   // 10

	ScatterEntry_1401b4ef0* BSTScatterTableKernel_GetNewEntry_2(ScatterEntry_1401b4ef0* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_1401b4ef0* Find(ScatterEntry_1401b4ef0* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_1401b4ef0* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt(ScatterEntry_1401b4ef0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_1401b4ef0::BSTScatterTableKernel_SetAt(ScatterEntry_1401b4ef0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_1401b4ef0* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_1401b4ef0(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_1401b4ef0* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_1401b4ef0* freeEntry = BSTScatterTableKernel_GetNewEntry_2(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_1401b4ef0* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_2(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_1401b4ef0* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_1401b4ef0), entry, sizeof(ScatterEntry_1401b4ef0));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_2(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_1401b4ef0

// @f4 0x1401b5050
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,`anonymous namespace'::StringFileInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAll   bstscattertable.h:438
namespace f4m_1401b5060 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_1401b5060
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_1401b5060* m_next;     // 10

	ScatterEntry_1401b5060(const BSFixedString& a_key, void* const& a_value, ScatterEntry_1401b5060* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_3(ScatterEntry_1401b5060* a_entry, ScatterEntry_1401b5060* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_1401b5060
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_1401b5060* m_eolPtr;   // 10

	ScatterEntry_1401b5060* BSTScatterTableKernel_GetNewEntry_3(ScatterEntry_1401b5060* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_1401b5060* Find(ScatterEntry_1401b5060* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_1401b5060* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_2(ScatterEntry_1401b5060* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_1401b5060::BSTScatterTableKernel_SetAt_2(ScatterEntry_1401b5060* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_1401b5060* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_1401b5060(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_1401b5060* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_1401b5060* freeEntry = BSTScatterTableKernel_GetNewEntry_3(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_1401b5060* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_3(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_1401b5060* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_1401b5060), entry, sizeof(ScatterEntry_1401b5060));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_3(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_1401b5060

// @f4 0x1401b51c0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSFixedStringCS,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:1058
namespace f4m_1401b51d0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_3(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_3(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_3(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_3(object);
}
}   // namespace f4m_1401b51d0

// @f4 0x1401b5250
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,`anonymous namespace'::PersistentStringInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHea   bstscattertable.h:1058
namespace f4m_1401b5260 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_1401b5260

// @f4 0x1401b52e0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,`anonymous namespace'::StringFileInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAlloc   bstscattertable.h:1058
namespace f4m_1401b52f0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_2(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_3(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_2(table);
    }
}
}   // namespace f4m_1401b52f0

// @f4 0x1401b5560
// BSTScatterTableDefaultKVStorage<unsigned int,BSFixedStringCS>::BSTScatterTableDefaultKVStorage<unsigned int,BSFixedStringCS>   bstscattertable.h:1611
namespace f4m_1401b5570 {
// The head of a record: a 32-bit value followed by an embedded container
// starting at offset 8.
struct RecordHead
{
    int value;
    int unk04;
};

void BSFixedStringCS_ctor_2(void* container, void* other);

// src: reasoned name (stores the incoming value, initialises the embedded
// container and returns the record).
RecordHead* BSTScatterTableDefaultKVStorage_ctor(RecordHead* self, const int* value, void* other)
{
    self->value = *value;
    BSFixedStringCS_ctor_2((unsigned char*)self + 8, other);
    return self;
}
}   // namespace f4m_1401b5570

// @f4 0x1401b5590
// BSTScatterTableDefaultKVStorage<BSFixedString,`anonymous namespace'::PersistentStringInfo *>::BSTScatterTableDefaultKVStorage<BSFixedString,`anonymous namespace'::PersistentStringInfo *>   bstscattertable.h:1611
namespace f4m_1401b55a0 {
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor_2(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor_2(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_1401b55a0

// @f4 0x1401b55c0
// BSTScatterTableDefaultKVStorage<BSFixedString,`anonymous namespace'::StringFileInfo *>::BSTScatterTableDefaultKVStorage<BSFixedString,`anonymous namespace'::StringFileInfo *>   bstscattertable.h:1611
namespace f4m_1401b55d0 {
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor_3(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor_2(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_1401b55d0

// @f4 0x1401b55f0
// BSTScatterTableEntry<unsigned int,BSFixedStringCS,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<unsigned int,BSFixedStringCS,BSTScatterTableDefaultKVStorage>   bstscattertable.h:70
namespace f4m_1401b5600 {
struct Arg2;
struct Object;

struct Arg2
{
	unsigned int u0;
};

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	Member8_Object k8;
	unsigned __int64 u10;
};

void BSFixedStringCS_ctor_2(void*, unsigned __int64);

Object* BSTScatterTableEntry_ctor(Object* apThis, unsigned __int64 auiArg1, Arg2* apArg2, unsigned __int64 auiArg3)
{
	apThis->u0 = apArg2->u0;
	BSFixedStringCS_ctor_2(&apThis->k8, auiArg3);
	apThis->u10 = auiArg1;
	return apThis;
}
}   // namespace f4m_1401b5600

// @f4 0x1401b5630
// BSTScatterTableEntry<BSFixedString,`anonymous namespace'::PersistentStringInfo *,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,`anonymous namespace'::PersistentStringInfo *,BSTS   bstscattertable.h:70
namespace f4m_1401b5640 {
extern "C" {
void BSFixedString_ctor_2(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_2(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_2(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor_2(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_1401b5640

// @f4 0x1401b5670
// BSTScatterTableEntry<BSFixedString,`anonymous namespace'::StringFileInfo *,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,`anonymous namespace'::StringFileInfo *,BSTScatterTableD   bstscattertable.h:70
namespace f4m_1401b5680 {
extern "C" {
void BSFixedString_ctor_2(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_3(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_3(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor_2(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_1401b5680

// @f4 0x1401b5ce0
// BGSLocalizedStrings::ScrapStringBuffer::ScrapStringBuffer   bgslocalizedstring.h:207
namespace f4m_1401b5cf0 {
void MemoryManager_AutoScrapBuffer_ctor_2(void*);

void* BGSLocalizedStrings_ScrapStringBuffer_ctor(void* apArg1)
{
    MemoryManager_AutoScrapBuffer_ctor_2(apArg1);
    *reinterpret_cast<uintptr_t*>(reinterpret_cast<uint8_t*>(apArg1) + 8) = 0;
    return apArg1;
}
}   // namespace f4m_1401b5cf0

// @f4 0x1401b5d00
// BGSLocalizedStrings::ScrapStringBuffer::ScrapStringBuffer   bgslocalizedstring.h:214
namespace f4m_1401b5d10 {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
};

void MemoryManager_AutoScrapBuffer_ctor(Object*, unsigned __int64, unsigned int);

Object* BGSLocalizedStrings_ScrapStringBuffer_ctor_2(Object* apThis, unsigned __int64 auiArg1)
{
	MemoryManager_AutoScrapBuffer_ctor(apThis, auiArg1, 8);
	apThis->u8 = 0;
	return apThis;
}
}   // namespace f4m_1401b5d10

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

// @f4 0x1401b6260
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSFixedStringCS,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:1024
namespace f4m_1401b6270 {
struct PoolEntry2;
struct PoolTable2;

void BSTScatterTableKernel_NoOpFunctor(void*, void*);
void BSFixedStringCS_dtor(void*);
void MemoryManager_Deallocate(uint64_t*, void*, int);
void MemoryManager_UpdateInitState(uint64_t*, int*);

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

struct PoolTable2
{
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    PoolEntry2* entries;
};

struct PoolEntry2
{
    uint64_t unk00;
    uint64_t unk08;
    int64_t unk10;
};

void BSTScatterTableBase_dtor(void* tablePtr)
{
    PoolTable2* table = (PoolTable2*)tablePtr;
    PoolEntry2* entry = table->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = table->count;
        if (remaining != 0)
        {
            do
            {
                --remaining;
                if (entry->unk10 != 0)
                {
                    BSTScatterTableKernel_NoOpFunctor(entry, &entry->unk08);
                    entry->unk10 = 0;
                    BSFixedStringCS_dtor(&entry->unk08);
                }
                ++entry;
            } while (remaining != 0);
        }
        PoolEntry2* released = table->entries;
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, released, 0);
        table->count = 0;
        table->unk08 = 0;
        table->entries = nullptr;
        table->unk0c = 0;
    }
    else
    {
        table->count = 0;
        table->unk08 = 0;
        table->unk0c = 0;
    }
}
}   // namespace f4m_1401b6270

// @f4 0x1401b6340
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,`anonymous namespace'::PersistentStringInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHea   bstscattertable.h:1024
namespace f4m_1401b6350 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_2(TableEntry* entry, void** value);
void BSFixedString_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool DAT_1438cc980;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int DAT_1438cce00;

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_2(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_2(entry, &entry->value);
                entry->next = NULL;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_1401b6350

// @f4 0x1401b6410
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,`anonymous namespace'::StringFileInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAlloc   bstscattertable.h:1024
namespace f4m_1401b6420 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_3(TableEntry* entry, void** value);
void BSFixedString_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool DAT_1438cc980;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int DAT_1438cce00;

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_3(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_3(entry, &entry->value);
                entry->next = NULL;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_1401b6420

// @f4 0x1401b65b0
// `anonymous namespace'::PersistentStringInfo::~PersistentStringInfo
namespace f4m_1401b65c0 {
// src: reasoned name
struct First {
    char unknown000[1];
};

struct Second {
    char unknown000[1];
};

// An object with members at +0x8 and +0x30.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    First first;
    char unknown009[0x27];
    Second second;

    void PersistentStringInfo_dtor();
};

void BSFixedString_dtor(Second* second);
void BSTScatterTableBase_dtor(First* first);

// Tears the members down, last first.
void Owner::PersistentStringInfo_dtor()
{
    BSFixedString_dtor(&second);
    BSTScatterTableBase_dtor(&first);
}
}   // namespace f4m_1401b65c0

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

// @f4 0x1401b66c0
// BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_1401b66d0 {
struct RefCounted
{
    virtual void unknown000(int value);
    uint8_t unknown008[4];
    long refCount;
};

struct Holder
{
    RefCounted* refCounted;
};

Holder* BSTSmartPointer_op_assign(Holder* holder, RefCounted* refCounted)
{
    RefCounted* previous = holder->refCounted;
    if (refCounted != previous)
    {
        if (refCounted != NULL)
        {
            long value = refCounted->refCount;
            long comparand;
            long newRef;
            long result;
            do
            {
                comparand = value;
                newRef = comparand + 0x1000;
                result = _InterlockedCompareExchange(&refCounted->refCount, newRef, comparand);
                value = result;
            } while (result != comparand);
        }
        holder->refCounted = refCounted;
        if (previous != NULL)
        {
            long value = previous->refCount;
            long comparand;
            long newRef;
            long result;
            do
            {
                comparand = value;
                newRef = comparand - 0x1000;
                result = _InterlockedCompareExchange(&previous->refCount, newRef, comparand);
                value = result;
            } while (result != comparand);
            if ((newRef & 0xfffff000) == 0)
                previous->unknown000(1);
        }
    }
    return holder;
}
}   // namespace f4m_1401b66d0

// @f4 0x1401b6790
// BSContainer::HashMapDeleter<BSFixedString,`anonymous namespace'::PersistentStringInfo *>::operator()   bsthashmaputils.h:36
namespace f4m_1401b67a0 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSTScatterTableBase_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

extern "C" uint32_t BSContainer_HashMapDeleter_op_call(void* a, void* b, uint8_t* obj)
{
    if (obj != nullptr) {
        BSFixedString_dtor(obj + 0x30);
        BSTScatterTableBase_dtor(obj + 8);
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, obj, false);
    }
    return 1;
}
}   // namespace f4m_1401b67a0

// @f4 0x1401b67f0
// BSContainer::HashMapDeleter<BSFixedString,`anonymous namespace'::StringFileInfo *>::operator()   bsthashmaputils.h:36
namespace f4m_1401b6800 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void StringFileInfo_dtor(void*, void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

int BSContainer_HashMapDeleter_op_call_2(void* apArg1, void* apArg2, void* apArg3)
{
    if (apArg3 != 0)
    {
        StringFileInfo_dtor(apArg3, apArg2, apArg3);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg3, 0);
    }
    return 1;
}
}   // namespace f4m_1401b6800

// @f4 0x1401b6840
// BSTScatterTableEntry<unsigned int,BSFixedStringCS,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1401b6850 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedStringCS_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedStringCS_dtor((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_1401b6850

// @f4 0x1401b68b0
// BSTScatterTableEntry<BSFixedString,`anonymous namespace'::PersistentStringInfo *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1401b68c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace f4m_1401b68c0

// @f4 0x1401b6910
// BSTScatterTableEntry<BSFixedString,`anonymous namespace'::StringFileInfo *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1401b6920 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace f4m_1401b6920

// @f4 0x1401b6970
// `anonymous namespace'::PersistentStringInfo::`scalar deleting destructor'
namespace f4m_1401b6980 {
// The object being destroyed.
struct Self
{
    unsigned char pad[0x30];
    unsigned char name[8];    // 0x30
};

extern "C" MemoryManager DAT_1438cc980;
extern "C" int32_t DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
extern "C" void BSFixedString_dtor(void* string);
extern "C" void BSTScatterTableBase_dtor(void* field);

// Destroys the members and, when deleting is set, frees the object.
extern "C" void* PersistentStringInfo_scalar_deleting_destructor(Self* self, uint32_t deleting)
{
    BSFixedString_dtor((char*)self + 0x30);
    BSTScatterTableBase_dtor((char*)self + 8);

    if ((deleting & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(self, false);
    }
    return self;
}
}   // namespace f4m_1401b6980

// @f4 0x1401b69e0
// `anonymous namespace'::StringFileInfo::`scalar deleting destructor'
namespace f4m_1401b69f0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void StringFileInfo_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* StringFileInfo_scalar_deleting_destructor(void* object, uint32_t flags)
{
    StringFileInfo_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1401b69f0

// @f4 0x1401b6a40
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSFixedStringCS,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1401b6a50 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, BSFixedStringCS>: one slot of the hash table.
struct UintBSFixedStringCSEntry {
    uint32_t key;
    void* value;
    UintBSFixedStringCSEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, BSFixedStringCS>>
struct UintBSFixedStringCSEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintBSFixedStringCSEntryAllocator::BSTScatterTableHeapAllocator_Allocate(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(UintBSFixedStringCSEntry), 0, false);
}
}   // namespace f4m_1401b6a50

// @f4 0x1401b6a90
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,`anonymous namespace'::PersistentStringInfo *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1401b6aa0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BSFixedString, `anonymous_namespace'::PersistentStringInfo*>: one slot of the hash table.
struct BSFixedStringAnonymous_namespace_PersistentStringInfoEntry {
    void* key;
    void* value;
    BSFixedStringAnonymous_namespace_PersistentStringInfoEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, `anonymous_namespace'::PersistentStringInfo*>>
struct BSFixedStringAnonymous_namespace_PersistentStringInfoEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_2(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSFixedStringAnonymous_namespace_PersistentStringInfoEntryAllocator::BSTScatterTableHeapAllocator_Allocate_2(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(BSFixedStringAnonymous_namespace_PersistentStringInfoEntry), 0, false);
}
}   // namespace f4m_1401b6aa0

// @f4 0x1401b6ae0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,`anonymous namespace'::StringFileInfo *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1401b6af0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BSFixedString, `anonymous_namespace'::StringFileInfo*>: one slot of the hash table.
struct BSFixedStringAnonymous_namespace_StringFileInfoEntry {
    void* key;
    void* value;
    BSFixedStringAnonymous_namespace_StringFileInfoEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, `anonymous_namespace'::StringFileInfo*>>
struct BSFixedStringAnonymous_namespace_StringFileInfoEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_3(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSFixedStringAnonymous_namespace_StringFileInfoEntryAllocator::BSTScatterTableHeapAllocator_Allocate_3(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(BSFixedStringAnonymous_namespace_StringFileInfoEntry), 0, false);
}
}   // namespace f4m_1401b6af0

// @f4 0x1401b6b40
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSFixedStringCS,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:209
namespace f4m_1401b6b50 {
extern "C" void BSFixedStringCS_ctor_2(void* self, void* src);

extern "C" void BSTScatterTableKernel_ConstructEntry(void* self, void* a2, uint32_t* a3, void* a4)
{
    if (self == nullptr) {
        return;
    }
    uint32_t value = *a3;
    *(uint32_t*)self = value;
    BSFixedStringCS_ctor_2(reinterpret_cast<uint8_t*>(self) + 8, a4);
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x10) = a2;
}
}   // namespace f4m_1401b6b50

// @f4 0x1401b6b80
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,`anonymous namespace'::PersistentStringInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableH   bstscattertable.h:209
namespace f4m_1401b6b90 {
struct FixedString
{
    const char* data;

    FixedString* BSFixedString_ctor_2(const FixedString& source);
};

struct Entry
{
    FixedString key;
    void* value;
    Entry* next;
};

void BSTScatterTableKernel_ConstructEntry_2(Entry* entry, Entry* next, const FixedString& key, void* const& value)
{
    if (entry)
    {
        entry->key.BSFixedString_ctor_2(key);
        entry->value = value;
        entry->next = next;
    }
}
}   // namespace f4m_1401b6b90

// @f4 0x1401b6bd0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,`anonymous namespace'::StringFileInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAll   bstscattertable.h:209
namespace f4m_1401b6be0 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void BSFixedString_ctor_2(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry_3(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    BSFixedString_ctor_2(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_1401b6be0

// @f4 0x1401b6c20
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSFixedStringCS,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1401b6c30 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1401b6c30

// @f4 0x1401b6c60
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,`anonymous namespace'::PersistentStringInfo *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1401b6c70 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1401b6c70

// @f4 0x1401b6ca0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,`anonymous namespace'::StringFileInfo *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1401b6cb0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_3(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1401b6cb0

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

// @f4 0x1401b6dd0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSFixedStringCS,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:301
namespace f4m_1401b6de0 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_4(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_4(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1401b6de0

// @f4 0x1401b6e30
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,`anonymous namespace'::PersistentStringInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableH   bstscattertable.h:301
namespace f4m_1401b6e40 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_5(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_5(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1401b6e40

// @f4 0x1401b6e90
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,`anonymous namespace'::StringFileInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAll   bstscattertable.h:301
namespace f4m_1401b6ea0 {
struct FixedString
{
    const char* text;
};

struct Entry
{
    FixedString key;
    void* value;
    Entry* next;
};

struct EntryTable
{
    uint32_t count;
    uint32_t capacity;
    Entry* entries;
    Entry* end;

    Entry* BSTScatterTableKernel_GetAt_6(Entry* buckets, uint32_t hash, const FixedString& key) const;
};

Entry* EntryTable::BSTScatterTableKernel_GetAt_6(Entry* buckets, uint32_t hash, const FixedString& key) const
{
    Entry* found = 0;
    if (buckets)
    {
        Entry* entry = buckets + (size_t(capacity - 1) & size_t(hash));
        if (entry && entry->next)
        {
            do
            {
                if (entry->key.text == key.text)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != end);
        }
    }
    return found;
}
}   // namespace f4m_1401b6ea0

// @f4 0x1401b6ef0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSFixedStringCS,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:1133
namespace f4m_1401b6f00 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);
extern void BSFixedStringCS_op_assign(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool BSTScatterTableBase_GetAtImpl(HashTable* table, const uint32_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        BSFixedStringCS_op_assign(destination, &found->value);
    }
    return present;
}
}   // namespace f4m_1401b6f00

// @f4 0x1401b6f90
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,`anonymous namespace'::PersistentStringInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHea   bstscattertable.h:1133
namespace f4m_1401b6fa0 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_1401b6fa0
{
    uint64_t key;
    uint64_t value;
    HashEntry_1401b6fa0* next;
};

struct HashMap_1401b6fa0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_1401b6fa0* sentinel;
    uint64_t unk18;
    HashEntry_1401b6fa0* entries;
};

bool BSTScatterTableBase_GetAtImpl_2(HashMap_1401b6fa0* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry_1401b6fa0* found = nullptr;
    if (map->entries) {
        HashEntry_1401b6fa0* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_1401b6fa0

// @f4 0x1401b7030
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,`anonymous namespace'::StringFileInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAlloc   bstscattertable.h:1133
namespace f4m_1401b7040 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_1401b7040
{
    uint64_t key;
    uint64_t value;
    HashEntry_1401b7040* next;
};

struct HashMap_1401b7040
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_1401b7040* sentinel;
    uint64_t unk18;
    HashEntry_1401b7040* entries;
};

bool BSTScatterTableBase_GetAtImpl_3(HashMap_1401b7040* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry_1401b7040* found = nullptr;
    if (map->entries) {
        HashEntry_1401b7040* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_1401b7040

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

// @f4 0x1401b7130
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSFixedStringCS,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:236
namespace f4m_1401b7140 {
// BSTScatterTableEntry<uint, BSFixedStringCS>: one slot of the hash table.
struct UintBSFixedStringCSEntry {
    uint32_t key;
    void* value;
    UintBSFixedStringCSEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSFixedStringCS: the counts of a hash table.
struct UintBSFixedStringCSEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSFixedStringCSEntry* BSTScatterTableKernel_GetNewEntry(UintBSFixedStringCSEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSFixedStringCSEntry* UintBSFixedStringCSEntryKernel::BSTScatterTableKernel_GetNewEntry(UintBSFixedStringCSEntry* entries)
{
    UintBSFixedStringCSEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1401b7140

// @f4 0x1401b7190
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,`anonymous namespace'::PersistentStringInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableH   bstscattertable.h:236
namespace f4m_1401b71a0 {
// BSTScatterTableEntry<BSFixedString, `anonymous_namespace'::PersistentStringInfo*>: one slot of the hash table.
struct BSFixedStringAnonymous_namespace_PersistentStringInfoEntry {
    void* key;
    void* value;
    BSFixedStringAnonymous_namespace_PersistentStringInfoEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values `anonymous_namespace'::PersistentStringInfo*: the counts of a hash table.
struct BSFixedStringAnonymous_namespace_PersistentStringInfoEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringAnonymous_namespace_PersistentStringInfoEntry* BSTScatterTableKernel_GetNewEntry_2(BSFixedStringAnonymous_namespace_PersistentStringInfoEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringAnonymous_namespace_PersistentStringInfoEntry* BSFixedStringAnonymous_namespace_PersistentStringInfoEntryKernel::BSTScatterTableKernel_GetNewEntry_2(BSFixedStringAnonymous_namespace_PersistentStringInfoEntry* entries)
{
    BSFixedStringAnonymous_namespace_PersistentStringInfoEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1401b71a0

// @f4 0x1401b71f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,`anonymous namespace'::StringFileInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAll   bstscattertable.h:236
namespace f4m_1401b7200 {
// BSTScatterTableEntry<BSFixedString, `anonymous_namespace'::StringFileInfo*>: one slot of the hash table.
struct BSFixedStringAnonymous_namespace_StringFileInfoEntry {
    void* key;
    void* value;
    BSFixedStringAnonymous_namespace_StringFileInfoEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values `anonymous_namespace'::StringFileInfo*: the counts of a hash table.
struct BSFixedStringAnonymous_namespace_StringFileInfoEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringAnonymous_namespace_StringFileInfoEntry* BSTScatterTableKernel_GetNewEntry_3(BSFixedStringAnonymous_namespace_StringFileInfoEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringAnonymous_namespace_StringFileInfoEntry* BSFixedStringAnonymous_namespace_StringFileInfoEntryKernel::BSTScatterTableKernel_GetNewEntry_3(BSFixedStringAnonymous_namespace_StringFileInfoEntry* entries)
{
    BSFixedStringAnonymous_namespace_StringFileInfoEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1401b7200

// @f4 0x1401b73a0
// `anonymous namespace'::IsTaggedString   bgslocalizedstring.cpp:1310
namespace f4m_1401b73b0 {
// src: localization IDs begin with the four characters "<ID=".
bool HasLocalizationIdPrefix(const char* text)
{
    if (text)
        return strncmp(text, "<ID=", 4) == 0;
    return false;
}
}   // namespace f4m_1401b73b0

// @f4 0x1401b73d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSFixedStringCS,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:148
namespace f4m_1401b73e0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1401b73e0

// @f4 0x1401b73e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,`anonymous namespace'::PersistentStringInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableH   bstscattertable.h:148
namespace f4m_1401b73f0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_1401b73f0

// @f4 0x1401b73f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,`anonymous namespace'::StringFileInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAll   bstscattertable.h:148
namespace f4m_1401b7400 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_3()
{
}
}   // namespace f4m_1401b7400

// @f4 0x1401b7400
// `anonymous namespace'::PrintTaggedString   bgslocalizedstring.cpp:1304
namespace f4m_1401b7410 {
int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);

// Writes a form ID tag in front of a text.  src: STRING "<ID="
int PrintTaggedString_f(char* buffer, unsigned int bufferSize, unsigned int formID, const char* text)
{
    return FormatTextBuffer(buffer, bufferSize, "%s%08X%c%s", "<ID=", formID, '>', text);
}
}   // namespace f4m_1401b7410

// @f4 0x1401b7530
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSFixedStringCS,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1401b7540 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_4(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_3(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_4(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1401b7540
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1401b7640
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,`anonymous namespace'::PersistentStringInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHea   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1401b7650 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_5(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_5(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1401b7650
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1401b7750
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,`anonymous namespace'::StringFileInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAlloc   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1401b7760 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_6(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_2(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_6(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1401b7760
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1401b7870
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSFixedStringCS,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:1030
namespace f4m_1401b7880 {
struct Slot {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t link;
};

struct SlotTable {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Slot* slots;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Allocates the slot array of an empty table, sized to a power of two of at least the requested count.
void BSTScatterTableBase_ReserveImpl(SlotTable* table, uint32_t count)
{
    if (count == 0)
        return;
    if (table->slots != 0 || table->capacity != 0)
        return;
    uint32_t size = 1;
    uint32_t steps = 31;
    while (size < count) {
        if (steps-- == 0)
            break;
        size += size;
    }
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Slot* slots = static_cast<Slot*>(DAT_1438cc980.Allocate(size * sizeof(Slot), 0, false));
    table->slots = slots;
    if (!slots)
        return;
    table->capacity = size;
    table->field_08 = size;
    table->field_0c = size;
    for (; size != 0; --size) {
        slots->link = 0;
        ++slots;
    }
}
}   // namespace f4m_1401b7880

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

// @f4 0x1401b8190
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSFixedStringCS,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:370
namespace f4m_1401b81a0 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_4(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1401b81a0

// @f4 0x1401b82e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,`anonymous namespace'::PersistentStringInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableH   bstscattertable.h:370
namespace f4m_1401b82f0 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_2(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_5(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_1401b82f0

// @f4 0x1401b8430
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,`anonymous namespace'::StringFileInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAll   bstscattertable.h:370
namespace f4m_1401b8440 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_3(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_6(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_3(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_1401b8440

// @f4 0x1401b8580
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSFixedStringCS,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:1077
namespace f4m_1401b8590 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1401b8590
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_3(HashMap_1401b8590* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_3(HashMap_1401b8590* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_4(HashMap_1401b8590* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_3(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_3(map);
    }
}
}   // namespace f4m_1401b8590

// @f4 0x1401b8610
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,`anonymous namespace'::PersistentStringInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHea   bstscattertable.h:1077
namespace f4m_1401b8620 {
struct HashMap_1401b8620
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1401b8620* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_1401b8620* map);

void BSTScatterTableBase_SetAtImpl_5(HashMap_1401b8620* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_1401b8620

// @f4 0x1401b86a0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,`anonymous namespace'::StringFileInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAlloc   bstscattertable.h:1077
namespace f4m_1401b86b0 {
struct HashMap_1401b86b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_1401b86b0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_2(HashMap_1401b86b0* map);

void BSTScatterTableBase_SetAtImpl_6(HashMap_1401b86b0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_2(map);
}
}   // namespace f4m_1401b86b0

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

// @f4 0x1429af2f0
// `anonymous namespace'::`dynamic initializer for 'bKeepDLStringBlocksLoaded''   bgslocalizedstring.cpp:63
namespace f4m_1429af300 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_1436d95c0;   // INISetting "bKeepDLStringBlocksLoaded:General"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bKeepDLStringBlocksLoaded();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bKeepDLStringBlocksLoaded:General": registers it with the INISettingCollection.
// src: STRING "bKeepDLStringBlocksLoaded:General" (the key of the setting at DAT_1436d95c0)
void InitINISetting_bKeepDLStringBlocksLoaded_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_1436d95c0);
    etMemContextS = uiSaved;
    atexit_f(destroy_bKeepDLStringBlocksLoaded);
}
}   // namespace f4m_1429af300

// @f4 0x1429af350
// `anonymous namespace'::`dynamic initializer for 'bKeepILStringBlocksLoaded''   bgslocalizedstring.cpp:64
namespace f4m_1429af360 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_1436d95d8;   // INISetting "bKeepILStringBlocksLoaded:General"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bKeepILStringBlocksLoaded();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bKeepILStringBlocksLoaded:General": registers it with the INISettingCollection.
// src: STRING "bKeepILStringBlocksLoaded:General" (the key of the setting at DAT_1436d95d8)
void InitINISetting_bKeepILStringBlocksLoaded_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_1436d95d8);
    etMemContextS = uiSaved;
    atexit_f(destroy_bKeepILStringBlocksLoaded);
}
}   // namespace f4m_1429af360

// @f4 0x1429af3b0
// `anonymous namespace'::`dynamic initializer for 'bReconstructIDTags''   bgslocalizedstring.cpp:67
namespace f4m_1429af3c0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_1436d95f0;   // INISetting "bReconstructIDTags:General"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bReconstructIDTags();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bReconstructIDTags:General": registers it with the INISettingCollection.
// src: STRING "bReconstructIDTags:General" (the key of the setting at DAT_1436d95f0)
void InitINISetting_bReconstructIDTags_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_1436d95f0);
    etMemContextS = uiSaved;
    atexit_f(destroy_bReconstructIDTags);
}
}   // namespace f4m_1429af3c0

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

// @f4 0x142b59860
// `anonymous namespace'::`dynamic atexit destructor for 'bKeepDLStringBlocksLoaded''
namespace f4m_142b59870 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bKeepDLStringBlocksLoaded:General".
extern SettingT<INISettingCollection> DAT_1436d95c0;

// Exit-time destructor of the INI setting "bKeepDLStringBlocksLoaded:General".  src: STRING "bKeepDLStringBlocksLoaded:General" (the setting's key)
void DestroyINISetting_bKeepDLStringBlocksLoaded_General()
{
    DAT_1436d95c0.~SettingT();
}
}   // namespace f4m_142b59870

// @f4 0x142b598a0
// `anonymous namespace'::`dynamic atexit destructor for 'bKeepILStringBlocksLoaded''
namespace f4m_142b598b0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bKeepILStringBlocksLoaded:General".
extern SettingT<INISettingCollection> DAT_1436d95d8;

// Exit-time destructor of the INI setting "bKeepILStringBlocksLoaded:General".  src: STRING "bKeepILStringBlocksLoaded:General" (the setting's key)
void DestroyINISetting_bKeepILStringBlocksLoaded_General()
{
    DAT_1436d95d8.~SettingT();
}
}   // namespace f4m_142b598b0

// @f4 0x142b598e0
// `anonymous namespace'::`dynamic atexit destructor for 'bReconstructIDTags''
namespace f4m_142b598f0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bReconstructIDTags:General".
extern SettingT<INISettingCollection> DAT_1436d95f0;

// Exit-time destructor of the INI setting "bReconstructIDTags:General".  src: STRING "bReconstructIDTags:General" (the setting's key)
void DestroyINISetting_bReconstructIDTags_General()
{
    DAT_1436d95f0.~SettingT();
}
}   // namespace f4m_142b598f0

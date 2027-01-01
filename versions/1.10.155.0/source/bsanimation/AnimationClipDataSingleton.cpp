#include "f4_common.h"
#include "BSFixedString.h"
#include <float.h>
#include "MemoryManager.h"
#include <stdlib.h>
#include "BSTEventSink.h"
#include <stdint.h>
#include <intrin.h>
#include <new>
#include <windows.h>
#include <string.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiObject.h"
#include <utility>
#include "BSSpinLock.h"
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "BSTEventSource.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <type_traits>

// @f4 0x14160e010
// AnimationClipDataSingletonUtils::GetAnimationOffsetDataRelativePath   animationclipdatasingleton.cpp:92
namespace f4m_14160e020 {
// Returns the string "Meshes\\AnimTextData\\AnimationOffsets".  src: STRING "Meshes\\AnimTextData\\AnimationOffsets"
const char* GetMeshesAnimTextDataAnimationOffsetsPath()
{
    return "Meshes\\AnimTextData\\AnimationOffsets";
}
}   // namespace f4m_14160e020

// @f4 0x14160e020
// AnimationClipDataSingletonUtils::GetPersistantSubgraphInfoAndOffsetDataFilename   animationclipdatasingleton.cpp:99
namespace f4m_14160e030 {
// src: reasoned name

extern unsigned char PersistantSubgraphInfoAndOffsetDataFilenameSC[];

void* AnimationClipDataSingletonUtils_GetPersistantSubgraphInfoAndOffsetDataFilename()
{
    return PersistantSubgraphInfoAndOffsetDataFilenameSC;
}
}   // namespace f4m_14160e030

// @f4 0x14160e030
// AnimationClipDataSingletonUtils::GetSubgraphClipDataDBDataName   animationclipdatasingleton.cpp:106
namespace f4m_14160e040 {
extern char SubgraphClipDataDBDataNameSC_f;

class BGSProcedureRangeExecState
{
public:
    const void* AnimationClipDataSingletonUtils_GetSubgraphClipDataDBDataName() const;
};

const void* BGSProcedureRangeExecState::AnimationClipDataSingletonUtils_GetSubgraphClipDataDBDataName() const
{
    return &SubgraphClipDataDBDataNameSC_f;
}
}   // namespace f4m_14160e040

// @f4 0x14160e870
// AnimationClipDataSingleton::ProcessEvent   animationclipdatasingleton.cpp:283
namespace f4m_14160e880 {
class AnimationClipDataSingleton;

int AnimationClipDataSingleton_ProcessEvent(const AnimationClipDataSingleton*)
{
    return 0;
}
}   // namespace f4m_14160e880

// @f4 0x14160e880
// AnimationClipDataSingleton::AnimationClipData::GetEventTime   animationclipdatasingleton.cpp:114
namespace f4m_14160e890 {
// src: PC_PDB_2019 0x14160e890
// AnimationClipDataSingleton::AnimationClipData::GetEventTime
// Looks one animation event up in the clip's own event list and in the bound
// animation's list, and reports the earlier of the two times.

class BSStringPool
{
public:
	class Entry;
};

// One named event of an animation clip.
struct ClipEvent
{
	BSFixedString name;   // 0x0
	float time;           // 0x8
	bool bRelative;       // 0xc
};

class ClipGeneratorData
{
public:
	char m_prefix[0x10];
	unsigned char m_numEvents;   // 0x10
	ClipEvent m_events[1];       // 0x18
};

class BoundAnimationData
{
public:
	char m_prefix[0x30];
	float m_duration;              // 0x30
	unsigned char m_numEvents;     // 0x34
	ClipEvent m_events[1];         // 0x38
};

class AnimationClipDataSingleton
{
public:
	class AnimationClipData
	{
	public:
		bool GetEventTime(const BSFixedString& arEventC, float& aTime) const;

		const ClipGeneratorData* pClipData;   // 0x0
		const BoundAnimationData* pAnimData;  // 0x8
	};
};

bool AnimationClipDataSingleton::AnimationClipData::GetEventTime(const BSFixedString& arEventC, float& aTime) const
{
	float time = FLT_MAX;
	float otherTime = FLT_MAX;
	if (pClipData == 0 || pAnimData == 0)
	{
		return false;
	}
	const float duration = pAnimData->m_duration;
	bool found = false;
	const ClipEvent* pEvent = pClipData->m_events;
	const ClipEvent* pEnd = pEvent + pClipData->m_numEvents;
	while (pEvent != pEnd)
	{
		if (found)
		{
			break;
		}
		if (pEvent->name.pData == arEventC.pData)
		{
			time = pEvent->bRelative
				? duration - pEvent->time
				: pEvent->time;
			found = true;
		}
		++pEvent;
	}
	bool foundOther = false;
	const ClipEvent* pOther = pAnimData->m_events;
	const ClipEvent* pOtherEnd = pOther + pAnimData->m_numEvents;
	while (pOther != pOtherEnd)
	{
		if (foundOther)
		{
			break;
		}
		if (pOther->name.pData == arEventC.pData)
		{
			otherTime = pOther->time;
			foundOther = true;
		}
		++pOther;
	}
	if (found || foundOther)
	{
		if (time >= otherTime)
		{
			time = otherTime;
		}
		aTime = time;
	}
	if (found || foundOther)
	{
		return true;
	}
	return false;
}
}   // namespace f4m_14160e890

// @f4 0x14160e960
// AnimationClipDataSingleton::GetClipInformation   animationclipdatasingleton.cpp:295
namespace f4m_14160e970 {
extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void* AnimationClipDataSingleton_GetClipInformation(void*, void*, void*, void*, void*);
void* BSFixedString_ctor(void*, void*, void*, void*);
void* atexit_f(void (*)());
void QEmptyString_2_destroy_empty();

void AnimationClipDataSingleton_GetClipInformation_2(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        BSFixedString_ctor(DAT_1458d4170, DAT_142c4bb83, apArg3, apArg4);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    AnimationClipDataSingleton_GetClipInformation(apArg1, apArg2, apArg3, DAT_1458d4170, apArg4);
}
}   // namespace f4m_14160e970

// @f4 0x14160ee00
// AnimationClipDataSingleton::QueueSubgraphAndOffsetData   animationclipdatasingleton.cpp:349
namespace f4m_14160ee10 {
// src: symbol map - a 260-character string buffer that may point at an external string instead.
class FixedStringBuffer260 {
public:
    FixedStringBuffer260() : external(NULL), length(0) {}
    const char* c_str() const { return external != NULL ? external : ""; }

    char buffer[0x108];     // 000
    const char* external;   // 108
    uint32_t length;        // 110
};

// src: symbol map
int FormatFixedString260(FixedStringBuffer260* out, const char* format, ...);
// Join a directory and a file name into a path.
void FilePathUtilities_Join(const char* directory, const char* fileName, FixedStringBuffer260* path);
// Load the file at the path into the output.
void BShkbHkxDB_QueuedHandles_AddRequest(void* output, const char* path, void* reserved, void* context);
// The context passed to the loader.
extern char SubgraphClipDataDBDataNameSC_f[];

// src: strings "%llu.txt" and "Meshes\\AnimTextData\\AnimationOffsets" - load the animation offsets file for an id.
void AnimationClipDataSingleton_QueueSubgraphAndOffsetData(void* unused, const uint64_t* id, void* output)
{
    FixedStringBuffer260 fileName;
    FixedStringBuffer260 path;
    FormatFixedString260(&fileName, "%llu.txt", *id);
    FilePathUtilities_Join("Meshes\\AnimTextData\\AnimationOffsets", fileName.c_str(), &path);
    BShkbHkxDB_QueuedHandles_AddRequest(output, path.c_str(), NULL, SubgraphClipDataDBDataNameSC_f);
}
}   // namespace f4m_14160ee10

// @f4 0x14160eeb0
// AnimationClipDataSingleton::ReadSubgraphAndOffsetData   animationclipdatasingleton.cpp:362
namespace f4m_14160eec0 {
struct Out14160eec0 {
    uint64_t data[2];
};
void AnimationClipDataSingleton_ReadSubgraphDataHelper(void* a, void* b, void* c, Out14160eec0* out, bool e, bool f, bool g);

void AnimationClipDataSingleton_ReadSubgraphAndOffsetData(void* a, void* b, void* c, bool g)
{
    Out14160eec0 out;
    AnimationClipDataSingleton_ReadSubgraphDataHelper(a, b, c, &out, true, false, g);
}
}   // namespace f4m_14160eec0

// @f4 0x14160fc80
// AnimationClipDataSingleton::AddBoundAnimationDataHelper   animationclipdatasingleton.cpp:716
namespace f4m_14160fc90 {
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct TrackedObject {
    uint8_t unk00[0x28];
    uint64_t key;
    uint8_t unk30[5];
    bool registered;
};

struct ObjectHandle {
    TrackedObject* object;
};

struct ObjectEntry {
    uint64_t key;
    void* value;
    ObjectEntry* next;
};

extern void* DAT_1458d0770;
void AnimationClipDataSingleton_AddAnimationOffsetData(void* registry, const uint64_t* key, TrackedObject* object);
void BSTSmartPointer_op_assign(ObjectHandle* handle, void* value);

struct ObjectTracker {
    bool AnimationClipDataSingleton_AddBoundAnimationDataHelper(ObjectHandle* handle);

    uint8_t unk00[0x54];
    uint32_t capacity;
    uint64_t unk58;
    ObjectEntry* sentinel;
    uint64_t unk68;
    ObjectEntry* entries;
};

// Hands an already tracked object's value to the handle (false); otherwise registers the object once (true).
bool ObjectTracker::AnimationClipDataSingleton_AddBoundAnimationDataHelper(ObjectHandle* handle) {
    TrackedObject* object = handle->object;
    if (!object) {
        return false;
    }
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, object->key, 0);
    ObjectEntry* found = 0;
    if (entries) {
        ObjectEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == object->key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    void* value = 0;
    bool result = found != 0;
    if (result) {
        value = found->value;
    }
    if (value) {
        BSTSmartPointer_op_assign(handle, value);
        return false;
    }
    TrackedObject* current = handle->object;
    if (!current) {
        return false;
    }
    if (!current->registered) {
        if (DAT_1458d0770) {
            AnimationClipDataSingleton_AddAnimationOffsetData(DAT_1458d0770, &current->key, current);
        }
        current->registered = true;
    }
    return true;
}
}   // namespace f4m_14160fc90

// @f4 0x14160fd60
// AnimationClipDataSingleton::ReadClipGeneratorDataHelper   animationclipdatasingleton.cpp:741
namespace f4m_14160fd70 {
struct _FILETIME;
class NiBinaryStream {
public:
  virtual ~NiBinaryStream();
  virtual bool Good() const;
};
class BSResourceNiBinaryStream : public NiBinaryStream {
public:
  unsigned GetLine(char *, unsigned, int);
};
namespace BSStringUtilities {
char *Rstrip(char *);
}
extern void BSFixedString_ctor_2(BSFixedString *);
extern void BSFixedString_dtor(BSFixedString *);
extern void SaveLoadBinaryHelpers_LoadFixedString(NiBinaryStream &, BSFixedString &);
extern void BSCRC32_GenerateCRC(unsigned &, unsigned __int64, unsigned);
struct LoadedGraphData;
struct ClipGeneratorData;
extern char DAT_14382b078;
template <class T> struct ClipMap {
  struct Entry {
    BSFixedString key;
    T value;
    Entry *next;
  };
  struct Storage {
    unsigned policy, capacity, freeCount, lastFree;
    Entry *sentinel;
    void *allocator;
    Entry *entries;
    Entry *Find(Entry *entries, unsigned hash, const BSFixedString &key) const {
      Entry *found = 0;
      if (entries) {
        Entry *cursor = entries + (static_cast<size_t>(capacity - 1) & hash);
        if (cursor && cursor->next)
          do {
            if (cursor->key.pData == key.pData) {
              found = cursor;
              break;
            }
            cursor = cursor->next;
          } while (cursor && cursor != sentinel);
      }
      return found;
    }
    void Set(const BSFixedString &key, const T &value);
    bool Get(const BSFixedString &key, T &result) const {
      Entry *found = Find(entries, ClipMap<T>::Hash(key), key);
      bool valid = found != 0;
      if (valid)
        result = found->value;
      return valid;
    }
    Storage()
        : capacity(0), freeCount(0), lastFree(0),
          sentinel(reinterpret_cast<Entry *>(&DAT_14382b078)), entries(0) {}
  };
  void *hashPolicy;
  Storage table;
  void Set(const BSFixedString &key, const T &value) { table.Set(key, value); }
  static unsigned Hash(const BSFixedString &key) {
    unsigned hash;
    BSCRC32_GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key.pData), 0);
    return hash;
  }
  bool Get(const BSFixedString &key, T &result) const {
    return table.Get(key, result);
  }
};
struct LoadedGraphData {
  ClipMap<const ClipGeneratorData *> mClipGenerators;
  ~LoadedGraphData();
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  static void operator delete(void *p) {
    MemoryManager::Instance().Deallocate(p, false);
  }
};
typedef ClipMap<const LoadedGraphData *> GraphMap;
struct NoOpPreviousValueFunctor {};
extern bool BSTScatterTableKernel_SetAt(GraphMap::Storage *, GraphMap::Entry *, unsigned,
                          const BSFixedString &, const LoadedGraphData *const &,
                          NoOpPreviousValueFunctor &);
extern void BSTScatterTableBase_Rehash(GraphMap::Storage *);
extern void ReadClipGeneratorDataIntoHashBinary_f(unsigned, BSResourceNiBinaryStream &,
                          ClipMap<const ClipGeneratorData *> &);
extern void ReadClipGeneratorDataIntoHashPlainText_f(unsigned, BSResourceNiBinaryStream &,
                          ClipMap<const ClipGeneratorData *> &);
template <>
inline void GraphMap::Storage::Set(const BSFixedString &key,
                                   const LoadedGraphData *const &value) {
  unsigned hash = GraphMap::Hash(key);
  NoOpPreviousValueFunctor handler;
  while (!BSTScatterTableKernel_SetAt(this, entries, hash, key, value, handler))
    BSTScatterTableBase_Rehash(this);
}
class AnimationClipDataSingleton {
  char eventSinks[24];
  GraphMap mClipGeneratorData;
  bool ReadClipGeneratorDataHelper(BSResourceNiBinaryStream &,
                                   const _FILETIME &, bool);
};
// src: PC_PDB_2019 0x14160fd70
bool AnimationClipDataSingleton::ReadClipGeneratorDataHelper(
    BSResourceNiBinaryStream &arFileToReadFrom, const _FILETIME &arSavedTime,
    bool abShouldStoreC) {
  bool success = !abShouldStoreC;
  LoadedGraphData *ploadGraphTemp = new LoadedGraphData;
  const LoadedGraphData *value = ploadGraphTemp;
  BSFixedString rootGraphFilepath;
  BSFixedString_ctor_2(&rootGraphFilepath);
  bool valid = arFileToReadFrom.Good();
  if (valid) {
    char line[1024];
    arFileToReadFrom.GetLine(line, sizeof(line), '\n');
    BSStringUtilities::Rstrip(line);
    unsigned version = atoi(line + 1);
    if (version >= 4)
      SaveLoadBinaryHelpers_LoadFixedString(arFileToReadFrom, rootGraphFilepath);
    if (version >= 3)
      ReadClipGeneratorDataIntoHashBinary_f(version, arFileToReadFrom, ploadGraphTemp->mClipGenerators);
    else
      ReadClipGeneratorDataIntoHashPlainText_f(version, arFileToReadFrom, ploadGraphTemp->mClipGenerators);
  }
  if (valid && abShouldStoreC) {
    const LoadedGraphData *previous;
    if (mClipGeneratorData.Get(rootGraphFilepath, previous))
      delete previous;
    mClipGeneratorData.Set(rootGraphFilepath, value);
    success = true;
  } else
    delete ploadGraphTemp;
  BSFixedString_dtor(&rootGraphFilepath);
  return success;
}
}   // namespace f4m_14160fd70

// @f4 0x141610020
// AnimationClipDataSingleton::AddAnimationOffsetData   animationclipdatasingleton.cpp:769
namespace f4m_141610030 {
// src: PC_PDB_2019 0x141610030
// BSAnimation/AnimationClipDataSingleton.cpp

class BoundAnimationData;
class LoadedGraphData;
class SubgraphClipData;
class AnimationDataSetupEvent;
class AnimationDataCleanupEvent;
struct SubgraphIdentifier;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

// the lock's member functions, which the shared header does not declare yet
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

class BSWriteLocker
{
public:
    explicit BSWriteLocker(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    void Release()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

// the hash is the CRC of the key's raw value (a pointer, an integer, or the pool entry of a fixed string)
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64&)kKey, 0);
        return uiHash;
    }
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

template <class Traits>
class BSTScatterTableKernel;

template <class Traits>
class BSTScatterTableBase
{
    friend class BSTScatterTableKernel<Traits>;

public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;

private:
    void Rehash();
};

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    struct NoOpPreviousValueFunctor
    {
    };

    using BSTScatterTableBase<Traits>::Rehash;

    template <class PreviousValueFunctor>
    bool SetAt(typename Traits::entry_type* apEntries, unsigned int auiHash, const typename Traits::key_type& arKey,
               const typename Traits::value_type& arValue, PreviousValueFunctor& arPrevious);
};

struct BSTDefaultScatterTable;

typedef BSTScatterTableTraits<BSFixedString, BoundAnimationData*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BoundAnimationData*, BSTScatterTableDefaultKVStorage> >,
                              8> OffsetDataTraits;
typedef BSTScatterTableKernel<OffsetDataTraits> OffsetDataKernel;

// the table object sits at +8, after the two empty bases
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage
{
public:
    BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                 BSTScatterTableDefaultHashPolicy<Key>,
                                                 BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                 8> > mTable;
};

template <class T, class Op>
class BSTSingletonSDM
{
public:
    T* pInstance;
};

struct BSTSingletonSDMOpStaticBuffer;

class AnimationClipDataSingleton : public BSTEventSink<AnimationDataSetupEvent>, public BSTEventSink<AnimationDataCleanupEvent>,
                                    public BSTSingletonSDM<AnimationClipDataSingleton, BSTSingletonSDMOpStaticBuffer>
{
private:
    void AddAnimationOffsetData(const BSFixedString& arAnimationFilepathC, BoundAnimationData* arBoundData);

    BSTHashMap<BSFixedString, const LoadedGraphData*, BSTDefaultScatterTable> mClipGeneratorData;   // 0x18
    BSTHashMap<BSFixedString, BoundAnimationData*, BSTDefaultScatterTable> mAnimationOffsetData;        // 0x48
    BSTHashMap<SubgraphIdentifier, SubgraphClipData*, BSTDefaultScatterTable> mSubgraphData;          // 0x78
    BSReadWriteLock ClipDataSingletonLock;                                                           // 0xa8
};

void AnimationClipDataSingleton::AddAnimationOffsetData(const BSFixedString& arAnimationFilepathC,
                                                        BoundAnimationData* arBoundData)
{
    BSWriteLocker locker(&ClipDataSingletonLock);
    OffsetDataKernel* pTable = &mAnimationOffsetData.mTable;
    unsigned int uiCRC;
    BSCRC32::GenerateCRC(uiCRC, (unsigned __int64&)arAnimationFilepathC, 0);
    const unsigned int uiHash = uiCRC;
    OffsetDataKernel::NoOpPreviousValueFunctor previous;
    while (!pTable->SetAt(pTable->pEntries, uiHash, arAnimationFilepathC, arBoundData, previous))
        pTable->Rehash();
    locker.Release();
}
}   // namespace f4m_141610030

// @f4 0x1416103a0
// ClipGeneratorData::GetClipGeneratorEvent   animationclipdatasingleton.cpp:824
namespace f4m_1416103b0 {
// An interned string; the event names are compared by pool pointer.
// src: PC_PDB_2019 (BSFixedString)
class BSFixedString {
public:
    const char* m_pString;   // +0x00

    bool operator==(const BSFixedString& aRhs) const { return m_pString == aRhs.m_pString; }
};

// One animation event.  src: reasoned layout (16-byte stride)
struct ClipEvent {
    BSFixedString m_name;    // +0x00
    float m_fTime;           // +0x08
    bool m_bFlag;            // +0x0c
    uint8_t m_pad00d[3];
};

// src: PC_PDB_2019 0x1416103b0 (ClipGeneratorData)
class ClipGeneratorData {
public:
    bool GetClipGeneratorEvent(const BSFixedString& arEventNameC, float aDurationC,
                               float& arOutTime) const;

    BSFixedString BoundAnimationName;   // +0x00
    float Speed;                        // +0x08
    float CropStartTime;                // +0x0c
    unsigned char EventCount;           // +0x10
    bool Mirrored;                      // +0x11
    bool Dynamic;                       // +0x12
    uint8_t m_pad013[5];
    ClipEvent m_events[1];              // +0x18
};

// Looks up the first event with the given name; writes its time (or the time
// remaining before it, when the flag is set) to arOutTime.
bool ClipGeneratorData::GetClipGeneratorEvent(const BSFixedString& arEventNameC,
                                              float aDurationC, float& arOutTime) const
{
    bool found = false;

    const ClipEvent* pEvent = m_events;
    const ClipEvent* pEnd = pEvent + EventCount;

    while (pEvent != pEnd)
    {
        if (found)
            break;

        if (pEvent->m_name == arEventNameC)
        {
            arOutTime = pEvent->m_bFlag ? aDurationC - pEvent->m_fTime : pEvent->m_fTime;
            found = true;
        }

        ++pEvent;
    }

    return found;
}
}   // namespace f4m_1416103b0

// @f4 0x141610540
// BoundAnimationData::~BoundAnimationData   animationclipdatasingleton.cpp:1311
namespace f4m_141610550 {
// The object being destroyed.
struct Self
{
    unsigned char pad08[8];
    void* field08;            // 0x08
    unsigned char pad10[8];
    void* field18;            // 0x18
    unsigned char pad20[8];
    void* field28;            // 0x28
    unsigned char pad30[5];
    uint8_t field35;          // 0x35
};

extern "C" void* DAT_1458d0770;
extern "C" uint8_t DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;

extern "C" void AnimationClipDataSingleton_RemoveAnimationOffsetData(void* global, void* string, void* self);
extern "C" void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern "C" void BSFixedString_dtor(void* string);

// Releases the object's strings and tagged allocations.
extern "C" void BoundAnimationData_dtor(Self* self)
{
    if (DAT_1458d0770 != 0 && self->field35 != 0)
        AnimationClipDataSingleton_RemoveAnimationOffsetData(DAT_1458d0770, &self->field28, self);

    BSFixedString_dtor(&self->field28);

    void* first = (void*)((uintptr_t)self->field18 & ~(uintptr_t)1);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    ((MemoryManager*)&DAT_1438cc980)->Deallocate(first, false);

    void* second = (void*)((uintptr_t)self->field08 & ~(uintptr_t)1);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    ((MemoryManager*)&DAT_1438cc980)->Deallocate(second, false);
}
}   // namespace f4m_141610550

// @f4 0x1416105f0
// BoundAnimationData::GetTranslationAtTime   animationclipdatasingleton.cpp:1320
namespace f4m_141610600 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
__int64 BSLinearInterpolate_f(__int64, __int64, __int64, __int64);

static __forceinline void Help_1(unsigned int& v1001, __int64& a0, __int64& v1002, unsigned int& v1003, unsigned int& v1004)
{
    v1001 = (unsigned int)(*(unsigned char*)((char*)((__int64)(a0)) + 8));
    v1002 = (__int64)((__int64)(a0) + (__int64)8);
    v1003 = (unsigned char)(~(unsigned char)(v1001));
    v1004 = (unsigned int)(v1003 & (unsigned int)1);
}

void BoundAnimationData_GetTranslationAtTime(__int64 a0, __int64 a1, __int64 a2)
{
    unsigned int v1001;
    __int64 v1002;
    unsigned int v1003;
    unsigned int v1004;
    __int64 v1005;

    {
        Help_1(v1001, a0, v1002, v1003, v1004);
        if ((unsigned int)*(int*)((char*)(v1002) + 8) > v1004) {
            {
                __int64 v_lh0;
                v1005 = (__int64)((__int64)&v_lh0);
            }
            BSLinearInterpolate_f((__int64)(v1002), (__int64)((__int64)(a1)), (__int64)((__int64)(a2)), (__int64)(v1005));
            return;
        }
    }
    *(float*)((char*)((__int64)(a2))) = NiPoint3_ZERO;
    *(float*)((char*)((__int64)(a2)) + 4) = DAT_145c08da4;
    *(float*)((char*)((__int64)(a2)) + 8) = DAT_145c08da8;
}
}   // namespace f4m_141610600

// @f4 0x141610640
// BoundAnimationData::GetRotationAtTime   animationclipdatasingleton.cpp:1331
namespace f4m_141610650 {
extern unsigned char NiQuaternion_IDENTITY[];
extern unsigned char DAT_143848c04[];
extern unsigned char DAT_143848c08[];
extern unsigned char DAT_143848c0c[];
__int64 BSLinearInterpolate_2(__int64, __int64, __int64, __int64);

static __forceinline void Help_1(unsigned int& v1001, __int64& a0, __int64& v1002, unsigned int& v1003, unsigned int& v1004)
{
    v1001 = (unsigned int)(*(unsigned char*)((char*)((__int64)(a0)) + 24));
    v1002 = (__int64)((__int64)(a0) + (__int64)24);
    v1003 = (unsigned char)(~(unsigned char)(v1001));
    v1004 = (unsigned int)(v1003 & (unsigned int)1);
}

int BoundAnimationData_GetRotationAtTime(__int64 a0, __int64 a1, __int64 a2)
{
    unsigned int v1001;
    __int64 v1002;
    unsigned int v1003;
    unsigned int v1004;
    __int64 v1005;
    unsigned int v1006;
    unsigned int v1007;
    unsigned int v1008;
    unsigned int v1009;
    
    {
      __int64 t6;
      Help_1(v1001, a0, v1002, v1003, v1004);
      if ((unsigned int)*(int*)((char*)(v1002) + 8) > v1004) {
          {
            __int64 v_lh0;
            v1005 = (__int64)((__int64)&v_lh0);
          }
          t6 = (__int64)BSLinearInterpolate_2((__int64)(v1002), (__int64)((__int64)(a1)), (__int64)((__int64)(a2)), (__int64)(v1005));
          return (int)(t6);
      }
    }
    v1006 = (unsigned int)((int)(*(int*)NiQuaternion_IDENTITY));
    *(int*)((char*)((__int64)(a2))) = (int)(v1006);
    v1007 = (unsigned int)((int)(*(int*)DAT_143848c04));
    *(int*)((char*)((__int64)(a2)) + 4) = (int)(v1007);
    v1008 = (unsigned int)((int)(*(int*)DAT_143848c08));
    *(int*)((char*)((__int64)(a2)) + 8) = (int)(v1008);
    v1009 = (unsigned int)((int)(*(int*)DAT_143848c0c));
    *(int*)((char*)((__int64)(a2)) + 12) = (int)(v1009);
    return (int)((int)(v1009));
}
}   // namespace f4m_141610650

// @f4 0x141610690
// BoundAnimationData::GetBoundAnimationEvent   animationclipdatasingleton.cpp:872
namespace f4m_1416106a0 {
// Finds the first entry whose key matches and copies its value out.
// src: PDB 1.10.155

struct Entry_1416106a0
{
    unsigned long long key; // +0x00
    unsigned int value;     // +0x08
    unsigned int pad0c;     // +0x0c
};

struct Object_1416106a0
{
    unsigned char pad00[0x34]; // +0x00..+0x33
    unsigned char count;       // +0x34
    unsigned char pad35[3];    // +0x35..+0x37
    Entry_1416106a0 entries[1]; // +0x38
};

bool BoundAnimationData_GetBoundAnimationEvent(Object_1416106a0* self, const unsigned long long* key, unsigned int* out)
{
    bool found = false;
    Entry_1416106a0* p = self->entries;
    Entry_1416106a0* end = p + self->count;

    while (p != end && !found)
    {
        if (p->key == *key)
        {
            *out = p->value;
            found = true;
        }
        ++p;
    }

    return found;
}
}   // namespace f4m_1416106a0

// @f4 0x1416106e0
// BoundAnimationData::AttachToSingleton   animationclipdatasingleton.cpp:885
namespace f4m_1416106f0 {
uint64_t AnimationClipDataSingleton_AddAnimationOffsetData(uint64_t, uint64_t, uint64_t);

extern uint64_t DAT_1458d0770;

void BoundAnimationData_AttachToSingleton(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x35);
    if (value1 != 0) {
        return;
    }
    const uint64_t value2 = DAT_1458d0770;
    if (value2 == 0) {
        *reinterpret_cast<uint8_t*>(arg1 + 0x35) = 1;
        return;
    }
    AnimationClipDataSingleton_AddAnimationOffsetData(value2, arg1 + 0x28, arg1);
    *reinterpret_cast<uint8_t*>(arg1 + 0x35) = 1;
    return;
}
}   // namespace f4m_1416106f0

// @f4 0x141610720
// BSTInterpolatorData<NiPoint3>::GetZeroItem   animationclipdatasingleton.cpp:1275
namespace f4m_141610730 {
extern char NiPoint3_ZERO;

class BGSProcedureRangeExecState
{
public:
    const void* BSTInterpolatorData_GetZeroItem() const;
};

const void* BGSProcedureRangeExecState::BSTInterpolatorData_GetZeroItem() const
{
    return &NiPoint3_ZERO;
}
}   // namespace f4m_141610730

// @f4 0x141610730
// BSTInterpolatorData<NiQuaternion>::GetZeroItem   animationclipdatasingleton.cpp:1280
namespace f4m_141610740 {
extern char NiQuaternion_IDENTITY;

class BGSProcedureRangeExecState
{
public:
    const void* BSTInterpolatorData_GetZeroItem_2() const;
};

const void* BGSProcedureRangeExecState::BSTInterpolatorData_GetZeroItem_2() const
{
    return &NiQuaternion_IDENTITY;
}
}   // namespace f4m_141610740

// @f4 0x141610740
// BoundAnimationData::BoundAnimationData   animationclipdatasingleton.cpp:1305
namespace f4m_141610750 {
uint64_t BSTInterpolatorData_ctor(uint64_t, uint64_t, uint8_t);
uint64_t BSTInterpolatorData_ctor_2(uint64_t, uint64_t, uint8_t);
uint64_t BSFixedString_ctor_3(uint64_t, uint64_t);
uint64_t AnimationClipDataSingleton_AddAnimationOffsetData(uint64_t, uint64_t, uint64_t);

extern uint64_t DAT_1458d0770;

uint64_t BoundAnimationData_ctor(uint64_t arg1, uint64_t arg2, float arg3, uint64_t arg4, uint64_t arg5, uint8_t arg6, uint8_t arg7)
{
    *reinterpret_cast<uint32_t*>(arg1) = 0;
    BSTInterpolatorData_ctor((arg1 + 8), arg4, 1);
    BSTInterpolatorData_ctor_2(arg1 + 0x18, arg5, 1);
    BSFixedString_ctor_3(arg1 + 0x28, arg2);
    *reinterpret_cast<float*>(arg1 + 0x30) = arg3;
    *reinterpret_cast<uint8_t*>(arg1 + 0x34) = static_cast<uint8_t>(static_cast<uint32_t>(arg6));
    *reinterpret_cast<uint8_t*>(arg1 + 0x35) = static_cast<uint8_t>(static_cast<uint32_t>(arg7));
    const uint64_t value8 = DAT_1458d0770;
    if (value8 == 0) {
        return arg1;
    }
    if (static_cast<uint8_t>(static_cast<uint32_t>(arg7)) == 0) {
        return arg1;
    }
    AnimationClipDataSingleton_AddAnimationOffsetData(value8, arg2, arg1);
    return arg1;
}
}   // namespace f4m_141610750

// @f4 0x1416107e0
// `anonymous namespace'::ReadClipGeneratorDataIntoHash   animationclipdatasingleton.cpp:1052
namespace f4m_1416107f0 {
// src: PC_PDB_2019 0x1416107f0 (BSAnimation/AnimationClipDataSingleton.cpp)

class BSFixedString;
class ClipGeneratorDataHash;

class BSResourceNiBinaryStream
{
public:
    virtual ~BSResourceNiBinaryStream();
    virtual operator bool() const;
    unsigned int GetLine(char* apBuffer, unsigned int auiMaxBytes, int aiDelimiter);
};

namespace BSStringUtilities
{
    char* Rstrip(char* apString);
}

struct ScatterTable_141619780;
bool ScatterTableContains_141619780(ScatterTable_141619780* apTable, const unsigned __int64& arKey);

struct LoadedGraphDataHash
{
    void* pUnused;
    ScatterTable_141619780* Table() const { return (ScatterTable_141619780*)&table; }
    char table[1];
};

void SaveLoadBinaryHelpers_LoadFixedString(BSResourceNiBinaryStream& arStream, BSFixedString& arString);   // SaveLoadBinaryHelpers::LoadString
void ReadClipGeneratorDataIntoHashBinary_f(unsigned int auiVersion, BSResourceNiBinaryStream& arStream, ClipGeneratorDataHash& arData);   // ReadClipGeneratorDataIntoHashBinary
void ReadClipGeneratorDataIntoHashPlainText_f(unsigned int auiVersion, BSResourceNiBinaryStream& arStream, ClipGeneratorDataHash& arData);   // ReadClipGeneratorDataIntoHashPlainText

namespace
{
bool ReadClipGeneratorDataIntoHash(BSResourceNiBinaryStream& arGeneratorDataFile, BSFixedString& arBehaviorName, ClipGeneratorDataHash& arClipGeneratorData, const LoadedGraphDataHash* apDataToCheck)
{
    bool bResult = false;
    if (arGeneratorDataFile)
    {
    char readData[1024];
    arGeneratorDataFile.GetLine(readData, 1024, '\n');
    BSStringUtilities::Rstrip(readData);
    unsigned int uiVersion = atoi(readData + 1);
    if (uiVersion >= 4)
        SaveLoadBinaryHelpers_LoadFixedString(arGeneratorDataFile, arBehaviorName);
        if (!apDataToCheck || !ScatterTableContains_141619780(apDataToCheck->Table(), (const unsigned __int64&)arBehaviorName))
        {
            if (uiVersion >= 3)
                ReadClipGeneratorDataIntoHashBinary_f(uiVersion, arGeneratorDataFile, arClipGeneratorData);
            else
                ReadClipGeneratorDataIntoHashPlainText_f(uiVersion, arGeneratorDataFile, arClipGeneratorData);
            bResult = true;
        }
    }
    return bResult;
}
}
}   // namespace f4m_1416107f0

// @f4 0x1416108c0
// `anonymous namespace'::ReadBoundAnimationDataIntoArray   animationclipdatasingleton.cpp:1250
namespace f4m_1416108d0 {
// src: PDB 1.10.155 - only the vtable slots this function calls are modelled.
class BSResourceNiBinaryStream {
public:
    virtual ~BSResourceNiBinaryStream() {}
    virtual operator bool();
};

// src: PDB 1.10.155 - `anonymous namespace'::ReadBoundAnimDataPlainText
extern "C" void ReadBoundAnimDataPlainText_f(unsigned int aVersion, BSResourceNiBinaryStream* arAnimDataFile, void* arBoundAnimationDataA);

// src: PDB 1.10.155 - `anonymous namespace'::ReadBoundAnimDataBinary
extern "C" void ReadBoundAnimDataBinary_f(unsigned int aVersion, BSResourceNiBinaryStream* arAnimDataFile, void* arBoundAnimationDataA);

// src: PDB 1.10.155 - BSTArray<AnimBoundDataTemp,BSScrapArrayAllocator>::ForEach<lambda>
extern "C" int BSTArray_ForEach(void* arBoundAnimationDataA, void* pPredicate);

// src: PDB 1.10.155 - `anonymous namespace'::ReadBoundAnimationDataIntoArray
char ReadBoundAnimationDataIntoArray_f(BSResourceNiBinaryStream* arAnimDataFile, unsigned int aVersion, void* arBoundAnimationDataA)
{
    if (arAnimDataFile->operator bool()) {
        if (aVersion >= 3)
            ReadBoundAnimDataBinary_f(aVersion, arAnimDataFile, arBoundAnimationDataA);
        else
            ReadBoundAnimDataPlainText_f(aVersion, arAnimDataFile, arBoundAnimationDataA);
        if (aVersion <= 3) {
            auto predicate = [](void*) {};
            BSTArray_ForEach(arBoundAnimationDataA, &predicate);
        }
        return 1;
    }
    return 0;
}
}   // namespace f4m_1416108d0

// @f4 0x141610960
// <lambda_725dab737ecdd42544bc25696dabb612>::operator()   animationclipdatasingleton.cpp:246
namespace f4m_141610970 {
// src: reasoned names for the stream's state and close operation
namespace BSResource
{
class Stream
{
public:
    virtual ~Stream();
    virtual unsigned int DoOpen();
    virtual void DoClose();

    unsigned int fileSize;
    long flags;
};
}

// src: PC_PDB_2019 0x141b93840
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* pointer;
};

typedef BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> ResourceStreamPtr;

// src: reasoned names for binary stream members
class NiBinaryStream;
struct BinaryStreamOperations
{
    void (*destroy)(NiBinaryStream*);
    bool (*isValid)(const NiBinaryStream*);
};

class NiBinaryStream
{
public:
    const BinaryStreamOperations* operations;

    void* readFunction;
    void* writeFunction;
};

// src: PC_PDB_2019 0x141b93840
class BSResourceNiBinaryStream : public NiBinaryStream
{
public:
    unsigned int GetLine(char* line, unsigned int capacity, int delimiter);

    ResourceStreamPtr resource;
    void* buffer;
    uint64_t position;
    uint64_t bufferPosition;
};

// src: PC_PDB_2019 0x141b41ca0
class BSFixedString
{
public:
    const char* data;
};

// src: PC_PDB_2019 0x141616dd0
struct LoadedGraphData;

// src: reasoned names for the bucket chain and table storage
struct GraphEntry
{
    const char* key;
    const LoadedGraphData* value;
    GraphEntry* next;
};

extern GraphEntry DAT_14382b078;

struct GraphTableKernel
{
    unsigned int tableState;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    GraphEntry* endOfChain;
    void* allocator;
    GraphEntry* entries;

    GraphTableKernel() : capacity(0), freeCount(0), freeIndex(0), endOfChain(&DAT_14382b078), entries(0)
    {
    }
};

struct GraphTable
{
    uint64_t allocatorState;
    GraphTableKernel kernel;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(MemoryManager*, unsigned int*);

static inline MemoryManager& GetGameHeap()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct LoadedGraphData
{
    GraphTable clips;

    ~LoadedGraphData();

    static void* operator new(size_t size)
    {
        return GetGameHeap().Allocate(size, 0, false);
    }

    static void operator delete(void* graph)
    {
        GetGameHeap().Deallocate(graph, false);
    }
};

// src: reasoned names for the captured graph data and timestamp
struct LoadedGraphDataHash
{
    const char* path;
    uint64_t timestamp;
    uint64_t loadState;
    GraphTable graphs;
};

class ReadClipGeneratorData
{
public:
    int operator()(const FILETIME& arFileID, const ResourceStreamPtr& arspStream) const;

    const FILETIME& cachedFileID;
    LoadedGraphDataHash& loadedGraphs;
};

void BSResourceNiBinaryStream_ctor(BSResourceNiBinaryStream&, const ResourceStreamPtr&, bool, bool);
void BSResourceNiBinaryStream_dtor(BSResourceNiBinaryStream&);
void BSFixedString_ctor_2(BSFixedString&);
void BSFixedString_dtor(BSFixedString&);
void SaveLoadBinaryHelpers_LoadFixedString(BSResourceNiBinaryStream&, BSFixedString&);
void ReadClipGeneratorDataIntoHashBinary_f(unsigned int, BSResourceNiBinaryStream&, LoadedGraphData&);
void ReadClipGeneratorDataIntoHashPlainText_f(unsigned int, BSResourceNiBinaryStream&, LoadedGraphData&);

// src: PC_PDB_2019 0x141614740
struct NoOpPreviousValueFunctor {};
bool BSTScatterTableKernel_SetAt(GraphTableKernel*, GraphEntry*, unsigned int, const BSFixedString&,
                   const LoadedGraphData* const&, NoOpPreviousValueFunctor&);
void BSTScatterTableBase_Rehash(GraphTableKernel*);

// src: PC_PDB_2019 0x141b10830
namespace BSCRC32
{
void GenerateCRC(unsigned int& result, uint64_t value, unsigned int seed);
}

// src: PC_PDB_2019 0x141b13c20
namespace BSStringUtilities
{
char* Rstrip(char* text);
}

// src: PC_PDB_2019 0x141610970 (<lambda_725dab737ecdd42544bc25696dabb612>::operator(); closure type modeled as ReadClipGeneratorData)
int ReadClipGeneratorData::operator()(const FILETIME& arFileID, const ResourceStreamPtr& arspStream) const
{
    // Q14: Read the two halves of the incoming identifier before combining them.
    const unsigned long incomingLow = arFileID.dwLowDateTime;
    const unsigned long incomingHigh = arFileID.dwHighDateTime;
    const FILETIME& cached = cachedFileID;
    const unsigned long cachedHigh = cached.dwHighDateTime;
    const uint64_t fileID = (static_cast<uint64_t>(incomingHigh) << 32) | incomingLow;
    const uint64_t cachedID = (static_cast<uint64_t>(cachedHigh) << 32) | cached.dwLowDateTime;
    if (fileID != cachedID)
    {
        BSResourceNiBinaryStream stream;
        BSResourceNiBinaryStream_ctor(stream, arspStream, true, true);
        BSFixedString generatorDataFile;
        BSFixedString_ctor_2(generatorDataFile);
        LoadedGraphData* graph = new LoadedGraphData;
        if (graph)
        {
            const LoadedGraphData* ploadGraphTemp = graph;
            GraphTable* table = &loadedGraphs.graphs;
            NiBinaryStream& input = stream;
            bool inserted = false;

            if (input.operations->isValid(&input))
            {
                char line[1024];
                stream.GetLine(line, sizeof(line), '\n');
                BSStringUtilities::Rstrip(line);
                const unsigned int version = static_cast<unsigned int>(atoi(line + 1));
                if (version >= 4)
                    SaveLoadBinaryHelpers_LoadFixedString(stream, generatorDataFile);

                unsigned int insertCRC;
                GraphEntry* found = 0;
                if (table)
                {
                    unsigned int hash;
                    BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(generatorDataFile.data), 0);
                    GraphEntry* entries = table->kernel.entries;
                    if (entries)
                    {
                        GraphEntry* entry = &entries[(table->kernel.capacity - 1) & hash];
                        if (entry && entry->next)
                        {
                            do
                            {
                                if (entry->key == generatorDataFile.data)
                                {
                                    found = entry;
                                    break;
                                }
                                entry = entry->next;
                            } while (entry && entry != table->kernel.endOfChain);
                        }
                    }
                }

                if (!found)
                {
                    if (version >= 3)
                        ReadClipGeneratorDataIntoHashBinary_f(version, stream, *graph);
                    else
                        ReadClipGeneratorDataIntoHashPlainText_f(version, stream, *graph);

                    GraphTableKernel& kernel = loadedGraphs.graphs.kernel;
                    BSCRC32::GenerateCRC(insertCRC, reinterpret_cast<uint64_t>(generatorDataFile.data), 0);
                    const unsigned int hash = insertCRC;
                    NoOpPreviousValueFunctor previousValue;
                    while (!BSTScatterTableKernel_SetAt(&kernel, kernel.entries, hash, generatorDataFile, ploadGraphTemp, previousValue))
                        BSTScatterTableBase_Rehash(&kernel);
                    inserted = true;
                }
            }

            if (!inserted)
            {
                graph->~LoadedGraphData();
                GetGameHeap().Deallocate(graph, false);
            }
        }
        BSFixedString_dtor(generatorDataFile);
        BSResourceNiBinaryStream_dtor(stream);
    }

    BSResource::Stream* resource = arspStream.pointer;
    long flags;
    do
    {
        flags = resource->flags;
    } while (_InterlockedCompareExchange(&resource->flags, flags & ~0xE, flags) != flags);
    resource->DoClose();
    return 1;
}
}   // namespace f4m_141610970

// @f4 0x141610c60
// `anonymous namespace'::SetupInfoInHash   animationclipdatasingleton.cpp:906
namespace f4m_141610c70 {
// (anonymous namespace)::SetupInfoInHash (0x141610c70): builds a clip generator's data and files it under the
// generator's name, freeing any data filed there before.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return uiHash;
    }
};

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    __forceinline bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
__forceinline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}


template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};


// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

template <class Entry>
class BSTScatterTableScrapAllocator
{
};

template <class Key, class Value>
class BSTScrapHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                        public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                           BSTScatterTableDefaultHashPolicy<Key>,
                                                                           BSTScatterTableScrapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                           8> >
{
};

template <class T1, class T2>
struct BSTTuple;

// A name owned by clip generator data; released through the engine's BSFixedString destructor.
class OwnedName : public BSFixedString
{
public:
    ~OwnedName() { BSFixedString_dtor(); }

    void BSFixedString_dtor();   // BSFixedString::~BSFixedString()
};

class ClipGeneratorData
{
public:
    static ClipGeneratorData* Create(const BSFixedString& arBoundAnimationName, const BSTScrapHashMap<BSFixedString, BSTTuple<float, bool> >& arEventsMap,
                                     float afSpeedMult, float afStartCropTime, bool abMirrored, bool abDynamic);

    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    OwnedName kBoundAnimationName;  // 00
};

// src: PC_PDB_2019 0x141610c70
void SetupInfoInHash(const BSFixedString& arGeneratorNameC, const BSFixedString& arBoundAnimationNameC,
                     const BSTScrapHashMap<BSFixedString, BSTTuple<float, bool> >& arEventsMapC, float aSpeedMultC, float aStartCropTimeC,
                     bool aMirrored, bool aDynamic, BSTHashMap<BSFixedString, const ClipGeneratorData*>& arClipGeneratorData)
{
    const BSFixedString* const& rpName = &arGeneratorNameC;
    const ClipGeneratorData* pclipGeneratorData = ClipGeneratorData::Create(arBoundAnimationNameC, arEventsMapC, aSpeedMultC, aStartCropTimeC, aMirrored, aDynamic);
    const ClipGeneratorData* pOld;
    if (arClipGeneratorData.GetValue(*rpName, pOld) && pOld)
        delete pOld;
    arClipGeneratorData.SetAt(*rpName, pclipGeneratorData);
}
}   // namespace f4m_141610c70

// @f4 0x1416127a0
// <lambda_e9eb76da50cbe12f17b020bdc251ad1b>::operator()   animationclipdatasingleton.cpp:1260
namespace f4m_1416127b0 {
extern "C" {
uint32_t ArrayPartitionRecursive(void* array, void* functor, uint32_t begin, uint32_t end);
void ArrayQuickSortRecursive_f(void* array, void* functor, uint32_t begin, uint32_t end);
}

struct SortArray {
    void* vtable;
    void* data;
    uint32_t num;
    uint32_t max;
    uint32_t size;
    unsigned char reserved[0x34];
};

struct SortOwner {
    unsigned char prefix[0x50];
    SortArray array;
};

uint32_t lambda_e9eb76da_op_call(void* context, SortOwner* owner)
{
    (void)context;
    SortArray* array = &owner->array;
    uint32_t count = array->size;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            char functor;
            uint32_t pivot = ArrayPartitionRecursive(array, &functor, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_f(array, &functor, 0, pivot - 1);
            if (pivot < array->size - 1)
                ArrayQuickSortRecursive_f(array, &functor, pivot + 1, last);
        }
    }
    return 1;
}
}   // namespace f4m_1416127b0

// @f4 0x141612870
// <lambda_aa190929fd3c3d4cf66e928ba4922402>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141612880 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_aa190929_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141612880

// @f4 0x141612900
// <lambda_0a80c5f00625e0fdb312cf4938f9bda7>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141612910 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_0a80c5f0_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141612910

// @f4 0x141612950
// <lambda_0a80c5f00625e0fdb312cf4938f9bda7>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141612960 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_0a80c5f0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141612960

// @f4 0x1416129b0
// BSTInterpolatorData<NiPoint3>::BSTInterpolatorData<NiPoint3><BSScrapArrayAllocator>   bslinearinterpolator.h:59
namespace f4m_1416129c0 {
extern "C" unsigned char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

extern "C" void MemoryManager_UpdateInitState(void* initState, unsigned int* fence);
extern "C" void* MemoryManager_Allocate(void* manager, size_t size, unsigned int flags, bool clear);
extern "C" unsigned short BSUtilities_ConvertFloatToHalf(float value);

struct NiPoint3Data {
    float x;
    float y;
    float z;
    NiPoint3Data& operator=(const NiPoint3Data& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

struct AnimTupleData {
    float time;
    NiPoint3Data point;
};

struct AnimArrayData {
    char reserved0[8];
    AnimTupleData* pBuffer;
    char reserved1[8];
    unsigned int iSize;
};

struct InterpolatorData {
    uintptr_t InterpolatorDataA;
    unsigned int uiSize;
};

// BSTInterpolatorData<NiPoint3> constructor  // src: PDB 1.10.155
InterpolatorData* BSTInterpolatorData_ctor(InterpolatorData* thisPtr, const AnimArrayData* arDataA, bool abZeroBased)
{
    unsigned int i = 0;
    thisPtr->InterpolatorDataA = 0;
    unsigned int count = arDataA->iSize;
    thisPtr->uiSize = count;
    if (count == 0)
        return thisPtr;

    size_t allocSize = (size_t)count * 14;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    char* buffer = (char*)MemoryManager_Allocate(&DAT_1438cc980, allocSize, 0, false);
    thisPtr->InterpolatorDataA = (uintptr_t)buffer;

    uintptr_t base = (uintptr_t)buffer & ~(uintptr_t)1;
    NiPoint3Data* points = (NiPoint3Data*)base;
    uint16_t* halfTimes = (uint16_t*)(base + (size_t)thisPtr->uiSize * 12);

    for (; i < thisPtr->uiSize; ++i) {
        halfTimes[i] = BSUtilities_ConvertFloatToHalf(arDataA->pBuffer[i].time);
        points[i] = arDataA->pBuffer[i].point;
    }

    if (abZeroBased) {
        if ((*(unsigned char*)&thisPtr->InterpolatorDataA & 1) == 0) {
            ++thisPtr->InterpolatorDataA;
            return thisPtr;
        }
        return thisPtr;
    }
    return thisPtr;
}
}   // namespace f4m_1416129c0

// @f4 0x141612ad0
// BSTInterpolatorData<NiQuaternion>::BSTInterpolatorData<NiQuaternion><BSScrapArrayAllocator>   bslinearinterpolator.h:59
namespace f4m_141612ae0 {
extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
    void MemoryManager_UpdateInitState(char*, unsigned int*);
    unsigned short BSUtilities_ConvertFloatToHalf(float);
}

class NiQuaternion
{
public:
    float x, y, z, w;
};

template <class T, class A>
struct BSTTuple
{
    T fTime;
    A value;
};

class BSScrapArrayAllocator
{
public:
    char pad0[8];
    void* data;      // +0x08 -> element array
    char pad1[8];
};  // 0x18

// BSTArray<T, Alloc> is deliberately left undefined in BSTArray.h; define it
// here with the PDB layout: BSScrapArrayAllocator at +0, BSTArrayBase at +0x18.
template <class T, class Alloc>
class BSTArray : public BSScrapArrayAllocator, public BSTArrayBase
{
};

template <class T>
class BSTInterpolatorData
{
public:
    char* InterpolatorDataA;   // +0x00
    unsigned int uiSize;       // +0x08
    template <class Alloc>
    BSTInterpolatorData(BSTArray<BSTTuple<float,T>, Alloc> const& arDataA, bool abZeroBased);
};

// src: PC_PDB_2019 0x141612ae0
template <class T> template <class Alloc>
BSTInterpolatorData<T>::BSTInterpolatorData(BSTArray<BSTTuple<float,T>, Alloc> const& arDataA, bool abZeroBased)
{
    unsigned int i = 0;
    InterpolatorDataA = 0;
    unsigned int n = arDataA.size;
    uiSize = n;
    if (n == 0)
        return;

    size_t bytes = (size_t)n * 18;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    unsigned __int64 raw = (unsigned __int64)((MemoryManager*)DAT_1438cc980)->Allocate(bytes, 0, false);

    unsigned int count = uiSize;
    unsigned __int64 base = raw & ~1ull;
    InterpolatorDataA = (char*)raw;
    unsigned __int64 times = base + (unsigned __int64)count * 16;
    if (count != 0)
    {
        for (i = 0; i < uiSize; ++i)
        {
            ((unsigned short*)times)[i] = BSUtilities_ConvertFloatToHalf(((BSTTuple<float,T> const*)arDataA.data)[i].fTime);
            ((T*)base)[i] = ((BSTTuple<float,T> const*)arDataA.data)[i].value;
        }
    }
    if (abZeroBased)
    {
        if ((*(unsigned char*)&InterpolatorDataA & 1) == 0)
            ++*(unsigned __int64*)&InterpolatorDataA;
    }
}

template BSTInterpolatorData<NiQuaternion>::BSTInterpolatorData(BSTArray<BSTTuple<float, NiQuaternion>, BSScrapArrayAllocator> const&, bool);
}   // namespace f4m_141612ae0

// @f4 0x141612bf0
// BSTArray<BSTTuple<float,BSFixedString>,BSScrapArrayAllocator>::Add<float,BSFixedString const &>   bstarray.inl:641
namespace f4m_141612c00 {
// The engine's fixed string; only its copy constructor is needed here.
// src: modding community (BSFixedString)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& rhs) throw();

    void* m_pData;  // 0x00
};

// The element stored in the array.  src: reasoned name
struct NamedValue
{
    NamedValue(float value, const BSFixedString& name) : m_fValue(value), m_kName(name) {}

    float m_fValue;           // 0x00
    BSFixedString m_kName;    // 0x08
};

// The scrap-backed allocator embedded in the array.  src: reasoned name
struct ScrapAllocator
{
    void* m_pHeap;        // 0x00
    void* m_pData;        // 0x08
    uint32_t m_uCapacity; // 0x10
};

// The array itself: allocator followed by the element count.  src: reasoned name
struct NamedValueArray
{
    ScrapAllocator m_kAllocator;  // 0x00
    BSTArrayBase m_kBase;         // 0x18
};

// The stack functor used for one insertion.  src: reasoned name
struct ScrapFunctor
{
    void* m_pVtable;               // 0x00
    ScrapAllocator* m_pAllocator;  // 0x08
};

extern "C" char DAT_142c49db8[];  // BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vtable
extern "C" char DAT_142c496c8[];  // BSTArrayBase::IAllocatorFunctor vtable

// src: reasoned name — appends a named value to the array.
uint32_t BSTArray_Add(NamedValueArray* self, float value, const BSFixedString* name)
{
    uint32_t capacity = self->m_kAllocator.m_uCapacity;

    ScrapFunctor functor;
    functor.m_pAllocator = &self->m_kAllocator;
    functor.m_pVtable = DAT_142c49db8;

    float stored = value;
    uint32_t index = self->m_kBase.AddUninitialized(
        *(BSTArrayBase::IAllocatorFunctor*)&functor, capacity, sizeof(NamedValue));

    functor.m_pVtable = DAT_142c496c8;

    if (index != 0xffffffffu)
    {
        NamedValue* element = (NamedValue*)((char*)self->m_kAllocator.m_pData + index * sizeof(NamedValue));
        if (element)
            new (element) NamedValue(stored, *name);
    }

    return index;
}
}   // namespace f4m_141612c00

// @f4 0x141612c80
// BSTArray<`anonymous namespace'::AnimBoundDataTemp,BSScrapArrayAllocator>::Add<char const *,float,BSScrapArray<BSTTuple<float,NiPoint3> > &,BSScrapArray<BSTTuple<float,NiQuaternion> > &,BSScrapArray<BS   bstarray.inl:677
namespace f4m_141612c90 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    int m10; // +0x10
    uint8_t pad14[0x4];
    unsigned char m18; // +0x18
};

struct StackObj40
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c49db8[];
void* BSTArray_ConstructItems(void*, int, int, void*, float, void*, void*, void*);
int BSTArrayBase_AddUninitialized(void*, void*, int, int);

int BSTArray_Add_2(Object* apArg1, void* apArg2, float apArg3, void* apArg4, void* apArg5, void* apArg6)
{
    StackObj40 tmp;
    int value = apArg1->m10;
    tmp.m8 = apArg1;
    tmp.m0 = DAT_142c49db8;
    int result = BSTArrayBase_AddUninitialized(&apArg1->m18, &tmp, value, 0x70);
    if (result != -1)
    {
        BSTArray_ConstructItems(apArg1, result, 1, apArg2, apArg3, apArg4, apArg5, apArg6);
    }
    return result;
}
}   // namespace f4m_141612c90

// @f4 0x141612d30
// AllocateSufficient<`anonymous namespace'::AnimBoundDataTemp,BSScrapArrayAllocator>   bstarrayalg.h:162
namespace f4m_141612d40 {
struct Anonymous_namespace_AnimBoundDataTemp;  // `anonymous_namespace'::AnimBoundDataTemp
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<`anonymous_namespace'::AnimBoundDataTemp, BSScrapArrayAllocator>
struct Anonymous_namespace_AnimBoundDataTempArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    
};

// Grows the block so that count more items fit.  src: modding community (Buffout 4 PDB)
void AllocateSufficient(Anonymous_namespace_AnimBoundDataTempArrayScrap& array, uint32_t count)
{
    uint32_t needed = array.size + count;
    if (needed > array.capacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array);
        BSTArrayBase_SetAllocSize(array, allocator, array.capacity, needed, 112  /* sizeof(`anonymous_namespace'::AnimBoundDataTemp) */);
    }
}
}   // namespace f4m_141612d40

// @f4 0x141612ec0
// ArrayQuickSortRecursive<BSTTuple<float,BSFixedString>,TupleUtils::FirstObjectSortingFunctor<float,BSFixedString>,BSScrapArrayAllocator>   bstarrayalg.inl:75
namespace f4m_141612ed0 {
struct SortArray_141612ed0
{
    char pad00[0x18];
    uint32_t size;              // 0x18
};

uint32_t ArrayPartitionRecursive(SortArray_141612ed0* array, void* compare, uint32_t low, uint32_t high);

// Quicksort of [low, high]: partitions with ArrayPartitionRecursive, recurses on the left part and loops on the right.
void ArrayQuickSortRecursive_f(SortArray_141612ed0* array, void* compare, uint32_t low, uint32_t high)
{
    while (low < high)
    {
        uint32_t pivot = ArrayPartitionRecursive(array, compare, low, high);
        if (pivot)
            ArrayQuickSortRecursive_f(array, compare, low, pivot - 1);
        if (pivot >= array->size - 1)
            break;
        low = pivot + 1;
    }
}
}   // namespace f4m_141612ed0

// @f4 0x141612f50
// BSLinearInterpolate<NiPoint3,DefaultPlusAndMultiplyCalculationPolicy<NiPoint3> >   bslinearinterpolator.h:164
namespace f4m_141612f60 {
struct Point3 {
    float x, y, z;
    Point3 &operator=(const Point3 &p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
    void scale(float n) {
        x *= n;
        y *= n;
        z *= n;
    }
    Point3 operator*(float n) const {
        Point3 result = {x * n, y * n, z * n};
        return result;
    }
    void add(const Point3 &p) {
        x += p.x;
        y += p.y;
        z += p.z;
    }
};
extern float BSUtilities_ConvertHalfToFloat(unsigned short value);
extern const Point3 NiPoint3_ZERO;
struct PointTrack {
    uintptr_t taggedPoints;
    unsigned count;
    bool startsAtZero() const { return (taggedPoints & 1) != 0; }
    bool valid() const { return count > static_cast<unsigned>(!startsAtZero()); }
    const Point3 *points() const {
        return reinterpret_cast<const Point3 *>(taggedPoints & ~uintptr_t(1));
    }
    const unsigned short *times() const {
        return reinterpret_cast<const unsigned short *>(points() + count);
    }
    float lastTime() const { return count ? BSUtilities_ConvertHalfToFloat(times()[count - 1]) : 0.0f; }
    float timeAt(unsigned i) const { return count ? BSUtilities_ConvertHalfToFloat(times()[i]) : 0.0f; }
    const Point3 &point(unsigned i) const { return valid() ? points()[i] : NiPoint3_ZERO; }
};
struct PointInterpolator {
    void operator()(Point3 &result, const Point3 &left, const Point3 &right, float t) const {
        result = left;
        result.scale(1.0f - t);
        result.add(right * t);
    }
};
void BSLinearInterpolate_f(const PointTrack *track, float time, Point3 &out,
                   const PointInterpolator &interpolate) {
    if (!track->valid())
        return;
    const unsigned short *times = track->times();
    bool zeroStart = track->startsAtZero();
    float low = !zeroStart ? track->timeAt(0) : 0.0f;
    float high = track->lastTime();
    time = time > high ? high : (time >= low ? time : low);
    bool found = false;
    unsigned index = 0;
    float end = 0;
    while (!found) {
        if (index >= track->count)
            break;
        end = BSUtilities_ConvertHalfToFloat(times[index]);
        found = end >= time;
        ++index;
    }
    if (found) {
        if (--index == 0 && !zeroStart) {
            out = track->point(0);
        } else {
            float fraction = 1.0f;
            float start = index ? BSUtilities_ConvertHalfToFloat(times[index - 1]) : 0.0f;
            float interval = end - start;
            if (interval > FLT_EPSILON)
                fraction = (time - start) / interval;
            const Point3 *points = track->points();
            interpolate(out, index == 0 ? NiPoint3_ZERO : points[index - 1], points[index],
                        fraction);
        }
    } else {
        out = track->point(track->count - 1);
    }
}
}   // namespace f4m_141612f60

// @f4 0x1416131c0
// BSLinearInterpolate<NiQuaternion,`anonymous namespace'::SlerpCalculationPolicy>   bslinearinterpolator.h:164
namespace f4m_1416131d0 {
class NiQuaternion
{
public:
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
    void Slerp(float, const NiQuaternion&, const NiQuaternion&);
};

extern NiQuaternion NiQuaternion_IDENTITY;
extern float DAT_142c48d60;
extern float DAT_142c4b18c;

extern "C" float BSUtilities_ConvertHalfToFloat(unsigned short);

template<class T>
class BSTInterpolatorData
{
public:
    uintptr_t InterpolatorDataA;
    unsigned int uiSize;
};

struct SlerpCalculationPolicy
{
};

// src: PC_PDB_2019 0x1416131d0
void BSLinearInterpolate(const BSTInterpolatorData<NiQuaternion>& arData, float afTime, NiQuaternion& arOutData, const SlerpCalculationPolicy& arFunctor)
{
    unsigned char flag = *(const unsigned char*)&arData;
    unsigned int count = arData.uiSize;
    float time = afTime;
    unsigned char invFlag = (unsigned char)~flag;
    unsigned int extra = (unsigned int)(invFlag & 1);
    if (count <= extra)
        return;

    uintptr_t base = arData.InterpolatorDataA & ~uintptr_t(1);
    uintptr_t timeBase = base + ((uint64_t)count << 4);
    float first;
    if (!(flag & 1) && count)
        first = BSUtilities_ConvertHalfToFloat(*(const unsigned short*)timeBase);
    else
        first = 0.0f;

    float last;
    if (arData.uiSize)
    {
        uintptr_t lastBase = (arData.InterpolatorDataA & ~uintptr_t(1)) + ((uint64_t)arData.uiSize << 4);
        last = BSUtilities_ConvertHalfToFloat(*(const unsigned short*)(lastBase + (uint64_t)(arData.uiSize - 1) * 2));
    }
    else
        last = 0.0f;

    if (time > last)
        time = last;
    else if (!(time >= first))
        time = first;

    bool found = false;
    unsigned int index = 0;
    float endTime = 0.0f;
search_loop:
    if (index >= arData.uiSize)
        goto search_done;
    endTime = BSUtilities_ConvertHalfToFloat(*(const unsigned short*)(timeBase + (uint64_t)index * 2));
    found = endTime >= time;
    ++index;
    if (!found)
        goto search_loop;
search_done:

    if (found)
    {
        --index;
        if (index == 0 && !(flag & 1))
        {
            const NiQuaternion* source;
            unsigned char localFlag = *(const unsigned char*)&arData;
            unsigned char invertedFlag = (unsigned char)~localFlag;
            unsigned int required = (unsigned int)(invertedFlag & 1);
            if (arData.uiSize > required)
                source = (const NiQuaternion*)(arData.InterpolatorDataA & ~uintptr_t(1));
            else
                source = &NiQuaternion_IDENTITY;
            arOutData.m_fW = source->m_fW;
            arOutData.m_fX = source->m_fX;
            arOutData.m_fY = source->m_fY;
            arOutData.m_fZ = source->m_fZ;
        }
        else
        {
            float fraction = DAT_142c48d60;
            float startTime = 0.0f;
            if (index)
                startTime = BSUtilities_ConvertHalfToFloat(*(const unsigned short*)(timeBase + (uint64_t)(index - 1) * 2));
            float delta = endTime - startTime;
            if (delta > DAT_142c4b18c)
                fraction = (time - startTime) / delta;

            uintptr_t localBase = arData.InterpolatorDataA & ~uintptr_t(1);
            const NiQuaternion* from;
            if (index == 0)
                from = &NiQuaternion_IDENTITY;
            else
                from = (const NiQuaternion*)localBase + (index - 1);
            const NiQuaternion* to = (const NiQuaternion*)localBase + index;
            arOutData.Slerp(fraction, *from, *to);
        }
    
    }
    else
    {
        const NiQuaternion* source;
        unsigned char localFlag = *(const unsigned char*)&arData;
        unsigned char invertedFlag = (unsigned char)~localFlag;
        unsigned int required = (unsigned int)(invertedFlag & 1);
        if (arData.uiSize > required)
        {
            unsigned int lastIndex = arData.uiSize - 1;
            source = (const NiQuaternion*)(arData.InterpolatorDataA & ~uintptr_t(1)) + lastIndex;
        }
        else
            source = &NiQuaternion_IDENTITY;
        arOutData.m_fW = source->m_fW;
        arOutData.m_fX = source->m_fX;
        arOutData.m_fY = source->m_fY;
        arOutData.m_fZ = source->m_fZ;
    
    }

}
}   // namespace f4m_1416131d0

// @f4 0x141613490
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BoundAnimationData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:606
namespace f4m_1416134a0 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (dtor name)
class BSFixedString {
public:
    BSFixedString(const char* string);
    ~BSFixedString();
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ScatterTableEntry1416134a0
{
    BSFixedString key;
    uint64_t value;
    ScatterTableEntry1416134a0* next;
};

struct ScatterTable1416134a0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1416134a0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks and destroys the entry)
bool ScatterTable_Remove_1416134a0(ScatterTable1416134a0* table, ScatterTableEntry1416134a0* entries, uint32_t hash, const BSFixedString* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1416134a0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1416134a0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry1416134a0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        entry->key.~BSFixedString();
                    } else {
                        entry->next = 0;
                        entry->key.~BSFixedString();
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1416134a0

// @f4 0x1416135e0
// BSTArray<BSTTuple<float,BSFixedString>,BSScrapArrayAllocator>::ConstructItems<float,BSFixedString const &>   bstarray.inl:1366
namespace f4m_1416135f0 {
struct StringPoolEntry;

struct FixedString
{
    StringPoolEntry* entry;
};

FixedString* BSFixedString_ctor_3(FixedString* destination, const FixedString& source);

struct NamedWeight
{
    float weight;
    FixedString name;
};

struct NamedWeightArray
{
    const void* allocator;
    NamedWeight* entries;
};

void BSTArray_ConstructItems_2(NamedWeightArray* array, uint32_t startIndex, uint32_t count,
                   float weight, const FixedString& name)
{
    NamedWeight* current = array->entries + startIndex;
    if (count)
    {
        size_t remaining = count;
        do
        {
            if (current)
            {
                current->weight = weight;
                BSFixedString_ctor_3(&current->name, name);
            }
            ++current;
        } while (--remaining);
    }
}
}   // namespace f4m_1416135f0

// @f4 0x141613920
// BSTArray<`anonymous namespace'::AnimBoundDataTemp,BSScrapArrayAllocator>::ForEach<<lambda_e9eb76da50cbe12f17b020bdc251ad1b> >   bstarray.h:700
namespace f4m_141613930 {
struct SortedEntryCompare {};

struct SortedEntryList;

uint32_t ArrayPartitionRecursive(SortedEntryList* list, SortedEntryCompare& compare, uint32_t lo, uint32_t hi);  // partition
void ArrayQuickSortRecursive_f(SortedEntryList* list, SortedEntryCompare& compare, uint32_t lo, uint32_t hi);      // quicksort

// A list with an 8-byte header and a BSTArray of entries, kept sorted in place.
struct SortedEntryList {
    void* header;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;


    void QuickSort(SortedEntryCompare& compare, uint32_t lo, uint32_t hi)
    {
        if (lo < hi) {
            uint32_t pivot = ArrayPartitionRecursive(this, compare, lo, hi);
            if (pivot > lo)
                ArrayQuickSortRecursive_f(this, compare, lo, pivot - 1);
            if (pivot < base.size - 1)
                ArrayQuickSortRecursive_f(this, compare, pivot + 1, hi);
        }
    }

    void Sort(SortedEntryCompare& compare)
    {
        if (base.size > 1)
            QuickSort(compare, 0, base.size - 1);
    }
};

struct SortedEntryGroup {
    char data[0x50];
    SortedEntryList list;
};

struct SortedEntryGroupIterator {
    SortedEntryGroupIterator(SortedEntryGroup* p) : p(p) {}
    bool operator!=(const SortedEntryGroupIterator& other) const { return p != other.p; }
    void operator++() { ++p; }
    SortedEntryGroup& operator*() const { return *p; }
    SortedEntryGroup* p;
};

struct SortedEntryGroupArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    SortedEntryGroupIterator begin() const
    {
        return SortedEntryGroupIterator(base.size == 0 ? 0 : static_cast<SortedEntryGroup*>(allocator.data));
    }
    SortedEntryGroupIterator end() const
    {
        return SortedEntryGroupIterator(base.size == 0 ? 0 : static_cast<SortedEntryGroup*>(allocator.data) + base.size);
    }
};

struct SortedEntryGroupOwner {
    void* vtable;
    SortedEntryGroupArray groups;

    int SortAll();
};

// src: reasoned name (sorts the entry list of every group; always succeeds)
int SortedEntryGroupOwner::SortAll()
{
    SortedEntryCompare compare;
    for (SortedEntryGroup& group : groups) {
        group.list.Sort(compare);
    }
    return 1;
}
}   // namespace f4m_141613930

// @f4 0x1416139e0
// BSTScatterTableKernel<BSTScatterTableTraits<SubgraphIdentifier,SubgraphClipData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:342
namespace f4m_1416139f0 {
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
}   // namespace f4m_1416139f0

// @f4 0x141613a50
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BoundAnimationData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:342
namespace f4m_141613a60 {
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

bool BSTScatterTableKernel_GetAt_2(HashMapCtl* map, BucketNode** table, unsigned int want,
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
}   // namespace f4m_141613a60

// @f4 0x141613ac0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,LoadedGraphData const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:342
namespace f4m_141613ad0 {
struct HashNode
{
    uint64_t key;
    uint64_t value;
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t bucketCount;
    uint8_t unknown008[8];
    HashNode* endMarker;
};

bool BSTScatterTableKernel_GetAt_3(HashTable* table, HashNode* buckets, uint32_t index, uint64_t* key, uint64_t* valueOut)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint64_t slot = (uint64_t)(table->bucketCount - 1) & index;
        HashNode* node = &buckets[slot];
        if (node != NULL && node->next != NULL)
        {
            uint64_t searchKey = *key;
            do
            {
                if (node->key == searchKey)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->endMarker);
        }
    }
    bool result = (found != NULL);
    if (result)
        *valueOut = found->value;
    return result;
}
}   // namespace f4m_141613ad0

// @f4 0x141613b30
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,ClipGeneratorData const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:342
namespace f4m_141613b40 {
struct HashNode
{
    uint64_t key;
    uint64_t value;
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t bucketCount;
    uint8_t unknown008[8];
    HashNode* endMarker;
};

bool BSTScatterTableKernel_GetAt_4(HashTable* table, HashNode* buckets, uint32_t index, uint64_t* key, uint64_t* valueOut)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint64_t slot = (uint64_t)(table->bucketCount - 1) & index;
        HashNode* node = &buckets[slot];
        if (node != NULL && node->next != NULL)
        {
            uint64_t searchKey = *key;
            do
            {
                if (node->key == searchKey)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->endMarker);
        }
    }
    bool result = (found != NULL);
    if (result)
        *valueOut = found->value;
    return result;
}
}   // namespace f4m_141613b40

// @f4 0x141613ba0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,LoadedGraphData const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:342
namespace f4m_141613bb0 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_141613bb0
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_GetAt_5(HashTableHeader_141613bb0* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_141613bb0

// @f4 0x141613c10
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTTuple<float,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterT   bstscattertable.h:342
namespace f4m_141613c20 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_141613c20
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_GetAt_6(HashTableHeader_141613c20* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_141613c20

// @f4 0x141613c80
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:342
namespace f4m_141613c90 {
struct FixedStringLookupValue {
    const char* data;
};

struct FixedStringLookupEntry {
    FixedStringLookupValue key;
    FixedStringLookupValue value;
    FixedStringLookupEntry* next;
};

struct FixedStringLookupTable {
    uint32_t unknown00;
    uint32_t capacity;
    uint32_t unknown08;
    uint32_t unknown0c;
    FixedStringLookupEntry* chainEnd;
};

void BSFixedString_op_assign(FixedStringLookupValue* destination, const FixedStringLookupValue* source);

// src: reasoned name from locating the interned string key and copying the value.
bool FindFixedStringScatterValue(const FixedStringLookupTable* table, const FixedStringLookupEntry* entries,
                                 uint32_t hash, const FixedStringLookupValue& key, FixedStringLookupValue& value)
{
    const FixedStringLookupEntry* match = nullptr;
    if (entries) {
        const FixedStringLookupEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            const char* searchKey = key.data;
            do {
                if (entry->key.data == searchKey) {
                    match = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }

    const bool found = match != nullptr;
    if (found) {
        BSFixedString_op_assign(&value, &match->value);
    }
    return found;
}
}   // namespace f4m_141613c90

// @f4 0x141613cf0
// BSTScatterTableBase<BSTScatterTableTraits<SubgraphIdentifier,SubgraphClipData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:962
namespace f4m_141613d00 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_141613d00

// @f4 0x141613db0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BoundAnimationData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:962
namespace f4m_141613dc0 {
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
}   // namespace f4m_141613dc0

// @f4 0x141613e70
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,LoadedGraphData const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:962
namespace f4m_141613e80 {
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
}   // namespace f4m_141613e80

// @f4 0x141613f30
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,ClipGeneratorData const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:962
namespace f4m_141613f40 {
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
void BSTScatterTableBase_KillTable_4(Container* container, void (*callback)(Slot*, void**), bool release)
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
}   // namespace f4m_141613f40

// @f4 0x141613ff0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTTuple<float,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTab   bstscattertable.h:962
namespace f4m_141614000 {
struct Entry {
    void* name;
    uint64_t value;
    void* object;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

typedef void (*Callback)(Entry* entry, uint64_t* value);

extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSFixedString_dtor(Entry* entry);

// Runs a callback on each live entry, releases it and optionally frees the entry storage.
void BSTScatterTableBase_KillTable_5(Table* table, Callback callback, bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->object) {
                    callback(entry, &entry->value);
                    entry->object = 0;
                    BSFixedString_dtor(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            ScrapHeap_Deallocate(table->allocator, table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_141614000

// @f4 0x141614090
// BSTScatterTableBase<BSTScatterTableTraits<SubgraphIdentifier,SubgraphClipData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:962
namespace f4m_1416140a0 {
// One 0x18-byte element of the container's entry array.
struct Entry {
    void* unk00;
    void* object;
    void* valid;
};

// The container object whose entries are released.
struct Container {
    uint32_t unk00;
    uint32_t count;
    uint32_t field08;
    uint32_t field0C;
    uint8_t pad[0x10];
    Entry* entries;
};

extern "C" {
    void BSContainer_HashMapDeleter_op_call(void* arg, Entry* entry, void* object);
    void MemoryManager_UpdateInitState(void* manager, void* state);
    void MemoryManager_Deallocate(void* manager, void* block, void* flags);
}

extern uint32_t DAT_1438cce00;
extern void* DAT_1438cc980;

void BSTScatterTableBase_KillTable_6(Container* self, void* arg, bool releaseStorage)
{
    Entry* entry = self->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = self->count;
        if (remaining != 0)
        {
            do
            {
                --remaining;
                if (entry->valid != nullptr)
                {
                    BSContainer_HashMapDeleter_op_call(arg, entry, entry->object);
                    entry->valid = nullptr;
                }
                ++entry;
            } while (remaining != 0);
        }

        if (releaseStorage)
        {
            entry = self->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, entry, nullptr);
            self->count = 0;
            self->entries = nullptr;
        }
    }
    else
    {
        self->count = 0;
    }

    uint32_t n = self->count;
    self->field08 = n;
    self->field0C = n;
}
}   // namespace f4m_1416140a0

// @f4 0x141614150
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,LoadedGraphData const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:962
namespace f4m_141614160 {
// The engine's fixed string (only its destructor is needed here).  src: reasoned name
class BSFixedString
{
public:
    ~BSFixedString();

    void* m_pData;  // 0x00
};

extern "C" uint8_t DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;

extern "C" void MemoryManager_UpdateInitState(void* pObject, uint32_t* puiState);

inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return (MemoryManager*)DAT_1438cc980;
}

// Cleans the nested table held by an entry.  src: reasoned name
extern "C" void LoadedGraphData_dtor(void* pObject);

// One table entry.  src: reasoned name
struct Element
{
    BSFixedString m_kName;   // 0x00
    void* m_pObject;         // 0x08
    void* m_pValid;          // 0x10
};

// The table.  src: reasoned name
struct Container
{
    uint8_t m_auUnk000[0x04];
    uint32_t m_uiCount;      // 0x04
    uint32_t m_uiCount8;     // 0x08
    uint32_t m_uiCountC;     // 0x0c
    uint8_t m_auUnk010[0x10];
    Element* m_pData;        // 0x20

    void Clear(void* pUnused, bool bFree);
};

// Clears the table, optionally freeing its block.  src: reasoned name
void Container::Clear(void* pUnused, bool bFree)
{
    Element* pElement = this->m_pData;
    if (pElement != NULL)
    {
        uint32_t i = this->m_uiCount;
        while (i--)
        {
            if (pElement->m_pValid != NULL)
            {
                void* pObject = pElement->m_pObject;
                if (pObject != NULL)
                {
                    LoadedGraphData_dtor(pObject);
                    GetMemoryManager()->Deallocate(pObject, false);
                }
                pElement->m_pValid = NULL;
                pElement->m_kName.~BSFixedString();
            }
            ++pElement;
        }
        if (bFree)
        {
            Element* pData = this->m_pData;
            GetMemoryManager()->Deallocate(pData, false);
            this->m_uiCount = 0;
            this->m_pData = NULL;
        }
    }
    else
    {
        this->m_uiCount = 0;
    }
    this->m_uiCount8 = this->m_uiCount;
    this->m_uiCountC = this->m_uiCount;
}
}   // namespace f4m_141614160

// @f4 0x141614250
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,ClipGeneratorData const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:962
namespace f4m_141614260 {
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, ClipGeneratorData const *, ...>, 8>
//     ::KillTable<BSContainer::HashMapDeleter<BSFixedString, ClipGeneratorData const *> >
// src: PDB 1.10.155

// BSFixedString holds a reference-counted string pointer. // src: PDB 1.10.155
struct KillTableFixedString
{
    const char *data;
};

// ClipGeneratorData begins with its BoundAnimationName. // src: PDB 1.10.155
struct KillTableFixedStringValue
{
    KillTableFixedString BoundAnimationName;
};

// BSTScatterTableEntry<BSFixedString, ClipGeneratorData const *, BSTScatterTableDefaultKVStorage>
// src: PDB 1.10.155
struct KillTableEntry
{
    KillTableFixedString Key;              // +0
    const KillTableFixedStringValue *Value; // +8
    KillTableEntry *pNext;                 // +0x10
};

// The scatter table base for this instantiation. // src: PDB 1.10.155
struct KillTableScatterTable
{
    char pad_0;                       // +0
    unsigned int uiSize;              // +4
    unsigned int uiFree;              // +8
    unsigned int uiLastFree;          // +0xC
    void *pTerminator;                // +0x10
    char pad_18[8];                   // +0x18
    KillTableEntry *pTable;           // +0x20
};

extern unsigned char DAT_1438cc980[]; // MemoryManager::Instance storage // src: PDB 1.10.155
extern unsigned DAT_1438cce00;        // MemoryManager init fence // src: PDB 1.10.155

void __fastcall BSFixedString_dtor(const KillTableFixedString *str); // BSFixedString::~BSFixedString // src: PDB 1.10.155
void __fastcall MemoryManager_UpdateInitState(unsigned char *buffer, unsigned *fence); // MemoryManager::UpdateInitState // src: PDB 1.10.155
void __fastcall MemoryManager_Deallocate(unsigned char *buffer, const void *ptr, bool b); // MemoryManager::Deallocate // src: PDB 1.10.155

void __fastcall BSTScatterTableBase_KillTable_7(KillTableScatterTable *table, void *functor, bool abFreeMemory)
{
    KillTableEntry *pTable = table->pTable;
    if (pTable != nullptr)
    {
        unsigned int i = table->uiSize;
        for (; i != 0; ++pTable)
        {
            --i;
            if (pTable->pNext != nullptr)
            {
                const KillTableFixedStringValue *Value = pTable->Value;
                if (Value != nullptr)
                {
                    BSFixedString_dtor(&Value->BoundAnimationName);
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(DAT_1438cc980, Value, false);
                }
                pTable->pNext = nullptr;
                BSFixedString_dtor(&pTable->Key);
            }
        }
        if (abFreeMemory)
        {
            KillTableEntry *block = table->pTable;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(DAT_1438cc980, block, false);
            table->uiSize = 0;
            table->pTable = nullptr;
        }
    }
    else
    {
        table->uiSize = 0;
    }
    unsigned int uiSize = table->uiSize;
    table->uiFree = uiSize;
    table->uiLastFree = uiSize;
}
}   // namespace f4m_141614260

// @f4 0x141614350
// NiBinaryStreamLoad<int>   nibinaryloadsave.h:36
namespace f4m_141614360 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual uint64_t unknown028(uint64_t value, uint64_t count);
    uint64_t total;
};

void NiBinaryStreamLoad_f(Object* object, uint64_t value, uint32_t count)
{
    object->total += object->unknown028(value, (uint64_t)count << 2);
}
}   // namespace f4m_141614360

// @f4 0x141614370
// NiBinaryStreamLoad<bool>   nibinaryloadsave.h:36
namespace f4m_141614380 {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Op(void* apBuffer, unsigned __int64 auiSize);
	__int64 iPos;
};

void NiBinaryStreamLoad_2(Stream* apThis, void* apValue, unsigned int auiCount)
{
	apThis->iPos += apThis->Op(apValue, auiCount);
}
}   // namespace f4m_141614380

// @f4 0x141614390
// NiStreamLoadBinary<int>   nibinarystream.h:151
namespace f4m_1416143a0 {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 iPos;
};

void NiStreamLoadBinary_f(Stream* apThis, void* apValue)
{
	apThis->iPos += apThis->Read(apValue, 4);
}
}   // namespace f4m_1416143a0

// @f4 0x1416143b0
// NiStreamLoadBinary<bool>   nibinarystream.h:151
namespace f4m_1416143c0 {
struct Stream_1416143c0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int64_t Seek(void* buf, uint32_t mode);
    int64_t pos;
    void NiStreamLoadBinary_2(void* buf);
};

void Stream_1416143c0::NiStreamLoadBinary_2(void* buf) {
    pos += Seek(buf, 1);
}
}   // namespace f4m_1416143c0

// @f4 0x1416143d0
// QuickSort<BSTTuple<float,BSFixedString>,TupleUtils::FirstObjectSortingFunctor<float,BSFixedString>,BSScrapArrayAllocator>   bstarrayalg.inl:99
namespace f4m_1416143e0 {
struct SortList
{
    uint8_t field_00[0x18];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive(SortList* list, void* context, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_f(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void QuickSort_f(SortList* list, void* context)
{
    uint32_t count = list->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = ArrayPartitionRecursive(list, context, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_f(list, context, 0, pivot - 1);
            if (pivot < list->count - 1)
                ArrayQuickSortRecursive_f(list, context, pivot + 1, last);
        }
    }
}
}   // namespace f4m_1416143e0

// @f4 0x141614450
// BSTScatterTableKernel<BSTScatterTableTraits<SubgraphIdentifier,SubgraphClipData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:438
namespace f4m_141614460 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_2(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_2(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141614460

// @f4 0x1416145c0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BoundAnimationData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:438
namespace f4m_1416145d0 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry145d0
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry145d0* m_next;     // 10

	ScatterEntry145d0(const BSFixedString& a_key, void* const& a_value, ScatterEntry145d0* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry(ScatterEntry145d0* a_entry, ScatterEntry145d0* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable145d0
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry145d0* m_eolPtr;   // 10

	ScatterEntry145d0* BSTScatterTableKernel_GetNewEntry_2(ScatterEntry145d0* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry145d0* Find(ScatterEntry145d0* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry145d0* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_3(ScatterEntry145d0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable145d0::BSTScatterTableKernel_SetAt_3(ScatterEntry145d0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry145d0* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry145d0(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry145d0* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry145d0* freeEntry = BSTScatterTableKernel_GetNewEntry_2(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry145d0* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry145d0* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry145d0), entry, sizeof(ScatterEntry145d0));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_1416145d0

// @f4 0x141614730
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,LoadedGraphData const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:438
namespace f4m_141614740 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry14740
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry14740* m_next;     // 10

	ScatterEntry14740(const BSFixedString& a_key, void* const& a_value, ScatterEntry14740* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_2(ScatterEntry14740* a_entry, ScatterEntry14740* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable14740
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry14740* m_eolPtr;   // 10

	ScatterEntry14740* BSTScatterTableKernel_GetNewEntry_3(ScatterEntry14740* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry14740* Find(ScatterEntry14740* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry14740* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt(ScatterEntry14740* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable14740::BSTScatterTableKernel_SetAt(ScatterEntry14740* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry14740* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry14740(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry14740* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry14740* freeEntry = BSTScatterTableKernel_GetNewEntry_3(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry14740* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_2(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry14740* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry14740), entry, sizeof(ScatterEntry14740));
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
}   // namespace f4m_141614740

// @f4 0x1416148a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,ClipGeneratorData const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:438
namespace f4m_1416148b0 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry148b0
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry148b0* m_next;     // 10

	ScatterEntry148b0(const BSFixedString& a_key, void* const& a_value, ScatterEntry148b0* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_3(ScatterEntry148b0* a_entry, ScatterEntry148b0* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable148b0
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry148b0* m_eolPtr;   // 10

	ScatterEntry148b0* BSTScatterTableKernel_GetNewEntry_4(ScatterEntry148b0* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry148b0* Find(ScatterEntry148b0* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry148b0* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_4(ScatterEntry148b0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable148b0::BSTScatterTableKernel_SetAt_4(ScatterEntry148b0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry148b0* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry148b0(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry148b0* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry148b0* freeEntry = BSTScatterTableKernel_GetNewEntry_4(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry148b0* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_3(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry148b0* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry148b0), entry, sizeof(ScatterEntry148b0));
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
}   // namespace f4m_1416148b0

// @f4 0x141614a10
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTTuple<float,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterT   bstscattertable.h:438
namespace f4m_141614a20 {
namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSFixedString: one BSStringPool::Entry pointer; copy constructor 0x141b41d70)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString) throw();   // Q14: declared nothrow so the /EHsc build constructs entries with no exception frame, as the game does
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    void* pData;
};

// src: PC_PDB_2019 (BSTTuple<T1, T2>: first, second)
template <class T1, class T2>
struct BSTTuple
{
    BSTTuple(const BSTTuple& arTuple) : first(arTuple.first), second(arTuple.second) {}
    BSTTuple& operator=(const BSTTuple& arTuple)
    {
        if (&arTuple != this)
        {
            first = arTuple.first;
            second = arTuple.second;
        }
        return *this;
    }

    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    BSTScatterTableEntry(const Key& akKey, const Value& akValue, BSTScatterTableEntry* apNext) : key(akKey), value(akValue), pNext(apNext) {}

    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pData), 0);
        return uiHash;
    }
};

template <class Entry>
class BSTScatterTableScrapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const Value&) {}
    };

    static void ConstructEntry(Entry* apEntry, Entry* apNext, const Key& akKey, const Value& akValue)
    {
        new (apEntry) Entry(akKey, akValue, apNext);
    }
    Entry* GetNewEntry(Entry* apEntries);

    template <class Functor>
    bool SetAt(Entry* apTable, unsigned int auiHashValue, const Key& aKey, const Value& aValue, Functor& arPreviousValueHandler)
    {
        bool bResult = false;
        if (apTable)
        {
            Entry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (!pEntry->pNext)
            {
                ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                --uiFree;
                bResult = true;
            }
            else
            {
                Entry* pCurrent = pEntry;
                do
                {
                    if (pCurrent->key == aKey)
                    {
                        arPreviousValueHandler(pCurrent->value);
                        pCurrent->value = aValue;
                        bResult = true;
                        break;
                    }
                    pCurrent = pCurrent->pNext;
                } while (pCurrent != pSentinel);
                if (!bResult)
                {
                    Entry* pFree = GetNewEntry(apTable);
                    if (pFree)
                    {
                        Entry* pHome = &apTable[(*this)(pEntry->key) & (uiCapacity - 1)];
                        if (pEntry == pHome)
                        {
                            ConstructEntry(pFree, pEntry->pNext, aKey, aValue);
                            pEntry->pNext = pFree;
                        }
                        else
                        {
                            while (pHome->pNext != pEntry)
                                pHome = pHome->pNext;
                            memcpy_s(pFree, sizeof(Entry), pEntry, sizeof(Entry));
                            pHome->pNext = pFree;
                            ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                        }
                        bResult = true;
                    }
                }
            }
        }
        return bResult;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
};

typedef BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, BSTScatterTableDefaultKVStorage> >, 8>
    StringTupleMapTraits_t;
typedef BSTScatterTableKernel<StringTupleMapTraits_t> StringTupleMapKernel_t;

// src: PC_PDB_2019 0x141614a20
template bool StringTupleMapKernel_t::SetAt<StringTupleMapKernel_t::NoOpPreviousValueFunctor>(
    StringTupleMapKernel_t::Entry* apTable, unsigned int auiHashValue, const StringTupleMapKernel_t::Key& aKey, const StringTupleMapKernel_t::Value& aValue,
    StringTupleMapKernel_t::NoOpPreviousValueFunctor& arPreviousValueHandler);
}   // namespace f4m_141614a20

// @f4 0x141614ba0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:438
namespace f4m_141614bb0 {
struct FixedStr_141614bb0 { void* pData; };

extern "C" {
void BSFixedString_ctor_3(FixedStr_141614bb0* dst, const FixedStr_141614bb0* src);
void BSFixedString_op_assign(FixedStr_141614bb0* dst, const FixedStr_141614bb0* src);
}

struct ScatterEntry_141614bb0;
extern "C" void BSTScatterTableKernel_ConstructEntry_4(ScatterEntry_141614bb0* dst, ScatterEntry_141614bb0* next, const FixedStr_141614bb0* key, const FixedStr_141614bb0* value);

struct ScatterEntry_141614bb0 {
    FixedStr_141614bb0 key;
    FixedStr_141614bb0 value;
    ScatterEntry_141614bb0* next;
    __forceinline ScatterEntry_141614bb0(ScatterEntry_141614bb0* nextEntry, const FixedStr_141614bb0& newKey, const FixedStr_141614bb0& newValue) {
        BSFixedString_ctor_3(&key, &newKey);
        BSFixedString_ctor_3(&value, &newValue);
        next = nextEntry;
    }
};

struct ScatterTable_141614bb0;
extern ScatterEntry_141614bb0* BSTScatterTableKernel_GetNewEntry_5(ScatterTable_141614bb0* table, ScatterEntry_141614bb0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_141614bb0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141614bb0* sentinel;
    bool BSTScatterTableKernel_SetAt_5(ScatterEntry_141614bb0* entries, uint32_t hash, const FixedStr_141614bb0* key, const FixedStr_141614bb0* value);
};

// src: PC_PDB_2019 0x141614bb0
bool ScatterTable_141614bb0::BSTScatterTableKernel_SetAt_5(ScatterEntry_141614bb0* entries, uint32_t hash, const FixedStr_141614bb0* key, const FixedStr_141614bb0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_141614bb0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_141614bb0(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141614bb0* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    BSFixedString_op_assign(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_141614bb0* freeEntry = BSTScatterTableKernel_GetNewEntry_5(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key.pData, 0);
                    ScatterEntry_141614bb0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_4(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141614bb0), entry, sizeof(ScatterEntry_141614bb0));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_4(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141614bb0

// @f4 0x141614d10
// BSTScatterTableBase<BSTScatterTableTraits<SubgraphIdentifier,SubgraphClipData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:1058
namespace f4m_141614d20 {
struct EntryTable;

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

// The table hash of a key.
inline uint32_t HashKey(uint64_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

// Hash map keyed by 64-bit values.
struct HashMap64
{
    uint8_t pad00[0x20];
    EntryTable* entries;  // 0x20

    void BSTScatterTableBase_SetAtImpl(const uint64_t& key, void* value, void* extra);
};

bool BSTScatterTableKernel_SetAt_2(HashMap64* map, EntryTable* entries, uint32_t hash, const uint64_t& key, void* value, void* extra);
void BSTScatterTableBase_Rehash_2(HashMap64* map);

// Inserts the entry, growing the table until the insert succeeds.
void HashMap64::BSTScatterTableBase_SetAtImpl(const uint64_t& key, void* value, void* extra)
{
    uint32_t hash = HashKey(key);
    while (!BSTScatterTableKernel_SetAt_2(this, entries, hash, key, value, extra))
        BSTScatterTableBase_Rehash_2(this);
}
}   // namespace f4m_141614d20

// @f4 0x141614da0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BoundAnimationData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:1058
namespace f4m_141614db0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_3(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_3(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_3(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_3(table);
    }
}
}   // namespace f4m_141614db0

// @f4 0x141614e30
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,LoadedGraphData const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:1058
namespace f4m_141614e40 {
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
void BSTScatterTableBase_SetAtImpl_3(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_141614e40

// @f4 0x141614ec0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,ClipGeneratorData const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:1058
namespace f4m_141614ed0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_4(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_4(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_4(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_4(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_4(table);
    }
}
}   // namespace f4m_141614ed0

// @f4 0x141614f50
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTTuple<float,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTab   bstscattertable.h:1058
namespace f4m_141614f60 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_5(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_6(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_5(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_6(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_5(table);
    }
}
}   // namespace f4m_141614f60

// @f4 0x141614fe0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:1058
namespace f4m_141614ff0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_6(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_5(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_6(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_5(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_6(table);
    }
}
}   // namespace f4m_141614ff0

// @f4 0x1416150b0
// AutoRegisterCreator<SubgraphAndOffsetDBData,BSTCreateFactoryManager<BSFixedString,BSAnimationDBData,32> >::AutoRegisterCreator<SubgraphAndOffsetDBData,BSTCreateFactoryManager<BSFixedString,BSAnimation   bstcreatefactory.h:124
namespace f4m_1416150c0 {
class BSAnimationDBData;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class SubgraphAndOffsetDBData;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_7(BSFixedString& key, IBSTCreator<BSAnimationDBData>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<SubgraphAndOffsetDBData, BSAnimationDBData >, BSTCreateFactoryManager<BSFixedString, BSAnimationDBData, 32 > > : public BSTDerivedCreator<SubgraphAndOffsetDBData, BSAnimationDBData > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<BSAnimationDBData>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl_7(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<SubgraphAndOffsetDBData, BSTCreateFactoryManager<BSFixedString, BSAnimationDBData, 32 > > : public AutoRegisterFactory<BSTDerivedCreator<SubgraphAndOffsetDBData, BSAnimationDBData >, BSTCreateFactoryManager<BSFixedString, BSAnimationDBData, 32 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<SubgraphAndOffsetDBData, BSTCreateFactoryManager<BSFixedString, BSAnimationDBData, 32 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<SubgraphAndOffsetDBData, BSAnimationDBData >, BSTCreateFactoryManager<BSFixedString, BSAnimationDBData, 32 > >(key)
{
}
}   // namespace f4m_1416150c0

// @f4 0x141615100
// AutoRegisterFactory<BSTDerivedCreator<SubgraphAndOffsetDBData,BSAnimationDBData>,BSTCreateFactoryManager<BSFixedString,BSAnimationDBData,32> >::AutoRegisterFactory<BSTDerivedCreator<SubgraphAndOffsetD   bstfactory.h:205
namespace f4m_141615110 {
class BSAnimationDBData;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class SubgraphAndOffsetDBData;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_7(BSFixedString& key, IBSTCreator<BSAnimationDBData>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<SubgraphAndOffsetDBData, BSAnimationDBData >, BSTCreateFactoryManager<BSFixedString, BSAnimationDBData, 32 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<BSAnimationDBData>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl_7(key, creator);
}
}   // namespace f4m_141615110

// @f4 0x141615150
// BSScrapArray<BSTTuple<float,BSFixedString> >::BSScrapArray<BSTTuple<float,BSFixedString> >   bsscraparray.inl:35
namespace f4m_141615160 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSTTuple<float,BSFixedString>>: a BSTArray<BSTTuple<float,BSFixedString>, BSScrapArrayAllocator>.
class BSTTupleFloatBSFixedStringScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleFloatBSFixedStringScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleFloatBSFixedStringScrapArray* BSTTupleFloatBSFixedStringScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 16  /* sizeof(BSTTuple<float,BSFixedString>) */);
    return this;
}
}   // namespace f4m_141615160

// @f4 0x1416151c0
// BSScrapArray<BSTTuple<float,BSFixedString> >::BSScrapArray<BSTTuple<float,BSFixedString> >   bsscraparray.inl:23
namespace f4m_1416151d0 {
void BSTArrayBase_ctor(void* apThis);

void** BSScrapArray_ctor(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace f4m_1416151d0

// @f4 0x1416151f0
// BSScrapArray<BSTTuple<float,NiPoint3> >::BSScrapArray<BSTTuple<float,NiPoint3> >   bsscraparray.inl:35
namespace f4m_141615200 {
void BSTArrayBase_ctor(void* array);
void BSTArrayBase_InitialReserve(void* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// Stand-in for the object laid out as: 20 bytes of allocator state, then a BSTArray.
class BSScrapArrayAllocator {
public:
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    BSTArrayBase array;
};

BSScrapArrayAllocator* BSScrapArray_ctor_2(BSScrapArrayAllocator* self, uint32_t count)
{
    self->unk00 = nullptr;
    self->unk08 = nullptr;
    self->unk10 = 0;
    BSTArrayBase_ctor(&self->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(self);
    BSTArrayBase_InitialReserve(&self->array, functor, count, 0x10);
    return self;
}
}   // namespace f4m_141615200

// @f4 0x141615290
// BSScrapArray<BSTTuple<float,NiQuaternion> >::BSScrapArray<BSTTuple<float,NiQuaternion> >   bsscraparray.inl:35
namespace f4m_1416152a0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSTTuple<float,NiQuaternion>>: a BSTArray<BSTTuple<float,NiQuaternion>, BSScrapArrayAllocator>.
class BSTTupleFloatNiQuaternionScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleFloatNiQuaternionScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleFloatNiQuaternionScrapArray* BSTTupleFloatNiQuaternionScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 20  /* sizeof(BSTTuple<float,NiQuaternion>) */);
    return this;
}
}   // namespace f4m_1416152a0

// @f4 0x141615300
// BSScrapArray<BSTTuple<float,NiQuaternion> >::BSScrapArray<BSTTuple<float,NiQuaternion> >   bsscraparray.inl:23
namespace f4m_141615310 {
void BSTArrayBase_ctor(void* apThis);

void** BSScrapArray_ctor_3(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace f4m_141615310

// @f4 0x141615330
// BSScrapArray<`anonymous namespace'::AnimBoundDataTemp>::BSScrapArray<`anonymous namespace'::AnimBoundDataTemp>   bsscraparray.inl:23
namespace f4m_141615340 {
void BSTArrayBase_ctor(void* apThis);

void** BSScrapArray_ctor_4(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace f4m_141615340

// @f4 0x141615360
// BSTArray<BSTTuple<float,BSFixedString>,BSScrapArrayAllocator>::BSTArray<BSTTuple<float,BSFixedString>,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_141615370 {
struct ScratchHeap;
struct ArrayEntry;

struct ScratchStorage
{
    ScratchHeap* heap;
    ArrayEntry* entries;
    uint32_t capacity;

    ScratchStorage() : heap(0), entries(0), capacity(0) {}
};

struct ArrayCount
{
    uint32_t count;
};

struct ScratchAllocatorBinding
{
    const void* dispatch;
    ScratchStorage* storage;
};

extern const void* const DAT_142c49db8[];

void BSTArrayBase_ctor(ArrayCount* count);
void BSTArrayBase_InitialReserve(ArrayCount* count, ScratchAllocatorBinding* allocator,
                   uint32_t capacity, uint32_t elementSize);

struct ScratchArray
{
    ScratchStorage storage;
    ArrayCount count;

    ScratchArray(uint32_t capacity)
    {
        BSTArrayBase_ctor(&count);
        ScratchAllocatorBinding allocator = { DAT_142c49db8, &storage };
        BSTArrayBase_InitialReserve(&count, &allocator, capacity, 0x10);
    }

    ScratchArray* BSTArray_ctor(uint32_t capacity);
};

ScratchArray* ScratchArray::BSTArray_ctor(uint32_t capacity)
{
    this->ScratchArray::ScratchArray(capacity);
    return this;
}
}   // namespace f4m_141615370

// @f4 0x1416153d0
// BSTArray<BSTTuple<float,BSFixedString>,BSScrapArrayAllocator>::BSTArray<BSTTuple<float,BSFixedString>,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_1416153e0 {
class ArrayBase_FUN_141b10d00
{
public:
    ArrayBase_FUN_141b10d00() throw();
    uint32_t size;
};

class Obj_1416153e0
{
public:
    Obj_1416153e0() throw();
    void* a;                       // 0x00
    void* b;                       // 0x08
    uint32_t c;                    // 0x10
    uint32_t pad14;
    ArrayBase_FUN_141b10d00 base;  // 0x18
};

Obj_1416153e0::Obj_1416153e0() throw()
    : a(0), b(0), c(0)
{
}
}   // namespace f4m_1416153e0

// @f4 0x141615400
// BSTArray<BSTTuple<float,NiPoint3>,BSScrapArrayAllocator>::BSTArray<BSTTuple<float,NiPoint3>,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_141615410 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSTTuple<float,NiPoint3>, BSScrapArrayAllocator>
class BSTTupleFloatNiPoint3ScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleFloatNiPoint3ScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleFloatNiPoint3ScrapBSTArray* BSTTupleFloatNiPoint3ScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 16  /* sizeof(BSTTuple<float,NiPoint3>) */);
    return this;
}
}   // namespace f4m_141615410

// @f4 0x141615470
// BSTArray<BSTTuple<float,NiPoint3>,BSScrapArrayAllocator>::BSTArray<BSTTuple<float,NiPoint3>,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_141615480 {
void BSTArrayBase_ctor(void* apThis);

void** BSTArray_ctor_2(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace f4m_141615480

// @f4 0x1416154a0
// BSTArray<BSTTuple<float,NiQuaternion>,BSScrapArrayAllocator>::BSTArray<BSTTuple<float,NiQuaternion>,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_1416154b0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSTTuple<float,NiQuaternion>, BSScrapArrayAllocator>
class BSTTupleFloatNiQuaternionScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleFloatNiQuaternionScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleFloatNiQuaternionScrapBSTArray* BSTTupleFloatNiQuaternionScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 20  /* sizeof(BSTTuple<float,NiQuaternion>) */);
    return this;
}
}   // namespace f4m_1416154b0

// @f4 0x141615510
// BSTArray<BSTTuple<float,NiQuaternion>,BSScrapArrayAllocator>::BSTArray<BSTTuple<float,NiQuaternion>,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_141615520 {
void BSTArrayBase_ctor(BSTArrayBase* base) throw();

struct Obj_141615520
{
    uint64_t field00;
    uint64_t field08;
    uint32_t field10;
    uint32_t pad14;
    BSTArrayBase base;    // 0x18
};

Obj_141615520* BSTArray_ctor_3(Obj_141615520* self)
{
    self->field00 = 0;
    self->field08 = 0;
    self->field10 = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_141615520

// @f4 0x141615540
// BSTArray<`anonymous namespace'::AnimBoundDataTemp,BSScrapArrayAllocator>::BSTArray<`anonymous namespace'::AnimBoundDataTemp,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_141615550 {
void BSTArrayBase_ctor(void* apThis);

void** BSTArray_ctor_4(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace f4m_141615550

// @f4 0x141615570
// BSTArray<BSTSmartPointer<BoundAnimationData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::BSTArray<BSTSmartPointer<BoundAnimationData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocato   bstarray.inl:56
namespace f4m_141615580 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_ctor_5(PointerEntryArray* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace f4m_141615580

// @f4 0x1416155d0
// BSTArray<BSTSmartPointer<BoundAnimationData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::BSTArray<BSTSmartPointer<BoundAnimationData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocato   bstarray.inl:43
namespace f4m_1416155e0 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor_6(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_1416155e0

// @f4 0x1416156a0
// BSTDefaultScrapScatterTable<BSFixedString,BSTTuple<float,bool> >::BSTDefaultScrapScatterTable<BSFixedString,BSTTuple<float,bool> >   bstscraphashmap.h:63
namespace f4m_1416156b0 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTDefaultScrapScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1416156b0

// @f4 0x1416157d0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSTTuple<float,bool>,BSTDefaultScrapScatterTable<BSFixedString,BSTTuple<float,bool> > > >::BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSTTuple<float,bo   bsthashmap.h:153
namespace f4m_1416157e0 {
void BSTScatterTableBase_ctor(void*);

void* BSTHashMapBase_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_1416157e0

// @f4 0x1416158f0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTTuple<float,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTab   bstscattertable.h:1012
namespace f4m_141615900 {
// src: PC_PDB_2019 0x141615900
// Constructs a scrap-allocated BSTScatterTableBase with power-of-two capacity >= auiSize.

class ScrapHeap
{
public:
    void* Allocate(size_t auiSize, size_t auiAlignment);
};

extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();

    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(&DAT_1438cc980);
    }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apuiInitFence);
};

class BSFixedString
{
public:
    const char* data;
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage {};

template <class KeyT>
struct BSTScatterTableDefaultHashPolicy {};

template <class KeyT, class ValT, class KVStorage>
struct BSTScatterTableEntry
{
    KeyT key;
    ValT value;
    BSTScatterTableEntry* pNext;
};

extern BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, BSTScatterTableDefaultKVStorage> DAT_14382b068;

template <class EntryT>
class BSTScatterTableScrapAllocator
{
public:
    ScrapHeap* pHeap;

    BSTScatterTableScrapAllocator()
    {
        pHeap = MemoryManager::GetSingleton()->GetThreadScrapHeap();
    }

    EntryT* Allocate(uint32_t count)
    {
        return static_cast<EntryT*>(pHeap->Allocate(static_cast<size_t>(count) * sizeof(EntryT), 0x10));
    }
};

template <class KeyT, class ValT, class KVStorage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits
{
    typedef KeyT KeyType;
    typedef ValT ValueType;
    typedef BSTScatterTableEntry<KeyT, ValT, KVStorage> EntryType;
    typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    uint32_t pad00;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeIdx;
    typename Traits::EntryType* pSentinel;

    static uint32_t NextPowerOfTwo(uint32_t auiSize)
    {
        if (auiSize)
        {
            uint32_t cap = 1;
            uint32_t shifts = 31;
            while (cap < auiSize && shifts-- != 0)
                cap += cap;
            return cap;
        }
        return 0;
    }

    BSTScatterTableKernel(uint32_t auiSize)
    {
        uint32_t cap = NextPowerOfTwo(auiSize);
        uiSize = cap;
        uiFreeCount = cap;
        pSentinel = &DAT_14382b068;
        uiFreeIdx = cap;
    }
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType
{
public:
    typename Traits::EntryType* pTable;

protected:
    BSTScatterTableBase(unsigned int auiSize);
};

typedef BSTScatterTableTraits<
    BSFixedString,
    BSTTuple<float, bool>,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, BSTScatterTableDefaultKVStorage> >,
    8> ClipDataTableTraits;

template <>
BSTScatterTableBase<ClipDataTableTraits>::BSTScatterTableBase(unsigned int auiSize)
    : BSTScatterTableKernel<ClipDataTableTraits>(auiSize)
    , BSTScatterTableScrapAllocator<ClipDataTableTraits::EntryType>()
{
    pTable = auiSize ? this->Allocate(this->uiSize) : 0;
    if (auiSize && pTable)
    {
        uint32_t count = this->uiSize;
        ClipDataTableTraits::EntryType* cur = pTable;
        for (; count != 0; --count, ++cur)
            cur->pNext = 0;
    }
}
}   // namespace f4m_141615900

// @f4 0x141615a00
// BSTScatterTableDefaultKVStorage<BSFixedString,BoundAnimationData *>::BSTScatterTableDefaultKVStorage<BSFixedString,BoundAnimationData *>   bstscattertable.h:1611
namespace f4m_141615a10 {
void BSFixedString_ctor_3(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor_3(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_141615a10

// @f4 0x141615a30
// BSTScatterTableDefaultKVStorage<BSFixedString,LoadedGraphData const *>::BSTScatterTableDefaultKVStorage<BSFixedString,LoadedGraphData const *>   bstscattertable.h:1611
namespace f4m_141615a40 {
void BSFixedString_ctor_3(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor_2(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor_3(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_141615a40

// @f4 0x141615a60
// BSTScatterTableDefaultKVStorage<BSFixedString,ClipGeneratorData const *>::BSTScatterTableDefaultKVStorage<BSFixedString,ClipGeneratorData const *>   bstscattertable.h:1611
namespace f4m_141615a70 {
void BSFixedString_ctor_3(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor_3(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor_3(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_141615a70

// @f4 0x141615a90
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTTuple<float,bool> >::BSTScatterTableDefaultKVStorage<BSFixedString,BSTTuple<float,bool> >   bstscattertable.h:1611
namespace f4m_141615aa0 {
uint64_t BSFixedString_ctor_3();

uint64_t BSTScatterTableDefaultKVStorage_ctor_4(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    BSFixedString_ctor_3();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg3);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value2;
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(arg3 + 0x4);
    *reinterpret_cast<uint8_t*>(arg1 + 0xc) = static_cast<uint8_t>(static_cast<uint32_t>(value4));
    return arg1;
}
}   // namespace f4m_141615aa0

// @f4 0x141615ac0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSFixedString>::BSTScatterTableDefaultKVStorage<BSFixedString,BSFixedString>   bstscattertable.h:1611
namespace f4m_141615ad0 {
void BSFixedString_ctor_3(NiObject* object1, NiObject* object2);

NiObject* BSTScatterTableDefaultKVStorage_ctor_5(NiObject* object1, NiObject* object2, NiObject* object3)
{
    BSFixedString_ctor_3(object1, object2);
    BSFixedString_ctor_3(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object1) + 8), object3);
    return object1;
}
}   // namespace f4m_141615ad0

// @f4 0x141615b10
// BSTScatterTableEntry<BSFixedString,BoundAnimationData *,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,BoundAnimationData *,BSTScatterTableDefaultKVStorage>   bstscattertable.h:70
namespace f4m_141615b20 {
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};

struct BSTScatterTableEntry_ctor
{
	BSFixedString kName;
	void* pB;
	void* pA;
	BSTScatterTableEntry_ctor(void* apA, const BSFixedString& aName, void* const& apB);
};

BSTScatterTableEntry_ctor::BSTScatterTableEntry_ctor(void* apA, const BSFixedString& aName, void* const& apB) :
	kName(aName),
	pB(apB),
	pA(apA)
{
}
}   // namespace f4m_141615b20

// @f4 0x141615b50
// BSTScatterTableEntry<BSFixedString,LoadedGraphData const *,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,LoadedGraphData const *,BSTScatterTableDefaultKVStorage>   bstscattertable.h:70
namespace f4m_141615b60 {
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};

struct BSTScatterTableEntry_ctor_2
{
	BSFixedString kName;
	void* pB;
	void* pA;
	BSTScatterTableEntry_ctor_2(void* apA, const BSFixedString& aName, void* const& apB);
};

BSTScatterTableEntry_ctor_2::BSTScatterTableEntry_ctor_2(void* apA, const BSFixedString& aName, void* const& apB) :
	kName(aName),
	pB(apB),
	pA(apA)
{
}
}   // namespace f4m_141615b60

// @f4 0x141615b90
// BSTScatterTableEntry<BSFixedString,ClipGeneratorData const *,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,ClipGeneratorData const *,BSTScatterTableDefaultKVStorage>   bstscattertable.h:70
namespace f4m_141615ba0 {
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};

struct BSTScatterTableEntry_ctor_3
{
	BSFixedString kName;
	void* pB;
	void* pA;
	BSTScatterTableEntry_ctor_3(void* apA, const BSFixedString& aName, void* const& apB);
};

BSTScatterTableEntry_ctor_3::BSTScatterTableEntry_ctor_3(void* apA, const BSFixedString& aName, void* const& apB) :
	kName(aName),
	pB(apB),
	pA(apA)
{
}
}   // namespace f4m_141615ba0

// @f4 0x141615bd0
// BSTScatterTableEntry<BSFixedString,BSTTuple<float,bool>,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,BSTTuple<float,bool>,BSTScatterTableDefaultKVStorage>   bstscattertable.h:70
namespace f4m_141615be0 {
struct BSFixedString;
void BSFixedString_ctor_3(BSFixedString* string, const BSFixedString* source) throw();

// A pooled, shared string.  src: modding community
struct BSFixedString {
    BSFixedString(const BSFixedString& other) throw() { BSFixedString_ctor_3(this, &other); }

    void* data;
};

// The settings an entry starts with.
struct EntryInfo {
    uint32_t value;
    uint8_t flag;
};

// A named entry that belongs to an owner.
struct Entry {
    Entry(void* owner, const BSFixedString& name, const EntryInfo& info) throw();

    BSFixedString name;
    uint32_t value;
    uint8_t flag;
    void* owner;
};

Entry::Entry(void* owner, const BSFixedString& name, const EntryInfo& info) throw()
    : name(name), value(info.value), flag(info.flag), owner(owner)
{
}
}   // namespace f4m_141615be0

// @f4 0x141615c20
// BSTScatterTableEntry<BSFixedString,BSFixedString,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,BSFixedString,BSTScatterTableDefaultKVStorage>   bstscattertable.h:70
namespace f4m_141615c30 {
uint64_t BSFixedString_ctor_3(uint64_t, uint64_t);

uint64_t BSTScatterTableEntry_ctor_4(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    BSFixedString_ctor_3(arg1, arg3);
    BSFixedString_ctor_3(arg1 + 0x8, arg4);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg2;
    return arg1;
}
}   // namespace f4m_141615c30

// @f4 0x141615d80
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString,BSTTuple<float,bool>,BSTScatterTableDefaultKVStorage> >::BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString,BSTTuple<floa   bstscraphashmap.h:32
namespace f4m_141615d90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_141615d90

// @f4 0x141615dc0
// BSTScrapHashMap<BSFixedString,BSTTuple<float,bool> >::BSTScrapHashMap<BSFixedString,BSTTuple<float,bool> >   bstscraphashmap.h:83
namespace f4m_141615dd0 {
void BSTScatterTableBase_ctor(void*);

void* BSTScrapHashMap_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_141615dd0

// @f4 0x141615e80
// BSTTuple<float,BSFixedString>::BSTTuple<float,BSFixedString>   bsttuple.h:30
namespace f4m_141615e90 {
struct ChainTarget;
// The head of a record: a 32-bit value followed by an embedded container
// starting at offset 8.
struct RecordHead
{
    int value;
    int unk04;
};
void BSFixedString_ctor_3(ChainTarget*,void*);

// src: reasoned name (stores the incoming value, initialises the embedded
// container and returns the record).
RecordHead* BSTTuple_ctor(RecordHead* self, const int* value, void* other)
{
    self->value = *value;
    BSFixedString_ctor_3((ChainTarget*)((unsigned char*)self + 8), other);
    return self;
}
}   // namespace f4m_141615e90

// @f4 0x141615f80
// `anonymous namespace'::AnimBoundDataTemp::AnimBoundDataTemp   animationclipdatasingleton.cpp:45
namespace f4m_141615f90 {
class BSFixedString { void* entry; public: BSFixedString(const char*); };
class NiPoint3;
class NiQuaternion;
template<class T,class U> class BSTTuple;
extern "C" void BSTArrayBase_ctor(BSTArrayBase*);
template<class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray() {
        heap = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(this);
    }
    void swap(BSScrapArray& other) {
        std::swap(size, other.size);
        std::swap(heap, other.heap);
        std::swap(data, other.data);
        std::swap(capacity, other.capacity);
    }
};
typedef BSScrapArray<BSTTuple<float, NiPoint3> > Translations;
typedef BSScrapArray<BSTTuple<float, NiQuaternion> > Rotations;
typedef BSScrapArray<BSTTuple<float, BSFixedString> > Events;
class AnimBoundDataTemp {
    BSFixedString name;
    float duration;
    Translations translations;
    Rotations rotations;
    Events events;
public:
    AnimBoundDataTemp(const char*, float, Translations&, Rotations&, Events&);
};

// src: PC_PDB_2019 0x141615f90
AnimBoundDataTemp::AnimBoundDataTemp(const char* apAnimationName, float afDuration, Translations& arTranslationA, Rotations& arQuaterionA, Events& arEventA)
    : name(apAnimationName), duration(afDuration) {
    translations.swap(arTranslationA);
    rotations.swap(arQuaterionA);
    events.swap(arEventA);
}
}   // namespace f4m_141615f90

// @f4 0x1416160e0
// ClipGeneratorData::ClipGeneratorData   animationclipdatasingleton.h:312
namespace f4m_1416160f0 {
void BSFixedString_ctor_2(void* apThis);

void* ClipGeneratorData_ctor(void* apThis)
{
	BSFixedString_ctor_2(apThis);
	return apThis;
}
}   // namespace f4m_1416160f0

// @f4 0x141616110
// AnimationClipDataTypes::Event::Event   animationclipdatasingleton.h:267
namespace f4m_141616120 {
class BSFixedString
{
public:
    void* data;  // 0x00

    __declspec(nothrow) BSFixedString(const BSFixedString& aOther);
};

struct Self : BSFixedString
{
    float m_f8;            // 0x08
    unsigned char m_bc;    // 0x0c

    Self(const BSFixedString& aName, float aValue, unsigned char aFlag);
};

Self::Self(const BSFixedString& aName, float aValue, unsigned char aFlag)
    : BSFixedString(aName)
{
    m_bc = aFlag;
    m_f8 = aValue;
}
}   // namespace f4m_141616120

// @f4 0x141616180
// SubgraphAndOffsetDBData::SubgraphAndOffsetDBData   animationclipdatasingleton.cpp:1354
namespace f4m_141616190 {
extern void* DAT_142dbea98[];
void SubgraphIdentifier_ctor(void* apThis);

void** SubgraphAndOffsetDBData_ctor(void** apThis)
{
	*apThis = DAT_142dbea98;
	SubgraphIdentifier_ctor(apThis + 1);
	return apThis;
}
}   // namespace f4m_141616190

// @f4 0x1416162d0
// BSScrapArray<BSTTuple<float,BSFixedString> >::~BSScrapArray<BSTTuple<float,BSFixedString> >
namespace f4m_1416162e0 {
extern "C" void __fastcall BSScrapArrayAllocator_Deallocate(void* arr);
extern "C" void __fastcall BSTArrayBase_dtor(void* base);

extern "C" void __fastcall BSFixedString_dtor(void* p);

struct _1416162e0_Elem {
    uint8_t pad0[0x8];
    void* name;
};

struct _1416162e0_Arr {
    uint64_t pad0;
    _1416162e0_Elem* data;
    uint32_t cap;
    uint32_t pad14;
    uint32_t size;

    // src: reasoned name
    void Clear();
};

void _1416162e0_Arr::Clear() {
    _1416162e0_Elem* p = data;
    if (p) {
        uint32_t n = size;
        for (uint32_t i = 0; i < n; ++i) {
            BSFixedString_dtor(&p[i].name);
        }
        BSScrapArrayAllocator_Deallocate(this);
        size = 0;
    }
    BSTArrayBase_dtor(&size);
}
}   // namespace f4m_1416162e0

// @f4 0x141616330
// BSScrapArray<BSTTuple<float,NiPoint3> >::~BSScrapArray<BSTTuple<float,NiPoint3> >
namespace f4m_141616340 {
void BSScrapArrayAllocator_Deallocate(void* array);
void BSTArrayBase_dtor(void* base);

// src: REASONED; Releases the small array storage and base.
void BSScrapArray_dtor(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*reinterpret_cast<void**>(bytes + 8)) {
        BSScrapArrayAllocator_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x18)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x18);
}
}   // namespace f4m_141616340

// @f4 0x141616360
// BSScrapArray<BSTTuple<float,NiQuaternion> >::~BSScrapArray<BSTTuple<float,NiQuaternion> >
namespace f4m_141616370 {
struct BSTTupleFloatNiQuaternion;  // BSTTuple<float,NiQuaternion>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTTuple<float,NiQuaternion>, BSScrapArrayAllocator>
struct BSTTupleFloatNiQuaternionArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_2();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleFloatNiQuaternionArrayScrap::BSScrapArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_141616370

// @f4 0x141616390
// BSScrapArray<`anonymous namespace'::AnimBoundDataTemp>::~BSScrapArray<`anonymous namespace'::AnimBoundDataTemp>
namespace f4m_1416163a0 {
struct Entry
{
    uint8_t unknown000[0x70];
};

struct Object
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

void AnimBoundDataTemp_dtor(Entry* entry);
void BSScrapArrayAllocator_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* count);

void BSScrapArray_dtor_3(Object* object)
{
    Entry* entry = object->entries;
    if (entry != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                AnimBoundDataTemp_dtor(entry);
                ++entry;
                --remaining;
            } while (remaining != 0);
        }
        BSScrapArrayAllocator_Deallocate(object);
        object->count = 0;
    }
    BSTArrayBase_dtor(&object->count);
}
}   // namespace f4m_1416163a0

// @f4 0x1416163f0
// BSTArray<BSTTuple<float,BSFixedString>,BSScrapArrayAllocator>::~BSTArray<BSTTuple<float,BSFixedString>,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_141616400 {
extern "C" void __fastcall BSScrapArrayAllocator_Deallocate(void* arr);
extern "C" void __fastcall BSTArrayBase_dtor(void* base);

extern "C" void __fastcall BSFixedString_dtor(void* p);

struct _141616400_Elem {
    uint8_t pad0[0x8];
    void* name;
};

struct _141616400_Arr {
    uint64_t pad0;
    _141616400_Elem* data;
    uint32_t cap;
    uint32_t pad14;
    uint32_t size;

    // src: reasoned name
    void Clear();
};

void _141616400_Arr::Clear() {
    _141616400_Elem* p = data;
    if (p) {
        uint32_t n = size;
        for (uint32_t i = 0; i < n; ++i) {
            BSFixedString_dtor(&p[i].name);
        }
        BSScrapArrayAllocator_Deallocate(this);
        size = 0;
    }
    BSTArrayBase_dtor(&size);
}
}   // namespace f4m_141616400

// @f4 0x141616450
// BSTArray<BSTTuple<float,NiPoint3>,BSScrapArrayAllocator>::~BSTArray<BSTTuple<float,NiPoint3>,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_141616460 {
void BSScrapArrayAllocator_Deallocate(void* array);
void BSTArrayBase_dtor(void* base);

// src: REASONED; Releases the small array storage and base.
void BSTArray_dtor(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*reinterpret_cast<void**>(bytes + 8)) {
        BSScrapArrayAllocator_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x18)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x18);
}
}   // namespace f4m_141616460

// @f4 0x141616480
// BSTArray<BSTTuple<float,NiQuaternion>,BSScrapArrayAllocator>::~BSTArray<BSTTuple<float,NiQuaternion>,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_141616490 {
void BSScrapArrayAllocator_Deallocate(void* array);
void BSTArrayBase_dtor(void* base);

// src: REASONED; Releases the small array storage and base.
void BSTArray_dtor_2(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*reinterpret_cast<void**>(bytes + 8)) {
        BSScrapArrayAllocator_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x18)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x18);
}
}   // namespace f4m_141616490

// @f4 0x1416164b0
// BSTArray<`anonymous namespace'::AnimBoundDataTemp,BSScrapArrayAllocator>::~BSTArray<`anonymous namespace'::AnimBoundDataTemp,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1416164c0 {
struct Entry
{
    uint8_t unknown000[0x70];
};

struct Object
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

void AnimBoundDataTemp_dtor(Entry* entry);
void BSScrapArrayAllocator_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* count);

void BSTArray_dtor_3(Object* object)
{
    Entry* entry = object->entries;
    if (entry != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                AnimBoundDataTemp_dtor(entry);
                ++entry;
                --remaining;
            } while (remaining != 0);
        }
        BSScrapArrayAllocator_Deallocate(object);
        object->count = 0;
    }
    BSTArrayBase_dtor(&object->count);
}
}   // namespace f4m_1416164c0

// @f4 0x141616510
// BSTArray<BSTSmartPointer<BoundAnimationData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::~BSTArray<BSTSmartPointer<BoundAnimationData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocat   bstarray.inl:155
namespace f4m_141616520 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor_4(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace f4m_141616520

// @f4 0x141616660
// BSTInterpolatorData<NiPoint3>::~BSTInterpolatorData<NiPoint3>   bslinearinterpolator.h:82
namespace f4m_141616670 {
struct Reference
{
    void* object;
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);

void BSTInterpolatorData_dtor(Reference* reference)
{
    void* object = (void*)((uintptr_t)reference->object & 0xfffffffffffffffeULL);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(object, false);
}
}   // namespace f4m_141616670

// @f4 0x1416166a0
// BSTInterpolatorData<NiQuaternion>::~BSTInterpolatorData<NiQuaternion>   bslinearinterpolator.h:82
namespace f4m_1416166b0 {
struct Reference
{
    void* object;
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);

void BSTInterpolatorData_dtor_2(Reference* reference)
{
    void* object = (void*)((uintptr_t)reference->object & 0xfffffffffffffffeULL);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(object, false);
}
}   // namespace f4m_1416166b0

// @f4 0x141616720
// BSTScatterTableBase<BSTScatterTableTraits<SubgraphIdentifier,SubgraphClipData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:1024
namespace f4m_141616730 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_141616730

// @f4 0x1416167e0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BoundAnimationData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:1024
namespace f4m_1416167f0 {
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
}   // namespace f4m_1416167f0

// @f4 0x1416168b0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,LoadedGraphData const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:1024
namespace f4m_1416168c0 {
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
}   // namespace f4m_1416168c0

// @f4 0x141616980
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,ClipGeneratorData const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:1024
namespace f4m_141616990 {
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

void BSTScatterTableKernel_NoOpFunctor_4(TableEntry* entry, void** value);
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
void BSTScatterTableBase_dtor_4(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_4(entry, &entry->value);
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
}   // namespace f4m_141616990

// @f4 0x141616a50
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTTuple<float,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTab   bstscattertable.h:1024
namespace f4m_141616a60 {
struct BSFixedString {
    ~BSFixedString();
    const char* data;
};

struct Entry {
    BSFixedString key;
    uint64_t field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* heap;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_5(Entry* entry, uint64_t* value);
void ScrapHeap_Deallocate(void* heap, void* memory);

// Destroys every live entry, frees the entry block and resets the container.
void BSTScatterTableBase_dtor_5(Container* container) {
    Entry* entry = container->entries;
    if (entry) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor_5(entry, &entry->field_08);
                    entry->field_10 = 0;
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(container->heap, container->entries);
        container->count = 0;
        container->field_08 = 0;
        container->entries = 0;
    } else {
        container->count = 0;
        container->field_08 = 0;
    }
    container->field_0c = 0;
}
}   // namespace f4m_141616a60

// @f4 0x141616c60
// BSTSmartPointer<BoundAnimationData,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<BoundAnimationData,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_141616c70 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;

// Intrusive reference count of the block released below.
struct RefCountedBlock
{
    volatile long refCount;
};

void BoundAnimationData_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(void*,void*);
void MemoryManager_Deallocate(void*,void*,int);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void BSTSmartPointer_dtor(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    BoundAnimationData_dtor(object);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, (void*)&DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, object, false);
}
}   // namespace f4m_141616c70

// @f4 0x141616dc0
// LoadedGraphData::~LoadedGraphData   animationclipdatasingleton.cpp:141
namespace f4m_141616dd0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8;
    uint8_t pad10[0x18];
    Object3* m28;
};

struct Object2
{
    uint32_t m0;
    uint32_t m4;
    uint32_t m8;
    uint32_t mc;
};

struct Object3
{
    uint8_t pad0[0x8];
    void* m8;
    void* m10;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSFixedString_dtor(void* object);
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void BSTScatterTableBase_dtor_4(Object2* object);

static inline void FreeMemory(void* ptr)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, ptr, 0);
}

void LoadedGraphData_dtor(Object* object)
{
    Object3* entries = object->m28;
    Object2* table = (Object2*)((uint8_t*)object + 8);
    if (entries) {
        uint32_t count = table->m4;
        if (count) {
            uint32_t remaining = count;
            do {
                --remaining;
                if (entries->m10) {
                    void* str = entries->m8;
                    if (str) {
                        BSFixedString_dtor(str);
                        FreeMemory(str);
                    }
                    entries->m10 = nullptr;
                    BSFixedString_dtor(entries);
                }
                entries = (Object3*)((uint8_t*)entries + 0x18);
            } while (remaining);
        }
    } else {
        table->m4 = 0;
    }
    uint32_t value = table->m4;
    table->m8 = value;
    table->mc = value;
    BSTScatterTableBase_dtor_4(table);
}
}   // namespace f4m_141616dd0

// @f4 0x141616e90
// SubgraphAndOffsetDBData::~SubgraphAndOffsetDBData   animationclipdatasingleton.cpp:1356
namespace f4m_141616ea0 {
uint64_t BSAnimationDBData_dtor(uint64_t);
uint64_t AnimationClipDataSingleton_RemoveSubgraphAndOffsetData(uint64_t, uint64_t);

extern unsigned char DAT_142dbea98[];
extern uint64_t DAT_1458d0770;

uint64_t SubgraphAndOffsetDBData_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142dbea98);
    const uint64_t value191 = DAT_1458d0770;
    if (!(value191 == 0)) {
        const uint64_t value311 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        if (!(value311 == 0)) {
            AnimationClipDataSingleton_RemoveSubgraphAndOffsetData(value191, arg1 + 0x8);
        }
    }
    return BSAnimationDBData_dtor(arg1);
}
}   // namespace f4m_141616ea0

// @f4 0x141616ed0
// SubgraphClipData::~SubgraphClipData
namespace f4m_141616ee0 {
struct FixedString { const char* value; };
struct ResourceList { void* entries; uint32_t capacity; uint32_t allocator; };
struct ListState { uint32_t size; };
struct Registration
{
    void* registry;
    void* callback;
    void* context;
    void* token;
    void* owner;
};

struct RegisteredResources
{
    FixedString name;
    void* owner;
    Registration registration;
    ResourceList resources;
    ListState resourceState;
};

void BSTArray_Clear(ResourceList* resources, bool releaseStorage);
void BSTArrayBase_dtor(ListState* state);
void BSTArrayHeapAllocator_dtor(ResourceList* resources);
void BSTScatterTableKernel_NoOpFunctor_6();
void BSTScatterTableBase_KillTable_8(Registration* registration, void (*callback)(), bool remove);
void BSFixedString_dtor(FixedString* name);

void SubgraphClipData_dtor(RegisteredResources* entry)
{
    BSTArray_Clear(&entry->resources, true);
    BSTArrayBase_dtor(&entry->resourceState);
    BSTArrayHeapAllocator_dtor(&entry->resources);
    BSTScatterTableBase_KillTable_8(&entry->registration, BSTScatterTableKernel_NoOpFunctor_6, true);
    BSFixedString_dtor(&entry->name);
}
}   // namespace f4m_141616ee0

// @f4 0x141616f20
// BoundAnimationData::operator delete   animationclipdatasingleton.h:342
namespace f4m_141616f30 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BoundAnimationData_op_delete(void* object)
{
    if (object != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
}
}   // namespace f4m_141616f30

// @f4 0x141616f70
// ClipGeneratorData::operator delete   animationclipdatasingleton.h:291
namespace f4m_141616f80 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void ClipGeneratorData_op_delete(void* object)
{
    if (object != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
}
}   // namespace f4m_141616f80

// @f4 0x141616fc0
// BSTSmartPointer<BoundAnimationData,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_141616fd0 {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void BoundAnimationData_dtor(Counted* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* BSTSmartPointer_op_assign_2(Handle* handle, Handle* other)
{
    Counted* incoming = other->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            BoundAnimationData_dtor(previous);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace f4m_141616fd0

// @f4 0x141617040
// BSTSmartPointer<BoundAnimationData,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_141617050 {
// Intrusive ref-counted smart pointer assignment (refcount at offset 0); frees the old object when its count reaches zero.

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

struct RefCountedObject
{
    volatile long refCount;
};

void BoundAnimationData_dtor(RefCountedObject* a_object);

struct RefCountedPtr_141617050
{
    RefCountedObject* ptr;
};

RefCountedPtr_141617050* BSTSmartPointer_op_assign(RefCountedPtr_141617050* a_this, RefCountedObject* a_rhs)
{
    RefCountedObject* old = a_this->ptr;
    if (a_rhs != old) {
        if (a_rhs) {
            _InterlockedIncrement(&a_rhs->refCount);
        }
        a_this->ptr = a_rhs;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            BoundAnimationData_dtor(old);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(old, false);
        }
    }
    return a_this;
}
}   // namespace f4m_141617050

// @f4 0x141617190
// BSTArrayConstIterator<BSTTuple<float,BSFixedString> >::operator!=   bstarray.inl:1595
namespace f4m_1416171a0 {
class NiObject {
public:
    bool BSTArrayConstIterator_op_differs(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTArrayConstIterator_op_differs(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1416171a0

// @f4 0x1416171a0
// BSTArrayConstIterator<`anonymous namespace'::AnimBoundDataTemp>::operator!=   bstarray.inl:1595
namespace f4m_1416171b0 {
class NiObject {
public:
    bool BSTArrayConstIterator_op_differs_2(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTArrayConstIterator_op_differs_2(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1416171b0

// @f4 0x1416171b0
// BSTSmartPointer<BoundAnimationData,BSTSmartPointerIntrusiveRefCount>::operator!=   bstsmartpointer.h:290
namespace f4m_1416171c0 {
bool BSTSmartPointer_op_differs(const unsigned __int64* value, unsigned __int64 expected)
{
    return *value != expected;
}
}   // namespace f4m_1416171c0

// @f4 0x1416171c0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTTuple<float,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTab   bstscattertable.h:825
namespace f4m_1416171d0 {
class NiObject {
public:
    bool BSTScatterTableBase_ConstIterator_op_differs(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTScatterTableBase_ConstIterator_op_differs(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1416171d0

// @f4 0x1416171d0
// BSTArray<BSTTuple<float,BSFixedString>,BSScrapArrayAllocator>::operator[]   bstarray.inl:462
namespace f4m_1416171e0 {
struct Elem_1416171e0 { char pad[16]; };

struct Array_1416171e0
{
    char pad00[8];
    Elem_1416171e0* data;   // 0x08

    Elem_1416171e0* BSTArray_op_at(uint32_t index);
};

Elem_1416171e0* Array_1416171e0::BSTArray_op_at(uint32_t index)
{
    return &data[index];
}
}   // namespace f4m_1416171e0

// @f4 0x1416171e0
// BSTArray<BSTTuple<float,NiPoint3>,BSScrapArrayAllocator>::operator[]   bstarray.inl:462
namespace f4m_1416171f0 {
struct Item
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[0x8];
    Item* items;
};

Item* BSTArray_op_at_2(Object* object, uint32_t index)
{
    return &object->items[index];
}
}   // namespace f4m_1416171f0

// @f4 0x1416171f0
// BSTArray<BSTTuple<float,NiPoint3>,BSScrapArrayAllocator>::operator[]   bstarray.inl:471
namespace f4m_141617200 {
struct Item
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[0x8];
    Item* items;
};

Item* BSTArray_op_at_3(Object* object, uint32_t index)
{
    return &object->items[index];
}
}   // namespace f4m_141617200

// @f4 0x141617200
// BSTArray<BSTTuple<float,NiQuaternion>,BSScrapArrayAllocator>::operator[]   bstarray.inl:462
namespace f4m_141617210 {
struct Entry
{
    uint8_t unknown000[0x14];
};

struct Container
{
    uint8_t unknown000[0x8];
    Entry* entries;
};

Entry* BSTArray_op_at_4(Container* object, uint32_t index)
{
    return &object->entries[index];
}
}   // namespace f4m_141617210

// @f4 0x141617210
// BSTArray<BSTTuple<float,NiQuaternion>,BSScrapArrayAllocator>::operator[]   bstarray.inl:471
namespace f4m_141617220 {
struct Entry
{
    uint8_t unknown000[0x14];
};

struct Container
{
    uint8_t unknown000[0x8];
    Entry* entries;
};

Entry* BSTArray_op_at_5(Container* object, uint32_t index)
{
    return &object->entries[index];
}
}   // namespace f4m_141617220

// @f4 0x141617220
// BSTArray<BSTSmartPointer<BoundAnimationData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::operator[]   bstarray.inl:462
namespace f4m_141617230 {
// BSTArray_op_at_6: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_141617230 {
    uint64_t* data;  // 00

    uint64_t* BSTArray_op_at_6(uint32_t a_index);
};

uint64_t* Object_141617230::BSTArray_op_at_6(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace f4m_141617230

// @f4 0x141617230
// BSTArrayConstIterator<BSTTuple<float,BSFixedString> >::operator->   bstarray.inl:1614
namespace f4m_141617240 {
__int64 BSTArrayConstIterator_op_arrow(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141617240

// @f4 0x141617240
// BSTSmartPointer<BoundAnimationData,BSTSmartPointerIntrusiveRefCount>::operator->   bstsmartpointer.h:255
namespace f4m_141617250 {
__int64 BSTSmartPointer_op_arrow(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141617250

// @f4 0x141617250
// BSTArrayIterator<`anonymous namespace'::AnimBoundDataTemp>::operator*   bstarray.inl:1707
namespace f4m_141617260 {
__int64 BSTArrayIterator_op_times(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141617260

// @f4 0x141617260
// BSTArrayConstIterator<BSTTuple<float,BSFixedString> >::operator++   bstarray.inl:1627
namespace f4m_141617270 {
struct Obj {
    unsigned __int64 m_value;
};
Obj* BSTArrayConstIterator_op_increment(Obj* self) { self->m_value += 0x10; return self; }
}   // namespace f4m_141617270

// @f4 0x141617270
// BSTArrayIterator<`anonymous namespace'::AnimBoundDataTemp>::operator++   bstarray.inl:1729
namespace f4m_141617280 {
struct Obj {
    unsigned __int64 m_value;
};
Obj* BSTArrayIterator_op_increment(Obj* self) { self->m_value += 0x70; return self; }
}   // namespace f4m_141617280

// @f4 0x141617280
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTTuple<float,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTab   bstscattertable.h:829
namespace f4m_141617290 {
struct Entry
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

struct Iterator
{
    uint8_t* current;
    uint8_t* end;
};

Iterator* BSTScatterTableBase_ConstIterator_op_increment(Iterator* object)
{
    uint8_t* end = object->end;
    do
    {
        object->current += 0x18;
    } while (object->current < end && ((Entry*)object->current)->unknown010 == 0);
    return object;
}
}   // namespace f4m_141617290

// @f4 0x1416172a0
// DefaultPlusAndMultiplyCalculationPolicy<NiPoint3>::operator()   bslinearinterpolator.h:148
namespace f4m_1416172b0 {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

    NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
    NiPoint3& operator*=(float scale) {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }
    NiPoint3& operator+=(const NiPoint3& other) {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }

    float x;  // 0
    float y;  // 4
    float z;  // 8
};

template <class T>
class DefaultPlusAndMultiplyCalculationPolicy {
public:
    void operator()(const T& arFirstVal, const T& arSecondVal, float afPercent, T& arOutData) const;
};

// src: PC_PDB_2019 0x1416172b0
template <>
void DefaultPlusAndMultiplyCalculationPolicy<NiPoint3>::operator()(const NiPoint3& arFirstVal, const NiPoint3& arSecondVal, float afPercent, NiPoint3& arOutData) const
{
    arOutData = arFirstVal;
    arOutData *= 1.0f - afPercent;
    arOutData += arSecondVal * afPercent;
}
}   // namespace f4m_1416172b0

// @f4 0x141617320
// TupleUtils::FirstObjectSortingFunctor<float,BSFixedString>::operator()   bsttuple.h:128
namespace f4m_141617330 {
int TupleUtils_FirstObjectSortingFunctor_op_call(void* object, const float& left, const float& right)
{
    int result = 0;
    if (left > right)
        return 1;
    if (right > left)
        result = -1;
    return result;
}
}   // namespace f4m_141617330

// @f4 0x141617340
// BSContainer::HashMapDeleter<SubgraphIdentifier,SubgraphClipData *>::operator()   bsthashmaputils.h:36
namespace f4m_141617350 {
struct MemoryManager;
struct FixedString { const char* value; };
struct ResourceList { void* entries; uint32_t capacity; uint32_t allocator; };
struct ListState { uint32_t size; };
struct Registration
{
    void* registry;
    void* callback;
    void* context;
    void* token;
    void* owner;
};

struct RegisteredResources
{
    FixedString name;
    void* owner;
    Registration registration;
    ResourceList resources;
    ListState resourceState;

    void Release();
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void BSTArray_Clear(ResourceList* resources, bool releaseStorage);
void BSTArrayBase_dtor(ListState* state);
void BSTArrayHeapAllocator_dtor(ResourceList* resources);
void BSTScatterTableKernel_NoOpFunctor_6();
void BSTScatterTableBase_KillTable_8(Registration* registration, void (*callback)(), bool remove);
void BSFixedString_dtor(FixedString* name);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void RegisteredResources::Release()
{
    BSTArray_Clear(&resources, true);
    BSTArrayBase_dtor(&resourceState);
    BSTArrayHeapAllocator_dtor(&resources);
    BSTScatterTableBase_KillTable_8(&registration, BSTScatterTableKernel_NoOpFunctor_6, true);
    BSFixedString_dtor(&name);
}

uint32_t BSContainer_HashMapDeleter_op_call(void* context, void* key, RegisteredResources* entry)
{
    if (entry)
    {
        entry->Release();
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, entry, false);
    }
    return 1;
}
}   // namespace f4m_141617350

// @f4 0x1416173d0
// BSContainer::HashMapDeleter<BSFixedString,LoadedGraphData const *>::operator()   bsthashmaputils.h:36
namespace f4m_1416173e0 {
struct MemoryManager;
struct ResourceCollection;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void LoadedGraphData_dtor(ResourceCollection* collection);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

int32_t BSContainer_HashMapDeleter_op_call_2(void* owner, void* key, ResourceCollection* collection)
{
    if (collection)
    {
        LoadedGraphData_dtor(collection);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, collection, false);
    }
    return 1;
}
}   // namespace f4m_1416173e0

// @f4 0x141617420
// BSContainer::HashMapDeleter<BSFixedString,ClipGeneratorData const *>::operator()   bsthashmaputils.h:36
namespace f4m_141617430 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, void*, void*);

int BSContainer_HashMapDeleter_op_call_3(void* apArg1, void* apArg2, void* apArg3)
{
    if (apArg3 != 0)
    {
        BSFixedString_dtor(apArg3, apArg2, apArg3);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg3, 0);
    }
    return 1;
}
}   // namespace f4m_141617430

// @f4 0x1416174a0
// AutoRegisterCreator<SubgraphAndOffsetDBData,BSTCreateFactoryManager<BSFixedString,BSAnimationDBData,32> >::`scalar deleting destructor'
namespace f4m_1416174b0 {
class BSAnimationDBData;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<SubgraphAndOffsetDBData, BSTCreateFactoryManager<BSFixedString, BSAnimationDBData, 32>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSAnimationDBData>* AutoRegisterCreator_SubgraphAndOffsetDBData_ScalarDeletingDestructor(IBSTCreator<BSAnimationDBData>* object, uint32_t flags)
{
    object->IBSTCreator<BSAnimationDBData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1416174b0

// @f4 0x1416174f0
// AutoRegisterFactory<BSTDerivedCreator<SubgraphAndOffsetDBData,BSAnimationDBData>,BSTCreateFactoryManager<BSFixedString,BSAnimationDBData,32> >::`scalar deleting destructor'
namespace f4m_141617500 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class BSAnimationDBData;

// src: RTTI (IBSTCreator<BSAnimationDBData>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<BSAnimationDBData>::AutoRegisterFactory_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141617500

// @f4 0x141617540
// BSTDerivedCreator<SubgraphAndOffsetDBData,BSAnimationDBData>::`scalar deleting destructor'
namespace f4m_141617550 {
class BSAnimationDBData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<SubgraphAndOffsetDBData, BSAnimationDBData>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSAnimationDBData>* BSTDerivedCreator_SubgraphAndOffsetDBData_ScalarDeletingDestructor(IBSTCreator<BSAnimationDBData>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSAnimationDBData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_141617550

// @f4 0x141617590
// BSTScatterTableEntry<SubgraphIdentifier,SubgraphClipData *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1416175a0 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

struct Object1416175a0 {
    void* vftable;  // 00
    char pad08[8];
    void* link;     // 10

    Object1416175a0* BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags);
};

// Scalar deleting destructor: clear the link, then free the object when asked.
Object1416175a0* Object1416175a0::BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags)
{
    link = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1416175a0

// @f4 0x1416175e0
// BSTScatterTableEntry<BSFixedString,BoundAnimationData *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1416175f0 {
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
}   // namespace f4m_1416175f0

// @f4 0x141617640
// BSTScatterTableEntry<BSFixedString,LoadedGraphData const *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_141617650 {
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
}   // namespace f4m_141617650

// @f4 0x1416176a0
// BSTScatterTableEntry<BSFixedString,ClipGeneratorData const *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1416176b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor_4(void* apArg1, int apArg2)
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
}   // namespace f4m_1416176b0

// @f4 0x141617700
// BSTScatterTableEntry<BSFixedString,BSTTuple<float,bool>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_141617710 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor_5(void* apArg1, int apArg2)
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
}   // namespace f4m_141617710

// @f4 0x141617760
// BSTSmartPointer<BoundAnimationData,BSTSmartPointerIntrusiveRefCount>::`scalar deleting destructor'
namespace f4m_141617770 {
// Releases the object held by a smart pointer and reports the release to the
// allocation tracker.  The tracker is bypassed while its state is 2.

extern "C" {
void BoundAnimationData_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* tracker, void* state);
void MemoryManager_Deallocate(void* tracker, void* ptr, void* tag);
extern int DAT_1438cce00;
extern char DAT_1438cc980;
}

extern "C" long _InterlockedDecrement(volatile long* value);

struct RefCounted {
    long refCount;
};

struct ManagedPointer {
    RefCounted* object;

    ManagedPointer* BSTSmartPointer_scalar_deleting_destructor(unsigned int flags);
};

ManagedPointer* ManagedPointer::BSTSmartPointer_scalar_deleting_destructor(unsigned int flags) {
    RefCounted* object = this->object;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            BoundAnimationData_dtor(object);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_141617770

// @f4 0x141617800
// BSTTuple<float,BSFixedString>::`scalar deleting destructor'
namespace f4m_141617810 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

// Interned engine string.
struct BSFixedString
{
    const char* data;

    ~BSFixedString() { BSFixedString_dtor(this); }
    static void BSFixedString_dtor(BSFixedString* string) throw();
};

// Object holding a name after its first field.
struct NamedEntry
{
    void* owner;         // 0x00
    BSFixedString name;  // 0x08

    NamedEntry* BSTTuple_scalar_deleting_destructor(uint32_t flags);
};

// Deleting destructor: releases the name and frees the object when asked to.
NamedEntry* NamedEntry::BSTTuple_scalar_deleting_destructor(uint32_t flags)
{
    this->NamedEntry::~NamedEntry();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_141617810

// @f4 0x141617860
// `anonymous namespace'::AnimBoundDataTemp::`scalar deleting destructor'
namespace f4m_141617870 {
// Scalar deleting destructor: destroys the object and, when bit 0 of a_flags is set, returns its memory to the
// pooled heap.

struct HeapPool
{
	void MemoryManager_UpdateInitState(int32_t* a_initState);
	void MemoryManager_Deallocate(void* a_memory, int32_t a_flags);
};

extern HeapPool DAT_1438cc980;
extern int32_t DAT_1438cce00;

struct PooledObject
{
	void AnimBoundDataTemp_dtor();
	PooledObject* AnimBoundDataTemp_scalar_deleting_destructor(uint32_t a_flags);

	uint64_t unk00;  // 00
};

PooledObject* PooledObject::AnimBoundDataTemp_scalar_deleting_destructor(uint32_t a_flags)
{
	AnimBoundDataTemp_dtor();
	if (a_flags & 1) {
		if (DAT_1438cce00 != 2)
			DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
		DAT_1438cc980.MemoryManager_Deallocate(this, 0);
	}
	return this;
}
}   // namespace f4m_141617870

// @f4 0x1416178c0
// AnimationClipDataSingleton::`scalar deleting destructor'
namespace f4m_1416178d0 {
struct MemoryManager;
struct AnimationClipDataSingleton
{
    AnimationClipDataSingleton* AnimationClipDataSingleton_scalar_deleting_destructor(uint32_t deleteFlags);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void AnimationClipDataSingleton_dtor(AnimationClipDataSingleton* clipData);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

inline void FreeClipData(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}

AnimationClipDataSingleton* AnimationClipDataSingleton::AnimationClipDataSingleton_scalar_deleting_destructor(uint32_t deleteFlags)
{
    AnimationClipDataSingleton_dtor(this);
    if (deleteFlags & 1)
        FreeClipData(this);
    return this;
}
}   // namespace f4m_1416178d0

// @f4 0x141617920
// BoundAnimationData::`scalar deleting destructor'
namespace f4m_141617930 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BoundAnimationData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BoundAnimationData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BoundAnimationData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (apArg1 != 0)
        {
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
        }
    }
    return apArg1;
}
}   // namespace f4m_141617930

// @f4 0x141617980
// ClipGeneratorData::`scalar deleting destructor'
namespace f4m_141617990 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* ClipGeneratorData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSFixedString_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (apArg1 != 0)
        {
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
        }
    }
    return apArg1;
}
}   // namespace f4m_141617990

// @f4 0x1416179e0
// LoadedGraphData::`scalar deleting destructor'
namespace f4m_1416179f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void LoadedGraphData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* LoadedGraphData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    LoadedGraphData_dtor(apArg1, apArg2);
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
}   // namespace f4m_1416179f0

// @f4 0x141617a40
// SubgraphAndOffsetDBData::`scalar deleting destructor'
namespace f4m_141617a50 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern int DAT_1438cce00;
extern unsigned char DAT_142dbea98[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_1458d0770;
void* BSAnimationDBData_dtor(void*);
void* AnimationClipDataSingleton_RemoveSubgraphAndOffsetData(void*, void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* SubgraphAndOffsetDBData_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142dbea98;
    if (DAT_1458d0770 != 0 && apArg1->m8 != 0)
    {
        AnimationClipDataSingleton_RemoveSubgraphAndOffsetData(DAT_1458d0770, &apArg1->m8);
    }
    BSAnimationDBData_dtor(apArg1);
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
}   // namespace f4m_141617a50

// @f4 0x141617ac0
// SubgraphClipData::`scalar deleting destructor'
namespace f4m_141617ad0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* manager, int* state);
void BSTScatterTableKernel_NoOpFunctor_6(void* p);
void BSTScatterTableBase_KillTable_8(void* p, void (*dtor)(void*), bool flag);
void BSTArray_Clear(void* p, bool flag);
void BSTArrayHeapAllocator_dtor(void* p);
void BSTArrayBase_dtor(void* p);

class BSFixedString
{
public:
    ~BSFixedString();
    const char* data;
};

struct Holder_141617ad0
{
    BSFixedString name;        // 0x00
    char pad08[8];
    char list[0x28];           // 0x10
    char alloc[0x10];          // 0x38
    char base[0x10];           // 0x48

    void* SubgraphClipData_scalar_deleting_destructor(uint32_t flags);
    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(memory, false);
    }
};

void* Holder_141617ad0::SubgraphClipData_scalar_deleting_destructor(uint32_t flags)
{
    BSTArray_Clear(alloc, true);
    BSTArrayBase_dtor(base);
    BSTArrayHeapAllocator_dtor(alloc);
    BSTScatterTableBase_KillTable_8(list, BSTScatterTableKernel_NoOpFunctor_6, true);
    name.~BSFixedString();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_141617ad0

// @f4 0x141617b70
// BSTArray<BSTTuple<float,NiPoint3>,BSScrapArrayAllocator>::Add   bstarray.inl:602
namespace f4m_141617b80 {
class NiPoint3
{
public:
    float x;
    float y;
    float z;
};

template <class T1, class T2>
struct BSTTuple
{
    T1 First;
    T2 Second;
};

class ScrapHeap;

// The scrap heap block of a BSTArray.
class BSScrapArrayAllocator
{
public:
    ScrapHeap* pHeap;
    void* data;
    uint32_t capacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Add(T&& amValue);
};

// src: PC_PDB_2019 0x141617b80
template <>
uint32_t BSTArray<BSTTuple<float, NiPoint3>, BSScrapArrayAllocator>::Add(BSTTuple<float, NiPoint3>&& amValue)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
    uint32_t uiIndex = AddUninitialized(kFunctor, capacity, sizeof(BSTTuple<float, NiPoint3>));
    new (static_cast<BSTTuple<float, NiPoint3>*>(data) + uiIndex) BSTTuple<float, NiPoint3>(std::move(amValue));
    return uiIndex;
}
}   // namespace f4m_141617b80

// @f4 0x141617be0
// BSTArray<BSTTuple<float,NiQuaternion>,BSScrapArrayAllocator>::Add   bstarray.inl:602
namespace f4m_141617bf0 {
// The allocator of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* data;
    uint32_t capacity;
};

// One 0x14-byte element.
// src: reasoned name
struct ArrayElement
{
    int m_iField00;  // +0x00
    int m_iField04;  // +0x04
    int m_iField08;  // +0x08
    int m_iField0C;  // +0x0C
    int m_iField10;  // +0x10
};

// The array instance.
// src: reasoned name
struct ScrapArray
{
    char pad0[0x08];
    void* m_pData;              // +0x08
    unsigned int m_uiCapacity;  // +0x10
    char pad14[0x04];
    BSTArrayBase m_base;        // +0x18
};

// Appends a copy of the element and returns its index.
// src: reasoned name
uint32_t BSTArray_Add_3(ScrapArray* self, const ArrayElement* src)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor((BSScrapArrayAllocator*)self);
    uint32_t index = self->m_base.AddUninitialized(functor, self->m_uiCapacity, sizeof(ArrayElement));

    ArrayElement* element = (ArrayElement*)((char*)self->m_pData + index * sizeof(ArrayElement));
    if (element)
        *element = *src;
    return index;
}
}   // namespace f4m_141617bf0

// @f4 0x141617c60
// BSTArray<BSTSmartPointer<BoundAnimationData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_141617c70 {
// The reference count that BSTSmartPointerIntrusiveRefCount uses.  src: modding community (Buffout 4 PDB)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class BoundAnimationData : public BSIntrusiveRefCounted {
};

// The policy of BSTSmartPointer for objects that carry their own count.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* object) { _InterlockedIncrement(&object->refCount); }
};

// A counted reference.  src: modding community (Buffout 4 PDB)
template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other)
        : object(other.object)
    {
        if (other.object) {
            RefManager<T>::Acquire(other.object);
        }
    }

    T* object;
};

typedef BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount> BoundAnimationDataPtr;

// BSTArray<BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BoundAnimationDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BoundAnimationDataPtr& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t BoundAnimationDataPtrArray::Add(const BoundAnimationDataPtr& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BoundAnimationDataPtr));
    if (index != (uint32_t)-1) {
        new (&static_cast<BoundAnimationDataPtr*>(data)[index]) BoundAnimationDataPtr(item);
    }
    return index;
}
}   // namespace f4m_141617c70

// @f4 0x141617cd0
// BSTArray<BSTTuple<float,BSFixedString>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141617ce0 {
struct BSTTupleFloatBSFixedString;  // BSTTuple<float,BSFixedString>
class ScrapHeap;

// BSTArray<BSTTuple<float,BSFixedString>, BSScrapArrayAllocator>
struct BSTTupleFloatBSFixedStringArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleFloatBSFixedStringArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<float,BSFixedString>) */);
}
}   // namespace f4m_141617ce0

// @f4 0x141617d10
// BSTArray<BSTTuple<float,NiPoint3>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141617d20 {
struct BSTTupleFloatNiPoint3;  // BSTTuple<float,NiPoint3>
class ScrapHeap;

// BSTArray<BSTTuple<float,NiPoint3>, BSScrapArrayAllocator>
struct BSTTupleFloatNiPoint3ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleFloatNiPoint3ArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<float,NiPoint3>) */);
}
}   // namespace f4m_141617d20

// @f4 0x141617d50
// BSTArray<BSTTuple<float,NiQuaternion>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141617d60 {
struct BSTTupleFloatNiQuaternion;  // BSTTuple<float,NiQuaternion>
class ScrapHeap;

// BSTArray<BSTTuple<float,NiQuaternion>, BSScrapArrayAllocator>
struct BSTTupleFloatNiQuaternionArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleFloatNiQuaternionArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 20  /* sizeof(BSTTuple<float,NiQuaternion>) */);
}
}   // namespace f4m_141617d60

// @f4 0x141617d90
// BSTArray<`anonymous namespace'::AnimBoundDataTemp,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141617da0 {
struct Anonymous_namespace_AnimBoundDataTemp;  // `anonymous_namespace'::AnimBoundDataTemp
class ScrapHeap;

// BSTArray<`anonymous_namespace'::AnimBoundDataTemp, BSScrapArrayAllocator>
struct Anonymous_namespace_AnimBoundDataTempArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_AnimBoundDataTempArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 112  /* sizeof(`anonymous_namespace'::AnimBoundDataTemp) */);
}
}   // namespace f4m_141617da0

// @f4 0x141617dd0
// BSTArray<BSTSmartPointer<BoundAnimationData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141617de0 {
struct BSTSmartPointerBoundAnimationDataBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BoundAnimationData,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<BoundAnimationData,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerBoundAnimationDataBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerBoundAnimationDataBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<BoundAnimationData,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_141617de0

// @f4 0x141617e10
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<SubgraphIdentifier,SubgraphClipData *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_141617e20 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141617e20

// @f4 0x141617e60
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,BoundAnimationData *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_141617e70 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct TableEntry
{
    const void* key;
    void* value;
    TableEntry* next;
};

void* BSTScatterTableHeapAllocator_Allocate_2(void*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, sizeof(TableEntry) * count, 0, false);
}
}   // namespace f4m_141617e70

// @f4 0x141617eb0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,LoadedGraphData const *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_141617ec0 {
struct MemoryManager;
struct ContainerAllocator;
struct TableEntry
{
    uint64_t key;
    void* value;
    TableEntry* next;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

TableEntry* BSTScatterTableHeapAllocator_Allocate_3(ContainerAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return static_cast<TableEntry*>(MemoryManager_Allocate(&DAT_1438cc980, count * sizeof(TableEntry), 0, false));
}
}   // namespace f4m_141617ec0

// @f4 0x141617f00
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,ClipGeneratorData const *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_141617f10 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_4(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141617f10

// @f4 0x141617f50
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,BSFixedString,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_141617f60 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_5(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141617f60

// @f4 0x141618040
// BSTArray<BSTTuple<float,BSFixedString>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_141618050 {
struct BSFixedString
{
    uint64_t unknown000;
    ~BSFixedString();
};

struct Object
{
    uint8_t unknown000[0x8];
    BSFixedString* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

void BSScrapArrayAllocator_Deallocate(Object* object);

void BSTArray_Clear_2(Object* object, bool flag)
{
    BSFixedString* entries = object->entries;
    if (entries != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            BSFixedString* current = entries + 1;
            uint64_t remaining = count;
            do
            {
                current->~BSFixedString();
                current += 2;
            } while (--remaining != 0);
        }
        if (flag)
            BSScrapArrayAllocator_Deallocate(object);
        object->count = 0;
    }
}
}   // namespace f4m_141618050

// @f4 0x1416180b0
// BSTArray<BSTTuple<float,NiPoint3>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1416180c0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_3(bool enable);
};

void NiCamera::BSTArray_Clear_3(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1416180c0

// @f4 0x1416180e0
// BSTArray<BSTTuple<float,NiQuaternion>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1416180f0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_4(bool enable);
};

void NiCamera::BSTArray_Clear_4(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1416180f0

// @f4 0x141618110
// BSTArray<`anonymous namespace'::AnimBoundDataTemp,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_141618120 {
void AnimBoundDataTemp_dtor(uint64_t);
void BSScrapArrayAllocator_Deallocate(uint64_t);

void BSTArray_Clear_5(int64_t argument1,char argument2)



{

  int64_t value1;

  uint64_t value2;

  

  value1 = *(int64_t *)(argument1 + 8);

  if (value1 != 0) {

    if (*(uint32_t *)(argument1 + 0x18) != 0) {

      value2 = (uint64_t)*(uint32_t *)(argument1 + 0x18);

      do {

        AnimBoundDataTemp_dtor((uint64_t)(value1));

        value1 = value1 + 0x70;

        value2 = value2 - 1;

      } while (value2 != 0);

    }

    if (argument2 != '\0') {

      BSScrapArrayAllocator_Deallocate((uint64_t)(argument1));

    }

    *(uint32_t *)(argument1 + 0x18) = 0;

  }

  return;

}
}   // namespace f4m_141618120

// @f4 0x141618180
// BSTArray<BSTSmartPointer<BoundAnimationData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141618190 {
// An array element carries its reference count at +0 and is destroyed by a
// plain (non-virtual) routine.  src: reasoned from the call site
class RefCountedElement {
public:
    volatile long refCount;   // +0x00
};

// Array header: block at +0, capacity at +8, element count at +0x10.
struct ElementArray : BSTArrayHeapAllocator, BSTArrayBase {};

void BoundAnimationData_dtor(RefCountedElement* element);
extern void MemoryManager_UpdateInitState(unsigned char* heap, int* state);
extern void MemoryManager_Deallocate(unsigned char* heap, void* block, void* flags);
extern unsigned char DAT_1438cc980;
extern int DAT_1438cce00;

void BSTArray_Clear(ElementArray* self, bool freeMemory)
{
    RefCountedElement** items = static_cast<RefCountedElement**>(self->data);
    if (items != nullptr) {
        uint32_t count = self->size;
        if (count != 0) {
            uint64_t i = count;
            do {
                RefCountedElement* element = *items;
                if (element != nullptr) {
                    if (_InterlockedDecrement(&element->refCount) == 0) {
                        BoundAnimationData_dtor(element);
                        if (DAT_1438cce00 != 2) {
                            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                        }
                        MemoryManager_Deallocate(&DAT_1438cc980, element, nullptr);
                    }
                }
                ++items;
            } while (--i != 0);
        }
        if (freeMemory) {
            self->Deallocate();
        }
        self->size = 0;
    }
}
}   // namespace f4m_141618190

// @f4 0x141618280
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BoundAnimationData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:209
namespace f4m_141618290 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void BSFixedString_ctor_3(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    BSFixedString_ctor_3(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_141618290

// @f4 0x141618320
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,ClipGeneratorData const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:209
namespace f4m_141618330 {
// The object being built: an interned string followed by two pointers.
// src: reasoned name
struct Record {
    void* name;    // +0x00 (BSFixedString)
    void* value;   // +0x08
    void* owner;   // +0x10
};

// Copies an interned string into the destination.  src: BSFixedString copy ctor
extern "C" void BSFixedString_ctor_3(void* self, const void* source);

// Builds the record when there is room for it.  src: reasoned name
void BSTScatterTableKernel_ConstructEntry_3(Record* self, void* owner, const void* name, void** value)
{
    if (self == NULL)
        return;

    BSFixedString_ctor_3(self, name);

    void* stored = *value;
    self->owner = owner;
    self->value = stored;
}
}   // namespace f4m_141618330

// @f4 0x141618370
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTTuple<float,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterT   bstscattertable.h:209
namespace f4m_141618380 {
struct Pair_141618380
{
    Pair_141618380(const Pair_141618380& o) throw() : value(o.value), flag(o.flag) {}
    uint32_t value;             // 0x00
    uint8_t flag;               // 0x04
};

void* BSFixedString_ctor_3(void* self, const void* src) throw();

struct BSFixedString_141618380
{
    explicit BSFixedString_141618380(const void* src) throw() { BSFixedString_ctor_3(this, src); }

    void* data;
};

struct Entry_141618380
{
    Entry_141618380(void* owner, const void* name, const Pair_141618380* pair) throw()
        : name(name), pair(*pair), owner(owner) {}
    BSFixedString_141618380 name;
    Pair_141618380 pair;
    void* owner;
};

inline void* operator new(size_t, void* p) throw() { return p; }

void BSTScatterTableKernel_ConstructEntry_5(void* mem, void* owner, const void* name, const Pair_141618380* pair)
{
    new (mem) Entry_141618380(owner, name, pair);
}
}   // namespace f4m_141618380

// @f4 0x1416183c0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:209
namespace f4m_1416183d0 {
uint64_t BSFixedString_ctor_3(uint64_t, uint64_t);

void BSTScatterTableKernel_ConstructEntry_4(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (!(arg1 == 0)) {
        BSFixedString_ctor_3(arg1, arg3);
        BSFixedString_ctor_3(arg1 + 0x8, arg4);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg2;
    }
}
}   // namespace f4m_1416183d0

// @f4 0x141618410
// BSTDerivedCreator<SubgraphAndOffsetDBData,BSAnimationDBData>::Create   bstcreatefactory.h:110
namespace f4m_141618420 {
struct Result1;

struct Member8_Result1
{
	char data[0x8];
};

struct Result1
{
	void** pVtable;
	Member8_Result1 k8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142dbea98[];
void MemoryManager_UpdateInitState(void*, void*);
void SubgraphIdentifier_ctor(void*);

Result1* BSTDerivedCreator_Create()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x10, 0, false));
	if (r1)
	{
	r1->pVtable = DAT_142dbea98;
	SubgraphIdentifier_ctor(&r1->k8);
	return r1;
	}
	return r1;
}
}   // namespace f4m_141618420

// @f4 0x141618480
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<SubgraphIdentifier,SubgraphClipData *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_141618490 {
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
}   // namespace f4m_141618490

// @f4 0x1416184c0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,BoundAnimationData *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1416184d0 {
struct MemoryManager;
struct HeapAllocator;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_2(HeapAllocator*, void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}
}   // namespace f4m_1416184d0

// @f4 0x141618500
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,LoadedGraphData const *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_141618510 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_3(void* allocator, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141618510

// @f4 0x141618540
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,ClipGeneratorData const *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_141618550 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_4(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141618550

// @f4 0x141618590
// BSTDerivedCreator<SubgraphAndOffsetDBData,BSAnimationDBData>::Destroy   bstcreatefactory.h:111
#pragma push_macro("BSAnimationDBData_DESTRUCTOR_DECLARED")
namespace f4m_1416185a0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSAnimationDBData_DESTRUCTOR_DECLARED
#define BSAnimationDBData_DESTRUCTOR_DECLARED
class BSAnimationDBData {
public:
    virtual ~BSAnimationDBData();
};
#endif

void BSTDerivedCreator_Destroy(void*, BSAnimationDBData* product)
{
    delete product;
}
}   // namespace f4m_1416185a0
#pragma pop_macro("BSAnimationDBData_DESTRUCTOR_DECLARED")

// @f4 0x1416185b0
// BSTScatterTableKernel<BSTScatterTableTraits<SubgraphIdentifier,SubgraphClipData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:211
namespace f4m_1416185c0 {
struct Self1416185c0 {
    void* f0;
    void* f1;
    void* value;
};

void BSTScatterTableKernel_DestructEntry(Self1416185c0* self)
{
    self->value = nullptr;
}
}   // namespace f4m_1416185c0

// @f4 0x1416185c0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BoundAnimationData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:211
namespace f4m_1416185d0 {
void BSFixedString_dtor(void*);

class TESObjectREFR {
public:
    void BSTScatterTableKernel_DestructEntry_2();
};

void TESObjectREFR::BSTScatterTableKernel_DestructEntry_2()
{
    *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 0x10) = nullptr;
    BSFixedString_dtor(this);
}
}   // namespace f4m_1416185d0

// @f4 0x1416185d0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,LoadedGraphData const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:211
namespace f4m_1416185e0 {
void BSFixedString_dtor(void*);

class TESObjectREFR {
public:
    void BSTScatterTableKernel_DestructEntry_3();
};

void TESObjectREFR::BSTScatterTableKernel_DestructEntry_3()
{
    *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 0x10) = nullptr;
    BSFixedString_dtor(this);
}
}   // namespace f4m_1416185e0

// @f4 0x1416185e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,ClipGeneratorData const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:211
namespace f4m_1416185f0 {
void BSFixedString_dtor(void*);

class TESObjectREFR {
public:
    void BSTScatterTableKernel_DestructEntry_4();
};

void TESObjectREFR::BSTScatterTableKernel_DestructEntry_4()
{
    *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 0x10) = nullptr;
    BSFixedString_dtor(this);
}
}   // namespace f4m_1416185f0

// @f4 0x1416185f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTTuple<float,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterT   bstscattertable.h:211
namespace f4m_141618600 {
void BSFixedString_dtor(void*);

class TESObjectREFR {
public:
    void BSTScatterTableKernel_DestructEntry_5();
};

void TESObjectREFR::BSTScatterTableKernel_DestructEntry_5()
{
    *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 0x10) = nullptr;
    BSFixedString_dtor(this);
}
}   // namespace f4m_141618600

// @f4 0x141618600
// BSTArray<BSTTuple<float,BSFixedString>,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141618610 {
class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* allocator;
    void* data;
    uint32_t capacity;
};

class BSFixedString;
extern void BSFixedString_dtor(BSFixedString* string);

class BSFixedString {
    const char* text;
public:
    ~BSFixedString() { BSFixedString_dtor(this); }
};

template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x141618610
void BSTArray<BSTTuple<float, BSFixedString>, BSScrapArrayAllocator>::DestructItems(
    unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BSTTuple<float, BSFixedString> Item;
    Item* first = static_cast<Item*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        first[i].~Item();
}
}   // namespace f4m_141618610

// @f4 0x141618660
// BSTArray<`anonymous namespace'::AnimBoundDataTemp,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141618670 {
void AnimBoundDataTemp_dtor(void* element);

struct Element112_141618670
{
    uint8_t unk00[0x70];
};

struct ElementOwner_141618670
{
    void* unk00;
    Element112_141618670* elements;
};

void BSTArray_DestructItems(ElementOwner_141618670* owner, uint32_t index, uint32_t count)
{
    Element112_141618670* element = &owner->elements[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        AnimBoundDataTemp_dtor(element);
        ++element;
    }
}
}   // namespace f4m_141618670

// @f4 0x1416186a0
// BSTArray<BSTSmartPointer<BoundAnimationData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1416186b0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// A reference-counted object whose class is not identified yet; the count is its first field.
struct Unknown1401e7e60Object_1416186b0 {
    long refCount;
};

void BoundAnimationData_dtor(Unknown1401e7e60Object_1416186b0* object);

// A buffer of references to Unknown1401e7e60Object_1416186b0.
struct Unknown1401ed170Buffer_1416186b0 {
    Unknown1401e7e60Object_1416186b0** entries;
};

void BSTArray_DestructItems_2(Unknown1401ed170Buffer_1416186b0* buffer, uint32_t index, uint32_t count)
{
    Unknown1401e7e60Object_1416186b0** entry = buffer->entries + index;
    for (uint32_t i = 0; i < count; ++i, ++entry) {
        Unknown1401e7e60Object_1416186b0* object = *entry;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            BoundAnimationData_dtor(object);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(object, false);
        }
    }
}
}   // namespace f4m_1416186b0

// @f4 0x141618820
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSTTuple<float,bool>,BSTDefaultScrapScatterTable<BSFixedString,BSTTuple<float,bool> > > >::GetAt   bsthashmap.h:388
namespace f4m_141618830 {
#pragma pack(push,1)


struct Obj;
struct Sub
{
    int m_i0;
    unsigned char m_u4;
};

struct Obj
{
    char pad000[8];
    Sub m_sub;
};

extern "C" void BSFixedString_op_assign(void* a1, void* a2);

void BSTHashMapBase_GetAt(void* self, Obj** a2, void* a3, Sub* a4)
{
    if (*a2 == NULL)
        return;
    BSFixedString_op_assign(a3, *a2);
    if (&(*a2)->m_sub == a4)
        return;
    *a4 = (*a2)->m_sub;
}
}   // namespace f4m_141618830

// @f4 0x141618880
// BSTScatterTableKernel<BSTScatterTableTraits<SubgraphIdentifier,SubgraphClipData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:301
namespace f4m_141618890 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* BSTScatterTableKernel_GetAt_7(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_141618890

// @f4 0x1416188e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BoundAnimationData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:301
namespace f4m_1416188f0 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* BSTScatterTableKernel_GetAt_8(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_1416188f0

// @f4 0x141618940
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,LoadedGraphData const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:301
namespace f4m_141618950 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* BSTScatterTableKernel_GetAt_9(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_141618950

// @f4 0x1416189a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,ClipGeneratorData const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:301
namespace f4m_1416189b0 {
struct RegistryEntry
{
    const void* key;
    void* value;
    RegistryEntry* next;
};

struct RegistryBuckets
{
    uint32_t freeCount;
    uint32_t capacity;
    uint32_t probeHint;
    RegistryEntry* sentinel;
};

RegistryEntry* BSTScatterTableKernel_GetAt_10(const RegistryBuckets* table, RegistryEntry* entries,
                             uint32_t hash, const void* const& key)
{
    RegistryEntry* match = 0;
    if (entries)
    {
        size_t mask = table->capacity - 1;
        RegistryEntry* entry = entries + (mask & static_cast<size_t>(hash));
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    match = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return match;
}
}   // namespace f4m_1416189b0

// @f4 0x141618a00
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTTuple<float,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterT   bstscattertable.h:301
namespace f4m_141618a10 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* BSTScatterTableKernel_GetAt_11(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_141618a10

// @f4 0x141618a60
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:301
namespace f4m_141618a70 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* BSTScatterTableKernel_GetAt_12(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_141618a70

// @f4 0x141618ac0
// BSTScatterTableBase<BSTScatterTableTraits<SubgraphIdentifier,SubgraphClipData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:1133
namespace f4m_141618ad0 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_141618ad0
{
    uint64_t key;
    uint64_t value;
    HashEntry_141618ad0* next;
};

struct HashMap_141618ad0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_141618ad0* sentinel;
    uint64_t unk18;
    HashEntry_141618ad0* entries;
};

bool BSTScatterTableBase_GetAtImpl(HashMap_141618ad0* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry_141618ad0* found = nullptr;
    if (map->entries) {
        HashEntry_141618ad0* entry = &map->entries[hash & (map->capacity - 1)];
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
}   // namespace f4m_141618ad0

// @f4 0x141618b60
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BoundAnimationData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:1133
namespace f4m_141618b70 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_141618b70
{
    uint64_t key;
    uint64_t value;
    HashEntry_141618b70* next;
};

struct HashMap_141618b70
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_141618b70* sentinel;
    uint64_t unk18;
    HashEntry_141618b70* entries;
};

bool BSTScatterTableBase_GetAtImpl_2(HashMap_141618b70* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry_141618b70* found = nullptr;
    if (map->entries) {
        HashEntry_141618b70* entry = &map->entries[hash & (map->capacity - 1)];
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
}   // namespace f4m_141618b70

// @f4 0x141618c00
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,LoadedGraphData const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:1133
namespace f4m_141618c10 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_141618c10
{
    uint64_t key;
    uint64_t value;
    HashEntry_141618c10* next;
};

struct HashMap_141618c10
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_141618c10* sentinel;
    uint64_t unk18;
    HashEntry_141618c10* entries;
};

bool BSTScatterTableBase_GetAtImpl_3(HashMap_141618c10* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry_141618c10* found = nullptr;
    if (map->entries) {
        HashEntry_141618c10* entry = &map->entries[hash & (map->capacity - 1)];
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
}   // namespace f4m_141618c10

// @f4 0x141618ca0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,ClipGeneratorData const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:1133
namespace f4m_141618cb0 {
// BSCRC32::GenerateCRC  // src: PDB 1.10.155
void BSCRC32_GenerateCRC(uint32_t* outHash, const void* data, int seed);

// src: PDB 1.10.155
struct BSFixedString {
    const char* pData;
};

// src: PDB 1.10.155
struct ClipGeneratorData;

// src: PDB 1.10.155
struct ScatterEntry {
    BSFixedString Key;
    const ClipGeneratorData* Value;
    ScatterEntry* pNext;
};

// src: PDB 1.10.155
struct ScatterTable {
    char gap0;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
    char gap18[8];
    ScatterEntry* pTable;
};

// BSTScatterTableBase<BSFixedString, ClipGeneratorData const*>::GetAtImpl  // src: PDB 1.10.155
bool BSTScatterTableBase_GetAtImpl_4(ScatterTable* table, const BSFixedString* key, const ClipGeneratorData** value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key->pData, 0);

    ScatterEntry* pTable = table->pTable;
    ScatterEntry* found = nullptr;
    if (pTable != nullptr)
    {
        ScatterEntry* entry = &pTable[hash & (table->uiSize - 1)];
        if (entry != nullptr && entry->pNext != nullptr)
        {
            const char* keyData = key->pData;
            do
            {
                if (entry->Key.pData == keyData)
                {
                    found = entry;
                    goto done;
                }
                entry = entry->pNext;
            } while (entry != nullptr && entry != table->pTerminator);
        }
    }

done:
    bool result = (found != nullptr);
    if (result)
        *value = found->Value;
    return result;
}
}   // namespace f4m_141618cb0

// @f4 0x141618d40
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTTuple<float,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTab   bstscattertable.h:1406
namespace f4m_141618d50 {
// The object whose value is copied out.  src: reasoned name
struct SourceRecord {
    char pad00[0x08];
    uint32_t value;    // +0x08
    uint8_t flag;      // +0x0c
};

// The destination of the copy.  src: reasoned name
struct TargetRecord {
    uint32_t value;   // +0x00
    uint8_t flag;     // +0x04
};

void BSFixedString_op_assign(void* a, void* b);

// Copies the source record into the target.  src: reasoned name
void BSTScatterTableBase_GetAtImpl_5(void* unused, SourceRecord** source, void* arg3, TargetRecord* target)
{
    if (*source == NULL)
        return;

    BSFixedString_op_assign(arg3, *source);

    uint32_t* value = (uint32_t*)((char*)*source + 8);
    if (value == (uint32_t*)target)
        return;

    target->value = value[0];
    target->flag = ((uint8_t*)value)[4];
}
}   // namespace f4m_141618d50

// @f4 0x141618d90
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:1133
namespace f4m_141618da0 {
struct MapNode {
    uint64_t key;
    void* value;
    MapNode* next;
};

struct MapHeader {
    uint32_t unk00;
    uint32_t bucketCount;
    uint64_t unk08;
    MapNode* endSentinel;
    uint64_t unk18;
    MapNode* buckets;
};

void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
void BSFixedString_op_assign(void* out, void* value);

bool BSTScatterTableBase_GetAtImpl_6(MapHeader* self, uint64_t* keyPtr, void* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *keyPtr, 0);

    MapNode* found = nullptr;
    MapNode* buckets = self->buckets;
    if (buckets) {
        MapNode* node = &buckets[(size_t)(self->bucketCount - 1u) & hash];
        if (node && node->next) {
            do {
                if (node->key == *keyPtr) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node && node != self->endSentinel);
        }
    }

    bool result = (found != nullptr);
    if (result)
        BSFixedString_op_assign(out, &found->value);
    return result;
}
}   // namespace f4m_141618da0

// @f4 0x141618e30
// SubgraphAndOffsetDBData::GetDBDataTypeImpl   animationclipdatasingleton.cpp:1365
namespace f4m_141618e40 {
extern char SubgraphClipDataDBDataNameSC_f;

class BGSProcedureRangeExecState
{
public:
    const void* SubgraphAndOffsetDBData_GetDBDataTypeImpl() const;
};

const void* BGSProcedureRangeExecState::SubgraphAndOffsetDBData_GetDBDataTypeImpl() const
{
    return &SubgraphClipDataDBDataNameSC_f;
}
}   // namespace f4m_141618e40

// @f4 0x141618e40
// BSTScatterTableKernel<BSTScatterTableTraits<SubgraphIdentifier,SubgraphClipData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:236
namespace f4m_141618e50 {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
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
}   // namespace f4m_141618e50

// @f4 0x141618ea0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BoundAnimationData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:236
namespace f4m_141618eb0 {
// BSTScatterTableEntry<BSFixedString, BoundAnimationData*>: one slot of the hash table.
struct BSFixedStringBoundAnimationDataEntry {
    void* key;
    void* value;
    BSFixedStringBoundAnimationDataEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BoundAnimationData*: the counts of a hash table.
struct BSFixedStringBoundAnimationDataEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBoundAnimationDataEntry* GetNewEntry(BSFixedStringBoundAnimationDataEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBoundAnimationDataEntry* BSFixedStringBoundAnimationDataEntryKernel::GetNewEntry(BSFixedStringBoundAnimationDataEntry* entries)
{
    BSFixedStringBoundAnimationDataEntry* entry = nullptr;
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
}   // namespace f4m_141618eb0

// @f4 0x141618f00
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,LoadedGraphData const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:236
namespace f4m_141618f10 {
// BSTScatterTableEntry<BSFixedString, LoadedGraphData*>: one slot of the hash table.
struct BSFixedStringLoadedGraphDataEntry {
    void* key;
    void* value;
    BSFixedStringLoadedGraphDataEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values LoadedGraphData*: the counts of a hash table.
struct BSFixedStringLoadedGraphDataEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringLoadedGraphDataEntry* GetNewEntry(BSFixedStringLoadedGraphDataEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringLoadedGraphDataEntry* BSFixedStringLoadedGraphDataEntryKernel::GetNewEntry(BSFixedStringLoadedGraphDataEntry* entries)
{
    BSFixedStringLoadedGraphDataEntry* entry = nullptr;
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
}   // namespace f4m_141618f10

// @f4 0x141618f60
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,ClipGeneratorData const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:236
namespace f4m_141618f70 {
// BSTScatterTableEntry<BSFixedString, ClipGeneratorData*>: one slot of the hash table.
struct BSFixedStringClipGeneratorDataEntry {
    void* key;
    void* value;
    BSFixedStringClipGeneratorDataEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values ClipGeneratorData*: the counts of a hash table.
struct BSFixedStringClipGeneratorDataEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringClipGeneratorDataEntry* GetNewEntry(BSFixedStringClipGeneratorDataEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringClipGeneratorDataEntry* BSFixedStringClipGeneratorDataEntryKernel::GetNewEntry(BSFixedStringClipGeneratorDataEntry* entries)
{
    BSFixedStringClipGeneratorDataEntry* entry = nullptr;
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
}   // namespace f4m_141618f70

// @f4 0x141618fc0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTTuple<float,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterT   bstscattertable.h:236
namespace f4m_141618fd0 {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_6(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry_6(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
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
}   // namespace f4m_141618fd0

// @f4 0x141619020
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:236
namespace f4m_141619030 {
// BSTScatterTableEntry<BSFixedString, BSFixedString>: one slot of the hash table.
struct BSFixedStringBSFixedStringEntry {
    void* key;
    void* value;
    BSFixedStringBSFixedStringEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSFixedString: the counts of a hash table.
struct BSFixedStringBSFixedStringEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSFixedStringEntry* GetNewEntry(BSFixedStringBSFixedStringEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSFixedStringEntry* BSFixedStringBSFixedStringEntryKernel::GetNewEntry(BSFixedStringBSFixedStringEntry* entries)
{
    BSFixedStringBSFixedStringEntry* entry = nullptr;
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
}   // namespace f4m_141619030

// @f4 0x141619300
// BSTArray<BSTTuple<float,BSFixedString>,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_141619310 {
// BSTArray_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 16-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_141619310 {
    void BSTArray_InitialReserve(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array_141619310::BSTArray_InitialReserve(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 16);
}
}   // namespace f4m_141619310

// @f4 0x141619340
// BSTArray<BSTTuple<float,NiPoint3>,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_141619350 {
// BSTArray_InitialReserve_2: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 16-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_141619350 {
    void BSTArray_InitialReserve_2(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array_141619350::BSTArray_InitialReserve_2(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 16);
}
}   // namespace f4m_141619350

// @f4 0x141619380
// BSTArray<BSTTuple<float,NiQuaternion>,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_141619390 {
// BSTArray_InitialReserve_3: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 20-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_141619390 {
    void BSTArray_InitialReserve_3(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array_141619390::BSTArray_InitialReserve_3(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 20);
}
}   // namespace f4m_141619390

// @f4 0x1416193c0
// BSTArray<BSTSmartPointer<BoundAnimationData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1416193d0 {
// BSTArray_InitialReserve_4: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 8-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_1416193d0 {
    void BSTArray_InitialReserve_4(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array_1416193d0::BSTArray_InitialReserve_4(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 8);
}
}   // namespace f4m_1416193d0

// @f4 0x1416194c0
// SubgraphAndOffsetDBData::LoadImpl   animationclipdatasingleton.cpp:1373
namespace f4m_1416194d0 {
class AnimationClipDataSingleton;
class BSResourceNiBinaryStream;
struct SubgraphIdentifier;
struct _FILETIME;
bool SubgraphAndOffsetDBData_LoadImpl(uint8_t *self,char *a1, uint8_t *a2);
class AnimationClipDataSingleton {
    friend bool SubgraphAndOffsetDBData_LoadImpl(uint8_t *self,char *a1, uint8_t *a2);
public:
    bool ContainsSubgraphAndOffsetData(SubgraphIdentifier const &);
private:
    bool ReadSubgraphDataHelper(BSResourceNiBinaryStream &, SubgraphIdentifier const &, _FILETIME const &, bool, bool, bool);
};

extern uint8_t * DAT_1458d0770;
uint64_t SubgraphIdentifier_ctor_2(uint8_t *, uint64_t);

bool FilePathUtilities_SplitPath(char *, uint8_t *, uint8_t *);
bool FilePathUtilities_SplitExt(char *, uint8_t *, uint8_t *);
uint8_t BSResourceNiBinaryStream_ctor(uint8_t *, uint8_t *, bool, bool);
void BSResourceNiBinaryStream_dtor(uint8_t *);

bool SubgraphAndOffsetDBData_LoadImpl(uint8_t *self,char *a1, uint8_t *a2)
{
    bool v1;
    uint64_t v2;
    char *v3;
    uint64_t home_20;
    uint64_t s3a8;
    uint8_t s3a0[56];
    struct { uint8_t f0[264]; char *f1; uint32_t f2; } m_s368;
    struct { uint8_t f0[264]; uint64_t f1; uint32_t f2; } m_s248;
    struct { uint8_t f0[264]; uint64_t f1; uint32_t f2; } m_s128;

    m_s248.f1 = 0;
    m_s368.f1 = (char *)0x0;
    m_s248.f2 = 0;
    m_s368.f2 = 0;
    m_s128.f1 = 0;
    m_s128.f2 = 0;
    FilePathUtilities_SplitPath(a1,m_s248.f0,m_s368.f0);
    v3 = "";
    if (m_s368.f1 != (char *)0x0) {
        v3 = m_s368.f1;
    }
    FilePathUtilities_SplitExt(v3,m_s368.f0,m_s128.f0);
    v3 = "";
    if (m_s368.f1 != (char *)0x0) {
        v3 = m_s368.f1;
    }
    v2 = _strtoui64(v3,(char **)0x0,10);
    SubgraphIdentifier_ctor_2((uint8_t *)&home_20,v2);
    v1 = ((AnimationClipDataSingleton *)(DAT_1458d0770))->ContainsSubgraphAndOffsetData(*(SubgraphIdentifier const *)((uint8_t *)&home_20));
    if (!v1) {
        *(uint64_t *)(self + 8) = home_20;
        BSResourceNiBinaryStream_ctor(s3a0,a2,true,false);
        v1 = ((AnimationClipDataSingleton *)(DAT_1458d0770))->ReadSubgraphDataHelper(*(BSResourceNiBinaryStream *)(s3a0), *(SubgraphIdentifier const *)((uint8_t *)(self + 8)), *(_FILETIME const *)((uint8_t *)(&s3a8)), true, false, false);
        BSResourceNiBinaryStream_dtor(s3a0);
    }
    else {
        v1 = false;
    }
    return v1;
}
}   // namespace f4m_1416194d0

// @f4 0x141619600
// BSTScatterTableKernel<BSTScatterTableTraits<SubgraphIdentifier,SubgraphClipData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:148
namespace f4m_141619610 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_141619610

// @f4 0x141619610
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BoundAnimationData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:148
namespace f4m_141619620 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_141619620

// @f4 0x141619620
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,LoadedGraphData const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:148
namespace f4m_141619630 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_3()
{
}
}   // namespace f4m_141619630

// @f4 0x141619630
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,ClipGeneratorData const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:148
namespace f4m_141619640 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_4()
{
}
}   // namespace f4m_141619640

// @f4 0x141619640
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTTuple<float,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterT   bstscattertable.h:148
namespace f4m_141619650 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_5()
{
}
}   // namespace f4m_141619650

// @f4 0x141619650
// BSTArray<`anonymous namespace'::AnimBoundDataTemp,BSScrapArrayAllocator>::QAllocSize   bstarray.inl:367
namespace f4m_141619660 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
};
int BSTArray_QAllocSize(const UnknownRecord* record)
{
    return record->unk10;
}
}   // namespace f4m_141619660

// @f4 0x141619660
// ClipGeneratorData::QBoundAnimation   animationclipdatasingleton.h:294
namespace f4m_141619670 {
void* ClipGeneratorData_QBoundAnimation(void* value)
{
    return value;
}
}   // namespace f4m_141619670

// @f4 0x141619670
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,LoadedGraphData const *,BSTDefaultScatterTable<BSFixedString,LoadedGraphData const *> > >::QContainsKey   bsthashmap.h:216
namespace f4m_141619680 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl(void*);

void BSTHashMapBase_QContainsKey(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl(&apArg1->m8);
}
}   // namespace f4m_141619680

// @f4 0x141619680
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSTTuple<float,bool>,BSTDefaultScrapScatterTable<BSFixedString,BSTTuple<float,bool> > > >::QContainsKey   bsthashmap.h:216
namespace f4m_141619690 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl_2(void*);

void BSTHashMapBase_QContainsKey_2(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl_2(&apArg1->m8);
}
}   // namespace f4m_141619690

// @f4 0x141619690
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,LoadedGraphData const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:360
namespace f4m_1416196a0 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_1416196a0
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_QContainsKey(HashTableHeader_1416196a0* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_1416196a0

// @f4 0x141619700
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTTuple<float,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterT   bstscattertable.h:360
namespace f4m_141619710 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_141619710
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_QContainsKey_2(HashTableHeader_141619710* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_141619710

// @f4 0x141619770
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,LoadedGraphData const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:1138
namespace f4m_141619780 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_141619780 { uint64_t key; void* value; ScatterEntry_141619780* next; };

struct ScatterTable_141619780 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_141619780* sentinel;
    uint8_t pad18[8];
    ScatterEntry_141619780* entries;

    __forceinline ScatterEntry_141619780* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        ScatterEntry_141619780* result = 0;
        if (entries) {
            ScatterEntry_141619780* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

// src: reasoned name (hash-table membership test)
bool ScatterTableContains_141619780(ScatterTable_141619780* table, const uint64_t& key)
{
    return table->find(key) ? true : false;
}
}   // namespace f4m_141619780

// @f4 0x141619800
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTTuple<float,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTab   bstscattertable.h:1138
namespace f4m_141619810 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_141619810 { uint64_t key; void* value; ScatterEntry_141619810* next; };

struct ScatterTable_141619810 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_141619810* sentinel;
    uint8_t pad18[8];
    ScatterEntry_141619810* entries;

    __forceinline ScatterEntry_141619810* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        ScatterEntry_141619810* result = 0;
        if (entries) {
            ScatterEntry_141619810* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

// src: reasoned name (hash-table membership test)
bool ScatterTableContains_141619810(ScatterTable_141619810* table, const uint64_t& key)
{
    return table->find(key) ? true : false;
}
}   // namespace f4m_141619810

// @f4 0x141619a80
// BSTScatterTableBase<BSTScatterTableTraits<SubgraphIdentifier,SubgraphClipData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:916
namespace f4m_141619a90 {
struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_7(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_2(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_7(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_141619a90

// @f4 0x141619b90
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BoundAnimationData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:916
namespace f4m_141619ba0 {
struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_8(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_3(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_8(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_141619ba0

// @f4 0x141619ca0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,LoadedGraphData const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:916
namespace f4m_141619cb0 {
struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_9(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_9(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_141619cb0

// @f4 0x141619db0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,ClipGeneratorData const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:916
namespace f4m_141619dc0 {
struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_10(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_4(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_10(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_141619dc0

// @f4 0x141619ec0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTTuple<float,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTab   bstscattertable.h:916
namespace f4m_141619ed0 {
// Element of the hashed array (0x18 bytes).
struct Node141619ed0 {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls141619ed0 {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node141619ed0* f20;     // +0x20 data

    void BSTScatterTableBase_Rehash_5();
};

extern void* ScrapHeap_Allocate(void*, uint64_t, int);
extern void BSCRC32_GenerateCRC(int*, void*, int);
extern void BSTScatterTableKernel_SetAt_11(Cls141619ed0*, Node141619ed0*, int, Node141619ed0*);
extern void ScrapHeap_Deallocate(void*, void*);

void Cls141619ed0::BSTScatterTableBase_Rehash_5()
{
    uint32_t count = f04;
    Node141619ed0* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node141619ed0* data = (Node141619ed0*)ScrapHeap_Allocate(f18, (uint64_t)cap * sizeof(Node141619ed0), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node141619ed0* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node141619ed0* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                BSCRC32_GenerateCRC(&h, p->key, 0);
                BSTScatterTableKernel_SetAt_11(this, f20, h, p);
            }
            ++p;
        }
        ScrapHeap_Deallocate(f18, old);
    }
}
}   // namespace f4m_141619ed0

// @f4 0x141619f90
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:916
namespace f4m_141619fa0 {
struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_12(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_6(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_12(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_141619fa0

// @f4 0x14161a0a0
// BSTSmartPointerIntrusiveRefCount<BoundAnimationData>::Release   bstsmartpointer.h:428
namespace f4m_14161a0b0 {
class MemoryManager;

struct ReferencedResourceStorag14161a0b0 {
    volatile long referenceCount;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void BoundAnimationData_dtor(ReferencedResourceStorag14161a0b0* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage_14161a0b0(ReferencedResourceStorag14161a0b0* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        BoundAnimationData_dtor(resource);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, resource, false);
    }
}
}   // namespace f4m_14161a0b0

// @f4 0x14161a0f0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BoundAnimationData *,BSTDefaultScatterTable<BSFixedString,BoundAnimationData *> > >::RemoveAt   bsthashmap.h:228
namespace f4m_14161a100 {
// BSTHashMapBase_RemoveAt: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_14161a100
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner_14161a100
{
	void*           vtbl;   // 00
	Table_14161a100 table;  // 08

	void BSTHashMapBase_RemoveAt(void* const& a_key, void* a_value);
};
void Owner_14161a100::BSTHashMapBase_RemoveAt(void* const& a_key, void* a_value)
{
	Table_14161a100* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_14161a100

// @f4 0x14161a150
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BoundAnimationData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:681
namespace f4m_14161a160 {
void BSTScatterTableKernel_ConditionalRemoveAt(void* object, void* source, void* count, void* context, void*& value);

void BSTScatterTableKernel_RemoveAt(void* object, void* source, void* count, void* context, void* value)
{
    void* copy = value;
    BSTScatterTableKernel_ConditionalRemoveAt(object, source, count, context, copy);
}
}   // namespace f4m_14161a160

// @f4 0x14161a180
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BoundAnimationData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:1150
namespace f4m_14161a190 {
// BSTScatterTableBase_RemoveAtImpl: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_14161a190
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl(void* const& a_key, void* a_value);
};

void Table_14161a190::BSTScatterTableBase_RemoveAtImpl(void* const& a_key, void* a_value)
{
	Table_14161a190* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_14161a190

// @f4 0x14161a210
// BSTScatterTableBase<BSTScatterTableTraits<SubgraphIdentifier,SubgraphClipData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:1030
namespace f4m_14161a220 {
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
}   // namespace f4m_14161a220

// @f4 0x14161a2d0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,LoadedGraphData const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:1030
namespace f4m_14161a2e0 {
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
void BSTScatterTableBase_ReserveImpl_2(SlotTable* table, uint32_t count)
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
}   // namespace f4m_14161a2e0

// @f4 0x14161a390
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:1030
namespace f4m_14161a3a0 {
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
void BSTScatterTableBase_ReserveImpl_3(SlotTable* table, uint32_t count)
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
}   // namespace f4m_14161a3a0

// @f4 0x14161a520
// BSTArray<`anonymous namespace'::AnimBoundDataTemp,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_14161a530 {
struct Anonymous_namespace_AnimBoundDataTemp;  // `anonymous_namespace'::AnimBoundDataTemp
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<`anonymous_namespace'::AnimBoundDataTemp, BSScrapArrayAllocator>
struct Anonymous_namespace_AnimBoundDataTempArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void Anonymous_namespace_AnimBoundDataTempArrayScrap::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 112  /* sizeof(`anonymous_namespace'::AnimBoundDataTemp) */);
}
}   // namespace f4m_14161a530

// @f4 0x14161a5c0
// BSTScatterTableKernel<BSTScatterTableTraits<SubgraphIdentifier,SubgraphClipData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:370
namespace f4m_14161a5d0 {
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_7(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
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
}   // namespace f4m_14161a5d0

// @f4 0x14161a710
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BoundAnimationData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:370
namespace f4m_14161a720 {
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

bool BSTScatterTableKernel_SetAt_8(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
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
}   // namespace f4m_14161a720

// @f4 0x14161a860
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,LoadedGraphData const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:370
namespace f4m_14161a870 {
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

bool BSTScatterTableKernel_SetAt_9(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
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
}   // namespace f4m_14161a870

// @f4 0x14161a9b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,ClipGeneratorData const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:370
namespace f4m_14161a9c0 {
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_4(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_10(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_4(table, entries);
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
}   // namespace f4m_14161a9c0

// @f4 0x14161ab00
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTTuple<float,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterT   bstscattertable.h:370
namespace f4m_14161ab10 {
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_6(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_11(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_6(table, entries);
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
}   // namespace f4m_14161ab10

// @f4 0x14161ac50
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:370
namespace f4m_14161ac60 {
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_5(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_12(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_5(table, entries);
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
}   // namespace f4m_14161ac60

// @f4 0x14161ada0
// BSTScatterTableBase<BSTScatterTableTraits<SubgraphIdentifier,SubgraphClipData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:1077
namespace f4m_14161adb0 {
struct HashMap_14161adb0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_14161adb0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_2(HashMap_14161adb0* map);

void BSTScatterTableBase_SetAtImpl_8(HashMap_14161adb0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_2(map);
}
}   // namespace f4m_14161adb0

// @f4 0x14161ae30
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BoundAnimationData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:1077
namespace f4m_14161ae40 {
struct HashMap_14161ae40
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_3(HashMap_14161ae40* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_3(HashMap_14161ae40* map);

void BSTScatterTableBase_SetAtImpl_9(HashMap_14161ae40* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_3(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_3(map);
}
}   // namespace f4m_14161ae40

// @f4 0x14161aec0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,LoadedGraphData const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:1077
namespace f4m_14161aed0 {
struct Entry
{
    const void* key;
    void* value;
    Entry* next;
};

void BSCRC32_GenerateCRC(uint32_t* hash, const void* key, uint32_t seed);

struct PointerTable
{
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;

    bool BSTScatterTableKernel_SetAt(Entry* storage, uint32_t hash, const void* const& key,
                       void* const& value, bool* inserted);
    void BSTScatterTableBase_Rehash();
    void BSTScatterTableBase_SetAtImpl_10(const void* const& key, void* const& value);
};

void PointerTable::BSTScatterTableBase_SetAtImpl_10(const void* const& key, void* const& value)
{
    uint32_t hashValue;
    BSCRC32_GenerateCRC(&hashValue, key, 0);
    const uint32_t hash = hashValue;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt(entries, hash, key, value, &inserted))
        BSTScatterTableBase_Rehash();
}
}   // namespace f4m_14161aed0

// @f4 0x14161af50
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,ClipGeneratorData const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:1077
namespace f4m_14161af60 {
struct HashMap_14161af60
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_4(HashMap_14161af60* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_4(HashMap_14161af60* map);

void BSTScatterTableBase_SetAtImpl_11(HashMap_14161af60* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_4(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_4(map);
}
}   // namespace f4m_14161af60

// @f4 0x14161afe0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTTuple<float,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTab   bstscattertable.h:1077
namespace f4m_14161aff0 {
struct HashMap_14161aff0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_6(HashMap_14161aff0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_5(HashMap_14161aff0* map);

void BSTScatterTableBase_SetAtImpl_12(HashMap_14161aff0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_6(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_5(map);
}
}   // namespace f4m_14161aff0

// @f4 0x14161b070
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:1077
namespace f4m_14161b080 {
struct HashMap_14161b080
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_5(HashMap_14161b080* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_6(HashMap_14161b080* map);

void BSTScatterTableBase_SetAtImpl_13(HashMap_14161b080* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_5(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_6(map);
}
}   // namespace f4m_14161b080

// @f4 0x14161b3a0
// BSTArray<BSTTuple<float,BSFixedString>,BSScrapArrayAllocator>::Swap   bstarray.inl:1300
namespace f4m_14161b3b0 {
// BSTArray_Swap: swaps two 16-byte entries of the array through a temporary buffer.

struct Entry16
{
    unsigned char data[0x10];
};

void BSTArrayInternal_SwapElements(void* a_first, void* a_second, void* a_scratch, unsigned int a_size);

struct Entry16List
{
    void BSTArray_Swap(unsigned int a_first, unsigned int a_second);

    void* unk00;
    Entry16* entries;
};

void Entry16List::BSTArray_Swap(unsigned int a_first, unsigned int a_second)
{
    Entry16 scratch;
    BSTArrayInternal_SwapElements(&entries[a_first], &entries[a_second], &scratch, sizeof(Entry16));
}
}   // namespace f4m_14161b3b0

// @f4 0x14161b4b0
// BSTArrayInternal::SwapItems<BSTTuple<float,BSFixedString>,16>::Swap   bstarray.inl:1231
namespace f4m_14161b4c0 {
void BSTArrayInternal_SwapElements(void* apA, void* apB, void* apBuffer, unsigned int auiSize);

void BSTArrayInternal_SwapItems_Swap(void* apA, void* apB)
{
	char acBuffer[16];
	BSTArrayInternal_SwapElements(apA, apB, acBuffer, 16);
}
}   // namespace f4m_14161b4c0

// @f4 0x142adff00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142adff10 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142adff10

// @f4 0x142adff10
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142adff20 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142adff20

// @f4 0x142adff30
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142adff40 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142adff40

// @f4 0x142adff50
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142adff60 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor_2(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor_2(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142adff60

// @f4 0x142adff60
// `anonymous namespace'::`dynamic initializer for 'SingleAnimationFilenameSC''   animationclipdatasingleton.cpp:77
namespace f4m_142adff70 {
extern unsigned char SingleAnimationFilenameSC_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void destroy_SingleAnimationFilenameSC();

void init_SingleAnimationFilenameSC()
{
    BSFixedString_ctor(SingleAnimationFilenameSC_f, "Meshes/AnimTextData/BehaviorClipInformationAndSubgraphAnimationOffsetsSingleFile.txt");
    atexit_f(destroy_SingleAnimationFilenameSC);
}
}   // namespace f4m_142adff70

// @f4 0x142adff90
// `anonymous namespace'::`dynamic initializer for 'SubgraphClipDataDBDataNameSC''   animationclipdatasingleton.cpp:80
namespace f4m_142adffa0 {
class BSFixedString;
extern BSFixedString SubgraphClipDataDBDataNameSC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_SubgraphClipDataDBDataNameSC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "SubgraphClipDataDBDataName" string literal.
void InitializeSubgraphClipDataDBDataNameFixedString()
{
    BSFixedString_ctor(&SubgraphClipDataDBDataNameSC_f, "SubgraphClipDataDBDataName");
    atexit_f(destroy_SubgraphClipDataDBDataNameSC);
}
}   // namespace f4m_142adffa0

// @f4 0x142adffc0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142adffd0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142adffd0

// @f4 0x142adffe0
// `anonymous namespace'::`dynamic initializer for 'registerASubgraphAndOffsetDBData''   animationclipdatasingleton.cpp:1391
namespace f4m_142adfff0 {
extern unsigned char destroy_registerASubgraphAndOffsetDBData[];
extern unsigned char DAT_142dbeaf8[];
extern unsigned char registerASubgraphAndOffsetDBData_f[];
extern unsigned char SubgraphClipDataDBDataNameSC_f[];
unsigned char BSTScatterTableKernel_SetAt_13(__int64, __int64, int, __int64, __int64, __int64);
__int64 BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_Rehash_7(__int64);
void BSCRC32_GenerateCRC(__int64, __int64, int);

void init_registerASubgraphAndOffsetDBData(void)
{
    {
        __int64 v1003;
        __int64 v_lh2;
        __int64 v1008;
        __int64 v1017;
        __int64 v1018;
        unsigned int v1019;
        __int64 v1020;
        unsigned int v1034;
        int v_lh1;
        __int64 v1035;
        __int64 v1036;
        __int64 v1037;
        unsigned int v1038;
        __int64 v1039;
        __int64 v1040;
        unsigned char v1045;
        __int64 v1054;
        __int64 v1068;
        __int64 v1069;
        __int64 v1070;
        __int64 v1071;
        unsigned int v1072;
        __int64 v1073;
        unsigned char v1078;
        char v_lh0;
        v1003 = (__int64)((__int64)registerASubgraphAndOffsetDBData_f);
        v_lh2 = (__int64)(v1003);
        v1008 = (__int64)BSTSingletonImplicit_QInstance();
        v1017 = (__int64)((__int64)(*(__int64*)SubgraphClipDataDBDataNameSC_f));
        v1018 = (__int64)((__int64)&v_lh1);
        v1019 = (unsigned int)((unsigned int)0);
        v1020 = (__int64)(v1008 + (__int64)8);
        BSCRC32_GenerateCRC((__int64)(v1018), (__int64)(v1017), (int)((int)(v1019)));
        v1034 = (unsigned int)(v_lh1);
        v1035 = (__int64)(*(__int64*)((char*)(v1020) + 792));
        v1036 = (__int64)((__int64)&v_lh0);
        v1037 = (__int64)((__int64)SubgraphClipDataDBDataNameSC_f);
        v1038 = (unsigned int)(v1034);
        v1039 = (__int64)((__int64)&v_lh2);
        v1040 = (__int64)(v1020);
        v1045 = (unsigned char)BSTScatterTableKernel_SetAt_13((__int64)(v1040), (__int64)(v1035), (int)((int)(v1038)), (__int64)(v1037), (__int64)(v1039), (__int64)(v1036));
        if (v1045 == (unsigned char)0) {
            do {
                v1054 = (__int64)(v1020);
                BSTScatterTableBase_Rehash_7((__int64)(v1054));
                v1068 = (__int64)(*(__int64*)((char*)(v1020) + 792));
                v1069 = (__int64)((__int64)&v_lh0);
                v1070 = (__int64)((__int64)&v_lh2);
                v1071 = (__int64)((__int64)SubgraphClipDataDBDataNameSC_f);
                v1072 = (unsigned int)(v1034);
                v1073 = (__int64)(v1020);
                v1078 = (unsigned char)BSTScatterTableKernel_SetAt_13((__int64)(v1073), (__int64)(v1068), (int)((int)(v1072)), (__int64)(v1071), (__int64)(v1070), (__int64)(v1069));
            } while (v1078 == (unsigned char)0);
        }
    }
    __int64 v1087 = (__int64)((__int64)DAT_142dbeaf8);
    __int64 v1088 = (__int64)((__int64)destroy_registerASubgraphAndOffsetDBData);
    *(__int64*)registerASubgraphAndOffsetDBData_f = (__int64)(v1087);
    atexit((void (*)())v1088);
}
}   // namespace f4m_142adfff0

// @f4 0x142bfc0a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bfc0b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bfc0b0

// @f4 0x142bfc0b0
// `anonymous namespace'::`dynamic atexit destructor for 'SingleAnimationFilenameSC''
namespace f4m_142bfc0c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SingleAnimationFilenameSC_f;
void BSFixedString_dtor(void *object);

void destroy_SingleAnimationFilenameSC() { BSFixedString_dtor(&SingleAnimationFilenameSC_f); }
}   // namespace f4m_142bfc0c0

// @f4 0x142bfc0c0
// `anonymous namespace'::`dynamic atexit destructor for 'SubgraphClipDataDBDataNameSC''
namespace f4m_142bfc0d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SubgraphClipDataDBDataNameSC_f;
void BSFixedString_dtor(void *object);

void destroy_SubgraphClipDataDBDataNameSC() { BSFixedString_dtor(&SubgraphClipDataDBDataNameSC_f); }
}   // namespace f4m_142bfc0d0

// @f4 0x142bfc0d0
// `anonymous namespace'::`dynamic atexit destructor for 'registerASubgraphAndOffsetDBData''
namespace f4m_142bfc0e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142db9b48;
extern void* registerASubgraphAndOffsetDBData_f;

void destroy_registerASubgraphAndOffsetDBData_2()
{
    registerASubgraphAndOffsetDBData_f = &DAT_142db9b48;
}
}   // namespace f4m_142bfc0e0

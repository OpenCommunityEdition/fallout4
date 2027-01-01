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

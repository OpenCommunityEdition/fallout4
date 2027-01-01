#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>
#include "MemoryManager.h"
#include <emmintrin.h>
#include <ctype.h>
#include <stdint.h>
#include <new>
#include <stdarg.h>
#include <stdio.h>

// @f4 0x1413422e0
// GameScript::Profiler::~Profiler   bgsgamescriptprofiler.cpp:156
namespace f4m_1413422f0 {
struct ProfileName
{
    const char* text;
    uint64_t token;
};

struct ProfileNameArray;
void BSFixedString_dtor(ProfileName* name);
void BSTArrayHeapAllocator_Deallocate(ProfileNameArray* array);
void BSTArrayHeapAllocator_dtor(ProfileNameArray* array);
void BSTArrayBase_dtor(uint32_t* count);

struct ProfileNameArray
{
    ProfileName* names;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    void Destroy()
    {
        ProfileName* name = names;
        if (name)
        {
            if (count)
            {
                size_t remaining = count;
                do
                {
                    BSFixedString_dtor(name);
                    ++name;
                } while (--remaining);
            }
            BSTArrayHeapAllocator_Deallocate(this);
            count = 0;
        }
        BSTArrayBase_dtor(&count);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct ProfileTable
{
    void* dispatch;
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const void* chainEnd;
    void* allocator;
    void* entries;
};

struct ProfileMap
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const void* chainEnd;
    void* allocator;
    void* entries;
};

struct ScriptProfiler
{
    const void* dispatch;
    void* profileOutput;
    void* recordingState;
    uint64_t sampleCount;
    ProfileTable scripts;
    ProfileTable functions;
    ProfileMap events;
    ProfileNameArray names;
};

extern const void* const DAT_142d90ce8[];
void GameScript_Profiler_DropAllRunningData(ScriptProfiler* profiler);
void BSTScatterTableBase_dtor(ProfileMap* events);
void BSTScatterTableBase_dtor_2(ProfileTable* functions);
void BSTScatterTableBase_dtor_3(ProfileTable* scripts);
void BSScript_IProfilePolicy_dtor(ScriptProfiler* profiler);

void GameScript_Profiler_dtor(ScriptProfiler* profiler)
{
    profiler->dispatch = DAT_142d90ce8;
    GameScript_Profiler_DropAllRunningData(profiler);
    profiler->names.Destroy();
    BSTScatterTableBase_dtor(&profiler->events);
    BSTScatterTableBase_dtor_2(&profiler->functions);
    BSTScatterTableBase_dtor_3(&profiler->scripts);
    return BSScript_IProfilePolicy_dtor(profiler);
}
}   // namespace f4m_1413422f0

// @f4 0x141342620
// GameScript::Profiler::GlobalProfiling   bgsgamescriptprofiler.cpp:175
namespace f4m_141342630 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Obj_1342630 {
    uint8_t unk00[8];
    BSSpinLock lock;
    void* log;
};

extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern "C" void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* pState);
extern "C" void* __fastcall MemoryManager_Allocate(void* mgr, uint32_t size, uint32_t a3, uint32_t a4);
extern "C" void* __fastcall BSLog_ctor(void* mem, const char* name, const char* path, uint32_t a4, uint32_t a5, uint32_t a6);
extern "C" void __fastcall BSLog_dtor(void* log);
extern "C" void __fastcall MemoryManager_Deallocate(void* mgr, void* p, uint32_t a3);

void __fastcall target_141342630(Obj_1342630* self, uint8_t flag) {
    LockGuard guard(&self->lock);
    if (flag) {
        if (!self->log) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, 0);
            self->log = mem ? BSLog_ctor(mem, "Global", "Logs/Script/Profiling", 0, 4, 0x800) : 0;
        }
    } else {
        void* log = self->log;
        if (log) {
            BSLog_dtor(log);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, log, 0);
        }
        self->log = 0;
    }
}
}   // namespace f4m_141342630

// @f4 0x141342750
// GameScript::Profiler::IsGlobalProfiling   bgsgamescriptprofiler.cpp:192
namespace f4m_141342760 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name); // lock

// Holds a spin lock until released.
struct Locker_141342760
{
    Locker_141342760(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, NULL); }
    void Release()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Owner_141342760
{
    bool GameScript_Profiler_IsGlobalProfiling();

    uint64_t   unk00;
    BSSpinLock lock;  // 0x08
    void*      value; // 0x10
};

// Reports, under the lock, whether a value is set.
bool Owner_141342760::GameScript_Profiler_IsGlobalProfiling()
{
    Locker_141342760 locker(&lock);
    bool result = value != NULL;
    locker.Release();
    return result;
}
}   // namespace f4m_141342760

// @f4 0x141342ac0
// GameScript::Profiler::UnregisterStackForProfile   bgsgamescriptprofiler.cpp:223
namespace f4m_141342ad0 {
// src: PC_PDB_2019 0x141342ad0
// GameScript::Profiler::UnregisterStackForProfile(unsigned int)

extern "C" {
    void BSStringT_SPrintF(void* buffer, const char* format, uint64_t value, uint32_t id);
    void MemoryManager_Deallocate(void* manager, void* block, bool release);
    void MemoryManager_UpdateInitState(void* manager, unsigned int* fence);
    void BSCRC32_GenerateCRC(uint32_t& crc, uint32_t id, uint32_t seed);
    long long BSTimer_GetHighPrecisionTime(const void* timer);
    void BSLog_dtor(void* log);
    bool BSLog_WriteEntry(void* log, const char* category, bool flush);

    extern uint64_t BSTimer_uiFrequency;
    extern char DAT_142c4bb83[];
    extern unsigned int DAT_1438cce00;
    extern char DAT_1438cc980[];
}

struct BSLogEntry
{
    unsigned int id;
    void* log;
    BSLogEntry* next;
};

struct SBuffer
{
    char text[40];
    const char* name;
    int flag;
};

namespace GameScript
{

class Profiler
{
public:
    void UnregisterStackForProfile(unsigned int auiStackID);

private:
    void* vtable;
    BSSpinLock kDataLock;
    void* pGlobalProfilingLog;
    unsigned char pad0[0xc];
    unsigned int tableSize;
    unsigned int modificationCount;
    unsigned char pad1[4];
    void* pListEnd;
    unsigned char pad2[4];
    BSLogEntry* pTable;
    unsigned char pad3[0x78];
    long long lastTime;
};

void Profiler::UnregisterStackForProfile(unsigned int auiStackID)
{
    BSAutoLock<BSSpinLock> guard(kDataLock);

    uint32_t crc;
    BSCRC32_GenerateCRC(crc, auiStackID, 0);

    BSLogEntry* found = 0;
    BSLogEntry* table = pTable;
    if (table)
    {
        size_t slot = (size_t)(tableSize - 1) & (size_t)crc;
        BSLogEntry* node = table + slot;
        if (node && node->next)
        {
            do
            {
                if (node->id == auiStackID)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node && node != (BSLogEntry*)pListEnd);
        }
    }

    bool bFound = (found != 0);
    if (bFound && bFound)
    {
        void* log = found->log;
        if (log)
        {
            SBuffer buffer;
            buffer.name = 0;
            buffer.flag = 0;

            long long now = BSTimer_GetHighPrecisionTime(&lastTime);
            unsigned long long elapsed = (unsigned long long)(now - lastTime) * 1000000ULL / BSTimer_uiFrequency;
            BSStringT_SPrintF(&buffer, "%I64u^DONE^%u", elapsed, auiStackID);
            BSLog_WriteEntry(log, buffer.name ? buffer.name : DAT_142c4bb83, false);
            BSLog_dtor(log);

            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, log, false);
        }

        uint32_t crc2;
        BSCRC32_GenerateCRC(crc2, auiStackID, 0);
        BSLogEntry* table2 = pTable;
        if (table2)
        {
            size_t slot2 = (size_t)(tableSize - 1) & (size_t)crc2;
            BSLogEntry* node2 = table2 + slot2;
            if (node2->next)
            {
                BSLogEntry* prev = 0;
                do
                {
                    if (node2->id == auiStackID)
                    {
                        BSLogEntry* nextNode = node2->next;
                        if (nextNode == (BSLogEntry*)pListEnd)
                        {
                            if (prev)
                                prev->next = (BSLogEntry*)pListEnd;
                            node2->next = 0;
                        }
                        else
                        {
                            node2->next = 0;
                            memcpy_s(node2, 0x18, nextNode, 0x18);
                            nextNode->next = 0;
                        }
                        ++modificationCount;
                        break;
                    }
                    prev = node2;
                    node2 = node2->next;
                } while (node2 != (BSLogEntry*)pListEnd);
            }
        }
    }


}

} // namespace GameScript
}   // namespace f4m_141342ad0

// @f4 0x141343670
// GameScript::Profiler::UnregisterObjectForProfile   bgsgamescriptprofiler.cpp:333
namespace f4m_141343680 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);
void BSCRC32_GenerateCRC_2(uint32_t& crc, const void* key, uint32_t seed);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

struct TrackedObject {
    void BSLog_dtor();
};

struct TrackedEntry {
    const void* key;
    TrackedObject* value;
    TrackedEntry* next;
};

struct TrackedTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    TrackedEntry* sentinel;
    void* unk18;
    TrackedEntry* entries;

    bool Find(const void* key, TrackedObject*& value)
    {
        uint32_t crc;
        BSCRC32_GenerateCRC_2(crc, key, 0);
        TrackedEntry* found = 0;
        if (entries) {
            TrackedEntry* entry = &entries[crc & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool ok = found != 0;
        if (ok)
            value = found->value;
        return ok;
    }
};

struct SpinLockScope {
    BSSpinLock* lock;
};

struct TrackedObjectMap {
    void* unk00;
    BSSpinLock lock;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    TrackedTable table;

    void GameScript_Profiler_UnregisterObjectForProfile(const void* key);
};

void TrackedObjectMap::GameScript_Profiler_UnregisterObjectForProfile(const void* key)
{
    SpinLockScope scope = { &lock };
    BSSpinLock_Lock(scope.lock, 0);
    TrackedObject* object;
    if (table.Find(key, object)) {
        if (object) {
            object->BSLog_dtor();
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(object, false);
        }
        uint32_t crc;
        BSCRC32_GenerateCRC_2(crc, key, 0);
        if (table.entries) {
            TrackedEntry* entry = &table.entries[crc & (table.capacity - 1)];
            if (entry->next) {
                TrackedEntry* previous = 0;
                bool removed = false;
                do {
                    if (entry->key == key) {
                        TrackedEntry* next = entry->next;
                        if (next == table.sentinel) {
                            if (previous)
                                previous->next = table.sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(TrackedEntry), next, sizeof(TrackedEntry));
                            next->next = 0;
                        }
                        ++table.free;
                        removed = true;
                    } else {
                        previous = entry;
                        entry = entry->next;
                    }
                } while (!removed && entry != table.sentinel);
            }
        }
    }
    if (scope.lock) {
        uint32_t count = scope.lock->lockCount;
        if (count - 1 == 0) {
            scope.lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&scope.lock->lockCount, 0, count);
        } else {
            _InterlockedDecrement((long*)&scope.lock->lockCount);
        }
    }
}
}   // namespace f4m_141343680

// @f4 0x141343a00
// GameScript::Profiler::VMPaused   bgsgamescriptprofiler.cpp:363
namespace f4m_141343a10 {
struct BSLog;
struct ScrapHeap {
  void ScrapHeap_Deallocate(void *);
};
struct MemoryManager {
  void MemoryManager_UpdateInitState(int *);
  ScrapHeap *MemoryManager_GetThreadScrapHeap();
};
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void BSSpinLock_Lock(BSSpinLock *, const char *);

struct ProfileLock {
  BSSpinLock *lock;
  ProfileLock(BSSpinLock &value) : lock(&value) { BSSpinLock_Lock(lock, 0); }
  void release() {
    if (lock) {
      long count = lock->lockCount;
      long remaining = count - 1;
      if (!remaining) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount,
                                    remaining, count);
      } else {
        _InterlockedDecrement((long*)&lock->lockCount);
      }
    }
  }
};
template <class Key> struct LogMap {
  struct Entry {
    Key key;
    BSLog *log;
    Entry *next;
  };
  struct Iterator {
    enum Position { First, End };
    Entry *current;
    Entry *limit;
    bool atOccupiedOrEnd() const { return current >= limit || current->next; }
    void skip() {
      while (!atOccupiedOrEnd())
        ++current;
    }
    Iterator(const LogMap &map, Position position) : current(0), limit(0) {
      if (position == First) {
        if (map.entries) {
          limit = map.entries + map.capacity;
          current = map.entries;
          skip();
        }
      } else {
        current = map.entries ? map.entries + map.capacity : 0;
        limit = current;
      }
    }
    bool operator!=(const Iterator &other) const {
      return current != other.current;
    }
    const Entry &operator*() const { return *current; }
    Iterator &operator++() {
      do {
        ++current;
      } while (current < limit && !current->next);
      return *this;
    }
  };
  unsigned long long allocatorState;
  unsigned state, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Iterator begin() const { return Iterator(*this, Iterator::First); }
  Iterator end() const { return Iterator(*this, Iterator::End); }
};
struct Profiler;
struct ProfileEvent {
  char *&buffer;
  const char *&message;
  Profiler *profiler;
  void lambda_4b4d6ab8_op_call(BSLog *);
};
struct Profiler {
  void *methods;
  BSSpinLock dataLock;
  BSLog *globalProfilingLog;
  LogMap<unsigned> watchedStacks;
  LogMap<const char *> watchedScripts;
  LogMap<size_t> watchedObjects;
  void GameScript_Profiler_VMPaused(bool paused);
};

void Profiler::GameScript_Profiler_VMPaused(bool paused) {
  char *buffer = 0;
  const char *message = paused ? "VM_PAUSE" : "VM_RESUME";
  ProfileEvent event = {buffer, message, this};
  ProfileLock guard(dataLock);
  if (globalProfilingLog)
    event.lambda_4b4d6ab8_op_call(globalProfilingLog);
  for (const auto &entry : watchedStacks) {
    if (entry.log)
      event.lambda_4b4d6ab8_op_call(entry.log);
  }
  for (const auto &entry : watchedScripts) {
    if (entry.log)
      event.lambda_4b4d6ab8_op_call(entry.log);
  }
  for (const auto &entry : watchedObjects) {
    if (entry.log)
      event.lambda_4b4d6ab8_op_call(entry.log);
  }
  guard.release();
  if (buffer) {
    if (DAT_1438cce00 != 2)
      DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
    DAT_1438cc980.MemoryManager_GetThreadScrapHeap()->ScrapHeap_Deallocate(buffer);
  }
}
}   // namespace f4m_141343a10

// @f4 0x141343da0
// GameScript::Profiler::StackFramePushed   bgsgamescriptprofiler.cpp:446
namespace f4m_141343db0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Sub_1343db0 {
    uint64_t raw;
    uint64_t c;
    Sub_1343db0() : raw(0) {
        *reinterpret_cast<uint32_t*>(&raw) = 0;
        c = 0;
    }
};

struct Pack_1343db0 {
    void* vtbl;
    Sub_1343db0 sub;
    uint64_t s1;
    uint64_t s2;
    uint64_t s3;
};

struct Obj_1343db0 {
    uint8_t unk00[8];
    BSSpinLock lock;
};

extern uint8_t DAT_142d90d20;
extern "C" void __fastcall BSScript_Variable_Assign(void* dst, void* arg4);
extern "C" void __fastcall BSFixedString_ctor(uint64_t* dst, void* src);
extern "C" uint8_t __fastcall GameScript_Profiler_MatchesStackRoots(Obj_1343db0* self, Pack_1343db0* pack);
extern "C" void __fastcall GameScript_Profiler_RegisterStackForProfile(Obj_1343db0* self, uint32_t a2);
extern "C" void __fastcall GameScript_Profiler_EvaluateStackMessage(Obj_1343db0* self, const char* name, uint32_t a2, uint32_t a3, Pack_1343db0* pack);
extern "C" void __fastcall BSFixedString_dtor(uint64_t* s);
extern "C" void __fastcall BSScript_Variable_Cleanup(void* p);

void __fastcall target_141343db0(Obj_1343db0* self, uint32_t a2, uint32_t a3, void* a4, void* a5, void* a6, void* a7) {
    Pack_1343db0 pack;
    pack.vtbl = &DAT_142d90d20;
    BSScript_Variable_Assign(&pack.sub, a4);
    BSFixedString_ctor(&pack.s1, a5);
    BSFixedString_ctor(&pack.s2, a6);
    BSFixedString_ctor(&pack.s3, a7);
    {
        LockGuard guard(&self->lock);
        if (a3 == 0 && GameScript_Profiler_MatchesStackRoots(self, &pack)) {
            GameScript_Profiler_RegisterStackForProfile(self, a2);
        }
        GameScript_Profiler_EvaluateStackMessage(self, "PUSH", a2, a3, &pack);
    }
    BSFixedString_dtor(&pack.s3);
    BSFixedString_dtor(&pack.s2);
    BSFixedString_dtor(&pack.s1);
    BSScript_Variable_Cleanup(&pack.sub);
}
}   // namespace f4m_141343db0

// @f4 0x141343ee0
// GameScript::Profiler::StackFramePopQueued   bgsgamescriptprofiler.cpp:468
namespace f4m_141343ef0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Sub_1343ef0 {
    uint64_t raw;
    uint64_t c;
    Sub_1343ef0() : raw(0) {
        *reinterpret_cast<uint32_t*>(&raw) = 0;
        c = 0;
    }
};

struct Pack_1343ef0 {
    void* vtbl;
    Sub_1343ef0 sub;
    uint64_t s1;
    uint64_t s2;
    uint64_t s3;
};

struct Obj_1343ef0 {
    uint8_t unk00[8];
    BSSpinLock lock;
};

extern uint8_t DAT_142d90d20;
extern "C" void __fastcall BSScript_Variable_Assign(void* dst, void* arg4);
extern "C" void __fastcall BSFixedString_ctor(uint64_t* dst, void* src);
extern "C" void __fastcall GameScript_Profiler_EvaluateStackMessage(Obj_1343ef0* self, const char* name, uint32_t a2, uint32_t a3, Pack_1343ef0* pack);
extern "C" void __fastcall BSFixedString_dtor(uint64_t* s);
extern "C" void __fastcall BSScript_Variable_Cleanup(void* p);

void __fastcall target_141343ef0(Obj_1343ef0* self, uint32_t a2, uint32_t a3, void* a4, void* a5, void* a6, void* a7) {
    Pack_1343ef0 pack;
    pack.vtbl = &DAT_142d90d20;
    BSScript_Variable_Assign(&pack.sub, a4);
    BSFixedString_ctor(&pack.s1, a5);
    BSFixedString_ctor(&pack.s2, a6);
    BSFixedString_ctor(&pack.s3, a7);
    {
        LockGuard guard(&self->lock);
        GameScript_Profiler_EvaluateStackMessage(self, "QUEUE_POP", a2, a3, &pack);
    }
    BSFixedString_dtor(&pack.s3);
    BSFixedString_dtor(&pack.s2);
    BSFixedString_dtor(&pack.s1);
    BSScript_Variable_Cleanup(&pack.sub);
}
}   // namespace f4m_141343ef0

// @f4 0x141344aa0
// GameScript::`anonymous namespace'::FixupFilename   bgsgamescriptprofiler.cpp:33
namespace f4m_141344ab0 {
// GameScript_FixupFilename
void GameScript_FixupFilename(char* name, uint32_t length)
{
    if (length >= 0x24) {
        name[0x24] = 0;
        length = 0x24;
    }
    for (uint32_t i = 0; i < length; ++i) {
        char c = name[i];
        if (c != '_' && !isalnum(c)) {
            name[i] = '_';
        }
    }
}
}   // namespace f4m_141344ab0

// @f4 0x141344c90
// <lambda_9744c1042cb3211e880ba4f40ebe0fbb>::operator()   bgsgamescriptprofiler.cpp:388
namespace f4m_141344ca0 {
void lambda_4b4d6ab8_op_call(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_9744c104_op_call(char* arg0, char* arg1, char* arg2)
{
    if (arg2 != 0) {
        char* value1 = *reinterpret_cast<char**>(arg0);
        lambda_4b4d6ab8_op_call(value1, arg2);
    }
    return 1;
}
}   // namespace f4m_141344ca0

// @f4 0x141344cd0
// <lambda_626e4db404b3987e615017f13936e506>::operator()   bgsgamescriptprofiler.cpp:396
namespace f4m_141344ce0 {
extern "C" {
    void lambda_4b4d6ab8_op_call(void* param_rcx, void* param_rdx);
}

struct TargetContainer {
    void* unk_field_0;
};

int32_t lambda_626e4db4_op_call(TargetContainer* self, void* param_rdx, void* param_r8)
{
    if (param_r8 != nullptr)
    {
        lambda_4b4d6ab8_op_call(self->unk_field_0, param_r8);
    }

    return 1;
}
}   // namespace f4m_141344ce0

// @f4 0x141344d10
// <lambda_047ca4432fcd6a0dba8b0a19bd71a6ae>::operator()   bgsgamescriptprofiler.cpp:404
namespace f4m_141344d20 {
extern "C" {
    void lambda_4b4d6ab8_op_call(void* param_rcx, void* param_rdx);
}

struct TargetContainer {
    void* unk_field_0;
};

int32_t lambda_047ca443_op_call(TargetContainer* self, void* param_rdx, void* param_r8)
{
    if (param_r8 != nullptr)
    {
        lambda_4b4d6ab8_op_call(self->unk_field_0, param_r8);
    }

    return 1;
}
}   // namespace f4m_141344d20

// @f4 0x141344d40
// <lambda_19d7f55559a9b9953214f9bfdda5212e>::<lambda_19d7f55559a9b9953214f9bfdda5212e>   bgsgamescriptprofiler.cpp:524
namespace f4m_141344d50 {
uint64_t BSFixedString_ctor();

uint64_t lambda_19d7f555_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    BSFixedString_ctor();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg3);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value2;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg4);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value4;
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = arg5;
    return arg1;
}
}   // namespace f4m_141344d50

// @f4 0x141344e10
// <lambda_be08c49b427376203fec063a46492ba7>::operator()   bgsgamescriptprofiler.cpp:539
namespace f4m_141344e20 {
namespace BSScript
{
    struct TypeInfo
    {
        union
        {
            uint64_t raw;
            uint32_t type;
        };

        explicit TypeInfo(uint32_t rawType) : raw(0) { type = rawType; }
    };

    struct Variable
    {
        Variable() : type(0), value(0) {}

        TypeInfo type;      // 0x00
        uint64_t value;     // 0x08
    };
}

void BSScript_Variable_Cleanup(BSScript::Variable* variable);

class Source_141344e20
{
public:
    virtual void Fill(BSScript::Variable* out);     // 0x00
    virtual uint64_t Get8();                        // 0x08
    virtual uint64_t Get10();                       // 0x10
    virtual uint64_t Get18();                       // 0x18
};

struct Key_141344e20 { void* value; };

void GameScript_Profiler_CreateLogEntry(void* a, uint64_t b, uint32_t c, uint32_t d, BSScript::Variable* var,
                   uint64_t e, uint64_t f, uint64_t g, Key_141344e20** h);
void* BSLog_WriteEntry(void* out, Key_141344e20* key, uint64_t flags);

class Lambda_FUN_141344e20
{
public:
    void* lambda_be08c49b_op_call(void* out);

    Key_141344e20** key;            // 0x00
    Source_141344e20** source;      // 0x08
    void* target;                   // 0x10
    uint64_t* value;                // 0x18
    uint32_t* first;                // 0x20
    uint32_t* second;               // 0x28
};

void* Lambda_FUN_141344e20::lambda_be08c49b_op_call(void* out)
{
    if (*key == 0)
    {
        BSScript::Variable var;
        (*source)->Fill(&var);
        GameScript_Profiler_CreateLogEntry(target, *value, *first, *second, &var, (*source)->Get8(), (*source)->Get10(), (*source)->Get18(), key);
        BSScript_Variable_Cleanup(&var);
    }
    return BSLog_WriteEntry(out, *key, 0);
}
}   // namespace f4m_141344e20

// @f4 0x141344f20
// AddUnique<BSTTuple<BSFixedString,unsigned __int64>,BSTArrayHeapAllocator>   bstarrayalg.h:351
namespace f4m_141344f30 {
struct Key_141344f30
{
    uint64_t lo;
    uint64_t hi;

    bool operator==(const Key_141344f30& other) const { return lo == other.lo && hi == other.hi; }
};

class KeyArray_141344f30
{
public:
    uint32_t AddUnique_f(const Key_141344f30* key);

    Key_141344f30* data;        // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    BSTArrayBase base;          // 0x10
};

uint32_t BSTArray_Add(KeyArray_141344f30* array, const Key_141344f30* key);

uint32_t KeyArray_141344f30::AddUnique_f(const Key_141344f30* key)
{
    uint32_t found = 0xffffffff;
    for (uint32_t i = 0; i < base.size && found == 0xffffffff; ++i)
    {
        if (data[i] == *key)
            found = i;
    }
    uint32_t result = found;
    if (found == 0xffffffff)
        result = BSTArray_Add(this, key);
    return result;
}
}   // namespace f4m_141344f30

// @f4 0x141345180
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsign   bstscattertable.h:606
namespace f4m_141345190 {
struct ScatterTableEntry141345190
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry141345190* next;
};

struct ScatterTable141345190
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry141345190* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_141345190(ScatterTable141345190* table, ScatterTableEntry141345190* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry141345190* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry141345190* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry141345190* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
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
}   // namespace f4m_141345190

// @f4 0x141345250
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFi   bstscattertable.h:606
namespace f4m_141345260 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/dtor names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    ~BSFixedString();
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ScatterTableEntry141345260
{
    BSFixedString key;
    uint64_t value;
    ScatterTableEntry141345260* next;
};

struct ScatterTable141345260
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry141345260* sentinel;
};

// src: reasoned name (BSTScatterTable remove keyed by BSFixedString: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove_141345260(ScatterTable141345260* table, ScatterTableEntry141345260* entries, uint32_t hash, const BSFixedString* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry141345260* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry141345260* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry141345260* next = entry->next;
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
}   // namespace f4m_141345260

// @f4 0x141345350
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:606
namespace f4m_141345360 {
// One slot of a scatter table whose key and value are 8 bytes each.
struct ScatterTableEntry
{
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next; // NULL when the slot is free, the table's sentinel at the end of a chain
};

// The part of the engine's scatter table (hash map) that does not depend on the allocator.
// Layout src: modding community (BSTScatterTable).
struct ScatterTableBase
{
    bool BSTScatterTableKernel_ConditionalRemoveAt(ScatterTableEntry* entries, uint32_t hash, const uint64_t& key);

    uint32_t                 pad00;
    uint32_t                 capacity; // a power of two
    uint32_t                 free;
    uint32_t                 good;
    const ScatterTableEntry* sentinel;
};

// Removes the entry with the given key from its chain; returns whether it was there.
bool ScatterTableBase::BSTScatterTableKernel_ConditionalRemoveAt(ScatterTableEntry* entries, uint32_t hash, const uint64_t& key)
{
    bool removed = false;
    if (entries)
    {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (entry->next)
        {
            ScatterTableEntry* previous = NULL;
            do
            {
                if (entry->key == key)
                {
                    ScatterTableEntry* next = entry->next;
                    removed = true;
                    if (next == sentinel)
                    {
                        if (previous)
                            previous->next = const_cast<ScatterTableEntry*>(sentinel);
                        entry->next = NULL;
                    }
                    else
                    {
                        entry->next = NULL;
                        memcpy_s(entry, sizeof(ScatterTableEntry), next, sizeof(ScatterTableEntry));
                        next->next = NULL;
                    }
                    ++free;
                }
                else
                {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141345360

// @f4 0x141345420
// BSTArray<BSTTuple<BSFixedString,unsigned __int64>,BSTArrayHeapAllocator>::ConstructItems<BSTTuple<BSFixedString,unsigned __int64> const &>   bstarray.inl:1352
namespace f4m_141345430 {
class BSFixedString;
extern void BSFixedString_ctor(BSFixedString* destination, const BSFixedString& source) throw();

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) { BSFixedString_ctor(this, other); }
private:
    const char* data;
};

template<class A, class B>
struct BSTTuple {
    A first;
    B second;
};
typedef BSTTuple<BSFixedString, unsigned __int64> ProfileEntry;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<class T, class Allocator>
template<class P>
// src: PC_PDB_2019 0x141345430
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T(aP0);
}

template void BSTArray<ProfileEntry, BSTArrayHeapAllocator>::ConstructItems<const ProfileEntry&>(
    unsigned, unsigned, const ProfileEntry&);
}   // namespace f4m_141345430

// @f4 0x141345480
// Find<BSTTuple<BSFixedString,unsigned __int64>,ArrayEqualFunctor<BSTTuple<BSFixedString,unsigned __int64>,BSTTuple<BSFixedString,unsigned __int64> >,BSTArrayHeapAllocator,BSTTuple<BSFixedString,unsigne   bstarrayalg.h:197
namespace f4m_141345490 {
struct PairKey
{
    uint64_t first;
    uint64_t second;
};

struct PairArray
{
    PairKey* data;      
    uint64_t unk08;
    uint32_t size;      
};

uint32_t Find_f(PairArray* array, const PairKey* key, uint32_t startIndex)
{
    uint32_t found = UINT32_MAX;
    uint32_t size = array->size;
    uint32_t index = startIndex;

    if (startIndex < size)
    {
        uint64_t offset = static_cast<uint64_t>(startIndex) << 4;
        do
        {
            if (found != UINT32_MAX)
                break;

            PairKey* data = array->data;
            if (data[index].first == key->first && data[index].second == key->second)
                found = index;

            ++index;
            offset += 0x10;
        } while (index < size);
    }

    return found;
}
}   // namespace f4m_141345490

// @f4 0x1413454d0
// Find<BSTTuple<BSFixedString,unsigned __int64>,BSTArrayHeapAllocator,BSTTuple<BSFixedString,unsigned __int64> >   bstarrayalg.h:220
namespace f4m_1413454e0 {
struct PairKey_1413454e0 {
    void* first;   
    void* second;  
};

struct PairArray_1413454e0 {
    PairKey_1413454e0* items;      
    uint32_t unk08;      
    uint32_t unk0c;      
    uint32_t size;       
};

uint32_t Find_2(PairArray_1413454e0* array, const PairKey_1413454e0* key)
{
    uint32_t found = UINT32_MAX;
    for (uint32_t index = 0; index < array->size && found == UINT32_MAX; ++index)
    {
        if (array->items[index].first == key->first && array->items[index].second == key->second)
            found = index;
    }
    return found;
}
}   // namespace f4m_1413454e0

// @f4 0x1413455e0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:1505
namespace f4m_1413455f0 {
// BSTScatterTableBase_ForEachImpl: walks a sparse array of 0x18-byte entries, calling a
// callback for every occupied entry that has a value.

void lambda_4b4d6ab8_op_call(void* owner, void* item);

struct Entry {
    uint64_t unk00;
    void* unk08;
    uint64_t unk10;
};

static bool IsEmpty(const Entry* cur, const Entry* end)
{
    return cur < end && cur->unk10 == 0;
}

struct EntryArray {
    uint32_t unk00;
    uint32_t count;
    uint8_t unk08[0x18];
    Entry* data;

    Entry* begin() const { return data ? data : 0; }
    Entry* end() const { return data ? data + count : 0; }
};

void BSTScatterTableBase_ForEachImpl(EntryArray* array, void** context)
{
    Entry* it = 0;
    Entry* end = 0;
    if (array->data) {
        it = array->data;
        end = array->data + array->count;
        while (IsEmpty(it, end)) {
            ++it;
        }
    }
    Entry* last = array->end();
    while (it != last) {
        if (it->unk08) {
            lambda_4b4d6ab8_op_call(*context, it->unk08);
        }
        do {
            ++it;
        } while (IsEmpty(it, end));
    }
}
}   // namespace f4m_1413455f0

// @f4 0x141345680
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixe   bstscattertable.h:1505
namespace f4m_141345690 {
// BSTScatterTableBase_ForEachImpl_2: walks a sparse array of 0x18-byte entries, calling a
// callback for every occupied entry that has a value.

void lambda_4b4d6ab8_op_call(void* owner, void* item);

struct Entry {
    uint64_t unk00;
    void* unk08;
    uint64_t unk10;
};

static bool IsEmpty(const Entry* cur, const Entry* end)
{
    return cur < end && cur->unk10 == 0;
}

struct EntryArray {
    uint32_t unk00;
    uint32_t count;
    uint8_t unk08[0x18];
    Entry* data;

    Entry* begin() const { return data ? data : 0; }
    Entry* end() const { return data ? data + count : 0; }
};

void BSTScatterTableBase_ForEachImpl_2(EntryArray* array, void** context)
{
    Entry* it = 0;
    Entry* end = 0;
    if (array->data) {
        it = array->data;
        end = array->data + array->count;
        while (IsEmpty(it, end)) {
            ++it;
        }
    }
    Entry* last = array->end();
    while (it != last) {
        if (it->unk08) {
            lambda_4b4d6ab8_op_call(*context, it->unk08);
        }
        do {
            ++it;
        } while (IsEmpty(it, end));
    }
}
}   // namespace f4m_141345690

// @f4 0x141345720
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned   bstscattertable.h:1505
namespace f4m_141345730 {
// BSTScatterTableBase_ForEachImpl_3: walks a sparse array of 0x18-byte entries, calling a
// callback for every occupied entry that has a value.

void lambda_4b4d6ab8_op_call(void* owner, void* item);

struct Entry {
    uint64_t unk00;
    void* unk08;
    uint64_t unk10;
};

static bool IsEmpty(const Entry* cur, const Entry* end)
{
    return cur < end && cur->unk10 == 0;
}

struct EntryArray {
    uint32_t unk00;
    uint32_t count;
    uint8_t unk08[0x18];
    Entry* data;

    Entry* begin() const { return data ? data : 0; }
    Entry* end() const { return data ? data + count : 0; }
};

void BSTScatterTableBase_ForEachImpl_3(EntryArray* array, void** context)
{
    Entry* it = 0;
    Entry* end = 0;
    if (array->data) {
        it = array->data;
        end = array->data + array->count;
        while (IsEmpty(it, end)) {
            ++it;
        }
    }
    Entry* last = array->end();
    while (it != last) {
        if (it->unk08) {
            lambda_4b4d6ab8_op_call(*context, it->unk08);
        }
        do {
            ++it;
        } while (IsEmpty(it, end));
    }
}
}   // namespace f4m_141345730

// @f4 0x1413457c0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsign   bstscattertable.h:342
namespace f4m_1413457d0 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_1413457d0

// @f4 0x141345830
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFi   bstscattertable.h:342
namespace f4m_141345840 {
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
}   // namespace f4m_141345840

// @f4 0x1413458a0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:342
namespace f4m_1413458b0 {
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

    bool BSTScatterTableKernel_GetAt_3(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_3(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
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
}   // namespace f4m_1413458b0

// @f4 0x141345910
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned   bstscattertable.h:962
namespace f4m_141345920 {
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
}   // namespace f4m_141345920

// @f4 0x1413459d0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixe   bstscattertable.h:962
namespace f4m_1413459e0 {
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
}   // namespace f4m_1413459e0

// @f4 0x141345a90
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:962
namespace f4m_141345aa0 {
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

void BSTScatterTableBase_KillTable_3(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace f4m_141345aa0

// @f4 0x141345b50
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned   bstscattertable.h:962
namespace f4m_141345b60 {
struct Entry {
    void* field_00;
    void* data;
    void* flag;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Entry* entries;
};

extern void BSLog_dtor(void* object);
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Releases the data of every entry in a container and optionally the entry storage.
void BSTScatterTableBase_KillTable_4(Container* container, int unused, bool freeStorage)
{
    Entry* entries = container->entries;
    if (entries) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                --remaining;
                if (entry->flag) {
                    void* data = entry->data;
                    if (data) {
                        BSLog_dtor(data);
                        if (DAT_1438cce00 != 2)
                            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                        MemoryManager_Deallocate(&DAT_1438cc980, data, false);
                    }
                    entry->flag = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* storage = container->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, storage, false);
            container->count = 0;
            container->entries = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_141345b60

// @f4 0x141345c50
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixe   bstscattertable.h:962
namespace f4m_141345c60 {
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
void BSLog_dtor(EntryData* a_data);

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
                    BSLog_dtor(data);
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
}   // namespace f4m_141345c60

// @f4 0x141345d50
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:962
namespace f4m_141345d60 {
struct Entry {
    void* field_00;
    void* data;
    void* flag;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Entry* entries;
};

extern void BSLog_dtor(void* object);
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Releases the data of every entry in a container and optionally the entry storage.
void BSTScatterTableBase_KillTable_6(Container* container, int unused, bool freeStorage)
{
    Entry* entries = container->entries;
    if (entries) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                --remaining;
                if (entry->flag) {
                    void* data = entry->data;
                    if (data) {
                        BSLog_dtor(data);
                        if (DAT_1438cce00 != 2)
                            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                        MemoryManager_Deallocate(&DAT_1438cc980, data, false);
                    }
                    entry->flag = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* storage = container->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, storage, false);
            container->count = 0;
            container->entries = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_141345d60

// @f4 0x141345e50
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsign   bstscattertable.h:438
namespace f4m_141345e60 {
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
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_141345e60

// @f4 0x141345fc0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFi   bstscattertable.h:438
namespace f4m_141345fd0 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_141345fd0
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_141345fd0* m_next;     // 10

	ScatterEntry_141345fd0(const BSFixedString& a_key, void* const& a_value, ScatterEntry_141345fd0* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_2(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry(ScatterEntry_141345fd0* a_entry, ScatterEntry_141345fd0* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_141345fd0
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_141345fd0* m_eolPtr;   // 10

	ScatterEntry_141345fd0* BSTScatterTableKernel_GetNewEntry_2(ScatterEntry_141345fd0* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_141345fd0* Find(ScatterEntry_141345fd0* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_141345fd0* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_2(ScatterEntry_141345fd0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_141345fd0::BSTScatterTableKernel_SetAt_2(ScatterEntry_141345fd0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_141345fd0* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_141345fd0(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_141345fd0* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_141345fd0* freeEntry = BSTScatterTableKernel_GetNewEntry_2(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_2(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_141345fd0* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_141345fd0* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_141345fd0), entry, sizeof(ScatterEntry_141345fd0));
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
}   // namespace f4m_141345fd0

// @f4 0x141346130
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:438
namespace f4m_141346140 {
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

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_3(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_3(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_3(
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
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_3(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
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
}   // namespace f4m_141346140

// @f4 0x1413462a0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned   bstscattertable.h:1058
namespace f4m_1413462b0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash(object);
}
}   // namespace f4m_1413462b0

// @f4 0x141346330
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixe   bstscattertable.h:1058
namespace f4m_141346340 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_2(ScatterTable* table);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_2(table);
    }
}
}   // namespace f4m_141346340

// @f4 0x1413463c0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:1058
namespace f4m_1413463d0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_3(ScatterTable* table);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_3(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_3(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_3(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_3(table);
    }
}
}   // namespace f4m_1413463d0

// @f4 0x1413464e0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSLog *>::BSTScatterTableDefaultKVStorage<BSFixedString,BSLog *>   bstscattertable.h:1611
namespace f4m_1413464f0 {
void BSFixedString_ctor(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_1413464f0

// @f4 0x141346550
// BSTScatterTableEntry<BSFixedString,BSLog *,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,BSLog *,BSTScatterTableDefaultKVStorage>   bstscattertable.h:70
namespace f4m_141346560 {
extern "C" {
void BSFixedString_ctor(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_141346560

// @f4 0x1413465d0
// BSTTuple<BSFixedString,unsigned __int64>::BSTTuple<BSFixedString,unsigned __int64>   bsttuple.h:31
namespace f4m_1413465e0 {
void BSFixedString_ctor(void*);
void* BSTTuple_ctor(void* apArg1, void* apArg2)
{
    BSFixedString_ctor(apArg1);
    void* value = *(void**)((uintptr_t)apArg2 + 8);
    *(void**)((uintptr_t)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace f4m_1413465e0

// @f4 0x141346600
// BSTTuple<BSFixedString,unsigned __int64>::BSTTuple<BSFixedString,unsigned __int64>   bsttuple.h:30
namespace f4m_141346610 {
void BSFixedString_ctor(void*, void*, void*);

void* BSTTuple_ctor_2(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_141346610

// @f4 0x141346690
// GameScript::`anonymous namespace'::ProfileCallQueryTranslator::ProfileCallQueryTranslator   bgsgamescriptprofiler.cpp:90
namespace f4m_1413466a0 {
// GameScript::ProfileCallQueryTranslator::ProfileCallQueryTranslator
// src: PC_PDB_2019 0x1413466a0

extern "C" const unsigned char DAT_142d90d58[];
extern "C" unsigned char sUninitializedC_f[];

namespace BSScript {

struct TypeInfo {
    union {
        int eRawType;
        void* pComplexTypeInfo;
    } uData;
};

struct Variable {
    Variable() {
        VarType.uData.pComplexTypeInfo = nullptr;
        VarType.uData.eRawType = 0;
        uiValue = 0;
    }

    TypeInfo VarType;
    unsigned __int64 uiValue;
};

namespace Internal {

struct IFuncCallQuery {
    void* __vftable;
    unsigned int uiRefCount;
    char pad[4];
};

}  // namespace Internal
}  // namespace BSScript

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& rhs) : pPtr(rhs.pPtr) {
        if (rhs.pPtr != nullptr)
            _InterlockedIncrement(reinterpret_cast<long*>(&rhs.pPtr->uiRefCount));
    }

    T* pPtr;
};

class BSFixedString {
public:
    BSFixedString(const BSFixedString& rhs);

    void* pData;
};

namespace GameScript {

struct ProfileCallQueryTranslator_vtbl;

class ProfileCallQueryTranslator {
public:
    ProfileCallQueryTranslator(const BSTSmartPointer<BSScript::Internal::IFuncCallQuery>& akQuery);

private:
    const ProfileCallQueryTranslator_vtbl* __vftable;
    BSTSmartPointer<BSScript::Internal::IFuncCallQuery> kQuery;
    bool bQueryCalled;
    BSScript::Variable kSelfVar;
    BSFixedString sScriptName;
    BSFixedString sStateName;
    BSFixedString sFunctionName;
};

ProfileCallQueryTranslator::ProfileCallQueryTranslator(
    const BSTSmartPointer<BSScript::Internal::IFuncCallQuery>& akQuery)
    : __vftable(reinterpret_cast<const ProfileCallQueryTranslator_vtbl*>(&DAT_142d90d58)),
      kQuery(akQuery),
      bQueryCalled(false),
      kSelfVar(),
      sScriptName(*(const BSFixedString*)sUninitializedC_f),
      sStateName(*(const BSFixedString*)sUninitializedC_f),
      sFunctionName(*(const BSFixedString*)sUninitializedC_f)
{
}

}  // namespace GameScript
}   // namespace f4m_1413466a0

// @f4 0x141346700
// GameScript::`anonymous namespace'::RawProfileCallQuery::RawProfileCallQuery   bgsgamescriptprofiler.cpp:55
namespace f4m_141346710 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    unsigned char m20; // +0x20
    uint8_t pad21[0x7];
    unsigned char m28; // +0x28
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142d90d20[];
void BSFixedString_ctor(void*, void*);
void BSScript_Variable_Assign(Object2*, void*, void*, void*);

void* GameScript_RawProfileCallQuery_ctor(Object* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5)
{
    apArg1->m0 = DAT_142d90d20;
    Object2* sub = (Object2*)&apArg1->m8;
    sub->m0 = 0;
    (*(int*)&sub->m0) = 0;
    (&sub->m8)[0] = 0;
    BSScript_Variable_Assign(sub, apArg2, apArg3, apArg4);
    BSFixedString_ctor(&apArg1->m18, apArg3);
    BSFixedString_ctor(&apArg1->m20, apArg4);
    BSFixedString_ctor(&apArg1->m28, apArg5);
    return apArg1;
}
}   // namespace f4m_141346710

// @f4 0x141346800
// BSTArray<BSTTuple<BSFixedString,unsigned __int64>,BSTArrayHeapAllocator>::~BSTArray<BSTTuple<BSFixedString,unsigned __int64>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141346810 {
struct PairedStringEntry {
    char data[0x10];
};

struct PairedStringArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSFixedString_dtor(PairedStringEntry* entry);
void BSTArrayBase_dtor(BSTArrayBase* array);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys every element, frees the block and tears down the array
// src: reasoned name (BSTArray destructor)
void BSTArray_dtor(PairedStringArray* array)
{
    PairedStringEntry* entry = static_cast<PairedStringEntry*>(array->allocator.data);
    if (entry) {
        uint32_t count = array->base.size;
        if (count) {
            uint64_t remaining = count;
            do {
                BSFixedString_dtor(entry);
                ++entry;
            } while (--remaining);
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}
}   // namespace f4m_141346810

// @f4 0x141346950
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned   bstscattertable.h:1024
namespace f4m_141346960 {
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
void BSTScatterTableBase_dtor_3(Collection* object)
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
}   // namespace f4m_141346960

// @f4 0x141346a10
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixe   bstscattertable.h:1024
namespace f4m_141346a20 {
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
}   // namespace f4m_141346a20

// @f4 0x141346ae0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:1024
namespace f4m_141346af0 {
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

void BSTScatterTableKernel_NoOpFunctor_3(Entry* entry, void** owner);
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
                BSTScatterTableKernel_NoOpFunctor_3(entry, &entry->owner);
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
}   // namespace f4m_141346af0

// @f4 0x141346cc0
// GameScript::`anonymous namespace'::ProfileCallQueryTranslator::~ProfileCallQueryTranslator
namespace f4m_141346cd0 {
struct SharedResource
{
    virtual void Destroy(uint32_t deleteStorage);
    long referenceCount;
};

struct ResourceValue
{
    uint32_t type;
    uintptr_t payload;
};

struct StringHandle
{
    const char* text;
};

struct ResourceRecord
{
    uintptr_t unknown00;
    SharedResource* resource;
    uintptr_t unknown10;
    ResourceValue value;
    StringHandle name;
    StringHandle path;
    StringHandle category;
};

void BSFixedString_dtor(StringHandle* string);
void BSScript_Variable_Cleanup(ResourceValue* value);

void GameScript_ProfileCallQueryTranslator_dtor(ResourceRecord* record)
{
    BSFixedString_dtor(&record->category);
    BSFixedString_dtor(&record->path);
    BSFixedString_dtor(&record->name);
    BSScript_Variable_Cleanup(&record->value);

    SharedResource* resource = record->resource;
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0)
        resource->Destroy(1);
}
}   // namespace f4m_141346cd0

// @f4 0x141346d20
// GameScript::`anonymous namespace'::RawProfileCallQuery::~RawProfileCallQuery
namespace f4m_141346d30 {
void BSFixedString_dtor(char*);
void BSScript_Variable_Cleanup(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void GameScript_RawProfileCallQuery_dtor(char* p0)
{
    BSFixedString_dtor((p0 + 0x28));
    BSFixedString_dtor((p0 + 0x20));
    BSFixedString_dtor((p0 + 0x18));
    BSScript_Variable_Cleanup((p0 + 0x8));
}
}   // namespace f4m_141346d30

// @f4 0x141346f30
// BSContainer::HashMapDeleter<unsigned int,BSLog *>::operator()   bsthashmaputils.h:36
namespace f4m_141346f40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSLog_dtor(void*, void*, void*);

int BSContainer_HashMapDeleter_op_call(void* apArg1, void* apArg2, void* apArg3)
{
    if (apArg3 != 0)
    {
        BSLog_dtor(apArg3, apArg2, apArg3);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg3, 0);
    }
    return 1;
}
}   // namespace f4m_141346f40

// @f4 0x141346f80
// BSContainer::HashMapDeleter<BSFixedString,BSLog *>::operator()   bsthashmaputils.h:36
namespace f4m_141346f90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSLog_dtor(void*, void*, void*);

int BSContainer_HashMapDeleter_op_call_2(void* apArg1, void* apArg2, void* apArg3)
{
    if (apArg3 != 0)
    {
        BSLog_dtor(apArg3, apArg2, apArg3);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg3, 0);
    }
    return 1;
}
}   // namespace f4m_141346f90

// @f4 0x141346fd0
// BSContainer::HashMapDeleter<unsigned __int64,BSLog *>::operator()   bsthashmaputils.h:36
namespace f4m_141346fe0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSLog_dtor(void*, void*, void*);

int BSContainer_HashMapDeleter_op_call_3(void* apArg1, void* apArg2, void* apArg3)
{
    if (apArg3 != 0)
    {
        BSLog_dtor(apArg3, apArg2, apArg3);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg3, 0);
    }
    return 1;
}
}   // namespace f4m_141346fe0

// @f4 0x141347050
// BSTScatterTableEntry<unsigned int,BSLog *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_141347060 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141347060

// @f4 0x1413470a0
// BSTScatterTableEntry<BSFixedString,BSLog *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1413470b0 {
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
}   // namespace f4m_1413470b0

// @f4 0x141347100
// BSTScatterTableEntry<unsigned __int64,BSLog *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_141347110 {
struct FUN_141347110_Object {
    uint8_t base[0x10];
    void* data;
};

void MemoryManager_UpdateInitState(void* pool, void* flag);
void MemoryManager_Deallocate(void* pool, void* block, int alignment);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

// Scalar deleting destructor: clears the data pointer and releases the object on request.
FUN_141347110_Object* BSTScatterTableEntry_scalar_deleting_destructor_3(FUN_141347110_Object* object, uint32_t flags)
{
    object->data = 0;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_141347110

// @f4 0x141347150
// BSTTuple<BSFixedString,unsigned __int64>::`scalar deleting destructor'
namespace f4m_141347160 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTTuple_scalar_deleting_destructor(void* apArg1, int apArg2)
{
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
}   // namespace f4m_141347160

// @f4 0x1413471b0
// GameScript::Profiler::`scalar deleting destructor'
namespace f4m_1413471c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void GameScript_Profiler_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* GameScript_Profiler_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    GameScript_Profiler_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413471c0

// @f4 0x141347220
// BSTArray<BSTTuple<BSFixedString,unsigned __int64>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_141347230 {
extern void* DAT_142c4a948;
extern void* DAT_142c496c8;

extern uint32_t BSTArrayBase_AddUninitialized(void* pBase, void* pFunctor, uint32_t uiAlloc, uint32_t uiElemSize);
extern void BSFixedString_ctor(void* pDst, const void* pSrc);

struct BSTArrayAllocatorFunctor_141347230 {
    void* vftable;
    void* m_pArray;
};

struct Elem_141347230 {
    uint64_t m_o0;
    uint64_t m_o8;
};

struct Array_141347230 {
    void* m_o0;
    uint32_t m_o8;
    uint8_t m_oC[0x4];
    uint8_t m_o10[0x8];
};

uint32_t BSTArray_Add(Array_141347230* pThis, const Elem_141347230* pSrc) {
    BSTArrayAllocatorFunctor_141347230 functor;
    functor.vftable = &DAT_142c4a948;
    functor.m_pArray = pThis;

    uint32_t idx = BSTArrayBase_AddUninitialized(&pThis->m_o10, &functor, pThis->m_o8, 0x10);
    functor.vftable = &DAT_142c496c8;

    if (idx != 0xFFFFFFFFu) {
        Elem_141347230* pElem = reinterpret_cast<Elem_141347230*>(
            reinterpret_cast<uint8_t*>(pThis->m_o0) + (static_cast<size_t>(idx) << 4));
        if (pElem != nullptr) {
            BSFixedString_ctor(pElem, pSrc);
            pElem->m_o8 = pSrc->m_o8;
        }
    }

    return idx;
}
}   // namespace f4m_141347230

// @f4 0x1413472c0
// BSTArray<BSTTuple<BSFixedString,unsigned __int64>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1413472d0 {
struct BSTTupleBSFixedStringUInt64;  // BSTTuple<BSFixedString,unsigned___int64>

// BSTArray<BSTTuple<BSFixedString,unsigned___int64>, BSTArrayHeapAllocator>
struct BSTTupleBSFixedStringUInt64Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBSFixedStringUInt64Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<BSFixedString,unsigned___int64>) */);
}
}   // namespace f4m_1413472d0

// @f4 0x141347300
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSLog *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_141347310 {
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
}   // namespace f4m_141347310

// @f4 0x141347350
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,BSLog *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_141347360 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_2(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141347360

// @f4 0x1413473a0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,BSLog *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1413473b0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_3(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1413473b0

// @f4 0x1413474d0
// BSScript::Object::BoundCObjectToString   bsscriptobject.h:402
namespace f4m_1413474e0 {
extern "C" void* BSScript_Object_GetHandle(void* self);
extern "C" void* BSScript_Object_pHandlePolicy;

extern "C" void BSScript_Object_BoundCObjectToString(void* self, void* arg)
{
    void* global = BSScript_Object_pHandlePolicy;
    void* obj = *reinterpret_cast<void**>(global);
    void* result = BSScript_Object_GetHandle(self);
    void* target = BSScript_Object_pHandlePolicy;
    void* fn = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x78);
    reinterpret_cast<void(*)(void*, void*, void*)>(fn)(target, result, arg);
}
}   // namespace f4m_1413474e0

// @f4 0x141347510
// GameScript::`anonymous namespace'::ProfileCallQueryTranslator::CallQuery   bgsgamescriptprofiler.cpp:130
namespace f4m_141347520 {
// src: PC_PDB_2019 0x141347520

extern "C" {
extern char sUnknownStateC_f[];
void BSTArrayBase_ctor(BSTArrayBase* p);
void BSTArrayBase_dtor(BSTArrayBase* p);
void BSScrapArrayAllocator_Deallocate(void* p);
void BSFixedString_op_assign(void* dst, const void* src);
void BSScript_Variable_Cleanup(void* p);
}

struct ScriptVariable {
    unsigned char storage[0x10];
};

struct ScrapArgs {
    void* allocator;
    ScriptVariable* data;
    uint32_t field10;
    uint32_t field14;
    BSTArrayBase count;
};

struct TypeObject {
    void** vtable;              // +0x00
    long refCount;              // +0x08
    uint32_t pad;               // +0x0c
    char name[0x08];            // +0x10
};

struct QueryInterface {
    virtual void Reserved() = 0;
    virtual bool Query(void* a, void** b, void* c, void* d, void* e) = 0;
};

struct Translator {
    void* vtable;               // +0x00
    QueryInterface* iface;      // +0x08
    uint8_t done;               // +0x10
    unsigned char pad0[7];      // +0x11
    void* field18;              // +0x18
    unsigned char pad20[0x08];  // +0x20
    char destString1[0x08];     // +0x28
    char destString2[0x08];     // +0x30
    uint32_t field38;           // +0x38
};

void GameScript_ProfileCallQueryTranslator_CallQuery(Translator* self)
{
    if (self->done)
        return;
    if (!self->iface)
        return;
    self->done = 1;

    uint32_t ecallType;
    TypeObject* pobjType = nullptr;
    ScrapArgs akArgs;
    akArgs.allocator = nullptr;
    akArgs.data = nullptr;
    akArgs.field10 = 0;
    BSTArrayBase_ctor(&akArgs.count);

    bool ok = self->iface->Query(&ecallType, (void**)&pobjType, &self->field38, &self->field18, &akArgs);
    if (ok) {
        BSFixedString_op_assign(&self->destString1, &pobjType->name);
        BSFixedString_op_assign(&self->destString2, &sUnknownStateC_f);
    }

    ScriptVariable* p = akArgs.data;
    if (p) {
        uint32_t n = akArgs.count.size;
        if (n) {
            ScriptVariable* q = p;
            size_t i = n;
            do {
                BSScript_Variable_Cleanup(q);
                ++q;
            } while (--i);
        }
        BSScrapArrayAllocator_Deallocate(&akArgs);
        akArgs.count.size = 0;
    }
    BSTArrayBase_dtor(&akArgs.count);

    TypeObject* obj = pobjType;
    if (obj) {
        if (_InterlockedDecrement(&obj->refCount) == 0)
            ((void (*)(TypeObject*, int))obj->vtable[0])(obj, 1);
    }
}
}   // namespace f4m_141347520

// @f4 0x141347620
// BSTArray<BSTTuple<BSFixedString,unsigned __int64>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141347630 {
extern "C" void BSFixedString_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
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
}   // namespace f4m_141347630

// @f4 0x1413476b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFi   bstscattertable.h:209
namespace f4m_1413476c0 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void BSFixedString_ctor(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    BSFixedString_ctor(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_1413476c0

// @f4 0x1413477a0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSLog *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1413477b0 {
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
}   // namespace f4m_1413477b0

// @f4 0x1413477e0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,BSLog *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1413477f0 {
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
}   // namespace f4m_1413477f0

// @f4 0x141347820
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,BSLog *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_141347830 {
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
}   // namespace f4m_141347830

// @f4 0x1413478b0
// BSTArray<BSTTuple<BSFixedString,unsigned __int64>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1413478c0 {
void BSFixedString_dtor(void* entry);

struct Entry
{
    void* unk00;
    void* unk08;
};

struct Owner
{
    Entry* entries;
};

void BSTArray_DestructItems(Owner* owner, uint32_t index, uint32_t count)
{
    Entry* entry = &owner->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        BSFixedString_dtor(entry);
        ++entry;
    }
}
}   // namespace f4m_1413478c0

// @f4 0x1413479c0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsign   bstscattertable.h:301
namespace f4m_1413479d0 {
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
}   // namespace f4m_1413479d0

// @f4 0x141347a20
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFi   bstscattertable.h:301
namespace f4m_141347a30 {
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
}   // namespace f4m_141347a30

// @f4 0x141347a80
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:301
namespace f4m_141347a90 {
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

    TableEntry* BSTScatterTableKernel_GetAt_6(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_6(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_141347a90

// @f4 0x141347ae0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned   bstscattertable.h:1133
namespace f4m_141347af0 {
void BSCRC32_GenerateCRC(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_141347af0
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_141347af0* next;
};

struct HashMap_141347af0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_141347af0* sentinel;
    uint64_t unk18;
    HashMapEntry_141347af0* entries;
};

bool BSTScatterTableBase_GetAtImpl(const HashMap_141347af0* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, a_key, 0);

    const HashMapEntry_141347af0* found = 0;
    if (a_map->entries) {
        const HashMapEntry_141347af0* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace f4m_141347af0

// @f4 0x141347b70
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixe   bstscattertable.h:1133
namespace f4m_141347b80 {
void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_141347b80
{
    uint64_t key;
    uint64_t value;
    HashEntry_141347b80* next;
};

struct HashMap_141347b80
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_141347b80* sentinel;
    uint64_t unk18;
    HashEntry_141347b80* entries;
};

bool BSTScatterTableBase_GetAtImpl_2(HashMap_141347b80* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    HashEntry_141347b80* found = nullptr;
    if (map->entries) {
        HashEntry_141347b80* entry = &map->entries[hash & (map->capacity - 1)];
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
}   // namespace f4m_141347b80

// @f4 0x141347c10
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:1133
namespace f4m_141347c20 {
void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_141347c20
{
    uint64_t key;
    uint64_t value;
    HashEntry_141347c20* next;
};

struct HashMap_141347c20
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_141347c20* sentinel;
    uint64_t unk18;
    HashEntry_141347c20* entries;
};

bool BSTScatterTableBase_GetAtImpl_3(HashMap_141347c20* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    HashEntry_141347c20* found = nullptr;
    if (map->entries) {
        HashEntry_141347c20* entry = &map->entries[hash & (map->capacity - 1)];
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
}   // namespace f4m_141347c20

// @f4 0x141347cb0
// GameScript::`anonymous namespace'::ProfileCallQueryTranslator::GetFunctionName   bgsgamescriptprofiler.cpp:119
namespace f4m_141347cc0 {
void GameScript_ProfileCallQueryTranslator_CallQuery(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* GameScript_ProfileCallQueryTranslator_GetFunctionName(char* p0)
{
    GameScript_ProfileCallQueryTranslator_CallQuery(p0);
    return (p0 + 0x38);
}
}   // namespace f4m_141347cc0

// @f4 0x141347cd0
// GameScript::`anonymous namespace'::RawProfileCallQuery::GetFunctionName   bgsgamescriptprofiler.cpp:71
namespace f4m_141347ce0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

void* GameScript_RawProfileCallQuery_GetFunctionName(UnkObject* self) {
    return &self->unk28;
}
}   // namespace f4m_141347ce0

// @f4 0x141347ce0
// BSTimer::GetHighPrecisionTickCountMicroseconds   bstimer.h:100
namespace f4m_141347cf0 {
uint64_t BSTimer_GetHighPrecisionTime();

extern uint64_t BSTimer_uiFrequency;

uint64_t BSTimer_GetHighPrecisionTickCountMicroseconds(uint64_t arg1)
{
    const uint64_t callResult91 = BSTimer_GetHighPrecisionTime();
    const uint64_t value161 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value261 = BSTimer_uiFrequency;
    return (((callResult91 - value161) * 0xf4240) / value261);
}
}   // namespace f4m_141347cf0

// @f4 0x141347d20
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsign   bstscattertable.h:236
namespace f4m_141347d30 {
// BSTScatterTableEntry<uint, BSLog*>: one slot of the hash table.
struct UintBSLogEntry {
    uint32_t key;
    void* value;
    UintBSLogEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSLog*: the counts of a hash table.
struct UintBSLogEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSLogEntry* GetNewEntry(UintBSLogEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSLogEntry* UintBSLogEntryKernel::GetNewEntry(UintBSLogEntry* entries)
{
    UintBSLogEntry* entry = nullptr;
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
}   // namespace f4m_141347d30

// @f4 0x141347d80
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFi   bstscattertable.h:236
namespace f4m_141347d90 {
// BSTScatterTableEntry<BSFixedString, BSLog*>: one slot of the hash table.
struct BSFixedStringBSLogEntry {
    void* key;
    void* value;
    BSFixedStringBSLogEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSLog*: the counts of a hash table.
struct BSFixedStringBSLogEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSLogEntry* GetNewEntry(BSFixedStringBSLogEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSLogEntry* BSFixedStringBSLogEntryKernel::GetNewEntry(BSFixedStringBSLogEntry* entries)
{
    BSFixedStringBSLogEntry* entry = nullptr;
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
}   // namespace f4m_141347d90

// @f4 0x141347de0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:236
namespace f4m_141347df0 {
// BSTScatterTableEntry<unsigned___int64, BSLog*>: one slot of the hash table.
struct UInt64BSLogEntry {
    uint64_t key;
    void* value;
    UInt64BSLogEntry* next;
};

// BSTScatterTableKernel for keys unsigned___int64 and values BSLog*: the counts of a hash table.
struct UInt64BSLogEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UInt64BSLogEntry* GetNewEntry(UInt64BSLogEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UInt64BSLogEntry* UInt64BSLogEntryKernel::GetNewEntry(UInt64BSLogEntry* entries)
{
    UInt64BSLogEntry* entry = nullptr;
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
}   // namespace f4m_141347df0

// @f4 0x141347ea0
// GameScript::`anonymous namespace'::ProfileCallQueryTranslator::GetScriptName   bgsgamescriptprofiler.cpp:103
namespace f4m_141347eb0 {
void GameScript_ProfileCallQueryTranslator_CallQuery(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* GameScript_ProfileCallQueryTranslator_GetScriptName(char* p0)
{
    GameScript_ProfileCallQueryTranslator_CallQuery(p0);
    return (p0 + 0x28);
}
}   // namespace f4m_141347eb0

// @f4 0x141347ec0
// GameScript::`anonymous namespace'::RawProfileCallQuery::GetScriptName   bgsgamescriptprofiler.cpp:63
namespace f4m_141347ed0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* GameScript_RawProfileCallQuery_GetScriptName(UnkObject* self) {
    return &self->unk18;
}
}   // namespace f4m_141347ed0

// @f4 0x141347ed0
// GameScript::`anonymous namespace'::ProfileCallQueryTranslator::GetSelfVariable   bgsgamescriptprofiler.cpp:95
namespace f4m_141347ee0 {
extern "C" {
    void GameScript_ProfileCallQueryTranslator_CallQuery(void* param1);
    void BSScript_Variable_Assign(void* param1, void* param2);
}

void GameScript_ProfileCallQueryTranslator_GetSelfVariable(void* param_rcx, void* param_rdx) {
    void* param_rbx = param_rcx;
    void* param_rdi = param_rdx;

    GameScript_ProfileCallQueryTranslator_CallQuery(param_rbx);

    void* arg_rdx = (uint8_t*)param_rbx + 0x18;
    void* arg_rcx = param_rdi;

    BSScript_Variable_Assign(arg_rcx, arg_rdx);
}
}   // namespace f4m_141347ee0

// @f4 0x141347f00
// GameScript::`anonymous namespace'::RawProfileCallQuery::GetSelfVariable   bgsgamescriptprofiler.cpp:59
namespace f4m_141347f10 {
struct Obj {
    char m_pad_0[0x8];
    char m_arr[1];
};

extern "C" void BSScript_Variable_Assign(unsigned __int64, void*);
void GameScript_RawProfileCallQuery_GetSelfVariable(Obj* self, unsigned __int64 a) { BSScript_Variable_Assign(a, self->m_arr); }
}   // namespace f4m_141347f10

// @f4 0x141347f10
// GameScript::`anonymous namespace'::ProfileCallQueryTranslator::GetStateName   bgsgamescriptprofiler.cpp:111
namespace f4m_141347f20 {
void GameScript_ProfileCallQueryTranslator_CallQuery(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* GameScript_ProfileCallQueryTranslator_GetStateName(char* p0)
{
    GameScript_ProfileCallQueryTranslator_CallQuery(p0);
    return (p0 + 0x30);
}
}   // namespace f4m_141347f20

// @f4 0x141347f30
// GameScript::`anonymous namespace'::RawProfileCallQuery::GetStateName   bgsgamescriptprofiler.cpp:67
namespace f4m_141347f40 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* GameScript_RawProfileCallQuery_GetStateName(UnkObject* self) {
    return &self->unk20;
}
}   // namespace f4m_141347f40

// @f4 0x141347f40
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsign   bstscattertable.h:217
namespace f4m_141347f50 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_141347f50

// @f4 0x141347f60
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsign   bstscattertable.h:215
namespace f4m_141347f70 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_2(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_141347f70

// @f4 0x141347f80
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFi   bstscattertable.h:217
namespace f4m_141347f90 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_3(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_141347f90

// @f4 0x141347fa0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFi   bstscattertable.h:215
namespace f4m_141347fb0 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_4(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_141347fb0

// @f4 0x141347fc0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:217
namespace f4m_141347fd0 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_5(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_141347fd0

// @f4 0x141347fe0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:215
namespace f4m_141347ff0 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_6(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_141347ff0

// @f4 0x141348000
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsign   bstscattertable.h:213
namespace f4m_141348010 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_141348010

// @f4 0x141348010
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFi   bstscattertable.h:213
namespace f4m_141348020 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_2(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_141348020

// @f4 0x141348020
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:213
namespace f4m_141348030 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_3(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_141348030

// @f4 0x141348030
// BSStringT<char,36,FixedLengthMemoryManagementPol>::Init   bsstring.h:910
namespace f4m_141348040 {
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields28And30(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 40) = 0;
    *reinterpret_cast<uint32_t*>(fields + 48) = 0;
}
}   // namespace f4m_141348040

// @f4 0x141348040
// BSStringT<char,37,FixedLengthMemoryManagementPol>::Init   bsstring.h:910
namespace f4m_141348050 {
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields28And30_141348050(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 40) = 0;
    *reinterpret_cast<uint32_t*>(fields + 48) = 0;
}
}   // namespace f4m_141348050

// @f4 0x141348050
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsign   bstscattertable.h:701
namespace f4m_141348060 {
struct ArrayObject
{
    int32_t unk0;   
    int32_t count;  
};

void BSTScatterTableKernel_InitializeTable(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}
}   // namespace f4m_141348060

// @f4 0x141348070
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFi   bstscattertable.h:701
namespace f4m_141348080 {
// BSTScatterTableKernel_InitializeTable_2: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry_141348080 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table_141348080 {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void BSTScatterTableKernel_InitializeTable_2(Entry_141348080* a_entries);
};

void Table_141348080::BSTScatterTableKernel_InitializeTable_2(Entry_141348080* a_entries)
{
    if (a_entries) {
        for (uint32_t n = count; n; --n, ++a_entries) {
            a_entries->value = 0;
        }
    }
}
}   // namespace f4m_141348080

// @f4 0x141348090
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:701
namespace f4m_1413480a0 {
// BSTScatterTableKernel_InitializeTable_3: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry_1413480a0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table_1413480a0 {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void BSTScatterTableKernel_InitializeTable_3(Entry_1413480a0* a_entries);
};

void Table_1413480a0::BSTScatterTableKernel_InitializeTable_3(Entry_1413480a0* a_entries)
{
    if (a_entries) {
        for (uint32_t n = count; n; --n, ++a_entries) {
            a_entries->value = 0;
        }
    }
}
}   // namespace f4m_1413480a0

// @f4 0x1413480b0
// BSTArray<BSTTuple<BSFixedString,unsigned __int64>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1413480c0 {
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize10_1413480c0(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    reinterpret_cast<BSTArrayBase*>(array + 0x10)->MoveItems(reinterpret_cast<BSTArrayHeapAllocator*>(array)->data, dest, source, count, 0x10);
}
}   // namespace f4m_1413480c0

// @f4 0x1413480e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsign   bstscattertable.h:148
namespace f4m_1413480f0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1413480f0

// @f4 0x1413480f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFi   bstscattertable.h:148
namespace f4m_141348100 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_141348100

// @f4 0x141348100
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:148
namespace f4m_141348110 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_3()
{
}
}   // namespace f4m_141348110

// @f4 0x141348110
// BSTScatterTableDefaultKVStorage<unsigned int,BSLog *>::QKey   bstscattertable.h:1615
namespace f4m_141348120 {
void* BSTScatterTableDefaultKVStorage_QKey(void* value)
{
    return value;
}
}   // namespace f4m_141348120

// @f4 0x141348120
// BSTScatterTableDefaultKVStorage<BSFixedString,BSLog *>::QKey   bstscattertable.h:1615
namespace f4m_141348130 {
void* BSTScatterTableDefaultKVStorage_QKey_2(void* value)
{
    return value;
}
}   // namespace f4m_141348130

// @f4 0x141348130
// BSTScatterTableDefaultKVStorage<unsigned __int64,BSLog *>::QKey   bstscattertable.h:1615
namespace f4m_141348140 {
void* BSTScatterTableDefaultKVStorage_QKey_3(void* value)
{
    return value;
}
}   // namespace f4m_141348140

// @f4 0x141348140
// BSTScatterTableEntry<unsigned int,BSLog *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_141348150 {
void* BSTScatterTableEntry_QKey(void* value)
{
    return value;
}
}   // namespace f4m_141348150

// @f4 0x141348150
// BSTScatterTableEntry<BSFixedString,BSLog *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_141348160 {
void* BSTScatterTableEntry_QKey_2(void* value)
{
    return value;
}
}   // namespace f4m_141348160

// @f4 0x141348160
// BSTScatterTableEntry<unsigned __int64,BSLog *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_141348170 {
void* BSTScatterTableEntry_QKey_3(void* value)
{
    return value;
}
}   // namespace f4m_141348170

// @f4 0x141348170
// BSStringT<char,36,FixedLengthMemoryManagementPol>::QMaxLength   bsstring.h:516
namespace f4m_141348180 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint16_t unk30;
    uint16_t unk32;
};

unsigned int BSStringT_QMaxLength(UnkObject* self) {
    return self->unk32;
}
}   // namespace f4m_141348180

// @f4 0x141348180
// BSStringT<char,37,FixedLengthMemoryManagementPol>::QMaxLength   bsstring.h:516
namespace f4m_141348190 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint16_t unk30;
    uint16_t unk32;
};

unsigned int BSStringT_QMaxLength_2(UnkObject* self) {
    return self->unk32;
}
}   // namespace f4m_141348190

// @f4 0x141348190
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSLog *,BSTDefaultScatterTable<BSFixedString,BSLog *> > >::QSize   bsthashmap.h:309
namespace f4m_1413481a0 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_1413481a0

// @f4 0x1413481a0
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,BSLog *,BSTDefaultScatterTable<unsigned __int64,BSLog *> > >::QSize   bsthashmap.h:309
namespace f4m_1413481b0 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize_2(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_1413481b0

// @f4 0x1413481b0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixe   bstscattertable.h:1243
namespace f4m_1413481c0 {
// Counter of total and used slots.
struct SlotCounter
{
    uint32_t id;     // 0x00
    uint32_t total;  // 0x04
    uint32_t used;   // 0x08

    uint32_t BSTScatterTableBase_QSizeImpl() const;
};

// Number of slots still free.
uint32_t SlotCounter::BSTScatterTableBase_QSizeImpl() const
{
    return total - used;
}
}   // namespace f4m_1413481c0

// @f4 0x1413481c0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:1243
namespace f4m_1413481d0 {
struct Record_1413481d0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_2(const Record_1413481d0* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_1413481d0

// @f4 0x1413481d0
// BSStringT<char,36,FixedLengthMemoryManagementPol>::QString   bsstring.h:698
namespace f4m_1413481e0 {
// BSStringT_QString: returns the name string stored at +0x28, or "" when none is set.

struct NamedEntry
{
    const char* BSStringT_QString() const;

    unsigned char pad00[0x28];
    const char* name;
};

const char* NamedEntry::BSStringT_QString() const
{
    return name ? name : "";
}
}   // namespace f4m_1413481e0

// @f4 0x1413481f0
// BSStringT<char,37,FixedLengthMemoryManagementPol>::QString   bsstring.h:698
namespace f4m_141348200 {
extern unsigned char DAT_142c4bb83[];

struct Object
{
    uint8_t unknown000[0x28];
    unsigned char* unknown028;
};

unsigned char* BSStringT_QString_2(Object* object)
{
    return object->unknown028 ? object->unknown028 : DAT_142c4bb83;
}
}   // namespace f4m_141348200

// @f4 0x141348210
// BSTScatterTableDefaultKVStorage<unsigned int,BSLog *>::QValue   bstscattertable.h:1616
namespace f4m_141348220 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141348220

// @f4 0x141348220
// BSTScatterTableDefaultKVStorage<BSFixedString,BSLog *>::QValue   bstscattertable.h:1616
namespace f4m_141348230 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141348230

// @f4 0x141348230
// BSTScatterTableDefaultKVStorage<unsigned __int64,BSLog *>::QValue   bstscattertable.h:1616
namespace f4m_141348240 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141348240

// @f4 0x141348240
// BSTScatterTableEntry<unsigned int,BSLog *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_141348250 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141348250

// @f4 0x141348250
// BSTScatterTableEntry<BSFixedString,BSLog *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_141348260 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141348260

// @f4 0x141348260
// BSTScatterTableEntry<unsigned __int64,BSLog *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_141348270 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141348270

// @f4 0x141348270
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned   bstscattertable.h:916
namespace f4m_141348280 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_141348280
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_FUN_141348280* next;
};

struct Table_FUN_141348280
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_141348280* entries;
};

void BSTScatterTableKernel_SetAt_4(Table_FUN_141348280* table, Entry_FUN_141348280* entries, unsigned int hash, Entry_FUN_141348280* source);

void BSTScatterTableBase_Rehash(Table_FUN_141348280* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_141348280* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_141348280* entries = (Entry_FUN_141348280*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_141348280), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_141348280* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_4(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_141348280

// @f4 0x141348380
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixe   bstscattertable.h:916
namespace f4m_141348390 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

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
void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_5(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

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
			BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_5(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_141348390

// @f4 0x141348490
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:916
namespace f4m_1413484a0 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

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
void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_6(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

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
			BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_6(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_1413484a0

// @f4 0x1413485c0
// BSTArray<BSTTuple<BSFixedString,unsigned __int64>,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1413485d0 {
// BSTArray_Remove: removes a run of pairs from an array of string-keyed pairs: a run as long as the array just empties it;
// otherwise the run's pairs are destroyed and the pairs after them move down. The array uses include/ BSTArray.h;
// BSFixedString's destructor is bound by name; the pair and the owning struct are private stand-ins in own words.

class BSFixedString
{
public:
    ~BSFixedString();

    uint8_t unknown000[0x8];
};

struct StringPair
{
    BSFixedString key;
    void* value;
};

static inline void DestroyPairs(StringPair* first, uint32_t count)
{
    for (uint32_t i = 0; i < count; ++i)
        first[i].~StringPair();
}

struct StringPairArray
{
    void BSTArray_Remove(uint32_t index, uint32_t count);

    StringPair* data() { return static_cast<StringPair*>(allocator.data); }

    void clear()
    {
        if (allocator.data)
        {
            DestroyPairs(data(), base.size);
            base.size = 0;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void StringPairArray::BSTArray_Remove(uint32_t index, uint32_t count)
{
    if (count == base.size)
    {
        clear();
    }
    else
    {
        StringPair* first = data() + index;
        DestroyPairs(first, count);
        base.MoveItems(allocator.data, index, index + count, base.size - index - count, sizeof(StringPair));
        base.size -= count;
    }
}
}   // namespace f4m_1413485d0

// @f4 0x141348680
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSLog *,BSTDefaultScatterTable<unsigned int,BSLog *> > >::Remove   bsthashmap.h:238
namespace f4m_141348690 {
struct UnkMap_141348690
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_141348690
{
    uint64_t unk00;
    UnkMap_141348690 map;  // 08
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_2(UnkMap_141348690* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove(UnkOwner_141348690* a_this, const uint32_t* a_key)
{
    UnkMap_141348690* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_2(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_141348690

// @f4 0x1413486d0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSLog *,BSTDefaultScatterTable<BSFixedString,BSLog *> > >::Remove   bsthashmap.h:238
namespace f4m_1413486e0 {
struct UnkTable_1413486e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1413486e0
{
    uint64_t unk00;
    UnkTable_1413486e0 table;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_3(UnkTable_1413486e0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_2(UnkOwner_1413486e0* owner, uint64_t* key)
{
    UnkTable_1413486e0* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_3(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1413486e0

// @f4 0x141348720
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,BSLog *,BSTDefaultScatterTable<unsigned __int64,BSLog *> > >::Remove   bsthashmap.h:238
namespace f4m_141348730 {
struct UnkTable_141348730
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_141348730
{
    uint64_t unk00;
    UnkTable_141348730 table;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt(UnkTable_141348730* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_3(UnkOwner_141348730* owner, uint64_t* key)
{
    UnkTable_141348730* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_141348730

// @f4 0x141348770
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsign   bstscattertable.h:691
namespace f4m_141348780 {
struct ScatterTable;
struct ScatterEntry;
struct MappedValue;

struct ScatterValue {
    uint32_t key;
    MappedValue* value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_2(ScatterTable* table, ScatterEntry* buckets, uint32_t hash,
    const uint32_t& key, ScatterValue* scratch);

bool BSTScatterTableKernel_Remove(ScatterTable* table, ScatterEntry* buckets, uint32_t hash,
    const uint32_t& key)
{
    ScatterValue scratch;
    return BSTScatterTableKernel_ConditionalRemoveAt_2(table, buckets, hash, key, &scratch);
}
}   // namespace f4m_141348780

// @f4 0x141348790
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFi   bstscattertable.h:691
namespace f4m_1413487a0 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_3(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_2(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_3(self, a, b, c, scratch);
}
}   // namespace f4m_1413487a0

// @f4 0x1413487b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:691
namespace f4m_1413487c0 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_3(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt(self, a, b, c, scratch);
}
}   // namespace f4m_1413487c0

// @f4 0x1413487d0
// BSTArray<BSTTuple<BSFixedString,unsigned __int64>,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_1413487e0 {
struct Entry {
    void* key;
    void* value;
};

struct Iterator {
    Iterator(Entry* p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    Entry* ptr;
};

struct EntryArray {
    Iterator BSTArray_RemoveAt(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void BSTArray_Remove(uint32_t index, uint32_t count);

    Entry* Data() { return static_cast<Entry*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator EntryArray::BSTArray_RemoveAt(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    BSTArray_Remove(index, 1);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_1413487e0

// @f4 0x141348840
// BSTArray<BSTTuple<BSFixedString,unsigned __int64>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_141348850 {
struct Entry {
    void* key;
    void* value;
};

struct Iterator {
    Iterator(Entry* p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    Entry* ptr;
};

struct EntryArray {
    Iterator BSTArray_RemoveFast(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void BSTArray_RemoveFast_2(uint32_t index, uint32_t count);

    Entry* Data() { return static_cast<Entry*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator EntryArray::BSTArray_RemoveFast(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    BSTArray_RemoveFast_2(index, 1);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_141348850

// @f4 0x1413488b0
// BSTArray<BSTTuple<BSFixedString,unsigned __int64>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1413488c0 {
// Elements of this array are 16 bytes and are destroyed through an out-of-line helper.
struct Item {
    void* key;
    void* value;
};

extern void BSFixedString_dtor(void* item);

// A growable array: the heap block first, then the element count.
class ItemArray {
public:
    BSTArrayHeapAllocator allocator;  // data at +0x00, capacity at +0x08
    BSTArrayBase base;                // size at +0x10
};

// Removes count elements starting at index: destroys them, slides the rest of
// the block into place and shrinks the array.
void BSTArray_RemoveFast_2(ItemArray* self, uint32_t index, uint32_t count) {
    uint32_t tail = self->base.size - index - count;
    uint32_t moveCount = tail < count ? tail : count;
    Item* item = static_cast<Item*>(self->allocator.data) + index;
    for (uint32_t i = 0; i < count; ++i) {
        BSFixedString_dtor(item);
        ++item;
    }
    self->base.MoveItems(self->allocator.data, index, self->base.size - moveCount, moveCount, sizeof(Item));
    self->base.size -= count;
}

}   // namespace f4m_1413488c0

// @f4 0x141348960
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned   bstscattertable.h:1159
namespace f4m_141348970 {
struct UnkMap_141348970
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_2(UnkMap_141348970* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl(UnkMap_141348970* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_2(map, map->entries, hash, key, &found);
}
}   // namespace f4m_141348970

// @f4 0x1413489b0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixe   bstscattertable.h:1159
namespace f4m_1413489c0 {
struct HashMap_1413489c0
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_3(HashMap_1413489c0* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_2(HashMap_1413489c0* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_2(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_3(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_1413489c0

// @f4 0x141348a00
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:1159
namespace f4m_141348a10 {
struct HashMap_141348a10
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(HashMap_141348a10* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_3(HashMap_141348a10* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_2(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_141348a10

// @f4 0x141348a50
// BSStringT<char,36,FixedLengthMemoryManagementPol>::SPrintF   bsstring.h:813
namespace f4m_141348a60 {
void BSStringT_VSPrintF(void* target, const char* format, va_list args);

// src: reasoned name (the variadic front end of BSStringT_VSPrintF: it packs its arguments into a va_list and forwards them).
void BSStringT_SPrintF(void* target, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    BSStringT_VSPrintF(target, format, args);
    va_end(args);
}
}   // namespace f4m_141348a60

// @f4 0x141348a80
// BSStringT<char,37,FixedLengthMemoryManagementPol>::SPrintF   bsstring.h:813
namespace f4m_141348a90 {
void BSStringT_VSPrintF_2(void* target, const char* format, va_list args);

// src: reasoned name (the variadic front end of BSStringT_VSPrintF_2: it packs its arguments into a va_list and forwards them).
void BSStringT_SPrintF_2(void* target, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    BSStringT_VSPrintF_2(target, format, args);
    va_end(args);
}
}   // namespace f4m_141348a90

// @f4 0x141348ab0
// BSStringT<char,36,FixedLengthMemoryManagementPol>::Set   bsstring.h:717
namespace f4m_141348ac0 {
struct _141348ac0_StaticString {
    char buf[0x24];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Copies up to maxLen characters into fixed inline buffer storage.
    // src: reasoned name
    bool Set_141348ac0(const char* src, size_t maxLen);
};


bool _141348ac0_StaticString::Set_141348ac0(const char* src, size_t maxLen) {
    size_t slen = src ? strlen(src) : 0;
    if (!maxLen) {
        maxLen = slen + 1;
    } else {
        ++maxLen;
    }
    if (maxLen > cap) {
        data = buf;
        cap = 0x24;
        if (maxLen > 0x24) {
            maxLen = 0x24;
        }
    }
    if (maxLen <= slen) {
        slen = maxLen - 1;
    }
    if (data) {
        if (src) {
            if (cap >= 1) {
                size_t copyCap = (cap < slen) ? cap : slen;
                if (src + slen > data && data + copyCap > src) {
                    memmove_s(data, copyCap, src, slen);
                } else {
                    memcpy_s(data, copyCap, src, slen);
                }
                data[slen] = '\0';
                len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
            } else {
                len = 0;
            }
        } else if (maxLen) {
            *data = '\0';
            len = 0;
        } else {
            data = 0;
            len = 0;
            cap = 0;
        }
    }
    return slen != 0;
}
}   // namespace f4m_141348ac0

// @f4 0x141348bb0
// BSStringT<char,37,FixedLengthMemoryManagementPol>::Set   bsstring.h:717
namespace f4m_141348bc0 {
struct _141348bc0_StaticString {
    char buf[0x25];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Copies up to maxLen characters into fixed inline buffer storage.
    // src: reasoned name
    bool Set_141348bc0(const char* src, size_t maxLen);
};


bool _141348bc0_StaticString::Set_141348bc0(const char* src, size_t maxLen) {
    size_t slen = src ? strlen(src) : 0;
    if (!maxLen) {
        maxLen = slen + 1;
    } else {
        ++maxLen;
    }
    if (maxLen > cap) {
        data = buf;
        cap = 0x25;
        if (maxLen > 0x25) {
            maxLen = 0x25;
        }
    }
    if (maxLen <= slen) {
        slen = maxLen - 1;
    }
    if (data) {
        if (src) {
            if (cap >= 1) {
                size_t copyCap = (cap < slen) ? cap : slen;
                if (src + slen > data && data + copyCap > src) {
                    memmove_s(data, copyCap, src, slen);
                } else {
                    memcpy_s(data, copyCap, src, slen);
                }
                data[slen] = '\0';
                len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
            } else {
                len = 0;
            }
        } else if (maxLen) {
            *data = '\0';
            len = 0;
        } else {
            data = 0;
            len = 0;
            cap = 0;
        }
    }
    return slen != 0;
}
}   // namespace f4m_141348bc0

// @f4 0x141348ce0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsign   bstscattertable.h:370
namespace f4m_141348cf0 {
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
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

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
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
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
}   // namespace f4m_141348cf0

// @f4 0x141348e30
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFi   bstscattertable.h:370
namespace f4m_141348e40 {
struct ScatterEntry
{
    uint64_t key;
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_5(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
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
}   // namespace f4m_141348e40

// @f4 0x141348f80
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:370
namespace f4m_141348f90 {
struct ScatterEntry
{
    uint64_t key;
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_3(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_6(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_3(table, entries);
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
}   // namespace f4m_141348f90

// @f4 0x1413490d0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned   bstscattertable.h:1077
namespace f4m_1413490e0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1413490e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1413490e0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_1413490e0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_4(HashMap_1413490e0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_1413490e0

// @f4 0x141349160
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixe   bstscattertable.h:1077
namespace f4m_141349170 {
struct HashMap_141349170
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_141349170* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_2(HashMap_141349170* map);

void BSTScatterTableBase_SetAtImpl_5(HashMap_141349170* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_2(map);
}
}   // namespace f4m_141349170

// @f4 0x1413491f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSLog *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:1077
namespace f4m_141349200 {
struct HashMap_141349200
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_3(HashMap_141349200* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_3(HashMap_141349200* map);

void BSTScatterTableBase_SetAtImpl_6(HashMap_141349200* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_3(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_3(map);
}
}   // namespace f4m_141349200

// @f4 0x141349390
// BSStringT<char,36,FixedLengthMemoryManagementPol>::VSPrintF   bsstring.h:779
namespace f4m_1413493a0 {
struct FixedString_1413493a0 {
    uint64_t b000;
    uint64_t b008;
    uint64_t b010;
    uint64_t b018;
    uint32_t b020;
    char* data;
    uint16_t size;
    uint16_t capacity;

    int BSStringT_VSPrintF(char* fmt, va_list args);
};

// Formats a va_list string into a 4KB stack buffer and assigns it to the fixed-capacity string.
// src: reasoned name
int FixedString_1413493a0::BSStringT_VSPrintF(char* fmt, va_list args) {
    char buf[4096];
    if (strlen(fmt) > 4096) {
        fmt[4095] = '\0';
    }
    int res = vsprintf_s(buf, sizeof(buf), fmt, args);
    size_t len = strlen(buf);
    size_t needed = len + 1;
    size_t curCap = capacity;
    if (needed > curCap) {
        data = reinterpret_cast<char*>(this);
        capacity = 36;
        if (needed > 36) {
            needed = 36;
        }
    }
    if (needed <= len) {
        len = needed - 1;
    }
    if (data) {
        uint16_t cap16 = capacity;
        if (cap16 >= 1) {
            size_t capSz = cap16;
            size_t copyLen = (capSz < len) ? capSz : len;
            if (buf + len > data && data + copyLen > buf) {
                memmove_s(data, copyLen, buf, len);
            } else {
                memcpy_s(data, copyLen, buf, len);
            }
            data[len] = '\0';
            size = static_cast<uint16_t>(len <= 0xffff ? len : 0xffff);
        } else {
            size = 0;
        }
    }
    return res;
}
}   // namespace f4m_1413493a0

// @f4 0x1413494b0
// BSStringT<char,37,FixedLengthMemoryManagementPol>::VSPrintF   bsstring.h:779
namespace f4m_1413494c0 {
struct FixedString_1413494c0 {
    uint64_t b000;
    uint64_t b008;
    uint64_t b010;
    uint64_t b018;
    uint32_t b020;
    uint8_t b024;
    char* data;
    uint16_t size;
    uint16_t capacity;

    int BSStringT_VSPrintF_2(char* fmt, va_list args);
};

// Formats a va_list string into a 4KB stack buffer and assigns it to the fixed-capacity string.
// src: reasoned name
int FixedString_1413494c0::BSStringT_VSPrintF_2(char* fmt, va_list args) {
    char buf[4096];
    if (strlen(fmt) > 4096) {
        fmt[4095] = '\0';
    }
    int res = vsprintf_s(buf, sizeof(buf), fmt, args);
    size_t len = strlen(buf);
    size_t needed = len + 1;
    size_t curCap = capacity;
    if (needed > curCap) {
        data = reinterpret_cast<char*>(this);
        capacity = 37;
        if (needed > 37) {
            needed = 37;
        }
    }
    if (needed <= len) {
        len = needed - 1;
    }
    if (data) {
        uint16_t cap16 = capacity;
        if (cap16 >= 1) {
            size_t capSz = cap16;
            size_t copyLen = (capSz < len) ? capSz : len;
            if (buf + len > data && data + copyLen > buf) {
                memmove_s(data, copyLen, buf, len);
            } else {
                memcpy_s(data, copyLen, buf, len);
            }
            data[len] = '\0';
            size = static_cast<uint16_t>(len <= 0xffff ? len : 0xffff);
        } else {
            size = 0;
        }
    }
    return res;
}
}   // namespace f4m_1413494c0

// @f4 0x142ad4010
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142ad4020 {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sBaseObjectNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor_2(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142ad4020

// @f4 0x142ad4040
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142ad4050 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor_2(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor_2(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142ad4050

// @f4 0x142ad4070
// GameScript::`anonymous namespace'::`dynamic initializer for 'sNoneC''   bgsgamescriptprofiler.cpp:23
namespace f4m_142ad4080 {
class BSFixedString;
extern BSFixedString sNoneC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void GameScript_destroy_sNoneC();
int atexit_f(void (*cleanup)());

void GameScript_init_sNoneC()
{
    BSFixedString_ctor_2(&sNoneC_f, "None");
    atexit_f(GameScript_destroy_sNoneC);
}
}   // namespace f4m_142ad4080

// @f4 0x142ad40a0
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142ad40b0 {
class BSFixedString;
extern BSFixedString sSelfVarNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sSelfVarNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor_2(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142ad40b0

// @f4 0x142ad40d0
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142ad40e0 {
class BSFixedString;
extern BSFixedString sStateVarNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sStateVarNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor_2(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142ad40e0

// @f4 0x142ad4100
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142ad4110 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sUngroupedPropertyGroupNameC_f[];
void BSFixedString_ctor_2(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor_2(sUngroupedPropertyGroupNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142ad4110

// @f4 0x142ad4130
// GameScript::`anonymous namespace'::`dynamic initializer for 'sUninitializedC''   bgsgamescriptprofiler.cpp:84
namespace f4m_142ad4140 {
class BSFixedString;
extern BSFixedString sUninitializedC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void GameScript_destroy_sUninitializedC();
int atexit_f(void (*cleanup)());

void GameScript_init_sUninitializedC()
{
    BSFixedString_ctor_2(&sUninitializedC_f, "<uninitialized>");
    atexit_f(GameScript_destroy_sUninitializedC);
}
}   // namespace f4m_142ad4140

// @f4 0x142ad4160
// GameScript::`anonymous namespace'::`dynamic initializer for 'sUnknownStateC''   bgsgamescriptprofiler.cpp:22
namespace f4m_142ad4170 {
class BSFixedString;
extern BSFixedString sUnknownStateC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void GameScript_destroy_sUnknownStateC();
int atexit_f(void (*cleanup)());

void GameScript_init_sUnknownStateC()
{
    BSFixedString_ctor_2(&sUnknownStateC_f, "??");
    atexit_f(GameScript_destroy_sUnknownStateC);
}
}   // namespace f4m_142ad4170

// @f4 0x142bf7870
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bf7880 {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "ScriptObject" is the initial value of the static released by BSScript_Constants_destroy_sBaseObjectNameC.
void BSScript_Constants_destroy_sBaseObjectNameC()
{
    BSFixedString_dtor(&sBaseObjectNameC_f);
}
}   // namespace f4m_142bf7880

// @f4 0x142bf7880
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bf7890 {
void BSFixedString_dtor(void* object);
extern char sEmptyStateNameC_f;

void BSScript_Constants_destroy_sEmptyStateNameC()
{
    BSFixedString_dtor(&sEmptyStateNameC_f);
}
}   // namespace f4m_142bf7890

// @f4 0x142bf7890
// GameScript::`anonymous namespace'::`dynamic atexit destructor for 'sNoneC''
namespace f4m_142bf78a0 {
class BSFixedString;
extern BSFixedString sNoneC_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "None" is the initial value of the static released by GameScript_destroy_sNoneC.
void GameScript_destroy_sNoneC()
{
    BSFixedString_dtor(&sNoneC_f);
}
}   // namespace f4m_142bf78a0

// @f4 0x142bf78a0
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bf78b0 {
class BSFixedString;
extern BSFixedString sSelfVarNameC_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "self" is the initial value of the static released by BSScript_Constants_destroy_sSelfVarNameC.
void BSScript_Constants_destroy_sSelfVarNameC()
{
    BSFixedString_dtor(&sSelfVarNameC_f);
}
}   // namespace f4m_142bf78b0

// @f4 0x142bf78b0
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bf78c0 {
class BSFixedString;
extern BSFixedString sStateVarNameC_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "::State" is the initial value of the static released by BSScript_Constants_destroy_sStateVarNameC.
void BSScript_Constants_destroy_sStateVarNameC()
{
    BSFixedString_dtor(&sStateVarNameC_f);
}
}   // namespace f4m_142bf78c0

// @f4 0x142bf78c0
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bf78d0 {
void BSFixedString_dtor(void* object);
extern char sUngroupedPropertyGroupNameC_f;

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC()
{
    BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f);
}
}   // namespace f4m_142bf78d0

// @f4 0x142bf78d0
// GameScript::`anonymous namespace'::`dynamic atexit destructor for 'sUninitializedC''
namespace f4m_142bf78e0 {
class BSFixedString;
extern BSFixedString sUninitializedC_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "<uninitialized>" is the initial value of the static released by GameScript_destroy_sUninitializedC.
void DestroyUninitializedString()
{
    BSFixedString_dtor(&sUninitializedC_f);
}
}   // namespace f4m_142bf78e0

// @f4 0x142bf78e0
// GameScript::`anonymous namespace'::`dynamic atexit destructor for 'sUnknownStateC''
namespace f4m_142bf78f0 {
class BSFixedString;
extern BSFixedString sUnknownStateC_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "??" is the initial value of the static released by GameScript_destroy_sUnknownStateC.
void GameScript_destroy_sUnknownStateC()
{
    BSFixedString_dtor(&sUnknownStateC_f);
}
}   // namespace f4m_142bf78f0

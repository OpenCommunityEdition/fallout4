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

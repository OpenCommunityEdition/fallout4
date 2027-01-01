#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include <stdlib.h>

// @f4 0x140f3fa50
// PathingStreamLoadGame::GetType   pathingstreamsaveloadgame.cpp:49
namespace f4m_140f3fa60 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingStreamLoadGame_GetType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingStreamLoadGame", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_140f3fa60

// @f4 0x140f3fa90
// PathingStreamLoadGame::GetClassType   pathingstreamsaveloadgame.cpp:56
namespace f4m_140f3faa0 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingStreamLoadGame_GetClassType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingStreamLoadGame", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_140f3faa0

// @f4 0x140f3fd50
// PathingStreamLoadGame::DoReadPathingRequest   pathingstreamsaveloadgame.cpp:82
namespace f4m_140f3fd60 {
extern unsigned tls_index;                     // _tls_index  // src: PDB 1.10.155

// Thread-local pathing request map at .tls offset 0x8d8.
extern __declspec(thread) void* PathingStreamScrapMaps_pInstance;

// BSTPathingSmartPointerMap::Read  // src: PDB 1.10.155
extern "C" bool __fastcall BSTPathingSmartPointerMap_Read(void* apMap, void* apStream, void* apRetRequest);

struct PathingStreamLoadGame
{
    bool __fastcall DoReadPathingRequest(void* aspRetRequest);  // src: PDB 1.10.155
};

bool __fastcall PathingStreamLoadGame::DoReadPathingRequest(void* aspRetRequest)
{
    void* pRequestMap = PathingStreamScrapMaps_pInstance;
    return BSTPathingSmartPointerMap_Read(pRequestMap, this, aspRetRequest);
}
}   // namespace f4m_140f3fd60

// @f4 0x140f3fd80
// PathingStreamLoadGame::DoReadPathingSolution   pathingstreamsaveloadgame.cpp:87
namespace f4m_140f3fd90 {
// Target types (private stand-ins; the shared headers do not define these).
class BSPathingSolution {};
struct BSTSmartPointerIntrusiveRefCount {};
template<class T, class R> class BSTSmartPointer {};
class BSPathingStreamRead {};
template<class T, int N> class BSTSmartPointerPathingFactoryManager {};
class BSScrapArrayAllocator {};

template<class T, class F, class A>
class BSTPathingSmartPointerMap {
public:
    bool Read(BSPathingStreamRead& stream,
              BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& solution);
};

struct PathingManagerData {
    void* allocator;
    void* factory;
    void* lock;
    void* context;
    BSTPathingSmartPointerMap<BSPathingSolution,
        BSTSmartPointerPathingFactoryManager<BSPathingSolution, 0x40>,
        BSScrapArrayAllocator> solutions;
};

extern __declspec(thread) PathingManagerData* PathingStreamScrapMaps_pInstance;

bool PathingStreamLoadGame_DoReadPathingSolution(BSPathingStreamRead* self,
                   BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& solution)
{
    PathingManagerData* manager = PathingStreamScrapMaps_pInstance;
    return manager->solutions.Read(*self, solution);
}
}   // namespace f4m_140f3fd90

// @f4 0x140f3fdc0
// PathingStreamLoadGame::DoReadPlayIdleResult   pathingstreamsaveloadgame.cpp:92
namespace f4m_140f3fdd0 {
// Engine types not yet present in the shared headers.  Private stand-ins are
// accepted while the headers are being built.
class BSPathingStreamRead {
};

class IMovementPlayIdleResult;
struct IMovementPlayIdleResultDummyFactory;
class BSScrapArrayAllocator;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* ptr;
};

template <class T, class Factory, class Allocator>
class BSTPathingSmartPointerMap {
public:
    bool Read(BSPathingStreamRead& reader, BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>& result);
};

// The thread's pathing data lives in the TLS block at offset 0x8d8.  The map
// used by the game's load path is a member at offset 0x40 of that block.
struct PathingThreadData {
    char reserved[0x40];
    BSTPathingSmartPointerMap<IMovementPlayIdleResult, IMovementPlayIdleResultDummyFactory, BSScrapArrayAllocator> playIdleMap;
};

extern __declspec(thread) PathingThreadData* PathingStreamScrapMaps_pInstance;

class PathingStreamLoadGame : public BSPathingStreamRead {
public:
    bool DoReadPlayIdleResult(BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount>& result);
};

// PathingStreamLoadGame::DoReadPlayIdleResult  // src: PDB 1.10.155
bool PathingStreamLoadGame::DoReadPlayIdleResult(BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount>& result)
{
    PathingThreadData* threadData = PathingStreamScrapMaps_pInstance;
    return threadData->playIdleMap.Read(*this, result);
}
}   // namespace f4m_140f3fdd0

// @f4 0x140f3fe40
// PathingStreamSaveGame::GetType   pathingstreamsaveloadgame.cpp:132
namespace f4m_140f3fe50 {
extern int icrc_2;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingStreamSaveGame_GetType()
{
    if (icrc_2 == 0)
    {
        BSCRC32_GenerateCRC(&icrc_2, "PathingStreamSaveGame", 0, 0);
    }
    return icrc_2;
}
}   // namespace f4m_140f3fe50

// @f4 0x140f3fe80
// PathingStreamSaveGame::GetClassType   pathingstreamsaveloadgame.cpp:139
namespace f4m_140f3fe90 {
extern int icrc_2;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingStreamSaveGame_GetClassType()
{
    if (icrc_2 == 0)
    {
        BSCRC32_GenerateCRC(&icrc_2, "PathingStreamSaveGame", 0, 0);
    }
    return icrc_2;
}
}   // namespace f4m_140f3fe90

// @f4 0x140f3fec0
// PathingStreamSaveGame::DoWrite   pathingstreamsaveloadgame.cpp:150
namespace f4m_140f3fed0 {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct Container_140f3fed0 {
    uint64_t unk00;
    void* inner;
};

struct Inner_140f3fed0 {
    uint64_t unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" bool PathingStreamSaveGame_DoWrite(Container_140f3fed0* self, uint8_t value)
{
    Inner_140f3fed0* inner = static_cast<Inner_140f3fed0*>(self->inner);
    uint32_t newSize = inner->size + 1;
    if (newSize > inner->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(inner, newSize);
    }
    inner->data[inner->size] = value;
    inner->size = newSize;
    return true;
}
}   // namespace f4m_140f3fed0

// @f4 0x140f3ff10
// PathingStreamSaveGame::DoWrite   pathingstreamsaveloadgame.cpp:151
namespace f4m_140f3ff20 {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct Container_140f3fed0 {
    uint64_t unk00;
    void* inner;
};

struct Inner_140f3fed0 {
    uint64_t unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" bool PathingStreamSaveGame_DoWrite_2(Container_140f3fed0* self, uint8_t value)
{
    Inner_140f3fed0* inner = static_cast<Inner_140f3fed0*>(self->inner);
    uint32_t newSize = inner->size + 1;
    if (newSize > inner->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(inner, newSize);
    }
    inner->data[inner->size] = value;
    inner->size = newSize;
    return true;
}
}   // namespace f4m_140f3ff20

// @f4 0x140f3ff60
// PathingStreamSaveGame::DoWrite   pathingstreamsaveloadgame.cpp:152
namespace f4m_140f3ff70 {
// src: reasoned name. Appends a byte to a dynamically sized buffer.
void BGSSaveGameBuffer_ExpandBuffer(void* arr, uint32_t newCount);

struct Buffer
{
    uint8_t pad0[8];      // 0x00
    unsigned char* data;  // 0x08
    uint32_t capacity;    // 0x10
    uint32_t count;       // 0x14
};
struct Owner { uint8_t pad[8]; Buffer* buf; };

bool PathingStreamSaveGame_DoWrite_3(Owner* self, unsigned char value)
{
    Buffer* b = self->buf;
    uint32_t n = b->count + 1;
    if (n > b->capacity)
        BGSSaveGameBuffer_ExpandBuffer(b, n);
    uint32_t pos = b->count;
    b->data[pos] = value;
    b->count = n;
    return true;
}
}   // namespace f4m_140f3ff70

// @f4 0x140f3ffb0
// PathingStreamSaveGame::DoWrite   pathingstreamsaveloadgame.cpp:153
namespace f4m_140f3ffc0 {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct Container_140f3ffc0 {
    uint64_t unk00;
    void* inner;
};

struct Inner_140f3ffc0 {
    uint64_t unk00;
    uint16_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" bool PathingStreamSaveGame_DoWrite_4(Container_140f3ffc0* self, uint16_t value)
{
    Inner_140f3ffc0* inner = static_cast<Inner_140f3ffc0*>(self->inner);
    uint32_t newSize = inner->size + 2;
    if (newSize > inner->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(inner, newSize);
    }
    uint32_t size = inner->size;
    uint16_t* data = inner->data;
    *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(data) + size) = value;
    inner->size = newSize;
    return true;
}
}   // namespace f4m_140f3ffc0

// @f4 0x140f40010
// PathingStreamSaveGame::DoWrite   pathingstreamsaveloadgame.cpp:154
namespace f4m_140f40020 {
// The array block used by the pathing stream saver.  The grow routine resizes
// the block to the requested byte count; offsets are byte offsets.
struct PathingStreamArray {
    void* reserved;
    void* data;
    uint32_t capacity;
    uint32_t bytesUsed;
};

// PathingStreamSaveGame (src: RTTI).  The array lives at offset 8.
struct PathingStreamSaveGame {
    void* reserved;
    PathingStreamArray* array;
};

// Grows the array block to hold at least the given number of bytes.
void BGSSaveGameBuffer_ExpandBuffer(PathingStreamArray* array, uint32_t minBytes);

bool PathingStreamSaveGame_DoWrite_5(PathingStreamSaveGame* self, uint16_t value) {
    PathingStreamArray* a = self->array;
    uint32_t newUsed = a->bytesUsed + 2;
    if (newUsed > a->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(a, newUsed);
    }
    *(uint16_t*)((char*)a->data + a->bytesUsed) = value;
    a->bytesUsed = newUsed;
    return true;
}
}   // namespace f4m_140f40020

// @f4 0x140f40070
// PathingStreamSaveGame::DoWrite   pathingstreamsaveloadgame.cpp:155
namespace f4m_140f40080 {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t newCapacity);

struct Buffer_140f40080 {
    uint64_t unk00;
    uint32_t* data;
    uint32_t capacity;
    uint32_t size;
};

struct Owner_140f40080 {
    uint64_t unk00;
    Buffer_140f40080* buffer;
};

extern "C" bool PathingStreamSaveGame_DoWrite_6(Owner_140f40080* self, uint32_t value)
{
    Buffer_140f40080* buf = self->buffer;
    uint32_t newSize = buf->size + 4;
    if (newSize > buf->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buf, newSize);
    }
    uint32_t offset = buf->size;
    uint32_t* data = buf->data;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(data) + offset) = value;
    buf->size = newSize;
    return true;
}
}   // namespace f4m_140f40080

// @f4 0x140f400c0
// PathingStreamSaveGame::DoWrite   pathingstreamsaveloadgame.cpp:156
namespace f4m_140f400d0 {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t newCapacity);

struct Buffer_140f40080 {
    uint64_t unk00;
    uint32_t* data;
    uint32_t capacity;
    uint32_t size;
};

struct Owner_140f40080 {
    uint64_t unk00;
    Buffer_140f40080* buffer;
};

extern "C" bool PathingStreamSaveGame_DoWrite_7(Owner_140f40080* self, uint32_t value)
{
    Buffer_140f40080* buf = self->buffer;
    uint32_t newSize = buf->size + 4;
    if (newSize > buf->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buf, newSize);
    }
    uint32_t offset = buf->size;
    uint32_t* data = buf->data;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(data) + offset) = value;
    buf->size = newSize;
    return true;
}
}   // namespace f4m_140f400d0

// @f4 0x140f40110
// PathingStreamSaveGame::DoWrite   pathingstreamsaveloadgame.cpp:157
namespace f4m_140f40120 {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t size);

struct Buffer_140f40120 {
    uint64_t unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" bool PathingStreamSaveGame_DoWrite_8(Buffer_140f40120* self, uint64_t value)
{
    Buffer_140f40120* buf = reinterpret_cast<Buffer_140f40120*>(self->data);
    uint32_t newSize = buf->size + 8;
    if (newSize > buf->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buf, newSize);
    }
    *reinterpret_cast<uint64_t*>(buf->data + buf->size) = value;
    buf->size = newSize;
    return true;
}
}   // namespace f4m_140f40120

// @f4 0x140f40170
// PathingStreamSaveGame::DoWrite   pathingstreamsaveloadgame.cpp:158
namespace f4m_140f40180 {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t size);

struct Buffer_140f40120 {
    uint64_t unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" bool PathingStreamSaveGame_DoWrite_9(Buffer_140f40120* self, uint64_t value)
{
    Buffer_140f40120* buf = reinterpret_cast<Buffer_140f40120*>(self->data);
    uint32_t newSize = buf->size + 8;
    if (newSize > buf->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buf, newSize);
    }
    *reinterpret_cast<uint64_t*>(buf->data + buf->size) = value;
    buf->size = newSize;
    return true;
}
}   // namespace f4m_140f40180

// @f4 0x140f401d0
// PathingStreamSaveGame::DoWrite   pathingstreamsaveloadgame.cpp:159
namespace f4m_140f401e0 {
// Container: data@8, capacity-bytes@0x10, length-bytes@0x14.
struct Cont97 {
    uint64_t unk00;         // +0x00
    void* f08;              // +0x08 data
    uint32_t f10;           // +0x10 capacity (bytes)
    uint32_t f14;           // +0x14 length (bytes)
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls140f401e0 {
public:
    uint64_t unk00;         // +0x00
    Cont97* f08;            // +0x08

    bool PathingStreamSaveGame_DoWrite_10(float v);
};

extern void BGSSaveGameBuffer_ExpandBuffer(Cont97*, uint32_t);

bool Cls140f401e0::PathingStreamSaveGame_DoWrite_10(float v)
{
    Cont97* c = f08;
    uint32_t newlen = c->f14 + 4;
    if (newlen > c->f10) {
        BGSSaveGameBuffer_ExpandBuffer(c, newlen);
    }
    uint32_t off = c->f14;
    *(float*)((char*)c->f08 + off) = v;
    c->f14 = newlen;
    return true;
}
}   // namespace f4m_140f401e0

// @f4 0x140f40280
// PathingStreamSaveGame::DoWritePathingRequest   pathingstreamsaveloadgame.cpp:163
namespace f4m_140f40290 {
// The thread-local pathing object at .tls offset 0x8d8.  src: reasoned name
extern "C" { extern __declspec(thread) void* PathingStreamScrapMaps_pInstance; }

// Starts the pathing save on the thread's object.  src: traced callee
extern "C" void BSTPathingSmartPointerMap_Write(void* pObject, void* pThis, void* pArg);

// Forwards the call to the thread's pathing object.
// src: RTTI (PathingStreamSaveGame, virtual function slot 12)
void PathingStreamSaveGame_DoWritePathingRequest(void* pThis, void* pArg)
{
    void* pObject = PathingStreamScrapMaps_pInstance;
    BSTPathingSmartPointerMap_Write(pObject ? pObject : NULL, pThis, pArg);
}
}   // namespace f4m_140f40290

// @f4 0x140f402b0
// PathingStreamSaveGame::DoWritePathingSolution   pathingstreamsaveloadgame.cpp:168
namespace f4m_140f402c0 {
// src: PDB 1.10.155
// PathingStreamSaveGame::DoWritePathingSolution writes one pathing solution
// through the pathing solution map of the thread's save-game state.
// Variant: the thread-local object pointer is taken into a local first.


class BSPathingSolution;
class BSPathingStreamWrite;

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class TRefCount>
class BSTSmartPointer
{
};

template <class T, int N>
class BSTSmartPointerPathingFactoryManager
{
};

class BSScrapArrayAllocator
{
};

template <class T, class TFactory, class TAllocator>
class BSTPathingSmartPointerMap
{
public:
    bool Write(BSPathingStreamWrite& aWrite,
               const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aSolution);
};

class PathingStreamSaveGame
{
public:
    static bool DoWritePathingSolution(
        BSPathingStreamWrite& aWrite,
        const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aSolution);

    uint8_t unk_00[0x20];
    BSTPathingSmartPointerMap<BSPathingSolution,
                              BSTSmartPointerPathingFactoryManager<BSPathingSolution, 64>,
                              BSScrapArrayAllocator>
        pathingSolutionMap;
};

// The thread's save-game state; .tls starts at 0x146a8c000 (offset 0x8d8).
extern __declspec(thread) PathingStreamSaveGame* PathingStreamScrapMaps_pInstance;

bool PathingStreamSaveGame::DoWritePathingSolution(
    BSPathingStreamWrite& aWrite,
    const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aSolution)
{
    PathingStreamSaveGame* saveGame = PathingStreamScrapMaps_pInstance;
    return saveGame->pathingSolutionMap.Write(aWrite, aSolution);
}
}   // namespace f4m_140f402c0

// @f4 0x140f402f0
// PathingStreamSaveGame::DoWritePlayIdleResult   pathingstreamsaveloadgame.cpp:173
namespace f4m_140f40300 {
class BSPathingStreamWrite;
class IMovementPlayIdleResult;
struct IMovementPlayIdleResultDummyFactory;
class BSScrapArrayAllocator;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount>
class BSTSmartPointer;

template <class T, class Factory, class Allocator>
struct BSTPathingSmartPointerMap {
    bool Write(BSPathingStreamWrite& stream,
               const BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>& value);
};

typedef BSTPathingSmartPointerMap<IMovementPlayIdleResult,
                                  IMovementPlayIdleResultDummyFactory,
                                  BSScrapArrayAllocator> PlayIdleResultMap;

struct ThreadContextPrefix {
    uint64_t slot0, slot1, slot2, slot3;
    uint64_t slot4, slot5, slot6, slot7;
};

struct PlayIdleThreadContext {
    ThreadContextPrefix prefix;
    PlayIdleResultMap results;
    PlayIdleResultMap& GetMap() { return results; }
};

extern __declspec(thread) PlayIdleThreadContext* PathingStreamScrapMaps_pInstance;

// src: PDB 1.10.155 PathingStreamSaveGame::DoWritePlayIdleResult
bool PathingStreamSaveGame_DoWritePlayIdleResult(BSPathingStreamWrite* self,
                   const BSTSmartPointer<IMovementPlayIdleResult,
                                         BSTSmartPointerIntrusiveRefCount>& value) {
    return PathingStreamScrapMaps_pInstance->GetMap().Write(*self, value);
}
}   // namespace f4m_140f40300

// @f4 0x140f40fc0
// BSTPathingSmartPointerMap<BSPathingRequest,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64>,BSScrapArrayAllocator>::GetAt   bstpathingsmartpointermap.h:104
namespace f4m_140f40fd0 {
struct Cls_140f40fd0 {
    uint8_t unk00[8];
    void** data;
    uint8_t unk10[8];
    uint32_t count;
};

struct RefCounted_140f40fd0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" bool BSTPathingSmartPointerMap_GetAt(Cls_140f40fd0* self, void** key, void** out)
{
    uint32_t count = self->count;
    uint32_t idx = 0xFFFFFFFF;
    uint32_t i = 0;
    if (count != 0) {
        uint64_t off = 0;
        do {
            if (idx != 0xFFFFFFFF) {
                break;
            }
            void* item = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->data) + off);
            if (*key == item) {
                idx = i;
            }
            ++i;
            off += 0x10;
        } while (i < count);
    }
    bool found = idx != 0xFFFFFFFF;
    if (found) {
        void** arr = self->data;
        uint64_t slot = static_cast<uint64_t>(idx) * 2 + 1;
        void* newPtr = arr[slot];
        void* oldPtr = *out;
        if (newPtr != oldPtr) {
            if (newPtr != nullptr) {
                _InterlockedIncrement(&reinterpret_cast<RefCounted_140f40fd0*>(newPtr)->refCount);
            }
            *out = newPtr;
            if (oldPtr != nullptr) {
                if (_InterlockedDecrement(&reinterpret_cast<RefCounted_140f40fd0*>(oldPtr)->refCount) == 0) {
                    void** vtbl = *reinterpret_cast<void***>(oldPtr);
                    reinterpret_cast<void(*)(void*, int)>(vtbl[0])(oldPtr, 1);
                }
            }
        }
    }
    return found;
}
}   // namespace f4m_140f40fd0

// @f4 0x140f41060
// BSTPathingSmartPointerMap<BSPathingSolution,BSTSmartPointerPathingFactoryManager<BSPathingSolution,64>,BSScrapArrayAllocator>::GetAt   bstpathingsmartpointermap.h:104
namespace f4m_140f41070 {
class BSPathingSolution;

class BSTSmartPointerPathingSolution
{
public:
    BSPathingSolution* pPtr;
};

void BSTSmartPointer_op_assign(BSTSmartPointerPathingSolution* self, const BSTSmartPointerPathingSolution* other);

struct PointerTuple_140f41070
{
    BSPathingSolution* first;
    BSTSmartPointerPathingSolution second;
};

class PathingMap_140f41070
{
public:
    bool GetAt(BSPathingSolution* const& arpPtr1, BSTSmartPointerPathingSolution& aspPtr2) const;

    void* heap;                         // 0x00
    PointerTuple_140f41070* data;       // 0x08
    uint32_t capacity;                  // 0x10
    uint32_t pad14;
    uint32_t size;                      // 0x18
};

bool PathingMap_140f41070::GetAt(BSPathingSolution* const& arpPtr1, BSTSmartPointerPathingSolution& aspPtr2) const
{
    uint32_t found = 0xffffffff;
    for (uint32_t i = 0; i < size; ++i)
    {
        if (found != 0xffffffff)
            break;
        if (arpPtr1 == data[i].first)
            found = i;
    }
    bool result = found != 0xffffffff;
    if (result)
        BSTSmartPointer_op_assign(&aspPtr2, &data[found].second);
    return result;
}
}   // namespace f4m_140f41070

// @f4 0x140f410d0
// BSTPathingSmartPointerMap<IMovementPlayIdleResult,IMovementPlayIdleResultDummyFactory,BSScrapArrayAllocator>::GetAt   bstpathingsmartpointermap.h:104
namespace f4m_140f410e0 {
struct RefCounted
{
    virtual ~RefCounted();
    virtual void ReservedReferenceOperation();
    virtual uint32_t AddReference();
    virtual uint32_t RemoveReference();
};

struct Reference
{
    RefCounted* object;

    void Assign(RefCounted* replacement)
    {
        RefCounted* previous = object;
        if (replacement != previous)
        {
            if (replacement)
                replacement->AddReference();
            object = replacement;
            if (previous && !previous->RemoveReference())
                delete previous;
        }
    }
};

struct Entry
{
    const void* key;
    Reference value;
};

struct EntryArray
{
    void* allocator;
    Entry* entries;
    size_t capacity;
    uint32_t count;

    bool Find(const void* const& key, uint32_t& index) const
    {
        const uint32_t length = count;
        index = static_cast<uint32_t>(-1);
        uint32_t current = 0;
        if (length)
        {
            do
            {
                if (index != static_cast<uint32_t>(-1))
                    break;
                if (key == entries[current].key)
                    index = current;
                ++current;
            } while (current < length);
        }
        return index != static_cast<uint32_t>(-1);
    }
};

bool BSTPathingSmartPointerMap_GetAt_2(const EntryArray* array, const void* const& key, Reference& result)
{
    uint32_t index;
    const bool found = array->Find(key, index);
    if (found)
        result.Assign(array->entries[index].value.object);
    return found;
}
}   // namespace f4m_140f410e0

// @f4 0x140f41b30
// BSTPathingSmartPointerMap<BSPathingRequest,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64>,BSScrapArrayAllocator>::SetAt   bstpathingsmartpointermap.h:118
namespace f4m_140f41b40 {
extern "C" void BSTArray_Add_2(void* self, void* key, void* value);

// A reference-counted object.  src: reasoned name
struct RefObject
{
    void (**m_pVtable)(void* self, int flags);  // 0x00
    long m_uRefCount;                           // 0x08
};

// A pointer that keeps its object alive.  src: reasoned name
struct RefPtr
{
    RefObject* m_pObject;

    RefPtr(const RefPtr& rhs) : m_pObject(rhs.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uRefCount);
    }

    RefPtr& operator=(const RefPtr& rhs)
    {
        RefObject* p = rhs.m_pObject;
        RefObject* old = m_pObject;
        if (p == old)
            return *this;
        if (p)
            _InterlockedIncrement(&p->m_uRefCount);
        m_pObject = p;
        if (old && _InterlockedDecrement(&old->m_uRefCount) == 0)
        {
            void (**vt)(void*, int) = old->m_pVtable;
            vt[0](old, 1);
        }
        return *this;
    }
};

// One key/value entry.  src: reasoned name
struct Element
{
    RefObject* m_pKey;  // 0x00
    RefPtr m_pValue;    // 0x08
};

// src: reasoned name — a keyed array.
struct Map
{
    uint8_t m_auGap00[8];
    Element* m_pData;      // 0x08
    uint32_t m_uCapacity;  // 0x10
    uint8_t m_auGap14[4];
    uint32_t m_uSize;      // 0x18
};

// src: reasoned name — sets the value for a key, appending when absent.
void BSTPathingSmartPointerMap_SetAt(Map* self, RefObject** key, RefPtr* value)
{
    uint32_t found = (uint32_t)-1;
    for (uint32_t i = 0; i < self->m_uSize && found == (uint32_t)-1; ++i)
    {
        if (*key == self->m_pData[i].m_pKey)
            found = i;
    }

    if (found != (uint32_t)-1)
    {
        self->m_pData[found].m_pValue = *value;
    }
    else
    {
        RefPtr temp = *value;
        BSTArray_Add_2(self, *key, &temp);
    }
}
}   // namespace f4m_140f41b40

// @f4 0x140f41be0
// BSTPathingSmartPointerMap<BSPathingSolution,BSTSmartPointerPathingFactoryManager<BSPathingSolution,64>,BSScrapArrayAllocator>::SetAt   bstpathingsmartpointermap.h:118
namespace f4m_140f41bf0 {
struct RefObject_140f41bf0 {
    long refCount;
};

struct Entry_140f41bf0 {
    uint64_t key;
    RefObject_140f41bf0* value;
};

struct Container_140f41bf0 {
    uint64_t unk00;
    Entry_140f41bf0* entries;
    uint64_t unk10;
    uint32_t count;
};

extern "C" void BSTSmartPointer_op_assign(RefObject_140f41bf0** slot, RefObject_140f41bf0** value);
extern "C" void BSTArray_Add_3(Container_140f41bf0* container, uint64_t key, RefObject_140f41bf0** value);

// src: PC_PDB_2019 0x140f41bf0
void BSTPathingSmartPointerMap_SetAt_2(Container_140f41bf0* container, uint64_t* key, RefObject_140f41bf0** value)
{
    uint32_t count = container->count;
    uint32_t found = UINT32_MAX;
    uint32_t index = 0;
    while (index < count) {
        if (found != UINT32_MAX)
            break;
        uint64_t currentKey = container->entries[index].key;
        if (*key == currentKey)
            found = index;
        ++index;
    }
    if (found == UINT32_MAX) {
        RefObject_140f41bf0* object = *value;
        if (object)
            _InterlockedIncrement(&object->refCount);
        BSTArray_Add_3(container, *key, &object);
        return;
    }
    return BSTSmartPointer_op_assign(&container->entries[found].value, value);
}
}   // namespace f4m_140f41bf0

// @f4 0x140f41c70
// BSTPathingSmartPointerMap<IMovementPlayIdleResult,IMovementPlayIdleResultDummyFactory,BSScrapArrayAllocator>::SetAt   bstpathingsmartpointermap.h:118
namespace f4m_140f41c80 {
struct RefCountedValue
{
    virtual ~RefCountedValue() throw();
    virtual void Dispose() throw();
    virtual void AddRef() throw();
    virtual uint32_t Release() throw();
};

struct ValuePointer
{
    RefCountedValue* object;

    ValuePointer(const ValuePointer& other) throw() : object(other.object)
    {
        if (object)
            object->AddRef();
    }

    ~ValuePointer() throw();

    void Assign(RefCountedValue* replacement) throw()
    {
        RefCountedValue* previous = object;
        if (replacement != previous)
        {
            if (replacement)
                replacement->AddRef();
            object = replacement;
            if (previous && previous->Release() == 0)
                delete previous;
        }
    }
};

struct Entry
{
    const void* key;
    ValuePointer value;
};

struct ValueTable
{
    void* scratchHeap;
    Entry* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    uint32_t Find(const void* const& key) const
    {
        uint32_t position = UINT32_MAX;
        const uint32_t length = count;
        for (uint32_t index = 0; index < length; ++index)
        {
            if (position != UINT32_MAX)
                break;
            if (key == entries[index].key)
                position = index;
        }
        return position;
    }

    uint32_t BSTArray_Add(const void* key, ValuePointer value);
    void BSTPathingSmartPointerMap_SetAt_3(const void* const& key, const ValuePointer& value);
};

void ValueTable::BSTPathingSmartPointerMap_SetAt_3(const void* const& key, const ValuePointer& value)
{
    const uint32_t position = Find(key);
    if (position != UINT32_MAX)
        entries[position].value.Assign(value.object);
    else
        BSTArray_Add(key, value);
}
}   // namespace f4m_140f41c80

// @f4 0x142ab0110
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ab0120 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ab0120

// @f4 0x142ab0130
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ab0140 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ab0140

// @f4 0x142ab0150
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ab0160 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ab0160

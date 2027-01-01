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

// @f4 0x140f3fa10
// PathingStreamLoadGame::PathingStreamLoadGame   pathingstreamsaveloadgame.cpp:38
namespace f4m_140f3fa20 {
struct Obj {
    void* m_vt;
    void* m_arg;
};

extern "C" char DAT_142d48de8;
Obj* PathingStreamLoadGame_ctor(Obj* self, void* v) { self->m_arg = v; self->m_vt = &DAT_142d48de8; return self; }
}   // namespace f4m_140f3fa20

// @f4 0x140f3fa30
// PathingStreamLoadGame::~PathingStreamLoadGame   pathingstreamsaveloadgame.cpp:43
namespace f4m_140f3fa40 {
// src: RTTI
class BSPathingStreamRead
{
public:
    BSPathingStreamRead() {}
    virtual ~BSPathingStreamRead();

    void PathingStreamLoadGame_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void BSPathingStreamRead::PathingStreamLoadGame_dtor()
{
    this->BSPathingStreamRead::BSPathingStreamRead();
}
}   // namespace f4m_140f3fa40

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

// @f4 0x140f3fad0
// PathingStreamLoadGame::GetStaticDataVersionNumber   pathingstreamsaveloadgame.cpp:101
namespace f4m_140f3fae0 {
class PathingStreamLoadGame;

int PathingStreamLoadGame_GetStaticDataVersionNumber(const PathingStreamLoadGame*)
{
    return 0;
}
}   // namespace f4m_140f3fae0

// @f4 0x140f3fae0
// PathingStreamLoadGame::GetDynamicDataVersionNumber   pathingstreamsaveloadgame.cpp:110
namespace f4m_140f3faf0 {
class FUN_140f3faf0_Check
{
public:
    virtual void Unk00();
    virtual bool Passes(); // 0x08
};

// Reasoned: the check at 0x08, as 0 or 1.
struct FUN_140f3faf0_Owner
{
    uint32_t PathingStreamLoadGame_GetDynamicDataVersionNumber();

    uint64_t              unk00;
    FUN_140f3faf0_Check* check; // 0x08
};

uint32_t FUN_140f3faf0_Owner::PathingStreamLoadGame_GetDynamicDataVersionNumber()
{
    return check->Passes();
}
}   // namespace f4m_140f3faf0

// @f4 0x140f3fb00
// PathingStreamLoadGame::DoRead   pathingstreamsaveloadgame.cpp:68
namespace f4m_140f3fb10 {
// Read from the save file: buffer, element size, element count.
void BGSLoadGameBuffer_LoadDataEndian(void* loadGame, void* buffer, uint32_t size, uint32_t count);

// Stand-in for PathingStreamLoadGame.
struct PathingStreamLoadGame140f3fb10 {
    void* vftable;   // 00
    void* loadGame;  // 08

    bool PathingStreamLoadGame_DoRead(void* buffer);
};

// src: RTTI - PathingStreamLoadGame, virtual function slot 10: read one byte from the save.
bool PathingStreamLoadGame140f3fb10::PathingStreamLoadGame_DoRead(void* buffer)
{
    BGSLoadGameBuffer_LoadDataEndian(loadGame, buffer, 1, 1);
    return true;
}
}   // namespace f4m_140f3fb10

// @f4 0x140f3fb30
// PathingStreamLoadGame::DoRead   pathingstreamsaveloadgame.cpp:69
namespace f4m_140f3fb40 {
// Read from the save file: buffer, element size, element count.
void BGSLoadGameBuffer_LoadDataEndian(void* loadGame, void* buffer, uint32_t size, uint32_t count);

// Stand-in for PathingStreamLoadGame.
struct PathingStreamLoadGame140f3fb40 {
    void* vftable;   // 00
    void* loadGame;  // 08

    bool PathingStreamLoadGame_DoRead_2(void* buffer);
};

// src: RTTI - PathingStreamLoadGame, virtual function slot 10: read one byte from the save.
bool PathingStreamLoadGame140f3fb40::PathingStreamLoadGame_DoRead_2(void* buffer)
{
    BGSLoadGameBuffer_LoadDataEndian(loadGame, buffer, 1, 1);
    return true;
}
}   // namespace f4m_140f3fb40

// @f4 0x140f3fb60
// PathingStreamLoadGame::DoRead   pathingstreamsaveloadgame.cpp:70
namespace f4m_140f3fb70 {
// Read from the save file: buffer, element size, element count.
void BGSLoadGameBuffer_LoadDataEndian(void* loadGame, void* buffer, uint32_t size, uint32_t count);

// Stand-in for PathingStreamLoadGame.
struct PathingStreamLoadGame140f3fb70 {
    void* vftable;   // 00
    void* loadGame;  // 08

    bool PathingStreamLoadGame_DoRead_3(void* buffer);
};

// src: RTTI - PathingStreamLoadGame, virtual function slot 10: read one byte from the save.
bool PathingStreamLoadGame140f3fb70::PathingStreamLoadGame_DoRead_3(void* buffer)
{
    BGSLoadGameBuffer_LoadDataEndian(loadGame, buffer, 1, 1);
    return true;
}
}   // namespace f4m_140f3fb70

// @f4 0x140f3fb90
// PathingStreamLoadGame::DoRead   pathingstreamsaveloadgame.cpp:71
namespace f4m_140f3fba0 {
extern void BGSLoadGameBuffer_LoadDataEndian(void*, void*, uint32_t, uint32_t);

// src: REASONED reads the fixed-width record from the bound stream and reports success.
bool Read2BytesFromBoundStream(void* const* stream, void* destination) {
    BGSLoadGameBuffer_LoadDataEndian(stream[1], destination, 2, 2);
    return true;
}
}   // namespace f4m_140f3fba0

// @f4 0x140f3fbc0
// PathingStreamLoadGame::DoRead   pathingstreamsaveloadgame.cpp:72
namespace f4m_140f3fbd0 {
extern void BGSLoadGameBuffer_LoadDataEndian(void*, void*, uint32_t, uint32_t);

// src: REASONED reads the fixed-width record from the bound stream and reports success.
bool Read2BytesFromBoundStream_140f3fbd0(void* const* stream, void* destination) {
    BGSLoadGameBuffer_LoadDataEndian(stream[1], destination, 2, 2);
    return true;
}
}   // namespace f4m_140f3fbd0

// @f4 0x140f3fbf0
// PathingStreamLoadGame::DoRead   pathingstreamsaveloadgame.cpp:73
namespace f4m_140f3fc00 {
extern void BGSLoadGameBuffer_LoadDataEndian(void*, void*, uint32_t, uint32_t);

// src: REASONED reads the fixed-width record from the bound stream and reports success.
bool Read4BytesFromBoundStream(void* const* stream, void* destination) {
    BGSLoadGameBuffer_LoadDataEndian(stream[1], destination, 4, 4);
    return true;
}
}   // namespace f4m_140f3fc00

// @f4 0x140f3fc20
// PathingStreamLoadGame::DoRead   pathingstreamsaveloadgame.cpp:74
namespace f4m_140f3fc30 {
extern void BGSLoadGameBuffer_LoadDataEndian(void*, void*, uint32_t, uint32_t);

// src: REASONED reads the fixed-width record from the bound stream and reports success.
bool Read4BytesFromBoundStream_140f3fc30(void* const* stream, void* destination) {
    BGSLoadGameBuffer_LoadDataEndian(stream[1], destination, 4, 4);
    return true;
}
}   // namespace f4m_140f3fc30

// @f4 0x140f3fc50
// PathingStreamLoadGame::DoRead   pathingstreamsaveloadgame.cpp:75
namespace f4m_140f3fc60 {
extern void BGSLoadGameBuffer_LoadDataEndian(void*, void*, uint32_t, uint32_t);

// src: REASONED reads the fixed-width record from the bound stream and reports success.
bool Read8BytesFromBoundStream(void* const* stream, void* destination) {
    BGSLoadGameBuffer_LoadDataEndian(stream[1], destination, 8, 8);
    return true;
}
}   // namespace f4m_140f3fc60

// @f4 0x140f3fc80
// PathingStreamLoadGame::DoRead   pathingstreamsaveloadgame.cpp:76
namespace f4m_140f3fc90 {
extern void BGSLoadGameBuffer_LoadDataEndian(void*, void*, uint32_t, uint32_t);

// src: REASONED reads the fixed-width record from the bound stream and reports success.
bool Read8BytesFromBoundStream_140f3fc90(void* const* stream, void* destination) {
    BGSLoadGameBuffer_LoadDataEndian(stream[1], destination, 8, 8);
    return true;
}
}   // namespace f4m_140f3fc90

// @f4 0x140f3fcb0
// PathingStreamLoadGame::DoRead   pathingstreamsaveloadgame.cpp:77
namespace f4m_140f3fcc0 {
extern void BGSLoadGameBuffer_LoadDataEndian(void*, void*, uint32_t, uint32_t);

// src: REASONED reads the fixed-width record from the bound stream and reports success.
bool Read4BytesFromBoundStream_140f3fcc0(void* const* stream, void* destination) {
    BGSLoadGameBuffer_LoadDataEndian(stream[1], destination, 4, 4);
    return true;
}
}   // namespace f4m_140f3fcc0

// @f4 0x140f3fce0
// PathingStreamLoadGame::DoReadNumericID   pathingstreamsaveloadgame.cpp:78
namespace f4m_140f3fcf0 {
// PathingStreamLoadGame_DoReadNumericID: 20 bytes.
// Forwarder on PathingStreamLoadGame (src: RTTI): passes the pointer stored
// at offset 8 of the object on to the callee. Always returns true.
// Only that pointer field is modelled; the shared headers do not define
// the class yet.

struct PathingStreamLoadGameTarget;

struct PathingStreamLoadGame
{
    void* vtable;
    PathingStreamLoadGameTarget* linked;
};

void BGSLoadGameBuffer_LoadFormID(PathingStreamLoadGameTarget* object);

bool PathingStreamLoadGame_DoReadNumericID(PathingStreamLoadGame* object)
{
    BGSLoadGameBuffer_LoadFormID(object->linked);
    return true;
}
}   // namespace f4m_140f3fcf0

// @f4 0x140f3fd00
// PathingStreamLoadGame::DoReadNumericID   pathingstreamsaveloadgame.cpp:79
namespace f4m_140f3fd10 {
uint64_t BGSLoadGameBuffer_LoadFormID(uint64_t);

uint8_t PathingStreamLoadGame_DoReadNumericID_2(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t callResult1 = BGSLoadGameBuffer_LoadFormID(value1);
    *reinterpret_cast<uint8_t*>(arg3) = static_cast<uint8_t>(callResult1);
    return 1;
}
}   // namespace f4m_140f3fd10

// @f4 0x140f3fd30
// PathingStreamLoadGame::DoRead   pathingstreamsaveloadgame.cpp:80
namespace f4m_140f3fd40 {
// PathingStreamLoadGame_DoRead_4: 20 bytes.
// Forwarder on PathingStreamLoadGame (src: RTTI): passes the pointer stored
// at offset 8 of the object on to the callee. Always returns true.
// Only that pointer field is modelled; the shared headers do not define
// the class yet.

struct PathingStreamLoadGameTarget;

struct PathingStreamLoadGame
{
    void* vtable;
    PathingStreamLoadGameTarget* linked;
};

void BGSLoadGameBuffer_LoadStringA(PathingStreamLoadGameTarget* object);

bool PathingStreamLoadGame_DoRead_4(PathingStreamLoadGame* object)
{
    BGSLoadGameBuffer_LoadStringA(object->linked);
    return true;
}
}   // namespace f4m_140f3fd40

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

// @f4 0x140f3fe00
// PathingStreamSaveGame::PathingStreamSaveGame   pathingstreamsaveloadgame.cpp:121
namespace f4m_140f3fe10 {
struct Obj {
    void* m_vt;
    void* m_arg;
};

extern "C" char DAT_142d48e98;
Obj* PathingStreamSaveGame_ctor(Obj* self, void* v) { self->m_arg = v; self->m_vt = &DAT_142d48e98; return self; }
}   // namespace f4m_140f3fe10

// @f4 0x140f3fe20
// PathingStreamSaveGame::~PathingStreamSaveGame   pathingstreamsaveloadgame.cpp:126
namespace f4m_140f3fe30 {
// src: RTTI
class BSPathingStreamWrite
{
public:
    BSPathingStreamWrite() {}
    virtual ~BSPathingStreamWrite();

    void PathingStreamSaveGame_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void BSPathingStreamWrite::PathingStreamSaveGame_dtor()
{
    this->BSPathingStreamWrite::BSPathingStreamWrite();
}
}   // namespace f4m_140f3fe30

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

// @f4 0x140f40230
// PathingStreamSaveGame::DoWriteNumericID   pathingstreamsaveloadgame.cpp:160
namespace f4m_140f40240 {
void BGSSaveGameBuffer_SaveFormID(char*, void*, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint8_t PathingStreamSaveGame_DoWriteNumericID(char* p0, void* p1)
{
    char* v1 = *reinterpret_cast<char**>((p0 + 0x8));
    BGSSaveGameBuffer_SaveFormID(v1, p1, 0);
    return 1;
}
}   // namespace f4m_140f40240

// @f4 0x140f40250
// PathingStreamSaveGame::DoWrite   pathingstreamsaveloadgame.cpp:161
namespace f4m_140f40260 {
uint64_t BSFixedString_QString(uint64_t);
uint64_t BGSSaveGameBuffer_SaveString(uint64_t, uint64_t, uint32_t);

uint8_t PathingStreamSaveGame_DoWrite_11(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = BSFixedString_QString(arg2);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    BGSSaveGameBuffer_SaveString(value2, callResult1, 0);
    return 1;
}
}   // namespace f4m_140f40260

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

// @f4 0x140f40320
// BSTSmartPointer<IMovementPlayIdleResult,BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer<IMovementPlayIdleResult,BSTSmartPointerIntrusiveRefCount><IMovementPlayIdleResult>   bstsmartpointer.h:152
namespace f4m_140f40330 {
class VirtualRefCounted
{
public:
    virtual ~VirtualRefCounted();
    virtual void Unknown08();
    virtual void IncRef();
};

class VirtualRefPointer
{
public:
    VirtualRefCounted* ptr;

    VirtualRefPointer(const VirtualRefPointer& other);
};

// src: reasoned name (copy constructor of a smart pointer whose object counts references through virtuals)
VirtualRefPointer::VirtualRefPointer(const VirtualRefPointer& other)
{
    ptr = other.ptr;
    if (other.ptr)
        other.ptr->IncRef();
}
}   // namespace f4m_140f40330

// @f4 0x140f40540
// BSTArray<BSTTuple<IMovementPlayIdleResult *,BSTSmartPointer<IMovementPlayIdleResult,BSTSmartPointerIntrusiveRefCount> >,BSScrapArrayAllocator>::Add<IMovementPlayIdleResult *,BSTSmartPointer<IMovementP   bstarray.inl:641
namespace f4m_140f40550 {
// addr: 0x140f40550
// src: reasoned name, PC_PDB_2019 0x140f40550

class BSScrapArrayAllocator;

class IMovementPlayIdleResult_140f40550
{
public:
    virtual void Destroy(uint32_t flags);
    virtual void slot1();
    virtual void IncRef();
    virtual int DecRef();
};

struct IdleResultPtr_140f40550
{
    IMovementPlayIdleResult_140f40550* pPtr;
};

struct IdleResultTuple_140f40550
{
    IMovementPlayIdleResult_140f40550* first;
    IMovementPlayIdleResult_140f40550* second;
};

struct IdleResultArray_140f40550
{
    void* heap;                         // 0x00
    IdleResultTuple_140f40550* data;    // 0x08
    uint32_t capacity;                  // 0x10
    uint32_t pad14;
    BSTArrayBase base;                  // 0x18
};

// BSTArray Add of a pointer key and an intrusive smart pointer passed by value
uint32_t BSTArray_Add(IdleResultArray_140f40550* array, IMovementPlayIdleResult_140f40550* aP0, IdleResultPtr_140f40550* aP1)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(
        reinterpret_cast<BSScrapArrayAllocator*>(array));
    uint32_t index = array->base.AddUninitialized(functor, array->capacity, sizeof(IdleResultTuple_140f40550));
    if (index != 0xffffffff)
    {
        IMovementPlayIdleResult_140f40550* tmp = aP1->pPtr;
        if (tmp)
            tmp->IncRef();
        IdleResultTuple_140f40550 temp;
        temp.first = aP0;
        temp.second = tmp;
        IdleResultTuple_140f40550* slot = array->data + index;
        if (slot)
        {
            *slot = temp;
            if (tmp)
                tmp->IncRef();
        }
        if (tmp && tmp->DecRef() == 0)
            tmp->Destroy(1);
    }
    IMovementPlayIdleResult_140f40550* p = aP1->pPtr;
    if (p && p->DecRef() == 0)
        p->Destroy(1);
    return index;
}
}   // namespace f4m_140f40550

// @f4 0x140f40680
// BSTArray<BSTTuple<BSPathingSolution *,BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount> >,BSScrapArrayAllocator>::ConstructItems<BSPathingSolution *,BSTSmartPointer<BSPathingSolution   bstarray.inl:1366
namespace f4m_140f40690 {
extern "C" void BSPathingSolution_dtor(void* object);
extern "C" void MemoryManager_UpdateInitState(void* manager, void* state);
extern "C" void MemoryManager_Deallocate(void* manager, void* object, bool unk);

extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];

// A reference-counted object.  src: reasoned name
struct RefObject
{
    volatile long m_uRefCount;  // 0x00
};

// A smart pointer to a reference-counted object.  src: reasoned name
struct SmartPointer
{
    RefObject* m_pObject;  // 0x00

    SmartPointer(const SmartPointer& other) : m_pObject(other.m_pObject)
    {
        if (other.m_pObject)
            _InterlockedIncrement(&other.m_pObject->m_uRefCount);
    }

    ~SmartPointer()
    {
        RefObject* object = m_pObject;
        if (object)
        {
            if (_InterlockedDecrement(&object->m_uRefCount) == 0)
            {
                BSPathingSolution_dtor(object);
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(DAT_1438cc980, object, false);
            }
        }
    }
};

// One array element.  src: reasoned name
struct Element
{
    void* m_pValue;         // 0x00
    SmartPointer m_kPointer; // 0x08

    Element(void* value, const SmartPointer& pointer)
        : m_pValue(value), m_kPointer(pointer)
    {
    }
};

// The array object.  src: reasoned name
struct ElementArray
{
    uint8_t m_auGap00[8];
    Element* m_pData;  // 0x08
};

// src: reasoned name — fills the array with element copies.
void BSTArray_ConstructItems(ElementArray* self, uint32_t index, uint32_t count,
                   void* value, SmartPointer pointer)
{
    Element* element = &self->m_pData[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        new (element) Element(value, pointer);
        ++element;
    }
}
}   // namespace f4m_140f40690

// @f4 0x140f40880
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingSolution> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsi   bstscattertable.h:342
namespace f4m_140f40890 {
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
}   // namespace f4m_140f40890

// @f4 0x140f408f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingSolution> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsign   bstscattertable.h:962
namespace f4m_140f40900 {
typedef void (*VisitFn)(void* key, void* val);

void BSTScatterTableBase_KillTable(void* self, VisitFn fn, bool resetCount)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* entries = *reinterpret_cast<uint8_t**>(base + 0x618);
    if (entries != nullptr) {
        uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
        while (cap != 0) {
            --cap;
            if (*reinterpret_cast<void**>(entries + 0x10) != nullptr) {
                fn(entries, entries + 0x8);
                *reinterpret_cast<void**>(entries + 0x10) = nullptr;
            }
            entries += 0x18;
        }
        if (resetCount) {
            *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
            *reinterpret_cast<void**>(base + 0x618) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
    }
    uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
    *reinterpret_cast<uint32_t*>(base + 0x8) = cap;
    *reinterpret_cast<uint32_t*>(base + 0xc) = cap;
}
}   // namespace f4m_140f40900

// @f4 0x140f40a50
// BSTSmartPointer<IMovementPlayIdleResult,BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer<IMovementPlayIdleResult,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:126
namespace f4m_140f40a60 {
class VirtualRefCounted
{
public:
    virtual ~VirtualRefCounted();
    virtual void Unknown08();
    virtual void IncRef();
};

class VirtualRefPointer_140f40a60
{
public:
    VirtualRefCounted* ptr;

    VirtualRefPointer_140f40a60(const VirtualRefPointer_140f40a60& other);
};

// src: reasoned name (copy constructor of a smart pointer whose object counts references through virtuals)
VirtualRefPointer_140f40a60::VirtualRefPointer_140f40a60(const VirtualRefPointer_140f40a60& other)
{
    ptr = other.ptr;
    if (other.ptr)
        other.ptr->IncRef();
}
}   // namespace f4m_140f40a60

// @f4 0x140f40af0
// BSTTuple<IMovementPlayIdleResult *,BSTSmartPointer<IMovementPlayIdleResult,BSTSmartPointerIntrusiveRefCount> >::BSTTuple<IMovementPlayIdleResult *,BSTSmartPointer<IMovementPlayIdleResult,BSTSmartPoint   bsttuple.h:30
namespace f4m_140f40b00 {
class DispatchInterface140f40b00_21 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t BSTTuple_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value1;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg3);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value3;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg3);
    if (value5 == 0) {
        return arg1;
    }
    reinterpret_cast<DispatchInterface140f40b00_21*>(value5)->Invoke();
    return arg1;
}
}   // namespace f4m_140f40b00

// @f4 0x140f40bb0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingSolution> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsign   bstscattertable.h:1024
namespace f4m_140f40bc0 {
void BSTScatterTableKernel_NoOpFunctor(char* entry, void** value);

// Destroys every occupied entry and resets the hash map to empty.
void BSTScatterTableBase_dtor(char* map)
{
    char* entry = *(char**)(map + 0x618);
    if (entry)
    {
        unsigned int count = *(unsigned int*)(map + 4);
        while (count)
        {
            --count;
            if (*(void**)(entry + 0x10))
            {
                BSTScatterTableKernel_NoOpFunctor(entry, (void**)(entry + 8));
                *(void**)(entry + 0x10) = 0;
            }
            entry += 0x18;
        }
        *(unsigned int*)(map + 4) = 0;
        *(unsigned int*)(map + 8) = 0;
        *(char**)(map + 0x618) = 0;
        *(unsigned int*)(map + 0xc) = 0;
    }
    else
    {
        *(unsigned int*)(map + 4) = 0;
        *(unsigned int*)(map + 8) = 0;
        *(unsigned int*)(map + 0xc) = 0;
    }
}
}   // namespace f4m_140f40bc0

// @f4 0x140f40c90
// BSTSmartPointer<IMovementPlayIdleResult,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_140f40ca0 {
class IMovementPlayIdleResult {
public:
    virtual ~IMovementPlayIdleResult();
    virtual void GetResult() = 0;
    virtual unsigned IncRef() = 0;
    virtual unsigned DecRef() = 0;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount>
class BSTSmartPointer {
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs);
    T* pPtr;
};

typedef BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount> IdleResultPtr;

// src: PC_PDB_2019 0x140f40ca0
template <>
const IdleResultPtr& IdleResultPtr::operator=(const IdleResultPtr& aRhs) {
    IMovementPlayIdleResult* next = aRhs.pPtr;
    if (next != pPtr) {
        IMovementPlayIdleResult* previous = pPtr;
        if (next)
            next->IncRef();
        pPtr = next;
        if (previous && previous->DecRef() == 0)
            delete previous;
    }
    return *this;
}
}   // namespace f4m_140f40ca0

// @f4 0x140f40d80
// BSTScatterTableEntry<unsigned int,IBSTCreator<BSPathingSolution> const *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140f40d90 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_destructor(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140f40d90

// @f4 0x140f40dd0
// PathingStreamLoadGame::`scalar deleting destructor'
namespace f4m_140f40de0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSPathingStreamRead, vtable slot 0 is its scalar deleting destructor)
class BSPathingStreamRead
{
public:
	virtual ~BSPathingStreamRead() {}

	void* PathingStreamLoadGame_scalar_deleting_destructor(unsigned int flags);
};

void* BSPathingStreamRead::PathingStreamLoadGame_scalar_deleting_destructor(unsigned int flags)
{
	this->BSPathingStreamRead::~BSPathingStreamRead();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140f40de0

// @f4 0x140f40e20
// PathingStreamSaveGame::`scalar deleting destructor'
namespace f4m_140f40e30 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSPathingStreamWrite, vtable slot 0 is its scalar deleting destructor)
class BSPathingStreamWrite
{
public:
	virtual ~BSPathingStreamWrite() {}

	void* PathingStreamSaveGame_scalar_deleting_destructor(unsigned int flags);
};

void* BSPathingStreamWrite::PathingStreamSaveGame_scalar_deleting_destructor(unsigned int flags)
{
	this->BSPathingStreamWrite::~BSPathingStreamWrite();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140f40e30

// @f4 0x140f40e70
// BSTSmartPointerIntrusiveRefCount<IMovementPlayIdleResult>::Acquire   bstsmartpointer.h:416
namespace f4m_140f40e80 {
struct Self_142518ff0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Notify();
};

// Calls the object's third virtual function when the object is not null; returns the object.
Self_142518ff0* BSTSmartPointerIntrusiveRefCount_Acquire(Self_142518ff0* object)
{
    if (object) {
        object->Notify();
    }
    return object;
}
}   // namespace f4m_140f40e80

// @f4 0x140f40e90
// BSTArray<BSTTuple<BSPathingRequest *,BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount> >,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140f40ea0 {
struct BSTTupleBSPathingRequestBSTSmartPointerBSPathingRequestBSTSmartPointerIntrusiveRefCount;  // BSTTuple<BSPathingRequest*,BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>>
class ScrapHeap;

// BSTArray<BSTTuple<BSPathingRequest*,BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>>, BSScrapArrayAllocator>
struct BSTTupleBSPathingRequestBSTSmartPointerBSPathingRequestBSTSmartPointerIntrusiveRefCountArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBSPathingRequestBSTSmartPointerBSPathingRequestBSTSmartPointerIntrusiveRefCountArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<BSPathingRequest*,BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>>) */);
}
}   // namespace f4m_140f40ea0

// @f4 0x140f40ed0
// BSTArray<BSTTuple<BSPathingSolution *,BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount> >,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140f40ee0 {
struct BSTTupleBSPathingSolutionBSTSmartPointerBSPathingSolutionBSTSmartPointerIntrusiveRefCount;  // BSTTuple<BSPathingSolution*,BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount>>
class ScrapHeap;

// BSTArray<BSTTuple<BSPathingSolution*,BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount>>, BSScrapArrayAllocator>
struct BSTTupleBSPathingSolutionBSTSmartPointerBSPathingSolutionBSTSmartPointerIntrusiveRefCountArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBSPathingSolutionBSTSmartPointerBSPathingSolutionBSTSmartPointerIntrusiveRefCountArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<BSPathingSolution*,BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount>>) */);
}
}   // namespace f4m_140f40ee0

// @f4 0x140f40f10
// BSTArray<BSTTuple<IMovementPlayIdleResult *,BSTSmartPointer<IMovementPlayIdleResult,BSTSmartPointerIntrusiveRefCount> >,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140f40f20 {
struct BSTTupleIMovementPlayIdleResultBSTSmartPointerIMovementPlayIdleResultBSTSmartPointerIntrusiveRefCount;  // BSTTuple<IMovementPlayIdleResult*,BSTSmartPointer<IMovementPlayIdleResult,BSTSmartPointerIntrusiveRefCount>>
class ScrapHeap;

// BSTArray<BSTTuple<IMovementPlayIdleResult*,BSTSmartPointer<IMovementPlayIdleResult,BSTSmartPointerIntrusiveRefCount>>, BSScrapArrayAllocator>
struct BSTTupleIMovementPlayIdleResultBSTSmartPointerIMovementPlayIdleResultBSTSmartPointerIntrusiveRefCountArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleIMovementPlayIdleResultBSTSmartPointerIMovementPlayIdleResultBSTSmartPointerIntrusiveRefCountArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<IMovementPlayIdleResult*,BSTSmartPointer<IMovementPlayIdleResult,BSTSmartPointerIntrusiveRefCount>>) */);
}
}   // namespace f4m_140f40f20

// @f4 0x140f40f50
// BSTCreateFactoryManager<unsigned int,BSPathingSolution,64>::Create   bstcreatefactory.h:79
namespace f4m_140f40f60 {
class BSFixedString;
class FactoryManager_140f40f60;

class FactoryCreator_140f40f60
{
public:
    virtual ~FactoryCreator_140f40f60();
    virtual void* Create();
};

FactoryManager_140f40f60* BSTSingletonImplicit_QInstance();
FactoryCreator_140f40f60* BSTFactoryManager_GetFactory(FactoryManager_140f40f60* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName_140f40f60(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator_140f40f60* creator = BSTFactoryManager_GetFactory(BSTSingletonImplicit_QInstance(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace f4m_140f40f60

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

// @f4 0x140f411a0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingSolution> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsi   bstscattertable.h:301
namespace f4m_140f411b0 {
// One entry of the hash map: key, value, chain link.
struct Entry140f411b0 {
    uint32_t key;            // 00
    void* value;             // 08
    Entry140f411b0* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable140f411b0 {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry140f411b0* sentinel;   // 10 (end of chain)

    Entry140f411b0* BSTScatterTableKernel_GetAt_2(Entry140f411b0* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry140f411b0* ScatterTable140f411b0::BSTScatterTableKernel_GetAt_2(Entry140f411b0* entries, uint32_t hash, const uint32_t& key)
{
    Entry140f411b0* result = NULL;
    if (entries != NULL)
    {
        Entry140f411b0* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_140f411b0

// @f4 0x140f41200
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingSolution> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsign   bstscattertable.h:1133
namespace f4m_140f41210 {
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl(const void* table, const uint32_t* key, uint64_t* outValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x618);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + static_cast<size_t>(hash & (capacity - 1)) * 0x18;
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x10) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x10);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint64_t*>(found + 0x8);
    }
    return ok;
}
}   // namespace f4m_140f41210

// @f4 0x140f412a0
// BSTFactoryManager<unsigned int,IBSTCreator<BSPathingSolution>,64,BSTSingletonImplicit>::GetFactory   bstfactory.h:124
namespace f4m_140f412b0 {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct ScatterEntry_140f412b0 { uint32_t key; void* value; ScatterEntry_140f412b0* next; };

struct ScatterTable_140f412b0 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140f412b0* sentinel;
    uint8_t pad18[0x600];
    ScatterEntry_140f412b0* entries;

    __forceinline ScatterEntry_140f412b0* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        ScatterEntry_140f412b0* result = 0;
        if (entries) {
            ScatterEntry_140f412b0* e = &entries[hash & (capacity - 1)];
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

struct Owner_140f412b0 {
    uint8_t pad0[0x8];
    ScatterTable_140f412b0 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140f412b0(Owner_140f412b0* self, const uint32_t& key)
{
    void* value = 0;
    ScatterEntry_140f412b0* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140f412b0

// @f4 0x140f41380
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingSolution> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsi   bstscattertable.h:148
namespace f4m_140f41390 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_140f41390

// @f4 0x140f41390
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<BSPathingSolution>,64,BSTSingletonImplicit> >::QInstance   bstsingleton.h:412
namespace f4m_140f413a0 {
// src: PC_PDB_2019 0x140f413a0
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<BSPathingSolution>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class BSPathingSolution;
// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char DAT_14379a4b4;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&DAT_14379a4b4), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<BSPathingSolution>, 64, BSTSingletonImplicit> FactoryInstance;

extern unsigned int DAT_145ad3c18;
extern uint32_t DAT_145ad4248;
extern FactoryInstance DAT_145ad3c20;
void QInstance_10_destroy_instance();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_145ad3c18;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_145ad3c18, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = DAT_145ad3c18;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_145ad4248 & 1))
    {
        DAT_145ad4248 |= 1;
        new (&DAT_145ad3c20) FactoryInstance;
        atexit(QInstance_10_destroy_instance);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_145ad3c18 = 2;
    }
    return DAT_145ad3c20;
}
}   // namespace f4m_140f413a0

// @f4 0x140f414e0
// BSTPathingFactoryManager<BSPathingRequest,BSTSmartPointerIntrusiveRefCount,64>::Read   bstpathingfactory.h:42
namespace f4m_140f414f0 {
struct BSStream_140f414f0 {
    void (**vtbl)(void);
    __forceinline void ReadU32(uint32_t& out) {
        ((void (*)(BSStream_140f414f0*, uint32_t&))vtbl[4])(this, out);
    }
};

struct PathingObj_140f414f0 {
    void (**vtbl)(void);
    volatile long refCount;

    __forceinline void Read(BSStream_140f414f0* stream) {
        ((void (*)(PathingObj_140f414f0*, BSStream_140f414f0*))vtbl[4])(this, stream);
    }
    __forceinline void Delete() {
        ((void (*)(PathingObj_140f414f0*, int32_t))vtbl[0])(this, 1);
    }
};

struct Creator_140f414f0 {
    void (**vtbl)(void);
    __forceinline PathingObj_140f414f0* Create() {
        return ((PathingObj_140f414f0* (*)(Creator_140f414f0*))vtbl[1])(this);
    }
};

struct FactoryEntry_140f414f0 {
    uint32_t key;
    uint32_t unk04;
    Creator_140f414f0* creator;
    FactoryEntry_140f414f0* next;
};

struct FactoryManager_140f414f0 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint8_t unk10[0x08];
    FactoryEntry_140f414f0* sentinel;
    uint8_t unk20[0x600];
    FactoryEntry_140f414f0* entries;

    __forceinline FactoryEntry_140f414f0* Find(uint32_t key, uint32_t hash) {
        FactoryEntry_140f414f0* found = 0;
        if (entries != 0) {
            FactoryEntry_140f414f0* e = &entries[hash & (capacity - 1)];
            if (e != 0 && e->next != 0) {
                do {
                    if (e->key == key) {
                        found = e;
                        break;
                    }
                    e = e->next;
                } while (e != 0 && e != sentinel);
            }
        }
        return found;
    }
};

struct SmartPtr_140f414f0 {
    PathingObj_140f414f0* ptr;

    __forceinline void Assign(PathingObj_140f414f0* p) {
        PathingObj_140f414f0* old = ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old) {
                if (_InterlockedDecrement(&old->refCount) == 0) {
                    old->Delete();
                }
            }
        }
    }

    __forceinline void Clear() {
        if (ptr != 0) {
            PathingObj_140f414f0* old = ptr;
            ptr = 0;
            if (old && (_InterlockedExchangeAdd(&old->refCount, -1) - 1) == 0) {
                old->Delete();
            }
        }
    }
};

extern "C" {
FactoryManager_140f414f0& BSTSingletonImplicit_QInstance_2();
void BSCRC32_GenerateCRC_2(uint32_t& outCrc, uint32_t val, uint32_t seed);
}

// src: PC_PDB_2019 0x140f414f0
bool Read_140f414f0(BSStream_140f414f0* stream, SmartPtr_140f414f0& outPtr) {
    uint32_t typeId;
    stream->ReadU32(typeId);
    if (typeId != 0) {
        PathingObj_140f414f0* created = 0;
        FactoryManager_140f414f0& mgr = BSTSingletonImplicit_QInstance_2();
        uint32_t crc;
        BSCRC32_GenerateCRC_2(crc, typeId, 0);
        FactoryEntry_140f414f0* e = mgr.Find(typeId, crc);
        if (e != 0 && e->creator != 0) {
            created = e->creator->Create();
        }
        outPtr.Assign(created);
        outPtr.ptr->Read(stream);
    } else {
        outPtr.Clear();
    }
    return true;
}
}   // namespace f4m_140f414f0

// @f4 0x140f41600
// BSTPathingFactoryManager<BSPathingSolution,BSTSmartPointerIntrusiveRefCount,64>::Read   bstpathingfactory.h:42
#pragma push_macro("DAT_1438cc980")
#pragma push_macro("DAT_1438cce00")
namespace f4m_140f41610 {
struct Stream_140f41610 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(uint32_t& type);
};

struct Solution_140f41610 {
    long refCount; 
};

struct Creator_140f41610 {
    virtual void unk00();
    virtual Solution_140f41610* unk08();
};

struct Entry_140f41610 {
    uint32_t type; 
    uint32_t unk04; 
    Creator_140f41610* creator; 
    Entry_140f41610* next; 
};

struct Manager_140f41610 {
    uint32_t unk00; 
    uint32_t unk04; 
    uint32_t unk08; 
    uint32_t bucketCount; 
    uint64_t unk10; 
    Entry_140f41610* chainEnd; 
    uint8_t unk20[0x600]; 
    Entry_140f41610* entries; 
};

struct SmartPointer_140f41610 {
    Solution_140f41610* object; 
};

extern unsigned char DAT_1438cc970[];
extern unsigned char DAT_1438ccdf0[];
#define DAT_1438cc980 (*(uint64_t*)&DAT_1438cc970[0x10])
#define DAT_1438cce00 (*(int*)&DAT_1438ccdf0[0x10])

extern "C" {
Manager_140f41610& BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC_2(uint32_t&, uint32_t, uint32_t);
void BSTSmartPointer_op_assign_2(SmartPointer_140f41610*, Solution_140f41610*);
void BSPathingSolution_Read(Solution_140f41610*, Stream_140f41610*);
void BSPathingSolution_dtor(Solution_140f41610*);
void MemoryManager_UpdateInitState(uint64_t*, int*);
void MemoryManager_Deallocate(uint64_t*, Solution_140f41610*, int);
}
void BSCRC32_GenerateCRC_2(uint32_t& crc, uint32_t type, uint32_t seed);
void BSTSmartPointer_op_assign_2(SmartPointer_140f41610* pointer, Solution_140f41610* value);
void BSPathingSolution_Read(Solution_140f41610* solution, Stream_140f41610* stream);
void BSPathingSolution_dtor(Solution_140f41610* solution);
void MemoryManager_UpdateInitState(uint64_t* allocator, int* state);
void MemoryManager_Deallocate(uint64_t* allocator, Solution_140f41610* object, int flags);

// src: PC_PDB_2019 0x140f41610
bool BSTPathingFactoryManager_Read(Stream_140f41610* arStream, SmartPointer_140f41610* aspRetObject)
{
    uint32_t type;
    arStream->unk20(type);

    if (type != 0)
    {
        Solution_140f41610* found = nullptr;
        Manager_140f41610* manager = &BSTSingletonImplicit_QInstance();
        uint32_t crc;
        BSCRC32_GenerateCRC_2(crc, type, 0);

        if (manager->entries != nullptr)
        {
            uint32_t index = (manager->bucketCount - 1) & crc;
            Entry_140f41610* entry = &manager->entries[index];
            if (entry != nullptr && entry->next != nullptr)
            {
                Entry_140f41610* matched = nullptr;
                Entry_140f41610* current = entry;
                while (true)
                {
                    if (current->type == type)
                    {
                        matched = current;
                        break;
                    }
                    current = current->next;
                    if (current == nullptr)
                        break;
                    if (current != manager->chainEnd)
                        continue;
                    break;
                }
                Entry_140f41610* pm = matched;
                if (pm != nullptr && pm->creator != nullptr)
                    found = pm->creator->unk08();
            }
        }

        BSTSmartPointer_op_assign_2(aspRetObject, found);
        BSPathingSolution_Read(aspRetObject->object, arStream);
        return true;
    }

    if (aspRetObject->object != nullptr)
    {
        Solution_140f41610* previous = aspRetObject->object;
        (&aspRetObject->object)[0] = nullptr;
        if (previous != nullptr)
        {
            if (_InterlockedDecrement(&previous->refCount) == 0)
            {
                BSPathingSolution_dtor(previous);
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(&DAT_1438cc980, previous, 0);
            }
        }
    }

    return true;
}
}   // namespace f4m_140f41610
#pragma pop_macro("DAT_1438cc980")
#pragma pop_macro("DAT_1438cce00")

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

// @f4 0x140f41d50
// BSTPathingFactoryManager<BSPathingRequest,BSTSmartPointerIntrusiveRefCount,64>::Write   bstpathingfactory.h:67
namespace f4m_140f41d60 {
// BSTPathingFactoryManager_Write: writes an object to a stream: its 32-bit type (the object's virtual at +8) through the stream's
// virtual at +0x20, then the object itself (its virtual at +0x18); for no object only a 0 is written. Always returns
// true. The stream and the object are private stand-ins with their virtuals named by offset.

class SaveStream
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020(uint32_t value);   // writes a 32-bit value
};

class SavedObject
{
public:
    virtual void unknown000();
    virtual uint32_t unknown008();             // the object's type
    virtual void unknown010();
    virtual void unknown018(SaveStream& stream);   // writes the object
};

bool BSTPathingFactoryManager_Write(SaveStream& stream, SavedObject* const& object)
{
    if (object)
    {
        uint32_t type = object->unknown008();
        stream.unknown020(type);
        object->unknown018(stream);
    }
    else
    {
        stream.unknown020(0);
    }
    return true;
}
}   // namespace f4m_140f41d60

// @f4 0x140f41db0
// BSTPathingFactoryManager<BSPathingSolution,BSTSmartPointerIntrusiveRefCount,64>::Write   bstpathingfactory.h:67
namespace f4m_140f41dc0 {
struct Obj_140f41dc0;

struct Stream_140f41dc0
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Write(uint32_t value);
    bool BSTPathingFactoryManager_Write_2(Obj_140f41dc0** pp);
};

uint32_t BSPathingSolution_GetType(Obj_140f41dc0* o);
void BSPathingSolution_Write(Obj_140f41dc0* o, Stream_140f41dc0* s);

bool Stream_140f41dc0::BSTPathingFactoryManager_Write_2(Obj_140f41dc0** pp)
{
    if (*pp)
    {
        uint32_t id = BSPathingSolution_GetType(*pp);
        Write(id);
        BSPathingSolution_Write(*pp, this);
    }
    else
    {
        Write(0);
    }
    return true;
}
}   // namespace f4m_140f41dc0

// @f4 0x142ab00d0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ab00e0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ab00e0

// @f4 0x142ab00f0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ab0100 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ab0100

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

// @f4 0x142be57d0
// `BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<BSPathingSolution>,64,BSTSingletonImplicit> >::QInstance'::`10'::`dynamic atexit destructor for 'instance''
namespace f4m_142be57e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad3c28;
void BSTScatterTableBase_dtor(void *object);

void QInstance_10_destroy_instance() { BSTScatterTableBase_dtor(&DAT_145ad3c28); }
}   // namespace f4m_142be57e0

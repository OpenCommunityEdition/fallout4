#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <memory>
#include <type_traits>
#include <typeinfo>
#include "BSScrapArray.h"
#include <new>
#include "MemoryManager.h"
#include <functional>
#include <utility>
#include <atomic>
#include <stdint.h>
#include <windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x14147a350
// <lambda_a734f8bace2a970949a6944b095bea52>::operator()   bgsbasealias.h:166
namespace f4m_14147a360 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int lambda_a734f8ba_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_14147a360

// @f4 0x14147a380
// <lambda_a734f8bace2a970949a6944b095bea52>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_14147a390 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_a734f8ba(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_14147a390

// @f4 0x14147a3b0
// GameScript::DistanceEventHandler::DistanceEventHandler   bgsgamescriptdistanceeventhandler.cpp:346
namespace f4m_14147a3c0 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator {
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase {
    BSTArrayBase_FUN_141b10d00() throw();
};

// The handler's lock, created unlocked.
struct HandlerLock_14147a3c0 : BSSpinLock {
    HandlerLock_14147a3c0() throw() { owningThread = 0; lockCount = 0; }
};

struct EventArray : BSTArrayHeapAllocator_FUN_141b10fd0, BSTArrayBase_FUN_141b10d00 {};

class RefObject {
public:
    virtual ~RefObject() throw();
    long references;
};

struct EventSource {
    char prefix[0xb0];
    RefObject* object;
};
extern EventSource* DAT_1458d3308;

// Intrusive smart pointer to a RefObject.
struct RefObjectPtr_14147a3c0 {
    RefObjectPtr_14147a3c0() throw() : object(0) {}

    RefObjectPtr_14147a3c0& operator=(RefObject* other)
    {
        RefObject* previous = object;
        if (other != previous) {
            if (other)
                _InterlockedIncrement(&other->references);
            object = other;
            if (previous && _InterlockedDecrement(&previous->references) == 0)
                delete previous;
        }
        return *this;
    }

    RefObject* object;
};

namespace GameScript {

class DistanceEventHandler; // src: RTTI

class __declspec(novtable) EventSink {
public:
    virtual ~EventSink() throw();
};

template<class T>
struct SingletonRegistration {
    SingletonRegistration(T*& target) throw() { target = static_cast<T*>(this); }
    char unused;
};

extern DistanceEventHandler* DAT_1459da220;

class DistanceEventHandler : public EventSink, public SingletonRegistration<DistanceEventHandler> {
public:
    DistanceEventHandler() throw();
    virtual ~DistanceEventHandler() throw();

private:
    RefObjectPtr_14147a3c0 source;
    HandlerLock_14147a3c0 lock;
    EventArray events;
};

DistanceEventHandler::DistanceEventHandler() throw()
    : SingletonRegistration<DistanceEventHandler>(DAT_1459da220)
{
    source = DAT_1458d3308->object;
}

}
}   // namespace f4m_14147a3c0

// @f4 0x14147a460
// GameScript::DistanceEventHandler::~DistanceEventHandler   bgsgamescriptdistanceeventhandler.cpp:352
namespace f4m_14147a470 {
extern "C" void* DAT_142db5d08;
extern "C" void BSTArray_dtor(void* self);
extern "C" void* DAT_1459da220;

struct RefCounted_14147a470 {
    void* vtable;
    volatile long refCount;
};

struct DistanceEventHandler_14147a470 {
    void* vtable;
    uint64_t unk08;
    RefCounted_14147a470* ptr10;
    uint8_t unk18[8];
};

extern "C" void GameScript_DistanceEventHandler_dtor(DistanceEventHandler_14147a470* self)
{
    self->vtable = &DAT_142db5d08;
    BSTArray_dtor(reinterpret_cast<uint8_t*>(self) + 0x20);
    RefCounted_14147a470* p = self->ptr10;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = static_cast<void**>(p->vtable);
            typedef void (*Fn)(RefCounted_14147a470*, int);
            Fn fn = reinterpret_cast<Fn>(vt[0]);
            fn(p, 1);
        }
    }
    DAT_1459da220 = nullptr;
}
}   // namespace f4m_14147a470

// @f4 0x14147a580
// GameScript::DistanceEventHandler::DropAllRunningData   bgsgamescriptdistanceeventhandler.cpp:401
namespace f4m_14147a590 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_14147a590
{
    explicit ScopedMemoryContext_14147a590(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_14147a590() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct BSAutoLock_14147a590
{
    explicit BSAutoLock_14147a590(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(); }
    ~BSAutoLock_14147a590() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

struct Counted_14147a590
{
    volatile long refCount;     // 0x00
};

void Internal_DistanceEventData_scalar_deleting_destructor(Counted_14147a590* object, uint32_t flags) throw();

struct Table_14147a590
{
    BSTArrayHeapAllocator allocator;    // 0x00
    BSTArrayBase base;                  // 0x10

    void Clear() throw()
    {
        Counted_14147a590** items = (Counted_14147a590**)allocator.data;
        if (items)
        {
            uint32_t count = base.size;
            if (count != 0)
            {
                for (uint64_t i = count; i != 0; --i)
                {
                    Counted_14147a590* item = *items;
                    if (item && _InterlockedDecrement(&item->refCount) == 0)
                        Internal_DistanceEventData_scalar_deleting_destructor(item, 1);
                    ++items;
                }
            }
            allocator.Deallocate();
            base.size = 0;
        }
    }
};

class Handler_14147a590
{
public:
    void GameScript_DistanceEventHandler_DropAllRunningData();

    void* vtable;                   // 0x00
    char pad08[0x18 - 0x8];
    BSSpinLock lock;                // 0x18
    Table_14147a590 table;          // 0x20
};

void Handler_14147a590::GameScript_DistanceEventHandler_DropAllRunningData()
{
    ScopedMemoryContext_14147a590 memoryContext(0x12);
    BSAutoLock_14147a590 guard(&lock);
    table.Clear();
}
}   // namespace f4m_14147a590

// @f4 0x14147a9e0
// GameScript::DistanceEventHandler::RegisterForDistanceLessThanEvent   bgsgamescriptdistanceeventhandler.cpp:472
namespace f4m_14147a9f0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_14147a9f0
{
    explicit ScopedMemoryContext_14147a9f0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_14147a9f0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock_14147a9f0
{
    explicit BSAutoLock_14147a9f0(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock_14147a9f0() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

class Object_14147a9f0
{
public:
    void GameScript_DistanceEventHandler_RegisterForDistanceLessThanEvent(void* a, void* b, void* c, float d) throw();
    void GameScript_DistanceEventHandler_RegisterForDistanceEventImpl(void* a, void* b, void* c, bool e, float d) throw();

    char pad00[0x18];
    BSSpinLock lock;                // 0x18
};

void Object_14147a9f0::GameScript_DistanceEventHandler_RegisterForDistanceLessThanEvent(void* a, void* b, void* c, float d) throw()
{
    ScopedMemoryContext_14147a9f0 memoryContext(0x12);
    BSAutoLock_14147a9f0 guard(&lock);
    GameScript_DistanceEventHandler_RegisterForDistanceEventImpl(a, b, c, false, d);
}
}   // namespace f4m_14147a9f0

// @f4 0x14147ab80
// GameScript::DistanceEventHandler::UnregisterForDistanceEvents   bgsgamescriptdistanceeventhandler.cpp:495
namespace f4m_14147ab90 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext_14147ab90
{
    explicit ScopedMemoryContext_14147ab90(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_14147ab90() throw() { etMemContextS = saved; }

    uint32_t saved;
};

// Holds the spin lock for its scope.
struct BSAutoLock_14147ab90
{
    explicit BSAutoLock_14147ab90(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(); }
    ~BSAutoLock_14147ab90() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

struct Context_14147ab90
{
    void* event;
    void** arg1;
    void** arg2;
};

struct Table_14147ab90
{
    void BSTArray_ConditionalRemove(Context_14147ab90* context, bool flag) throw();
};

// neutral stand-in name (no RTTI name known)
class Handler_14147ab90
{
public:
    void GameScript_DistanceEventHandler_UnregisterForDistanceEvents(void* event, void* arg1, void* arg2);

    void* vtable;                   // 0x00
    char pad08[0x18 - 0x8];
    BSSpinLock lock;                // 0x18
    Table_14147ab90 table;          // 0x20
};

void Handler_14147ab90::GameScript_DistanceEventHandler_UnregisterForDistanceEvents(void* event, void* arg1, void* arg2)
{
    ScopedMemoryContext_14147ab90 memoryContext(0x12);
    BSAutoLock_14147ab90 guard(&lock);
    Context_14147ab90 context = { event, &arg1, &arg2 };
    table.BSTArray_ConditionalRemove(&context, true);
}
}   // namespace f4m_14147ab90

// @f4 0x14147ac40
// GameScript::DistanceEventHandler::UnregisterForAllDistanceEvents   bgsgamescriptdistanceeventhandler.cpp:508
namespace f4m_14147ac50 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext_14147ac50
{
    explicit ScopedMemoryContext_14147ac50(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_14147ac50() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock_14147ac50
{
    explicit BSAutoLock_14147ac50(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock_14147ac50() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Context_14147ac50
{
    void* event;
};

struct Table_14147ac50
{
    void BSTArray_ConditionalRemove_2(Context_14147ac50* context, bool flag) throw();
};

// neutral stand-in name (no RTTI name known)
class Handler_14147ac50
{
public:
    void GameScript_DistanceEventHandler_UnregisterForAllDistanceEvents(void* event);

    void* vtable;                   // 0x00
    char pad08[0x18 - 0x8];
    BSSpinLock lock;                // 0x18
    Table_14147ac50 table;          // 0x20
};

void Handler_14147ac50::GameScript_DistanceEventHandler_UnregisterForAllDistanceEvents(void* event)
{
    ScopedMemoryContext_14147ac50 memoryContext(0x12);
    BSAutoLock_14147ac50 guard(&lock);
    Context_14147ac50 context = { event };
    table.BSTArray_ConditionalRemove_2(&context, true);
}
}   // namespace f4m_14147ac50

// @f4 0x14147ace0
// GameScript::DistanceEventHandler::ValidDistanceObject   bgsgamescriptdistanceeventhandler.cpp:522
namespace f4m_14147acf0 {
struct Inner_14147acf0
{
    virtual void v0();
    virtual bool Query(uint32_t code, void* arg);   // 0x08
    virtual void a0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void* GetTarget();                      // 0x30
};

struct Mid_14147acf0
{
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
    virtual void m9();
    virtual void m10();
    virtual void m11();
    virtual void m12();
    virtual void m13();
    virtual void m14();
    virtual void m15();
    virtual void m16();
    virtual void m17();
    virtual void m18();
    virtual void m19();
    virtual void m20();
    virtual void m21();
    virtual void m22();
    virtual void m23();
    virtual void m24();
    virtual void m25();
    virtual void m26();
    virtual void m27();
    virtual void m28();
    virtual void m29();
    virtual void m30();
    virtual void m31();
    virtual void m32();
    virtual void m33();
    virtual void m34();
    virtual void m35();
    virtual void m36();
    virtual void m37();
    virtual void m38();
    virtual void m39();
    virtual void m40();
    virtual void m41();
    virtual void m42();
    virtual void m43();
    virtual void m44();
    virtual void m45();
    virtual void m46();
    virtual void m47();
    virtual void m48();
    virtual void m49();
    virtual void m50();
    virtual Inner_14147acf0* GetInner();            // 0x198
};

struct Holder_14147acf0
{
    char pad00[0x10];
    Mid_14147acf0* mid;                             // 0x10

    bool GameScript_DistanceEventHandler_ValidDistanceObject(void* target);
};

bool Holder_14147acf0::GameScript_DistanceEventHandler_ValidDistanceObject(void* target)
{
    Inner_14147acf0* inner = mid->GetInner();
    bool different = target != inner->GetTarget();
    if (different)
        different = inner->Query(0x40, target) || inner->Query(0xa1, target);
    return different;
}
}   // namespace f4m_14147acf0

// @f4 0x14147b510
// GameScript::Internal::DistanceEventData::Save   bgsgamescriptdistanceeventhandler.cpp:180
namespace f4m_14147b520 {
namespace BSScript
{
	class Object;

	// The interface the VM hands to handlers while a game is saved.  src: PDB 1.10.155
	struct IVMSaveLoadInterface
	{
	public:
		virtual ~IVMSaveLoadInterface() {}
		virtual void Unk_01() {}                                                      // 0x08
		virtual void Unk_02() {}                                                      // 0x10
		virtual void Unk_03() {}                                                      // 0x18
		virtual void Unk_04() {}                                                      // 0x20
		virtual void Unk_05() {}                                                      // 0x28
		virtual void Unk_06() {}                                                      // 0x30
		virtual void Unk_07() {}                                                      // 0x38
		virtual unsigned __int64 GetSaveHandleForObject(const Object* apObject) = 0;  // 0x40
	};

	// Converts object handles to and from their serialised form.  src: PDB 1.10.155
	struct IHandleReaderWriter
	{
	public:
		virtual ~IHandleReaderWriter() {}
		virtual unsigned __int64 ReadHandle() const = 0;                                  // 0x08
		virtual bool WriteHandle(void* apStorage, unsigned __int64 auiHandle) const = 0;  // 0x10
	};
}

// A refcounted smart pointer to a VM object.  src: PDB 1.10.155
template <class T>
struct BSTSmartPointer
{
	T* pPtr;  // 0x00
};

namespace MemoryManager
{
	// A block handed out by the memory manager.  src: PDB 1.10.155
	struct AutoScrapBuffer
	{
		void* pPtr;
	};
}

namespace BSStorageDefs
{
	enum ErrorCode
	{
		kOK = 0
	};

	// The scratch stream the game writes through directly.  src: PDB 1.10.155
	struct StreamBuffer
	{
		unsigned __int64 Capacity;
		MemoryManager::AutoScrapBuffer Buffer;
		unsigned char* pHead;
	};
}

// The engine's intrusively refcounted base.  src: PDB 1.10.155
struct BSIntrusiveRefCounted
{
	unsigned int uiRefCount;
};

class BSStorage;

// Makes room in (or appends to) the stream buffer.  src: PDB 1.10.155
BSStorageDefs::ErrorCode BSStorage_PrepareStreamBuffer(BSStorage* apStorage, unsigned int auiSize);

// A VM byte stream; save data is written through it.  src: PDB 1.10.155
class BSStorage : public BSIntrusiveRefCounted
{
public:
	virtual ~BSStorage() {}
	virtual unsigned __int64 GetSize() = 0;
	virtual unsigned __int64 GetPosition() = 0;
	virtual int Seek(__int64 aiOffset, int aeMode) = 0;
	virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiSize, unsigned char* apData) = 0;
	virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiSize, const unsigned char* apData) = 0;

	// Serialises one value, straight into the stream buffer when there is one.  src: PDB 1.10.155
	template <class T>
	BSStorageDefs::ErrorCode Write(T arValue);

	std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
	bool UseStreamBuffer;
};

template <class T>
BSStorageDefs::ErrorCode BSStorage::Write(T arValue)
{
	if (UseStreamBuffer && upStreamBuffer.get() != nullptr) {
		BSStorageDefs::ErrorCode eError = BSStorage_PrepareStreamBuffer(this, sizeof(T));
		if (eError != 0) {
			return eError;
		}
		BSStorageDefs::StreamBuffer* pStreamBuffer = upStreamBuffer.get();
		*reinterpret_cast<T*>(pStreamBuffer->pHead) = arValue;
		pStreamBuffer->pHead += sizeof(T);
		return BSStorageDefs::kOK;
	}

	return Write(sizeof(T), reinterpret_cast<const unsigned char*>(&arValue));
}

namespace GameScript
{
	namespace Internal
	{
		// What happened to the watched object.  src: PDB 1.10.155
		enum EventType : __int32
		{
			kNone = 0,
			kEntered,
			kLeft
		};

		// One pending distance event: the watched object, both parties and the distance.  src: PDB 1.10.155
		struct DistanceEventData : BSIntrusiveRefCounted
		{
			BSTSmartPointer<BSScript::Object> pObject;  // 0x08
			unsigned __int64 hObj1;                     // 0x10
			unsigned __int64 hObj2;                     // 0x18
			float fDistanceSq;                          // 0x20
			EventType eEventType;                       // 0x24
		};
	}
}

// src: PDB 1.10.155 -- GameScript::Internal::DistanceEventData::Save
bool Internal_DistanceEventData_Save(
	GameScript::Internal::DistanceEventData* apEvent,
	BSStorage* arStorage,
	BSScript::IVMSaveLoadInterface* apSaveLoad,
	const BSScript::IHandleReaderWriter* apHandleReaderWriter)
{
	if (arStorage->Write(apSaveLoad->GetSaveHandleForObject(apEvent->pObject.pPtr)) != 0) {
		return false;
	}

	if (!apHandleReaderWriter->WriteHandle(arStorage, apEvent->hObj1)) {
		return false;
	}
	if (!apHandleReaderWriter->WriteHandle(arStorage, apEvent->hObj2)) {
		return false;
	}

	if (arStorage->Write(static_cast<unsigned char>(apEvent->eEventType)) != 0) {
		return false;
	}

	if (arStorage->Write(apEvent->fDistanceSq) == 0) {
		return true;
	}

	return false;
}
}   // namespace f4m_14147b520

// @f4 0x14147bad0
// GameScript::Internal::DistanceEventData::DumpToLogIfMatches   bgsgamescriptdistanceeventhandler.cpp:288
namespace f4m_14147bae0 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual __int64 Unk_32();
};

extern unsigned char DAT_142db5f40[];
void BSFixedString_ctor(__int64);
void BSFixedString_dtor(__int64);
int BSFixedString_QLength(__int64);
__int64 BSScript_Object_GetHandle(__int64);
void BSScript_ICachedErrorMessage_ctor(__int64);
void BSScript_ICachedErrorMessage_dtor(__int64);
void BSScript_ErrorLogger_PostCachedError(__int64, __int64, int);
unsigned char BSScript_IsTypeOrParentType(__int64, __int64);

void Internal_DistanceEventData_DumpToLogIfMatches(__int64 obj, __int64 value, __int64 value2, __int64 value3, __int64 obj2)
{
    struct Locals {
        __int64 first;
        __int64 second;
        __int64 third;
        __int64 fourth;
        __int64 fifth;
        __int64 sixth;
        __int64 seventh;
    } locals;
    __int64 value4;
    __int64 value5;
    __int64 value6;
    __int64 value7;
    __int64 value8;
    __int64 value9;
    value4 = *(__int64*)((char*)obj + 8);
    if (value4 != 0) {
        if (BSScript_Object_GetHandle(value4) == value2) {
            if ((unsigned int)BSFixedString_QLength(value3) != 0) {
                if (BSScript_IsTypeOrParentType(value3, *(__int64*)((char*)obj + 8)) == 0) goto done;
            }
            locals.fourth = value;
            locals.fifth = value3;
            locals.sixth = obj2;
            locals.seventh = obj;
            value5 = ((VObject*)obj2)->Unk_32();
            value6 = (__int64)&locals;
            value7 = value5;
            BSScript_ICachedErrorMessage_ctor(value6);
            locals.first = (__int64)DAT_142db5f40;
            value8 = (__int64)&locals.fourth;
            value9 = (__int64)&locals.third;
            locals.second = value8;
            BSFixedString_ctor(value9);
            BSScript_ErrorLogger_PostCachedError(value7, (__int64)&locals, 0);
            BSFixedString_dtor((__int64)&locals.third);
            BSScript_ICachedErrorMessage_dtor((__int64)&locals);
        }
    }
    done:
    return;
}
}   // namespace f4m_14147bae0

// @f4 0x14147bcb0
// <lambda_7bc3597ff58c6b9197f232777dc06e11>::operator()   bgsgamescriptdistanceeventhandler.cpp:229
namespace f4m_14147bcc0 {
extern char DAT_142db5db0[];
int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_op_shift_left(void*, const char*);

void lambda_7bc3597f_op_call(void* apArg1, void* apArg2)
{
    void* v1 = *(void**)apArg1;
    void* v2 = *(void**)v1;
    char buffer[1024];
    FormatTextBuffer(buffer, sizeof(buffer), DAT_142db5db0, v2);
    BSFixedString_op_shift_left(apArg2, buffer);
}
}   // namespace f4m_14147bcc0

// @f4 0x14147c060
// <lambda_0364a2bfa982262576de34b187ab41bd>::operator()   bgsgamescriptdistanceeventhandler.cpp:390
namespace f4m_14147c070 {
// src: PC_PDB_2019 0x14147b410
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    bool operator!() const { return pointer == nullptr; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

namespace BSScript {
class Object;
struct IObjectHandlePolicy;
}

class TESObjectREFR;
template <class Signature> class BSTThreadScrapFunction;

namespace GameScript {
namespace Internal {
// src: PC_PDB_2019 0x14147b410
class DistanceEventData {
public:
    enum EventType : int;
    typedef void EventCallback(const BSTSmartPointer<BSScript::Object>&, TESObjectREFR*, TESObjectREFR*, float, EventType);

    bool Update(const BSScript::IObjectHandlePolicy& handlePolicy,
                const BSTThreadScrapFunction<EventCallback>& sendEvent) const throw(); // Q14: Preserve normal-path cleanup of the conditional callback.
};
}
}

// src: reasoned names for the distance event dispatch closure and its erased operations
struct SendDistanceEvent {
    void* eventDispatcher;
};

struct ErasedDistanceCallback;
struct DistanceCallbackOperations {
    ErasedDistanceCallback* (*copy)(const ErasedDistanceCallback*, void*);
    ErasedDistanceCallback* (*move)(ErasedDistanceCallback*, void*);
    void (*invoke)(ErasedDistanceCallback*, const BSTSmartPointer<BSScript::Object>&, TESObjectREFR*,
                   TESObjectREFR*, float, GameScript::Internal::DistanceEventData::EventType);
    const std::type_info& (*targetType)(const ErasedDistanceCallback*);
    void (*destroy)(ErasedDistanceCallback*, bool);
};

// src: PC_PDB_2019 0x142db5f88
extern const DistanceCallbackOperations DAT_142db5f88;

struct ErasedDistanceCallback {
    const DistanceCallbackOperations* operations;
    SendDistanceEvent callback;
};

// src: PC_PDB_2019 0x14147b410
template <>
class BSTThreadScrapFunction<GameScript::Internal::DistanceEventData::EventCallback> {
public:
    BSTThreadScrapFunction(SendDistanceEvent callback) throw()
        : storage(&DAT_142db5f88, callback), target(&storage.callback)
    {
    }

    ~BSTThreadScrapFunction()
    {
        if (target) {
            target->operations->destroy(target, target != &storage.callback);
        }
    }

private:
    union InlineStorage {
        InlineStorage(const DistanceCallbackOperations* operations, SendDistanceEvent sendEvent) throw()
        {
            callback.operations = operations;
            callback.callback = sendEvent;
        }

        ErasedDistanceCallback callback;
        std::aligned_storage<3 * sizeof(void*), __alignof(void*)>::type capacity;
    } storage;

    ErasedDistanceCallback* target;
};

// src: reasoned name for the distance event data visitor
struct UpdateDistanceEvent {
    const BSScript::IObjectHandlePolicy& handlePolicy;
    const SendDistanceEvent& sendEvent;

    int lambda_0364a2bf_op_call(const BSTSmartPointer<GameScript::Internal::DistanceEventData>& apData, bool& arbRemove) const;
};

// src: PC_PDB_2019 0x14147c070
int UpdateDistanceEvent::lambda_0364a2bf_op_call(const BSTSmartPointer<GameScript::Internal::DistanceEventData>& apData,
                                     bool& arbRemove) const
{
    const bool noData = !apData;
    arbRemove = noData;
    if (!noData) {
        // Q14: Keep the conditional callback conversion in the guarded update.
        arbRemove = noData ? true : apData->Update(handlePolicy, sendEvent);
    }
    return 1;
}
}   // namespace f4m_14147c070

// @f4 0x14147c110
// <lambda_a3690e0998d05cccf6e570d26a24dd84>::operator()   bgsgamescriptdistanceeventhandler.cpp:373
namespace f4m_14147c120 {
// Thread-local memory context id.
extern __declspec(thread) int etMemContextS;

// Script type id: the raw kind in the low dword of an 8-byte value.
union ScriptTypeInfo {
    ScriptTypeInfo() {}
    ScriptTypeInfo(uint32_t k) : raw(0) { kind = k; }

    uint64_t raw;
    uint32_t kind;
};

struct ScriptVariable;
// Returns the variable's raw type id.
uint32_t BSScript_TypeInfo_GetRawType(const ScriptVariable* variable);

// A script variable: its type and its 8-byte value.
struct ScriptVariable {
    union Value {
        uint64_t raw;
        float f;
        void* p;
    };

    // Stores the float's bits when the variable holds a float.
    void SetFloat(float f)
    {
        if (BSScript_TypeInfo_GetRawType(this) == 4)
            value.raw = *reinterpret_cast<const uint32_t*>(&f);
    }

    ScriptTypeInfo type;
    Value value;
};

// Releases whatever the variable holds.
void BSScript_Variable_Cleanup(ScriptVariable* variable);

class IVirtualMachine;
class ScriptObjectRef;

// Packs an object reference into a script variable.
void BSScript_Internal_CreateVarFromValue(ScriptVariable* out, ScriptObjectRef* object, IVirtualMachine* vm);

// The scrap array of call arguments.
struct ScriptArgumentArray : BSScrapArrayAllocator, BSTArrayBase {
    bool BSTArray_SetSize(uint32_t count);  // resize
    ScriptVariable* Items() const { return static_cast<ScriptVariable*>(data); }
};

struct EventSource {
    void* unk00;
    void* unk08;
    IVirtualMachine* vm;
};

inline void SwapRaw(uint64_t& a, uint64_t& b)
{
    uint64_t t = a;
    a = b;
    b = t;
}

inline void SwapVariable(ScriptVariable& a, ScriptVariable& b)
{
    ScriptTypeInfo t = a.type;
    a.type = b.type;
    b.type = t;
    SwapRaw(a.value.raw, b.value.raw);
}

// The memory context saved for the duration of the call.
struct SavedContext {
    int context;
};

// Fills the three event arguments: two objects and a float.
struct EventArgumentPacker {
    ScriptObjectRef** first;
    EventSource** source;
    ScriptObjectRef** second;
    const float* value;

    bool lambda_a3690e09_op_call(ScriptArgumentArray& args);
};

bool EventArgumentPacker::lambda_a3690e09_op_call(ScriptArgumentArray& args)
{
    SavedContext saved = { etMemContextS };
    etMemContextS = 0x12;
    args.BSTArray_SetSize(3);
    {
        ScriptVariable packed;
        BSScript_Internal_CreateVarFromValue(&packed, *first, (*source)->vm);
        SwapVariable(packed, args.Items()[0]);
        BSScript_Variable_Cleanup(&packed);
    }
    {
        ScriptVariable packed;
        BSScript_Internal_CreateVarFromValue(&packed, *second, (*source)->vm);
        SwapVariable(packed, args.Items()[1]);
        BSScript_Variable_Cleanup(&packed);
    }
    {
        float number = *value;
        ScriptVariable packed;
        packed.type = ScriptTypeInfo(4);
        packed.value.raw = 0;
        packed.SetFloat(number);
        SwapVariable(packed, args.Items()[2]);
        BSScript_Variable_Cleanup(&packed);
    }
    etMemContextS = saved.context;
    return true;
}
}   // namespace f4m_14147c120

// @f4 0x14147c3d0
// <lambda_6706071d475a9d1117345e8a9240351a>::operator()   bgsgamescriptdistanceeventhandler.cpp:591
namespace f4m_14147c3e0 {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* a_string);
};

// Fixed 1 KB text buffer filled by a printf-style formatter.
struct FormatBuffer
{
    char        text[0x400];
    const char* result;
    int         length;

    FormatBuffer() : result(0), length(0) {}
};

void BSStringT_SPrintF(FormatBuffer* a_buffer, const char* a_format, ...);

// Builds the "Animation Events:" header line, prefixed by the owner's indent string.
void lambda_6706071d_op_call(const char** a_prefix, BSFixedString* a_out)
{
    FormatBuffer buffer;
    BSStringT_SPrintF(&buffer, "%sDistance Events:", *a_prefix);
    *a_out = buffer.result ? buffer.result : "";
}
}   // namespace f4m_14147c3e0

// @f4 0x14147c440
// <lambda_c5bcb1cb8aab0d546363eb8fdb522182>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14147c450 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_c5bcb1cb_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14147c450

// @f4 0x14147c4c0
// <lambda_0c70862c6623060bf07c7a48bc3bf626>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14147c4d0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_0c70862c_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14147c4d0

// @f4 0x14147c530
// BSScript::Internal::CreateVarFromValue<TESObjectREFR>   bsscripttypetraitsobject.inl:44
namespace f4m_14147c540 {
// A pooled string handle.
struct BSFixedString
{
    const char* data;                // 0x00
};

// Returns the handle's text.
const char* BSFixedString_QString(const BSFixedString* string);

// A script class description, shared by reference count.
struct ObjectTypeInfo
{
    virtual ~ObjectTypeInfo();

    long refCount;                   // 0x08
    BSFixedString name;              // 0x10
};

// Holds a reference to a script class description.
struct ObjectTypeInfoPointer
{
    void Release()
    {
        ObjectTypeInfo* typeInfo = pointer;
        if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
            delete typeInfo;
    }

    ObjectTypeInfo* pointer;
};

// A script variable's type: a raw type code, or a class pointer tagged in bit 0
// when it is an array.
struct TypeInfo
{
    enum RawType
    {
        kNone = 0,
        kObject = 1
    };

    void Reset()
    {
        data = 0;
        rawType = kNone;
    }

    union
    {
        RawType rawType;
        uint64_t data;
    };
};

TypeInfo* BSScript_TypeInfo_ctor(TypeInfo* type, const ObjectTypeInfoPointer* typeInfo, bool isArray);
TypeInfo* BSScript_TypeInfo_ctor_2(TypeInfo* type, ObjectTypeInfo* typeInfo, bool isArray);
// Returns the class a type names, or null.
ObjectTypeInfo* BSScript_TypeInfo_GetObjectTypeInfo(const TypeInfo* type);

// A bound script object.
struct Object;

// Drops one reference and returns how many are left.
uint32_t BSScript_Object_DecRef(Object* object);
// Destroys the object's contents.
void BSScript_Object_dtor(Object* object);

// The pool script objects live in.
struct ObjectPool;
extern ObjectPool DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(ObjectPool* pool, int32_t* initState);
void MemoryManager_Deallocate(ObjectPool* pool, void* block, uint32_t flags);

// Holds a reference to a bound script object.
struct ObjectPointer
{
    void Release()
    {
        Object* object = pointer;
        if (object && BSScript_Object_DecRef(object) == 0)
        {
            BSScript_Object_dtor(object);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
        }
    }

    Object* pointer;
};

// A script value: its type and its data.
struct Variable
{
    void Clear()
    {
        type.Reset();
        value = 0;
    }

    TypeInfo type;                   // 0x00
    uint64_t value;                  // 0x08
};

// Releases what a variable holds.
void BSScript_Variable_Cleanup(Variable* variable);
// Stores an object in the variable.
void BSScript_Variable_FromObject(Variable* variable, const ObjectPointer* object);

// Maps game objects to script handles.
struct IObjectHandlePolicy
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* object);
};

// The script virtual machine.
struct IVirtualMachine
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual bool GetScriptObjectType(uint32_t formType, ObjectTypeInfoPointer& typeInfo);
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual bool CreateObject(const BSFixedString& className, ObjectPointer& object);
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual bool FindBoundObject(uint64_t handle, const char* className, bool allowConstructed, ObjectPointer& object, bool exactMatch);
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

// Attaches a newly created script object to the game object.
void BSScript_Internal_BindCObject(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0x40: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable BSScript_Internal_CreateVarFromValue(const void* form, IVirtualMachine* vm)
{
    Variable result;
    result.Clear();
    if (form)
    {
        TypeInfo type;
        {
            ObjectTypeInfoPointer typeInfo;
            typeInfo.pointer = NULL;
            TypeInfo found;
            TypeInfo fallback;
            const TypeInfo* source;
            if (vm->GetScriptObjectType(0x40, typeInfo))
                source = BSScript_TypeInfo_ctor(&found, &typeInfo, false);
            else
            {
                fallback.data = 0;
                fallback.rawType = TypeInfo::kObject;
                source = &fallback;
            }
            type = *source;
            typeInfo.Release();
        }

        ObjectTypeInfo* typeInfo = BSScript_TypeInfo_GetObjectTypeInfo(&type);
        ObjectPointer object;
        object.pointer = NULL;
        uint64_t handle = vm->GetObjectHandlePolicy()->GetHandleForObject(0x40, form);
        const char* className = BSFixedString_QString(&typeInfo->name);
        if (!vm->FindBoundObject(handle, className, false, object, false)
            && vm->CreateObject(typeInfo->name, object) && object.pointer)
        {
            BSScript_Internal_BindCObject(&object, form, vm->GetObjectHandlePolicy(), vm);
        }

        if (object.pointer)
        {
            TypeInfo objectType;
            const TypeInfo* newType = BSScript_TypeInfo_ctor_2(&objectType, typeInfo, false);
            Variable previous;
            TypeInfo oldType = result.type;
            result.type = *newType;
            previous.type = oldType;
            previous.value = result.value;
            result.value = 0;
            BSScript_Variable_Cleanup(&previous);
            BSScript_Variable_FromObject(&result, &object);
        }
        object.Release();
    }
    return result;
}
}   // namespace f4m_14147c540

// @f4 0x14147c780
// <lambda_f533da2b9da3cd4af1af14811522838f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14147c790 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f533da2b_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14147c790

// @f4 0x14147c7d0
// <lambda_f533da2b9da3cd4af1af14811522838f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14147c7e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f533da2b(ManagedObject* const& object)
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
}   // namespace f4m_14147c7e0

// @f4 0x14147c850
// <lambda_8bdc900fae3982fda4d859ef60c115cb>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14147c860 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_8bdc900f_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14147c860

// @f4 0x14147c870
// <lambda_8bdc900fae3982fda4d859ef60c115cb>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14147c880 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_8bdc900f(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_14147c880

// @f4 0x14147c8a0
// BSScript::Internal::BindCObject<TESObjectREFR>   bsscripttypetraitsobject.inl:21
namespace f4m_14147c8b0 {
struct Shared
{
    virtual void* destroy(uint32_t flags);
    uint32_t refCount;
    uint32_t field_0c;
    uint8_t field_10;
};

struct Node
{
    void* field_00;
    Shared* shared;
};

struct Wrapper
{
    Node* node;
};

struct Allocator
{
    virtual void slot_00();
    virtual bool slot_08(uint32_t value, void* item);
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void* slot_30();
    virtual void* slot_38(uint32_t size, void* owner);
};

struct Registry;
extern void BSScript_ObjectBindPolicy_BindObject(Registry* registry, void* owner, void* item);

struct Query
{
    virtual void slot_00();
    virtual void slot_08();
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void slot_30();
    virtual void slot_38();
    virtual void slot_40();
    virtual void slot_48();
    virtual void slot_50();
    virtual void slot_58();
    virtual bool slot_60(void* key, uint32_t* result);
    virtual void slot_68();
    virtual void slot_70();
    virtual void slot_78();
    virtual void slot_80();
    virtual void slot_88();
    virtual void slot_90();
    virtual void slot_98();
    virtual void slot_a0();
    virtual void slot_a8();
    virtual void slot_b0();
    virtual void slot_b8();
    virtual void slot_c0();
    virtual void slot_c8();
    virtual void slot_d0();
    virtual void slot_d8();
    virtual void slot_e0();
    virtual void slot_e8();
    virtual void slot_f0();
    virtual void slot_f8();
    virtual void slot_100();
    virtual void slot_108();
    virtual void slot_110();
    virtual void slot_118();
    virtual void slot_120();
    virtual void slot_128();
    virtual void slot_130();
    virtual void slot_138();
    virtual void slot_140();
    virtual void slot_148();
    virtual void slot_150();
    virtual void slot_158();
    virtual void slot_160();
    virtual void slot_168();
    virtual void slot_170();
    virtual void slot_178();
    virtual void slot_180();
    virtual void slot_188();
    virtual void slot_190();
    virtual void slot_198();
    virtual void slot_1a0();
    virtual Registry* slot_1a8();
};

// Looks up a value through a shared object and, if it is accepted, forwards it to a registry.
void BSScript_Internal_BindCObject(Wrapper* wrapper, void* owner, Allocator* allocator, Query* query)
{
    Shared* shared = 0;
    uint32_t value = 0;
    if (wrapper->node->shared) {
        shared = wrapper->node->shared;
        _InterlockedIncrement(reinterpret_cast<long*>(&shared->refCount));
    }
    if (query->slot_60(&shared->field_10, &value)) {
        void* item = allocator->slot_38(0x40, owner);
        if (allocator->slot_08(value, item) || item == allocator->slot_30()) {
            BSScript_ObjectBindPolicy_BindObject(query->slot_1a8(), wrapper, item);
        }
    }
    if (shared) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&shared->refCount)) == 0) {
            shared->destroy(1);
        }
    }
}
}   // namespace f4m_14147c8b0

// @f4 0x14147cf80
// BSTArray<BSTSmartPointer<GameScript::Internal::DistanceEventData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_4d5d4499cf4c75fd4f39634cfb705d5c> >   bstarray.h:614
namespace f4m_14147cf90 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
static inline void freeStorage(void *object) {
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
  MemoryManager_Deallocate(&DAT_1438cc980, object, false);
}
struct ScriptObject {
  unsigned BSScript_Object_DecRef();
  void BSScript_Object_dtor();
};
struct Registration {
  long references;
  ScriptObject *receiver;
  unsigned __int64 first, second;
};
struct EventList;
struct EventIterator {
  Registration **entry;
  EventIterator(EventList &list, unsigned index);
  EventIterator(const EventIterator &other) : entry(other.entry) {}
  ~EventIterator() {}
  EventIterator &operator=(const EventIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const EventIterator &other) const {
    return entry != other.entry;
  }
};
struct EventList {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  Registration **data() { return static_cast<Registration **>(allocator.data); }
  void BSTArray_Remove(unsigned index, unsigned number);
};
inline EventIterator::EventIterator(EventList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.data() + index;
}

enum VisitAction { Stop, Continue };
struct HandleVisitor {
  unsigned __int64 handle;
  VisitAction operator()(Registration *const &event, bool &remove) const {
    remove = event && (event->first == handle || event->second == handle);
    return Continue;
  }
};
void BSTArray_ConditionalRemove_3(EventList &list, const HandleVisitor &visit,
                   bool unordered) {
  EventIterator it(list, 0u);
  VisitAction action = Continue;
  while (it != EventIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.data());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = 1u;
        if (remaining < moved)
          moved = remaining;
        Registration *event = list.data()[index];
        if (event) {
          if (!_InterlockedDecrement(&event->references)) {
            ScriptObject *object = event->receiver;
            if (object && !object->BSScript_Object_DecRef()) {
              object->BSScript_Object_dtor();
              freeStorage(object);
            }
            freeStorage(event);
          }
        }
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.data(), index, source, moved, sizeof(event));
        --list.count.size;
        it = EventIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.data());
        list.BSTArray_Remove(index, 1);
        it = EventIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace f4m_14147cf90

// @f4 0x14147d1d0
// BSTArray<BSTSmartPointer<GameScript::Internal::DistanceEventData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_5e08f0670a017c830cdd0f4ee8ef048d> >   bstarray.h:614
namespace f4m_14147d1e0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
static inline void freeStorage(void *object) {
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
  MemoryManager_Deallocate(&DAT_1438cc980, object, false);
}
struct ScriptObject {
  unsigned BSScript_Object_DecRef();
  void BSScript_Object_dtor();
};
struct Registration {
  long references;
  ScriptObject *receiver;
  unsigned __int64 first, second;
  bool matches(ScriptObject *object, unsigned __int64 a,
               unsigned __int64 b) const {
    return receiver == object &&
           ((a == first && b == second) || (a == second && b == first));
  }
};
struct EventList;
struct EventIterator {
  Registration **entry;
  EventIterator(EventList &list, unsigned index);
  EventIterator(const EventIterator &other) : entry(other.entry) {}
  ~EventIterator() {}
  EventIterator &operator=(const EventIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const EventIterator &other) const {
    return entry != other.entry;
  }
};
struct EventList {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  Registration **data() { return static_cast<Registration **>(allocator.data); }
  void BSTArray_Remove(unsigned index, unsigned number);
};
inline EventIterator::EventIterator(EventList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.data() + index;
}

enum VisitAction { Stop, Continue };
struct PairVisitor {
  ScriptObject *const &receiver;
  const unsigned __int64 &first, &second;
  VisitAction operator()(Registration *const &registration,
                         bool &remove) const {
    remove = registration->matches(receiver, first, second);
    return Continue;
  }
};
void BSTArray_ConditionalRemove(EventList &list, const PairVisitor &visit, bool unordered) {
  EventIterator it(list, 0u);
  VisitAction action = Continue;
  while (it != EventIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.data());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = 1u;
        if (remaining < moved)
          moved = remaining;
        Registration *event = list.data()[index];
        if (event) {
          if (!_InterlockedDecrement(&event->references)) {
            ScriptObject *object = event->receiver;
            if (object && !object->BSScript_Object_DecRef()) {
              object->BSScript_Object_dtor();
              freeStorage(object);
            }
            freeStorage(event);
          }
        }
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.data(), index, source, moved, sizeof(event));
        --list.count.size;
        it = EventIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.data());
        list.BSTArray_Remove(index, 1);
        it = EventIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace f4m_14147d1e0

// @f4 0x14147d430
// BSTArray<BSTSmartPointer<GameScript::Internal::DistanceEventData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_a1e88d93bbeb1b2897aa819eaafd4d8c> >   bstarray.h:614
namespace f4m_14147d440 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
static inline void freeStorage(void *object) {
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
  MemoryManager_Deallocate(&DAT_1438cc980, object, false);
}
struct ScriptObject {
  unsigned BSScript_Object_DecRef();
  void BSScript_Object_dtor();
};
struct Registration {
  long references;
  ScriptObject *receiver;
  unsigned __int64 first, second;
};
struct EventList;
struct EventIterator {
  Registration **entry;
  EventIterator(EventList &list, unsigned index);
  EventIterator(const EventIterator &other) : entry(other.entry) {}
  ~EventIterator() {}
  EventIterator &operator=(const EventIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const EventIterator &other) const {
    return entry != other.entry;
  }
};
struct EventList {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  Registration **data() { return static_cast<Registration **>(allocator.data); }
  void BSTArray_Remove(unsigned index, unsigned number);
};
inline EventIterator::EventIterator(EventList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.data() + index;
}

enum VisitAction { Stop, Continue };
struct ReceiverVisitor {
  ScriptObject *const &receiver;
  VisitAction operator()(Registration *const &event, bool &remove) const {
    remove = event->receiver == receiver;
    return Continue;
  }
};
void BSTArray_ConditionalRemove_2(EventList &list, const ReceiverVisitor &visit,
                   bool unordered) {
  EventIterator it(list, 0u);
  VisitAction action = Continue;
  while (it != EventIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.data());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = 1u;
        if (remaining < moved)
          moved = remaining;
        Registration *event = list.data()[index];
        if (event) {
          if (!_InterlockedDecrement(&event->references)) {
            ScriptObject *object = event->receiver;
            if (object && !object->BSScript_Object_DecRef()) {
              object->BSScript_Object_dtor();
              freeStorage(object);
            }
            freeStorage(event);
          }
        }
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.data(), index, source, moved, sizeof(event));
        --list.count.size;
        it = EventIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.data());
        list.BSTArray_Remove(index, 1);
        it = EventIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace f4m_14147d440

// @f4 0x14147d6e0
// BSCore::CreateThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &),<lambda_a3690e0998d05cccf6e570d26a24dd84> >   bstscrapfunction.h:51
namespace f4m_14147d6f0 {
class ScrapHeap;

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern const void* DAT_142db5fc8[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t alignment);

// Captured state of the script callback lambda.
struct CallbackCapture
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// Allocator that takes memory from the calling thread's scrap heap.
struct ScrapAllocator
{
    ScrapAllocator() {}
    ~ScrapAllocator() {}

    void* Allocate(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return ScrapHeap_Allocate(DAT_1438cc980.GetThreadScrapHeap(), size, 8);
    }
};

// Heap-held callable: vtable, the lambda capture and its allocator.
struct CallbackImpl
{
    CallbackImpl(const CallbackCapture& capture, const ScrapAllocator& alloc = ScrapAllocator())
        : vtable(DAT_142db5fc8), callee(capture), allocator(alloc)
    {
    }

    const void* const* vtable;
    CallbackCapture callee;
    ScrapAllocator allocator;
};

// Function wrapper for a script callback taking a scrap array of variables: inline storage, then the
// pointer to the heap-held callable.
struct ScriptCallback
{
    uint64_t space[3];
    CallbackImpl* impl;

    void DoAlloc(CallbackCapture value, ScrapAllocator allocator)
    {
        void* memory = allocator.Allocate(sizeof(CallbackImpl));
        impl = memory ? ::new (memory) CallbackImpl(value) : 0;
    }

    void Reset(CallbackCapture value) { DoAlloc(value, ScrapAllocator()); }

    ScriptCallback* BSCore_CreateThreadScrapFunction(CallbackCapture capture);
};

// Builds the wrapper from a lambda: the callable is allocated from the thread's scrap heap.
ScriptCallback* ScriptCallback::BSCore_CreateThreadScrapFunction(CallbackCapture capture)
{
    Reset(capture);
    return this;
}
}   // namespace f4m_14147d6f0

// @f4 0x14147d780
// BSScript::ErrorLogger::PostError<<lambda_47fb9cba502debe7eadb015ef20a4823> >   bsscripterrorlogger.h:236
namespace f4m_14147d790 {
extern char DAT_142db5f40;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142db5f40;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14147d790

// @f4 0x14147d800
// BSScript::ErrorLogger::PostError<<lambda_6706071d475a9d1117345e8a9240351a> >   bsscripterrorlogger.h:236
namespace f4m_14147d810 {
extern char DAT_142db5f70;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_2(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142db5f70;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14147d810

// @f4 0x14147d880
// BSScript::IVirtualMachine::PostErrorToLogger<char const [24]>   bsscriptivirtualmachine.h:537
namespace f4m_14147d890 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142d8dce0;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8dce0;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14147d890

// @f4 0x14147d900
// BSScript::IVirtualMachine::PostErrorToLogger<char const [97]>   bsscriptivirtualmachine.h:537
namespace f4m_14147d910 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142d8dce0;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_2(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8dce0;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14147d910

// @f4 0x14147d980
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_403c2f175212f070fc3099ef2bb7d37f> >   bsscriptivirtualmachine.h:537
namespace f4m_14147d990 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142db5f58;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_3(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142db5f58;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14147d990

// @f4 0x14147da00
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_7bc3597ff58c6b9197f232777dc06e11> >   bsscriptivirtualmachine.h:537
namespace f4m_14147da10 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142db5f28;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_4(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142db5f28;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14147da10

// @f4 0x14147dd30
// BSTArray<BSTSmartPointer<GameScript::Internal::DistanceEventData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::BSTArray<BSTSmartPointer<GameScript::Internal::DistanceEventData,BSTSmartPoin   bstarray.inl:43
namespace f4m_14147dd40 {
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
}   // namespace f4m_14147dd40

// @f4 0x14147de80
// BSScript::Internal::CachedErrorMessageImpl<<lambda_403c2f175212f070fc3099ef2bb7d37f> >::CachedErrorMessageImpl<<lambda_403c2f175212f070fc3099ef2bb7d37f> >   bsscripterrorlogger.h:159
namespace f4m_14147de90 {
struct ErrorContext;
struct CachedErrorMessage;

struct FixedString
{
    const char* text;
};

extern const void* const DAT_142db5f58[];

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* message);
void BSFixedString_ctor(FixedString* text);

struct CachedErrorMessage
{
    const void* dispatch;
    const ErrorContext* context;
    FixedString cachedText;

    CachedErrorMessage* Internal_CachedErrorMessageImpl_ctor(const ErrorContext* source);
};

CachedErrorMessage* CachedErrorMessage::Internal_CachedErrorMessageImpl_ctor(const ErrorContext* source)
{
    BSScript_ICachedErrorMessage_ctor(this);
    context = source;
    dispatch = DAT_142db5f58;
    BSFixedString_ctor(&cachedText);
    return this;
}
}   // namespace f4m_14147de90

// @f4 0x14147dec0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_47fb9cba502debe7eadb015ef20a4823> >::CachedErrorMessageImpl<<lambda_47fb9cba502debe7eadb015ef20a4823> >   bsscripterrorlogger.h:159
namespace f4m_14147ded0 {
extern char DAT_142db5f40;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_2(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142db5f40;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_14147ded0

// @f4 0x14147df00
// BSScript::Internal::CachedErrorMessageImpl<<lambda_6706071d475a9d1117345e8a9240351a> >::CachedErrorMessageImpl<<lambda_6706071d475a9d1117345e8a9240351a> >   bsscripterrorlogger.h:159
namespace f4m_14147df10 {
extern char DAT_142db5f70;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_3(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142db5f70;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_14147df10

// @f4 0x14147df40
// BSScript::Internal::CachedErrorMessageImpl<<lambda_7bc3597ff58c6b9197f232777dc06e11> >::CachedErrorMessageImpl<<lambda_7bc3597ff58c6b9197f232777dc06e11> >   bsscripterrorlogger.h:159
namespace f4m_14147df50 {
extern char DAT_142db5f28;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_4(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142db5f28;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_14147df50

// @f4 0x14147e030
// GameScript::Internal::DistanceEventData::DistanceEventData   bgsgamescriptdistanceeventhandler.cpp:52
namespace f4m_14147e040 {
struct Resource;
void BSScript_Object_IncRef(Resource* resource);

struct ResourceRef
{
    Resource* resource;

    void CopyFrom(const ResourceRef& source)
    {
        resource = source.resource;
        if (source.resource)
            BSScript_Object_IncRef(source.resource);
    }
};

struct EffectInstance
{
    uint32_t state;
    ResourceRef resource;
    void* owner;
    void* target;
    float rangeSquared;
    uint32_t flags;
};

EffectInstance* Internal_DistanceEventData_ctor(EffectInstance* effect, const ResourceRef& resource,
                             void* owner, void* target, uint32_t flags, float range)
{
    effect->state = 0;
    effect->resource.CopyFrom(resource);
    effect->owner = owner;
    effect->flags = flags;
    effect->target = target;
    effect->rangeSquared = range * range;
    return effect;
}
}   // namespace f4m_14147e040

// @f4 0x14147e0a0
// BSTArray<BSTSmartPointer<GameScript::Internal::DistanceEventData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::~BSTArray<BSTSmartPointer<GameScript::Internal::DistanceEventData,BSTSmartPoi   bstarray.inl:155
namespace f4m_14147e0b0 {
extern "C" {
void Internal_DistanceEventData_scalar_deleting_destructor(void* aObject, uint32_t aFlag);
void BSTArrayBase_dtor(void* aBase);
void BSTArrayHeapAllocator_dtor(void* aSelf);
}

struct RefCountedObject {
    volatile long refCount;
};

// src: reasoned from layout and callees — BSTArray<T*>::Release, drops each element's intrusive reference.
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void ReleaseElements();
};

void PointerArray::ReleaseElements()
{
    RefCountedObject** items = static_cast<RefCountedObject**>(this->data);
    if (items) {
        uint32_t count = this->size;
        if (count) {
            size_t n = count;
            do {
                RefCountedObject* obj = *items;
                if (obj && _InterlockedDecrement(&obj->refCount) == 0)
                    Internal_DistanceEventData_scalar_deleting_destructor(obj, 1);
                ++items;
            } while (--n);
        }
        this->Deallocate();
        this->size = 0;
    }
    BSTArrayBase_dtor(&this->size);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14147e0b0

// @f4 0x14147e190
// BSTThreadScrapFunction<void __cdecl(BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &,TESObjectREFR *,TESObjectREFR *,float,enum GameScript::Internal::DistanceEventData::Event   bstscrapfunction.h:95
namespace f4m_14147e1a0 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void BSTThreadScrapFunction_dtor();
};

void ObjectStub::BSTThreadScrapFunction_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_14147e1a0

// @f4 0x14147e200
// BSScript::Internal::CachedErrorMessageImpl<<lambda_403c2f175212f070fc3099ef2bb7d37f> >::~CachedErrorMessageImpl<<lambda_403c2f175212f070fc3099ef2bb7d37f> >
namespace f4m_14147e210 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14147e210

// @f4 0x14147e220
// BSScript::Internal::CachedErrorMessageImpl<<lambda_47fb9cba502debe7eadb015ef20a4823> >::~CachedErrorMessageImpl<<lambda_47fb9cba502debe7eadb015ef20a4823> >
namespace f4m_14147e230 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_2();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_2()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14147e230

// @f4 0x14147e240
// BSScript::Internal::CachedErrorMessageImpl<<lambda_6706071d475a9d1117345e8a9240351a> >::~CachedErrorMessageImpl<<lambda_6706071d475a9d1117345e8a9240351a> >
namespace f4m_14147e250 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_3();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_3()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14147e250

// @f4 0x14147e260
// BSScript::Internal::CachedErrorMessageImpl<<lambda_7bc3597ff58c6b9197f232777dc06e11> >::~CachedErrorMessageImpl<<lambda_7bc3597ff58c6b9197f232777dc06e11> >
namespace f4m_14147e270 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_4();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_4()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14147e270

// @f4 0x14147e290
// std::_Func_class<void,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &,TESObjectREFR *,TESObjectREFR *,float,enum GameScript::Internal::DistanceEventData::EventType,std::_Nil   functional:516
namespace f4m_14147e2a0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_14147e2a0

// @f4 0x14147e2e0
// std::function<void __cdecl(BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &,TESObjectREFR *,TESObjectREFR *,float,enum GameScript::Internal::DistanceEventData::EventType)>::~   functional:637
namespace f4m_14147e2f0 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor();
};

void ObjectStub::std_function_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_14147e2f0

// @f4 0x14147e330
// GameScript::Internal::DistanceEventData::~DistanceEventData
namespace f4m_14147e340 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

struct HeldObject;
int32_t BSScript_Object_DecRef(HeldObject* object);
void BSScript_Object_dtor(HeldObject* object);

struct ObjectHolder {
    void Internal_DistanceEventData_dtor();

    uint64_t unk00;
    HeldObject* object;
};

// Destroys and frees the held object when it is no longer in use.
void ObjectHolder::Internal_DistanceEventData_dtor() {
    HeldObject* held = object;
    if (held && BSScript_Object_DecRef(held) == 0) {
        BSScript_Object_dtor(held);
        GetMemoryManager().Deallocate(held, false);
    }
}
}   // namespace f4m_14147e340

// @f4 0x14147e3a0
// BSTSmartPointer<GameScript::Internal::DistanceEventData,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_14147e3b0 {
struct RefObject
{
    long refCount;
};

struct RefPointer
{
    RefObject* pointer;
};

void Internal_DistanceEventData_scalar_deleting_destructor(RefObject* object, int decrement);

RefPointer* BSTSmartPointer_op_assign(RefPointer* target, RefPointer* source)
{
    RefObject* newPointer = source->pointer;
    RefObject* oldPointer = target->pointer;
    if (newPointer != oldPointer)
    {
        if (newPointer != NULL)
            _InterlockedIncrement(&newPointer->refCount);
        target->pointer = newPointer;
        if (oldPointer != NULL)
        {
            if (_InterlockedDecrement(&oldPointer->refCount) == 0)
                Internal_DistanceEventData_scalar_deleting_destructor(oldPointer, 1);
        }
    }
    return target;
}
}   // namespace f4m_14147e3b0

// @f4 0x14147e3e0
// BSTSmartPointer<GameScript::Internal::DistanceEventData,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_14147e3f0 {
extern "C" void Internal_DistanceEventData_scalar_deleting_destructor(void* self, uint32_t flag);

struct RefCounted_1412fffe0 {
    long refCount;
};

extern "C" RefCounted_1412fffe0** BSTSmartPointer_op_assign_2(RefCounted_1412fffe0** self, RefCounted_1412fffe0* ptr)
{
    RefCounted_1412fffe0* old = *self;
    if (ptr != old) {
        if (ptr != nullptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
        *self = ptr;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                Internal_DistanceEventData_scalar_deleting_destructor(old, 1);
            }
        }
    }
    return self;
}
}   // namespace f4m_14147e3f0

// @f4 0x14147e4a0
// std::_Func_class<void,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &,TESObjectREFR *,TESObjectREFR *,float,enum GameScript::Internal::DistanceEventData::EventType,std::_Nil   functional:516
namespace f4m_14147e4b0 {
// A stored callable keeps its three inline words first and the allocated target at 0x18.
// src: reasoned name — the layout and the bad_function_call check identify a std::function-style holder.
struct CallbackTarget {
    virtual void* Clone(void*) = 0;
    virtual void* Relocate(void*) = 0;
    virtual void Invoke(uint64_t&, uint64_t&&, uint64_t&&, uint64_t&&, uint64_t&&) = 0;
};

class ScriptEventCallback {
    void* inlineStorage[3];
    CallbackTarget* target;

public:
    // src: reasoned name — forwards one referenced argument and four 64-bit values to the stored target.
    void Dispatch(uint64_t& context, uint64_t a, uint64_t b, uint64_t c, uint64_t d) const;
};

void ScriptEventCallback::Dispatch(uint64_t& context, uint64_t a, uint64_t b, uint64_t c, uint64_t d) const
{
    if (!target)
        std::_Xbad_function_call();
    target->Invoke(context, std::forward<uint64_t>(a), std::forward<uint64_t>(b),
                   std::forward<uint64_t>(c), std::forward<uint64_t>(d));
}
}   // namespace f4m_14147e4b0

// @f4 0x14147e4f0
// BSTSmartPointer<GameScript::Internal::DistanceEventData,BSTSmartPointerIntrusiveRefCount>::`scalar deleting destructor'
namespace f4m_14147e500 {
extern "C" void Internal_DistanceEventData_scalar_deleting_destructor(void* self, int flag);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_141472ad0_Struct
{
    long* refCount;
};

extern "C" FUN_141472ad0_Struct* BSTSmartPointer_scalar_deleting_destructor(FUN_141472ad0_Struct* self, int flags)
{
    long* rc = self->refCount;
    if (rc != nullptr) {
        if (_InterlockedDecrement(rc) == 0) {
            Internal_DistanceEventData_scalar_deleting_destructor(rc, 1);
        }
    }
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_14147e500

// @f4 0x14147e560
// BSScript::Internal::CachedErrorMessageImpl<<lambda_403c2f175212f070fc3099ef2bb7d37f> >::`scalar deleting destructor'
namespace f4m_14147e570 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_403c2f17 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_403c2f17* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_403c2f17* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_403c2f17* CachedErrorMessageImpl_403c2f17::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14147e570

// @f4 0x14147e5d0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_47fb9cba502debe7eadb015ef20a4823> >::`scalar deleting destructor'
namespace f4m_14147e5e0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_47fb9cba {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_47fb9cba* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_47fb9cba* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_47fb9cba* CachedErrorMessageImpl_47fb9cba::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14147e5e0

// @f4 0x14147e640
// BSScript::Internal::CachedErrorMessageImpl<<lambda_6706071d475a9d1117345e8a9240351a> >::`scalar deleting destructor'
namespace f4m_14147e650 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_6706071d {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_6706071d* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_6706071d* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_6706071d* CachedErrorMessageImpl_6706071d::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14147e650

// @f4 0x14147e6b0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_7bc3597ff58c6b9197f232777dc06e11> >::`scalar deleting destructor'
namespace f4m_14147e6c0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_7bc3597f {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_7bc3597f* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_7bc3597f* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_7bc3597f* CachedErrorMessageImpl_7bc3597f::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14147e6c0

// @f4 0x14147e720
// std::_Func_base<void,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &,TESObjectREFR *,TESObjectREFR *,float,enum GameScript::Internal::DistanceEventData::EventType,std::_Nil,
namespace f4m_14147e730 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142db5ee8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_base_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142db5ee8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14147e730

// @f4 0x14147e770
// std::_Func_impl<std::_Callable_obj<<lambda_80a2a17f893f4b761fa7dc30420eeb9f>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &,TESObje
namespace f4m_14147e780 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142db5ee8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142db5ee8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14147e780

// @f4 0x14147e7c0
// std::_Func_impl<std::_Callable_obj<<lambda_a3690e0998d05cccf6e570d26a24dd84>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_14147e7d0 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_142ca2068[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink14147e7d0 {
    const void* const* vftable;

    EventSink14147e7d0* std_Func_impl_scalar_deleting_destructor_2(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink14147e7d0* EventSink14147e7d0::std_Func_impl_scalar_deleting_destructor_2(uint32_t flags)
{
    vftable = DAT_142ca2068;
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
}   // namespace f4m_14147e7d0

// @f4 0x14147e810
// GameScript::Internal::DistanceEventData::`scalar deleting destructor'
namespace f4m_14147e820 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned);
void  MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct Shared_14147e820
{
    int32_t BSScript_Object_DecRef(); // drops a reference; returns the count left
    void    BSScript_Object_dtor(); // destructor
};

struct Holder_14147e820
{
    void* Internal_DistanceEventData_scalar_deleting_destructor(uint32_t flags);

    uint64_t          unk00;
    Shared_14147e820* shared; // 0x08
};

// The deleting destructor, written out by hand: releases the shared object, then frees this one when asked to.
void* Holder_14147e820::Internal_DistanceEventData_scalar_deleting_destructor(uint32_t flags)
{
    Shared_14147e820* object = shared;
    if (object && object->BSScript_Object_DecRef() == 0)
    {
        object->BSScript_Object_dtor();
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), object, false);
    }
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace f4m_14147e820

// @f4 0x14147e8c0
// GameScript::DistanceEventHandler::`scalar deleting destructor'
namespace f4m_14147e8d0 {
extern "C" {
void BSTArray_dtor(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
long _InterlockedDecrement(long*);

extern void* DAT_1459da220;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142db5d08;
}

struct RefCounted {
    void** vtbl;
    long refs;
};

struct DistanceEventHandler {
    void* vptr;
    char pad0[8];
    RefCounted* ref;
    char pad1[8];
    char arr[0x10];
};

namespace GameScript {

// Scalar deleting destructor of DistanceEventHandler: install the vftable, destroy the
// owned array, release the intrusive pointer, then free the object when the flag asks for it.
// src: RTTI
DistanceEventHandler* Destroy(DistanceEventHandler* self, unsigned int flags)
{
    self->vptr = (void*)&DAT_142db5d08;
    BSTArray_dtor(&self->arr);

    RefCounted* p = self->ref;
    if (p) {
        if (_InterlockedDecrement(&p->refs) == 0) {
            ((void(*)(RefCounted*, int))p->vtbl[0])(p, 1);
        }
    }

    DAT_1459da220 = 0;

    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}

}
}   // namespace f4m_14147e8d0

// @f4 0x14147e960
// BSTArray<BSTSmartPointer<GameScript::Internal::DistanceEventData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_14147e970 {
// The reference count that BSTSmartPointerIntrusiveRefCount uses.  src: modding community (Buffout 4 PDB)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

namespace GameScript {
namespace Internal {
// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class DistanceEventData : public BSIntrusiveRefCounted {
};
}
}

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

typedef BSTSmartPointer<GameScript::Internal::DistanceEventData, BSTSmartPointerIntrusiveRefCount> GameScript_Internal_DistanceEventDataPtr;

// BSTArray<BSTSmartPointer<GameScript::Internal::DistanceEventData, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct GameScript_Internal_DistanceEventDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const GameScript_Internal_DistanceEventDataPtr& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t GameScript_Internal_DistanceEventDataPtrArray::Add(const GameScript_Internal_DistanceEventDataPtr& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(GameScript_Internal_DistanceEventDataPtr));
    if (index != (uint32_t)-1) {
        new (&static_cast<GameScript_Internal_DistanceEventDataPtr*>(data)[index]) GameScript_Internal_DistanceEventDataPtr(item);
    }
    return index;
}
}   // namespace f4m_14147e970

// @f4 0x14147e9d0
// BSTArray<BSTSmartPointer<GameScript::Internal::DistanceEventData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14147e9e0 {
struct BSTSmartPointerGameScript_Internal_DistanceEventDataBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<GameScript::Internal::DistanceEventData,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<GameScript::Internal::DistanceEventData,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerGameScript_Internal_DistanceEventDataBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerGameScript_Internal_DistanceEventDataBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<GameScript::Internal::DistanceEventData,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_14147e9e0

// @f4 0x14147ea20
// BSTArray<BSTSmartPointer<GameScript::Internal::DistanceEventData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14147ea30 {
// Ref-counted distance event payload; the intrusive count sits at offset 0 // src: PDB 1.10.155
struct DistanceEventData
{
    long uiRefCount;                   // src: PDB 1.10.155
};

// BSTArray<BSTSmartPointer<DistanceEventData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>
// src: PDB 1.10.155
struct DistanceEventArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// GameScript::Internal::DistanceEventData::`scalar deleting destructor' // src: PDB 1.10.155
void Internal_DistanceEventData_scalar_deleting_destructor(DistanceEventData* apData, int abFreeMemory);

// BSTArray<BSTSmartPointer<DistanceEventData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Clear
// src: PDB 1.10.155
void BSTArray_Clear(DistanceEventArray* this_, bool abFreeMemory)
{
    DistanceEventData** pBuffer = static_cast<DistanceEventData**>(this_->allocator.data);
    if (pBuffer)
    {
        unsigned int iSize = this_->base.size;
        if (iSize != 0)
        {
            for (unsigned __int64 i = iSize; i != 0; --i)
            {
                DistanceEventData* pData = *pBuffer;
                if (pData && _InterlockedDecrement(&pData->uiRefCount) == 0)
                    Internal_DistanceEventData_scalar_deleting_destructor(pData, 1);
                ++pBuffer;
            }
        }
        if (abFreeMemory)
            this_->allocator.Deallocate();
        this_->base.size = 0;
    }
}
}   // namespace f4m_14147ea30

// @f4 0x14147eaa0
// BSTArray<BSTSmartPointer<GameScript::Internal::DistanceEventData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14147eab0 {
struct RefCounted
{
    long refCount;
};

void Internal_DistanceEventData_scalar_deleting_destructor(RefCounted* object, int flags);

struct RefArray
{
    RefCounted** items;
};

void BSTArray_DestructItems(RefArray* array, uint32_t start, uint32_t count)
{
    RefCounted** slot = &array->items[start];
    for (uint32_t i = 0; i < count; ++i)
    {
        RefCounted* object = *slot;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            Internal_DistanceEventData_scalar_deleting_destructor(object, 1);
        ++slot;
    }
}
}   // namespace f4m_14147eab0

// @f4 0x14147eaf0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_403c2f175212f070fc3099ef2bb7d37f> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_14147eb00 {
extern uint64_t DAT_1458d4170;
extern int DAT_1458d4178;
extern char DAT_142c4bb83;
extern char QEmptyString_2_destroy_empty;

void BSFixedString_ctor_2(void*, void*);
void atexit_f(void*);
void Internal_DistanceEventData_ConvertToLogMessage(void*, void*, void*);
void BSFixedString_op_assign(void*, void*);

// The message node the resolved pair points at (stand-in, Q5 flagged until include/ has it).
struct Node_14147eb00 {
    void* head;                 // +0x00
};

// The resolved link: message node plus the follow-up element.
struct Pair_14147eb00 {
    Node_14147eb00* node;       // +0x00
    void* tail;                 // +0x08
};

// CachedErrorMessageImpl's element view (RTTI, virtual slot 1); stand-in layout (Q5 flagged).
struct Impl_14147eb00 {
    void* vtbl;                 // +0x00
    Pair_14147eb00* link;       // +0x08
    uint64_t message;           // +0x10

    void Internal_CachedErrorMessageImpl_GetErrorMsg(void* out);
};

void Impl_14147eb00::Internal_CachedErrorMessageImpl_GetErrorMsg(void* out)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(&QEmptyString_2_destroy_empty);
    }
    if (message == DAT_1458d4170) {
        Pair_14147eb00* p = link;
        Node_14147eb00* n = p->node;
        void* t = p->tail;
        Internal_DistanceEventData_ConvertToLogMessage(n->head, t, &message);
    }
    return BSFixedString_op_assign(out, &message);
}
}   // namespace f4m_14147eb00

// @f4 0x14147eb80
// BSScript::Internal::CachedErrorMessageImpl<<lambda_47fb9cba502debe7eadb015ef20a4823> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_14147eb90 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor_2(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_47fb9cba_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_2(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_47fb9cba_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_14147eb90

// @f4 0x14147ec00
// BSScript::Internal::CachedErrorMessageImpl<<lambda_6706071d475a9d1117345e8a9240351a> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_14147ec10 {
struct BSFixedString_14147ec10 {
    const char* data;
    bool operator==(const BSFixedString_14147ec10& rhs) const { return data == rhs.data; }
};

extern "C" {
    extern uint32_t DAT_1458d4178;
    extern BSFixedString_14147ec10 DAT_1458d4170;
    extern const char DAT_142c4bb83[];
    extern const char DAT_142db5ec8[];
    void QEmptyString_2_destroy_empty_2();
    int atexit(void (*fn)());
    BSFixedString_14147ec10* BSFixedString_ctor_2(BSFixedString_14147ec10* self, const char* s);
    void BSStringT_SPrintF(void* buf, const char* fmt, const char* arg);
    BSFixedString_14147ec10* BSFixedString_op_shift_left(BSFixedString_14147ec10* self, const char* s);
    BSFixedString_14147ec10* BSFixedString_op_assign(BSFixedString_14147ec10* self, const BSFixedString_14147ec10& rhs);
}

struct BSStringT_14147ec10 {
    char buf[0x400];
    const char* pData;
    uint32_t size;
    BSStringT_14147ec10() : pData(0), size(0) {}
    const char* CStr() const { return pData ? pData : DAT_142c4bb83; }
};

struct CachedErrorMessageImpl_14147ec10 {
    void* vtbl;
    const char** pStr;
    BSFixedString_14147ec10 cachedMsg;

    // Formats and caches the error message string on first query.
    // src: PC_PDB_2019 0x14147ec10
    void GetErrorMsg(BSFixedString_14147ec10* arMessage) const;
};

void CachedErrorMessageImpl_14147ec10::GetErrorMsg(BSFixedString_14147ec10* arMessage) const {
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, DAT_142c4bb83);
        atexit(QEmptyString_2_destroy_empty_2);
    }
    if (cachedMsg == DAT_1458d4170) {
        const char* s = *pStr;
        {
            BSStringT_14147ec10 b;
            BSStringT_SPrintF(&b, DAT_142db5ec8, s);
            const char* c = b.CStr();
            BSFixedString_op_shift_left(const_cast<BSFixedString_14147ec10*>(&cachedMsg), c);
        }
    }
    BSFixedString_op_assign(arMessage, cachedMsg);
}
}   // namespace f4m_14147ec10

// @f4 0x14147ecd0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_7bc3597ff58c6b9197f232777dc06e11> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_14147ece0 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
extern void BSFixedString_op_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_f(void (*function)());
void QEmptyString_2_destroy_empty_2();
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];
extern const char DAT_142db5db0[];

// Lazily formatted script error message, cached in a BSFixedString.  src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda_7bc3597ff58c6b9197f232777dc06e11>
class CachedErrorMessage_14147ece0 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    const uint64_t** capture;
    BSFixedString message;
};

// src: RTTI (virtual slot 1 of CachedErrorMessageImpl<lambda_7bc3597f...>; format "Object with save ID 0x%016I64X is missing, ...")
void CachedErrorMessage_14147ece0::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        FormatTextBuffer(buffer, 0x400, DAT_142db5db0, **capture);
        message = buffer;
    }
    BSFixedString_op_assign(out, &message);
}
}   // namespace f4m_14147ece0

// @f4 0x14147ee10
// BSTArray<BSTSmartPointer<GameScript::Internal::DistanceEventData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14147ee20 {
struct BSTSmartPointerGameScript_Internal_DistanceEventDataBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<GameScript::Internal::DistanceEventData,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<GameScript::Internal::DistanceEventData,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerGameScript_Internal_DistanceEventDataBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmartPointerGameScript_Internal_DistanceEventDataBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BSTSmartPointer<GameScript::Internal::DistanceEventData,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_14147ee20

// @f4 0x14147ee60
// BSTArray<BSTSmartPointer<GameScript::Internal::DistanceEventData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_14147ee70 {
struct RefObj_14147ee70 {
    volatile long refCount;
};

struct Arr_14147ee70 {
    RefObj_14147ee70** data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

extern void Internal_DistanceEventData_scalar_deleting_destructor(RefObj_14147ee70* obj, uint32_t flag);

void BSTArray_Remove(Arr_14147ee70* arr, uint32_t index, uint32_t count) {
    uint32_t size = arr->base.size;
    if (count == size) {
        RefObj_14147ee70** p = arr->data;
        if (p) {
            if (size) {
                size_t i = size;
                do {
                    RefObj_14147ee70* obj = *p;
                    if (obj) {
                        if (_InterlockedDecrement(&obj->refCount) == 0) {
                            Internal_DistanceEventData_scalar_deleting_destructor(obj, 1);
                        }
                    }
                    ++p;
                    --i;
                } while (i);
            }
            arr->base.size = 0;
        }
    } else {
        RefObj_14147ee70** p = arr->data + index;
        if (count) {
            size_t i = count;
            do {
                RefObj_14147ee70* obj = *p;
                if (obj) {
                    if (_InterlockedDecrement(&obj->refCount) == 0) {
                        Internal_DistanceEventData_scalar_deleting_destructor(obj, 1);
                    }
                }
                ++p;
                --i;
            } while (i);
        }
        arr->base.MoveItems(arr->data, index, index + count, arr->base.size - index - count, sizeof(RefObj_14147ee70*));
        arr->base.size -= count;
    }
}
}   // namespace f4m_14147ee70

// @f4 0x14147ef50
// BSTArray<BSTSmartPointer<GameScript::Internal::DistanceEventData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_14147ef60 {
namespace GameScript {
namespace Internal {
class DistanceEventData;
}
}

struct BSTSmartPointerIntrusiveRefCount;

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* object;
};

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
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x14147ef60
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<BSTSmartPointer<GameScript::Internal::DistanceEventData, BSTSmartPointerIntrusiveRefCount> > BSTArray<BSTSmartPointer<GameScript::Internal::DistanceEventData, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTSmartPointer<GameScript::Internal::DistanceEventData, BSTSmartPointerIntrusiveRefCount> >);
}   // namespace f4m_14147ef60

// @f4 0x14147efc0
// BSTArray<BSTSmartPointer<GameScript::Internal::DistanceEventData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_14147efd0 {
// addr: 0x140fdee10
// src: reasoned from PC_PDB_2019 0x140fdee10 (BSTArray<BSPointerHandleSmartPointer<Projectile handle>,BSTArrayHeapAllocator>::RemoveFast)

struct Item_140fdee10
{
    uint64_t ptr;
};

class Iterator_140fdee10
{
public:
    Iterator_140fdee10() : pItem(0) {}
    Iterator_140fdee10(Item_140fdee10* apItem) : pItem(apItem) {}
    Iterator_140fdee10(const Iterator_140fdee10& arOther) : pItem(arOther.pItem) {}

    Item_140fdee10* pItem;
};

class Array_140fdee10
{
public:
    bool empty() const { return uiSize == 0; }

    unsigned int IndexOf(Iterator_140fdee10 aWhere)
    {
        return static_cast<unsigned int>(aWhere.pItem - pData);
    }

    Iterator_140fdee10 At(unsigned int auiIndex)
    {
        if (empty())
            return Iterator_140fdee10();
        return Iterator_140fdee10(pData + auiIndex);
    }

    void BSTArray_RemoveFast(unsigned int auiIndex, unsigned int auiHowMany);
    Iterator_140fdee10 BSTArray_RemoveFast_2(Iterator_140fdee10 aWhere);

    Item_140fdee10* pData;   // 00
    uint32_t uiCapacity;     // 08
    uint32_t uiPad;          // 0c
    uint32_t uiSize;         // 10
};

Iterator_140fdee10 Array_140fdee10::BSTArray_RemoveFast_2(Iterator_140fdee10 aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    BSTArray_RemoveFast(uiIndex, 1);
    return At(uiIndex);
}
}   // namespace f4m_14147efd0

// @f4 0x14147f030
// BSTArray<BSTSmartPointer<GameScript::Internal::DistanceEventData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_14147f040 {
struct RefObj_141474650 {
    volatile long refCount;
};

struct Arr_141474650 {
    RefObj_141474650** data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

extern void Internal_DistanceEventData_scalar_deleting_destructor(RefObj_141474650* obj, uint32_t flag);

void BSTArray_RemoveFast(Arr_141474650* arr, uint32_t index, uint32_t count) {
    uint32_t rem = arr->base.size - index - count;
    uint32_t moveCount = count;
    if (rem < count) {
        moveCount = rem;
    }
    RefObj_141474650** it = arr->data + index;
    if (count) {
        size_t i = count;
        do {
            RefObj_141474650* p = *it;
            if (p) {
                if (_InterlockedDecrement(&p->refCount) == 0) {
                    Internal_DistanceEventData_scalar_deleting_destructor(p, 1);
                }
            }
            ++it;
            --i;
        } while (i);
    }
    arr->base.MoveItems(arr->data, index, arr->base.size - moveCount, moveCount, sizeof(RefObj_141474650*));
    arr->base.size -= count;
}
}   // namespace f4m_14147f040

// @f4 0x14147f110
// std::_Func_impl<std::_Callable_obj<<lambda_80a2a17f893f4b761fa7dc30420eeb9f>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &,TESObje   functional:239
namespace f4m_14147f120 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db5f88;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_80a2a17f893f4b761fa7dc30420eeb9f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_80a2a17f_Copy(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_142db5f88;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_14147f120

// @f4 0x14147f190
// std::_Func_impl<std::_Callable_obj<<lambda_a3690e0998d05cccf6e570d26a24dd84>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14147f1a0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db5fc8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's four captures.
struct ScriptArrayCallbackImpl4 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_a3690e0998d05cccf6e570d26a24dd84>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl4* ThreadScrapFunction_a3690e09_Copy(const ScriptArrayCallbackImpl4* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl4* copy = static_cast<ScriptArrayCallbackImpl4*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl4*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl4)));
    }
    if (copy) {
        copy->vtable = &DAT_142db5fc8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
    }
    return copy;
}
}   // namespace f4m_14147f1a0

// @f4 0x14147f220
// std::_Func_impl<std::_Callable_obj<<lambda_80a2a17f893f4b761fa7dc30420eeb9f>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &,TESObje   functional:239
namespace f4m_14147f230 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_80a2a17f...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda80a2a17fFuncImpl
{
    virtual Lambda80a2a17fFuncImpl* _Copy(void* where) = 0;
    virtual Lambda80a2a17fFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda80a2a17fFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda80a2a17fFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14147f230

// @f4 0x14147f280
// std::_Func_impl<std::_Callable_obj<<lambda_a3690e0998d05cccf6e570d26a24dd84>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14147f290 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_a3690e09...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdaa3690e09FuncImpl
{
    virtual Lambdaa3690e09FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaa3690e09FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaa3690e09FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaa3690e09FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14147f290

// @f4 0x14147f2e0
// std::_Func_impl<std::_Callable_obj<<lambda_80a2a17f893f4b761fa7dc30420eeb9f>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &,TESObje   functional:239
namespace f4m_14147f2f0 {
struct Target;
struct Source;

struct Inner {
    void lambda_80a2a17f_op_call(void* context, Target* target, Source* source, float weight, uint32_t flags);
};

struct Outer {
    void std_Func_impl_Do_call(void* context, Target* const& target, Source* const& source, const float& weight, const uint32_t& flags);

    uint64_t unk00;
    Inner inner;
};

// Forwards to the inner object.
void Outer::std_Func_impl_Do_call(void* context, Target* const& target, Source* const& source, const float& weight, const uint32_t& flags) {
    inner.lambda_80a2a17f_op_call(context, target, source, weight, flags);
}
}   // namespace f4m_14147f2f0

// @f4 0x14147f310
// std::_Func_impl<std::_Callable_obj<<lambda_a3690e0998d05cccf6e570d26a24dd84>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14147f320 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_a3690e09_op_call(void*);

void std_Func_impl_Do_call_2(Object* apArg1)
{
    lambda_a3690e09_op_call(&apArg1->m8);
}
}   // namespace f4m_14147f320

// @f4 0x14147f320
// std::_Callable_base<<lambda_80a2a17f893f4b761fa7dc30420eeb9f>,0>::_Get   xrefwrap:326
namespace f4m_14147f330 {
void* std_Callable_base_Get(void* value)
{
    return value;
}
}   // namespace f4m_14147f330

// @f4 0x14147f330
// std::_Callable_base<<lambda_80a2a17f893f4b761fa7dc30420eeb9f>,0>::_Get   xrefwrap:321
namespace f4m_14147f340 {
void* std_Callable_base_Get_2(void* value)
{
    return value;
}
}   // namespace f4m_14147f340

// @f4 0x14147f340
// std::_Callable_base<<lambda_a3690e0998d05cccf6e570d26a24dd84>,0>::_Get   xrefwrap:326
namespace f4m_14147f350 {
void* std_Callable_base_Get_3(void* value)
{
    return value;
}
}   // namespace f4m_14147f350

// @f4 0x14147f350
// std::_Callable_base<<lambda_a3690e0998d05cccf6e570d26a24dd84>,0>::_Get   xrefwrap:321
namespace f4m_14147f360 {
void* std_Callable_base_Get_4(void* value)
{
    return value;
}
}   // namespace f4m_14147f360

// @f4 0x14147f360
// std::_Func_impl<std::_Callable_obj<<lambda_80a2a17f893f4b761fa7dc30420eeb9f>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &,TESObje   functional:239
namespace f4m_14147f370 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14147f370

// @f4 0x14147f370
// std::_Func_impl<std::_Callable_obj<<lambda_a3690e0998d05cccf6e570d26a24dd84>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14147f380 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14147f380

// @f4 0x14147f380
// std::_Func_class<void,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &,TESObjectREFR *,TESObjectREFR *,float,enum GameScript::Internal::DistanceEventData::EventType,std::_Nil   functional:516
namespace f4m_14147f390 {
class NiPointer {
public:
    bool std_Func_class_Local();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local()
{
    return pointer == this;
}
}   // namespace f4m_14147f390

// @f4 0x14147f390
// std::_Func_impl<std::_Callable_obj<<lambda_80a2a17f893f4b761fa7dc30420eeb9f>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &,TESObje   functional:239
namespace f4m_14147f3a0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db5f88;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_80a2a17f893f4b761fa7dc30420eeb9f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_80a2a17f_Move(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_142db5f88;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_14147f3a0

// @f4 0x14147f410
// std::_Func_impl<std::_Callable_obj<<lambda_a3690e0998d05cccf6e570d26a24dd84>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14147f420 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db5fc8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's four captures.
struct ScriptArrayCallbackImpl4 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_a3690e0998d05cccf6e570d26a24dd84>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl4* ThreadScrapFunction_a3690e09_Move(const ScriptArrayCallbackImpl4* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl4* copy = static_cast<ScriptArrayCallbackImpl4*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl4*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl4)));
    }
    if (copy) {
        copy->vtable = &DAT_142db5fc8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
    }
    return copy;
}
}   // namespace f4m_14147f420

// @f4 0x14147f4b0
// std::_Func_impl<std::_Callable_obj<<lambda_80a2a17f893f4b761fa7dc30420eeb9f>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &,TESObje   functional:239
namespace f4m_14147f4c0 {
// src: reasoned name

extern unsigned char DAT_143826a40[];

void* std_Func_impl_Target_type()
{
    return DAT_143826a40;
}
}   // namespace f4m_14147f4c0

// @f4 0x14147f4c0
// std::_Func_impl<std::_Callable_obj<<lambda_a3690e0998d05cccf6e570d26a24dd84>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14147f4d0 {
// src: reasoned name

extern unsigned char DAT_143826a80[];

void* std_Func_impl_Target_type_2()
{
    return DAT_143826a80;
}
}   // namespace f4m_14147f4d0

// @f4 0x14147f4d0
// std::_Func_class<void,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &,TESObjectREFR *,TESObjectREFR *,float,enum GameScript::Internal::DistanceEventData::EventType,std::_Nil   functional:516
namespace f4m_14147f4e0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_14147f4e0

// @f4 0x14147f500
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_80a2a17f893f4b761fa7dc30420eeb9f>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusi   bstscrapstlallocator.h:105
namespace f4m_14147f510 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 24;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_14147f510

// @f4 0x14147f550
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_a3690e0998d05cccf6e570d26a24dd84>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_14147f560 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_2(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 48;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_14147f560

// @f4 0x14147f5e0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_80a2a17f893f4b761fa7dc30420eeb9f>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusi   bstscrapstlallocator.h:114
namespace f4m_14147f5f0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_14147f5f0

// @f4 0x14147f630
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_a3690e0998d05cccf6e570d26a24dd84>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_14147f640 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_2(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_14147f640

// @f4 0x142adef60
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142adef70 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142adef70

// @f4 0x142adef90
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142adefa0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142adefa0

// @f4 0x142adefa0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142adefb0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142adefb0

// @f4 0x142adefb0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142adefc0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142adefc0

// @f4 0x142adefc0
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142adefd0 {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_f;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sBaseObjectNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor_2(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142adefd0

// @f4 0x142adeff0
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142adf000 {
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
}   // namespace f4m_142adf000

// @f4 0x142adf020
// `anonymous namespace'::`dynamic initializer for 'sOnDistanceGreaterThanEvent''   bgsgamescriptdistanceeventhandler.cpp:21
namespace f4m_142adf030 {
class BSFixedString;
extern BSFixedString sOnDistanceGreaterThanEvent_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void destroy_sOnDistanceGreaterThanEvent();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnDistanceGreaterThan" event literal.
void InitializeOnDistanceGreaterThanFixedString()
{
    BSFixedString_ctor_2(&sOnDistanceGreaterThanEvent_f, "OnDistanceGreaterThan");
    atexit_f(destroy_sOnDistanceGreaterThanEvent);
}
}   // namespace f4m_142adf030

// @f4 0x142adf050
// `anonymous namespace'::`dynamic initializer for 'sOnDistanceLessThanEvent''   bgsgamescriptdistanceeventhandler.cpp:20
namespace f4m_142adf060 {
class BSFixedString;
extern BSFixedString sOnDistanceLessThanEvent_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void destroy_sOnDistanceLessThanEvent();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnDistanceLessThan" event literal.
void InitializeOnDistanceLessThanFixedString()
{
    BSFixedString_ctor_2(&sOnDistanceLessThanEvent_f, "OnDistanceLessThan");
    atexit_f(destroy_sOnDistanceLessThanEvent);
}
}   // namespace f4m_142adf060

// @f4 0x142adf080
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142adf090 {
class BSFixedString;

extern BSFixedString sSelfVarNameC_f;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sSelfVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor_2(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142adf090

// @f4 0x142adf0b0
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142adf0c0 {
class BSFixedString;

extern BSFixedString sStateVarNameC_f;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sStateVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor_2(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142adf0c0

// @f4 0x142adf0e0
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142adf0f0 {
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
}   // namespace f4m_142adf0f0

// @f4 0x142adf110
// ScriptShared::`dynamic initializer for 'sUserFlagConditional''   bgsgamescriptutils.h:49
namespace f4m_142adf120 {
class BSFixedString;

extern BSFixedString sUserFlagConditional_f;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void ScriptShared_destroy_sUserFlagConditional();
extern int atexit_f(void (*cleanup)());

void ScriptShared_init_sUserFlagConditional()
{
    BSFixedString_ctor_2(&sUserFlagConditional_f, "conditional");
    atexit_f(ScriptShared_destroy_sUserFlagConditional);
}
}   // namespace f4m_142adf120

// @f4 0x142bfbbe0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bfbbf0 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bfbbf0

// @f4 0x142bfbc40
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bfbc50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bfbc50

// @f4 0x142bfbc50
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bfbc60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bfbc60

// @f4 0x142bfbc60
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bfbc70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bfbc70

// @f4 0x142bfbc70
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bfbc80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bfbc80

// @f4 0x142bfbc80
// `anonymous namespace'::`dynamic atexit destructor for 'sOnDistanceGreaterThanEvent''
namespace f4m_142bfbc90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnDistanceGreaterThanEvent_f;
void BSFixedString_dtor(void *object);

void destroy_sOnDistanceGreaterThanEvent() { BSFixedString_dtor(&sOnDistanceGreaterThanEvent_f); }
}   // namespace f4m_142bfbc90

// @f4 0x142bfbc90
// `anonymous namespace'::`dynamic atexit destructor for 'sOnDistanceLessThanEvent''
namespace f4m_142bfbca0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnDistanceLessThanEvent_f;
void BSFixedString_dtor(void *object);

void destroy_sOnDistanceLessThanEvent() { BSFixedString_dtor(&sOnDistanceLessThanEvent_f); }
}   // namespace f4m_142bfbca0

// @f4 0x142bfbca0
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bfbcb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bfbcb0

// @f4 0x142bfbcb0
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bfbcc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bfbcc0

// @f4 0x142bfbcc0
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bfbcd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bfbcd0

// @f4 0x142bfbcd0
// ScriptShared::`dynamic atexit destructor for 'sUserFlagConditional''
namespace f4m_142bfbce0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_f;
void BSFixedString_dtor(void *object);

void ScriptShared_destroy_sUserFlagConditional() { BSFixedString_dtor(&sUserFlagConditional_f); }
}   // namespace f4m_142bfbce0

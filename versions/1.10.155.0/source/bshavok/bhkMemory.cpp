#include "f4_common.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <math.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x141dd62a0
// bhkThreadMemoryRouter::bhkThreadMemoryRouter   bhkmemory.cpp:72
namespace f4m_141dd62b0 {
void hkThreadMemory_ctor(uint64_t);
void hkMemoryRouter_ctor(uint64_t);
void BSFixedString_ctor(uint64_t, uint64_t);
void bhkThreadMemoryRouter_Init(uint64_t);

uint32_t *
bhkThreadMemoryRouter_ctor(uint32_t *argument1,uint64_t argument2,uint32_t argument3,char argument4,
             uint32_t argument5)

{
  *argument1 = 0;
  hkThreadMemory_ctor((uint64_t)(argument1 + 2));
  hkMemoryRouter_ctor((uint64_t)(argument1 + 0x70));
  argument1[0x90] = argument5;
  BSFixedString_ctor((uint64_t)(argument1 + 0x92),(uint64_t)(argument2));
  argument1[0x94] = argument3;
  argument1[0x95] = 0;
  *(uint8_t *)(argument1 + 0x96) = 0;
  if (argument4 == '\0') {
    bhkThreadMemoryRouter_Init((uint64_t)(argument1));
  }
  return argument1;
}
}   // namespace f4m_141dd62b0

// @f4 0x141dd6340
// bhkThreadMemoryRouter::~bhkThreadMemoryRouter   bhkmemory.cpp:81
namespace f4m_141dd6350 {
extern "C" void bhkThreadMemoryRouter_Quit(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void hkMemoryAllocator_dtor(void* self);
extern "C" void hkThreadMemory_releaseCachedMemory(void* self);
extern "C" void* DAT_142e454d8;

struct hkThreadMemory_141dd6350 {
    uint8_t unk00[8];
    void* vtable;
    uint8_t unk10[0x1b0];
    uint64_t unk1c0[17];
    uint8_t unk248[8];
};

extern "C" void bhkThreadMemoryRouter_dtor(hkThreadMemory_141dd6350* self)
{
    bhkThreadMemoryRouter_Quit(self);
    BSFixedString_dtor(&self->unk248);
    hkMemoryAllocator_dtor(&self->unk1c0);
    self->vtable = &DAT_142e454d8;
    hkThreadMemory_releaseCachedMemory(&self->vtable);
    hkMemoryAllocator_dtor(&self->vtable);
}
}   // namespace f4m_141dd6350

// @f4 0x141dd64b0
// bhkThreadMemoryRouter::Quit   bhkmemory.cpp:125
namespace f4m_141dd64c0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct hkResult
{
	hkResult() {}

	int m_enum;
};

namespace hkBaseSystem
{
	hkResult quitThread();
}

class hkThreadMemory
{
public:
	uint64_t unk000;
	uint64_t unk008;
	uint64_t unk010;
	uint64_t unk018;
	uint64_t unk020;
	uint64_t unk028;
	uint64_t unk030;
	uint64_t unk038;
	uint64_t unk040;
	uint64_t unk048;
	uint64_t unk050;
	uint64_t unk058;
	uint64_t unk060;
	uint64_t unk068;
	uint64_t unk070;
	uint64_t unk078;
	uint64_t unk080;
	uint64_t unk088;
	uint64_t unk090;
	uint64_t unk098;
	uint64_t unk0A0;
	uint64_t unk0A8;
	uint64_t unk0B0;
	uint64_t unk0B8;
	uint64_t unk0C0;
	uint64_t unk0C8;
	uint64_t unk0D0;
	uint64_t unk0D8;
	uint64_t unk0E0;
	uint64_t unk0E8;
	uint64_t unk0F0;
	uint64_t unk0F8;
	uint64_t unk100;
	uint64_t unk108;
	uint64_t unk110;
	uint64_t unk118;
	uint64_t unk120;
	uint64_t unk128;
	uint64_t unk130;
	uint64_t unk138;
	uint64_t unk140;
	uint64_t unk148;
	uint64_t unk150;
	uint64_t unk158;
	uint64_t unk160;
	uint64_t unk168;
	uint64_t unk170;
	uint64_t unk178;
	uint64_t unk180;
	uint64_t unk188;
	uint64_t unk190;
	uint64_t unk198;
	uint64_t unk1A0;
	uint64_t unk1A8;
	uint64_t unk1B0;
};

class hkMemoryRouter
{
public:
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	uint64_t unk20;
	uint64_t unk28;
	uint64_t unk30;
	uint64_t unk38;
	uint64_t unk40;
	uint64_t unk48;
	uint64_t unk50;
	uint64_t unk58;
	uint64_t unk60;
	uint64_t unk68;
	uint64_t unk70;
	uint64_t unk78;
};

template <class Bits, class Storage>
class hkFlags
{
public:
	hkFlags(Bits aValue) : m_storage(static_cast<Storage>(aValue)) {}

	Storage m_storage;
};

class hkMemorySystem
{
public:
	enum FlagBits
	{
		FLAG_PERSISTENT = 1,
		FLAG_TEMPORARY = 2
	};

	static hkMemorySystem& getInstance();

	virtual ~hkMemorySystem();
	virtual void V01();
	virtual void V02();
	virtual void V03();
	virtual void threadQuit(hkMemoryRouter& arRouter, hkFlags<FlagBits, int> aFlags);
};

class BSIntrusiveRefCounted
{
public:
	volatile uint32_t uiRefCount;
};

class bhkThreadMemoryRouter : public BSIntrusiveRefCounted
{
public:
	void Quit();

	hkThreadMemory ThreadMemory;
	hkMemoryRouter Router;
	hkMemorySystem::FlagBits eMemFlags;
	const char* Name;
	uint32_t uiStackSize;
	uint32_t iThreadID;
	bool bInit;
};

extern BSSpinLock bhkThreadMemoryRouter_LockS;

// src: PC_PDB_2019 0x141dd64c0
void bhkThreadMemoryRouter::Quit()
{
	if (bInit)
	{
		bhkThreadMemoryRouter_LockS.Lock();
		if (GetCurrentThreadId() == iThreadID)
			hkBaseSystem::quitThread();
		hkMemorySystem::getInstance().threadQuit(Router, eMemFlags);
		bhkThreadMemoryRouter_LockS.Unlock();
		bInit = false;
	}
}
}   // namespace f4m_141dd64c0

// @f4 0x141dd6560
// bhkThreadMemoryRouter::WaitMainInit   bhkmemory.cpp:52
namespace f4m_141dd6570 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

extern int DAT_1465655c0;  // set once the worker is ready

// Waits, sleeping a millisecond at a time, until DAT_1465655c0 is set.
void bhkThreadMemoryRouter_WaitMainInit()
{
    while (DAT_1465655c0 == 0) {
        Sleep(1);
    }
}
}   // namespace f4m_141dd6570

// @f4 0x141dd6590
// bhkThreadMemoryRouter::SetMainInit   bhkmemory.cpp:60
namespace f4m_141dd65a0 {
extern int DAT_1465655c0;

void bhkThreadMemoryRouter_SetMainInit()
{
    DAT_1465655c0 = 1;
}
}   // namespace f4m_141dd65a0

// @f4 0x141dd65b0
// bhkMemoryAllocator::blockAlloc   bhkmemory.cpp:194
namespace f4m_141dd65c0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void MemoryManager_Allocate(void*, uint64_t, uint32_t, bool);
void MemoryManager_UpdateInitState(void*, void*);

void bhkMemoryAllocator_blockAlloc(void*, int32_t value2)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Allocate(DAT_1438cc980, value2, 16, true);
}
}   // namespace f4m_141dd65c0

// @f4 0x141dd6600
// bhkMemoryAllocator::bufAlloc   bhkmemory.cpp:157
namespace f4m_141dd6610 {
struct Arg1;

struct Arg1
{
	int u0;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);
unsigned int MemoryManager_Size(void*, unsigned __int64);

unsigned __int64 bhkMemoryAllocator_bufAlloc(void*, Arg1* apArg1)
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r1 = (unsigned __int64)DAT_1438cc980.Allocate(apArg1->u0, 0x10, true);
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned int r3 = MemoryManager_Size(&DAT_1438cc980, r1);
	apArg1->u0 = (unsigned int)r3;
	return r1;
}
}   // namespace f4m_141dd6610

// @f4 0x141dd6690
// bhkMemoryAllocator::blockAllocBatch   bhkmemory.cpp:175
namespace f4m_141dd66a0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t alignment, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

extern "C" void bhkMemoryAllocator_blockAllocBatch(void* self, void** out, uint32_t count, int32_t size)
{
    if (count == 0) {
        return;
    }
    uint32_t n = count;
    int64_t sz = size;
    do {
        --n;
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* p = MemoryManager_Allocate(&DAT_1438cc980, static_cast<uint64_t>(sz), 0x10U, true);
        *out = p;
        ++out;
    } while (n != 0);
}
}   // namespace f4m_141dd66a0

// @f4 0x141dd6710
// bhkMemoryAllocator::blockFree   bhkmemory.cpp:213
namespace f4m_141dd6720 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void bhkMemoryAllocator_blockFree(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, true);
}
}   // namespace f4m_141dd6720

// @f4 0x141dd6770
// bhkMemoryAllocator::getAllocatedSize   bhkmemory.cpp:229
namespace f4m_141dd6780 {
// Allocates a_size bytes from the pooled heap, initialising the pool on first use.

struct HeapPool
{
	void MemoryManager_UpdateInitState(int32_t* a_initState);
	void* MemoryManager_Size(size_t a_size);
};

extern HeapPool DAT_1438cc980;
extern int32_t DAT_1438cce00;

struct PooledAllocator
{
	void* bhkMemoryAllocator_getAllocatedSize(size_t a_size);
};

void* PooledAllocator::bhkMemoryAllocator_getAllocatedSize(size_t a_size)
{
	if (DAT_1438cce00 != 2)
		DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
	return DAT_1438cc980.MemoryManager_Size(a_size);
}
}   // namespace f4m_141dd6780

// @f4 0x141dd67b0
// bhkMemorySystem::bhkMemorySystem   bhkmemory.cpp:263
namespace f4m_141dd67c0 {
struct Object;

struct Member10_Object
{
	char data[0xe0];
};

struct Memberf0_Object
{
	char data[0x470];
};

struct Member560_Object
{
	char data[0x1c0];
};

struct Member720_Object
{
	char data[0x80];
};

struct Member7a0_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10_Object k10;
	Memberf0_Object kf0;
	Member560_Object k560;
	Member720_Object k720;
	Member7a0_Object k7a0;
};

extern void* DAT_142e45548[];
void bhkThreadMemorySource_ctor(void*, unsigned int);
void hkSolverAllocator_ctor(void*);
void hkThreadMemory_ctor(void*);
void hkMemoryRouter_ctor(void*);
void hkMemorySystem_FrameInfo_ctor(void*, unsigned int);

Object* bhkMemorySystem_ctor(Object* apThis)
{
	apThis->pVtable = DAT_142e45548;
	bhkThreadMemorySource_ctor(&apThis->k10, 0x20000000);
	hkSolverAllocator_ctor(&apThis->kf0);
	hkThreadMemory_ctor(&apThis->k560);
	hkMemoryRouter_ctor(&apThis->k720);
	hkMemorySystem_FrameInfo_ctor(&apThis->k7a0, 0);
	return apThis;
}
}   // namespace f4m_141dd67c0

// @f4 0x141dd6820
// bhkMemorySystem::~bhkMemorySystem   bhkmemory.cpp:267
namespace f4m_141dd6830 {
struct MemBase_FUN_14174c980
{
    ~MemBase_FUN_14174c980() throw();
    virtual void v0();
};

struct Part_FUN_141e208c0
{
    ~Part_FUN_141e208c0() throw();
    char data[0x560 - 0xf0];
};

struct Part_FUN_141e21cd0
{
    ~Part_FUN_141e21cd0() throw();
    char data[0xe0];
};

class hkThreadMemory : public MemBase_FUN_14174c980
{
public:
    virtual ~hkThreadMemory() throw();
    void hkThreadMemory_releaseCachedMemory() throw();
    char data[0x720 - 0x560 - 8];
};

hkThreadMemory::~hkThreadMemory() throw()
{
    hkThreadMemory_releaseCachedMemory();
}

class Base_FUN_141a7ea10
{
public:
    virtual ~Base_FUN_141a7ea10() throw();
    char pad08[8];
};

class bhkMemorySystem : public Base_FUN_141a7ea10
{
public:
    virtual ~bhkMemorySystem() throw();

    Part_FUN_141e21cd0 part10;          // 0x10
    Part_FUN_141e208c0 partf0;          // 0xf0
    hkThreadMemory threadMemory;        // 0x560
    MemBase_FUN_14174c980 member720;    // 0x720
};

bhkMemorySystem::~bhkMemorySystem() throw()
{
}
}   // namespace f4m_141dd6830

// @f4 0x141dd68a0
// bhkMemorySystem::mainInit   bhkmemory.cpp:273
namespace f4m_141dd68b0 {
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(
    void* lpAddress,
    size_t dwSize,
    unsigned long flAllocationType,
    unsigned long flProtect);

extern BSFixedString AllocNameC_f;

class hkSolverAllocator
{
public:
    void setBuffer(void* apBuffer, int aiSize);

    void* m_vtable;         // 0x00
    int m_bufferSize;       // 0x08
    int m_reserved0C;       // 0x0C
    int m_freeBytes;        // 0x10
    int m_reserved14;       // 0x14
};

class hkMemorySystem
{
public:
    enum FlagBits
    {
        FLAG_PERSISTENT = 1,
        FLAG_TEMPORARY = 2,
    };

    struct FrameInfo
    {
        int m_solverBufferSize;
    };

    virtual ~hkMemorySystem();
    virtual hkMemoryRouter* mainInit(const FrameInfo& arInfo, hkFlags<FlagBits, int> aFlags);
    virtual void mainQuit(hkFlags<FlagBits, int> aFlags);
    virtual void threadInit(hkMemoryRouter& arRouter, const char* apName, hkFlags<FlagBits, int> aFlags);
};

class bhkMemorySystem : public hkMemorySystem
{
public:
    virtual hkMemoryRouter* mainInit(const FrameInfo& arInfo, hkFlags<FlagBits, int> aFlags);

    uint8_t cThreadMemorySource[0xF0 - 0x08];       // 0x008
    hkSolverAllocator SolverAllocator;              // 0x0F0
    uint8_t cSolverTailPadding[0x560 - 0x108];      // 0x108
    uint8_t MainThreadMemory[0x720 - 0x560];        // 0x560
    hkMemoryRouter MainRouter;                      // 0x720
    FrameInfo FrameInfoData;                        // 0x7A0
};

// src: PC_PDB_2019 0x141dd68b0
hkMemoryRouter* bhkMemorySystem::mainInit(const FrameInfo& arInfo, hkFlags<FlagBits, int> aFlags)
{
    int iSize = arInfo.m_solverBufferSize;
    FrameInfoData.m_solverBufferSize = iSize;
    if (aFlags.get(FLAG_TEMPORARY))
    {
        iSize = (iSize + 0xFFFFF) & 0xFFF00000;
        if (iSize)
        {
            hkSolverAllocator* pSolver = &SolverAllocator;
            if (pSolver->m_freeBytes - pSolver->m_bufferSize == 0)
            {
                AllocNameC_f.QString();
                void* pBuffer = VirtualAlloc(0, iSize, 0x2000, 4);
                AllocNameC_f.QString();
                VirtualAlloc(pBuffer, iSize, 0x1000, 4);
                pSolver->setBuffer(pBuffer, iSize);
            }
        }
    }
    MainRouter.setUserData(MainThreadMemory);
    threadInit(MainRouter, "main", aFlags);
    return &MainRouter;
}
}   // namespace f4m_141dd68b0

// @f4 0x141dd6a40
// bhkMemorySystem::threadInit   bhkmemory.cpp:316
namespace f4m_141dd6a50 {
extern char tempAlloc_f;
void hkThreadMemory_setMemory(void* a, void* b, uint32_t n);
void hkLifoAllocator_init(void* obj, void* a, void* b, void* c);

struct Opts_141dd6a50 { uint32_t v; };
struct Target_141dd6a50 {
    char pad0[0x50];
    void* f50;
    void* f58;
    void* f60;
    void* f68;
    void* f70;
};

struct bhkMemorySystem {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void bhkMemorySystem_threadInit(Target_141dd6a50* obj, void* unused, Opts_141dd6a50 o);
    char pad[0x08];
    char f10[0xe0];
    char ff0[1];
};

void bhkMemorySystem::bhkMemorySystem_threadInit(Target_141dd6a50* obj, void* unused, Opts_141dd6a50 o)
{
    uint32_t flags;
    void* a = obj->f70;
    void* x = f10;
    if (a) {
        hkThreadMemory_setMemory(a, x, 8);
        x = a;
    }
    flags = o.v;
    if (flags & 1) {
        obj->f58 = x;
        obj->f60 = x;
        obj->f50 = 0;
        obj->f68 = 0;
    }
    if (flags & 2) {
        hkLifoAllocator_init(obj, &tempAlloc_f, &tempAlloc_f, x);
        obj->f50 = &tempAlloc_f;
        obj->f68 = ff0;
    }
}
}   // namespace f4m_141dd6a50

// @f4 0x141dd6ae0
// bhkMemorySystem::threadQuit   bhkmemory.cpp:359
namespace f4m_141dd6af0 {
class hkMemoryAllocator;

class hkLifoAllocator
{
public:
    void quit(hkMemoryAllocator* allocators[]);

    void* unk00[10];
};

class hkMemoryRouter
{
public:
    hkLifoAllocator m_stack;
    hkMemoryAllocator* m_temp;
    hkMemoryAllocator* m_heap;
    hkMemoryAllocator* m_debug;
    hkMemoryAllocator* m_solver;
    void* m_userData;
    unsigned int m_refObjLocalStore;
};

namespace hkMemUtil
{
    void memSet(void* dst, int value, int size);
}

template <typename BITS, typename STORAGE>
class hkFlags
{
public:
    STORAGE Masked(STORAGE mask) const { return bits & mask; }

    STORAGE bits;
};

class hkMemorySystem
{
public:
    enum FlagBits
    {
        FLAG_PERSISTENT = 1,
        FLAG_TEMPORARY = 2
    };

    typedef hkFlags<FlagBits, int> Flags;

    virtual ~hkMemorySystem();
    virtual hkMemoryRouter* mainInit(const void* info, Flags f);
    virtual int mainQuit(Flags f);
    virtual void threadInit(hkMemoryRouter& r, const char* name, Flags f);
    virtual void threadQuit(hkMemoryRouter& r, Flags f);
    virtual int setHeapSoftLimit(int nbytes);
    virtual int getHeapSoftLimit() const;
    virtual bool solverCanAllocSingleBlock(int numBytes);
    virtual bool heapCanAllocTotal(int numBytes);
    virtual void printStatistics(void* ostr) const;
    virtual void getMemoryStatistics(void* stats);
    virtual hkMemoryAllocator* getUncachedLockedHeapAllocator();
    virtual void garbageCollectThread(hkMemoryRouter& router);
};

class bhkMemorySystem : public hkMemorySystem
{
public:
    virtual void threadQuit(hkMemoryRouter& arRouter, hkFlags<hkMemorySystem::FlagBits, int> aFlags);
};

// src: PC_PDB_2019 0x141dd6af0
void bhkMemorySystem::threadQuit(hkMemoryRouter& arRouter, hkFlags<hkMemorySystem::FlagBits, int> aFlags)
{
    // Drop the per-thread temporary and solver allocators and shut the stack down.
    if (aFlags.Masked(FLAG_TEMPORARY))
    {
        arRouter.m_solver = 0;
        arRouter.m_temp = 0;
        arRouter.m_stack.quit(0);
    }
    // Clear the whole router when the persistent allocators go away too.
    if (aFlags.Masked(FLAG_PERSISTENT))
    {
        hkMemUtil::memSet(&arRouter, 0, sizeof(hkMemoryRouter));
    }
    garbageCollectThread(arRouter);
}
}   // namespace f4m_141dd6af0

// @f4 0x141dd6b50
// bhkMemorySystem::walkMemory   bhkmemory.cpp:375
namespace f4m_141dd6b60 {
// A four-byte result returned through memory.
struct Result_141dd6b60
{
    Result_141dd6b60(uint32_t value) : value(value) {}

    uint32_t value;
};

struct Object_141dd6b60
{
    Result_141dd6b60 bhkMemorySystem_walkMemory();
};

// Always returns 1.
Result_141dd6b60 Object_141dd6b60::bhkMemorySystem_walkMemory()
{
    return Result_141dd6b60(1);
}
}   // namespace f4m_141dd6b60

// @f4 0x141dd6b60
// bhkMemorySystem::printStatistics   bhkmemory.cpp:380
namespace f4m_141dd6b70 {
class bhkMemorySystem;

// src: RTTI (slot 9 of bhkMemorySystem's vtable); the function's name is not known. It does nothing (an empty virtual function).
void bhkMemorySystem_printStatistics(bhkMemorySystem* object)
{
}
}   // namespace f4m_141dd6b70

// @f4 0x141dd6b70
// bhkMemorySystem::getMemoryStatistics   bhkmemory.cpp:384
namespace f4m_141dd6b80 {
class bhkMemorySystem;

// src: RTTI (slot 10 of bhkMemorySystem's vtable); the function's name is not known. It does nothing (an empty virtual function).
void bhkMemorySystem_getMemoryStatistics(bhkMemorySystem* object)
{
}
}   // namespace f4m_141dd6b80

// @f4 0x141dd6b80
// bhkMemorySystem::getUncachedLockedHeapAllocator   bhkmemory.cpp:390
namespace f4m_141dd6b90 {
// lea rax, [rcx + 0x10]. // src: reasoned name

void* bhkMemorySystem_getUncachedLockedHeapAllocator(void* self)
{
    return (char*)self + 0x10;
}
}   // namespace f4m_141dd6b90

// @f4 0x141dd6b90
// bhkMemorySystem::solverCanAllocSingleBlock   bhkmemory.cpp:396
namespace f4m_141dd6ba0 {
struct Object;

struct Object
{
    uint8_t pad0[0xf0];
    unsigned char mf0; // +0xf0
};

void hkSolverAllocator_canAllocSingleBlock(void*);

void bhkMemorySystem_solverCanAllocSingleBlock(Object* apArg1)
{
    hkSolverAllocator_canAllocSingleBlock(&apArg1->mf0);
}
}   // namespace f4m_141dd6ba0

// @f4 0x141dd6bb0
// bhkMemorySystem::heapCanAllocTotal   bhkmemory.cpp:402
namespace f4m_141dd6bc0 {
class bhkMemorySystem;

bool bhkMemorySystem_heapCanAllocTotal(const bhkMemorySystem*)
{
    return true;
}
}   // namespace f4m_141dd6bc0

// @f4 0x141dd6bc0
// bhkMemorySystem::garbageCollectThread   bhkmemory.cpp:408
namespace f4m_141dd6bd0 {
class bhkMemorySystem;

struct Target_141dd6bd0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Run();
};

// src: RTTI (slot 12 of bhkMemorySystem's vtable); the function's name is not known. Forwards the call to the
// thirteenth virtual function of the context's object at +0x70, when there is one.
void bhkMemorySystem_garbageCollectThread(bhkMemorySystem* object, const char* context)
{
    Target_141dd6bd0* target = *reinterpret_cast<Target_141dd6bd0* const*>(context + 0x70);
    if (target) {
        target->Run();
    }
}
}   // namespace f4m_141dd6bd0

// @f4 0x141dd6be0
// bhkMemorySystem::garbageCollectShared   bhkmemory.cpp:417
namespace f4m_141dd6bf0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void bhkThreadMemorySource_AttemptMergeAndDecommit(void*);

void bhkMemorySystem_garbageCollectShared(Object* apArg1)
{
    bhkThreadMemorySource_AttemptMergeAndDecommit(&apArg1->m10);
}
}   // namespace f4m_141dd6bf0

// @f4 0x141dd6bf0
// `anonymous namespace'::bhkLifoAllocator::bhkLifoAllocator   bhkmemory.cpp:28
namespace f4m_141dd6c00 {
struct DispatchObject141dd6c00 { const void* dispatch; };
extern const char DAT_142e45618[];

DispatchObject141dd6c00* bhkLifoAllocator_ctor(DispatchObject141dd6c00* self)
{
    self->dispatch = DAT_142e45618;
    return self;
}
}   // namespace f4m_141dd6c00

// @f4 0x141dd6c00
// hkMemorySystem::hkMemorySystem
namespace f4m_141dd6c10 {
struct DispatchObject141dd6c10 { const void* dispatch; };
extern const char DAT_142e00988[];

DispatchObject141dd6c10* hkMemorySystem_ctor(DispatchObject141dd6c10* self)
{
    self->dispatch = DAT_142e00988;
    return self;
}
}   // namespace f4m_141dd6c10

// @f4 0x141dd6c10
// `anonymous namespace'::bhkLifoAllocator::~bhkLifoAllocator   bhkmemory.cpp:29
namespace f4m_141dd6c20 {
struct DispatchObject141dd6c20 { const void* dispatch; };
extern const char DAT_142e45618[];
void hkMemoryAllocator_dtor(DispatchObject141dd6c20* self);

void bhkLifoAllocator_dtor(DispatchObject141dd6c20* self)
{
    self->dispatch = DAT_142e45618;
    hkMemoryAllocator_dtor(self);
}
}   // namespace f4m_141dd6c20

// @f4 0x141dd6c20
// hkThreadMemory::~hkThreadMemory   hkthreadmemory.h:83
namespace f4m_141dd6c30 {
extern void* DAT_142e454d8[];
void hkThreadMemory_releaseCachedMemory(void* apThis);
void hkMemoryAllocator_dtor(void* apThis);

void hkThreadMemory_dtor(void** apThis)
{
	*apThis = DAT_142e454d8;
	hkThreadMemory_releaseCachedMemory(apThis);
	hkMemoryAllocator_dtor(apThis);
}
}   // namespace f4m_141dd6c30

// @f4 0x141dd6c60
// `anonymous namespace'::bhkLifoAllocator::`scalar deleting destructor'
namespace f4m_141dd6c70 {
extern void* DAT_142e45618[];
void hkMemoryAllocator_dtor(void* apThis);

void** bhkLifoAllocator_scalar_deleting_destructor(void** apThis)
{
	*apThis = DAT_142e45618;
	hkMemoryAllocator_dtor(apThis);
	return apThis;
}
}   // namespace f4m_141dd6c70

// @f4 0x141dd6c90
// bhkMemorySystem::`scalar deleting destructor'
namespace f4m_141dd6ca0 {
void bhkMemorySystem_dtor(void* apThis);

void* bhkMemorySystem_scalar_deleting_destructor(void* apThis)
{
	bhkMemorySystem_dtor(apThis);
	return apThis;
}
}   // namespace f4m_141dd6ca0

// @f4 0x141dd6cb0
// hkThreadMemory::`scalar deleting destructor'
namespace f4m_141dd6cc0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e454d8[];
void hkMemoryAllocator_dtor(void*);
void hkThreadMemory_releaseCachedMemory(Object*);

void* hkThreadMemory_scalar_deleting_destructor(Object* apArg1)
{
    apArg1->m0 = DAT_142e454d8;
    hkThreadMemory_releaseCachedMemory(apArg1);
    hkMemoryAllocator_dtor(apArg1);
    return apArg1;
}
}   // namespace f4m_141dd6cc0

// @f4 0x141dd6ce0
// `anonymous namespace'::bhkLifoAllocator::blockAlloc   bhkmemory.cpp:32
namespace f4m_141dd6cf0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);
void ScrapHeap_Allocate(void*, uint64_t, uint32_t);

void bhkLifoAllocator_blockAlloc(void*, int32_t value2)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), value2, 16);
}
}   // namespace f4m_141dd6cf0

// @f4 0x141dd6d30
// `anonymous namespace'::bhkLifoAllocator::blockFree   bhkmemory.cpp:34
namespace f4m_141dd6d40 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class bhkLifoAllocator {
public:
    void bhkLifoAllocator_blockFree(void* block, int32_t blockSize);
};

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

// src: RTTI and modding community, BlockFree.
void bhkLifoAllocator::bhkLifoAllocator_blockFree(void* block, int32_t)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_141dd6d40

// @f4 0x141dd6d90
// `anonymous namespace'::bhkLifoAllocator::getAllocatedSize   bhkmemory.cpp:38
namespace f4m_141dd6da0 {
extern "C" void MemoryManager_UpdateInitState(void* self, void* arg);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void* DAT_1438cc980;
extern "C" int32_t DAT_1438cce00;

extern "C" void bhkLifoAllocator_getAllocatedSize(void* self, void* arg)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    void** vtable = *reinterpret_cast<void***>(heap);
    typedef void (*Func)(void*, void*);
    Func func = reinterpret_cast<Func>(vtable[1]);
    func(heap, arg);
}
}   // namespace f4m_141dd6da0

// @f4 0x141dd6df0
// `anonymous namespace'::bhkLifoAllocator::getMemoryStatistics   bhkmemory.cpp:36
namespace f4m_141dd6e00 {
// Does nothing (an empty override or callback).
void bhkLifoAllocator_getMemoryStatistics()
{
}
}   // namespace f4m_141dd6e00

// @f4 0x141dd6e00
// hkMemoryRouter::getUserData   hkmemoryrouter.h:111
namespace f4m_141dd6e10 {
// mov rax, qword ptr [rcx + 0x70]. // src: reasoned name

void* hkMemoryRouter_getUserData(void* self, void* a2)
{
    return *(void**)((char*)self + 0x70);
}
}   // namespace f4m_141dd6e10

// @f4 0x141dd6e10
// hkMemoryRouter::setDebug   hkmemoryrouter.h:103
namespace f4m_141dd6e20 {
// mov qword ptr [rcx + 0x60], rdx. // src: reasoned name

void hkMemoryRouter_setDebug(void* self, void* a2, void* a3, void* a4)
{
    *(void**)((char*)self + 0x60) = a2;
}
}   // namespace f4m_141dd6e20

// @f4 0x141dd6e20
// hkMemoryRouter::setHeap   hkmemoryrouter.h:98
namespace f4m_141dd6e30 {
// mov qword ptr [rcx + 0x58], rdx. // src: reasoned name

void hkMemoryRouter_setHeap(void* self, void* a2, void* a3, void* a4)
{
    *(void**)((char*)self + 0x58) = a2;
}
}   // namespace f4m_141dd6e30

// @f4 0x141dd6e30
// hkMemoryRouter::setSolver   hkmemoryrouter.h:108
namespace f4m_141dd6e40 {
// mov qword ptr [rcx + 0x68], rdx. // src: reasoned name

void hkMemoryRouter_setSolver(void* self, void* a2, void* a3, void* a4)
{
    *(void**)((char*)self + 0x68) = a2;
}
}   // namespace f4m_141dd6e40

// @f4 0x141dd6e40
// hkMemoryRouter::setTemp   hkmemoryrouter.h:93
namespace f4m_141dd6e50 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    void* unk50;
};

void hkMemoryRouter_setTemp(C* self, void* value)
{
    self->unk50 = value;
}
}   // namespace f4m_141dd6e50

// @f4 0x141dd6e50
// hkMemoryRouter::setUserData   hkmemoryrouter.h:117
namespace f4m_141dd6e60 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    void* unk70;
};

void hkMemoryRouter_setUserData(C* self, void* value)
{
    self->unk70 = value;
}
}   // namespace f4m_141dd6e60

// @f4 0x142af9320
// `dynamic initializer for 'bhkThreadMemoryRouter::LockS''   bhkmemory.cpp:16
namespace f4m_142af9330 {
extern uint32_t DAT_1465655cc;

// Static initialiser: clears the value.
void init_LockS()
{
    DAT_1465655cc = 0;
}
}   // namespace f4m_142af9330

// @f4 0x142af9330
// `anonymous namespace'::`dynamic initializer for 'AllocNameC''   bhkmemory.cpp:22
namespace f4m_142af9340 {
class BSFixedString;

extern BSFixedString AllocNameC_f;
extern BSFixedString* BSFixedString_ctor_2(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_AllocNameC();

// src: The initializer's string literal supplies the name.
void InitializeBhkMemorySystemFixedString()
{
    BSFixedString_ctor_2(&AllocNameC_f, "bhkMemorySystem");
    atexit_f(destroy_AllocNameC);
}
}   // namespace f4m_142af9340

// @f4 0x142af9360
// `anonymous namespace'::`dynamic initializer for 'tempAlloc''   bhkmemory.cpp:49
namespace f4m_142af9370 {
void destroy_tempAlloc();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_tempAlloc()
{
    atexit_f(destroy_tempAlloc);
}
}   // namespace f4m_142af9370

// @f4 0x142c008e0
// `anonymous namespace'::`dynamic atexit destructor for 'AllocNameC''
namespace f4m_142c008f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AllocNameC_f;
void BSFixedString_dtor(void *object);

void destroy_AllocNameC() { BSFixedString_dtor(&AllocNameC_f); }
}   // namespace f4m_142c008f0

// @f4 0x142c008f0
// `anonymous namespace'::`dynamic atexit destructor for 'tempAlloc''
namespace f4m_142c00900 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142e45618[];
extern void* tempAlloc_f;
void hkMemoryAllocator_dtor(void*);

void destroy_tempAlloc()
{
    tempAlloc_f = DAT_142e45618;
    hkMemoryAllocator_dtor(&tempAlloc_f);
}
}   // namespace f4m_142c00900

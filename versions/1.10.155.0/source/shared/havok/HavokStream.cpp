#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <windows.h>
#include "BSSpinLock.h"
#include <string.h>
#include "hkPlanarPrelude.h"
#include <stdlib.h>
#include "Setting.h"
#include <xmmintrin.h>

// @f4 0x140633150
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_140633160 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140633160

// @f4 0x140633170
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_140633180 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140633180

// @f4 0x1406331b0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_1406331c0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1406331c0

// @f4 0x1406331c0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406331d0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406331d0

// @f4 0x140633210
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140633220 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_4b841932_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140633220

// @f4 0x1406333e0
// HavokSystem::Kill   havokstream.cpp:654
namespace f4m_1406333f0 {
// The global object.  src: reasoned name
extern "C" void* DAT_1459d6df8;

// The part of the object's virtual table this routine reaches.  src: reasoned name
struct ObjectVtbl
{
    void (*m_pfn0)(void* aSelf, int aFlag);  // 0x00
};

// The object.  src: reasoned name
struct Object
{
    ObjectVtbl* m_pVtbl;  // 0x00
};

// Resets the input state.  src: reasoned name
extern "C" void AIProcess_ReleaseDefaultPoseBoundShape();

// Finalises the shutdown.  src: reasoned name
extern "C" void BSHavok_KillSDM();

// Releases the global object and finalises.
// src: reasoned name
void HavokSystem_Kill()
{
    Object* obj = (Object*)DAT_1459d6df8;
    if (obj != NULL)
    {
        obj->m_pVtbl->m_pfn0(obj, 0);
        DAT_1459d6df8 = NULL;
    }

    AIProcess_ReleaseDefaultPoseBoundShape();
    BSHavok_KillSDM();
}
}   // namespace f4m_1406333f0

// @f4 0x140633420
// HavokSystem::SetupEventSinks   havokstream.cpp:546
namespace f4m_140633430 {
// Does nothing (an empty override or callback).
void HavokSystem_SetupEventSinks()
{
}
}   // namespace f4m_140633430

// @f4 0x140633430
// HavokSystem::ApplyINISettings   havokstream.cpp:591
namespace f4m_140633440 {
// Does nothing (an empty override or callback).
void HavokSystem_ApplyINISettings()
{
}
}   // namespace f4m_140633440

// @f4 0x140633440
// HavokSystem::ApplyEditorData   havokstream.cpp:631
namespace f4m_140633450 {
class BGSCollisionLayer;

struct CollisionLayerArray
{
    BGSCollisionLayer** begin() { return uiSize ? ppData : 0; }
    BGSCollisionLayer** end() { return uiSize ? ppData + uiSize : 0; }

    BGSCollisionLayer** ppData;
    uint32_t uiCapacity;
    uint32_t uiPad;
    uint32_t uiSize;
};

class TESDataHandler
{
public:
    uint8_t pad00[0xd28];
    CollisionLayerArray CollisionLayerA;
};

class bhkCollisionFilter
{
public:
    uint8_t pad00[0x3a0];
    uint64_t ullTriggerMask;
    void* pSensorMask;
};

extern float DAT_14372ab30;
extern float DAT_14372ab48;
extern float DAT_14372aa88;
extern float bhkCharacterController_fJumpMoveBase;
extern float bhkCharacterController_fJumpMoveMult;
extern float bhkCharacterController_fJumpFallVelocityMin;
extern TESDataHandler* DAT_1458cf080;
extern bhkCollisionFilter* DAT_1458e0ad8;

struct ApplyEditorDataFunctor
{
    uint64_t ullTriggerMask;
    void* pSensorMask;
};

int HavokSystem_ApplyEditorDataFunctor_op_call(ApplyEditorDataFunctor* apFunctor, BGSCollisionLayer* apLayer);

namespace HavokSystem
{
    // src: PC_PDB_2019 0x140633450
    void ApplyEditorData()
    {
        ApplyEditorDataFunctor func;
        func.ullTriggerMask = 0;
        func.pSensorMask = 0;

        bhkCharacterController_fJumpMoveBase = DAT_14372ab30;
        bhkCharacterController_fJumpMoveMult = DAT_14372ab48;
        bhkCharacterController_fJumpFallVelocityMin = DAT_14372aa88;

        CollisionLayerArray& rLayers = DAT_1458cf080->CollisionLayerA;
        BGSCollisionLayer** pIter = 0;
        if (rLayers.uiSize != 0)
            pIter = rLayers.ppData;
        BGSCollisionLayer** pEnd = (rLayers.uiSize == 0) ? 0 : rLayers.ppData + rLayers.uiSize;
        if (pIter != pEnd)
        {
            do
            {
                if (*pIter && !HavokSystem_ApplyEditorDataFunctor_op_call(&func, *pIter))
                    break;
                ++pIter;
            } while (pIter != pEnd);
            DAT_1458e0ad8->ullTriggerMask = func.ullTriggerMask;
            DAT_1458e0ad8->pSensorMask = func.pSensorMask;
        }
        else
        {
            DAT_1458e0ad8->ullTriggerMask = 0;
            DAT_1458e0ad8->pSensorMask = 0;
        }
    }
}
}   // namespace f4m_140633450

// @f4 0x140633580
// HavokSystem::HavokStackFunc   havokstream.cpp:668
namespace f4m_140633590 {
uint64_t bhkMultithreadedSystem_QMaxNumHavokJobThreads(uint64_t);
uint64_t BSHavok_SetHavokStackSize(uint64_t, uint32_t, uint32_t);

extern uint64_t DAT_1459db6b0;

void HavokSystem_HavokStackFunc(uint64_t arg1, uint32_t arg2)
{
    const uint64_t value1 = DAT_1459db6b0;
    const uint64_t callResult1 = bhkMultithreadedSystem_QMaxNumHavokJobThreads(value1);
    if (!(arg2 >= static_cast<uint32_t>(callResult1))) {
        BSHavok_SetHavokStackSize(arg1, 0x32000, static_cast<uint32_t>(static_cast<uint64_t>(arg2) + 0x1));
        return;
    }
    return;
}
}   // namespace f4m_140633590

// @f4 0x1406335d0
// HavokStream::ConvertFileForTargetPlatform   havokstream.cpp:855
namespace f4m_1406335e0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;
extern void* DAT_142c9bf88;
extern int (*imp_strncpy_s)(char*, size_t, const char*, size_t);

struct RefObject_1406335e0
{
    virtual void unk00() = 0;
    virtual void Release() = 0;
    uint32_t refCount;                  
};

struct Stream_1406335e0
{
    void* vptr;                         
    uint32_t unk08;                     
    char name[64];                      
    uint8_t unk4c[0x40];                
    char name2[64];                     
    uint8_t unkcc[0x294];               
    RefObject_1406335e0** firstObject;  
    uint8_t unk368[0x390];              
    uint8_t* table;                     
    RefObject_1406335e0* root;          
    uint8_t unk708[8];                  
};

void NiStream_ctor(Stream_1406335e0* stream);
bool BSStream_Load(Stream_1406335e0* stream, const char* path);
void NiStream_InsertObject(Stream_1406335e0* stream, RefObject_1406335e0* object);
int bhkStream_GetSaveTargetLayout();
void bhkStream_SetSaveTargetLayout(int layout);
bool BSStream_Save(Stream_1406335e0* stream, const char* path);
void BSTScatterTableBase_dtor(void* table);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, void* object, int mode);
void NiStream_dtor(Stream_1406335e0* stream);
void BSTArrayHeapAllocator_dtor(void* memory);

static inline void DecRef_1406335e0(RefObject_1406335e0* object)
{
    long remaining = _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount));
    if (remaining == 0)
        object->Release();
}

bool HavokStream_ConvertFileForTargetPlatform(const char* source, const char* destination, int layout)
{
    Stream_1406335e0 streamA;
    NiStream_ctor(&streamA);
    void* vtable = &DAT_142c9bf88;
    streamA.table = 0;
    streamA.root = 0;
    bool result = false;
    streamA.vptr = vtable;
    streamA.root = 0;

    if (destination != 0) {
        if (BSStream_Load(&streamA, source)) {
            RefObject_1406335e0* object = *streamA.firstObject;
            if (object != 0) {
                _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));

                Stream_1406335e0 streamB;
                NiStream_ctor(&streamB);
                vtable = &DAT_142c9bf88;
                streamB.root = 0;
                streamB.table = 0;
                streamB.vptr = vtable;
                imp_strncpy_s(streamB.name, 64, streamA.name, 63);
                imp_strncpy_s(streamB.name2, 64, streamA.name2, 63);
                NiStream_InsertObject(&streamB, object);
                int previousLayout = bhkStream_GetSaveTargetLayout();
                bhkStream_SetSaveTargetLayout(layout);
                result = BSStream_Save(&streamB, destination);
                bhkStream_SetSaveTargetLayout(previousLayout);

                uint8_t* tableB = streamB.table;
                vtable = &DAT_142c9bf88;
                streamB.vptr = vtable;
                if (tableB != 0) {
                    BSTScatterTableBase_dtor(tableB + 8);
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(&DAT_1438cc980, tableB, 0);
                }
                RefObject_1406335e0* rootB = streamB.root;
                streamB.table = 0;
                if (rootB != 0)
                    DecRef_1406335e0(rootB);
                NiStream_dtor(&streamB);

                DecRef_1406335e0(object);
            }
        }
    }

    uint8_t* tableA = streamA.table;
    RefObject_1406335e0* rootA = streamA.root;
    streamA.vptr = vtable;
    if (tableA != 0) {
        BSTScatterTableBase_dtor(tableA + 8);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, tableA, 0);
    }
    rootA = streamA.root;
    streamA.table = 0;
    if (rootA != 0)
        DecRef_1406335e0(rootA);
    NiStream_dtor(&streamA);
    return result;
}
}   // namespace f4m_1406335e0

// @f4 0x140633850
// HavokFileStreambufReader::~HavokFileStreambufReader   havokstream.cpp:700
namespace f4m_140633860 {
class DispatchInterface140633860_2a {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_142cbe958[];
extern unsigned char DAT_142c4a7c0[];

uint64_t HavokFileStreambufReader_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cbe958);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (value2 == 0) {
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c4a7c0);
        return reinterpret_cast<uintptr_t>(DAT_142c4a7c0);
    }
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(arg1 + 0x18);
    if (value3 == 0) {
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c4a7c0);
        return reinterpret_cast<uintptr_t>(DAT_142c4a7c0);
    }
    reinterpret_cast<DispatchInterface140633860_2a*>(value2)->Invoke(1);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c4a7c0);
    return reinterpret_cast<uintptr_t>(DAT_142c4a7c0);
}
}   // namespace f4m_140633860

// @f4 0x1406338a0
// HavokFileStreambufReader::read   havokstream.cpp:714
namespace f4m_1406338b0 {
class DispatchInterface1406338b0_13 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, int64_t) = 0;
};

uint64_t HavokFileStreambufReader_read(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1406338b0_13*>(value1)->Invoke(arg2, static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg3))));
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    return callResult1;
}
}   // namespace f4m_1406338b0

// @f4 0x1406338d0
// HavokFileStreambufReader::seek   havokstream.cpp:726
namespace f4m_1406338e0 {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038(int64_t index, int value);
};

struct ObjectHolder
{
    uint8_t unknown000[0x10];
    VirtualObject* object;
};

int* HavokFileStreambufReader_seek(ObjectHolder* holder, int* result, int index, int value)
{
    VirtualObject* object = holder->object;
    *result = 1;
    if (object != NULL)
    {
        object->unknown038(index, value);
        *result = 0;
    }
    return result;
}
}   // namespace f4m_1406338e0

// @f4 0x140633910
// HavokFileStreambufReader::tell   havokstream.cpp:744
namespace f4m_140633920 {
struct BSFileStream {
    char pad00[0x60];
    int bufferedPos;
    char pad64[0x11C];
    int filePos;
};

struct HavokFileStreambufReader {
    char pad00[0x10];
    BSFileStream* stream;
};

int HavokFileStreambufReader_tell(HavokFileStreambufReader* self) {
    BSFileStream* stream = self->stream;
    if (stream) {
        int pos = stream->bufferedPos;
        return pos == -1 ? stream->filePos : pos;
    }
    return 0;
}
}   // namespace f4m_140633920

// @f4 0x140633940
// HavokFileStreambufReader::isOk   havokstream.cpp:762
namespace f4m_140633950 {
struct ObjectState_140633950 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t state; 
};

uint8_t* HavokFileStreambufReader_isOk(const ObjectState_140633950* object, uint8_t* output)
{
    if (object->state != 0) {
        *output = (uint8_t)((const uint8_t*)object->state)[0x4c];
    } else {
        *output = 0;
    }
    return output;
}
}   // namespace f4m_140633950

// @f4 0x140633960
// HavokFileStreambufReader::sysGetFileSize   havokstream.cpp:753
namespace f4m_140633970 {
struct VirtualInterface
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual int unknown058();
};

struct Object
{
    uint8_t unknown000[0x10];
    VirtualInterface* object;
};

int HavokFileStreambufReader_sysGetFileSize(Object* outer)
{
    VirtualInterface* object = outer->object;
    if (object != nullptr)
        return object->unknown058();
    return -1;
}
}   // namespace f4m_140633970

// @f4 0x140633980
// HavokFileStreambufWriter::HavokFileStreambufWriter   havokstream.cpp:773
namespace f4m_140633990 {
struct Object;

struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
	unsigned char u18;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142cbe9c8[];
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 BSFile_ctor(unsigned __int64, unsigned __int64, unsigned int, unsigned int, unsigned char);

Object* HavokFileStreambufWriter_ctor(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u8 = 0xffff0001;
	apThis->u18 = 1;
	apThis->pVtable = DAT_142cbe9c8;
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r1 = (unsigned __int64)DAT_1438cc980.Allocate(0x1b0, 0, false);
	if (r1)
	{
	unsigned __int64 r2 = BSFile_ctor(r1, auiArg1, 1, 0x2800, 0);
	apThis->u10 = r2;
	return apThis;
	}
	apThis->u10 = 0;
	return apThis;
}
}   // namespace f4m_140633990

// @f4 0x140633a30
// HavokFileStreambufWriter::~HavokFileStreambufWriter   havokstream.cpp:782
namespace f4m_140633a40 {
class DispatchInterface140633a40_2a {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_142cbe9c8[];
extern unsigned char DAT_142c4a7c0[];

uint64_t HavokFileStreambufWriter_dtor(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x18);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cbe9c8);
    if (!(value1 == 0)) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        if (!(value3 == 0)) {
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3);
            reinterpret_cast<DispatchInterface140633a40_2a*>(value3)->Invoke(1);
            *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c4a7c0);
            return reinterpret_cast<uintptr_t>(DAT_142c4a7c0);
        }
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c4a7c0);
        return reinterpret_cast<uintptr_t>(DAT_142c4a7c0);
    }
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c4a7c0);
    return reinterpret_cast<uintptr_t>(DAT_142c4a7c0);
}
}   // namespace f4m_140633a40

// @f4 0x140633a90
// HavokFileStreambufWriter::write   havokstream.cpp:796
namespace f4m_140633aa0 {
class DispatchInterface140633aa0_13 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, int64_t) = 0;
};

uint64_t HavokFileStreambufWriter_write(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface140633aa0_13*>(value1)->Invoke(arg2, static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg3))));
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    return callResult1;
}
}   // namespace f4m_140633aa0

// @f4 0x140633ac0
// HavokFileStreambufWriter::flush   havokstream.cpp:843
namespace f4m_140633ad0 {
// src: RTTI .?AVHavokFileStreambufWriter@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class HavokFileStreambufWriter {
public:
    virtual void HavokFileStreambufWriter_flush();  // vtable slot 6
};

// Does nothing in this class.
void HavokFileStreambufWriter::HavokFileStreambufWriter_flush()
{
}
}   // namespace f4m_140633ad0

// @f4 0x140633ad0
// HavokFileStreambufWriter::seek   havokstream.cpp:808
namespace f4m_140633ae0 {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038(int64_t index, int value);
};

struct ObjectHolder
{
    uint8_t unknown000[0x10];
    VirtualObject* object;
};

int* HavokFileStreambufWriter_seek(ObjectHolder* holder, int* result, int index, int value)
{
    VirtualObject* object = holder->object;
    *result = 1;
    if (object != NULL)
    {
        object->unknown038(index, value);
        *result = 0;
    }
    return result;
}
}   // namespace f4m_140633ae0

// @f4 0x140633b10
// HavokFileStreambufWriter::tell   havokstream.cpp:826
namespace f4m_140633b20 {
// The stream state reached through the writer's +0x10 slot.  src: reasoned name
struct Inner
{
    uint8_t pad000[0x60];
    int32_t field60;    // +0x60
    uint8_t pad064[0x11c];
    int32_t field180;   // +0x180
};

// The writer holding the stream state.  src: reasoned name
struct Writer
{
    uint8_t pad000[0x10];
    Inner*  field10;    // +0x10
};

// Returns the stream's current position, or its stored position when unset.
// src: reasoned name
int32_t HavokFileStreambufWriter_tell(Writer* self)
{
    Inner* p = self->field10;
    if (p != NULL)
    {
        int32_t v = p->field60;
        if (v == -1)
            v = p->field180;
        return v;
    }
    return 0;
}
}   // namespace f4m_140633b20

// @f4 0x140633b40
// HavokFileStreambufWriter::isOk   havokstream.cpp:835
namespace f4m_140633b50 {
struct ObjectState_140633b50 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t state; 
};

uint8_t* HavokFileStreambufWriter_isOk(const ObjectState_140633b50* object, uint8_t* output)
{
    if (object->state != 0) {
        *output = (uint8_t)((const uint8_t*)object->state)[0x4c];
    } else {
        *output = 0;
    }
    return output;
}
}   // namespace f4m_140633b50

// @f4 0x140633b60
// <lambda_ddc36cace63a57e7ead6131bf1650e7c>::<lambda_ddc36cace63a57e7ead6131bf1650e7c>   aiprocess.h:1380
namespace f4m_140633b70 {
void* lambda_ddc36cac_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_140633b70

// @f4 0x140633b70
// <lambda_ddc36cace63a57e7ead6131bf1650e7c>::operator()   aiprocess.h:1380
namespace f4m_140633b80 {
void BSTArray_Add(void* target);

int32_t lambda_ddc36cac_op_call(void** owner)
{
    BSTArray_Add(*owner);
    return true;
}
}   // namespace f4m_140633b80

// @f4 0x140633ba0
// <lambda_07f928c4daff8325e90a3baa2c2bb149>::operator()   aiprocess.h:1395
namespace f4m_140633bb0 {
void BSTArray_Add_2(void* target);

int32_t lambda_07f928c4_op_call(void** owner)
{
    BSTArray_Add_2(*owner);
    return true;
}
}   // namespace f4m_140633bb0

// @f4 0x140633ef0
// <lambda_f5dbc928bcf67579d8c8105c5a039264>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140633f00 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_f5dbc928_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140633f00

// @f4 0x140633f70
// <lambda_197e596081e9808c3cff26e19159da2b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140633f80 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_197e5960_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140633f80

// @f4 0x140634020
// <lambda_f8f481d6b73b3cc40f8c6d9acbbdfa53>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140634030 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_f8f481d6_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140634030

// @f4 0x140634040
// <lambda_f8f481d6b73b3cc40f8c6d9acbbdfa53>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140634050 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_f8f481d6(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140634050

// @f4 0x140634090
// <lambda_39b16c986de284834550e622e30b4091>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406340a0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(DispatchSink* sink, Record* record);

bool lambda_39b16c98_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406340a0

// @f4 0x1406340e0
// <lambda_39b16c986de284834550e622e30b4091>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406340f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_39b16c98(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1406340f0

// @f4 0x1406341a0
// <lambda_dff7922edbe4d03382f02e4629194350>::operator()   aiprocess.h:1441
namespace f4m_1406341b0 {
class TESForm;
class FormEntryArray;

struct FormEntry1406341b0 {
    TESForm* form;
};

struct FormTypeCollector1406341b0 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_Add(FormEntryArray* output, const FormEntry1406341b0* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_1406341b0(FormTypeCollector1406341b0* collector, const FormEntry1406341b0& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_1406341b0

// @f4 0x1406341e0
// <lambda_010a5987d6b4099d69bf6a1f498d7722>::operator()   aiprocess.h:1453
namespace f4m_1406341f0 {
void BSTArray_Add_2(void* apArg1);

int lambda_010a5987_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_1406341f0

// @f4 0x140634220
// <lambda_59c4bc86de4987495d6803939d5f25d0>::operator()   aiprocess.h:1441
namespace f4m_140634230 {
struct Form_140634230
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140634230
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_140634230** form);

struct Functor_140634230
{
    const uint8_t* formType;
    Collector_140634230** collector;

    uint32_t operator()(Form_140634230** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_59c4bc86_op_call(Functor_140634230* self, Form_140634230** form)
{
    return (*self)(form);
}
}   // namespace f4m_140634230

// @f4 0x140634250
// TESDataHandler::ForEachFormOfType<HavokSystem::`anonymous namespace'::ApplyEditorDataFunctor>   tesdatahandler.h:384
namespace f4m_140634260 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int HavokSystem_ApplyEditorDataFunctor_op_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && HavokSystem_ApplyEditorDataFunctor_op_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_140634260

// @f4 0x140634330
// hkDeallocate<char>   hkmemoryrouter.h:296
namespace f4m_140634340 {
uint64_t hkMemoryRouter_easyFree(uint64_t, uint64_t);

extern uint32_t hkMemoryRouter_s_memoryRouter;

uint64_t hkDeallocate_f(uint64_t arg1)
{
    const uint32_t value1 = hkMemoryRouter_s_memoryRouter;
    const uint64_t callResult1 = reinterpret_cast<uintptr_t>(TlsGetValue(static_cast<DWORD>(value1)));
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x58);
    return hkMemoryRouter_easyFree(value3, arg1);
}
}   // namespace f4m_140634340

// @f4 0x140634440
// hkMap<unsigned __int64,unsigned __int64,hkMapOperations<unsigned __int64>,hkContainerHeapAllocator>::hkMap<unsigned __int64,unsigned __int64,hkMapOperations<unsigned __int64>,hkContainerHeapAllocator>   hkmap.h:215
namespace f4m_140634450 {
uint64_t hkMapBase_reserve(uint64_t, uint64_t, uint32_t);

extern unsigned char hkContainerHeapAllocator_s_alloc[];

uint64_t hkMap_ctor(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = 0xffffffffu;
    *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0;
    if (static_cast<uint32_t>(arg2) == 0) {
        return arg1;
    }
    hkMapBase_reserve(arg1, reinterpret_cast<uintptr_t>(hkContainerHeapAllocator_s_alloc), static_cast<uint32_t>(arg2));
    return arg1;
}
}   // namespace f4m_140634450

// @f4 0x140634640
// hkArray<HavokError::hkFileLine,hkContainerHeapAllocator>::~hkArray<HavokError::hkFileLine,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_140634650 {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator140634650 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A 16-byte element.
struct Item140634650 {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray140634650 {
    Item140634650* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkArray_dtor();
};

// hkArray::clearAndDeallocate.
void HavokArray140634650::hkArray_dtor()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator140634650*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Item140634650)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace f4m_140634650

// @f4 0x1406346b0
// hkMap<unsigned __int64,unsigned __int64,hkMapOperations<unsigned __int64>,hkContainerHeapAllocator>::~hkMap<unsigned __int64,unsigned __int64,hkMapOperations<unsigned __int64>,hkContainerHeapAllocator   hkmap.h:232
namespace f4m_1406346c0 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkMap_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_1406346c0

// @f4 0x1406346e0
// hkPointerMap<int,int,hkContainerHeapAllocator>::~hkPointerMap<int,int,hkContainerHeapAllocator>   hkpointermap.h:123
namespace f4m_1406346f0 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkMapBase_clearAndDeallocate(void* object, const unsigned char* data);
void hkMapBase_dtor(void* object);

void hkPointerMap_dtor(void* object)
{
    hkMapBase_clearAndDeallocate(object, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(object);
}
}   // namespace f4m_1406346f0

// @f4 0x140634850
// hkError::operator new   hkerror.h:20
namespace f4m_140634860 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkError_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_140634860

// @f4 0x140634880
// hkFileSystem::operator new   hkfilesystem.h:29
namespace f4m_140634890 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkFileSystem_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_140634890

// @f4 0x1406348b0
// hkStreamWriter::operator new   hkstreamwriter.h:20
namespace f4m_1406348c0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkStreamWriter_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_1406348c0

// @f4 0x1406348e0
// RagdollFurnitureModifier::operator delete   ragdollfurniturelistener.h:27
namespace f4m_1406348f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t tlsIndex);

extern uint32_t hkMemoryRouter_s_memoryRouter;

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(void* object, uint32_t value);
};

struct ThreadContext
{
    uint8_t unknown000[0x58];
    VirtualObject* unknown058;
};

void RagdollFurnitureModifier_op_delete(void* object)
{
    if (object == NULL)
        return;
    ThreadContext* context = (ThreadContext*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    VirtualObject* virtualObject = context->unknown058;
    virtualObject->unknown010(object, 0x10);
}
}   // namespace f4m_1406348f0

// @f4 0x140634920
// hkError::operator delete   hkerror.h:20
namespace f4m_140634930 {
extern "C" __declspec(dllimport) void* TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

struct AllocatedBlock
{
    const void* vtable;
    uint16_t allocationFlags;
    uint16_t allocationSize;
};

class MemoryAllocator
{
public:
    virtual ~MemoryAllocator();
    virtual void* BlockAlloc(int32_t bytes);
    virtual void BlockFree(void* block, int32_t bytes);
};

struct StackAllocator
{
    void* dispatch;
    void* implementation;
    int32_t slabSize;
    void* cursor;
    void* limit;
    void* firstNonLifoEnd;
    void* cachedEmptySlab;
    MemoryAllocator* slabAllocator;
    MemoryAllocator* largeAllocator;
    MemoryAllocator* internalAllocator;
};

struct MemoryRouter
{
    StackAllocator stack;
    MemoryAllocator* temporary;
    MemoryAllocator* heap;
};

void hkError_op_delete(AllocatedBlock* block, size_t fallbackSize)
{
    const uint16_t size = block->allocationSize;
    if (size != 0xffffu)
        fallbackSize = size;
    MemoryRouter* router = static_cast<MemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    return router->heap->BlockFree(block, static_cast<int32_t>(fallbackSize));
}
}   // namespace f4m_140634930

// @f4 0x140634970
// hkFileSystem::operator delete   hkfilesystem.h:29
namespace f4m_140634980 {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Stand-ins (Q5 flagged until include/ has the classes).
class DispatchTarget_140634980 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void*, uint32_t);
};

class Cls140634980 {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void hkFileSystem_op_delete(uint64_t a2);
};

void Cls140634980::hkFileSystem_op_delete(uint64_t a2)
{
    uint16_t w = f0a;
    uint64_t idx = a2;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    DispatchTarget_140634980* tgt = *(DispatchTarget_140634980**)((char*)tls + 0x58);
    tgt->Slot2(this, (uint32_t)idx);
}
}   // namespace f4m_140634980

// @f4 0x1406349c0
// hkStreamReader::operator delete   hkstreamreader.h:24
namespace f4m_1406349d0 {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Stand-ins (Q5 flagged until include/ has the classes).
class DispatchTarget_1406349d0 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void*, uint32_t);
};

class Cls1406349d0 {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void hkStreamReader_op_delete(uint64_t a2);
};

void Cls1406349d0::hkStreamReader_op_delete(uint64_t a2)
{
    uint16_t w = f0a;
    uint64_t idx = a2;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    DispatchTarget_1406349d0* tgt = *(DispatchTarget_1406349d0**)((char*)tls + 0x58);
    tgt->Slot2(this, (uint32_t)idx);
}
}   // namespace f4m_1406349d0

// @f4 0x140634a10
// hkStreamWriter::operator delete   hkstreamwriter.h:20
namespace f4m_140634a20 {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Stand-ins (Q5 flagged until include/ has the classes).
class DispatchTarget_140634a20 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void*, uint32_t);
};

class Cls140634a20 {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void hkStreamWriter_op_delete(uint64_t a2);
};

void Cls140634a20::hkStreamWriter_op_delete(uint64_t a2)
{
    uint16_t w = f0a;
    uint64_t idx = a2;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    DispatchTarget_140634a20* tgt = *(DispatchTarget_140634a20**)((char*)tls + 0x58);
    tgt->Slot2(this, (uint32_t)idx);
}
}   // namespace f4m_140634a20

// @f4 0x140634a60
// hknpModifier::operator delete   hknpmodifier.h:127
namespace f4m_140634a70 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpModifier_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 8);
    }
}
}   // namespace f4m_140634a70

// @f4 0x140634ad0
// HavokSystem::`anonymous namespace'::ApplyEditorDataFunctor::operator()   havokstream.cpp:610
namespace f4m_140634ae0 {
// BSContainer::ForEachResult HavokSystem::`anonymous namespace'::ApplyEditorDataFunctor::operator()(TESForm* apForm)
// src: PC_PDB_2019 0x140634ae0
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& rhs);
    const char* pData;
};

class TESForm
{
public:
    char pad00[0x20];
};

class BGSCollisionLayer : public TESForm
{
public:
    unsigned __int64 GenerateBitField() const;
    char pad20[0x18];
    unsigned int uiCollisionIdx;  // +0x38
    unsigned int uiDebugColor;    // +0x3c
    unsigned int bTrigger : 1;    // +0x40 bit 0
    unsigned int bSensor : 1;     // +0x40 bit 1
    unsigned int uiFlagsRest : 30;
    char pad44[0x04];
    BSFixedString kName;          // +0x48
};

class bhkCollisionFilter
{
public:
    char pad000[0x1a0];
    unsigned __int64 pLayerBitfields[64]; // +0x1a0
    char pad3a0[0x10];
    BSFixedString pLayerNames[64];        // +0x3b0
    unsigned int pDebugColors[64];        // +0x5b0
};

extern bhkCollisionFilter* DAT_1458e0ad8;      // bhkCollisionFilter::pinstanceS
extern unsigned __int64 DAT_1459db6a0;         // ullLayerIndexCheckS

struct ApplyEditorDataFunctor_140634ae0
{
    unsigned __int64 ullTriggerLayers; // +0x00
    unsigned __int64 ullSensorLayers;  // +0x08
    BSContainer::ForEachResult HavokSystem_ApplyEditorDataFunctor_op_call(TESForm* apForm);
};

BSContainer::ForEachResult ApplyEditorDataFunctor_140634ae0::HavokSystem_ApplyEditorDataFunctor_op_call(TESForm* apForm)
{
    BGSCollisionLayer* pLayer = static_cast<BGSCollisionLayer*>(apForm);
    unsigned int uiColor = pLayer->uiDebugColor;
    unsigned int uiIndex = pLayer->uiCollisionIdx;
    bhkCollisionFilter* pFilter = DAT_1458e0ad8;
    unsigned __int64 ullBits = pLayer->GenerateBitField();
    if (uiIndex < 64)
    {
        if ((DAT_1459db6a0 & (1ull << uiIndex)) == 0)
        {
            DAT_1459db6a0 |= 1ull << uiIndex;
            pFilter->pLayerBitfields[uiIndex] = ullBits;
            pFilter->pDebugColors[uiIndex] = uiColor;
            pFilter->pLayerNames[uiIndex] = pLayer->kName;
        }
    }
    if (pLayer->bTrigger)
        ullTriggerLayers |= 1ull << pLayer->uiCollisionIdx;
    if ((unsigned char)pLayer->bSensor & 1)
        ullSensorLayers |= 1ull << pLayer->uiCollisionIdx;
    return BSContainer::kContinue;
}
}   // namespace f4m_140634ae0

// @f4 0x140634ba0
// HavokError::`scalar deleting destructor'
namespace f4m_140634bb0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

extern void HavokError_dtor(hkReferencedObject* self);   // the class's destructor, out of line

// scalar deleting destructor of a Havok referenced object (HK_DECLARE_CLASS_ALLOCATOR delete)
void* HavokError_scalar_deleting_destructor(hkReferencedObject* self, unsigned int flags)
{
    HavokError_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x30);
    }
    return self;
}
}   // namespace f4m_140634bb0

// @f4 0x140634c00
// HavokFileStreambufReader::`scalar deleting destructor'
namespace f4m_140634c10 {
// HavokFileStreambufReader_scalar_deleting_destructor: HavokFileStreambufReader, virtual function slot 0 (deleting destructor):
// deletes the owned stream when it owns it, becomes an hkBaseObject, then returns its memory
// to the thread's Havok allocator when bit 0 of a_flags asks for it.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct HavokThreadAllocator
{
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void BlockFree(void* a_block, unsigned int a_size);
};

struct HavokMemoryRouter
{
    unsigned char pad00[0x58];
    HavokThreadAllocator* allocator;
};

struct OwnedStream
{
    virtual void DeleteThis(unsigned int a_flags);
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class HavokFileStreambufReader
{
public:
    virtual ~HavokFileStreambufReader() {}

    HavokFileStreambufReader* HavokFileStreambufReader_scalar_deleting_destructor(unsigned int a_flags);

    unsigned char pad08[0x2];
    unsigned short memSize;
    unsigned char pad0c[0x4];
    OwnedStream* stream;
    bool ownsStream;
};

HavokFileStreambufReader* HavokFileStreambufReader::HavokFileStreambufReader_scalar_deleting_destructor(unsigned int a_flags)
{
    this->HavokFileStreambufReader::~HavokFileStreambufReader();
    if (stream && ownsStream) {
        stream->DeleteThis(1);
    }
    reinterpret_cast<hkBaseObject*>(this)->hkBaseObject::~hkBaseObject();
    if (a_flags & 1) {
        unsigned int size = 0x20;
        if (memSize != 0xffff) {
            size = memSize;
        }
        HavokMemoryRouter* router = static_cast<HavokMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->allocator->BlockFree(this, size);
    }
    return this;
}
}   // namespace f4m_140634c10

// @f4 0x140634c90
// HavokFileStreambufWriter::`scalar deleting destructor'
namespace f4m_140634ca0 {
struct Object;
class Type1_10;
struct Result1;
class Type3_58;

struct Object
{
	void** pVtable;
	char pad08[0x2];
	unsigned short ua;
	char pad0c[0x4];
	Type1_10* p10;
	unsigned char u18;
};

class Type1_10
{

public:
	virtual void V0(unsigned int);
};

struct Result1
{
	char pad00[0x58];
	Type3_58* p58;
};

class Type3_58
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2(Object*, unsigned int);
};

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern void* DAT_142cbe9c8[];
extern void* DAT_142c4a7c0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

Object* HavokFileStreambufWriter_scalar_deleting_destructor(Object* apThis, unsigned int auiArg1)
{
	apThis->pVtable = DAT_142cbe9c8;
	if (apThis->u18)
	{
	Type1_10* v0 = apThis->p10;
	if (v0)
	{
	v0->V0(1);
	}
	}
	apThis->pVtable = DAT_142c4a7c0;
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	unsigned short v1 = apThis->ua;
	unsigned int v2;
	v2 = 0x20;
	if ((unsigned short)v1 != 0xffff)
	{
	v2 = (unsigned short)v1;
	}
	Result1* r1 = (Result1*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	r1->p58->V2(apThis, v2);
	}
	return apThis;
}
}   // namespace f4m_140634ca0

// @f4 0x140634d20
// HavokStreambufFactory::`scalar deleting destructor'
namespace f4m_140634d30 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter; // hkMemoryRouter thread-local index

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    char m_stackState[0x58];
    hkMemoryAllocator* m_heap;
};

// src: reasoned name (scalar deleting destructor of a Havok referenced object freed to the thread's heap with its
// recorded size)
hkReferencedObject* hkReferencedObject140634d30_ScalarDeletingDestructor(hkReferencedObject* object, unsigned int flags)
{
    object->hkBaseObject::~hkBaseObject();
    if (flags & 1) {
        int numBytes = object->m_memSizeAndFlags == 0xffff ? sizeof(hkReferencedObject) : object->m_memSizeAndFlags;
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_heap->blockFree(object, numBytes);
    }
    return object;
}
}   // namespace f4m_140634d30

// @f4 0x140634d80
// RagdollFurnitureModifier::`scalar deleting destructor'
namespace f4m_140634d90 {
extern "C" __declspec(dllimport) void* TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class MemoryAllocator
{
public:
    virtual ~MemoryAllocator();
    virtual void* BlockAlloc(int32_t bytes);
    virtual void BlockFree(void* block, int32_t bytes);
};

struct StackAllocator
{
    void* dispatch;
    void* implementation;
    int32_t slabSize;
    void* cursor;
    void* limit;
    void* firstNonLifoEnd;
    void* cachedEmptySlab;
    MemoryAllocator* slabAllocator;
    MemoryAllocator* largeAllocator;
    MemoryAllocator* internalAllocator;
};

struct MemoryRouter
{
    StackAllocator stack;
    MemoryAllocator* temporary;
    MemoryAllocator* heap;
};

struct RagdollFurnitureModifier
{
    const void* vtable;
    uint32_t referenceState;

    RagdollFurnitureModifier* RagdollFurnitureModifier_scalar_deleting_destructor(uint8_t flags);
};

extern RagdollFurnitureModifier* DAT_1459d6df8;
extern const void* DAT_142cbe828[];

RagdollFurnitureModifier* RagdollFurnitureModifier::RagdollFurnitureModifier_scalar_deleting_destructor(uint8_t flags)
{
    DAT_1459d6df8 = 0;
    vtable = DAT_142cbe828;
    if (flags & 1)
    {
        MemoryRouter* router = static_cast<MemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->heap->BlockFree(this, sizeof(*this));
    }
    return this;
}
}   // namespace f4m_140634d90

// @f4 0x140634dd0
// hkError::`scalar deleting destructor'
namespace f4m_140634de0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_140634de0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_140634de0

// @f4 0x140634e30
// hkFileSystem::`scalar deleting destructor'
namespace f4m_140634e40 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_140634e40(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_140634e40

// @f4 0x140634e90
// hkStreamReader::`scalar deleting destructor'
namespace f4m_140634ea0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_140634ea0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_140634ea0

// @f4 0x140634ef0
// hkStreamWriter::`scalar deleting destructor'
namespace f4m_140634f00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_140634f00(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_140634f00

// @f4 0x140634f50
// hkWin32FileSystem::`scalar deleting destructor'
namespace f4m_140634f60 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_140634f60(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_140634f60

// @f4 0x140634fb0
// hknpModifier::`scalar deleting destructor'
namespace f4m_140634fc0 {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

class hknpModifier
{
public:
    virtual ~hknpModifier() {}
};

void* hknpModifier_scalar_deleting_destructor(hknpModifier* self, unsigned int flags)
{
    self->hknpModifier::~hknpModifier();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 8);
    }
    return self;
}
}   // namespace f4m_140634fc0

// @f4 0x140635080
// HavokError::KillArray   havokerror.h:298
namespace f4m_140635090 {
// src: PC_PDB_2019 0x140635090

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern uint32_t hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
};

class hkMemoryRouter {
public:
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;

    static void easyFree(hkMemoryAllocator& a, void* p);
};

struct hkContainerHeapAllocator {
};

template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    int32_t getSize() const {
        return m_size;
    }

    T& operator[](int32_t i) {
        return m_data[i];
    }
};

class HavokError {
public:
    struct hkFileLine {
        char* pFile;
        int64_t iLine;
    };

protected:
    void KillArray(hkArray<hkFileLine, hkContainerHeapAllocator>& arArray);
};

void HavokError::KillArray(hkArray<hkFileLine, hkContainerHeapAllocator>& arArray) {
    for (int32_t i = 0; i < arArray.getSize(); ++i) {
        hkFileLine item = arArray[i];
        hkMemoryRouter* pRouter = reinterpret_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        hkMemoryRouter::easyFree(*pRouter->m_heap, item.pFile);
    }
}
}   // namespace f4m_140635090

// @f4 0x1406350f0
// BSTSingletonSDM<RagdollFurnitureModifier,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140635100 {
struct ProcessState
{
    virtual ~ProcessState();
};

extern ProcessState* DAT_1459d6df8;

void BSTSingletonSDM_KillSDM()
{
    if (DAT_1459d6df8)
    {
        DAT_1459d6df8->~ProcessState();
        DAT_1459d6df8 = 0;
    }
}
}   // namespace f4m_140635100

// @f4 0x140635120
// BSTSingletonSDMBase<BSTSDMTraits<RagdollFurnitureModifier,BSTSingletonSDMOpStaticBuffer<RagdollFurnitureModifier> > >::KillSDM   bstsingleton.h:128
namespace f4m_140635130 {
// RagdollFurnitureModifier: the singleton object (destroyed through its virtual destructor).
class RagdollFurnitureModifier {
public:
    virtual ~RagdollFurnitureModifier();
};

extern RagdollFurnitureModifier* g_1459d6df8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<RagdollFurnitureModifier,BSTSingletonSDMOpStaticBuffer<RagdollFurnitureModifier>>>
struct RagdollFurnitureModifierSingleton {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void RagdollFurnitureModifierSingleton::KillSDM()
{
    if (g_1459d6df8) {
        g_1459d6df8->~RagdollFurnitureModifier();
        g_1459d6df8 = nullptr;
    }
}
}   // namespace f4m_140635130

// @f4 0x1406352b0
// hkArrayBase<HavokError::hkFileLine>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1406352c0 {
struct SixteenByteElementBuffer
{
    void* data;
    unsigned int size;
    int capacityAndFlags;
};

struct BufferMemoryAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void FreeBlock(void* data, unsigned int bytes);
};

// src: reasoned name; clears a buffer and frees owned storage containing sixteen-byte elements.
void ClearAndFreeSixteenByteElementBuffer(
    SixteenByteElementBuffer* buffer, BufferMemoryAllocator* allocator)
{
    buffer->size = 0;
    if (buffer->capacityAndFlags >= 0) {
        unsigned int capacity = buffer->capacityAndFlags & 0x3fffffff;
        allocator->FreeBlock(buffer->data, capacity * 16);
    }
    buffer->data = 0;
    buffer->capacityAndFlags = static_cast<int>(0x80000000u);
}
}   // namespace f4m_1406352c0

// @f4 0x140635370
// HavokError::assertMessage   havokerror.h:186
namespace f4m_140635380 {
// Reports a Havok assertion through the engine's assert channel, naming the source file without its directory.

// src: PC_PDB_2019 0x1400431d0
int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);

namespace BSCoreMessage {
    // src: PC_PDB_2019 0x141b15de0
    void Assert(const char* file, unsigned int line, const char* format, ...);
}

// src: PC_PDB_2019 (class name)
class HavokError {
public:
    // src: PC_PDB_2019 0x140635380
    virtual void assertMessage(const char* what, int id, const char* description, const char* file, int line);
};

// src: PC_PDB_2019 0x140635380
void HavokError::assertMessage(const char* what, int id, const char* description, const char* file, int line)
{
    char message[1024] = "";
    if (what) {
        strcpy_s(message, sizeof(message), what);
    }
    char idText[1024] = "";
    FormatTextBuffer(idText, sizeof(idText), " ID: 0x%X Message: ", id);
    strcat_s(message, sizeof(message), idText);
    if (description) {
        strcat_s(message, sizeof(message), description);
    }

    const char* fileName = 0;
    if (file) {
        const char* separator = strrchr(file, '\\');
        fileName = (separator && separator[1] != '\0') ? separator + 1 : 0;
    }
    BSCoreMessage::Assert(fileName ? fileName : file, line, message);
}
}   // namespace f4m_140635380

// @f4 0x140635480
// hknpModifier::cacheDeactivatedCallback   hknpmodifier.h:241
namespace f4m_140635490 {
class hknpSimulationThreadContext;
class hknpModifierSharedData;
struct hknpCdBodyBase;
struct hknpCollisionCache;

class hknpModifier
{
public:
    virtual void cacheReactivatedCallback(hknpSimulationThreadContext const& tl,
                                          hknpModifierSharedData const& sharedData,
                                          hknpCdBodyBase const& cdBodyA,
                                          hknpCdBodyBase const& cdBodyB,
                                          hknpCollisionCache const* cdCache);
};

// src: PC_PDB_2019 0x140635490
void hknpModifier::cacheReactivatedCallback(hknpSimulationThreadContext const& tl,
                                            hknpModifierSharedData const& sharedData,
                                            hknpCdBodyBase const& cdBodyA,
                                            hknpCdBodyBase const& cdBodyB,
                                            hknpCollisionCache const* cdCache)
{
}
}   // namespace f4m_140635490

// @f4 0x140635490
// hknpModifier::cacheReactivatedCallback   hknpmodifier.h:248
namespace f4m_1406354a0 {
class hknpSimulationThreadContext;
class hknpModifierSharedData;
class hknpCdBodyBase;
class hknpCollisionCache;

class hknpModifier {
public:
    virtual void cacheReactivatedCallback(
        hknpSimulationThreadContext const& tl,
        hknpModifierSharedData const& sharedData,
        hknpCdBodyBase const& cdBodyA,
        hknpCdBodyBase const& cdBodyB,
        hknpCollisionCache const* cdCache);
};

// src: PC_PDB_2019 0x1406354a0
void hknpModifier::cacheReactivatedCallback(
    hknpSimulationThreadContext const& tl,
    hknpModifierSharedData const& sharedData,
    hknpCdBodyBase const& cdBodyA,
    hknpCdBodyBase const& cdBodyB,
    hknpCollisionCache const* cdCache)
{
}
}   // namespace f4m_1406354a0

// @f4 0x1406354a0
// hkArrayBase<HavokError::hkFileLine>::clear   hkarray.inl:90
namespace f4m_1406354b0 {
// hkArrayBase_clear: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object_1406354b0 {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_clear();
};

void Object_1406354b0::hkArrayBase_clear()
{
    value = 0;
}
}   // namespace f4m_1406354b0

// @f4 0x1406354b0
// hkPointerMap<int,int,hkContainerHeapAllocator>::clear   hkpointermap.h:281
namespace f4m_1406354c0 {
void hkMapBase_clear();

void hkPointerMap_clear(void)
{
    hkMapBase_clear();
    return;
}
}   // namespace f4m_1406354c0

// @f4 0x1406354c0
// hkArray<HavokError::hkFileLine,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1406354d0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1406354d0

// @f4 0x140635520
// HavokError::disableReport   havokerror.h:375
namespace f4m_140635530 {
extern "C" unsigned __int64 hkString_strDup(const char* apString);

class HavokError : public hkReferencedObject
{
public:
    struct hkFileLine
    {
        unsigned __int64 fileHash;
        int line;
    };

    hkArray<hkFileLine, hkContainerHeapAllocator> m_disabledReports;

    virtual void disableReport(const char* apFile, int aiLine);
};

// src: PC_PDB_2019 0x140635530
void HavokError::disableReport(const char* apFile, int aiLine)
{
    char pfile[128];
    char pext[32];
    _splitpath_s(apFile, 0, 0, 0, 0, pfile, sizeof(pfile), pext, sizeof(pext));
    strcat_s(pfile, sizeof(pfile), pext);

    hkFileLine ap;
    ap.fileHash = hkString_strDup(pfile);
    ap.line = aiLine;
    m_disabledReports.pushBack(ap);
}
}   // namespace f4m_140635530

// @f4 0x140635600
// HavokError::enableAll   havokerror.h:98
namespace f4m_140635610 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void hkMapBase_clear(void*);

void HavokError_enableAll(Object* apArg1)
{
    hkMapBase_clear(&apArg1->m20);
}
}   // namespace f4m_140635610

// @f4 0x140635610
// HavokError::enableReport   havokerror.h:346
namespace f4m_140635620 {
class HavokError : public hkError // src: PC_PDB_2019 0x140635620
{
public:
	struct hkFileLine
	{
		const char* m_file;
		int m_line;
	};

	virtual void disableReport(const char* apFile, int aiLine);
	virtual void enableReport(const char* apFile, int aiLine);

	hkArray<hkFileLine, hkContainerHeapAllocator> m_disabledReports;
	hkPointerMap<int, int, hkContainerHeapAllocator> m_disabledAssertIds;
};

// src: PC_PDB_2019 0x140635620
void HavokError::enableReport(const char* apFile, int aiLine)
{
	char pfile[128];
	char pext[32];
	_splitpath_s(apFile, 0, 0, 0, 0, pfile, sizeof(pfile), pext, sizeof(pext));
	strcat_s(pfile, sizeof(pfile), pext);

	for (int i = 0; i < m_disabledReports.getSize(); ++i)
	{
		hkFileLine entry = m_disabledReports[i];
		if (hkString::strCasecmp(pfile, entry.m_file) == 0 && aiLine == entry.m_line)
		{
			hkMemoryRouter::easyFree(hkMemoryRouter::getInstance().heap(), const_cast<char*>(entry.m_file));
			m_disabledReports.removeAt(i);
			break;
		}
	}
}
}   // namespace f4m_140635620

// @f4 0x140635750
// HavokError::errorMessage   havokerror.h:214
namespace f4m_140635760 {
// src: RTTI .?AVHavokError@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class HavokError {
public:
    virtual void HavokError_errorMessage();  // vtable slot 15
    virtual void HavokError_warningMessage();  // vtable slot 16
    virtual void HavokError_programFlowMessage();  // vtable slot 17
    virtual void HavokError_showString();  // vtable slot 18
};

// Does nothing in this class.
void HavokError::HavokError_errorMessage()
{
}
}   // namespace f4m_140635760

// @f4 0x140635760
// hkStreamWriter::flush   hkstreamwriter.h:33
namespace f4m_140635770 {
// hkStreamWriter is a Havok stream sink; flush forces pending bytes out.
class hkStreamWriter {
public:
    virtual void flush();
};

// src: PC_PDB_2019 0x140635770
void hkStreamWriter::flush() {}
}   // namespace f4m_140635770

// @f4 0x140635770
// hkArrayBase<HavokError::hkFileLine>::getCapacity   hkarray.inl:47
namespace f4m_140635780 {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace f4m_140635780

// @f4 0x140635780
// RagdollFurnitureModifier::getEnabledFunctions   ragdollfurniturelistener.h:31
namespace f4m_140635790 {
// src: RTTI .?AVRagdollFurnitureModifier@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class RagdollFurnitureModifier {
public:
    virtual uint32_t RagdollFurnitureModifier_getEnabledFunctions();  // vtable slot 1
};

// Returns the constant 2 for this class.
uint32_t RagdollFurnitureModifier::RagdollFurnitureModifier_getEnabledFunctions()
{
    return 2;
}
}   // namespace f4m_140635790

// @f4 0x140635790
// hkError::getMinimumMessageLevel   hkerror.h:55
namespace f4m_1406357a0 {
// src: PC_PDB_2019 0x1406357a0

class hkError {
public:
    enum Message {
        MESSAGE_NONE = 0
    };

    virtual Message getMinimumMessageLevel();
};

hkError::Message hkError::getMinimumMessageLevel()
{
    return MESSAGE_NONE;
}
}   // namespace f4m_1406357a0

// @f4 0x1406357a0
// hkArrayBase<HavokError::hkFileLine>::getSize   hkarray.inl:41
namespace f4m_1406357b0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1406357b0 {
    uint8_t unknown0[8];
    int value;
};

// Reads the value through argument 1.
int hkArrayBase_getSize(Owner_1406357b0* p) { return p->value; }
}   // namespace f4m_1406357b0

// @f4 0x1406357b0
// hkPointerMap<int,int,hkContainerHeapAllocator>::getWithDefault   hkpointermap.h:185
namespace f4m_1406357c0 {
void hkMapBase_getWithDefault(unsigned __int64, unsigned __int64, unsigned __int64);

void hkPointerMap_getWithDefault(unsigned __int64 auiArg0, unsigned int auiArg1, unsigned int auiArg2)
{
	hkMapBase_getWithDefault(auiArg0, (int)((unsigned int)auiArg1), (int)((unsigned int)auiArg2));
}
}   // namespace f4m_1406357c0

// @f4 0x1406357c0
// HavokError::hkGetFileBaseName   havokerror.h:258
namespace f4m_1406357d0 {
uint64_t hkString_strRchr(uint64_t, int32_t);

extern unsigned char DAT_142cbec34[];

void HavokError_hkGetFileBaseName(uint64_t arg1, uint64_t arg2)
{
    uint64_t loopValue1 = arg2;
    uint64_t loopValue2 = static_cast<uint64_t>(0);
    for (;;) {
        const int8_t value321 = *reinterpret_cast<const int8_t*>(loopValue2 + reinterpret_cast<uintptr_t>(DAT_142cbec34));
        const uint64_t callResult391 = hkString_strRchr(loopValue1, static_cast<int32_t>(value321));
        loopValue1 = callResult391;
        if (!(loopValue1 == 0)) {
            loopValue1 = (loopValue1 + 1);
        }
        loopValue2 = (loopValue2 + 1);
        if (!(static_cast<int64_t>(loopValue2) < static_cast<int64_t>(2))) {
            break;
        }
    }
}
}   // namespace f4m_1406357d0

// @f4 0x140635850
// HavokError::isEnabled   havokerror.h:93
namespace f4m_140635860 {
uint64_t hkMapBase_getWithDefault(uint64_t, int64_t, uint32_t);

uint64_t HavokError_isEnabled(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t callResult1 = hkMapBase_getWithDefault((arg1 + 0x20), static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg3))), 0);
    *reinterpret_cast<uint8_t*>(arg2) = static_cast<uint8_t>(static_cast<uint32_t>(callResult1) == 0);
    return arg2;
}
}   // namespace f4m_140635860

// @f4 0x140635880
// HavokError::isReportEnabled   havokerror.h:315
namespace f4m_140635890 {
struct FileEntry
{
    const char* name;
    uint64_t id;
};

struct FileFilter
{
    char filterState[0x10];
    FileEntry* entries;
    int32_t count;

    bool HavokError_isReportEnabled(const char* path, uint32_t id) const;
};

int hkString_strCasecmp(const char* left, const char* right);

bool FileFilter::HavokError_isReportEnabled(const char* path, uint32_t id) const
{
    if (count)
    {
        char extension[32];
        char fileName[128];
        _splitpath_s(path, 0, 0, 0, 0, fileName, sizeof(fileName), extension, sizeof(extension));
        strcat_s(fileName, sizeof(fileName), extension);

        for (int32_t index = 0; index < count; ++index)
        {
            FileEntry entry = entries[index];
            if (hkString_strCasecmp(fileName, entry.name) == 0 && id == static_cast<uint32_t>(entry.id))
                return false;
        }
    }
    return true;
}
}   // namespace f4m_140635890

// @f4 0x140635960
// hkStreamReader::isSeekTellSupported   hkstreamreader.h:45
namespace f4m_140635970 {
// src: PC_PDB_2019 0x140635970
extern "C" int hkStreamReader_isSeekTellSupported()
{
    return 0;
}
}   // namespace f4m_140635970

// @f4 0x140635970
// hknpModifier::manifoldCreatedCallback   hknpmodifier.h:153
namespace f4m_140635980 {
class hknpSimulationThreadContext;
class hknpModifierSharedData;
struct hknpCdBody;

class hknpModifier
{
public:
    struct ManifoldCreatedCallbackInput;
    virtual void manifoldCreatedCallback(hknpSimulationThreadContext const& tl,
                                         hknpModifierSharedData const& sharedData,
                                         hknpCdBody const& cdBodyA,
                                         hknpCdBody const& cdBodyB,
                                         ManifoldCreatedCallbackInput* __restrict input);
};

// src: PC_PDB_2019 0x140635980
void hknpModifier::manifoldCreatedCallback(hknpSimulationThreadContext const& tl,
                                           hknpModifierSharedData const& sharedData,
                                           hknpCdBody const& cdBodyA,
                                           hknpCdBody const& cdBodyB,
                                           ManifoldCreatedCallbackInput* __restrict input)
{
}
}   // namespace f4m_140635980

// @f4 0x140635980
// hknpModifier::manifoldDestroyedCallback   hknpmodifier.h:171
namespace f4m_140635990 {
// Minimal declarations of the types named in the callback signature.
class hknpSimulationThreadContext;
class hknpModifierSharedData;
struct hknpCdBody;
struct hknpManifold;

class hknpModifier
{
public:
    // src: PC_PDB_2019 0x140635990
    virtual void hknpModifier_manifoldDestroyedCallback(hknpSimulationThreadContext const& tl,
                                         hknpModifierSharedData const& sharedData,
                                         hknpCdBody const& cdBodyA,
                                         hknpCdBody const& cdBodyB,
                                         hknpManifold* __restrict manifold);
};

// Virtual function slot 4; the default implementation has no work to do.
void hknpModifier::hknpModifier_manifoldDestroyedCallback(hknpSimulationThreadContext const& tl,
                                           hknpModifierSharedData const& sharedData,
                                           hknpCdBody const& cdBodyA,
                                           hknpCdBody const& cdBodyB,
                                           hknpManifold* __restrict manifold)
{
}
}   // namespace f4m_140635990

// @f4 0x140635990
// hknpModifier::manifoldProcessCallback   hknpmodifier.h:163
namespace f4m_1406359a0 {
class hknpSimulationThreadContext;
class hknpModifierSharedData;
struct hknpCdBody;
struct hknpManifold;

class hknpModifier
{
public:
    virtual void manifoldProcessCallback(hknpSimulationThreadContext const& tl,
                                         hknpModifierSharedData const& sharedData,
                                         hknpCdBody const& cdBodyA,
                                         hknpCdBody const& cdBodyB,
                                         hknpManifold* __restrict manifold);
};

// src: PC_PDB_2019 0x1406359a0
void hknpModifier::manifoldProcessCallback(hknpSimulationThreadContext const& tl,
                                           hknpModifierSharedData const& sharedData,
                                           hknpCdBody const& cdBodyA,
                                           hknpCdBody const& cdBodyB,
                                           hknpManifold* __restrict manifold)
{
}
}   // namespace f4m_1406359a0

// @f4 0x1406359a0
// HavokError::message   havokerror.h:120
namespace f4m_1406359b0 {
// src: PC_PDB_2019 0x1437182c0
extern SettingT<INISettingCollection> bDisableHavokAsserts;

// src: PC_PDB_2019 0x1406359b0
class HavokError : public hkError
{
public:
    virtual int message(Message aMessage, int aiId, const char* apDescription,
                        const char* apFile, int aiLine);

    // src: PC_PDB_2019
    virtual void disableReport(const char* file, int line);
    virtual void enableReport(const char* file, int line);
    virtual void assertMessage(const char* label, int id, const char* description,
                               const char* file, int line);
    // src: reasoned name from the severity of the message it receives
    virtual void errorMessage(const char* label, int id, const char* description,
                              const char* file, int line);
    // src: PC_PDB_2019
    virtual void warningMessage(const char* label, int id, const char* description,
                                const char* file, int line);
    virtual void programFlowMessage(const char* label, int id, const char* description,
                                    const char* file, int line);

protected:
    // src: PC_PDB_2019 0x140635890
    bool isReportEnabled(const char* file, int line);
};

// src: PC_PDB_2019 0x1406359b0
int HavokError::message(Message aMessage, int aiId, const char* apDescription,
                        const char* apFile, int aiLine)
{
    int ret = 1;
    if (aiId == -1) {
        if (!isReportEnabled(apFile, aiLine))
            ret = 0;
    } else {
        if (!isEnabled(aiId))
            ret = 0;
        else if (aMessage == MESSAGE_ASSERT && bDisableHavokAsserts.uValue.b)
            ret = 0;
    }

    if (ret) {
        switch (aMessage) {
        case MESSAGE_REPORT:
            programFlowMessage("Report", aiId, apDescription, apFile, aiLine);
            break;
        case MESSAGE_WARNING:
            warningMessage("Warning", aiId, apDescription, apFile, aiLine);
            break;
        case MESSAGE_ASSERT:
        case MESSAGE_ERROR:
            assertMessage("Assert", aiId, apDescription, apFile, aiLine);
            break;
        default:
            errorMessage("Error", aiId, apDescription, apFile, aiLine);
            break;
        }
    }

    return ret;
}
}   // namespace f4m_1406359b0

// @f4 0x140635a90
// hkFileSystem::mkdir   hkfilesystem.h:145
namespace f4m_140635aa0 {
enum hkFileSystemResult {
    HKFS_OK = 0,
    HKFS_FAIL = 1,
    HKFS_UNSUPPORTED = 2
};

class hkFileSystem {
public:
    virtual ~hkFileSystem();
    virtual hkFileSystemResult mkdir(char const* path);
};

// src: PC_PDB_2019 0x140635aa0
hkFileSystemResult hkFileSystem::mkdir(char const* path) {
    return HKFS_UNSUPPORTED;
}
}   // namespace f4m_140635aa0

// @f4 0x140635aa0
// hknpModifier::modifyMotionGravity   hknpmodifier.h:234
namespace f4m_140635ab0 {
class hknpSimulationThreadContext;
struct hknpMotionId
{
    unsigned int m_id;   // 0x00
};
class hkVector4f;

class hknpModifier
{
public:
    virtual void modifyMotionGravity(hknpSimulationThreadContext const& tl,
                                     hknpMotionId motionId,
                                     hkVector4f& gravity);
};

// src: PC_PDB_2019 0x140635ab0
void hknpModifier::modifyMotionGravity(hknpSimulationThreadContext const& tl,
                                       hknpMotionId motionId,
                                       hkVector4f& gravity)
{
}
}   // namespace f4m_140635ab0

// @f4 0x140635ab0
// HavokStreambufFactory::openWriter   havokstreambuffactory.h:57
namespace f4m_140635ac0 {
class DispatchInterface140635ac0_21 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t HavokFileStreambufWriter_ctor(uint64_t, uint64_t);

extern uint32_t hkMemoryRouter_s_memoryRouter;

uint64_t HavokStreambufFactory_openWriter(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = hkMemoryRouter_s_memoryRouter;
    const uint64_t callResult1 = reinterpret_cast<uintptr_t>(TlsGetValue(static_cast<DWORD>(value1)));
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x58);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface140635ac0_21*>(value3)->Invoke(0x20);
    if (!(callResult2 == 0)) {
        return HavokFileStreambufWriter_ctor(callResult2, arg2);
    }
    return callResult2;
}
}   // namespace f4m_140635ac0

// @f4 0x140635af0
// hknpModifier::postCompositeQueryAabb   hknpmodifier.h:226
namespace f4m_140635b00 {
// src: PC_PDB_2019 0x140635b00

class hknpSimulationThreadContext;
class hknpModifierSharedData;
struct hknpAabbQuery;
struct hknpShapeQueryInfo;

class hknpModifier
{
public:
    virtual int postCompositeQueryAabb(
        hknpSimulationThreadContext const& tl,
        hknpModifierSharedData const& sharedData,
        hknpAabbQuery const& aabbQuery,
        hknpShapeQueryInfo const& queryShapeInfo,
        hknpShapeQueryInfo const& targetShapeInfo,
        unsigned int* keys,
        int numKeys,
        int maxNumKeys);
};

int hknpModifier::postCompositeQueryAabb(
    hknpSimulationThreadContext const& tl,
    hknpModifierSharedData const& sharedData,
    hknpAabbQuery const& aabbQuery,
    hknpShapeQueryInfo const& queryShapeInfo,
    hknpShapeQueryInfo const& targetShapeInfo,
    unsigned int* keys,
    int numKeys,
    int maxNumKeys)
{
    return numKeys;
}
}   // namespace f4m_140635b00

// @f4 0x140635b00
// hknpModifier::postConstraintExport   hknpmodifier.h:217
namespace f4m_140635b10 {
class hknpSimulationThreadContext;
struct hknpSolverInfo;
struct hknpCdBodyBase;
struct hknpManifoldCollisionCache;
struct hknpStreamContactJacobian;

class hknpModifier
{
public:
    virtual void postContactJacobianReused(hknpSimulationThreadContext const& tl,
                                           hknpSolverInfo const& solverInfo,
                                           hknpCdBodyBase const& cdBodyA,
                                           hknpCdBodyBase const& cdBodyB,
                                           hknpManifoldCollisionCache* cache,
                                           hknpStreamContactJacobian* jac);
};

// src: PC_PDB_2019 0x140635b10
void hknpModifier::postContactJacobianReused(hknpSimulationThreadContext const& tl,
                                             hknpSolverInfo const& solverInfo,
                                             hknpCdBodyBase const& cdBodyA,
                                             hknpCdBodyBase const& cdBodyB,
                                             hknpManifoldCollisionCache* cache,
                                             hknpStreamContactJacobian* jac)
{
}
}   // namespace f4m_140635b10

// @f4 0x140635b10
// hknpModifier::postContactImpulseClipped   hknpmodifier.h:210
namespace f4m_140635b20 {
class hknpSimulationThreadContext;

class hknpModifier
{
public:
    struct ContactSolverCallbackInput;
    virtual void postContactImpulseClipped(hknpSimulationThreadContext const& tl,
                                           ContactSolverCallbackInput const& input,
                                           float const& sumContactImpulseUnclipped,
                                           float const& sumContactImpulseClipped);
};

// src: PC_PDB_2019 0x140635b20
void hknpModifier::postContactImpulseClipped(hknpSimulationThreadContext const& tl,
                                             ContactSolverCallbackInput const& input,
                                             float const& sumContactImpulseUnclipped,
                                             float const& sumContactImpulseClipped)
{
}
}   // namespace f4m_140635b20

// @f4 0x140635b20
// hknpModifier::postContactJacobianReused   hknpmodifier.h:191
namespace f4m_140635b30 {
class hknpSimulationThreadContext;
class hkVector4f;

class hknpModifier
{
public:
    struct ContactSolverCallbackInput;
    virtual void postContactSolve(hknpSimulationThreadContext const& tl,
                                  ContactSolverCallbackInput const& input,
                                  hkVector4f const& contactImpulses,
                                  float frictionFactor);
};

// src: PC_PDB_2019 0x140635b30
void hknpModifier::postContactSolve(hknpSimulationThreadContext const& tl,
                                    ContactSolverCallbackInput const& input,
                                    hkVector4f const& contactImpulses,
                                    float frictionFactor)
{
}
}   // namespace f4m_140635b30

// @f4 0x140635b30
// hknpModifier::postContactJacobianSetup   hknpmodifier.h:181
namespace f4m_140635b40 {
class hknpSimulationThreadContext;
struct hknpSolverInfo;
struct hknpCdBodyBase;
struct hknpManifoldCollisionCache;
struct hknpManifold;
struct hknpContactJacobian;

class hknpModifier
{
public:
    virtual void postContactJacobianSetup(hknpSimulationThreadContext const& tl,
                                          hknpSolverInfo const& solverInfo,
                                          hknpCdBodyBase const& cdBodyA,
                                          hknpCdBodyBase const& cdBodyB,
                                          hknpManifoldCollisionCache const* cache,
                                          hknpManifold const* manifold,
                                          hknpContactJacobian* jacobian,
                                          int mxJacIdx);
};

// src: PC_PDB_2019 0x140635b40
void hknpModifier::postContactJacobianSetup(hknpSimulationThreadContext const& tl,
                                            hknpSolverInfo const& solverInfo,
                                            hknpCdBodyBase const& cdBodyA,
                                            hknpCdBodyBase const& cdBodyB,
                                            hknpManifoldCollisionCache const* cache,
                                            hknpManifold const* manifold,
                                            hknpContactJacobian* jacobian,
                                            int mxJacIdx)
{
}
}   // namespace f4m_140635b40

// @f4 0x140635b40
// hknpModifier::postContactSolve   hknpmodifier.h:202
namespace f4m_140635b50 {
class HavokError {
public:
    virtual void programFlowMessage(char const* apWhat, int, char const* apDescription, char const* apFile, int aiLine);
};

// src: PC_PDB_2019 0x140635b50
void HavokError::programFlowMessage(char const* apWhat, int, char const* apDescription, char const* apFile, int aiLine) {}
}   // namespace f4m_140635b50

// @f4 0x140635b50
// HavokError::programFlowMessage   havokerror.h:234
namespace f4m_140635b60 {
// src: RTTI .?AVHavokError@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class HavokError {
public:
    virtual void HavokError_errorMessage();  // vtable slot 15
    virtual void HavokError_warningMessage();  // vtable slot 16
    virtual void HavokError_programFlowMessage();  // vtable slot 17
    virtual void HavokError_showString();  // vtable slot 18
};

// Does nothing in this class.
void HavokError::HavokError_programFlowMessage()
{
}
}   // namespace f4m_140635b60

// @f4 0x140635b60
// hkArray<HavokError::hkFileLine,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_140635b70 {
struct Entry
{
    uint8_t data[0x10];
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacity;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(void* source, Array* array, int entrySize);

void hkArray_pushBack(Array* array, const Entry* source)
{
    if (array->count == (array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(Entry));
    Entry* entry = array->entries + array->count;
    if (entry)
        *entry = *source;
    ++array->count;
}
}   // namespace f4m_140635b70

// @f4 0x140635bc0
// hkPointerMap<int,int,hkContainerHeapAllocator>::remove   hkpointermap.h:209
namespace f4m_140635bd0 {
void hkMapBase_remove(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned __int64 hkPointerMap_remove(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	hkMapBase_remove(auiArg0, auiArg1, (int)((unsigned int)auiArg2));
	return auiArg1;
}
}   // namespace f4m_140635bd0

// @f4 0x140635be0
// hkFileSystem::remove   hkfilesystem.h:142
namespace f4m_140635bf0 {
struct Obj_140635bf0
{
    int hkFileSystem_remove();
};

int Obj_140635bf0::hkFileSystem_remove()
{
    return 2;
}
}   // namespace f4m_140635bf0

// @f4 0x140635c40
// hkSingleton<hkError>::replaceInstance   hksingleton.h:34
namespace f4m_140635c50 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();

protected:
    virtual void deleteThisReferencedObject() const;

public:
    uint16_t GetMemorySize() const { return m_memSize; }

    void removeReference() const
    {
        if (GetMemorySize() != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                RefCountWord word;
                word.raw = static_cast<uint32_t>(oldValue);
                word.bits.count = word.bits.count - 1;
                newValue = static_cast<long>(word.raw);
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
            if (static_cast<uint16_t>(newValue) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    // Lower half: reference count; upper half: allocation size (0 for objects that are not heap allocated).
    union RefCountWord {
        uint32_t raw;
        struct {
            uint32_t count : 16;
            uint32_t size : 16;
        } bits;
    };

    union {
        mutable uint32_t m_memSizeAndRefCount;  // 08
        struct {
            uint16_t m_refCount;  // 08
            uint16_t m_memSize;   // 0A
        };
    };
};

class hkError : public hkReferencedObject {
};

// hkSingleton<hkError>::s_instance
extern hkError* hkSingleton_s_instance;

template <class T>
class hkSingleton {
public:
    static void replaceInstance(T* p);
};

// src: PC_PDB_2019 0x140635c50
template <>
void hkSingleton<hkError>::replaceInstance(hkError* p)
{
    if (hkSingleton_s_instance) {
        hkSingleton_s_instance->removeReference();
    }
    hkSingleton_s_instance = p;
}
}   // namespace f4m_140635c50

// @f4 0x140635ca0
// hkSingleton<hkFileSystem>::replaceInstance   hksingleton.h:34
namespace f4m_140635cb0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void v1();
    virtual void v2();
    virtual void deleteThisReferencedObject() const;   // 18
    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld - 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
            if (static_cast<uint16_t>(lNew) == 0)
                deleteThisReferencedObject();
        }
    }
    union {
        mutable volatile long m_refCountWord;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

template <class T>
class hkRefPtr {
public:
    ~hkRefPtr() {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* m_pntr;
};

class hkFileSystem : public hkReferencedObject {};
extern hkFileSystem* hkSingleton_s_instance_2;   // hkSingleton<hkFileSystem>::s_instance
template <class T>
class hkSingleton {
public:
    static void replaceInstance(T* t);
};

// src: PC_PDB_2019 0x140635cb0
template <>
void hkSingleton<hkFileSystem>::replaceInstance(hkFileSystem* t) {
    if (hkSingleton_s_instance_2)
        hkSingleton_s_instance_2->removeReference();
    hkSingleton_s_instance_2 = t;
}
}   // namespace f4m_140635cb0

// @f4 0x140635d10
// hkError::sectionBegin   hkerror.h:61
namespace f4m_140635d20 {
// src: PC_PDB_2019 (hkError), 16 bytes
class hkError {
public:
    virtual void sectionEnd();
};

// Nothing to close.
// src: PC_PDB_2019 0x140635d20
void hkError::sectionEnd()
{
}
}   // namespace f4m_140635d20

// @f4 0x140635d20
// hkError::sectionEnd   hkerror.h:64
namespace f4m_140635d30 {
// src: PC_PDB_2019 (hkError), 16 bytes
class hkError {
public:
    virtual void hkError_sectionEnd();
};

// Nothing to close.
// src: PC_PDB_2019 0x140635d30
void hkError::hkError_sectionEnd()
{
}
}   // namespace f4m_140635d30

// @f4 0x140635d30
// HavokError::setEnabled   havokerror.h:81
namespace f4m_140635d40 {
struct Object;
struct Local20;

struct Member20_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x20];
	Member20_Object k20;
};

struct Local20
{
	char pad00[0x8];
};

extern char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_remove(void*, void*, unsigned __int64);
void hkMapBase_insert(void*, void*, unsigned __int64, unsigned int);

void HavokError_setEnabled(Object* apThis, unsigned int auiArg1, unsigned char auiArg2)
{
	Local20 kLocal20;
	if ((unsigned char)auiArg2)
	{
	hkMapBase_remove(&apThis->k20, &kLocal20, (int)((unsigned int)auiArg1));
	return;
	}
	hkMapBase_insert(&apThis->k20, hkContainerHeapAllocator_s_alloc, (int)((unsigned int)auiArg1), 1);
}
}   // namespace f4m_140635d40

// @f4 0x140635d70
// hkError::setMinimumMessageLevel   hkerror.h:52
namespace f4m_140635d80 {
// src: PC_PDB_2019 (HavokError), 48 bytes
class HavokError {
public:
    virtual void warningMessage(const char* apWhat, int, const char* apDescription,
                                const char* apFile, int aiLine);
};

// Nothing to report through the error handler.
// src: PC_PDB_2019 0x140635d80
void HavokError::warningMessage(const char* apWhat, int, const char* apDescription,
                                const char* apFile, int aiLine)
{
}
}   // namespace f4m_140635d80

// @f4 0x140635d80
// HavokError::showString   havokerror.h:249
namespace f4m_140635d90 {
// src: RTTI .?AVHavokError@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class HavokError {
public:
    virtual void HavokError_errorMessage();  // vtable slot 15
    virtual void HavokError_warningMessage();  // vtable slot 16
    virtual void HavokError_programFlowMessage();  // vtable slot 17
    virtual void HavokError_showString();  // vtable slot 18
};

// Does nothing in this class.
void HavokError::HavokError_showString()
{
}
}   // namespace f4m_140635d90

// @f4 0x140635d90
// HavokError::warningMessage   havokerror.h:224
namespace f4m_140635da0 {
// src: RTTI .?AVHavokError@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class HavokError {
public:
    virtual void HavokError_errorMessage();  // vtable slot 15
    virtual void HavokError_warningMessage();  // vtable slot 16
    virtual void HavokError_programFlowMessage();  // vtable slot 17
    virtual void HavokError_showString();  // vtable slot 18
};

// Does nothing in this class.
void HavokError::HavokError_warningMessage()
{
}
}   // namespace f4m_140635da0

// @f4 0x1429d93e0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429d93f0 {
struct HandleTarget;

struct HandleEntry
{
    HandleTarget* target;
    uint32_t generation;
};

extern HandleEntry DAT_1438cd038[0x200000];
void destroy_HandleEntries();
int atexit_f(void (*cleanup)());

void init_HandleEntries()
{
    int remaining = 0x1fffff;
    HandleEntry* entry = DAT_1438cd038;
    do
    {
        entry->target = 0;
        ++entry;
    } while (--remaining >= 0);
    atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_1429d93f0

// @f4 0x1429d9410
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429d9420 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429d9420

// @f4 0x1429d9420
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429d9430 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429d9430

// @f4 0x1429d9430
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_1429d9440 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429d9440

// @f4 0x1429d9440
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429d9450 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429d9450

// @f4 0x1429d9450
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429d9460 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429d9460

// @f4 0x1429d9460
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429d9470 {
extern uint8_t destroy_MaxKeyValue_5;
void* atexit_f(void*);

void* init_MaxKeyValue_5(void) {
    return atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_1429d9470

// @f4 0x1429d9470
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429d9480 {
extern uint8_t destroy_MaxKeyValue_6;
void* atexit_f(void*);

void* init_MaxKeyValue_6(void) {
    return atexit_f(&destroy_MaxKeyValue_6);
}
}   // namespace f4m_1429d9480

// @f4 0x1429d9480
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429d9490 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429d9490

// @f4 0x1429d94a0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429d94b0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429d94b0

// @f4 0x1429d94c0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429d94d0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429d94d0

// @f4 0x1429d9530
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429d9540 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429d9540

// @f4 0x1429d9550
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_1429d9560 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_1429d9560

// @f4 0x1429d9570
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429d9580 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_1459db694;
extern float DAT_1459db698;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_1459db694 = fBS2HkScaleSC_f;
	DAT_1459db698 = fBS2HkScaleSC_f;
}
}   // namespace f4m_1429d9580

// @f4 0x1429d95a0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429d95b0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_1459db684;
extern float DAT_1459db688;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_1459db684 = fHk2BSScaleSC;
	DAT_1459db688 = fHk2BSScaleSC;
}
}   // namespace f4m_1429d95b0

// @f4 0x142b70240
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b70250 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142b70250() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142b70250

// @f4 0x142b702a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b702b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b702b0

// @f4 0x142b702b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142b702c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b702c0

// @f4 0x142b702c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b702d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142b702d0

// @f4 0x142b702d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142b702e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142b702e0

// @f4 0x142b702e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b702f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_11()
{
}
}   // namespace f4m_142b702f0

// @f4 0x142b702f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b70300 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_12()
{
}
}   // namespace f4m_142b70300

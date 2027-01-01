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

// @f4 0x1429d9410
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429d9420 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429d9420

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

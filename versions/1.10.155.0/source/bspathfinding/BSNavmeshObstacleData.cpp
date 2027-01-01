#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x1424fadf0
// BSNavmeshObstacleData::BSNavmeshObstacleData   bsnavmeshobstacledata.cpp:41
namespace f4m_1424fae00 {
// src: PC_PDB_2019 0x1424fae00
extern "C" {
    extern long NiRefObject_ms_uiObjects;
    void BSTArrayHeapAllocator_ctor(void*);
    void BSTArrayBase_ctor(void*);
}
class NiRefObject {
public:
    NiRefObject() throw() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    virtual void UnknownVirtual();
    volatile unsigned int m_uiRefCount;
};
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};
typedef BSTArray<void*, BSTArrayHeapAllocator> NavArray;

struct FieldsBase {
    void* pColObj;
    void* spCoverData;
    char pad20[0x110 - 0x20];
    unsigned __int64 iLastUpdateTime;
    unsigned int SourceFormID;
    float SourceScale;
    bool bActive;
    bool bExterior;
    bool bExternallyControlled;
    char pad123[5];
    void zeroInit() {
        pColObj = 0; spCoverData = 0; iLastUpdateTime = 0;
        SourceFormID = 0xffffffff; SourceScale = 1.0f;
        bActive = true; bExterior = true; bExternallyControlled = false;
    }
};
struct NavBase {
    NavArray arr;
    void* sp3DNode;
};
class BSNavmeshObstacleData : public NiRefObject, public FieldsBase, public NavBase {
public:
    BSNavmeshObstacleData(); // src: PC_PDB_2019 0x1424fae00
    virtual ~BSNavmeshObstacleData();
    virtual void UnknownVirtual();
};
BSNavmeshObstacleData::BSNavmeshObstacleData() {
    NavArray* nav = &arr;
    zeroInit();
    BSTArrayHeapAllocator_ctor(nav);
    BSTArrayBase_ctor((char*)nav + 0x10);
    sp3DNode = 0;
    (void)nav;
}
}   // namespace f4m_1424fae00

// @f4 0x1424fae90
// BSNavmeshObstacleData::~BSNavmeshObstacleData   bsnavmeshobstacledata.cpp:47
namespace f4m_1424faea0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object4* m10; // +0x10
    Object3* m18; // +0x18
    uint8_t pad20[0x108];
    void* m128; // +0x128
    uint8_t pad130[0x8];
    int m138; // +0x138
    uint8_t pad13c[0x4];
    Object2* m140; // +0x140
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int NiRefObject_ms_uiObjects;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_14302fc68[];
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

void* BSNavmeshObstacleData_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_14302fc68;
    if (apArg1->m140 != 0)
    {
        Object2* value = apArg1->m140;
        long count0 = _InterlockedDecrement((long*)&apArg1->m140->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    if (apArg1->m128 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m128);
        apArg1->m138 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m138);
    BSTArrayHeapAllocator_dtor(&apArg1->m128);
    if (apArg1->m18 != 0)
    {
        Object3* value6 = apArg1->m18;
        if (_InterlockedDecrement((long*)&apArg1->m18->m8) == 0)
        {
            value6->vf1();
        }
    }
    if (apArg1->m10 != 0)
    {
        Object4* value8 = apArg1->m10;
        if (_InterlockedDecrement((long*)&apArg1->m10->m8) == 0)
        {
            value8->vf1();
        }
    }
    apArg1->m0 = DAT_142c4cc38;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
    return DAT_142c4cc38;
}
}   // namespace f4m_1424faea0

// @f4 0x1424fb0d0
// BSNavmeshObstacleCoverData::BSNavmeshObstacleCoverData   bsnavmeshobstacledata.cpp:77
namespace f4m_1424fb0e0 {
extern long NiRefObject_ms_uiObjects;

void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();

class NiRefObject
{
public:
    NiRefObject()
    {
        m_uiRefCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }
    virtual ~NiRefObject();

    long m_uiRefCount;
};

struct BSNavmeshCoverEdge
{
    uint8_t data[8];
};

class CoverEdgeStorage
{
public:
    CoverEdgeStorage()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BSNavmeshObstacleCoverData : public NiRefObject
{
public:
    BSNavmeshObstacleCoverData();
    virtual ~BSNavmeshObstacleCoverData();

    CoverEdgeStorage CoverEdgeArray;
    unsigned int uiFlags;
};

// src: PC_PDB_2019 0x1424fb0e0
BSNavmeshObstacleCoverData::BSNavmeshObstacleCoverData() : uiFlags(0)
{
}
}   // namespace f4m_1424fb0e0

// @f4 0x1424fb1a0
// BSNavmeshObstacleCoverData::AddCoverEdge   bsnavmeshobstacledata.cpp:89
namespace f4m_1424fb1b0 {
// Records an entry of the given kind: marks the kind's bit in the mask (+0x28) and appends the 8-byte value to the
// entry array (+0x10). Real names unknown.

class EntryArray1424fb1b0 : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void push_back(void* const& value)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(void*));
        if (index != (uint32_t)-1)
            ::new ((void*)&((void**)data)[index]) (void*)(value);
    }
};

struct Recorder1424fb1b0
{
    void Record(uint32_t kind, void* const& value);

    char unk00[0x10];
    EntryArray1424fb1b0 entries;   // 10
    uint32_t kindMask;             // 28
};

void Recorder1424fb1b0::Record(uint32_t kind, void* const& value)
{
    kindMask |= 1 << kind;
    entries.push_back(value);
}
}   // namespace f4m_1424fb1b0

// @f4 0x1424fb220
// BSNavmeshObstacleCoverData::QCoverEdge   bsnavmeshobstacledata.cpp:98
namespace f4m_1424fb230 {
struct Object_1424fb230
{
    uint64_t* BSNavmeshObstacleCoverData_QCoverEdge(uint32_t index) const;

    uint8_t unk00[0x10];
    uint64_t* items; // 0x10
};

// The address of the item at the index.
uint64_t* Object_1424fb230::BSNavmeshObstacleCoverData_QCoverEdge(uint32_t index) const
{
    return &items[index];
}
}   // namespace f4m_1424fb230

// @f4 0x1424fb370
// BSNavmeshObstacleData::operator delete   bsnavmeshobstacledata.h:66
namespace f4m_1424fb380 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSNavmeshObstacleData_op_delete(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, true);
}
}   // namespace f4m_1424fb380

// @f4 0x1424fb3b0
// BSNavmeshObstacleCoverData::`scalar deleting destructor'
namespace f4m_1424fb3c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0x8];
    int m20; // +0x20
};


extern int DAT_1438cce00;
extern int NiRefObject_ms_uiObjects;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_14302fc80[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*, int);
void* BSTArrayHeapAllocator_dtor(void*);

void* BSNavmeshObstacleCoverData_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_14302fc80;
    if ((&apArg1->m10)[0] != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m10, apArg2);
        apArg1->m20 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m20);
    BSTArrayHeapAllocator_dtor(&apArg1->m10);
    apArg1->m0 = DAT_142c4cc38;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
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
}   // namespace f4m_1424fb3c0

// @f4 0x1424fb450
// BSNavmeshObstacleData::`scalar deleting destructor'
namespace f4m_1424fb460 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void BSNavmeshObstacleData_dtor(void*, int);

void* BSNavmeshObstacleData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSNavmeshObstacleData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_1424fb460

// @f4 0x142b3a5e0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b3a5f0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b3a5f0

// @f4 0x142b3a600
// `anonymous namespace'::`dynamic initializer for 'OBSTACLE_MIN_ANGLE_DELTA''   bsnavmeshobstacledata.cpp:29
namespace f4m_142b3a610 {
extern float DEG_1_f;
extern float DAT_142c4b1b8;
extern float OBSTACLE_MIN_ANGLE_DELTA_f;

void init_OBSTACLE_MIN_ANGLE_DELTA()
{
	OBSTACLE_MIN_ANGLE_DELTA_f = DAT_142c4b1b8 * DEG_1_f;
}
}   // namespace f4m_142b3a610

// @f4 0x142b3a620
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142b3a630 {
extern float DAT_142c48d60;
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

void bhkConvert_init_fBS2HkScaleSC()
{
	fBS2HkScaleSC_f = DAT_142c48d60 / fHk2BSScaleSC;
}
}   // namespace f4m_142b3a630

// @f4 0x142b3a640
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142b3a650 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_1465947f4;
extern float DAT_1465947f8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_1465947f4 = fBS2HkScaleSC_f;
	DAT_1465947f8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142b3a650

// @f4 0x142b3a670
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142b3a680 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_1465947e4;
extern float DAT_1465947e8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_1465947e4 = fHk2BSScaleSC;
	DAT_1465947e8 = fHk2BSScaleSC;
}
}   // namespace f4m_142b3a680

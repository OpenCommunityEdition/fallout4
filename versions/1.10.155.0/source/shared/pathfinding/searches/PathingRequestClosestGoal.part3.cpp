#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <cstdint>
#include <atomic>

// @f4 0x14078ef10
// PathingRequestClosestGoal::PathingRequestClosestGoal   pathingrequestclosestgoal.cpp:41
namespace f4m_14078ef20 {
class BSPathingLocation;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class BSPathingDebugInterface;

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetType() const;
    virtual void CopyTo(BSPathingRequest* request) const;
    virtual void Write(BSPathingStreamWrite& stream) const;
    virtual void Read(BSPathingStreamRead& stream);
    virtual void DebugDraw(BSPathingDebugInterface& debug) const;
    virtual void DebugInfo(BSPathingDebugInterface& debug) const;
    virtual bool UpdateRequest();

private:
    unsigned char requestState[0x138];
};

class PathingRequest : public BSPathingRequest {
public:
    PathingRequest();
    virtual ~PathingRequest();
    virtual unsigned int GetType() const;
    virtual void Write(BSPathingStreamWrite& stream) const;
    virtual void Read(BSPathingStreamRead& stream);
};

// The shared array declarations do not yet expose these constructors.
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);

template <class T, class Allocator> class BSTArray {
public:
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&arrayBase);
    }
    ~BSTArray();

private:
    Allocator allocator;
    BSTArrayBase arrayBase;
};

class PathingRequestClosestGoal : public PathingRequest {
public:
    PathingRequestClosestGoal();
    virtual ~PathingRequestClosestGoal();
    virtual unsigned int GetType() const;
    virtual void CopyTo(BSPathingRequest* request) const;
    virtual void Write(BSPathingStreamWrite& stream) const;
    virtual void Read(BSPathingStreamRead& stream);

private:
    BSTArray<BSPathingLocation, BSTArrayHeapAllocator> goals;
    unsigned int closestGoalIndex;
};

// src: PC_PDB_2019 0x14078ef20
PathingRequestClosestGoal::PathingRequestClosestGoal() : closestGoalIndex(-1) {}
}   // namespace f4m_14078ef20

// @f4 0x14078ef90
// PathingRequestClosestGoal::CopyTo   pathingrequestclosestgoal.cpp:48
namespace f4m_14078efa0 {
extern "C" void BSPathingRequest_CopyTo(void* self, void* other);
extern "C" void BSTArray_CopyTo(void* self, void* other);

extern "C" void PathingRequestClosestGoal_CopyTo(void* self, void* other)
{
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self);
    uint8_t* rdi = reinterpret_cast<uint8_t*>(other);
    BSPathingRequest_CopyTo(rbx, rdi);
    BSTArray_CopyTo(rbx + 0x140, rdi + 0x140);
    *reinterpret_cast<uint32_t*>(rdi + 0x158) = *reinterpret_cast<uint32_t*>(rbx + 0x158);
}
}   // namespace f4m_14078efa0

// @f4 0x14078efe0
// PathingRequestClosestGoal::GetType   pathingrequestclosestgoal.cpp:67
namespace f4m_14078eff0 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingRequestClosestGoal_GetType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestClosestGoal", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_14078eff0

// @f4 0x14078f020
// PathingRequestClosestGoal::GetClassType   pathingrequestclosestgoal.cpp:74
namespace f4m_14078f030 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingRequestClosestGoal_GetClassType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestClosestGoal", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_14078f030

// @f4 0x14078f060
// PathingRequestClosestGoal::Write   pathingrequestclosestgoal.cpp:85
namespace f4m_14078f070 {
struct Object_14078f070;
struct Object2_14078f070;

struct Object_14078f070
{
    uint8_t pad0[0x140];
    void* m140; // +0x140
    uint8_t pad148[0x8];
    int m150; // +0x150
    uint8_t pad154[0x4];
    int m158; // +0x158
};

struct Object2_14078f070
{
    virtual void unk0();
    virtual void unk8();
    virtual void unk10();
    virtual void unk18();
    virtual void* unk20(int);
};

void* PathingRequest_Write(void*, void*);
void* BSPathingLocation_Write(void*, void*);

void PathingRequestClosestGoal_Write(Object_14078f070* apArg1, Object2_14078f070* apArg2)
{
    PathingRequest_Write(apArg1, apArg2);
    int value2 = apArg1->m150;
    apArg2->unk20(apArg1->m150);
    unsigned __int64 value7 = value2;
    if (value2 != 0)
    {
        __int64 cur = 0;
        unsigned __int64 cur2 = (unsigned int)value2;
        do
        {
            BSPathingLocation_Write((uint8_t*)apArg1->m140 + cur, apArg2);
            cur = cur + 0x30;
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
        value7 = cur2;
    }
    apArg2->unk20(apArg1->m158);
}
}   // namespace f4m_14078f070

// @f4 0x14078f0f0
// PathingRequestClosestGoal::Read   pathingrequestclosestgoal.cpp:98
namespace f4m_14078f100 {
struct Object;
class Arg1;

struct Member140_Object
{
	char data[0x18];
};

struct Member158_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x140];
	Member140_Object k140;
	Member158_Object k158;
};

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4(void*);
};

void PathingRequest_Read();
void BSPathingStream_Trait_Read(Arg1*, void*);

void PathingRequestClosestGoal_Read(Object* apThis, Arg1* apArg1)
{
	PathingRequest_Read();
	BSPathingStream_Trait_Read(apArg1, &apThis->k140);
	apArg1->V4(&apThis->k158);
}
}   // namespace f4m_14078f100

// @f4 0x14078f7f0
// BSTArray<BSPathingLocation,BSScrapArrayAllocator>::CopyTo<BSPathingLocation,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_14078f800 {
class BSPathingLocation
{
public:
    BSPathingLocation& operator=(const BSPathingLocation& arOther);
    uint8_t reserved[0x30];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x14078f800
template <>
template <>
bool BSTArray<BSPathingLocation, BSScrapArrayAllocator>::CopyTo<BSPathingLocation, BSTArrayHeapAllocator>(BSTArray<BSPathingLocation, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size) {
        uint32_t uiIndex = 0;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
            arDestArray[uiIndex++] = *it;
        arDestArray.SetSize(size);
        bResult = true;
    } else {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size ||
            arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BSPathingLocation))) {
            const uint32_t uiDestSize = arDestArray.size;
            uint32_t uiIndex = 0;
            for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it) {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = *it;
                else
                    arDestArray.Add(*it);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_14078f800

// @f4 0x14078f930
// BSTArray<BSPathingLocation,BSTArrayHeapAllocator>::CopyTo<BSPathingLocation,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_14078f940 {
class BSPathingLocation
{
public:
    BSPathingLocation& operator=(const BSPathingLocation& arOther);
    uint8_t reserved[0x30];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x14078f940
template <>
template <>
bool BSTArray<BSPathingLocation, BSTArrayHeapAllocator>::CopyTo<BSPathingLocation, BSTArrayHeapAllocator>(BSTArray<BSPathingLocation, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size) {
        uint32_t uiIndex = 0;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
            arDestArray[uiIndex++] = *it;
        arDestArray.SetSize(size);
        bResult = true;
    } else {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size ||
            arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BSPathingLocation))) {
            const uint32_t uiDestSize = arDestArray.size;
            uint32_t uiIndex = 0;
            for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it) {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = *it;
                else
                    arDestArray.Add(*it);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_14078f940

// @f4 0x14078fb70
// AutoRegisterPathBuilderFactory<PathingRequestClosestGoal,PathingRequestClosestGoal::PathBuilder>::AutoRegisterPathBuilderFactory<PathingRequestClosestGoal,PathingRequestClosestGoal::PathBuilder>   bspathfind.h:553
namespace f4m_14078fb80 {
class PathingRequestClosestGoal
{
public:
    struct PathBuilder;
};

char* BSTSingletonImplicit_QInstance_2();
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void BSTScatterTableBase_Rehash(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<PathingRequestClosestGoal, PathingRequestClosestGoal::PathBuilder>)
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(unsigned int typeId);
    virtual ~AutoRegisterPathBuilderFactory();
    virtual void* CreateBuilder();
};

// Registers the factory under its type id, growing the registry until the
// insert succeeds.
template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(unsigned int typeId)
{
    const unsigned int key = typeId;
    void* factory = this;
    char* registry = BSTSingletonImplicit_QInstance_2() + 8;
    unsigned int hashOut;
    BSCRC32_GenerateCRC_2(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        BSTScatterTableBase_Rehash(registry);
    }
}

template AutoRegisterPathBuilderFactory<PathingRequestClosestGoal, PathingRequestClosestGoal::PathBuilder>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace f4m_14078fb80

// @f4 0x14078fff0
// BSScrapArray<BSPathingSolution>::~BSScrapArray<BSPathingSolution>
namespace f4m_140790000 {
extern void BSPathingSolution_dtor(void* elem);
extern void BSScrapArrayAllocator_Deallocate(void* self);
extern void BSTArrayBase_dtor(void* base);

void BSScrapArray_dtor(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* data = *reinterpret_cast<uint8_t**>(base + 0x8);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(base + 0x18);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSPathingSolution_dtor(data);
                data += 0xb0;
                --n;
            } while (n != 0);
        }
        BSScrapArrayAllocator_Deallocate(self);
        *reinterpret_cast<uint32_t*>(base + 0x18) = 0;
    }
    BSTArrayBase_dtor(base + 0x18);
}
}   // namespace f4m_140790000

// @f4 0x140790160
// PathingRequestClosestGoal::~PathingRequestClosestGoal
namespace f4m_140790170 {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct Element {
    void BSPathingLocation_dtor();
    uint8_t unk00[0x30];
};

template <class T>
struct Array : BSTArrayHeapAllocator, BSTArrayBase {
    __forceinline void Destroy() {
        T* items = static_cast<T*>(data);
        if (items) {
            uint32_t count = size;
            if (count) {
                T* cur = items;
                size_t remaining = count;
                do {
                    cur->BSPathingLocation_dtor();
                    ++cur;
                } while (--remaining);
            }
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct Owner;
void PathingRequest_dtor(Owner* owner);

struct Owner {
    void PathingRequestClosestGoal_dtor();

    uint8_t unk000[0x140];
    Array<Element> elements;
};

// Destroys the element array, then the base part.
void Owner::PathingRequestClosestGoal_dtor() {
    elements.Destroy();
    PathingRequest_dtor(this);
}
}   // namespace f4m_140790170

// @f4 0x1407902f0
// AutoRegisterPathBuilderFactory<PathingRequestClosestGoal,PathingRequestClosestGoal::PathBuilder>::`scalar deleting destructor'
namespace f4m_140790300 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d00;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PathBuilderFactory {
    void* vtable;
};

// Stores the factory base vtable, then frees the object when the low flag bit is set.
void* AutoRegisterPathBuilderFactory_scalar_deleting_destructor(PathBuilderFactory* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d00;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140790300

// @f4 0x1407903e0
// PathingRequestClosestGoal::`scalar deleting destructor'
namespace f4m_1407903f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void PathingRequestClosestGoal_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PathingRequestClosestGoal_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    PathingRequestClosestGoal_dtor(apArg1, apArg2);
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
}   // namespace f4m_1407903f0

// @f4 0x140790510
// AutoRegisterPathBuilderFactory<PathingRequestClosestGoal,PathingRequestClosestGoal::PathBuilder>::BuildPath   bspathfind.h:563
namespace f4m_140790520 {
typedef uint64_t vfunc_t(...);

class MemoryManager;
namespace BSCRC32 {
enum ForceCaseMode {};
}
namespace BSCRC32 { unsigned int GenerateCRC(unsigned int &, char const *__restrict, BSCRC32::ForceCaseMode, unsigned int); }
bool AutoRegisterPathBuilderFactory_BuildPath(uint8_t *self,int64_t *a1, uint8_t *a3);
class MemoryManager {
    friend bool AutoRegisterPathBuilderFactory_BuildPath(uint8_t *self,int64_t *a1, uint8_t *a3);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern uint32_t icrc;
bool PathingRequestClosestGoal_PathBuilder_BuildPath(uint8_t *, uint8_t *, uint8_t *);

void BSPathingSolution_dtor(uint8_t *);

bool AutoRegisterPathBuilderFactory_BuildPath(uint8_t *self,int64_t *a1, uint8_t *a3)
{
    int *v1;
    int64_t *v2;
    uint64_t *v3;
    uint8_t *this_00;
    int v4;
    bool v5;
    int v6;
    uint64_t *home_10;

    v2 = (int64_t *)*a1;
    if (v2 != (int64_t *)0x0) {
        if (icrc == 0) {
            BSCRC32::GenerateCRC(*(unsigned int *)((uint32_t *)&icrc), (char const *__restrict)("PathingRequestClosestGoal"), (BSCRC32::ForceCaseMode)(0), 0);
        }
        v4 = icrc;
        v6 = (int)((*(vfunc_t *)(*(vfunc_t **)(*v2 + 8)))(v2));
        if (v6 == v4) {
            v3 = (uint64_t *)*a1;
            home_10 = v3;
            if (v3 != (uint64_t *)0x0) {
                _InterlockedIncrement((long *)&*(int *)(v3 + 1));
            }
            v5 = PathingRequestClosestGoal_PathBuilder_BuildPath((uint8_t *)(self + 8), (uint8_t *)&home_10,a3);
            if (v3 != (uint64_t *)0x0) {
                v1 = (int *)(v3 + 1);
                if (_InterlockedDecrement((long *)&*v1) == 0) {
                    (*(vfunc_t *)(*(vfunc_t **)*v3))(v3,1);
                }
            }
            goto LAB_1407905c2;
        }
    }
    v5 = false;
LAB_1407905c2:
    this_00 = *(uint8_t **)a3;
    if (this_00 != (uint8_t *)0x0) {
        if (_InterlockedDecrement((long *)&*(int *)this_00) == 0) {
            BSPathingSolution_dtor(this_00);
            if (DAT_1438cce00 != 2) {
                MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(this_00), false);
        }
    }
    return v5;
}
}   // namespace f4m_140790520

// @f4 0x142a65ed0
// `anonymous namespace'::`dynamic initializer for 'autoRegisterPathBuilderClosestGoal''   pathingrequestclosestgoal.cpp:33
namespace f4m_142a65ee0 {
extern int icrc;
extern unsigned char DAT_145a074e8[];
void AutoRegisterPathBuilderFactory_ctor(void*, int);
void BSCRC32_GenerateCRC(void*, const char*, int, int);
void atexit_f(void (*)());
void destroy_autoRegisterPathBuilderClosestGoal();

void init_autoRegisterPathBuilderClosestGoal()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestClosestGoal", 0, 0);
    }
    AutoRegisterPathBuilderFactory_ctor(DAT_145a074e8, icrc);
    atexit_f(destroy_autoRegisterPathBuilderClosestGoal);
}
}   // namespace f4m_142a65ee0

// @f4 0x142a65f20
// `anonymous namespace'::`dynamic initializer for 'autoRegisterPathingRequestClosestGoal''   pathingrequestclosestgoal.cpp:30
namespace f4m_142a65f30 {
extern int icrc;
extern unsigned char DAT_145a074e0[];
void AutoRegisterSmartPtrDerivedPathingType_ctor(void*, int);
void BSCRC32_GenerateCRC(void*, const char*, int, int);
void atexit_f(void (*)());
void destroy_autoRegisterPathingRequestClosestGoal();

void init_autoRegisterPathingRequestClosestGoal()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestClosestGoal", 0, 0);
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor(DAT_145a074e0, icrc);
    atexit_f(destroy_autoRegisterPathingRequestClosestGoal);
}
}   // namespace f4m_142a65f30

// @f4 0x142a65f70
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a65f80 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a65f80

// @f4 0x142a65f90
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a65fa0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a65fa0

// @f4 0x142a65fb0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a65fc0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a65fc0

// @f4 0x142bbe340
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterPathBuilderClosestGoal''
namespace f4m_142bbe350 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d00;
extern void* DAT_145a074e8;

void destroy_autoRegisterPathBuilderClosestGoal()
{
    DAT_145a074e8 = &DAT_142c69d00;
}
}   // namespace f4m_142bbe350

// @f4 0x142bbe350
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterPathingRequestClosestGoal''
namespace f4m_142bbe360 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145a074e0;

void destroy_autoRegisterPathingRequestClosestGoal()
{
    DAT_145a074e0 = &DAT_142c69d18;
}
}   // namespace f4m_142bbe360

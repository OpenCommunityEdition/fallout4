#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <new>
#include "BSSpinLock.h"
#include <cstdint>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <stdint.h>
#include <intrin.h>

// @f4 0x1407d3140
// BGSWaterAudio::BGSWaterAudio   bgswateraudio.cpp:115
namespace f4m_1407d3150 {
struct TerrainManager;

// The allocator that keeps a bounded array's first elements inside itself.  src: RTTI
template <unsigned int InlineBytes>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndStorage;
};

typedef BSTSmallArrayHeapAllocator<108> EntryStorage;
typedef BSTArrayAllocatorFunctor<EntryStorage> EntryAllocator;

extern __declspec(thread) int32_t etMemContextS;
extern TerrainManager* DAT_145a57a20;
extern EntryStorage DAT_143749fe0;
extern uint32_t DAT_14374a058;
extern uint32_t DAT_143749f88;
extern uint32_t DAT_143749fa0;
extern bool DAT_145a579f0;

bool BSTArrayBase_SetAllocSize(uint32_t* count, EntryAllocator* allocator, uint32_t capacity,
                   uint32_t minimumCapacity, uint32_t elementSize);

// Puts the per-thread allocation context back when the block ends.
struct AllocationContextScope {
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

// Opens the terrain entry table for a new manager and reports whether it was rebuilt.
TerrainManager* BGSWaterAudio_ctor(TerrainManager* manager)
{
    DAT_145a57a20 = manager;
    AllocationContextScope scope;
    scope.Enter(0x2f);

    EntryAllocator allocator(&DAT_143749fe0);
    BSTArrayBase_SetAllocSize(&DAT_14374a058, &allocator, DAT_143749fe0.capacityAndStorage & 0x7fffffffu,
                  DAT_143749f88 + 1, 12);

    if (DAT_143749f88 > 0)
    {
        DAT_145a579f0 = true;
        if (DAT_143749fa0 > 0)
        {
            scope.Leave();
            return manager;
        }
    }
    DAT_145a579f0 = false;
    scope.Leave();
    return manager;
}
}   // namespace f4m_1407d3150

// @f4 0x1407d3ee0
// BGSWaterAudio::IsSoundNode   bgswateraudio.cpp:143
namespace f4m_1407d3ef0 {
extern "C" void* SoundNodeNameC_f;

struct TargetStruct
{
    uint8_t unk00[0x10];
    void* unk10;
    uint8_t unk18[0x132 - 0x18];
    uint16_t unk132;
};

extern "C" bool BGSWaterAudio_IsSoundNode(void* unused, TargetStruct* self)
{
    if (self != nullptr)
    {
        if (self->unk10 == SoundNodeNameC_f)
        {
            if (self->unk132 > 0)
            {
                return true;
            }
        }
    }

    return false;
}
}   // namespace f4m_1407d3ef0

// @f4 0x1407d4470
// BSTArray<NiPoint3,BSTSmallArrayHeapAllocator<108> >::ConditionalRemove<<lambda_65388e111fa30917d77350efad2a1403> >   bstarray.h:614
namespace f4m_1407d4480 {
struct SamplePoint {
    float x, y, z;
    float squaredDistance(const SamplePoint& other) const {
        float dx = x - other.x;
        float dy = y - other.y;
        float dz = z - other.z;
        return dx * dx + dy * dy + dz * dz;
    }
    void add(const SamplePoint& other) {
        x += other.x;
        y += other.y;
        z += other.z;
    }
};

struct SampleArray;
struct SampleIterator {
    SampleIterator(SampleArray& points, bool atEnd);
    SamplePoint* point;
    SampleIterator(const SampleIterator& other) : point(other.point) {}
    ~SampleIterator() {}
    bool operator!=(const SampleIterator& other) const { return point != other.point; }
};

struct SampleArray {
    unsigned capacity : 31;
    unsigned local : 1;
    union { SamplePoint* heap; SamplePoint stored[9]; };
    BSTArrayBase count;
    SamplePoint* data() { return local ? stored : heap; }
    SampleIterator BSTArray_RemoveFast(SampleIterator);  // Erase by moving the last point into the gap.
};

inline SampleIterator::SampleIterator(SampleArray& points, bool atEnd) {
    point = points.count.size == 0 ? 0 : points.data() + (atEnd ? points.count.size : 0);
}

enum VisitAction { Stop, Continue };

struct SampleStats {
    const SamplePoint& origin;
    float& maxDistance;
    SamplePoint*& farthest;
    SamplePoint& sum;
    const float& cutoff;
    VisitAction operator()(SamplePoint& point, bool& remove) const {
        const float distance = origin.squaredDistance(point);
        if (distance > maxDistance) {
            maxDistance = distance;
            farthest = &point;
        }
        sum.add(point);
        remove = distance > cutoff;
        return Continue;
    }
};

void BSTArray_ConditionalRemove(SampleArray& points, SampleStats& visitor, bool unordered) {
    VisitAction action = Continue;
    SampleIterator it(points, false);
    while (it != SampleIterator(points, true) && action == Continue) {
        bool remove;
        action = visitor(*it.point, remove);
        if (remove) {
            if (unordered) {
                it = points.BSTArray_RemoveFast(it);
            } else {
                unsigned index = static_cast<unsigned>(it.point - (points.local ? points.stored : points.heap));
                if (points.count.size == 1) {
                    if ((points.local ? points.stored : points.heap)) points.count.size = 0;
                } else {
                    unsigned remaining = points.count.size - index - 1;
                    points.count.MoveItems((points.local ? points.stored : points.heap), index, index + 1, remaining, sizeof(SamplePoint));
                    --points.count.size;
                }
                it.point = !points.count.size ? 0 : (points.local ? points.stored : points.heap) + index;
            }
        } else {
            ++it.point;
        }
    }
}
}   // namespace f4m_1407d4480

// @f4 0x1407d4a40
// BSTArray<BSSoundHandle,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::SoundIDReleaseFunc>   bstarray.h:676
namespace f4m_1407d4a50 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace BSContainer
{
    enum ForEachResult
    {
        kContinue = 1
    };
}

class BSSoundHandle
{
public:
    bool Release(bool release);

    uint8_t unknown000[0x8];
};

struct SoundIDReleaseFunc
{
};

extern "C" void BSSoundHandle_Stop(BSSoundHandle* handle);

class BSTArray
{
public:
    BSContainer::ForEachResult BSTArray_ForEach(SoundIDReleaseFunc& functor);

    BSSoundHandle* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

BSContainer::ForEachResult BSTArray::BSTArray_ForEach(SoundIDReleaseFunc& functor)
{
    BSSoundHandle* current = count == 0 ? 0 : entries;
    BSSoundHandle* end = count == 0 ? 0 : entries + count;
    for (; current != end; ++current)
    {
        BSSoundHandle_Stop(current);
        current->Release(true);
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1407d4a50

// @f4 0x1407d4aa0
// TESDataHandler::ForEachFormOfType<`anonymous namespace'::UnderwaterCategoryManipulator>   tesdatahandler.h:384
namespace f4m_1407d4ab0 {
enum ENUM_FORM_ID : int;

class TESFile;
struct TESFileContainer
{
    TESFile** files;
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }

    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    uint8_t uiUnknown1F;   // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
};

class BSISoundCategory
{
public:
    virtual ~BSISoundCategory();
};

class BGSSoundCategory : public TESForm, public BSISoundCategory
{
public:
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint64_t uiUnknown50;  // meaning unknown
    uint64_t uiUnknown58;  // meaning unknown
    uint8_t ucCategoryFlags;
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
};

class BSSoundCategoryHandle
{
public:
    BSSoundCategoryHandle(BSISoundCategory* apCategory);
    void Mute(bool abMute, unsigned short ausFadeTime);
    void Unmute(bool abUnmute, unsigned short ausFadeTime);

    uint64_t uiHandle;
};

namespace {
struct UnderwaterCategoryManipulator
{
    void operator()(TESForm* apForm)
    {
        BGSSoundCategory* pCategory = static_cast<BGSSoundCategory*>(apForm);
        if (pCategory && !pCategory->IsDeleted() && (pCategory->ucCategoryFlags & 1))
        {
            BSSoundCategoryHandle kHandle(pCategory);
            if (bMute)
                kHandle.Mute(true, 100);
            else
                kHandle.Unmute(true, 100);
        }
    }

    bool bMute;
};
}

class TESDataHandler
{
public:
    template <class Functor>
    void ForEachFormOfType(ENUM_FORM_ID aeType, Functor& arFunc);

    uint64_t uiUnknown00;  // meaning unknown
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint64_t uiUnknown50;  // meaning unknown
    uint64_t uiUnknown58;  // meaning unknown
    void* pObjectList;
    BSTArray<TESForm*> pFormArrayA[159];
};

// src: PC_PDB_2019 0x1407d4ab0
template <class Functor>
void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID aeType, Functor& arFunc)
{
    BSTArray<TESForm*>& forms = pFormArrayA[aeType];
    BSTArray<TESForm*>::iterator it = forms.begin();
    BSTArray<TESForm*>::iterator end = forms.end();
    for (; it != end; ++it)
        arFunc(*it);
}

template void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID, UnderwaterCategoryManipulator&);
}   // namespace f4m_1407d4ab0

// @f4 0x1407d54d0
// `anonymous namespace'::SoundIDReleaseFunc::operator()   bgswateraudio.cpp:81
namespace f4m_1407d54e0 {
struct SignalHandle
{
    uint32_t id;
    uint32_t state;
};
struct SignalList;
struct SignalCount;
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

bool BSSoundHandle_Stop(SignalHandle* signal) throw();
void BSSoundHandle_Release(SignalHandle* signal, bool release) throw();
void BSTArrayHeapAllocator_Deallocate(SignalList* signals) throw();
void BSTArrayBase_dtor(SignalCount* count) throw();
void BSTArrayHeapAllocator_dtor(SignalList* signals) throw();
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct SignalCount
{
    uint32_t value;
    __forceinline ~SignalCount() throw() { BSTArrayBase_dtor(this); }
};

struct SignalAllocator
{
    SignalHandle* entries;
    uint32_t capacity;
    uint32_t allocationFlags;

    __forceinline ~SignalAllocator() throw()
    {
        BSTArrayHeapAllocator_dtor(reinterpret_cast<SignalList*>(this));
    }
};

struct SignalList : SignalAllocator
{
    SignalCount count;

    SignalHandle* Begin() const { return count.value == 0 ? 0 : entries; }
    SignalHandle* End() const { return count.value == 0 ? 0 : entries + count.value; }

    __forceinline ~SignalList() throw()
    {
        SignalHandle* current = Begin();
        SignalHandle* end = End();
        while (current != end)
        {
            BSSoundHandle_Stop(current);
            BSSoundHandle_Release(current, true);
            ++current;
        }
        if (entries)
        {
            BSTArrayHeapAllocator_Deallocate(this);
            count.value = 0;
        }
    }
};

struct Callback;
struct CallbackData;

void SoundIDReleaseFunc_op_call(Callback*, CallbackData*, SignalList* signals)
{
    if (signals)
    {
        signals->SignalList::~SignalList();
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, signals, false);
    }
}
}   // namespace f4m_1407d54e0

// @f4 0x1407d55a0
// `anonymous namespace'::UnderwaterCategoryManipulator::operator()   bgswateraudio.cpp:375
namespace f4m_1407d55b0 {
struct Arg1;
struct Local10;
struct Object;

struct Member30_Arg1
{
	char data[0x30];
};

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0x1c];
	Member30_Arg1 k30;
	unsigned char u60;
};

struct Local10
{
	char pad00[0x8];
};

struct Object
{
	unsigned char u0;
};

void BSSoundCategoryHandle_ctor(void*, void*);
void BSSoundCategoryHandle_Mute(void*, unsigned char, unsigned int);
void BSSoundCategoryHandle_Unmute(void*, unsigned char, unsigned int);

unsigned int UnderwaterCategoryManipulator_op_call(Object* apThis, Arg1* apArg1)
{
	Local10 kLocal10;
	if (apArg1)
	{
	if (!((unsigned char)(apArg1->u10 >> 5) & 1))
	{
	if ((apArg1->u60 & 1))
	{
	BSSoundCategoryHandle_ctor(&kLocal10, &apArg1->k30);
	if (apThis->u0)
	{
	BSSoundCategoryHandle_Mute(&kLocal10, 1, 0x64);
	return 1;
	}
	BSSoundCategoryHandle_Unmute(&kLocal10, 1, 0x64);
	}
	}
	}
	return 1;
}
}   // namespace f4m_1407d55b0

// @f4 0x1407d5600
// BSTArray<BSSoundHandle,BSTArrayHeapAllocator>::`scalar deleting destructor'
namespace f4m_1407d5610 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_scalar_deleting_destructor(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1407d5610

// @f4 0x142a67ef0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a67f00 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a67f00

// @f4 0x142a67f20
// `anonymous namespace'::`dynamic initializer for 'LastPosition''   bgswateraudio.cpp:59
namespace f4m_142a67f30 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DAT_145a57a00;
extern float DAT_145a57a04;
extern float DAT_145a57a08;

void init_LastPosition()
{
    DAT_145a57a00 = NiPoint3_ZERO;
    DAT_145a57a04 = DAT_145c08da4;
    DAT_145a57a08 = DAT_145c08da8;
}
}   // namespace f4m_142a67f30

// @f4 0x142a67f60
// `anonymous namespace'::`dynamic initializer for 'PlacedWaterEmittersA''   bgswateraudio.cpp:72
namespace f4m_142a67f70 {
extern uint8_t destroy_PlacedWaterEmittersA;
void* atexit_f(void*);

void* init_PlacedWaterEmittersA(void) {
    return atexit_f(&destroy_PlacedWaterEmittersA);
}
}   // namespace f4m_142a67f70

// @f4 0x142bbf300
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bbf310 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142bbf310

// @f4 0x142bbf310
// `anonymous namespace'::`dynamic atexit destructor for 'PlacedWaterEmittersA''
namespace f4m_142bbf320 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14374a068;
void BSTScatterTableBase_dtor(void *object);

void destroy_PlacedWaterEmittersA_2() { BSTScatterTableBase_dtor(&DAT_14374a068); }
}   // namespace f4m_142bbf320

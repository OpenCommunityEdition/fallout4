#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include <type_traits>
#include <stdint.h>
#include <stdlib.h>

// @f4 0x1401e4aa0
// BSSplatterExtraData::InitSDM   screensplatter.cpp:47
namespace f4m_1401e4ab0 {
// The engine's fixed string.  src: RTTI (BSFixedString)
class BSFixedString {
public:
    BSFixedString(const char* pString);
    ~BSFixedString();
    void* m_pData;   // +0x00
};

// The global fixed string.  src: data in the executable
extern "C" BSFixedString BSSplatterExtraData_sTag;

// The new string contents.  src: data in the executable
extern "C" char DAT_142c60f48[];

// Swaps the two fixed strings.  src: traced callee
extern "C" void BSFixedString_op_assign(BSFixedString* pFirst, BSFixedString* pSecond);

// Replaces the global fixed string with a new one.  src: reasoned name
//
// Taking the address of the temporary uses the constructor's return value
// (`mov rdx,rax`), which is what the game does.
void BSSplatterExtraData_InitSDM()
{
    BSFixedString_op_assign(&BSSplatterExtraData_sTag, &BSFixedString(DAT_142c60f48));
}
}   // namespace f4m_1401e4ab0

// @f4 0x1401e4ed0
// ScreenSplatter::Clear   screensplatter.cpp:302
namespace f4m_1401e4ee0 {
extern int ScreenSplatter_uiCount;
extern unsigned char ScreenSplatter_bEnabled;
extern void* ScreenSplatter_spRoot;
void NiNode_DetachAllChildren(void*);

void ScreenSplatter_Clear()
{
    if (ScreenSplatter_bEnabled != 0)
    {
        NiNode_DetachAllChildren(ScreenSplatter_spRoot);
        ScreenSplatter_uiCount = 0;
    }
}
}   // namespace f4m_1401e4ee0

// @f4 0x1401e51b0
// ScreenSplatter::Shutdown   screensplatter.cpp:280
namespace f4m_1401e51c0 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};

struct NiNode : NiRefObject {
    void DetachAllChildren();
};

class ScreenSplatterTextureManager {
public:
    void ReleaseAll();
};
template <class T> struct BSTSingletonImplicit { static T& QInstance(); };

extern bool ScreenSplatter_bEnabled;
extern NiNode* ScreenSplatter_spRoot;
extern NiRefObject* ScreenSplatter_spCamera;
extern NiRefObject* ScreenSplatter_spTextures[3];

struct ScreenSplatter { static void Shutdown(); };

// src: PC_PDB_2019 0x1401e51c0
void ScreenSplatter::Shutdown()
{
    BSTSingletonImplicit<ScreenSplatterTextureManager>::QInstance().ReleaseAll();
    if (ScreenSplatter_bEnabled) {
        ScreenSplatter_spRoot->DetachAllChildren();
        NiNode* node = ScreenSplatter_spRoot;
        if (node) {
            ScreenSplatter_spRoot = 0;
            if (AtomicDecrement(&node->refCount) == 0)
                node->DeleteThis();
        }
        NiRefObject* obj = ScreenSplatter_spCamera;
        if (obj) {
            ScreenSplatter_spCamera = 0;
            if (AtomicDecrement(&obj->refCount) == 0)
                obj->DeleteThis();
        }
    }
    ScreenSplatter_bEnabled = false;
    for (int i = 0; i < 3; i++) {
        NiRefObject* obj = ScreenSplatter_spTextures[i];
        if (obj) {
            ScreenSplatter_spTextures[i] = 0;
            if (AtomicDecrement(&obj->refCount) == 0)
                obj->DeleteThis();
        }
    }
}
}   // namespace f4m_1401e51c0

// @f4 0x1401e6160
// BSTArray<unsigned short,BSTArrayHeapAllocator>::BSTArray<unsigned short,BSTArrayHeapAllocator>   bstarray.inl:72
namespace f4m_1401e6170 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);  // BSTArrayBase constructor
bool BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_capacity, uint32_t a_itemSize);  // initial reserve

struct ShortArray
{
	ShortArray* BSTArray_ctor(uint32_t a_capacity, uint32_t a_size);

	BSTArrayHeapAllocator allocator;  // 00
	BSTArrayBase          base;       // 10
};

ShortArray* ShortArray::BSTArray_ctor(uint32_t a_capacity, uint32_t a_size)
{
	BSTArrayHeapAllocator_ctor(&allocator);
	BSTArrayBase_ctor(&base);
	base.size = 0;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
	if (BSTArrayBase_InitialReserve(&base, functor, a_capacity > a_size ? a_capacity : a_size, sizeof(uint16_t)) && a_size)
		base.size = a_size;
	return this;
}
}   // namespace f4m_1401e6170

// @f4 0x1401e6240
// BSSplatterExtraData::BSSplatterExtraData   screensplatter.h:56
namespace f4m_1401e6250 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
};

extern char BSSplatterExtraData_sTag[];
extern void* DAT_142c60da8[];
void NiExtraData_ctor(Object*, void*);

Object* BSSplatterExtraData_ctor(Object* apThis, Arg1* apArg1)
{
	NiExtraData_ctor(apThis, BSSplatterExtraData_sTag);
	apThis->pVtable = DAT_142c60da8;
	apThis->u18 = apArg1->u0;
	apThis->u1c = apArg1->u4;
	apThis->u20 = apArg1->u8;
	apThis->u24 = apArg1->uc;
	return apThis;
}
}   // namespace f4m_1401e6250

// @f4 0x1401e6290
// ScreenSplatterTextureManager::ScreenSplatterTextureManager   screensplatter.cpp:91
namespace f4m_1401e62a0 {
namespace BSResource
{
struct EntryBase;

// src: PC_PDB_2019 0x141b6e100
struct EntryDBBaseUtil
{
    static bool ReleaseEntryAction(EntryBase* entry);
};
}

// src: reasoned name for a deferred release queue with three machine words of state.
struct TextureReleaseQueue
{
    std::aligned_storage<24, 8>::type queueState;
};

extern "C" void BSResource_EntryQueue_Push(TextureReleaseQueue* queue, BSResource::EntryBase* entry);

// src: reasoned names for the texture database state and its deferred release ring.
struct TextureEntryDB
{
    std::aligned_storage<0x22700, 8>::type cacheAndLoadState;
    TextureReleaseQueue releaseQueues[64];
    volatile unsigned int releaseQueueIndex;

    void Release(BSResource::EntryBase* entry)
    {
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(entry))
        {
            const unsigned int previousIndex = releaseQueueIndex + 63u;
            BSResource_EntryQueue_Push(&releaseQueues[static_cast<size_t>(previousIndex) & 63u], entry);
        }
    }
};

extern "C" TextureEntryDB* DAT_1458d0800;

// src: the resource handle type recorded for Handles in the constructor's class layout.
class TextureHandle
{
public:
    TextureHandle() : entry(nullptr) {}

    TextureHandle& operator=(BSResource::EntryBase* replacement)
    {
        if (entry != replacement)
        {
            BSResource::EntryBase* previous = entry;
            entry = replacement;
            if (previous)
                DAT_1458d0800->Release(previous);
        }
        return *this;
    }

private:
    BSResource::EntryBase* entry;
};

template <class T>
class BSTSingletonImplicit
{};

// src: PC_PDB_2019 0x1401e62a0
class ScreenSplatterTextureManager : public BSTSingletonImplicit<ScreenSplatterTextureManager>
{
public:
    ScreenSplatterTextureManager();

private:
    TextureHandle Handles[3];
    bool bComplete[3];
};

// src: PC_PDB_2019 0x1401e62a0
ScreenSplatterTextureManager::ScreenSplatterTextureManager()
{
    for (unsigned int index = 0; index < 3; ++index)
    {
        Handles[index] = nullptr;
        bComplete[index] = false;
    }
}
}   // namespace f4m_1401e62a0

// @f4 0x1401e6350
// BSTArray<unsigned short,BSTArrayHeapAllocator>::~BSTArray<unsigned short,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1401e6360 {
struct Ushort;  // ushort
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<ushort, BSTArrayHeapAllocator>
struct UshortArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void UshortArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1401e6360

// @f4 0x1401e6480
// NiPointer<NiCamera>::operator->   nismartpointer.h:137
namespace f4m_1401e6490 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1401e6490 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NiPointer_op_arrow(Owner_1401e6490* p) { return p->value; }
}   // namespace f4m_1401e6490

// @f4 0x1401e6490
// NiPoint2::operator+   nipoint2.inl:52
namespace f4m_1401e64a0 {
struct Vector2
{
    float x;
    float y;
};

Vector2* NiPoint2_op_plus(const Vector2* object, Vector2* output, const Vector2* source)
{
    float sourceY = source->y;
    *output = *object;
    output->x += source->x;
    output->y = sourceY + output->y;
    return output;
}
}   // namespace f4m_1401e64a0

// @f4 0x1401e64c0
// BSSplatterExtraData::`scalar deleting destructor'
namespace f4m_1401e64d0 {
struct NiExtraData;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void NiExtraData_dtor(NiExtraData* data);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

NiExtraData* BSSplatterExtraData_scalar_deleting_destructor(NiExtraData* data, uint32_t flags)
{
    NiExtraData_dtor(data);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, data, false);
    }
    return data;
}
}   // namespace f4m_1401e64d0

// @f4 0x1401e6530
// ScreenSplatterTextureManager::Begin   screensplatter.cpp:101
namespace f4m_1401e6540 {
uint64_t BSTextureDB_Request(uint64_t, uint64_t, uint8_t, uint32_t, uint32_t, uint32_t, uint8_t, uint8_t, uint8_t);

extern uint64_t DAT_143728208;
extern uint64_t DAT_143728220;
extern uint64_t DAT_143728238;

uint64_t ScreenSplatterTextureManager_Begin(uint64_t arg1)
{
    const uint64_t value1 = DAT_143728208;
    BSTextureDB_Request(value1, arg1 + 0x8, 1, 0, 0, 0, 0, 0, 1);
    const uint64_t value3 = DAT_143728220;
    BSTextureDB_Request(value3, arg1, 1, 0, 0, 0, static_cast<uint8_t>(0), static_cast<uint8_t>(0), 1);
    const uint64_t value5 = DAT_143728238;
    const uint64_t callResult3 = BSTextureDB_Request(value5, arg1 + 0x10, 1, 0, 0, 0, static_cast<uint8_t>(0), static_cast<uint8_t>(0), 1);
    return callResult3;
}
}   // namespace f4m_1401e6540

// @f4 0x1401e65d0
// BSRandom::Bool   bsrandom.h:56
namespace f4m_1401e65e0 {
float BSRandom_Float0To1();

bool BSRandom_Bool(float value)
{
    float result = BSRandom_Float0To1();
    return value >= result;
}
}   // namespace f4m_1401e65e0

// @f4 0x1401e6600
// BSTArray<unsigned short,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1401e6610 {
struct Ushort;  // ushort

// BSTArray<ushort, BSTArrayHeapAllocator>
struct UshortArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void UshortArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1401e6610

// @f4 0x1401e6690
// BSSplatterExtraData::GetRTTI   screensplatter.h:51
namespace f4m_1401e66a0 {
struct NiRTTI;
extern const NiRTTI BSSplatterExtraData_ms_RTTI;

class BSSplatterExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSSplatterExtraData::GetRTTI() const
{
    return &BSSplatterExtraData_ms_RTTI;
}
}   // namespace f4m_1401e66a0

// @f4 0x1401e66a0
// BSSplatterExtraData::GetValue   screensplatter.h:62
namespace f4m_1401e66b0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* BSSplatterExtraData_GetValue(UnkObject* self) {
    return &self->unk18;
}
}   // namespace f4m_1401e66b0

// @f4 0x1401e66b0
// BSTArray<unsigned short,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1401e66c0 {
// BSTArray_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 2-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_1401e66c0 {
    void BSTArray_InitialReserve(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array_1401e66c0::BSTArray_InitialReserve(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 2);
}
}   // namespace f4m_1401e66c0

// @f4 0x1401e66f0
// BSTArray<unsigned short,BSTArrayHeapAllocator>::InitialSetup   bstarray.inl:1495
namespace f4m_1401e6700 {
uint64_t BSTArrayBase_InitialReserve(uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char DAT_142c4a948[];

void BSTArray_InitialSetup(uint64_t arg1, uint32_t arg2, uint32_t arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    localState1.value2 = arg1;
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c4a948);
    const uint64_t callResult1 = BSTArrayBase_InitialReserve(arg1 + 0x10, reinterpret_cast<uintptr_t>(&localState1), (arg2 > arg3) ? arg2 : arg3, 2);
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        if (!(arg3 == 0)) {
            *reinterpret_cast<uint32_t*>(arg1 + 0x10) = arg3;
            return;
        }
        return;
    }
    return;
}
}   // namespace f4m_1401e6700

// @f4 0x1401e6760
// BSTSingletonImplicit<ScreenSplatterTextureManager>::QInstance   bstsingleton.h:412
namespace f4m_1401e6770 {
// The managed texture instance; only its address and constructor matter here.
// src: PDB 1.10.155 ScreenSplatterTextureManager
struct ScreenSplatterTextureManager {
    unsigned char storage[0x10];
};

extern "C" {
    // src: PDB 1.10.155 ScreenSplatterTextureManager::ScreenSplatterTextureManager
    void __fastcall ScreenSplatterTextureManager_ctor(ScreenSplatterTextureManager* instance);
    // Register a cleanup callback to run at process exit.
    int __cdecl atexit_f(void (__cdecl* cleanup)());
    // src: PDB 1.10.155 `dynamic atexit destructor for 'instance'`
    void __cdecl QInstance_10_destroy_instance();
    __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
}

// Thread-safe initialization state of the function-local static.
extern "C" volatile long DAT_1458def98;                  // init barrier: 0 idle, 1 initializing, 2 ready
extern "C" int DAT_1458defc0;                            // local static guard
extern "C" ScreenSplatterTextureManager DAT_1458defa0;   // the singleton instance

// src: PDB 1.10.155 BSTSingletonImplicit<ScreenSplatterTextureManager>::QInstance
extern "C" ScreenSplatterTextureManager* BSTSingletonImplicit_QInstance()
{
    long state = DAT_1458def98;
    if (state != 2)
    {
        state = _InterlockedCompareExchange(&DAT_1458def98, 1, 0);
        if (state == 1)
        {
            unsigned int spin = 0;
            do
            {
                Sleep(spin < 10000 ? (++spin, 0u) : 1u);
                state = DAT_1458def98;
            } while (state == 1);
        }
    }

    int guard = DAT_1458defc0;
    if ((guard & 1) == 0)
    {
        DAT_1458defc0 = guard | 1;
        ScreenSplatterTextureManager_ctor(&DAT_1458defa0);
        atexit_f(QInstance_10_destroy_instance);
    }

    ScreenSplatterTextureManager* instance = &DAT_1458defa0;
    if (state == 0)
    {
        _mm_mfence();
        DAT_1458def98 = 2;
    }
    return instance;
}
}   // namespace f4m_1401e6770

// @f4 0x1401e6810
// RandomBool   bsrandom.h:116
namespace f4m_1401e6820 {
float BSRandom_Float0To1();

bool RandomBool(float value)
{
    float result = BSRandom_Float0To1();
    return value >= result;
}
}   // namespace f4m_1401e6820

// @f4 0x1401e6870
// ScreenSplatterTextureManager::ReleaseAll   screensplatter.cpp:120
namespace f4m_1401e6880 {
// src: PC_PDB_2019 0x1401e6880

struct TextureEntry;
struct ReleaseBucket { void* Lock; TextureEntry* pHead; TextureEntry** ppTail; };
struct TextureReleaseQueue {
    ReleaseBucket Buckets[64];
    volatile unsigned int uiStep;
};
struct TextureEntryDB { unsigned char pad[0x22700]; TextureReleaseQueue ReleaseQueue; };
struct TextureHandle { TextureEntry* pEntry; };

class ScreenSplatterTextureManager {
public:
    TextureHandle Handles[3];
    bool bComplete[3];
    void ScreenSplatterTextureManager_ReleaseAll();
};

extern "C" {
    bool __fastcall BSResource_EntryDBBaseUtil_ReleaseEntryAction(TextureEntry* pEntry);
    void __fastcall BSResource_EntryQueue_Push(ReleaseBucket* pBucket, TextureEntry* pEntry);
}
extern "C" TextureEntryDB* DAT_1458d0800;

void ScreenSplatterTextureManager::ScreenSplatterTextureManager_ReleaseAll() {
    TextureHandle* pHandle = Handles;
    for (__int64 i = 3; i != 0; --i) {
        TextureEntry* pEntry = pHandle->pEntry;
        if (pEntry != nullptr) {
            pHandle->pEntry = nullptr;
            TextureEntryDB* pDB = DAT_1458d0800;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pEntry)) {
                uint32_t idx = pDB->ReleaseQueue.uiStep + 0x3f;
                idx &= 0x3f;
                BSResource_EntryQueue_Push(&pDB->ReleaseQueue.Buckets[idx], pEntry);
            }
        }
        ++pHandle;
    }
}
}   // namespace f4m_1401e6880

// @f4 0x1401e6980
// ScreenSplatterTextureManager::Update   screensplatter.cpp:108
namespace f4m_1401e6990 {
extern void* ScreenSplatter_spTextures[3]; // the loaded resources

void BSTextureDB_GetTextureFromHandle(void** resource, void* const* name); // loads a resource by name

// src: reasoned
struct Loader_1401e6990
{
    void ScreenSplatterTextureManager_Update();

    void* names[3];  // 0x00
    bool  loaded[3]; // 0x18
};

// Loads each of the three resources not loaded yet, noting which succeeded.
void Loader_1401e6990::ScreenSplatterTextureManager_Update()
{
    for (uint32_t i = 0; i < 3; ++i)
    {
        if (!loaded[i])
        {
            BSTextureDB_GetTextureFromHandle(&ScreenSplatter_spTextures[i], &names[i]);
            loaded[i] = ScreenSplatter_spTextures[i] != NULL;
        }
    }
}
}   // namespace f4m_1401e6990

// @f4 0x1429b3870
// `dynamic initializer for 'BSSplatterExtraData::ms_RTTI''   screensplatter.cpp:35
namespace f4m_1429b3880 {
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t BSSplatterExtraData_ms_RTTI;
extern uint8_t NiExtraData_ms_RTTI;
}

// src: string BSSplatterExtraData; registers this Gamebryo type.
void RegisterType_BSSplatterExtraData()
{
    NiRTTI_ctor(&BSSplatterExtraData_ms_RTTI, "BSSplatterExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace f4m_1429b3880

// @f4 0x1429b3890
// `dynamic initializer for 'BSSplatterExtraData::sTag''   screensplatter.cpp:36
namespace f4m_1429b38a0 {
void BSFixedString_ctor(void* object);
void atexit_f(void (*callback)());
void destroy_sTag();
extern uint64_t BSSplatterExtraData_sTag;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_sTag() {
    BSFixedString_ctor(&BSSplatterExtraData_sTag);
    atexit_f(destroy_sTag);
}
}   // namespace f4m_1429b38a0

// @f4 0x1429b38b0
// `dynamic initializer for 'ScreenSplatter::spCamera''   screensplatter.cpp:59
namespace f4m_1429b38c0 {
extern uint8_t destroy_spCamera;
void* atexit_f(void*);

void* init_spCamera(void) {
    return atexit_f(&destroy_spCamera);
}
}   // namespace f4m_1429b38c0

// @f4 0x1429b38c0
// `dynamic initializer for 'ScreenSplatter::spRoot''   screensplatter.cpp:62
namespace f4m_1429b38d0 {
extern uint8_t destroy_spRoot;
void* atexit_f(void*);

void* init_spRoot(void) {
    return atexit_f(&destroy_spRoot);
}
}   // namespace f4m_1429b38d0

// @f4 0x1429b38d0
// `dynamic initializer for 'ScreenSplatter::spTextures''   screensplatter.cpp:38
namespace f4m_1429b38e0 {
extern void* ScreenSplatter_spTextures;
extern void* DAT_1458def78;
extern void* DAT_1458def80;
void atexit_f(void (*)());
void destroy_spTextures();

void init_spTextures()
{
    ScreenSplatter_spTextures = 0;
    DAT_1458def78 = 0;
    DAT_1458def80 = 0;
    atexit_f(destroy_spTextures);
}
}   // namespace f4m_1429b38e0

// @f4 0x142b5b290
// `dynamic atexit destructor for 'BSSplatterExtraData::sTag''
namespace f4m_142b5b2a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSSplatterExtraData_sTag;
void BSFixedString_dtor(void *object);

void destroy_sTag_2() { BSFixedString_dtor(&BSSplatterExtraData_sTag); }
}   // namespace f4m_142b5b2a0

// @f4 0x142b5b2c0
// `dynamic atexit destructor for 'ScreenSplatter::spRoot''
namespace f4m_142b5b2d0 {
struct RefObject_142b5b2d0
{
    virtual ~RefObject_142b5b2d0();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142b5b2d0* ScreenSplatter_spRoot;

void destroy_spRoot_2()
{
    RefObject_142b5b2d0* object = ScreenSplatter_spRoot;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142b5b2d0

// @f4 0x142b5b2e0
// `dynamic atexit destructor for 'ScreenSplatter::spTextures''
namespace f4m_142b5b2f0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A static array of 3 reference-counted pointers; destroy_spTextures is its atexit destructor.
extern NiPointer<NiRefObject> ScreenSplatter_spTextures[3];

void destroy_spTextures()
{
	NiPointer<NiRefObject>* element = ScreenSplatter_spTextures + 3;
	for (int count = 2; count >= 0; --count) {
		--element;
		element->Release();
	}
}
}   // namespace f4m_142b5b2f0

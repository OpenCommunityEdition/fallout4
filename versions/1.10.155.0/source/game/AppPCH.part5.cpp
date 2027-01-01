#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x140d0c4f0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_140d0c500 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* lambda_3763db3e_ctor(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}
}   // namespace f4m_140d0c500

// @f4 0x140d0c510
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_140d0c520 {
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
}   // namespace f4m_140d0c520

// @f4 0x140d0c550
// <lambda_74cec5b6d28e3b0ab9086484db9e8c57>::<lambda_74cec5b6d28e3b0ab9086484db9e8c57>   bsqueuedresourcecollection.h:216
namespace f4m_140d0c560 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_74cec5b6_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140d0c560

// @f4 0x140d0c560
// <lambda_74cec5b6d28e3b0ab9086484db9e8c57>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d0c570 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_74cec5b6_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d0c570

// @f4 0x140d0c5e0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d0c5f0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d0c5f0

// @f4 0x140d0c660
// <lambda_ac7c2f0380069474ca1247c9c27501c8>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d0c670 {
extern unsigned char* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_ac7c2f03_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d0c670

// @f4 0x140d0c6f0
// <lambda_1b9035d84490ca82ffb662ac9a3c1255>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d0c700 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_1b9035d8_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140d0c700

// @f4 0x140d0c710
// <lambda_1b9035d84490ca82ffb662ac9a3c1255>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d0c720 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_1b9035d8(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_140d0c720

// @f4 0x140d0c760
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d0c770 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d0c770

// @f4 0x140d0c7b0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d0c7c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d0c7c0

// @f4 0x140d0c830
// <lambda_32d87dde5b158c3e5e5f5abb46c98562>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d0c840 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_32d87dde_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140d0c840

// @f4 0x140d0c850
// <lambda_32d87dde5b158c3e5e5f5abb46c98562>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d0c860 {
extern void* DAT_1458cf070;
void BSResource_EntryDB_Force_2(void* apManager, void* apArg);

bool lambda_32d87dde(void* apArg)
{
	BSResource_EntryDB_Force_2(DAT_1458cf070, apArg);
	return true;
}
}   // namespace f4m_140d0c860

// @f4 0x140d0c8a0
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_140d0c8b0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_140d0c8b0

// @f4 0x140d0c900
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_140d0c910 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int lambda_8070c6ed_op_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_140d0c910

// @f4 0x140d0c990
// NiPointer<NiNode>::`vector deleting destructor'
namespace f4m_140d0c9a0 {
// src: PC_PDB_2019 0x14282c700

extern "C" char DAT_1438cc980[];        // cbuffer
extern unsigned int DAT_1438cce00;      // uiinitFence

struct NiTexture
{
    void** vtbl;
    volatile long m_uiRefCount;
};

struct NiPointer
{
    NiTexture* m_pObject;
};

class MemoryManager
{
protected:
    static void UpdateInitState(char* buf, unsigned int* fence);

public:
    void Deallocate(void* p, bool b);

    static void FreeBlock(void* block)
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)DAT_1438cc980)->Deallocate(block, false);
    }
};

static inline void Release(NiTexture* o)
{
    if (o)
    {
        long r = _InterlockedDecrement(&o->m_uiRefCount);
        if (!r)
        {
            void** vt = o->vtbl;
            ((void (*)(NiTexture*))vt[1])(o);
        }
    }
}

void* NiPointer_vector_deleting_destructor(NiPointer* self, unsigned int flags)
{
    if (flags & 2)
    {
        char* header = (char*)self - 8;
        int count = *(int*)header;
        NiPointer* p = self + count;
        while (--count >= 0)
            Release((--p)->m_pObject);
        if (flags & 1)
            MemoryManager::FreeBlock(header);
        return header;
    }
    Release(self->m_pObject);
    if (flags & 1)
        MemoryManager::FreeBlock(self);
    return self;
}
}   // namespace f4m_140d0c9a0

// @f4 0x140d0ca80
// std::_System_error_category::`scalar deleting destructor'
namespace f4m_140d0ca90 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVerror_category@std@@)
namespace std {
    class error_category {
    public:
        virtual ~error_category() {}
    };
}

// src: RTTI (.?AV_Generic_error_category@std@@)
namespace std {
    class _Generic_error_category : public std::error_category {
    public:
        virtual ~_Generic_error_category() {}
    };
}

// src: RTTI (.?AV_System_error_category@std@@)
namespace std {
    class _System_error_category : public std::_Generic_error_category {
    public:
        virtual ~_System_error_category() {}
    };
}

// src: RTTI (slot 0 of std::_System_error_category's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(std::_System_error_category* object, unsigned int flags)
{
    object->std::_System_error_category::~_System_error_category();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d0ca90

// @f4 0x140d0cad0
// std::_System_error_category::default_error_condition   system_error:641
namespace f4m_140d0cae0 {
extern const char* (__cdecl *DAT_142c178b0)(int);
extern "C" const char std_Error_objects_Generic_object[];
extern "C" const char std_Error_objects_System_object[];

void* std_System_error_category_default_error_condition(void* apArg1, void* apArg2, int apArg3)
{
    if (DAT_142c178b0(apArg3) != 0)
    {
        *(int*)apArg2 = apArg3;
        *(const char**)((char*)apArg2 + 8) = std_Error_objects_Generic_object;
    }
    else
    {
        *(int*)apArg2 = apArg3;
        *(const char**)((char*)apArg2 + 8) = std_Error_objects_System_object;
    }
    return apArg2;
}
}   // namespace f4m_140d0cae0

// @f4 0x140d0cb80
// std::_System_error_category::name   system_error:629
namespace f4m_140d0cb90 {
// src: reasoned name

extern unsigned char DAT_142d39f78[];

void* std_System_error_category_name()
{
    return DAT_142d39f78;
}
}   // namespace f4m_140d0cb90

// @f4 0x140d0cb90
// std::system_category   system_error:679
namespace f4m_140d0cba0 {
extern char std_Error_objects_System_object;

class BGSProcedureRangeExecState
{
public:
    const void* std_system_category() const;
};

const void* BGSProcedureRangeExecState::std_system_category() const
{
    return &std_Error_objects_System_object;
}
}   // namespace f4m_140d0cba0

// @f4 0x142a9ddf0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTrait   bsresourcestreamer.h:162
namespace f4m_142a9de00 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a9de00

// @f4 0x142a9de00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a9de10 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a9de10

// @f4 0x142a9de10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a9de20 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a9de20

// @f4 0x142a9de20
// `dynamic initializer for 'std::_Error_objects<int>::_Generic_object''   bsresourceentrydb.h:534
namespace f4m_142a9de30 {
void destroy_Generic_object();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142a9de30()
{
    return atexit_f(destroy_Generic_object);
}
}   // namespace f4m_142a9de30

// @f4 0x142a9de30
// `dynamic initializer for 'std::_Error_objects<int>::_Iostream_object''   bsresourceentrydb.h:534
namespace f4m_142a9de40 {
void destroy_Iostream_object();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142a9de40()
{
    return atexit_f(destroy_Iostream_object);
}
}   // namespace f4m_142a9de40

// @f4 0x142a9de40
// `dynamic initializer for 'std::_Error_objects<int>::_System_object''   bsresourceentrydb.h:534
namespace f4m_142a9de50 {
void destroy_System_object();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142a9de50()
{
    return atexit_f(destroy_System_object);
}
}   // namespace f4m_142a9de50

// @f4 0x142a9de50
// `dynamic initializer for 'std::num_put<char,std::back_insert_iterator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >::id''   xmemory0:627
namespace f4m_142a9de60 {
// Calls the function pointer at DAT_142c17798 with the global object at std_num_put_id and a zero
// second argument, then returns its result.
// src: reasoned name

extern "C" char std_num_put_id;
extern "C" void (*DAT_142c17798)(void*, int);

void init_id()
{
    DAT_142c17798(&std_num_put_id, 0);
}
}   // namespace f4m_142a9de60

// @f4 0x142a9de70
// `dynamic initializer for 'DEG_10''   bscoremath.h:46
namespace f4m_142a9de80 {
extern float DEG_1_f;
extern float DAT_142c52e94;
extern float DEG_10_f;

void init_DEG_10()
{
	DEG_10_f = DAT_142c52e94 * DEG_1_f;
}
}   // namespace f4m_142a9de80

// @f4 0x142a9de90
// `dynamic initializer for 'DEG_120''   bscoremath.h:53
namespace f4m_142a9dea0 {
extern float DEG_1_f;
extern float DAT_142c5617c;
extern float DEG_120_f;

void init_DEG_120()
{
	DEG_120_f = DAT_142c5617c * DEG_1_f;
}
}   // namespace f4m_142a9dea0

// @f4 0x142a9deb0
// `dynamic initializer for 'DEG_135''   bscoremath.h:54
namespace f4m_142a9dec0 {
extern float DEG_1_f;
extern float DAT_142d39f80;
extern float DEG_135_f;

void init_DEG_135()
{
	DEG_135_f = DAT_142d39f80 * DEG_1_f;
}
}   // namespace f4m_142a9dec0

// @f4 0x142a9ded0
// `dynamic initializer for 'DEG_150''   bscoremath.h:55
namespace f4m_142a9dee0 {
extern float DEG_1_f;
extern float DAT_142d2bb88;
extern float DEG_150_f;

void init_DEG_150()
{
	DEG_150_f = DAT_142d2bb88 * DEG_1_f;
}
}   // namespace f4m_142a9dee0

// @f4 0x142a9def0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a9df00 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a9df00

// @f4 0x142a9df10
// `dynamic initializer for 'DEG_180''   bscoremath.h:56
namespace f4m_142a9df20 {
extern float DEG_1_f;
extern float DAT_142c54434;
extern float DEG_180_f;

void init_DEG_180()
{
	DEG_180_f = DAT_142c54434 * DEG_1_f;
}
}   // namespace f4m_142a9df20

// @f4 0x142a9df30
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a9df40 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a9df40

// @f4 0x142a9df50
// `dynamic initializer for 'DEG_270''   bscoremath.h:57
namespace f4m_142a9df60 {
extern float DEG_1_f;
extern float DAT_142c97380;
extern float DEG_270_f;

void init_DEG_270()
{
	DEG_270_f = DAT_142c97380 * DEG_1_f;
}
}   // namespace f4m_142a9df60

// @f4 0x142a9df70
// `dynamic initializer for 'DEG_30''   bscoremath.h:48
namespace f4m_142a9df80 {
extern float DEG_1_f;
extern float DAT_142c6756c;
extern float DEG_30_f;

void init_DEG_30()
{
	DEG_30_f = DAT_142c6756c * DEG_1_f;
}
}   // namespace f4m_142a9df80

// @f4 0x142a9df90
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142a9dfa0 {
extern float DEG_1_f;
extern float DAT_142c66a6c;
extern float DEG_360_f;

void init_DEG_360()
{
	DEG_360_f = DAT_142c66a6c * DEG_1_f;
}
}   // namespace f4m_142a9dfa0

// @f4 0x142a9dfb0
// `dynamic initializer for 'DEG_45''   bscoremath.h:49
namespace f4m_142a9dfc0 {
extern float DEG_1_f;
extern float DAT_142c9737c;
extern float DEG_45_f;

void init_DEG_45()
{
	DEG_45_f = DAT_142c9737c * DEG_1_f;
}
}   // namespace f4m_142a9dfc0

// @f4 0x142a9dfd0
// `dynamic initializer for 'DEG_5''   bscoremath.h:45
namespace f4m_142a9dfe0 {
extern float DEG_1_f;
extern float DAT_142c4b1b8;
extern float DEG_5_f;

void init_DEG_5()
{
	DEG_5_f = DAT_142c4b1b8 * DEG_1_f;
}
}   // namespace f4m_142a9dfe0

// @f4 0x142a9dff0
// `dynamic initializer for 'DEG_60''   bscoremath.h:50
namespace f4m_142a9e000 {
extern float DEG_1_f;
extern float DAT_142c4b1c0;
extern float DEG_60_f;

void init_DEG_60()
{
	DEG_60_f = DAT_142c4b1c0 * DEG_1_f;
}
}   // namespace f4m_142a9e000

// @f4 0x142a9e010
// `dynamic initializer for 'DEG_75''   bscoremath.h:51
namespace f4m_142a9e020 {
extern float DEG_1_f;
extern float DAT_142d2bb84;
extern float DEG_75_f;

void init_DEG_75()
{
	DEG_75_f = DAT_142d2bb84 * DEG_1_f;
}
}   // namespace f4m_142a9e020

// @f4 0x142a9e030
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142a9e040 {
extern float DEG_1_f;
extern float DAT_142c4cd98;
extern float DEG_90_f;

void init_DEG_90()
{
	DEG_90_f = DAT_142c4cd98 * DEG_1_f;
}
}   // namespace f4m_142a9e040

// @f4 0x142bd8bd0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::D
namespace f4m_142bd8be0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd8be0

// @f4 0x142bd8be0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd8bf0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd8bf0

// @f4 0x142bd8bf0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142bd8c00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd8c00

// @f4 0x142bd8c00
// `dynamic atexit destructor for 'std::_Error_objects<int>::_Generic_object''
namespace f4m_142bd8c10 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_Generic_object;

void destroy_Generic_object_2()
{
    std_Error_objects_Generic_object = &DAT_142c67040;
}
}   // namespace f4m_142bd8c10

// @f4 0x142bd8c10
// `dynamic atexit destructor for 'std::_Error_objects<int>::_Iostream_object''
namespace f4m_142bd8c20 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_Iostream_object;

void destroy_Iostream_object_2()
{
    std_Error_objects_Iostream_object = &DAT_142c67040;
}
}   // namespace f4m_142bd8c20

// @f4 0x142bd8c20
// `dynamic atexit destructor for 'std::_Error_objects<int>::_System_object''
namespace f4m_142bd8c30 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_System_object;

void destroy_System_object_2()
{
    std_Error_objects_System_object = &DAT_142c67040;
}
}   // namespace f4m_142bd8c30

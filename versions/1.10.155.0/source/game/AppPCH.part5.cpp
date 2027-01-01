#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"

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

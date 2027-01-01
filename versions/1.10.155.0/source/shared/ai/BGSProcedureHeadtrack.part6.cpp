#include "f4_common.h"
#include <new>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include "BSFixedString.h"
#include <stdlib.h>

// @f4 0x14000f870
// BGSProcedureHeadtrack::InitSDM   bgsprocedureheadtrack.cpp:71
namespace f4m_14000f870 {
class BGSProcedureHeadtrack; // src: RTTI
class IProcedure;            // src: RTTI

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

template <class Derived, class Base>
struct BSTDerivedCreator {}; // src: RTTI

struct ProcedureFactoryTable; // src: reasoned

extern "C" BSFixedString* BSFixedString_ctor( BSFixedString* outStr, const char* text );
extern "C" void           BSFixedString_op_assign( BSFixedString* dst, const BSFixedString* src );
extern "C" void           BSFixedString_dtor( BSFixedString* str );
extern "C" void           BSCRC32_GenerateCRC( uint32_t* outHash, uint64_t key, uint32_t seed );
extern "C" bool           BSTScatterTableKernel_SetAt(
    ProcedureFactoryTable* table,
    void*                  entries,
    uint32_t               hash,
    const BSFixedString*   key,
    void* const*           value,
    bool*                  existingOut );
extern "C" void BSTScatterTableBase_Rehash( ProcedureFactoryTable* table );
extern "C" int  atexit_f( void ( *func )() );

inline void BSFixedString::Assign( const char* text )
{
    BSFixedString temp;
    BSFixedString_op_assign( this, BSFixedString_ctor( &temp, text ) );
    BSFixedString_dtor( &temp );
}

struct ProcedureFactoryTable // src: reasoned
{
    uint8_t headerBytes[0x1818];
    void*   entries;
};

template <class Key, class Base, unsigned int Capacity>
class BSTCreateFactoryManager // src: RTTI
{
public:
    uint64_t              headerWord00;
    ProcedureFactoryTable table;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> ProcedureFactoryManager;
typedef BSTDerivedCreator<BGSProcedureHeadtrack, IProcedure>    ProcedureHeadtrackCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName;
extern "C" uint64_t      autoRegBGSProcedureHeadtrack_f;
extern "C" uint32_t      DAT_1458cd1a0;
extern "C" void          InitSDM_2_destroy_autoRegBGSProcedureHeadtrack();

template <class Creator, class FactoryManager>
class AutoRegisterFactory // src: RTTI
{
public:
    AutoRegisterFactory() {}
    virtual void Create() {}
};

template <class Product, class FactoryManager>
class AutoRegisterCreator // src: RTTI
    : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, FactoryManager>
{
public:
    AutoRegisterCreator() {}
};

void RegisterProcedureHeadtrackFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName.Assign( "Headtrack" );

    if ( ( DAT_1458cd1a0 & 1 ) == 0 )
    {
        DAT_1458cd1a0 |= 1;
        void* self = new ( &autoRegBGSProcedureHeadtrack_f )
            AutoRegisterFactory<ProcedureHeadtrackCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC( &crc, BGSProcedureTyped_ProcedureTypeName.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash( table );
        }
        new ( &autoRegBGSProcedureHeadtrack_f ) AutoRegisterCreator<BGSProcedureHeadtrack, ProcedureFactoryManager>();
        atexit_f( &InitSDM_2_destroy_autoRegBGSProcedureHeadtrack );
    }
}
}   // namespace f4m_14000f870

// @f4 0x14000f9f0
// BGSProcedureHeadtrackExecState::CleanUp   bgsprocedureheadtrack.cpp:224
namespace f4m_14000f9f0 {
extern "C" void AIProcess_ClearProcedureHeadTrackTarget(void*, void*, uint32_t);
struct T_f9f0 {
    char pad[0x2d0];
    uint32_t flags;
    char pad2[0x2c];
    void* p300;
};
void BGSProcedureHeadtrackExecState_CleanUp(int a1, T_f9f0** a2)
{
    T_f9f0* t = *a2;
    if (t->p300) {
        AIProcess_ClearProcedureHeadTrackTarget(t->p300, t, 0);
        t->flags &= 0xffbfffffu;
    }
}
}   // namespace f4m_14000f9f0

// @f4 0x14000fa30
// BGSProcedureHeadtrackExecState::SaveGame   bgsprocedureheadtrack.cpp:184
namespace f4m_14000fa30 {
extern "C" void AITimeStamp_SaveGame(void*);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void*, uint32_t);

struct Src_fa30 { char pad[0xc]; uint8_t val; };
struct Arr_fa30 { char pad[8]; uint8_t* data; uint32_t cap; uint32_t pos; };

void BGSProcedureHeadtrackExecState_SaveGame(Src_fa30* src, Arr_fa30* arr)
{
    AITimeStamp_SaveGame((char*)src + 8);
    uint8_t v = src->val;
    uint32_t n = arr->pos + 1;
    if (n > arr->cap)
        BGSSaveGameBuffer_ExpandBuffer(arr, n);
    arr->data[arr->pos] = v;
    arr->pos = n;
}
}   // namespace f4m_14000fa30

// @f4 0x14000fb40
// UnitTestBGSProcedureHeadtrack   bgsprocedureheadtrack.cpp:245
namespace f4m_14000fb40 {
struct BSFixedString_14000fb40 {
    const char* data;
};

struct _Obj_14000fb40 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_14000fb40 {
    void** vtbl;
    _Obj_14000fb40* GetObj() {
        typedef _Obj_14000fb40* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_14000fb40 {
    const char* key;
    _Val_14000fb40* val;
    _Entry_14000fb40* next;
};

extern "C" {
    extern BSFixedString_14000fb40 BGSProcedureTyped_ProcedureTypeName;
    void BSCRC32_GenerateCRC(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_14000fb40 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_14000fb40* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_14000fb40* entries;

    _Entry_14000fb40* Find(uint32_t h, const BSFixedString_14000fb40& key) {
        _Entry_14000fb40* res = 0;
        if (entries) {
            _Entry_14000fb40* cur = &entries[h & (capacity - 1)];
            if (cur && cur->next) {
                do {
                    if (cur->key == key.data) {
                        res = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != sentinel);
            }
        }
        return res;
    }
};

extern "C" _Table_14000fb40* BSTSingletonImplicit_QInstance();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry_14000fb40() {
    _Table_14000fb40* tbl = BSTSingletonImplicit_QInstance();
    const BSFixedString_14000fb40& k = BGSProcedureTyped_ProcedureTypeName;
    uint32_t h;
    BSCRC32_GenerateCRC(&h, k.data, 0);
    _Entry_14000fb40* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_14000fb40* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace f4m_14000fb40

// @f4 0x140011700
// BSGetCurrentThreadID   bscoreutils_win32.inl:31
namespace f4m_140011700 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// src: PC_PDB_2019 0x140011700
unsigned int BSGetCurrentThreadID()
{
    return GetCurrentThreadId();
}
}   // namespace f4m_140011700

// @f4 0x1429a02a0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a02b0 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_3();
extern uint64_t BGSTypedItem_TypeName_3;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_3() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_3);
    atexit_f(destroy_TypeName_3);
}
}   // namespace f4m_1429a02b0

// @f4 0x1429a02c0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a02d0 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_4();
extern uint64_t BGSTypedItem_TypeName_4;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_4() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_4);
    atexit_f(destroy_TypeName_4);
}
}   // namespace f4m_1429a02d0

// @f4 0x1429a02e0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a02f0 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_5();
extern uint64_t BGSTypedItem_TypeName_5;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_5() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_5);
    atexit_f(destroy_TypeName_5);
}
}   // namespace f4m_1429a02f0

// @f4 0x1429a0300
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a0310 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_6();
extern uint64_t BGSTypedItem_TypeName_6;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_6() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_6);
    atexit_f(destroy_TypeName_6);
}
}   // namespace f4m_1429a0310

// @f4 0x1429a0320
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a0330 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_7();
extern uint64_t BGSTypedItem_TypeName_7;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_7() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_7);
    atexit_f(destroy_TypeName_7);
}
}   // namespace f4m_1429a0330

// @f4 0x1429a0340
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a0350 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_8();
extern uint64_t BGSTypedItem_TypeName_8;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_8() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_8);
    atexit_f(destroy_TypeName_8);
}
}   // namespace f4m_1429a0350

// @f4 0x1429a0360
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a0370 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_9();
extern uint64_t BGSTypedItem_TypeName_9;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_9() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_9);
    atexit_f(destroy_TypeName_9);
}
}   // namespace f4m_1429a0370

// @f4 0x1429a0380
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a0390 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_10();
extern uint64_t BGSTypedItem_TypeName_10;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_10() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_10);
    atexit_f(destroy_TypeName_10);
}
}   // namespace f4m_1429a0390

// @f4 0x1429a03a0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a03b0 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_11();
extern uint64_t BGSTypedItem_TypeName_11;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_11() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_11);
    atexit_f(destroy_TypeName_11);
}
}   // namespace f4m_1429a03b0

// @f4 0x1429a04b0
// `dynamic initializer for 'kProcedureHeadtrackParamTypes''   bgsprocedureheadtrack.cpp:54
namespace f4m_1429a04c0 {
extern const char* DAT_1436cb5e8;
extern const char* DAT_1436cb600;
extern const char* DAT_1436cb618;
extern const char* DAT_1436cb630;
extern int DAT_1458cd1b0;
extern int DAT_1458cd1c0;
extern int DAT_1458cd1d0;
extern unsigned char DAT_142c49c98[];
extern unsigned char DAT_142c49cc8[];
extern unsigned char DAT_142c49cf0[];
extern unsigned char DAT_1436cb5e0;
extern unsigned char DAT_1436cb5f8;
extern unsigned char DAT_1436cb610;
extern unsigned char DAT_1436cb628;
extern unsigned char DAT_1436cb640;
extern void* DAT_1436cb5d8;
extern void* DAT_1436cb5f0;
extern void* DAT_1436cb608;
extern void* DAT_1436cb620;
extern void* DAT_1436cb638;
extern void* DAT_1458cd1a8;
extern void* DAT_1458cd1b8;
extern void* DAT_1458cd1c8;
void* atexit_f(void (*)());
void QInstanceS_2_destroy_Instance_4();
void QInstanceS_2_destroy_Instance_5();
void QInstanceS_2_destroy_Instance_6();

void init_kProcedureHeadtrackParamTypes()
{
    if ((DAT_1458cd1b0 & 1) == 0)
    {
        DAT_1458cd1b0 = DAT_1458cd1b0 | 1;
        DAT_1458cd1a8 = DAT_142c49c98;
        atexit_f(QInstanceS_2_destroy_Instance_6);
    }
    DAT_1436cb5e0 = 1;
    DAT_1436cb5d8 = &DAT_1458cd1a8;
    DAT_1436cb5e8 = "RotateToTrack";
    if ((DAT_1458cd1c0 & 1) == 0)
    {
        DAT_1458cd1b8 = DAT_142c49cc8;
        DAT_1458cd1c0 = DAT_1458cd1c0 | 1;
        atexit_f(QInstanceS_2_destroy_Instance_4);
    }
    DAT_1436cb5f8 = 0;
    DAT_1436cb600 = "MinTime";
    DAT_1436cb5f0 = &DAT_1458cd1b8;
    if ((DAT_1458cd1d0 & 1) == 0)
    {
        DAT_1458cd1c8 = DAT_142c49cf0;
        DAT_1458cd1d0 = DAT_1458cd1d0 | 1;
        atexit_f(QInstanceS_2_destroy_Instance_5);
    }
    DAT_1436cb610 = 0;
    DAT_1436cb608 = &DAT_1458cd1c8;
    DAT_1436cb618 = "MaxTime";
    if ((DAT_1458cd1d0 & 1) == 0)
    {
        DAT_1458cd1c8 = DAT_142c49cf0;
        DAT_1458cd1d0 = DAT_1458cd1d0 | 1;
        atexit_f(QInstanceS_2_destroy_Instance_5);
    }
    DAT_1436cb620 = &DAT_1458cd1c8;
    DAT_1436cb628 = 0;
    DAT_1436cb630 = "FullBodyTurn";
    if ((DAT_1458cd1c0 & 1) == 0)
    {
        DAT_1458cd1b8 = DAT_142c49cc8;
        DAT_1458cd1c0 = DAT_1458cd1c0 | 1;
        atexit_f(QInstanceS_2_destroy_Instance_4);
    }
    DAT_1436cb638 = &DAT_1458cd1b8;
    DAT_1436cb640 = 0;
}
}   // namespace f4m_1429a04c0

// @f4 0x142b51930
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''
namespace f4m_142b51940 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_3;
void BSFixedString_dtor(void *object);

void destroy_TypeName_14() { BSFixedString_dtor(&BGSTypedItem_TypeName_3); }
}   // namespace f4m_142b51940

// @f4 0x142b51940
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142b51950 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_4;
void BSFixedString_dtor(void *object);

void destroy_TypeName_15() { BSFixedString_dtor(&BGSTypedItem_TypeName_4); }
}   // namespace f4m_142b51950

// @f4 0x142b51950
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142b51960 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_5;
void BSFixedString_dtor(void *object);

void destroy_TypeName_16() { BSFixedString_dtor(&BGSTypedItem_TypeName_5); }
}   // namespace f4m_142b51960

// @f4 0x142b51960
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142b51970 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_6;
void BSFixedString_dtor(void *object);

void destroy_TypeName_17() { BSFixedString_dtor(&BGSTypedItem_TypeName_6); }
}   // namespace f4m_142b51970

// @f4 0x142b51970
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142b51980 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_7;
void BSFixedString_dtor(void *object);

void destroy_TypeName_18() { BSFixedString_dtor(&BGSTypedItem_TypeName_7); }
}   // namespace f4m_142b51980

// @f4 0x142b51980
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142b51990 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_8;
void BSFixedString_dtor(void *object);

void destroy_TypeName_19() { BSFixedString_dtor(&BGSTypedItem_TypeName_8); }
}   // namespace f4m_142b51990

// @f4 0x142b51990
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142b519a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_9;
void BSFixedString_dtor(void *object);

void destroy_TypeName_20() { BSFixedString_dtor(&BGSTypedItem_TypeName_9); }
}   // namespace f4m_142b519a0

// @f4 0x142b519a0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142b519b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_10;
void BSFixedString_dtor(void *object);

void destroy_TypeName_21() { BSFixedString_dtor(&BGSTypedItem_TypeName_10); }
}   // namespace f4m_142b519b0

// @f4 0x142b519b0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142b519c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_11;
void BSFixedString_dtor(void *object);

void destroy_TypeName_22() { BSFixedString_dtor(&BGSTypedItem_TypeName_11); }
}   // namespace f4m_142b519c0

// @f4 0x142b519f0
// `BGSProcedureHeadtrack::InitSDM'::`2'::`dynamic atexit destructor for 'autoRegBGSProcedureHeadtrack''
namespace f4m_142b51a00 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* autoRegBGSProcedureHeadtrack_f;

void InitSDM_2_destroy_autoRegBGSProcedureHeadtrack_2()
{
    autoRegBGSProcedureHeadtrack_f = &DAT_142c49d38;
}
}   // namespace f4m_142b51a00

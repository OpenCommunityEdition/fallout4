#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <new>

// @f4 0x140bbf710
// StartMenuBase::SendInputMappings   startmenu_inputmapping.cpp:181
namespace f4m_140bbf720 {
// StartMenuBase_SendInputMappings: passes the call on to the object held at +0x40.
// src: reasoned (name unknown)
struct Inner_140bbf720 {
    uint64_t unk00;  // 00

    void nsStartMenu_InputMapping_DoSendInputMappings();
};

struct Object_140bbf720 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    Inner_140bbf720* inner;  // 40

    void StartMenuBase_SendInputMappings();
};

void Object_140bbf720::StartMenuBase_SendInputMappings()
{
    inner->nsStartMenu_InputMapping_DoSendInputMappings();
}
}   // namespace f4m_140bbf720

// @f4 0x140bbf720
// StartMenuBase::StartRemapMode   startmenu_inputmapping.cpp:188
namespace f4m_140bbf730 {
void BSInputEventQueue_RestartTimeCount(char*, char*);
void Scaleform_RefCountImpl_AddRef(char*);
void GFx_Movie_Release(char*);
void GFx_Value_op_assign(char*, char*);
extern char nsStartMenu_InputMapping_RemappingHandler_G[];
extern char DAT_1437824b0[];
extern char DAT_1437824d0[];
extern char* DAT_1437824a0;
extern char* DAT_1437824a8;
extern char* DAT_145a5fa60;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void StartMenuBase_StartRemapMode(char* arg0, char* arg1, char* arg2)
{
    char* value1 = DAT_145a5fa60;
    BSInputEventQueue_RestartTimeCount(value1, nsStartMenu_InputMapping_RemappingHandler_G);
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x40));
    if (value3 != 0) {
        Scaleform_RefCountImpl_AddRef(value3);
    }
    char* value6 = DAT_1437824a0;
    if (value6 != 0) {
        GFx_Movie_Release(value6);
    }
    DAT_1437824a0 = value3;
    DAT_1437824a8 = arg1;
    GFx_Value_op_assign(DAT_1437824b0, arg2);
    GFx_Value_op_assign(DAT_1437824d0, (arg0 + 0x20));
}
}   // namespace f4m_140bbf730

// @f4 0x140bbf7c0
// StartMenuBase::StopRemapMode   startmenu_inputmapping.cpp:195
namespace f4m_140bbf7d0 {
extern "C" void Value_ObjectInterface_ObjectRelease(void* a, void* b, void* c);
extern "C" void GFx_Movie_Release(void* p);
extern "C" void* DAT_1437824a0;
extern "C" uint32_t DAT_1437824b8;
extern "C" void* DAT_1437824b0;
extern "C" void* DAT_1437824c0;
extern "C" uint32_t DAT_1437824d8;
extern "C" void* DAT_1437824d0;
extern "C" void* DAT_1437824e0;

extern "C" void StartMenuBase_StopRemapMode()
{
    void* rcx = DAT_1437824a0;
    if (rcx == nullptr) {
        return;
    }
    uint32_t eax = DAT_1437824b8;
    if ((unsigned char)((unsigned int)eax >> 6) & 1) {
        Value_ObjectInterface_ObjectRelease(DAT_1437824b0, &DAT_1437824b0, DAT_1437824c0);
        rcx = DAT_1437824a0;
        DAT_1437824b0 = nullptr;
    }
    uint32_t eax2 = DAT_1437824d8;
    DAT_1437824b8 = 0;
    if ((unsigned char)((unsigned int)eax2 >> 6) & 1) {
        Value_ObjectInterface_ObjectRelease(DAT_1437824d0, &DAT_1437824d0, DAT_1437824e0);
        rcx = DAT_1437824a0;
        DAT_1437824d0 = nullptr;
    }
    DAT_1437824d8 = 0;
    if (rcx != nullptr) {
        GFx_Movie_Release(rcx);
    }
    DAT_1437824a0 = nullptr;
}
}   // namespace f4m_140bbf7d0

// @f4 0x140bbf880
// StartMenuBase::UpdateRemapMode   startmenu_inputmapping.cpp:200
namespace f4m_140bbf890 {
extern unsigned char nsStartMenu_InputMapping_RemappingHandler_G[];
extern void* DAT_1437824a0;
extern void* DAT_145a5fa60;

void BSInputEventQueue_StartInputProcessing(void*, void*);
void BSInputEventQueue_RestartTimeCount(void*, void*);

void StartMenuBase_UpdateRemapMode()
{
    if (DAT_1437824a0 != 0) {
        BSInputEventQueue_StartInputProcessing(DAT_145a5fa60, nsStartMenu_InputMapping_RemappingHandler_G);
        BSInputEventQueue_RestartTimeCount(DAT_145a5fa60, nsStartMenu_InputMapping_RemappingHandler_G);
    }
}
}   // namespace f4m_140bbf890

// @f4 0x140bbf980
// StartMenuBase::ResetControlsToDefaults   startmenu_inputmapping.cpp:236
namespace f4m_140bbf990 {
void ControlMap_ClearRemappings(char*);
void BSFixedString_ctor(char*, const char*);
void atexit_f(char*);
void ControlMap_RemapButton(char*, char*, uint32_t, uint32_t);
extern char QMove_2_destroy_MoveStr[];
extern char DAT_145a591f0[];
extern char* DAT_1459da210;
extern uint32_t DAT_145a591f8;
extern uint8_t DAT_1437827d8;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void StartMenuBase_ResetControlsToDefaults(char* arg0)
{
    char* value1 = DAT_1459da210;
    ControlMap_ClearRemappings(value1);
    uint8_t value3 = DAT_1437827d8;
    if (value3 != 0) {
        uint32_t value4 = DAT_145a591f8;
        if ((value4 & 1) == 0) {
            uint32_t value5 = value4 | 1;
            DAT_145a591f8 = value5;
            BSFixedString_ctor(DAT_145a591f0, "Move");
            atexit_f(QMove_2_destroy_MoveStr);
        }
        char* value9 = DAT_1459da210;
        uint32_t value10 = 0xC - 0xa;
        ControlMap_RemapButton(value9, DAT_145a591f0, value10, 0xC);
    }
    *reinterpret_cast<uint8_t*>((arg0 + 0x221)) = 1;
}
}   // namespace f4m_140bbf990

// @f4 0x140bbfa00
// StartMenuBase::QIsInRemapMode   startmenu_inputmapping.cpp:209
namespace f4m_140bbfa10 {
extern void* DAT_1437824a0;

bool StartMenuBase_QIsInRemapMode()
{
    return DAT_1437824a0 != 0;
}
}   // namespace f4m_140bbfa10

// @f4 0x140bbfc40
// <lambda_d2441e78b89a1b5c03288a859c8bb408>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140bbfc50 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_d2441e78_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bbfc50

// @f4 0x140bbfcc0
// <lambda_d6659c28afcf40a1ffdaea66ff016949>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140bbfcd0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_d6659c28_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bbfcd0

// @f4 0x140bbfd50
// <lambda_c6a2f001ac91d46713c35438a379c813>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140bbfd60 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_c6a2f001_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140bbfd60

// @f4 0x140bbfd70
// <lambda_c6a2f001ac91d46713c35438a379c813>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140bbfd80 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_c6a2f001(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140bbfd80

// @f4 0x140bbfdc0
// <lambda_4b7e02537b46a81dc9a979d5fa963e14>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140bbfdd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b7e0253_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140bbfdd0

// @f4 0x140bbfe10
// <lambda_4b7e02537b46a81dc9a979d5fa963e14>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140bbfe20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b7e0253(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140bbfe20

// @f4 0x140bbfe70
// ControlMap::ForEachRemappableEntry<nsStartMenu_InputMapping::InputMappingCollector>   controlmap.h:51
namespace f4m_140bbfe80 {
struct Entry_140bbfe80
{
    uint32_t key;               // 0x00
    uint32_t pad04;
    uint32_t value;             // 0x08
    uint8_t flag;               // 0x0c
    uint8_t active;             // 0x0d
    uint8_t pad0e[10];
};

struct Group_140bbfe80
{
    Entry_140bbfe80* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10
    uint32_t pad14;

    Entry_140bbfe80* begin() { return size == 0 ? 0 : data; }
    Entry_140bbfe80* end() { return size == 0 ? 0 : data + size; }
};

struct Request_140bbfe80
{
    char pad00[8];
    int index;                  // 0x08
};

void nsStartMenu_InputMapping_InputMappingCollector_op_call(Request_140bbfe80* request, Entry_140bbfe80* entry, uint32_t value, uint8_t flag);

struct Table_140bbfe80
{
    char pad00[8];
    Group_140bbfe80* groups;    // 0x08

    void ControlMap_ForEachRemappableEntry(Request_140bbfe80* request);
};

void Table_140bbfe80::ControlMap_ForEachRemappableEntry(Request_140bbfe80* request)
{
    Group_140bbfe80& group = groups[request->index];
    Entry_140bbfe80* it = group.begin();
    Entry_140bbfe80* last = group.end();
    for (; it != last; ++it)
    {
        if (it->active)
            nsStartMenu_InputMapping_InputMappingCollector_op_call(request, it, it->value, it->flag);
    }
}
}   // namespace f4m_140bbfe80

// @f4 0x140bbffb0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSFixedString,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedSt   bstscattertable.h:527
namespace f4m_140bbffc0 {
extern "C" {
void* __fastcall BSFixedString_ctor_2(void* dst, const void* src);
void* __fastcall BSTScatterTableKernel_GetNewEntry(void* table, void* entries);
void __fastcall BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
}

struct FixedStr {
    const char* data;
    __forceinline FixedStr(const FixedStr& o) { BSFixedString_ctor_2(this, &o); }
};
struct ScatterEntry {
    FixedStr key;
    ScatterEntry* next;
    __forceinline ScatterEntry(const FixedStr& k, ScatterEntry* n) : key(k), next(n) {}
};

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry* sentinel;

    // src: PC_PDB_2019 0x140bbffc0
    int SetAtIfNotPresent(ScatterEntry* entries, uint32_t hash, const FixedStr& key, const FixedStr& val, void* functor);
};

int ScatterTable::SetAtIfNotPresent(ScatterEntry* entries, uint32_t hash, const FixedStr& key, const FixedStr& val, void* functor) {
    (void)val;
    (void)functor;
    int result = 0;
    if (entries) {
        ScatterEntry* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            new (slot) ScatterEntry(key, sentinel);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry* cur = slot;
            const char* k = key.data;
            bool found = false;
            do {
                if (cur->key.data == k) {
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                result = -1;
            } else {
                ScatterEntry* spare = reinterpret_cast<ScatterEntry*>(BSTScatterTableKernel_GetNewEntry(this, entries));
                if (spare) {
                    uint32_t homeHash;
                    BSCRC32_GenerateCRC(&homeHash, reinterpret_cast<uint64_t>(slot->key.data), 0);
                    ScatterEntry* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        new (spare) ScatterEntry(key, slot->next);
                        slot->next = spare;
                    } else {
                        ScatterEntry* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry), slot, sizeof(ScatterEntry));
                        prev->next = spare;
                        new (slot) ScatterEntry(key, sentinel);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140bbffc0

// @f4 0x140bc02a0
// nsStartMenu_InputMapping::InputMappingCollector::InputMappingCollector   startmenu_inputmapping.cpp:34
namespace f4m_140bc02b0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
	unsigned char u18;
};



Object* nsStartMenu_InputMapping_InputMappingCollector_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned int auiArg2, unsigned __int64 auiArg3, unsigned char auiArg4)
{
	apThis->u0 = auiArg1;
	apThis->u8 = (unsigned int)auiArg2;
	apThis->u18 = (unsigned char)((unsigned char)auiArg4);
	apThis->u10 = auiArg3;
	return apThis;
}
}   // namespace f4m_140bc02b0

// @f4 0x140bc02c0
// nsStartMenu_InputMapping::RemapHandler::RemapHandler   startmenu_inputmapping.cpp:109
namespace f4m_140bc02d0 {
struct Object
{
	void** pVtable;
	volatile unsigned int u8;
	char pad0c[0x4];
	volatile unsigned __int64 u10;
	volatile unsigned __int64 u18;
	volatile unsigned __int64 u20;
	volatile unsigned int u28;
	char pad2c[0x14];
	volatile unsigned __int64 u40;
	volatile unsigned int u48;
};
extern void* DAT_142d26008[];

Object* nsStartMenu_InputMapping_RemapHandler_ctor(Object* apThis)
{
	apThis->u8 = 0xffffffff;
	apThis->pVtable = DAT_142d26008;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u40 = 0;
	apThis->u48 = 0;
	return apThis;
}
}   // namespace f4m_140bc02d0

// @f4 0x140bc0ea0
// nsStartMenu_InputMapping::RemapHandler::StartRemapMode   startmenu_inputmapping.cpp:115
namespace f4m_140bc0eb0 {
namespace Scaleform
{
class RefCountVImpl_140bc0eb0
{
public:
    void Scaleform_RefCountImpl_AddRef() throw();       // AddRef
    void* vtable;
    int32_t refCount;
};

namespace GFx
{
class Movie : public RefCountVImpl_140bc0eb0
{
public:
    void Release() throw();
    void* pad[2];
};

class Value
{
public:
    const Value& operator=(const Value& other) throw();

    void* pObjectInterface;     // 0x00
    uint32_t Type;              // 0x08
    uint64_t mValue;            // 0x10
    uint64_t DataAux;           // 0x18
};
}

template <class C>
class Ptr
{
public:
    Ptr& operator=(C* other) throw()
    {
        if (other)
            other->Scaleform_RefCountImpl_AddRef();
        if (pObject)
            pObject->Release();
        pObject = other;
        return *this;
    }

    C* pObject;
};
}

struct BSInputEventReceiver_140bc0eb0
{
    void* vtable;
    void* pad;
};

namespace nsStartMenu_InputMapping
{
class RemapHandler : public BSInputEventReceiver_140bc0eb0
{
public:
    void StartRemapMode(Scaleform::GFx::Movie& arMovie, Scaleform::GFx::Value& arMenuObj, const char* astrRemapEventName, Scaleform::GFx::Value& arEntryList);

    Scaleform::Ptr<Scaleform::GFx::Movie> spMoviePtr;   // 0x10
    const char* strRemapEventName;                      // 0x18
    Scaleform::GFx::Value EntryList;                    // 0x20
    Scaleform::GFx::Value MenuObj;                      // 0x40
};

// src: PC_PDB_2019 0x140bc0eb0
void RemapHandler::StartRemapMode(Scaleform::GFx::Movie& arMovie, Scaleform::GFx::Value& arMenuObj, const char* astrRemapEventName, Scaleform::GFx::Value& arEntryList)
{
    spMoviePtr = &arMovie;
    strRemapEventName = astrRemapEventName;
    EntryList = arEntryList;
    MenuObj = arMenuObj;
}
}
}   // namespace f4m_140bc0eb0

// @f4 0x140bc0f20
// nsStartMenu_InputMapping::RemapHandler::StopRemapMode   startmenu_inputmapping.cpp:124
namespace f4m_140bc0f30 {
namespace Scaleform
{
    template <class T>
    class Ptr
    {
    public:
        T* pObject;

        T* operator=(T* p)
        {
            if (p) p->AddRef();
            if (pObject) pObject->Release();
            pObject = p;
            return pObject;
        }
    };

    namespace GFx
    {
        class Movie
        {
        public:
            void AddRef();
            void Release();
        };

        class Value
        {
        public:
            enum ValueType
            {
                VT_Undefined = 0x00,
                VTC_ManagedBit = 0x40
            };

            class ObjectInterface
            {
            public:
                void ObjectRelease(Value* pval, void* pdata);
                void ObjectAddRef(Value* pval, void* pdata);
            };

            ObjectInterface* pObjectInterface;
            ValueType Type;
            void* mValue;
            uint64_t DataAux;

            Value() : pObjectInterface(0), Type(VT_Undefined) {}

            bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue);
                pObjectInterface = 0;
            }

            void ChangeType(ValueType type)
            {
                if (IsManagedValue())
                    ReleaseManagedValue();
                Type = type;
            }

            void SetUndefined()
            {
                ChangeType(VT_Undefined);
            }
        };
    }
}

namespace nsStartMenu_InputMapping
{
    class BSInputEventReceiver
    {
    public:
        uint64_t unk00;
        uint64_t unk08;
    };

    class RemapHandler : public BSInputEventReceiver
    {
    public:
        Scaleform::Ptr<Scaleform::GFx::Movie> spMoviePtr;
        const char* strRemapEventName;
        Scaleform::GFx::Value EntryList;
        Scaleform::GFx::Value MenuObj;

        void StopRemapMode();
    };

    // src: PC_PDB_2019 0x140bc0f30
    void RemapHandler::StopRemapMode()
    {
        if (spMoviePtr.pObject)
        {
            EntryList.SetUndefined();
            MenuObj.SetUndefined();
            spMoviePtr = nullptr;
        }
    }
}
}   // namespace f4m_140bc0f30

// @f4 0x142a8aeb0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a8aec0 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a8aec0

// @f4 0x142a8aee0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a8aef0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a8aef0

// @f4 0x142a8aef0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a8af00 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a8af00()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a8af00

// @f4 0x142a8af40
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a8af50 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a8af50

// @f4 0x142a8af50
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a8af60 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a8af60

// @f4 0x142a8af60
// nsStartMenu_InputMapping::`dynamic initializer for 'CurrentMappingsA''   startmenu_inputmapping.cpp:28
namespace f4m_142a8af70 {
void atexit_f(void (*)());
void nsStartMenu_InputMapping_destroy_CurrentMappingsA();

void nsStartMenu_InputMapping_init_CurrentMappingsA()
{
    atexit_f(nsStartMenu_InputMapping_destroy_CurrentMappingsA);
}
}   // namespace f4m_142a8af70

// @f4 0x142a8af70
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a8af80 {
extern uint8_t EmptyIdentifierSC_f[];
extern void* SubgraphIdentifier_ctor(void* object, void* value);

// Static initializer: constructs the global holder with a null value.
void SubgraphDataUtils_init_EmptyIdentifierSC()
{
    SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a8af80

// @f4 0x142a8af80
// nsStartMenu_InputMapping::`dynamic initializer for 'RemappingHandler_G''   startmenu_inputmapping.cpp:175
namespace f4m_142a8af90 {
void atexit_f(void (*)());
void nsStartMenu_InputMapping_destroy_RemappingHandler_G();

void nsStartMenu_InputMapping_init_RemappingHandler_G()
{
    atexit_f(nsStartMenu_InputMapping_destroy_RemappingHandler_G);
}
}   // namespace f4m_142a8af90

// @f4 0x142bd02b0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd02c0 {
struct HandleObject {
    virtual void Destroy();
    virtual void DeleteThis();

    long referenceState;

    void Release() {
        const uint32_t remaining = _InterlockedExchangeAdd(&referenceState, -1) - 1;
        if (!(remaining & 0x3ff)) {
            DeleteThis();
        }
    }
};

struct ObjectHandleSlot {
    HandleObject* object;
    uint32_t generation;
    uint32_t nextFreeSlot;
};

const int32_t HandleSlotCount = 1 << 21;
extern ObjectHandleSlot DAT_1438cd038[HandleSlotCount];

void destroy_HandleEntries() {
    int32_t index = HandleSlotCount - 1;
    ObjectHandleSlot* slot = DAT_1438cd038 + HandleSlotCount;
    do {
        HandleObject* object = (--slot)->object;
        if (object) {
            object->Release();
        }
    } while (--index >= 0);
}
}   // namespace f4m_142bd02c0

// @f4 0x142bd0310
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd0320 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd0320

// @f4 0x142bd0320
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd0330 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd0330

// @f4 0x142bd0330
// nsStartMenu_InputMapping::`dynamic atexit destructor for 'CurrentMappingsA''
namespace f4m_142bd0340 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143782460;
void BSTScatterTableBase_dtor(void *object);

void nsStartMenu_InputMapping_destroy_CurrentMappingsA() { BSTScatterTableBase_dtor(&DAT_143782460); }
}   // namespace f4m_142bd0340

// @f4 0x142bd0340
// nsStartMenu_InputMapping::`dynamic atexit destructor for 'RemappingHandler_G''
namespace f4m_142bd0350 {
extern uint32_t DAT_1437824b8;
extern uint32_t DAT_1437824d8;
extern void* DAT_1437824a0;
extern void* DAT_1437824b0;
extern void* DAT_1437824c0;
extern void* DAT_1437824d0;
extern void* DAT_1437824e0;

void Value_ObjectInterface_ObjectRelease(void* item, void** holder, void* context);
void GFx_Movie_Release(void* item);

void nsStartMenu_InputMapping_destroy_RemappingHandler_G()
{
    if (((uint8_t)(DAT_1437824d8 >> 6) & 1) != 0)
    {
        Value_ObjectInterface_ObjectRelease(DAT_1437824d0, &DAT_1437824d0, DAT_1437824e0);
        DAT_1437824d0 = 0;
    }

    uint32_t flags = DAT_1437824b8;
    DAT_1437824d8 = 0;

    if (((uint8_t)(flags >> 6) & 1) != 0)
    {
        Value_ObjectInterface_ObjectRelease(DAT_1437824b0, &DAT_1437824b0, DAT_1437824c0);
        DAT_1437824b0 = 0;
    }

    void* remaining = DAT_1437824a0;
    DAT_1437824b8 = 0;

    if (remaining != 0)
        GFx_Movie_Release(remaining);
}
}   // namespace f4m_142bd0350

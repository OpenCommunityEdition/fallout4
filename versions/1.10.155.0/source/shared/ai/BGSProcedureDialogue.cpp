#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <stdint.h>
#include "BSTArray.h"
#include <atomic>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x1406c81a0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1406c81b0 {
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
}   // namespace f4m_1406c81b0

// @f4 0x1406c81c0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1406c81d0 {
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
}   // namespace f4m_1406c81d0

// @f4 0x1406c8200
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_1406c8210 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1406c8210

// @f4 0x1406c8210
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406c8220 {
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
}   // namespace f4m_1406c8220

// @f4 0x1406c8260
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406c8270 {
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
}   // namespace f4m_1406c8270

// @f4 0x1406c82b0
// BGSProcedureDialogue::GetNumParamsExpected   bgsproceduredialogue.cpp:56
namespace f4m_1406c82c0 {
// src: RTTI .?AVBGSProcedureDialogue@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureDialogue {
public:
    virtual uint32_t BGSProcedureDialogue_GetNumParamsExpected();  // vtable slot 17
};

// Returns the constant 5 for this class.
uint32_t BGSProcedureDialogue::BGSProcedureDialogue_GetNumParamsExpected()
{
    return 5;
}
}   // namespace f4m_1406c82c0

// @f4 0x1406c82c0
// BGSProcedureDialogue::Process   bgsproceduredialogue.cpp:77
namespace f4m_1406c82d0 {
struct BGSProcedureDialogue;

struct ProcedureKey {
    void* key;
};

struct ProcedureSlot {
    ProcedureKey* keyHolder;
    void* value;
};

int Actor_GetProcessLevel(void* key);
int BGSProcedureDialogueExecState_ProcessHigh(void* value, ProcedureSlot* slot);
int BGSProcedureDialogueExecState_ProcessLow(void* value, ProcedureSlot* slot);

int BGSProcedureDialogue_Process(BGSProcedureDialogue* dialogue, ProcedureSlot* slot)
{
    ProcedureKey* keyHolder = slot->keyHolder;
    void* value = slot->value;
    void* key = keyHolder->key;
    int kind = Actor_GetProcessLevel(key);
    int result = kind;
    if (kind >= 0) {
        if (kind > 1) {
            if (kind <= 3) {
                return BGSProcedureDialogueExecState_ProcessLow(value, slot);
            }
        } else {
            result = BGSProcedureDialogueExecState_ProcessHigh(value, slot);
        }
    }
    return result;
}
}   // namespace f4m_1406c82d0

// @f4 0x1406c8320
// BGSProcedureDialogue::InitSDM   bgsproceduredialogue.cpp:63
namespace f4m_1406c8330 {
class BGSProcedureDialogue; // src: RTTI
class IProcedure;           // src: RTTI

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
typedef BSTDerivedCreator<BGSProcedureDialogue, IProcedure>     ProcedureDialogueCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName;
extern "C" uint64_t      autoRegBGSProcedureDialogue_f;
extern "C" uint32_t      DAT_145a050a8;
extern "C" void          InitSDM_2_destroy_autoRegBGSProcedureDialogue();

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

void RegisterProcedureDialogueFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName.Assign( "Dialogue" );

    if ( ( DAT_145a050a8 & 1 ) == 0 )
    {
        DAT_145a050a8 |= 1;
        void* self = new ( &autoRegBGSProcedureDialogue_f )
            AutoRegisterFactory<ProcedureDialogueCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC( &crc, BGSProcedureTyped_ProcedureTypeName.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash( table );
        }
        new ( &autoRegBGSProcedureDialogue_f ) AutoRegisterCreator<BGSProcedureDialogue, ProcedureFactoryManager>();
        atexit_f( &InitSDM_2_destroy_autoRegBGSProcedureDialogue );
    }
}
}   // namespace f4m_1406c8330

// @f4 0x1406c8450
// BGSProcedureDialogueExecState::~BGSProcedureDialogueExecState   bgsproceduredialogue.cpp:246
namespace f4m_1406c8460 {
struct Member14
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0xc];
	Member14 k14;
};
extern void* DAT_142cf0158[];
void BGSTopicSubtypeUnion_dtor(void* apThis);
extern void* DAT_142c49808[];

void BGSProcedureDialogueExecState_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142cf0158;
	BGSTopicSubtypeUnion_dtor(&apThis->k14);
	apThis->pVtable = DAT_142c49808;
}
}   // namespace f4m_1406c8460

// @f4 0x1406c8490
// BGSProcedureDialogueExecState::RecycleChildren   bgsproceduredialogue.cpp:253
namespace f4m_1406c84a0 {
// src: RTTI .?AVBGSProcedureDialogueExecState@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureDialogueExecState {
public:
    virtual void BGSProcedureDialogueExecState_RecycleChildren();  // vtable slot 2
    virtual void BGSProcedureDialogueExecState_InitLoadGame();  // vtable slot 8
};

// Does nothing in this class.
void BGSProcedureDialogueExecState::BGSProcedureDialogueExecState_RecycleChildren()
{
}
}   // namespace f4m_1406c84a0

// @f4 0x1406c84a0
// BGSProcedureDialogueExecState::Process   bgsproceduredialogue.cpp:94
namespace f4m_1406c84b0 {
extern "C" int Actor_GetProcessLevel(void* self);
extern "C" void BGSProcedureDialogueExecState_ProcessLow(void* self, void* arg);
extern "C" void BGSProcedureDialogueExecState_ProcessHigh(void* self, void* arg);

extern "C" void BGSProcedureDialogueExecState_Process(void* self, void* arg)
{
    void* vtable = *reinterpret_cast<void**>(arg);
    void* obj = *reinterpret_cast<void**>(vtable);
    int result = Actor_GetProcessLevel(obj);
    if (result < 0) {
        return;
    }
    if (result > 1) {
        if (result > 3) {
            return;
        }
        BGSProcedureDialogueExecState_ProcessLow(self, arg);
        return;
    }
    BGSProcedureDialogueExecState_ProcessHigh(self, arg);
}
}   // namespace f4m_1406c84b0

// @f4 0x1406c8500
// BGSProcedureDialogueExecState::SaveGame   bgsproceduredialogue.cpp:262
namespace f4m_1406c8510 {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// src: RTTI (Actor)
class Actor : public TESForm, public BSHandleRefObject
{
};

// src: symbol map (BSPointerHandle<Actor>)
struct ActorHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer(ActorHandle& handle, Actor*& actor);

// src: reasoned name (counted actor pointer returned by a handle lookup)
struct ActorPointer
{
    Actor* m_pointer;
};

// src: reasoned name (resolves an actor handle to a counted pointer)
inline ActorPointer LookupActor(const ActorHandle& h)
{
    ActorHandle handle = h;
    ActorPointer actor;
    actor.m_pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(handle, actor.m_pointer);
    return actor;
}

// src: symbol map (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveString(const char* string, uint32_t flags);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 8) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                const T copy = value;
                const uint32_t size = m_size + sizeof(T);
                if (size > m_capacity)
                    ExpandBuffer(size);
                *(T*)(m_buffer + m_size) = copy;
                m_size = size;
            }
        }
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t pad18[0x30 - 0x18];
};

class CustomActorPackageData;

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    volatile long m_refCount;   // 08
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
struct BSTSmartPointer
{
    BSTSmartPointer(const BSTSmartPointer& other) : m_pointer(other.m_pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamWrite)
class BSPathingStreamWrite
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    // src: reasoned name (slot 12, writes a pathing request smart pointer)
    virtual void WriteRequest(const BSTSmartPointer<BSPathingRequest>& request);
};

// src: symbol map (PathingStreamSaveGame); constructor and destructor are out of line
struct PathingStreamSaveGame
{
    void PathingStreamSaveGame_ctor(BGSSaveGameBuffer* buffer);                // constructor
    void PathingStreamSaveGame_dtor();                                         // destructor

    BSPathingStreamWrite& Stream() { return *reinterpret_cast<BSPathingStreamWrite*>(this); }

    void* m_vtable;                 // 00
    BGSSaveGameBuffer* m_buffer;    // 08
};

// src: RTTI (IAIWorldLocation)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    // src: reasoned name (slot 23, the type name saved before the location)
    virtual const BSFixedString& GetSaveTypeName() const;
    virtual void SaveGame(BGSSaveFormBuffer* buffer) const;       // slot 24
};

// src: PC_PDB_2019 (BGSTopicSubtypeUnion)
class BGSTopicSubtypeUnion
{
public:
    void SaveGame(BGSSaveFormBuffer* buffer);

    uint8_t pad00[0x8];
};

// src: PC_PDB_2019 (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);   // slot 6
};

// src: RTTI (BGSProcedureDialogueExecState); the layout is reasoned from this function
class BGSProcedureDialogueExecState : public IProcedureTreeExecState
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);

    // src: reasoned name (saves the form ID of the actor behind a handle)
    static void SaveActor(BGSSaveFormBuffer* buffer, const ActorHandle& handle)
    {
        ActorPointer actor = LookupActor(handle);
        buffer->SaveFormID(actor.m_pointer, 0);
        if (actor.m_pointer)
            actor.m_pointer->DecRefHandle();
    }

    float fTimer;                           // 08
    ActorHandle hSpeaker;                   // 0c
    ActorHandle hTarget;                    // 10
    BGSTopicSubtypeUnion TopicSelection;    // 14
    bool bStarted;                          // 1c
};

// src: PC_PDB_2019 0x1406c8510
void BGSProcedureDialogueExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*)
{
    apSaveGameBuffer->Write(fTimer);
    SaveActor(apSaveGameBuffer, hSpeaker);
    SaveActor(apSaveGameBuffer, hTarget);
    TopicSelection.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(bStarted);
}
}   // namespace f4m_1406c8510

// @f4 0x1406c8630
// BGSProcedureDialogueExecState::LoadGame   bgsproceduredialogue.cpp:273
namespace f4m_1406c8640 {
struct Object;

struct Member8_Object
{
	char data[0x4];
};

struct Memberc_Object
{
	char data[0x4];
};

struct Member10_Object
{
	char data[0x4];
};

struct Member14_Object
{
	char data[0x8];
};

struct Member1c_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	Memberc_Object kc;
	Member10_Object k10;
	Member14_Object k14;
	Member1c_Object k1c;
};

void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);
void BGSLoadGameBuffer_LoadFormID(unsigned __int64, void*);
void BGSTopicSubtypeUnion_LoadGame(void*, unsigned __int64);

void BGSProcedureDialogueExecState_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k8, 4, 4);
	BGSLoadGameBuffer_LoadFormID(auiArg1, &apThis->kc);
	BGSLoadGameBuffer_LoadFormID(auiArg1, &apThis->k10);
	BGSTopicSubtypeUnion_LoadGame(&apThis->k14, auiArg1);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k1c, 1, 1);
}
}   // namespace f4m_1406c8640

// @f4 0x1406c86a0
// BGSProcedureDialogueExecState::InitLoadGame   bgsproceduredialogue.cpp:284
namespace f4m_1406c86b0 {
// src: RTTI .?AVBGSProcedureDialogueExecState@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureDialogueExecState {
public:
    virtual void BGSProcedureDialogueExecState_RecycleChildren();  // vtable slot 2
    virtual void BGSProcedureDialogueExecState_InitLoadGame();  // vtable slot 8
};

// Does nothing in this class.
void BGSProcedureDialogueExecState::BGSProcedureDialogueExecState_InitLoadGame()
{
}
}   // namespace f4m_1406c86b0

// @f4 0x1406c86b0
// BGSProcedureDialogueExecState::ProcessHigh   bgsproceduredialogue.cpp:122
namespace f4m_1406c86c0 {
extern const unsigned BSUntypedPointerHandle_hNull;
class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() throw() {
    unsigned remaining =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class AIProcess {
public:
  void SetTalkingtoPC(bool);
};
class BGSScene;
class BSFadeNode {
public:
  bool IsFullyVisible() const;
};
class NiAVObject {
public:
  struct Methods {
    void *objectMethods[6];
    BSFadeNode *(*AsFadeNode)(NiAVObject *);
  } *methods;
  char objectState[0x108 - 8];
  unsigned long long m_uFlags;
  bool TestFlag(unsigned bit) const { return ((m_uFlags >> bit) & 1) != 0; }
  BSFadeNode *GetFadeNode() {
    return TestFlag(14) ? methods->AsFadeNode(this) : 0;
  }
};
class Actor : public TESObjectREFR {
public:
  char actorData[0x300 - 0x30];
  AIProcess *pCurrentProcess;
  struct Methods {
    void *referenceMethods[92];
    BGSScene *(*GetCurrentScene)(const Actor *);
    void *dialogueMethods[4];
    void (*StopCurrentDialogue)(Actor *, bool);
    void *visualMethods[42];
    NiAVObject *(*Get3D)(const Actor *);
    void *actorMethods[105];
    void (*EndDialogue)(Actor *);
  };
  const Methods *methods() const {
    return *reinterpret_cast<const Methods *const *>(this);
  }
  bool IsKnockedOut() const;
  bool GetGhost() const;
};
class PlayerCharacter : public Actor {
public:
  char playerData[0xdfd - 0x308];
  unsigned char : 4;
  unsigned char bGreetingPlayer : 1;
  char controlState[2];
  unsigned char : 6;
  unsigned char bSayingHello : 1;
  bool IsImportantConversationRunning();
  bool GetCanForceGreet();
};
class MenuTopicManager {
public:
  char topicState[0x4c];
  bool bMenuOpen;
};
class TESTopicInfo;
class BGSTopicSubtypeUnion {
public:
  unsigned eMode, eGeneralTopicSubtype;
  bool IsForceGreet() const {
    return eMode == 1 && eGeneralTopicSubtype == 0x58;
  }
  TESTopicInfo *GetTopicInfo(TESObjectREFR *, TESObjectREFR *, bool &) const;
};
class TaskQueueInterface {
public:
  void QueueActorGreetPlayer(Actor &, TESTopicInfo *);
};
extern TaskQueueInterface *TaskQueueInterface_pInstance;
extern MenuTopicManager *DAT_1458ceb30;
extern PlayerCharacter *pPlayer;
extern unsigned hPlayer;
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  explicit NiPointer(T *object) : m_pObject(object) {
    if (object)
      object->IncRefCount();
  }
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(BSUntypedPointerHandle_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut);
};
// @f4-second-body 0x140023740
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorHandles;

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
class BGSProcessContext {
public:
  struct Data {
    Actor *pActor;
    char packageData[0x28 - 8];
    float fDeltaTime;
  } *pData;
  void BGSProcessContext_SetNodeSucceeded();
};
class BGSProcedureDialogueExecState {
public:
  void *methods;
  float fEventWaitTimer;
  ActorHandle hInitiatingActor, hTargetActor;
  BGSTopicSubtypeUnion TopicSelection;
  bool bCompleted;

protected:
  void ProcessHigh(BGSProcessContext &arContext) throw();
};
// src: PC_PDB_2019 0x1406c86c0
void BGSProcedureDialogueExecState::ProcessHigh(
    BGSProcessContext &arContext) throw() {
  Actor *actor = arContext.pData->pActor;
  if (!actor->pCurrentProcess)
    return;
  if (bCompleted) {
    arContext.BGSProcessContext_SetNodeSucceeded();
    return;
  }
  if (hInitiatingActor.iBits != hPlayer &&
      hTargetActor.iBits != hPlayer) {
    bool finish = false;
    if (fEventWaitTimer < 0)
      finish = true;
    else {
      NiPointer<Actor> spactor;
      ActorHandles::GetSmartPointer(hInitiatingActor, spactor);
      NiPointer<Actor> sptarget;
      ActorHandles::GetSmartPointer(hTargetActor, sptarget);
      if (!spactor || !sptarget)
        finish = true;
      else if (!actor->methods()->GetCurrentScene(actor))
        fEventWaitTimer -= arContext.pData->fDeltaTime;
    }
    if (finish) {
      bCompleted = true;
      actor->methods()->EndDialogue(actor);
      arContext.BGSProcessContext_SetNodeSucceeded();
    }
  } else {
    bool bdispositionFailure = false;
    actor->pCurrentProcess->SetTalkingtoPC(true);
    TESTopicInfo *info = 0;
    if (!TopicSelection.IsForceGreet())
      info = TopicSelection.GetTopicInfo(actor, pPlayer,
                                         bdispositionFailure);
    actor->pCurrentProcess->SetTalkingtoPC(false);
    if (!DAT_1458ceb30->bMenuOpen && !pPlayer->bSayingHello &&
        !pPlayer->IsImportantConversationRunning() &&
        !pPlayer->bGreetingPlayer) {
      actor->methods()->EndDialogue(actor);
      BSFadeNode *fade = actor->methods()->Get3D(actor)
                             ? actor->methods()->Get3D(actor)->GetFadeNode()
                             : 0;
      if ((!actor->IsKnockedOut() && pPlayer->GetCanForceGreet() &&
           fade && fade->IsFullyVisible()) ||
          actor->GetGhost()) {
        bCompleted = true;
        arContext.BGSProcessContext_SetNodeSucceeded();
        actor->methods()->StopCurrentDialogue(actor, false);
        TaskQueueInterface_pInstance->QueueActorGreetPlayer(*actor, info);
      }
    }
  }
}
}   // namespace f4m_1406c86c0

// @f4 0x1406c8a50
// <lambda_9b5fd98075d40ae4555eee0971ebf985>::operator()   aiprocess.h:1380
namespace f4m_1406c8a60 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_9b5fd980_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_1406c8a60

// @f4 0x1406c8a80
// <lambda_c55c6dc34fb0f68ce71427968a22524c>::operator()   aiprocess.h:1395
namespace f4m_1406c8a90 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_c55c6dc3_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_1406c8a90

// @f4 0x1406c8aa0
// UnitTestBGSProcedureDialogue   bgsproceduredialogue.cpp:292
namespace f4m_1406c8ab0 {
struct BSFixedString_1406c8ab0 {
    const char* data;
};

struct _Obj_1406c8ab0 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_1406c8ab0 {
    void** vtbl;
    _Obj_1406c8ab0* GetObj() {
        typedef _Obj_1406c8ab0* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_1406c8ab0 {
    const char* key;
    _Val_1406c8ab0* val;
    _Entry_1406c8ab0* next;
};

extern "C" {
    extern BSFixedString_1406c8ab0 BGSProcedureTyped_ProcedureTypeName;
    void BSCRC32_GenerateCRC(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_1406c8ab0 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_1406c8ab0* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_1406c8ab0* entries;

    _Entry_1406c8ab0* Find(uint32_t h, const BSFixedString_1406c8ab0& key) {
        _Entry_1406c8ab0* res = 0;
        if (entries) {
            _Entry_1406c8ab0* cur = &entries[h & (capacity - 1)];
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

extern "C" _Table_1406c8ab0* BSTSingletonImplicit_QInstance();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry_1406c8ab0() {
    _Table_1406c8ab0* tbl = BSTSingletonImplicit_QInstance();
    const BSFixedString_1406c8ab0& k = BGSProcedureTyped_ProcedureTypeName;
    uint32_t h;
    BSCRC32_GenerateCRC(&h, k.data, 0);
    _Entry_1406c8ab0* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_1406c8ab0* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace f4m_1406c8ab0

// @f4 0x1406c8b60
// <lambda_98851a3bf97443607259bbbeb19f287d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406c8b70 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_98851a3b_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406c8b70

// @f4 0x1406c8be0
// <lambda_311b96637c64863886d8c82df075ed0c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406c8bf0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_311b9663_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406c8bf0

// @f4 0x1406c8c90
// <lambda_16eafc96d6f21a4a65067c910f6ea5ee>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406c8ca0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_16eafc96_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406c8ca0

// @f4 0x1406c8cb0
// <lambda_16eafc96d6f21a4a65067c910f6ea5ee>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406c8cc0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_16eafc96(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406c8cc0

// @f4 0x1406c8d00
// <lambda_3a83403417fa97a99d76fcd8c12b04c3>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406c8d10 {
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

bool lambda_3a834034_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406c8d10

// @f4 0x1406c8d50
// <lambda_3a83403417fa97a99d76fcd8c12b04c3>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406c8d60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3a834034(ManagedObject* const& object)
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
}   // namespace f4m_1406c8d60

// @f4 0x1406c8dd0
// <lambda_af0710db1387e29a8ea52d771b70e681>::operator()   aiprocess.h:1441
namespace f4m_1406c8de0 {
class TESForm;
class FormEntryArray;

struct FormEntry1406c8de0 {
    TESForm* form;
};

struct FormTypeCollector1406c8de0 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_Add(FormEntryArray* output, const FormEntry1406c8de0* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_1406c8de0(FormTypeCollector1406c8de0* collector, const FormEntry1406c8de0& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_1406c8de0

// @f4 0x1406c8e10
// <lambda_66ede129be497b679da812323ecfc184>::operator()   aiprocess.h:1453
namespace f4m_1406c8e20 {
void BSTArray_Add_2(void* apArg1);

int lambda_66ede129_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_1406c8e20

// @f4 0x1406c8e50
// <lambda_4cebe8e364ea02ae33c90ed9b6d2275a>::operator()   aiprocess.h:1441
namespace f4m_1406c8e60 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_4cebe8e3_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406c8e60

// @f4 0x1406c8e80
// AutoRegisterCreator<BGSProcedureDialogue,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterCreator<BGSProcedureDialogue,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >   bstcreatefactory.h:124
namespace f4m_1406c8e90 {
// Constructor of the auto-registering creator for the dialogue AI procedure: registers the creator with the procedure
// factory manager under its name.  src: RTTI (class and vtable names)

class IProcedure;            // src: RTTI
class BGSProcedureDialogue;  // src: RTTI
class BSFixedString;         // src: RTTI

template <class Base>
class __declspec(novtable) IBSTCreator  // src: RTTI
{
public:
	virtual Base* Create();
};

template <class Derived, class Base>
struct BSTDerivedCreator;  // src: RTTI

template <class Key, class Base, int SIZE>
class BSTCreateFactoryManager  // src: RTTI
{
public:
	struct CreatorMap
	{
		void BSTScatterTableBase_SetAtImpl(const Key& a_key, IBSTCreator<Base>* const& a_creator);  // insert
	};

	static BSTCreateFactoryManager* BSTSingletonImplicit_QInstance();  // the singleton

	uint64_t unk00;       // 00
	CreatorMap creators;  // 08
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 0x100> ProcedureFactoryManager;

template <class Creator, class Manager>
class AutoRegisterFactory : public IBSTCreator<IProcedure>  // src: RTTI
{
public:
	AutoRegisterFactory(const BSFixedString& a_name)
	{
		IBSTCreator<IProcedure>* creator = this;
		Manager::BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(a_name, creator);
	}

	virtual IProcedure* Create();
};

template <class T, class Manager>
class AutoRegisterCreator : public AutoRegisterFactory<BSTDerivedCreator<T, IProcedure>, Manager>  // src: RTTI
{
public:
	AutoRegisterCreator(const BSFixedString& a_name);

	virtual IProcedure* Create();
};

template <>
AutoRegisterCreator<BGSProcedureDialogue, ProcedureFactoryManager>::AutoRegisterCreator(const BSFixedString& a_name) :
	AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogue, IProcedure>, ProcedureFactoryManager>(a_name)
{
}
}   // namespace f4m_1406c8e90

// @f4 0x1406c8ed0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogue,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogue,IProcedure>,B   bstfactory.h:205
namespace f4m_1406c8ee0 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf2980;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf2980;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406c8ee0

// @f4 0x1406c8f30
// BGSProcedureTyped<BGSProcedureBase,&kProcedureDialogueParamTypes>::BGSProcedureTyped<BGSProcedureBase,&kProcedureDialogueParamTypes>
namespace f4m_1406c8f40 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureDialogueParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_1406c8f40 {
    ParamArray_1406c8f40()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~ParamArray_1406c8f40();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_1406c8f40 {
    ParamList_1406c8f40() { flag = false; }

    ParamArray_1406c8f40 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_1406c8f40  params;  // 08
    uint32_t             unk28;   // 28
    uint64_t             unk30;   // 30
};

// A procedure with a fixed table of parameter types.  src: RTTI
template <class Base, const BGSProcedureParamInfo* PARAMS>
class BGSProcedureTyped : public Base {
public:
    BGSProcedureTyped();
    virtual ~BGSProcedureTyped();
};

template <class Base, const BGSProcedureParamInfo* PARAMS>
BGSProcedureTyped<Base, PARAMS>::BGSProcedureTyped()
{
}

template BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueParamTypes>::BGSProcedureTyped();
}   // namespace f4m_1406c8f40

// @f4 0x1406c8f90
// BGSProcedureDialogue::BGSProcedureDialogue   bgsproceduredialogue.h:51
namespace f4m_1406c8fa0 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureDialogue)

struct BGSProcedureParamInfo
{
    const char* name;
    uint32_t type;
};


void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

struct BGSProcedureBaseArray
{
    BGSProcedureBaseArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BGSProcedureBaseUnknown28
{
    BGSProcedureBaseUnknown28() : count(0), data(0) {}

    uint32_t count;
    void* data;
};

class BGSProcedureBase
{
public:
    BGSProcedureBase() : unknown20(false)
    {
    }
    virtual ~BGSProcedureBase();

    BGSProcedureBaseArray unknown08;
    bool unknown20;
    BGSProcedureBaseUnknown28 unknown28;
};

// src: RTTI
class BGSProcedureDialogue : public BGSProcedureBase
{
public:
    BGSProcedureDialogue();
};

BGSProcedureDialogue::BGSProcedureDialogue()
{
}
}   // namespace f4m_1406c8fa0

// @f4 0x1406c9040
// AutoRegisterCreator<BGSProcedureDialogue,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_1406c9050 {
class IProcedure;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureDialogue, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterCreator_BGSProcedureDialogue_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406c9050

// @f4 0x1406c9090
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogue,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_1406c90a0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49d38;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49d38;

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
}   // namespace f4m_1406c90a0

// @f4 0x1406c90e0
// BGSPackageDataTypeCheck<BGSPackageDataTopic,BGSPackageDataTopic>::`scalar deleting destructor'
namespace f4m_1406c90f0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49858;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSPackageDataTypeCheck_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49858;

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
}   // namespace f4m_1406c90f0

// @f4 0x1406c9130
// BGSProcedureTyped<BGSProcedureBase,&kProcedureDialogueParamTypes>::`scalar deleting destructor'
namespace f4m_1406c9140 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSProcedureBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTyped_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSProcedureBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1406c9140

// @f4 0x1406c9190
// BSTDerivedCreator<BGSProcedureDialogue,IProcedure>::`scalar deleting destructor'
namespace f4m_1406c91a0 {
class IProcedure;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureDialogue, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureDialogue_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406c91a0

// @f4 0x1406c91e0
// BGSProcedureDialogue::`scalar deleting destructor'
namespace f4m_1406c91f0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142cf27e8[];

struct DialogueProcedure
{
    const void* const* dispatch;
};

void BGSProcedureBase_dtor(DialogueProcedure* procedure);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

DialogueProcedure* BGSProcedureDialogue_scalar_deleting_destructor(DialogueProcedure* procedure, unsigned int flags)
{
    procedure->dispatch = DAT_142cf27e8;
    BGSProcedureBase_dtor(procedure);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, procedure, false);
    }
    return procedure;
}
}   // namespace f4m_1406c91f0

// @f4 0x1406c92e0
// BSTDerivedCreator<BGSProcedureDialogue,IProcedure>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_1406c92f0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void BSTDerivedCreator_Destroy(void*, IProcedure* product)
{
    delete product;
}
}   // namespace f4m_1406c92f0
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406c9300
// BGSPackageDataTypeCheck<BGSPackageDataTopic,BGSPackageDataTopic>::GetDefaultTypeName   ipackagedata.h:148
namespace f4m_1406c9310 {
// src: reasoned name

extern unsigned char BGSPackageDataTopic_Type[];

void* BGSPackageDataTypeCheck_GetDefaultTypeName()
{
    return BGSPackageDataTopic_Type;
}
}   // namespace f4m_1406c9310

// @f4 0x1406c9310
// BGSProcedureTyped<BGSProcedureBase,&kProcedureDialogueParamTypes>::GetParamRequired   bgsprocedure.h:354
namespace f4m_1406c9320 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureDialogueParamTypes_f[];

uint8_t BGSProcedureTyped_GetParamRequired(const void*, uint32_t index)
{
    return kProcedureDialogueParamTypes_f[index].type;
}
}   // namespace f4m_1406c9320

// @f4 0x1406c9330
// PlayerCharacter::GetPlayerGreetFlag   playercharacter.h:801
namespace f4m_1406c9340 {
struct Flags
{
	char pad00[0xdfd];
	unsigned char ucLow : 4;
	unsigned char ucField : 1;
};

bool PlayerCharacter_GetPlayerGreetFlag(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_1406c9340

// @f4 0x1406c9340
// BGSPackageDataTypeCheck<BGSPackageDataTopic,BGSPackageDataTopic>::GetTypeName   ipackagedata.h:143
namespace f4m_1406c9350 {
// src: reasoned name

extern unsigned char BGSPackageDataTopic_Type[];

void* BGSPackageDataTypeCheck_GetTypeName()
{
    return BGSPackageDataTopic_Type;
}
}   // namespace f4m_1406c9350

// @f4 0x1406c9350
// BSFadeNode::IsFullyVisible   bsfadenode.h:163
namespace f4m_1406c9360 {
// src: PC_PDB_2019 0x1406c9360
// BSFadeNode::IsFullyVisible
// Original source file: Shared/AI/BGSProcedureDialogue.cpp
//
// A fade node is fully visible when it carries the always-visible flag, when the engine-wide fade
// system is switched off (the global in BSFadeNode_bFadeEnabled), or when it has faded all the way in, that is
// when its current fade has reached the threshold in DAT_142c48d60.

extern "C" uint8_t BSFadeNode_bFadeEnabled;    // fade system enabled
extern "C" float DAT_142c48d60;      // fade level counted as fully visible

// The fade node's own state, on top of the NiNode it extends: the object flags at 0x108 and the
// per-frame fade bookkeeping from 0x1A0.
class BSFadeNode
{
public:
	uint8_t pad000[0x108];
	unsigned long long uiFlags;      // 0x108
	uint8_t pad110[0x1A0 - 0x110];
	float fCurrentFade;              // 0x1A0

	bool IsFullyVisible() const;
};

bool BSFadeNode::IsFullyVisible() const
{
	unsigned long long u = uiFlags >> 15;
	if (((unsigned char)u) & 1)
		return true;
	if (BSFadeNode_bFadeEnabled) {
		if (DAT_142c48d60 > fCurrentFade)
			return false;
	}
	return true;
}
}   // namespace f4m_1406c9360

// @f4 0x1406c9380
// BGSProcedureTyped<BGSProcedureBase,&kProcedureDialogueParamTypes>::QExpectedParamName   bgsprocedure.h:342
namespace f4m_1406c9390 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureDialogueParamTypes_f[];

const char* BGSProcedureTyped_QExpectedParamName(const void*, uint32_t index)
{
    return kProcedureDialogueParamTypes_f[index].name;
}
}   // namespace f4m_1406c9390

// @f4 0x1406c93a0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureDialogueParamTypes>::QExpectedParamType   bgsprocedure.h:336
namespace f4m_1406c93b0 {
extern "C" {
    extern void* DAT_14373c168[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamType(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return DAT_14373c168[index];
}
}   // namespace f4m_1406c93b0

// @f4 0x1406c93c0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureDialogueParamTypes>::QExpectedParamTypeName   bgsprocedure.h:348
namespace f4m_1406c93d0 {
// BGSProcedureTyped_QExpectedParamTypeName: calls virtual function 1 of the object in entry a_index of the table DAT_14373c168.
// src: reasoned (name unknown)
class Inner_1406c93d0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_1406c93d0 {
    Inner_1406c93d0* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_1406c93d0 DAT_14373c168[];

struct Object_1406c93d0 {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName(uint32_t a_index);
};

void Object_1406c93d0::BGSProcedureTyped_QExpectedParamTypeName(uint32_t a_index)
{
    DAT_14373c168[a_index].object->Unk01();
}
}   // namespace f4m_1406c93d0

// @f4 0x1406c93e0
// BGSPackageDataTypeCheck<BGSPackageDataTopic,BGSPackageDataTopic>::QInstanceS   ipackagedata.h:153
namespace f4m_1406c93f0 {
extern "C" void atexit_f(void* self);
extern "C" void* DAT_142cf2910;
extern "C" uint32_t DAT_145a050b8;
extern "C" void* DAT_145a050b0;
extern "C" void* QInstanceS_2_destroy_Instance;

extern "C" void* BGSPackageDataTypeCheck_QInstanceS()
{
    uint32_t flags = DAT_145a050b8;
    if ((flags & 1) == 0) {
        DAT_145a050b8 = flags | 1;
        DAT_145a050b0 = &DAT_142cf2910;
        atexit_f(&QInstanceS_2_destroy_Instance);
    }
    return &DAT_145a050b0;
}
}   // namespace f4m_1406c93f0

// @f4 0x1406c9430
// BGSProcedureTyped<BGSProcedureBase,&kProcedureDialogueParamTypes>::QType   bgsprocedure.h:313
namespace f4m_1406c9440 {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureDialogueParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueParamTypes> {
public:
    virtual const BSFixedString& BGSProcedureTyped_QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueParamTypes>::BGSProcedureTyped_QType() const
{
    return BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_1406c9440

// @f4 0x1406c9440
// BGSProcedureTyped<BGSProcedureBase,&kProcedureDialogueParamTypes>::QTypeS   bgsprocedure.h:314
namespace f4m_1406c9450 {
// src: reasoned name

extern unsigned char BGSProcedureTyped_ProcedureTypeName[];

void* BGSProcedureTyped_QTypeS()
{
    return BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_1406c9450

// @f4 0x142a586a0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a586b0 {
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
}   // namespace f4m_142a586b0

// @f4 0x142a586d0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a586e0 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a586e0

// @f4 0x142a586e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a586f0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a586f0

// @f4 0x142a586f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a58700 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a58700

// @f4 0x142a58700
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a58710 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a58710

// @f4 0x142a58710
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a58720 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a58720

// @f4 0x142a58720
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDialogueParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a58730 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName();
extern uint64_t BGSProcedureTyped_ProcedureTypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName() {
    BSFixedString_ctor_2(&BGSProcedureTyped_ProcedureTypeName);
    atexit_f(destroy_ProcedureTypeName);
}
}   // namespace f4m_142a58730

// @f4 0x142a58740
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a58750 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName_2();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_2;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName_2() {
    BSFixedString_ctor_2(&BGSProcedureTyped_ProcedureTypeName_2);
    atexit_f(destroy_ProcedureTypeName_2);
}
}   // namespace f4m_142a58750

// @f4 0x142a58760
// `dynamic initializer for 'BGSTypedItem<BGSProcedureDialogueExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a58770 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName();
extern uint64_t BGSTypedItem_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName);
    atexit_f(destroy_TypeName);
}
}   // namespace f4m_142a58770

// @f4 0x142a58780
// `dynamic initializer for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a58790 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_2();
extern uint64_t BGSTypedItem_TypeName_2;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_2() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_2);
    atexit_f(destroy_TypeName_2);
}
}   // namespace f4m_142a58790

// @f4 0x142a587a0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''   bgstypeditem.h:57
namespace f4m_142a587b0 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_3();
extern uint64_t BGSTypedItem_TypeName_3;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_3() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_3);
    atexit_f(destroy_TypeName_3);
}
}   // namespace f4m_142a587b0

// @f4 0x142a587c0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a587d0 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_4();
extern uint64_t BGSTypedItem_TypeName_4;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_4() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_4);
    atexit_f(destroy_TypeName_4);
}
}   // namespace f4m_142a587d0

// @f4 0x142a587e0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a587f0 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_5();
extern uint64_t BGSTypedItem_TypeName_5;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_5() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_5);
    atexit_f(destroy_TypeName_5);
}
}   // namespace f4m_142a587f0

// @f4 0x142a58800
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a58810 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_6();
extern uint64_t BGSTypedItem_TypeName_6;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_6() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_6);
    atexit_f(destroy_TypeName_6);
}
}   // namespace f4m_142a58810

// @f4 0x142a58820
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a58830 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_7();
extern uint64_t BGSTypedItem_TypeName_7;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_7() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_7);
    atexit_f(destroy_TypeName_7);
}
}   // namespace f4m_142a58830

// @f4 0x142a58840
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a58850 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_8();
extern uint64_t BGSTypedItem_TypeName_8;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_8() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_8);
    atexit_f(destroy_TypeName_8);
}
}   // namespace f4m_142a58850

// @f4 0x142a58860
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a58870 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_9();
extern uint64_t BGSTypedItem_TypeName_9;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_9() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_9);
    atexit_f(destroy_TypeName_9);
}
}   // namespace f4m_142a58870

// @f4 0x142a58880
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a58890 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_10();
extern uint64_t BGSTypedItem_TypeName_10;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_10() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_10);
    atexit_f(destroy_TypeName_10);
}
}   // namespace f4m_142a58890

// @f4 0x142a588a0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a588b0 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_11();
extern uint64_t BGSTypedItem_TypeName_11;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_11() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_11);
    atexit_f(destroy_TypeName_11);
}
}   // namespace f4m_142a588b0

// @f4 0x142a588c0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a588d0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a588d0

// @f4 0x142a588e0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a588f0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a588f0

// @f4 0x142a58900
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a58910 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a58910

// @f4 0x142a58910
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a58920 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a58920

// @f4 0x142a58930
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a58940 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a58940

// @f4 0x142a58950
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a58960 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a58960

// @f4 0x142a58970
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a58980 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a58980

// @f4 0x142a58990
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a589a0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a589a0

// @f4 0x142a589b0
// `dynamic initializer for 'kProcedureDialogueParamTypes''   bgsproceduredialogue.cpp:45
namespace f4m_142a589c0 {
extern const char* DAT_14373c178;
extern const char* DAT_14373c190;
extern const char* DAT_14373c1a8;
extern const char* DAT_14373c1c0;
extern int DAT_1458cd1b0;
extern int DAT_1458cd1c0;
extern int DAT_145a050b8;
extern unsigned char DAT_142c49c98[];
extern unsigned char DAT_142c49cc8[];
extern unsigned char DAT_142cf2910[];
extern unsigned char DAT_14373c170;
extern unsigned char DAT_14373c188;
extern unsigned char DAT_14373c1a0;
extern unsigned char DAT_14373c1b8;
extern unsigned char DAT_14373c1d0;
extern void* DAT_14373c168;
extern void* DAT_14373c180;
extern void* DAT_14373c198;
extern void* DAT_14373c1b0;
extern void* DAT_14373c1c8;
extern void* DAT_1458cd1a8;
extern void* DAT_1458cd1b8;
extern void* DAT_145a050b0;
void* atexit_f(void (*)());
void QInstanceS_2_destroy_Instance_2();
void QInstanceS_2_destroy_Instance_3();
void QInstanceS_2_destroy_Instance_4();

void init_kProcedureDialogueParamTypes()
{
    if ((DAT_145a050b8 & 1) == 0)
    {
        DAT_145a050b8 = DAT_145a050b8 | 1;
        DAT_145a050b0 = DAT_142cf2910;
        atexit_f(QInstanceS_2_destroy_Instance_4);
    }
    DAT_14373c170 = 1;
    DAT_14373c168 = &DAT_145a050b0;
    DAT_14373c178 = "Target";
    if ((DAT_1458cd1b0 & 1) == 0)
    {
        DAT_1458cd1b0 = DAT_1458cd1b0 | 1;
        DAT_1458cd1a8 = DAT_142c49c98;
        atexit_f(QInstanceS_2_destroy_Instance_3);
    }
    DAT_14373c188 = 1;
    DAT_14373c180 = &DAT_1458cd1a8;
    DAT_14373c190 = "FinishSpeaking";
    if ((DAT_1458cd1c0 & 1) == 0)
    {
        DAT_1458cd1b8 = DAT_142c49cc8;
        DAT_1458cd1c0 = DAT_1458cd1c0 | 1;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    DAT_14373c1a0 = 1;
    DAT_14373c198 = &DAT_1458cd1b8;
    DAT_14373c1a8 = "LookAtTarget";
    if ((DAT_1458cd1c0 & 1) == 0)
    {
        DAT_1458cd1b8 = DAT_142c49cc8;
        DAT_1458cd1c0 = DAT_1458cd1c0 | 1;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    DAT_14373c1b0 = &DAT_1458cd1b8;
    DAT_14373c1b8 = 1;
    DAT_14373c1c0 = "ForceSubtitle";
    if ((DAT_1458cd1c0 & 1) == 0)
    {
        DAT_1458cd1b8 = DAT_142c49cc8;
        DAT_1458cd1c0 = DAT_1458cd1c0 | 1;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    DAT_14373c1c8 = &DAT_1458cd1b8;
    DAT_14373c1d0 = 1;
}
}   // namespace f4m_142a589c0

// @f4 0x142a58b30
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a58b40 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a05094;
extern float DAT_145a05098;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a05094 = fBS2HkScaleSC_f;
	DAT_145a05098 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a58b40

// @f4 0x142a58b60
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a58b70 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a05084;
extern float DAT_145a05088;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a05084 = fHk2BSScaleSC;
	DAT_145a05088 = fHk2BSScaleSC;
}
}   // namespace f4m_142a58b70

// @f4 0x142bb9520
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bb9530 {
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
void DestroyNiPtrArray_142bb9530() {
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
}   // namespace f4m_142bb9530

// @f4 0x142bb9580
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bb9590 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bb9590

// @f4 0x142bb9590
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bb95a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bb95a0

// @f4 0x142bb95a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bb95b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bb95b0

// @f4 0x142bb95b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bb95c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142bb95c0

// @f4 0x142bb95c0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDialogueParamTypes>::ProcedureTypeName''
namespace f4m_142bb95d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_3() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName); }
}   // namespace f4m_142bb95d0

// @f4 0x142bb95d0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''
namespace f4m_142bb95e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_2;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_4() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_2); }
}   // namespace f4m_142bb95e0

// @f4 0x142bb95e0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDialogueExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb95f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void destroy_TypeName_12() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace f4m_142bb95f0

// @f4 0x142bb95f0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb9600 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_2;
void BSFixedString_dtor(void *object);

void destroy_TypeName_13() { BSFixedString_dtor(&BGSTypedItem_TypeName_2); }
}   // namespace f4m_142bb9600

// @f4 0x142bb9600
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''
namespace f4m_142bb9610 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_3;
void BSFixedString_dtor(void *object);

void destroy_TypeName_14() { BSFixedString_dtor(&BGSTypedItem_TypeName_3); }
}   // namespace f4m_142bb9610

// @f4 0x142bb9610
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bb9620 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_4;
void BSFixedString_dtor(void *object);

void destroy_TypeName_15() { BSFixedString_dtor(&BGSTypedItem_TypeName_4); }
}   // namespace f4m_142bb9620

// @f4 0x142bb9620
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bb9630 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_5;
void BSFixedString_dtor(void *object);

void destroy_TypeName_16() { BSFixedString_dtor(&BGSTypedItem_TypeName_5); }
}   // namespace f4m_142bb9630

// @f4 0x142bb9630
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bb9640 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_6;
void BSFixedString_dtor(void *object);

void destroy_TypeName_17() { BSFixedString_dtor(&BGSTypedItem_TypeName_6); }
}   // namespace f4m_142bb9640

// @f4 0x142bb9640
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bb9650 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_7;
void BSFixedString_dtor(void *object);

void destroy_TypeName_18() { BSFixedString_dtor(&BGSTypedItem_TypeName_7); }
}   // namespace f4m_142bb9650

// @f4 0x142bb9650
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bb9660 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_8;
void BSFixedString_dtor(void *object);

void destroy_TypeName_19() { BSFixedString_dtor(&BGSTypedItem_TypeName_8); }
}   // namespace f4m_142bb9660

// @f4 0x142bb9660
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb9670 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_9;
void BSFixedString_dtor(void *object);

void destroy_TypeName_20() { BSFixedString_dtor(&BGSTypedItem_TypeName_9); }
}   // namespace f4m_142bb9670

// @f4 0x142bb9670
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bb9680 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_10;
void BSFixedString_dtor(void *object);

void destroy_TypeName_21() { BSFixedString_dtor(&BGSTypedItem_TypeName_10); }
}   // namespace f4m_142bb9680

// @f4 0x142bb9680
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bb9690 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_11;
void BSFixedString_dtor(void *object);

void destroy_TypeName_22() { BSFixedString_dtor(&BGSTypedItem_TypeName_11); }
}   // namespace f4m_142bb9690

// @f4 0x142bb9690
// `BGSPackageDataTypeCheck<BGSPackageDataTopic,BGSPackageDataTopic>::QInstanceS'::`2'::`dynamic atexit destructor for 'Instance''
namespace f4m_142bb96a0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49858;
extern void* DAT_145a050b0;

void QInstanceS_2_destroy_Instance_4()
{
    DAT_145a050b0 = &DAT_142c49858;
}
}   // namespace f4m_142bb96a0

// @f4 0x142bb96a0
// `BGSProcedureDialogue::InitSDM'::`2'::`dynamic atexit destructor for 'autoRegBGSProcedureDialogue''
namespace f4m_142bb96b0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* autoRegBGSProcedureDialogue_f;

void InitSDM_2_destroy_autoRegBGSProcedureDialogue_2()
{
    autoRegBGSProcedureDialogue_f = &DAT_142c49d38;
}
}   // namespace f4m_142bb96b0

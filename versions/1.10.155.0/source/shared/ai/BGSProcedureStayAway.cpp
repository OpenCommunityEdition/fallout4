#include "f4_common.h"
#include "BSFixedString.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1400275f0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1400275f0 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400275f0

// @f4 0x140027640
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140027640 {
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
}   // namespace f4m_140027640

// @f4 0x140027690
// BGSProcedureStayAway::GetNumParamsExpected   bgsprocedurestayaway.cpp:93
namespace f4m_140027690 {
class BGSProcedureStayAway;

unsigned int BGSProcedureStayAway_GetNumParamsExpected(const BGSProcedureStayAway*)
{
    return 0x6u;
}
}   // namespace f4m_140027690

// @f4 0x1400276a0
// BGSProcedureStayAway::GetCanSucceed   bgsprocedurestayaway.cpp:100
namespace f4m_1400276a0 {
// Always false (a trivial override).
bool BGSProcedureStayAway_GetCanSucceed()
{
    return false;
}
}   // namespace f4m_1400276a0

// @f4 0x1400276b0
// BGSProcedureStayAway::GetMentalOnly   bgsprocedurestayaway.cpp:107
namespace f4m_1400276b0 {
// Always true (a trivial override).
bool BGSProcedureStayAway_GetMentalOnly()
{
    return true;
}
}   // namespace f4m_1400276b0

// @f4 0x1400276c0
// BGSProcedureStayAway::Process   bgsprocedurestayaway.cpp:128
namespace f4m_1400276c0 {
extern "C" int Actor_GetProcessLevel(void*);
extern "C" void BGSProcedureStayAway_UpdateExecState(void*, void*);
extern "C" void BGSProcedureStayAwayExecState_ProcessHigh(void*, void*);
struct L0 { char pad[0x300]; void* p300; };
struct L1 { L0* p0; };
struct A2 { L1* p0; void* p8; };
void BGSProcedureStayAway_Process(void* a1, A2* a2)
{
    L0* p = a2->p0->p0;
    if (!p->p300) return;
    if (Actor_GetProcessLevel(p)) return;
    if (!a2->p0->p0->p300) return;
    void* p8 = a2->p8;
    BGSProcedureStayAway_UpdateExecState(a1, a2);
    BGSProcedureStayAwayExecState_ProcessHigh(p8, a2);
}
}   // namespace f4m_1400276c0

// @f4 0x140027730
// BGSProcedureStayAway::InitSDM   bgsprocedurestayaway.cpp:114
namespace f4m_140027730 {
class BGSProcedureStayAway; // src: RTTI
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
typedef BSTDerivedCreator<BGSProcedureStayAway, IProcedure>     ProcedureStayAwayCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName;
extern "C" uint64_t      autoRegBGSProcedureStayAway_f;
extern "C" uint32_t      DAT_1458cebb8;
extern "C" void          InitSDM_2_destroy_autoRegBGSProcedureStayAway();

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

void RegisterProcedureStayAwayFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName.Assign( "StayAway" );

    if ( ( DAT_1458cebb8 & 1 ) == 0 )
    {
        DAT_1458cebb8 |= 1;
        void* self = new ( &autoRegBGSProcedureStayAway_f )
            AutoRegisterFactory<ProcedureStayAwayCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC( &crc, BGSProcedureTyped_ProcedureTypeName.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash( table );
        }
        new ( &autoRegBGSProcedureStayAway_f ) AutoRegisterCreator<BGSProcedureStayAway, ProcedureFactoryManager>();
        atexit_f( &InitSDM_2_destroy_autoRegBGSProcedureStayAway );
    }
}
}   // namespace f4m_140027730

// @f4 0x140027860
// BGSProcedureStayAway::UpdateExecState   bgsprocedurestayaway.cpp:150
namespace f4m_140027860 {
class Actor;
class TESPackage;
class TESObjectREFR;
class ObjectListIterInterface;

template <unsigned Bits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &other) { this->value = other.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >
    ObjectHandle;

struct TargetContext {
  Actor *actor;
  TESPackage *package;
  TargetContext(Actor &actor, TESPackage *package)
      : actor(&actor), package(package) {}
};
class IAITarget {
public:
  virtual void TargetMethod0();
  virtual void TargetMethod1();
  virtual void TargetMethod2();
  virtual void TargetMethod3();
  virtual ObjectHandle GetTarget(const TargetContext &) throw();
  virtual void TargetMethod5();
  virtual void TargetMethod6();
  virtual void TargetMethod7();
  virtual void TargetMethod8();
  virtual void TargetMethod9();
  virtual void TargetMethod10();
  virtual ObjectListIterInterface *GetObjectList() throw();
};
class ObjectListItem : public IAITarget {
public:
  char itemData[40];
};
template <class T> class BSTArrayIterator {
public:
  T *current;
};
template <class T> class BSTArrayConstIterator {
public:
  const T *current;
};
class ObjectListIterInterface {
public:
  BSTArrayIterator<ObjectListItem> Begin() throw();
  BSTArrayConstIterator<ObjectListItem> End() const throw();
};

class IPackageData {
public:
  virtual ~IPackageData();
  unsigned char flags;
  bool Boolean() const { return ((flags >> 1) & 1) != 0; }
};
class TargetData : public IAITarget, public IPackageData {};
class FloatData : public IPackageData {
public:
  float value;
};
class IntData : public IPackageData {
public:
  int value;
};

class BGSProcedureStayAwayExecState {
public:
  void *vtable;
  char pad8[8];
  int iData10;
  float fData14;
  int iData18;
  char pad1c[0x14];
  unsigned uiAvoidedCount;
  char pad34[4];
  bool bData38;
  bool bData39;

protected:
  void AddAvoidedRef(ObjectHandle ahRef) throw();
  friend class BGSProcedureStayAway;
};

class BGSPackageDataList;
struct PackageContext {
  Actor *actor;
  TESPackage *package;
  BGSPackageDataList *data;
};
class BGSProcessContext {
public:
  PackageContext *package;
  BGSProcedureStayAwayExecState *state;
  BGSPackageDataList &Data() const { return *package->data; }
};
class BGSProcedureBase {
public:
  struct ParameterArray {
    BSTArrayHeapAllocator storage;
    BSTArrayBase count;
    bool bPointerMode;
    IPackageData *BGSProcedureBase_ParameterArray_GetParam(unsigned, BGSPackageDataList &) const throw();
  };
  virtual ~BGSProcedureBase();
  ParameterArray Parameters;
};

extern float DAT_14371b438;

class BGSProcedureStayAway : public BGSProcedureBase {
  IPackageData *Param(const BGSProcessContext &context, unsigned index) const
      throw() {
    return Parameters.BGSProcedureBase_ParameterArray_GetParam(index, context.Data());
  }

  bool GetBool(const BGSProcessContext &context, unsigned index) const throw() {
    IPackageData *pParam = Param(context, index);
    return pParam ? pParam->Boolean() : false;
  }

protected:
  void UpdateExecState(BGSProcessContext &arContext) const;
};

// src: PC_PDB_2019 0x140027860
void BGSProcedureStayAway::UpdateExecState(BGSProcessContext &arContext) const {
  BGSProcedureStayAwayExecState *pState = arContext.state;
  Actor &actor = *arContext.package->actor;
  BGSPackageDataList &data = *arContext.package->data;
  if (pState->uiAvoidedCount == 0) {
    TargetData *pTarget =
        static_cast<TargetData *>(Parameters.BGSProcedureBase_ParameterArray_GetParam(0, data));
    if (pTarget) {
      TargetContext targContext(actor, arContext.package->package);
      ObjectListIterInterface *pList = pTarget->GetObjectList();
      if (pList) {
        BSTArrayIterator<ObjectListItem> iter = pList->Begin();
        BSTArrayConstIterator<ObjectListItem> end = pList->End();
        for (; iter.current != end.current; ++iter.current)
          pState->AddAvoidedRef(iter.current->GetTarget(targContext));
      } else {
        pState->AddAvoidedRef(pTarget->GetTarget(targContext));
      }
    }
  }
  FloatData *pDistance =
      static_cast<FloatData *>(Parameters.BGSProcedureBase_ParameterArray_GetParam(2, data));
  IntData *pData3 = static_cast<IntData *>(Parameters.BGSProcedureBase_ParameterArray_GetParam(3, data));
  IntData *pData1 = static_cast<IntData *>(Parameters.BGSProcedureBase_ParameterArray_GetParam(1, data));
  pState->fData14 =
      pDistance->value > DAT_14371b438 ? pDistance->value : DAT_14371b438;
  pState->iData18 = pData3->value;
  pState->iData10 = pData1->value;
  pState->bData38 = GetBool(arContext, 4);
  pState->bData39 = GetBool(arContext, 5);
}
}   // namespace f4m_140027860

// @f4 0x140027a30
// BGSProcedureStayAway::ProcessHigh   bgsprocedurestayaway.cpp:198
namespace f4m_140027a30 {
extern "C" void BGSProcedureStayAway_UpdateExecState(void*, void*);
extern "C" void BGSProcedureStayAwayExecState_ProcessHigh(void*, void*);
struct L0 { char pad[0x300]; void* p300; };
struct L1 { L0* p0; };
struct A2 { L1* p0; void* p8; };
void BGSProcedureStayAway_ProcessHigh(void* a1, A2* a2)
{
    if (!a2->p0->p0->p300) return;
    void* p8 = a2->p8;
    BGSProcedureStayAway_UpdateExecState(a1, a2);
    BGSProcedureStayAwayExecState_ProcessHigh(p8, a2);
}
}   // namespace f4m_140027a30

// @f4 0x140027cc0
// BGSProcedureStayAwayExecState::RecycleChildren   bgsprocedurestayaway.cpp:414
namespace f4m_140027cc0 {
void FUN_0(BSTArrayHeapAllocator* allocators)
{
    BSTArrayHeapAllocator* allocator = allocators + 2;
    if (allocator->data) {
        allocator->Deallocate();
        reinterpret_cast<BSTArrayBase*>(allocator + 1)->size = 0;
    }
}
}   // namespace f4m_140027cc0

// @f4 0x140027cf0
// BGSProcedureStayAwayExecState::CleanUp   bgsprocedurestayaway.cpp:389
namespace f4m_140027cf0 {
extern "C" void* AIProcess_GetPackageThatIsRunning(void*);
extern "C" void Actor_EndInterruptPackage(void*, int);
struct S { char pad[0x300]; void* p300; };
void BGSProcedureStayAwayExecState_CleanUp(void* a1, S** pp)
{
    S* s = *pp;
    void* p = s->p300;
    if (!p) return;
    void* r = AIProcess_GetPackageThatIsRunning(p);
    if (*(uint32_t*)((char*)r + 0xc0) != 50) return;
    Actor_EndInterruptPackage(s, 0);
}
}   // namespace f4m_140027cf0

// @f4 0x140027d30
// BGSProcedureStayAwayExecState::SaveGame   bgsprocedurestayaway.cpp:346
namespace f4m_140027d30 {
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

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: symbol map (BSPointerHandle<TESObjectREFR>)
struct ObjectRefHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer(ObjectRefHandle& handle, TESObjectREFR*& ref);

// src: reasoned name (counted reference pointer returned by a handle lookup)
struct ObjectRefPointer
{
    TESObjectREFR* m_pointer;
};

// src: reasoned name (resolves a reference handle to a counted pointer)
inline ObjectRefPointer LookupRef(const ObjectRefHandle& h)
{
    ObjectRefHandle handle = h;
    ObjectRefPointer ref;
    ref.m_pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(handle, ref.m_pointer);
    return ref;
}

// src: symbol map (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveString(const char* string, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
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

// src: RTTI (PathingRequest)
class PathingRequest : public BSPathingRequest
{
};

struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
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

    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U>& other) : m_pointer(other.m_pointer)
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

// src: symbol map (BSTArray<BSPointerHandle<TESObjectREFR>, BSTArrayHeapAllocator>)
class ObjectRefHandleArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    ObjectRefHandle& operator[](uint32_t index) const { return static_cast<ObjectRefHandle*>(data)[index]; }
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

// src: PC_PDB_2019 (BGSProcedureStayAwayExecState)
class BGSProcedureStayAwayExecState : public IProcedureTreeExecState
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);

    // src: reasoned name (saves the form ID of the reference behind a handle)
    static void SaveRef(BGSSaveFormBuffer* buffer, const ObjectRefHandle& handle)
    {
        ObjectRefPointer ref = LookupRef(handle);
        buffer->SaveFormID(ref.m_pointer, 0);
        if (ref.m_pointer)
            ref.m_pointer->DecRefHandle();
    }

    BSTSmartPointer<BSPathingRequest> spRequest;            // 08
    float fStayAwayDist;                                    // 10
    float fDestinationRadius;                               // 14
    float fAvoidNodeRadius;                                 // 18
    ObjectRefHandleArray AvoidRefsA;                        // 20
    bool bQuiet;                                            // 38
    bool bFaceTarget;                                       // 39
};

// src: PC_PDB_2019 0x140027d30
void BGSProcedureStayAwayExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*)
{
    apSaveGameBuffer->Write(fStayAwayDist);
    apSaveGameBuffer->Write(fDestinationRadius);
    apSaveGameBuffer->Write(fAvoidNodeRadius);
    const ObjectRefHandleArray* refs = &AvoidRefsA;
    const uint32_t count = refs ? AvoidRefsA.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i)
        SaveRef(apSaveGameBuffer, (*refs)[i]);
    apSaveGameBuffer->Write(bQuiet);
    apSaveGameBuffer->Write(bFaceTarget);
    PathingStreamSaveGame stream;
    stream.PathingStreamSaveGame_ctor(apSaveGameBuffer);
    BSTSmartPointer<BSPathingRequest> sprequest(spRequest);
    stream.Stream().WriteRequest(sprequest);
    BSPathingRequest* request = sprequest.m_pointer;
    if (request && _InterlockedDecrement(&request->m_refCount) == 0)
        delete request;
    stream.PathingStreamSaveGame_dtor();
}
}   // namespace f4m_140027d30

// @f4 0x140027f50
// BGSProcedureStayAwayExecState::LoadGame   bgsprocedurestayaway.cpp:364
namespace f4m_140027f50 {
// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class TESObjectREFR;

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>::SetSize)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t size);

    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

// src: symbol map (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();
    // src: reasoned name (slot 1, the save version being loaded)
    virtual uint8_t GetVersion() const;

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    uint32_t LoadVariableSizedValue();
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
    void BGSLoadGameBuffer_LoadStringA(BSFixedString& string);                     // loads a pooled string
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

// src: RTTI (IPackageData)
class IPackageData
{
public:
    virtual ~IPackageData();
};

// stand-in: the base of IPackageDataAIWorldLocationHandle ahead of its IPackageData part
class IPackageDataAIWorldLocationHandleBase
{
public:
    virtual ~IPackageDataAIWorldLocationHandleBase();
};

// src: RTTI (IPackageDataAIWorldLocationHandle)
class IPackageDataAIWorldLocationHandle : public IPackageDataAIWorldLocationHandleBase, public IPackageData
{
};

// src: PC_PDB_2019 (BGSPackageDataList)
class BGSPackageDataList
{
public:
    IPackageData* GetByUID(uint8_t uid) const;

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CustomActorPackageData)
class CustomActorPackageData
{
public:
    void* m_vtable;                     // 00 (ActorPackageData)
    BGSPackageDataList PackageData;     // 08
    void* pProcedureExecState;          // 20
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
    virtual void vf17();
    virtual void vf18();
    // src: reasoned name (slot 25, reads the location back)
    virtual void LoadGame(BGSLoadFormBuffer* buffer);
};

// src: symbol map (IBSTCreator<IAIWorldLocation>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const;          // slot 1
};

// src: symbol map (BSTFactoryManager<BSFixedString, IBSTCreator<T>, 16, BSTSingletonImplicit>)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    // src: reasoned name (an entry of the creator table)
    struct Entry
    {
        Key key;            // 00
        Creator* value;     // 08
        Entry* next;        // 10
    };

    // src: reasoned name (finds the entry of a key in the creator table)
    Entry* Find(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)key.pData, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.pData == key.pData) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    // src: reasoned name (the creator registered for a type name)
    Creator* GetCreator(const Key& key) const
    {
        Entry* entry = Find(key);
        return entry ? entry->value : 0;
    }

    uint8_t pad00[0x0c];
    uint32_t m_capacity;        // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;          // 18
    Entry m_storage[N];         // 20
    Entry* m_entries;           // 1a0
};

// src: symbol map (BSTSingletonImplicit<T>::QInstance)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IAIWorldLocation>, 16, BSTSingletonImplicit> AIWorldLocationFactory;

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
    BSTSmartPointer() : m_pointer(0) {}

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* pointer = other.m_pointer;
        T* old = m_pointer;
        if (pointer != old) {
            if (pointer)
                _InterlockedIncrement(&pointer->m_refCount);
            m_pointer = pointer;
            if (old && _InterlockedDecrement(&old->m_refCount) == 0)
                delete old;
        }
        return *this;
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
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
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (AITimeStamp)
struct AITimeStamp
{
    void LoadGame(BGSLoadGameBuffer* buffer);

    float m_time;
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
    virtual void vf06();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);   // slot 7
};

// src: PC_PDB_2019 (BGSProcedureStayAwayExecState)
class BGSProcedureStayAwayExecState : public IProcedureTreeExecState
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);

    BSTSmartPointer<BSPathingRequest> spRequest;                                        // 08
    float fStayAwayDist;                                                                // 10
    float fDestinationRadius;                                                           // 14
    float fAvoidNodeRadius;                                                             // 18
    BSTArray<BSPointerHandle<TESObjectREFR>, BSTArrayHeapAllocator> AvoidRefsA;         // 20
    bool bQuiet;                                                                        // 38
    bool bFaceTarget;                                                                   // 39
};

// src: PC_PDB_2019 0x140027f50
void BGSProcedureStayAwayExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData*)
{
    apLoadGameBuffer->LoadDataEndian(&fStayAwayDist, sizeof(fStayAwayDist), sizeof(fStayAwayDist));
    apLoadGameBuffer->LoadDataEndian(&fDestinationRadius, sizeof(fDestinationRadius), sizeof(fDestinationRadius));
    apLoadGameBuffer->LoadDataEndian(&fAvoidNodeRadius, sizeof(fAvoidNodeRadius), sizeof(fAvoidNodeRadius));
    const uint32_t count = apLoadGameBuffer->LoadVariableSizedValue();
    AvoidRefsA.SetSize(count);
    for (uint32_t i = 0; i < count; ++i)
        apLoadGameBuffer->LoadFormID(AvoidRefsA[i]);
    apLoadGameBuffer->LoadDataEndian(&bQuiet, sizeof(bQuiet), sizeof(bQuiet));
    apLoadGameBuffer->LoadDataEndian(&bFaceTarget, sizeof(bFaceTarget), sizeof(bFaceTarget));
    PathingStreamLoadGame stream;
    stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
    stream.Stream().ReadRequest(spRequest);
    stream.PathingStreamLoadGame_dtor();
}
}   // namespace f4m_140027f50

// @f4 0x140028060
// BGSProcedureStayAwayExecState::InitLoadGame   bgsprocedurestayaway.cpp:381
namespace f4m_140028060 {
// Does nothing (an empty override or callback).
void BGSProcedureStayAwayExecState_InitLoadGame()
{
}
}   // namespace f4m_140028060

// @f4 0x140028260
// BGSProcedureStayAwayExecState::AddAvoidedRef   bgsprocedurestayaway.cpp:292
namespace f4m_140028260 {
void BGSProcedureStayAwayExecState_AddAvoidedRef(void* self, const uint32_t* value)
{
    BSTArrayHeapAllocator* allocator =
        reinterpret_cast<BSTArrayHeapAllocator*>(static_cast<unsigned char*>(self) + 0x20);
    BSTArrayBase* array = reinterpret_cast<BSTArrayBase*>(allocator + 1);

    const uint32_t invalidIndex = static_cast<uint32_t>(-1);
    uint32_t index = invalidIndex;
    for (uint32_t i = 0; i < array->size && index == invalidIndex; ++i) {
        if (static_cast<const uint32_t*>(allocator->data)[i] == *value)
            index = i;
    }

    if (index == invalidIndex) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(allocator);
        index = array->AddUninitialized(functor, allocator->capacity, sizeof(uint32_t));
        if (index != invalidIndex) {
            uint32_t* item = static_cast<uint32_t*>(allocator->data) + index;
            if (item)
                *item = *value;
        }
    }
}
}   // namespace f4m_140028260

// @f4 0x140028300
// BGSProcedureStayAwayExecState::RemoveAvoidedRef   bgsprocedurestayaway.cpp:300
namespace f4m_140028300 {
// Array of 32-bit IDs.
struct IDArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t* items() { return (uint32_t*)data; }

    uint32_t Find(const uint32_t& id)
    {
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < size && index == 0xffffffff; ++i)
        {
            if (items()[i] == id)
                index = i;
        }
        return index;
    }

    void RemoveFast(uint32_t index, uint32_t count)
    {
        uint32_t tailCount = size - index - count;
        uint32_t moveCount = count;
        if (tailCount < count)
            moveCount = tailCount;
        MoveItems(data, index, size - moveCount, moveCount, 4);
        size -= count;
    }
};

struct IDList
{
    uint8_t pad00[0x20];
    IDArray ids;  // 0x20

    void BGSProcedureStayAwayExecState_RemoveAvoidedRef(const uint32_t& id);
};

// Removes the first occurrence of the ID, filling its slot from the end of the array.
void IDList::BGSProcedureStayAwayExecState_RemoveAvoidedRef(const uint32_t& id)
{
    uint32_t index = ids.Find(id);
    if (index < ids.size)
        ids.RemoveFast(index, 1);
}
}   // namespace f4m_140028300

// @f4 0x140028730
// <lambda_0593fafbbfafda9a599d61ef37f88aee>::operator()   aiprocess.h:1380
namespace f4m_140028730 {
extern "C" void BSTArray_Add(void*);
int lambda_0593fafb_op_call(void** a1)
{
    BSTArray_Add(*a1);
    return 1;
}
}   // namespace f4m_140028730

// @f4 0x140028760
// <lambda_91a42b2994852061315350d4bea45b41>::operator()   aiprocess.h:1395
namespace f4m_140028760 {
extern "C" void BSTArray_Add_2(void*);
int lambda_91a42b29_op_call(void** a1)
{
    BSTArray_Add_2(*a1);
    return 1;
}
}   // namespace f4m_140028760

// @f4 0x140028780
// UnitTestBGSProcedureStayAway   bgsprocedurestayaway.cpp:421
namespace f4m_140028780 {
struct BSFixedString_140028780 {
    const char* data;
};

struct _Obj_140028780 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_140028780 {
    void** vtbl;
    _Obj_140028780* GetObj() {
        typedef _Obj_140028780* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_140028780 {
    const char* key;
    _Val_140028780* val;
    _Entry_140028780* next;
};

extern "C" {
    extern BSFixedString_140028780 BGSProcedureTyped_ProcedureTypeName;
    void BSCRC32_GenerateCRC(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_140028780 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_140028780* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_140028780* entries;

    _Entry_140028780* Find(uint32_t h, const BSFixedString_140028780& key) {
        _Entry_140028780* res = 0;
        if (entries) {
            _Entry_140028780* cur = &entries[h & (capacity - 1)];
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

extern "C" _Table_140028780* BSTSingletonImplicit_QInstance();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry_140028780() {
    _Table_140028780* tbl = BSTSingletonImplicit_QInstance();
    const BSFixedString_140028780& k = BGSProcedureTyped_ProcedureTypeName;
    uint32_t h;
    BSCRC32_GenerateCRC(&h, k.data, 0);
    _Entry_140028780* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_140028780* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace f4m_140028780

// @f4 0x140028840
// <lambda_bf8f52c9c4ccd8edb2270578d3adde7f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140028840 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_bf8f52c9_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140028840

// @f4 0x1400288c0
// <lambda_19c585d7cbc167e04c0213972d7fcac3>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1400288c0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_19c585d7_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400288c0

// @f4 0x140028970
// <lambda_3316f5d209027a53fa9e18ba11658e1c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140028970 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3316f5d2_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140028970

// @f4 0x1400289c0
// <lambda_3316f5d209027a53fa9e18ba11658e1c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1400289c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3316f5d2(ManagedObject* const& object)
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
}   // namespace f4m_1400289c0

// @f4 0x140028a40
// <lambda_326c87012f3eabe8de7fef9828dd5699>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140028a40 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool lambda_326c8701_op_call(void* context, void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140028a40

// @f4 0x140028a60
// <lambda_326c87012f3eabe8de7fef9828dd5699>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140028a60 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_326c8701(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140028a60

// @f4 0x140028af0
// <lambda_29b9aa74e0cab3ac0f84a9cde828ce6c>::operator()   aiprocess.h:1441
namespace f4m_140028af0 {
class TESForm;
class FormEntryArray;

struct FormEntry140028af0 {
    TESForm* form;
};

struct FormTypeCollector140028af0 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_Add(FormEntryArray* output, const FormEntry140028af0* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_140028af0(FormTypeCollector140028af0* collector, const FormEntry140028af0& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_140028af0

// @f4 0x140028b30
// <lambda_1158f7be5a728798ef3e079d57ad8bcc>::operator()   aiprocess.h:1453
namespace f4m_140028b30 {
extern "C" void BSTArray_Add_2(void*);

int lambda_1158f7be_op_call(void** a)
{
    BSTArray_Add_2(*(void**)*a);
    return 1;
}
}   // namespace f4m_140028b30

// @f4 0x140028b70
// <lambda_fb5cd63937f0771be077e4ebb698f7a9>::operator()   aiprocess.h:1441
namespace f4m_140028b70 {
struct Form_140028b70
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140028b70
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_140028b70** form);

struct Functor_140028b70
{
    const uint8_t* formType;
    Collector_140028b70** collector;

    uint32_t operator()(Form_140028b70** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_fb5cd639_op_call(Functor_140028b70* self, Form_140028b70** form)
{
    return (*self)(form);
}
}   // namespace f4m_140028b70

// @f4 0x140028bd0
// BSTArray<BSPathingAvoidNode,BSTArrayHeapAllocator>::ConstructItems<BSPathingAvoidNode const &>   bstarray.inl:1352
namespace f4m_140028bd0 {
// src: PC_PDB_2019 0x140028bd0
// BSTArray<BSPathingAvoidNode,BSTArrayHeapAllocator>::ConstructItems<BSPathingAvoidNode const&>
// (Shared/AI/BGSProcedureStayAway.cpp)

struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
};

class BSPathingAvoidNode {
public:
    NiPoint3 Point1;
    NiPoint3 Point2;
    float fRadius;
    float fCost;
    unsigned int eType;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    template <class A0>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0);
};

template <class T, class Allocator>
template <class A0>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0)
{
    T* p = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        ::new (p) T(aP0);
        ++p;
    }
}

template void BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::ConstructItems<const BSPathingAvoidNode&>(unsigned int, unsigned int, const BSPathingAvoidNode&);
}   // namespace f4m_140028bd0

// @f4 0x140028da0
// Find<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,ArrayEqualFunctor<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21   bstarrayalg.h:197
namespace f4m_140028da0 {
// Linear search of a dynamic array for a 32-bit key, returning its index or -1.
// src: reasoned name (shape found on 530 template instantiations)

struct Arr140028da0 : BSTArrayHeapAllocator, BSTArrayBase {};

int Find_f(const Arr140028da0* self, const uint32_t* key, uint32_t start)
{
    int index = -1;
    for (uint32_t i = start; i < self->size && index == -1; ++i) {
        if (((const uint32_t*)self->data)[i] == *key)
            index = i;
    }
    return index;
}
}   // namespace f4m_140028da0

// @f4 0x140028df0
// Find<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >   bstarrayalg.h:220
namespace f4m_140028df0 {
struct FormIdArray
{
    uint32_t* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    uint32_t Find_2(const uint32_t& formId) const;
};

uint32_t FormIdArray::Find_2(const uint32_t& formId) const
{
    uint32_t found = UINT32_MAX;
    for (uint32_t index = 0; index < count; ++index)
    {
        if (found != UINT32_MAX)
            break;
        if (entries[index] == formId)
            found = index;
    }
    return found;
}
}   // namespace f4m_140028df0

// @f4 0x140028e40
// IsInArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,ArrayEqualFunctor<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSPointerHandle<TESObjectREFR,BSUntypedPointerHand   bstarrayalg.h:305
namespace f4m_140028e40 {
struct IntArray_140028e40 {
    int* data;
    char pad[8];
    int count;
};

bool IsInArray_f(IntArray_140028e40* arr, int* key)
{
    unsigned int count = (unsigned int)arr->count;
    int found = -1;
    unsigned int i = 0;
    if (count != 0) {
        do {
            if (found != -1) break;
            if (arr->data[i] == *key) found = (int)i;
            i++;
        } while (i < count);
    }
    return found != -1;
}
}   // namespace f4m_140028e40

// @f4 0x140028ea0
// IsInArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >   bstarrayalg.h:310
namespace f4m_140028ea0 {
struct IntArray_140028ea0 {
    int* data;
    char pad[8];
    int count;
};

bool IsInArray_2(IntArray_140028ea0* arr, int* key)
{
    unsigned int count = (unsigned int)arr->count;
    int found = -1;
    unsigned int i = 0;
    if (count != 0) {
        do {
            if (found != -1) break;
            if (arr->data[i] == *key) found = (int)i;
            i++;
        } while (i < count);
    }
    return found != -1;
}
}   // namespace f4m_140028ea0

// @f4 0x140028f00
// AutoRegisterCreator<BGSProcedureStayAway,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterCreator<BGSProcedureStayAway,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >   bstcreatefactory.h:124
namespace f4m_140028f00 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureStayAway, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
extern const void* const DAT_142c4b770;
// vtable of AutoRegisterCreator<BGSProcedureStayAway, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
extern const void* const DAT_142c4b790;

class BSFixedString;

void* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureStayAway, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IProcedure
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureStayAway(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142c4b770;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8, key, &self);
    *creator = &DAT_142c4b790;
    return creator;
}
}   // namespace f4m_140028f00

// @f4 0x140028f50
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureStayAway,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureStayAway,IProcedure>,B   bstfactory.h:205
namespace f4m_140028f50 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureStayAway, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
extern const void* const DAT_142c4b770;

class BSFixedString;

void* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSProcedureStayAway, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// (constructor): registers the creator under its key with the IProcedure factory manager.
const void** AutoRegisterFactory_BGSProcedureStayAway(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142c4b770;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_140028f50

// @f4 0x140028fb0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureStayAwayParamTypes>::BGSProcedureTyped<BGSProcedureBase,&kProcedureStayAwayParamTypes>
namespace f4m_140028fb0 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* array);

struct ProcedureArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;

    ProcedureArrayStorage() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&elements);
    }
};

struct ProcedureRuntimeState {
    ProcedureRuntimeState() : state(0), target(0) {}
    uint32_t state;
    void* target;
};

class BGSProcedureBase {
public:
    BGSProcedureBase() : enabled(false) {}
    virtual ~BGSProcedureBase();

    ProcedureArrayStorage storage;
    bool enabled;
    ProcedureRuntimeState runtime;
};

struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureStayAwayParamTypes[];

template <class Procedure, const BGSProcedureParamInfo* Parameters>
class BGSProcedureTyped : public Procedure {
public:
    BGSProcedureTyped();
};

// src: RTTI typed procedure and its StayAway parameter table.
template <>
BGSProcedureTyped<BGSProcedureBase, kProcedureStayAwayParamTypes>::BGSProcedureTyped() {}
}   // namespace f4m_140028fb0

// @f4 0x140029010
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_140029010 {
struct IntegerArrayStorage
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* array);
extern void BSTArrayBase_InitialReserve(BSTArrayBase* array,
                        BSTArrayBase::IAllocatorFunctor* allocator,
                        unsigned int count, unsigned int itemSize);

// src: reasoned name; initializes a heap-backed array and reserves four-byte elements.
IntegerArrayStorage* InitializeIntegerArrayWithCapacity(
    IntegerArrayStorage* array, unsigned int capacity)
{
    BSTArrayHeapAllocator_ctor(&array->allocator);
    BSTArrayBase_ctor(&array->base);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->allocator);
    BSTArrayBase_InitialReserve(&array->base, &allocator, capacity, 4);
    return array;
}
}   // namespace f4m_140029010

// @f4 0x140029070
// BSTArray<BSPathingAvoidNode,BSTArrayHeapAllocator>::BSTArray<BSPathingAvoidNode,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140029070 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140029070

// @f4 0x1400290b0
// BSTArrayRefCounted<BSPathingAvoidNode,BSTArrayHeapAllocator>::BSTArrayRefCounted<BSPathingAvoidNode,BSTArrayHeapAllocator>   bstarrayptr.h:48
namespace f4m_1400290b0 {
extern "C" void BSTArrayHeapAllocator_ctor(void*);
extern "C" void BSTArrayBase_ctor(void*);

struct S_1400290b0 { char pad[0x10]; char pad2[8]; int field18; };

S_1400290b0* BSTArrayRefCounted_ctor(S_1400290b0* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor((char*)self + 0x10);
    self->field18 = 0;
    return self;
}
}   // namespace f4m_1400290b0

// @f4 0x140029110
// BGSProcedureStayAway::BGSProcedureStayAway   bgsprocedurestayaway.h:57
namespace f4m_140029110 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* array);

struct ProcedureArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;

    ProcedureArrayStorage() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&elements);
    }
};

struct ProcedureRuntimeState {
    ProcedureRuntimeState() : state(0), target(0) {}
    uint32_t state;
    void* target;
};

class BGSProcedureBase {
public:
    BGSProcedureBase() : enabled(false) {}
    virtual ~BGSProcedureBase();

    ProcedureArrayStorage storage;
    bool enabled;
    ProcedureRuntimeState runtime;
};

struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureStayAwayParamTypes[];

template <class Procedure, const BGSProcedureParamInfo* Parameters>
class BGSProcedureTyped : public Procedure {
public:
    BGSProcedureTyped() {}
};

class BGSProcedureStayAway : public BGSProcedureTyped<BGSProcedureBase, kProcedureStayAwayParamTypes> {
public:
    BGSProcedureStayAway();
};

// src: RTTI StayAway procedure and its typed procedure base.
BGSProcedureStayAway::BGSProcedureStayAway() {}
}   // namespace f4m_140029110

// @f4 0x1400291d0
// BSPathingAvoidNodeArray::BSPathingAvoidNodeArray
namespace f4m_1400291d0 {
extern "C" void BSTArrayHeapAllocator_ctor(void*);
extern "C" void BSTArrayBase_ctor(void*);
struct A { char pad[0x18]; uint32_t f18; };
void* BSPathingAvoidNodeArray_ctor(A* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor((char*)self + 0x10);
    self->f18 = 0;
    return self;
}
}   // namespace f4m_1400291d0

// @f4 0x140029250
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::~BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140029250 {
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215;  // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Array::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140029250

// @f4 0x140029290
// BSTArray<BSPathingAvoidNode,BSTArrayHeapAllocator>::~BSTArray<BSPathingAvoidNode,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140029290 {
struct BSPathingAvoidNode;  // BSPathingAvoidNode
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>
struct BSPathingAvoidNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSPathingAvoidNodeArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140029290

// @f4 0x140029310
// BSTArrayRefCounted<BSPathingAvoidNode,BSTArrayHeapAllocator>::~BSTArrayRefCounted<BSPathingAvoidNode,BSTArrayHeapAllocator>   bstarrayptr.h:62
namespace f4m_140029310 {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};

struct ArrayLength
{
    uint32_t count;
};

struct Array
{
    ArrayStorage storage;
    ArrayLength length;

    void BSTArrayRefCounted_dtor();
};

void BSTArrayHeapAllocator_Deallocate(ArrayStorage* storage);
void BSTArrayBase_dtor(ArrayLength* length);
void BSTArrayHeapAllocator_dtor(ArrayStorage* storage);

void Array::BSTArrayRefCounted_dtor()
{
    if (storage.entries)
    {
        BSTArrayHeapAllocator_Deallocate(&storage);
        length.count = 0;
    }
    if (storage.entries)
    {
        BSTArrayHeapAllocator_Deallocate(&storage);
        length.count = 0;
    }
    BSTArrayBase_dtor(&length);
    return BSTArrayHeapAllocator_dtor(&storage);
}
}   // namespace f4m_140029310

// @f4 0x140029410
// AutoRegisterCreator<BGSProcedureStayAway,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
#pragma push_macro("IBST_CREATOR_DECLARED")
namespace f4m_140029410 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

class IProcedure;
#ifndef IBST_CREATOR_DECLARED
#define IBST_CREATOR_DECLARED
template<class Product>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};
#endif

IBSTCreator<IProcedure>* AutoRegisterCreator_scalar_deleting_destructor(IBSTCreator<IProcedure>* object, unsigned int flags)
{
    object->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140029410
#pragma pop_macro("IBST_CREATOR_DECLARED")

// @f4 0x140029460
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureStayAway,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
#pragma push_macro("IBST_CREATOR_DECLARED")
namespace f4m_140029460 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

class IProcedure;
#ifndef IBST_CREATOR_DECLARED
#define IBST_CREATOR_DECLARED
template<class Product>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};
#endif

IBSTCreator<IProcedure>* AutoRegisterFactory_scalar_deleting_destructor(IBSTCreator<IProcedure>* object, unsigned int flags)
{
    object->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140029460
#pragma pop_macro("IBST_CREATOR_DECLARED")

// @f4 0x1400294b0
// BGSPackageDataTypeCheck<IAITarget,BGSPackageDataObjectList>::`scalar deleting destructor'
#pragma push_macro("IPackageDataTypeCheck_DESTRUCTOR_DECLARED")
namespace f4m_1400294b0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef IPackageDataTypeCheck_DESTRUCTOR_DECLARED
#define IPackageDataTypeCheck_DESTRUCTOR_DECLARED
class IPackageDataTypeCheck {
public:
    virtual ~IPackageDataTypeCheck() {}
};
#endif

IPackageDataTypeCheck* BGSPackageDataTypeCheck_scalar_deleting_destructor(IPackageDataTypeCheck* object, unsigned int flags)
{
    object->IPackageDataTypeCheck::~IPackageDataTypeCheck();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400294b0
#pragma pop_macro("IPackageDataTypeCheck_DESTRUCTOR_DECLARED")

// @f4 0x140029500
// BGSProcedureTyped<BGSProcedureBase,&kProcedureStayAwayParamTypes>::`scalar deleting destructor'
namespace f4m_140029500 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BGSProcedureBase_dtor(void* object);

void* BGSProcedureTyped_scalar_deleting_destructor(void* object, unsigned int flags)
{
    BGSProcedureBase_dtor(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140029500

// @f4 0x140029560
// BGSTypedItem<BGSProcedureStayAwayExecState,IProcedureTreeExecState>::`scalar deleting destructor'
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_140029560 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState() {}
};
#endif

IProcedureTreeExecState* BGSTypedItem_scalar_deleting_destructor(IProcedureTreeExecState* object, unsigned int flags)
{
    object->IProcedureTreeExecState::~IProcedureTreeExecState();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140029560
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1400295b0
// BSTDerivedCreator<BGSProcedureStayAway,IProcedure>::`scalar deleting destructor'
#pragma push_macro("IBST_CREATOR_DECLARED")
namespace f4m_1400295b0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

class IProcedure;
#ifndef IBST_CREATOR_DECLARED
#define IBST_CREATOR_DECLARED
template<class Product>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};
#endif

IBSTCreator<IProcedure>* BSTDerivedCreator_scalar_deleting_destructor(IBSTCreator<IProcedure>* object, unsigned int flags)
{
    object->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400295b0
#pragma pop_macro("IBST_CREATOR_DECLARED")

// @f4 0x140029600
// BGSProcedureStayAway::`scalar deleting destructor'
namespace f4m_140029600 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureStayAway, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureStayAway
{
public:
	virtual ~BGSProcedureStayAway() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureStayAway_scalar_deleting_destructor(unsigned int flags);
};

void* BGSProcedureStayAway::BGSProcedureStayAway_scalar_deleting_destructor(unsigned int flags)
{
	this->BGSProcedureStayAway::~BGSProcedureStayAway();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140029600

// @f4 0x140029660
// BGSProcedureStayAwayExecState::`scalar deleting destructor'
namespace f4m_140029660 {
class BGSProcedureStayAwayExecState {
public:
    void* BGSProcedureStayAwayExecState_scalar_deleting_destructor(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BGSProcedureStayAwayExecState_dtor(void* object);

void* BGSProcedureStayAwayExecState::BGSProcedureStayAwayExecState_scalar_deleting_destructor(unsigned int flags)
{
    BGSProcedureStayAwayExecState_dtor(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140029660

// @f4 0x1400296c0
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1400296c0 {
// A growable array of 32-bit values: the heap block plus the element count.
struct UInt32Array
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    inline uint32_t PushBack(const uint32_t& item)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(uint32_t));
        if (index != 0xFFFFFFFF)
            new (&static_cast<uint32_t*>(allocator.data)[index]) uint32_t(item);
        return index;
    }
};

// Appends one value to the array, growing it through the heap allocator when it is full.
uint32_t BSTArray_Add_3(UInt32Array* array, const uint32_t* value)
{
    return array->PushBack(*value);
}
}   // namespace f4m_1400296c0

// @f4 0x140029720
// BSTArray<BSPathingAvoidNode,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140029720 {
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    float x;
    float y;
    float z;
};

class BSPathingAvoidNode
{
public:
    enum AVOID_NODE_TYPE
    {
        AVOID_NODE_TYPE_DEFAULT = 0
    };

    NiPoint3 Point1;          // 00
    NiPoint3 Point2;          // 0C
    float fRadius;            // 18
    float fCost;              // 1C
    AVOID_NODE_TYPE eType;    // 20

};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:

    unsigned int Add(const T& aValue);
};

// src: PC_PDB_2019 0x140029720
template <>
unsigned int BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::Add(const BSPathingAvoidNode& aValue)
{
    unsigned int currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned int index = AddUninitialized(functor, currentCapacity, sizeof(BSPathingAvoidNode));
    if (index != 0xFFFFFFFF)
        new (static_cast<BSPathingAvoidNode*>(data) + index) BSPathingAvoidNode(aValue);
    return index;
}
}   // namespace f4m_140029720

// @f4 0x1400297c0
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1400297c0 {
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215;  // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>) */);
}
}   // namespace f4m_1400297c0

// @f4 0x140029800
// BSTArray<BSPathingAvoidNode,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140029800 {
struct BSPathingAvoidNode;  // BSPathingAvoidNode

// BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>
struct BSPathingAvoidNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPathingAvoidNodeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 36  /* sizeof(BSPathingAvoidNode) */);
}
}   // namespace f4m_140029800

// @f4 0x140029840
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140029840 {
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215;  // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Array::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140029840

// @f4 0x140029870
// BSTArray<BSPathingAvoidNode,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140029870 {
struct BSPathingAvoidNode;  // BSPathingAvoidNode

// BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>
struct BSPathingAvoidNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSPathingAvoidNodeArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140029870

// @f4 0x140029970
// BSTDerivedCreator<BGSProcedureStayAway,IProcedure>::Destroy   bstcreatefactory.h:111
namespace f4m_140029970 {
class BGSProcedureStayAway;

class IProcedure {
public:
    virtual ~IProcedure();
};

template <class Derived, class Base>
struct BSTDerivedCreator;

template <>
struct BSTDerivedCreator<BGSProcedureStayAway, IProcedure> {
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureStayAway* Create();
    virtual void Destroy(IProcedure* object);
};

// src: RTTI identifies the creator specialization. Destroy is named for the virtual deletion.
void BSTDerivedCreator<BGSProcedureStayAway, IProcedure>::Destroy(IProcedure* object)
{
    delete object;
}
}   // namespace f4m_140029970

// @f4 0x140029990
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140029990 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_140029990

// @f4 0x1400299a0
// BSTArray<BSPathingAvoidNode,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1400299a0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_1400299a0

// @f4 0x1400299b0
// BGSPackageDataTypeCheck<IAITarget,BGSPackageDataObjectList>::GetDefaultTypeName   ipackagedata.h:148
namespace f4m_1400299b0 {
// Static data object of the package data type check.
extern uint8_t kPackageDataObjectListTypeName[];

// src: RTTI (BGSPackageDataTypeCheck<IAITarget, BGSPackageDataObjectList>, virtual slot 2)
struct BGSPackageDataTypeCheck1400299b0 {
    void* BGSPackageDataTypeCheck_GetDefaultTypeName();
};

// Returns the address of the static type data.
void* BGSPackageDataTypeCheck1400299b0::BGSPackageDataTypeCheck_GetDefaultTypeName()
{
    return kPackageDataObjectListTypeName;
}
}   // namespace f4m_1400299b0

// @f4 0x1400299c0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureStayAwayParamTypes>::GetParamRequired   bgsprocedure.h:354
namespace f4m_1400299c0 {
// One procedure parameter: its type and description.
struct BGSProcedureParamInfo
{
    uint8_t type;
    uint8_t pad01[7];
    const char* name;   // 0x08
    uint64_t flags;     // 0x10
};

// kProcedureStayAwayParamTypes
extern const BGSProcedureParamInfo DAT_1436ccb90[];

// BGSProcedureTyped<BGSProcedureBase, kProcedureStayAwayParamTypes>.
class StayAwayProcedure
{
public:
    uint8_t BGSProcedureTyped_GetParamRequired(uint32_t index) const;
};

// Type of the given parameter of the stay-away procedure.
uint8_t StayAwayProcedure::BGSProcedureTyped_GetParamRequired(uint32_t index) const
{
    return DAT_1436ccb90[index].type;
}
}   // namespace f4m_1400299c0

// @f4 0x1400299e0
// TESPackage::GetProcedureType   package.h:458
namespace f4m_1400299e0 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    unsigned int unkc0;
};

unsigned int TESPackage_GetProcedureType(C* self)
{
    return self->unkc0;
}
}   // namespace f4m_1400299e0

// @f4 0x1400299f0
// BGSPackageDataTypeCheck<IAITarget,BGSPackageDataObjectList>::GetTypeName   ipackagedata.h:143
namespace f4m_1400299f0 {
extern int DAT_1458cd190;
extern unsigned char DAT_1458cd188[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QTypeS_2_destroy_str();

void* BGSPackageDataTypeCheck_GetTypeName()
{
    if ((DAT_1458cd190 & 1) == 0)
    {
        DAT_1458cd190 = DAT_1458cd190 | 1;
        BSFixedString_ctor(DAT_1458cd188, "Target");
        atexit_f(QTypeS_2_destroy_str);
    }
    return DAT_1458cd188;
}
}   // namespace f4m_1400299f0

// @f4 0x140029a50
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140029a50 {
void BSTArrayBase_InitialReserve(void*, void*, uint32_t, uint32_t);

void BSTArray_InitialReserve(char* self, uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f((BSTArrayHeapAllocator*)self);
    BSTArrayBase_InitialReserve(self + 0x10, &f, count, 4);
}
}   // namespace f4m_140029a50

// @f4 0x140029a90
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140029a90 {
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215;  // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Array::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 4  /* sizeof(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>) */);
}
}   // namespace f4m_140029a90

// @f4 0x140029ac0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureStayAwayParamTypes>::QExpectedParamName   bgsprocedure.h:342
namespace f4m_140029ac0 {
struct Entry
{
    void* unknown000;
    uint8_t unknown008[0x10];
};

extern Entry kProcedureStayAwayParamTypes_f[];

void* BGSProcedureTyped_QExpectedParamName(void* object, uint32_t index)
{
    return kProcedureStayAwayParamTypes_f[index].unknown000;
}
}   // namespace f4m_140029ac0

// @f4 0x140029ae0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureStayAwayParamTypes>::QExpectedParamType   bgsprocedure.h:336
namespace f4m_140029ae0 {
extern "C" char DAT_1436ccb88[];

void* BGSProcedureTyped_QExpectedParamType(void* self, unsigned i) { return *(void**)(DAT_1436ccb88 + (unsigned __int64)i * 24); }
}   // namespace f4m_140029ae0

// @f4 0x140029b00
// BGSProcedureTyped<BGSProcedureBase,&kProcedureStayAwayParamTypes>::QExpectedParamTypeName   bgsprocedure.h:348
namespace f4m_140029b00 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008(uint32_t index);
};

struct Entry
{
    Object* object;
    uint8_t unknown008[0x10];
};

extern Entry DAT_1436ccb88[];

void BGSProcedureTyped_QExpectedParamTypeName(void* context, uint32_t index)
{
    Object* object = DAT_1436ccb88[index].object;
    object->unknown008(index);
}
}   // namespace f4m_140029b00

// @f4 0x140029b20
// BGSPackageDataTypeCheck<IAITarget,BGSPackageDataObjectList>::QInstanceS   ipackagedata.h:153
namespace f4m_140029b20 {
extern uint32_t DAT_1458cebc8;
extern void* DAT_1458cebc0;
extern void* DAT_142c4b6d8;
extern char QInstanceS_2_destroy_Instance;
void atexit_f(void*);

void** BGSPackageDataTypeCheck_QInstanceS()
{
    if (!(DAT_1458cebc8 & 1)) {
        DAT_1458cebc8 |= 1;
        DAT_1458cebc0 = &DAT_142c4b6d8;
        atexit_f(&QInstanceS_2_destroy_Instance);
    }
    return &DAT_1458cebc0;
}
}   // namespace f4m_140029b20

// @f4 0x140029b60
// BGSProcedureTyped<BGSProcedureBase,&kProcedureStayAwayParamTypes>::QType   bgsprocedure.h:313
namespace f4m_140029b60 {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureStayAwayParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureStayAwayParamTypes> {
public:
    virtual const BSFixedString& BGSProcedureTyped_QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureStayAwayParamTypes>::BGSProcedureTyped_QType() const
{
    return BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_140029b60

// @f4 0x140029b70
// BGSTypedItem<BGSProcedureStayAwayExecState,IProcedureTreeExecState>::QType   bgstypeditem.h:46
namespace f4m_140029b70 {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName;

class BGSProcedureStayAwayExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureStayAwayExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& BGSTypedItem_QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureStayAwayExecState, IProcedureTreeExecState>::BGSTypedItem_QType() const
{
    return BGSTypedItem_TypeName;
}
}   // namespace f4m_140029b70

// @f4 0x140029b80
// BGSProcedureTyped<BGSProcedureBase,&kProcedureStayAwayParamTypes>::QTypeS   bgsprocedure.h:314
namespace f4m_140029b80 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName[];

// Hands out the address of the shared scratch block.
void* BGSProcedureTyped_QTypeS()
{
    return BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_140029b80

// @f4 0x140029b90
// BGSPackageDataObjectList::QTypeS   bgspackagedataobjectlist.h:179
namespace f4m_140029b90 {
extern unsigned char kPackageDataObjectListTypeName[];

// Hands out the address of the registry block.
void* BGSPackageDataObjectList_QTypeS()
{
    return kPackageDataObjectListTypeName;
}
}   // namespace f4m_140029b90

// @f4 0x140029ba0
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140029ba0 {
void BSTArray_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 4);
        array->elements.size -= count;
    }
}
}   // namespace f4m_140029ba0

// @f4 0x140029c00
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140029c00 {
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215;  // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Array::BSTArray_RemoveFast(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, 4  /* sizeof(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>) */);
    size -= count;
}
}   // namespace f4m_140029c00

// @f4 0x140029c60
// BSTArray<BSPathingAvoidNode,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140029c60 {
struct BSPathingAvoidNode;  // BSPathingAvoidNode
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>
struct BSPathingAvoidNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSPathingAvoidNodeArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 36  /* sizeof(BSPathingAvoidNode) */);
}
}   // namespace f4m_140029c60

// @f4 0x140029ca0
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140029ca0 {
struct Array_140029ca0 : BSTArrayHeapAllocator, BSTArrayBase {
    void clear() {
        if (data) {
            size = 0;
        }
    }

    // src: reasoned name
    bool __fastcall Resize(uint32_t a_newSize);
};

extern "C" {
    bool __fastcall BSTArrayHeapAllocator_Allocate(void* a_alloc, uint32_t a_cap, uint32_t a_elemSz);
    bool __fastcall BSTArrayHeapAllocator_Reallocate(void* a_alloc, uint32_t a_cap, uint32_t a_oldSize, uint32_t a_copyIdx, uint32_t a_zero, uint32_t a_elemSz);
}

static __forceinline void ConstructRange_140029ca0(uint32_t* a_start, uint32_t a_count) {
    if (a_count != 0) {
        size_t i = a_count;
        do {
            new (a_start) uint32_t();
            ++a_start;
        } while (--i);
    }
}

bool __fastcall Array_140029ca0::Resize(uint32_t a_newSize) {
    bool ok = true;
    if (a_newSize == 0) {
        clear();
    } else if (a_newSize == size) {
        ok = true;
    } else if (a_newSize > capacity) {
        if (capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(this, a_newSize, sizeof(uint32_t));
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(this, a_newSize, size, 0, 0, sizeof(uint32_t));
        }
        if (ok) {
            ConstructRange_140029ca0(reinterpret_cast<uint32_t*>(data) + size, a_newSize - size);
        }
    } else if (a_newSize >= size) {
        ConstructRange_140029ca0(reinterpret_cast<uint32_t*>(data) + size, a_newSize - size);
    }
    if (ok) {
        size = a_newSize;
    }
    return ok;
}
}   // namespace f4m_140029ca0

// @f4 0x1429a1b00
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429a1b10 {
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
}   // namespace f4m_1429a1b10

// @f4 0x1429a1b30
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429a1b40 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429a1b40

// @f4 0x1429a1b40
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429a1b50 {
void destroy_MaxKeyValue();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue()
{
    return atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_1429a1b50

// @f4 0x1429a1b50
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_1429a1b60 {
void destroy_MaxKeyValue_2();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_2()
{
    return atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429a1b60

// @f4 0x1429a1b60
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429a1b70 {
void destroy_MaxKeyValue_3();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_3()
{
    return atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429a1b70

// @f4 0x1429a1b70
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429a1b80 {
void destroy_MaxKeyValue_4();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_4()
{
    return atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429a1b80

// @f4 0x1429a1b80
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429a1b90 {
void destroy_MaxKeyValue_5();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_5()
{
    return atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_1429a1b90

// @f4 0x1429a1b90
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429a1ba0 {
void destroy_MaxKeyValue_6();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_6()
{
    return atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_1429a1ba0

// @f4 0x1429a1ba0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_1429a1bb0 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_2;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName() {
    BSFixedString_ctor_2(&BGSProcedureTyped_ProcedureTypeName_2);
    atexit_f(destroy_ProcedureTypeName);
}
}   // namespace f4m_1429a1bb0

// @f4 0x1429a1bc0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureStayAwayParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_1429a1bd0 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName_2();
extern uint64_t BGSProcedureTyped_ProcedureTypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName_2() {
    BSFixedString_ctor_2(&BGSProcedureTyped_ProcedureTypeName);
    atexit_f(destroy_ProcedureTypeName_2);
}
}   // namespace f4m_1429a1bd0

// @f4 0x1429a1be0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureTravelParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_1429a1bf0 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName_3();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_3;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName_3() {
    BSFixedString_ctor_2(&BGSProcedureTyped_ProcedureTypeName_3);
    atexit_f(destroy_ProcedureTypeName_3);
}
}   // namespace f4m_1429a1bf0

// @f4 0x1429a1c00
// `dynamic initializer for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a1c10 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName();
extern uint64_t BGSTypedItem_TypeName_2;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_2);
    atexit_f(destroy_TypeName);
}
}   // namespace f4m_1429a1c10

// @f4 0x1429a1c20
// `dynamic initializer for 'BGSTypedItem<BGSProcedureStayAwayExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a1c30 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_2();
extern uint64_t BGSTypedItem_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_2() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName);
    atexit_f(destroy_TypeName_2);
}
}   // namespace f4m_1429a1c30

// @f4 0x1429a1c40
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTravelExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a1c50 {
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
}   // namespace f4m_1429a1c50

// @f4 0x1429a1c60
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a1c70 {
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
}   // namespace f4m_1429a1c70

// @f4 0x1429a1c80
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a1c90 {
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
}   // namespace f4m_1429a1c90

// @f4 0x1429a1ca0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a1cb0 {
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
}   // namespace f4m_1429a1cb0

// @f4 0x1429a1cc0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a1cd0 {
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
}   // namespace f4m_1429a1cd0

// @f4 0x1429a1ce0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a1cf0 {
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
}   // namespace f4m_1429a1cf0

// @f4 0x1429a1d00
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a1d10 {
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
}   // namespace f4m_1429a1d10

// @f4 0x1429a1d20
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a1d30 {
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
}   // namespace f4m_1429a1d30

// @f4 0x1429a1d40
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a1d50 {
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
}   // namespace f4m_1429a1d50

// @f4 0x1429a1d60
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a1d70 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_12();
extern uint64_t BGSTypedItem_TypeName_12;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_12() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_12);
    atexit_f(destroy_TypeName_12);
}
}   // namespace f4m_1429a1d70

// @f4 0x1429a1d80
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429a1d90 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_1429a1d90

// @f4 0x1429a1da0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429a1db0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429a1db0

// @f4 0x1429a1dc0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429a1dd0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429a1dd0

// @f4 0x1429a1dd0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429a1de0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429a1de0

// @f4 0x1429a1df0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429a1e00 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429a1e00

// @f4 0x1429a1e10
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_1429a1e20 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_1429a1e20

// @f4 0x1429a1e30
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429a1e40 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429a1e40

// @f4 0x1429a1e50
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429a1e60 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429a1e60

// @f4 0x1429a1e70
// `dynamic initializer for 'kProcedureStayAwayParamTypes''   bgsprocedurestayaway.cpp:82
namespace f4m_1429a1e80 {
extern const char* DAT_1436ccb98;
extern const char* DAT_1436ccbb0;
extern const char* DAT_1436ccbc8;
extern const char* DAT_1436ccbe0;
extern const char* DAT_1436ccbf8;
extern int DAT_1458cd1c0;
extern int DAT_1458cd1d0;
extern int DAT_1458cebc8;
extern unsigned char DAT_142c49cc8[];
extern unsigned char DAT_142c49cf0[];
extern unsigned char DAT_142c4b6d8[];
extern unsigned char DAT_1436ccb90;
extern unsigned char DAT_1436ccba8;
extern unsigned char DAT_1436ccbc0;
extern unsigned char DAT_1436ccbd8;
extern unsigned char DAT_1436ccbf0;
extern unsigned char DAT_1436ccc08;
extern void* DAT_1436ccb88;
extern void* DAT_1436ccba0;
extern void* DAT_1436ccbb8;
extern void* DAT_1436ccbd0;
extern void* DAT_1436ccbe8;
extern void* DAT_1436ccc00;
extern void* DAT_1458cd1b8;
extern void* DAT_1458cd1c8;
extern void* DAT_1458cebc0;
void* atexit_f(void (*)());
void QInstanceS_2_destroy_Instance_2();
void QInstanceS_2_destroy_Instance_3();
void QInstanceS_2_destroy_Instance_4();

void init_kProcedureStayAwayParamTypes()
{
    if ((DAT_1458cebc8 & 1) == 0)
    {
        DAT_1458cebc8 = DAT_1458cebc8 | 1;
        DAT_1458cebc0 = DAT_142c4b6d8;
        atexit_f(QInstanceS_2_destroy_Instance_4);
    }
    DAT_1436ccb90 = 0;
    DAT_1436ccb88 = &DAT_1458cebc0;
    DAT_1436ccb98 = "StayAwayDist";
    if ((DAT_1458cd1d0 & 1) == 0)
    {
        DAT_1458cd1c8 = DAT_142c49cf0;
        DAT_1458cd1d0 = DAT_1458cd1d0 | 1;
        atexit_f(QInstanceS_2_destroy_Instance_3);
    }
    DAT_1436ccba8 = 1;
    DAT_1436ccba0 = &DAT_1458cd1c8;
    DAT_1436ccbb0 = "PathGoalRadius";
    if ((DAT_1458cd1d0 & 1) == 0)
    {
        DAT_1458cd1c8 = DAT_142c49cf0;
        DAT_1458cd1d0 = DAT_1458cd1d0 | 1;
        atexit_f(QInstanceS_2_destroy_Instance_3);
    }
    DAT_1436ccbb8 = &DAT_1458cd1c8;
    DAT_1436ccbc0 = 1;
    DAT_1436ccbc8 = "AvoidNodeRadius";
    if ((DAT_1458cd1d0 & 1) == 0)
    {
        DAT_1458cd1c8 = DAT_142c49cf0;
        DAT_1458cd1d0 = DAT_1458cd1d0 | 1;
        atexit_f(QInstanceS_2_destroy_Instance_3);
    }
    DAT_1436ccbd0 = &DAT_1458cd1c8;
    DAT_1436ccbd8 = 1;
    DAT_1436ccbe0 = "Quiet";
    if ((DAT_1458cd1c0 & 1) == 0)
    {
        DAT_1458cd1b8 = DAT_142c49cc8;
        DAT_1458cd1c0 = DAT_1458cd1c0 | 1;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    DAT_1436ccbf0 = 0;
    DAT_1436ccbe8 = &DAT_1458cd1b8;
    DAT_1436ccbf8 = "FaceTarget";
    if ((DAT_1458cd1c0 & 1) == 0)
    {
        DAT_1458cd1b8 = DAT_142c49cc8;
        DAT_1458cd1c0 = DAT_1458cd1c0 | 1;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    DAT_1436ccc00 = &DAT_1458cd1b8;
    DAT_1436ccc08 = 0;
}
}   // namespace f4m_1429a1e80

// @f4 0x1429a2030
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429a2040 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458ceb84;
extern "C" float DAT_1458ceb88;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458ceb84 = v;
    DAT_1458ceb88 = v;
}
}   // namespace f4m_1429a2040

// @f4 0x1429a2060
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429a2070 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458ceb74;
extern "C" float DAT_1458ceb78;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458ceb74 = v;
    DAT_1458ceb78 = v;
}
}   // namespace f4m_1429a2070

// @f4 0x142b52270
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b52280 {
struct Resource
{
    virtual void Detach() = 0;
    virtual void DeleteThis() = 0;

    long referenceFlags;
};

struct ResourceSlot
{
    Resource* resource;
    uint64_t key;
};

extern ResourceSlot DAT_1438cd038[0x200000];

void destroy_HandleEntries()
{
    int32_t remaining = 0x1fffff;
    ResourceSlot* slot = DAT_1438cd038 + 0x200000;
    do
    {
        Resource* resource = (--slot)->resource;
        if (resource && ((_InterlockedExchangeAdd(&resource->referenceFlags, -1) - 1) & 0x3ff) == 0)
            resource->DeleteThis();
    } while (--remaining >= 0);
}
}   // namespace f4m_142b52280

// @f4 0x142b522d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b522e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b522e0

// @f4 0x142b522e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142b522f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b522f0

// @f4 0x142b522f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b52300 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142b52300

// @f4 0x142b52300
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142b52310 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142b52310

// @f4 0x142b52310
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b52320 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_11()
{
}
}   // namespace f4m_142b52320

// @f4 0x142b52320
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b52330 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_12()
{
}
}   // namespace f4m_142b52330

// @f4 0x142b52330
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''
namespace f4m_142b52340 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_2;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_4() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_2); }
}   // namespace f4m_142b52340

// @f4 0x142b52340
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureStayAwayParamTypes>::ProcedureTypeName''
namespace f4m_142b52350 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_5() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName); }
}   // namespace f4m_142b52350

// @f4 0x142b52350
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureTravelParamTypes>::ProcedureTypeName''
namespace f4m_142b52360 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_3;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_6() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_3); }
}   // namespace f4m_142b52360

// @f4 0x142b52360
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142b52370 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_2;
void BSFixedString_dtor(void *object);

void destroy_TypeName_13() { BSFixedString_dtor(&BGSTypedItem_TypeName_2); }
}   // namespace f4m_142b52370

// @f4 0x142b52370
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureStayAwayExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142b52380 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void destroy_TypeName_14() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace f4m_142b52380

// @f4 0x142b52380
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTravelExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142b52390 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_3;
void BSFixedString_dtor(void *object);

void destroy_TypeName_15() { BSFixedString_dtor(&BGSTypedItem_TypeName_3); }
}   // namespace f4m_142b52390

// @f4 0x142b52390
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''
namespace f4m_142b523a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_4;
void BSFixedString_dtor(void *object);

void destroy_TypeName_16() { BSFixedString_dtor(&BGSTypedItem_TypeName_4); }
}   // namespace f4m_142b523a0

// @f4 0x142b523a0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142b523b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_5;
void BSFixedString_dtor(void *object);

void destroy_TypeName_17() { BSFixedString_dtor(&BGSTypedItem_TypeName_5); }
}   // namespace f4m_142b523b0

// @f4 0x142b523b0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142b523c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_6;
void BSFixedString_dtor(void *object);

void destroy_TypeName_18() { BSFixedString_dtor(&BGSTypedItem_TypeName_6); }
}   // namespace f4m_142b523c0

// @f4 0x142b523c0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142b523d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_7;
void BSFixedString_dtor(void *object);

void destroy_TypeName_19() { BSFixedString_dtor(&BGSTypedItem_TypeName_7); }
}   // namespace f4m_142b523d0

// @f4 0x142b523d0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142b523e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_8;
void BSFixedString_dtor(void *object);

void destroy_TypeName_20() { BSFixedString_dtor(&BGSTypedItem_TypeName_8); }
}   // namespace f4m_142b523e0

// @f4 0x142b523e0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142b523f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_9;
void BSFixedString_dtor(void *object);

void destroy_TypeName_21() { BSFixedString_dtor(&BGSTypedItem_TypeName_9); }
}   // namespace f4m_142b523f0

// @f4 0x142b523f0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142b52400 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_10;
void BSFixedString_dtor(void *object);

void destroy_TypeName_22() { BSFixedString_dtor(&BGSTypedItem_TypeName_10); }
}   // namespace f4m_142b52400

// @f4 0x142b52400
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142b52410 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_11;
void BSFixedString_dtor(void *object);

void destroy_TypeName_23() { BSFixedString_dtor(&BGSTypedItem_TypeName_11); }
}   // namespace f4m_142b52410

// @f4 0x142b52410
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142b52420 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_12;
void BSFixedString_dtor(void *object);

void destroy_TypeName_24() { BSFixedString_dtor(&BGSTypedItem_TypeName_12); }
}   // namespace f4m_142b52420

// @f4 0x142b52420
// `BGSPackageDataTypeCheck<IAITarget,BGSPackageDataObjectList>::QInstanceS'::`2'::`dynamic atexit destructor for 'Instance''
namespace f4m_142b52430 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49858;
extern void* DAT_1458cebc0;

void QInstanceS_2_destroy_Instance_4()
{
    DAT_1458cebc0 = &DAT_142c49858;
}
}   // namespace f4m_142b52430

// @f4 0x142b52430
// `BGSProcedureStayAway::InitSDM'::`2'::`dynamic atexit destructor for 'autoRegBGSProcedureStayAway''
namespace f4m_142b52440 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* autoRegBGSProcedureStayAway_f;

void InitSDM_2_destroy_autoRegBGSProcedureStayAway_2()
{
    autoRegBGSProcedureStayAway_f = &DAT_142c49d38;
}
}   // namespace f4m_142b52440

#include "f4_common.h"
#include "BSFixedString.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include <stdint.h>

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

// @f4 0x142b52350
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureTravelParamTypes>::ProcedureTypeName''
namespace f4m_142b52360 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_3;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_6() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_3); }
}   // namespace f4m_142b52360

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

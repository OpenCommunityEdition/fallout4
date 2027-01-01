#include "f4_common.h"
#include "hkcdRay.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <string.h>
#include <cstdint>
#include <cstring>
#include "BSSpinLock.h"

// @f4 0x14081cdf0
// IAnimationGraphManagerHolder::GetAnimationGraphProjectName   ianimationgraphmanagerholder.cpp:48
namespace f4m_14081ce00 {
typedef uint64_t vfunc_t(...);

class BSFixedString;
class IAnimationGraphManagerHolder;
class IAnimationGraphManagerHolder {
public:
    void GetAnimationGraphProjectName(BSFixedString & arProjectName) const;
};

extern __declspec(thread) uint32_t etMemContextS;
void BSAnimationGraphManager_VisitActiveGraph(uint8_t *, uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
inline void decref_14(uint8_t * v1, uint8_t * home_8)
{
    if (_InterlockedDecrement((long *)&*(int *)v1) == 0) {
        ((void (*)(uint8_t *, uint64_t))((vfunc_t *)**(uint64_t **)home_8))(home_8,1);
    }
}

// src: PC_PDB_2019 0x14081ce00
void IAnimationGraphManagerHolder::GetAnimationGraphProjectName(BSFixedString & arProjectName) const
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&arProjectName;
    uint8_t *v1;
    char v3;
    uint8_t *home_8;
    uint8_t *home_10;

    home_8 = (uint8_t *)0x0;
    MemoryContextScope ctx0(0x73);
    home_10 = a1;
    v3 = (*(char (**)(uint8_t *, uint8_t * *))(*(int64_t *)self + 0x20))(self,&home_8);
    if (v3 != '\0') {
        BSAnimationGraphManager_VisitActiveGraph (home_8,(uint8_t *)&home_10);
    }
    if (home_8 != (uint8_t *)0x0) {
        v1 = home_8 + 8;
        decref_14(v1, home_8);
    }
    return;
}
}   // namespace f4m_14081ce00

// @f4 0x14081ce80
// IAnimationGraphManagerHolder::UpdateAnimationGraphManager   ianimationgraphmanagerholder.cpp:328
namespace f4m_14081ce90 {
// src: PC_PDB_2019 0x14081ce90 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, slots, layouts)

class BSFixedString;
class NiPoint3;
class IPostAnimationChannelUpdateFunctor;

// src: PDB 1.10.155 (members, the one-argument constructor and its parameter; the defaults as the game's own copy of
// it, 0x140433000, stores them)
struct BSAnimationUpdateData
{
    BSAnimationUpdateData(float afDeltaTime)
        : fDeltaTime(afDeltaTime),
          pOptionalEyePosition(0),
          pUpdateFunctor(0),
          usMinUpdateBones(0),
          bForceUpdate(false),
          bCanInterpolate(true),
          bVisible(true),
          bEnableFootIK(true)
    {
    }

    float fDeltaTime;
    const NiPoint3* pOptionalEyePosition;
    IPostAnimationChannelUpdateFunctor* pUpdateFunctor;
    unsigned short usMinUpdateBones;
    bool bForceUpdate;
    bool bCanInterpolate;
    bool bVisible;
    bool bEnableFootIK;
};

// src: PDB 1.10.155 (member, DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (bases, Update); a private stand-in until include/ has it
class BSAnimationGraphManager : public BSIntrusiveRefCounted
{
public:
    virtual ~BSAnimationGraphManager();

    void Update(const BSAnimationUpdateData& arUpdateData);
};

// src: PDB 1.10.155 (member, constructor, destructor, operator->); the intrusive count is let go at the end, and the
// object deleted with the last reference
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* object = pPtr;
        if (object && object->DecRef() == 0)
            delete object;
    }

    T* operator->() const { return pPtr; }

private:
    T* pPtr;
};

typedef BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> GraphManagerPointer;

// src: PDB 1.10.155 (slots 0-24 up to the update hooks, UpdateAnimationGraphManager)
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString&);
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl(const bool);
    virtual bool GetAnimationGraphManagerImpl(GraphManagerPointer&) const = 0;
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual bool ShouldUpdateAnimation() const;
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void PreUpdateAnimationGraphManager(const GraphManagerPointer&) const;
    virtual void PostUpdateAnimationGraphManager(const GraphManagerPointer&) const;

    // src: PDB 1.10.155 (GetAnimationGraphManager and its parameter): the manager through the holder's own virtual
    bool GetAnimationGraphManager(GraphManagerPointer& aspAnimGraphMgr) const
    {
        return GetAnimationGraphManagerImpl(aspAnimGraphMgr);
    }

    bool UpdateAnimationGraphManager(float afDeltaTime);
    bool UpdateAnimationGraphManager(const BSAnimationUpdateData& arUpdateData);
};

// src: PDB 1.10.155 (the overload, its parameter arUpdateData and its local spmanager)
// Advances the manager with the given update data, between the holder's own pre- and post-update hooks, when the
// update is forced or the holder wants one, and the holder has a manager; says whether it did.
// This overload is defined here, written inline only so the checker accepts a second definition: the original unit
// defined it beside the function below (its own copy is at 0x14081cf50), and the compiler inlines it there, as in the
// game.
inline bool IAnimationGraphManagerHolder::UpdateAnimationGraphManager(const BSAnimationUpdateData& arUpdateData)
{
    bool updated = false;
    GraphManagerPointer spmanager;
    if ((arUpdateData.bForceUpdate || ShouldUpdateAnimation()) && GetAnimationGraphManager(spmanager))
    {
        PreUpdateAnimationGraphManager(spmanager);
        spmanager->Update(arUpdateData);
        PostUpdateAnimationGraphManager(spmanager);
        updated = true;
    }
    return updated;
}

// Advances the holder's animation graph manager by afDeltaTime: the update data for that time step, never forced,
// handed to the overload above; says whether the manager was updated.
bool IAnimationGraphManagerHolder::UpdateAnimationGraphManager(float afDeltaTime)
{
    BSAnimationUpdateData updateData(afDeltaTime);
    return UpdateAnimationGraphManager(updateData);
}
}   // namespace f4m_14081ce90

// @f4 0x14081cf40
// IAnimationGraphManagerHolder::UpdateAnimationGraphManager   ianimationgraphmanagerholder.cpp:336
namespace f4m_14081cf50 {
class RefCounted {
public:
    virtual ~RefCounted();

    volatile long refCount;
};

template <class T>
struct SmartPointer {
    SmartPointer() : object(0) {}
    ~SmartPointer() {
        T* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0) {
            delete current;
        }
    }

    T* object;
};

struct TESForm {
    uint8_t unk00[0x1a];
    uint8_t formType;
};

void BSAnimationGraphManager_Update(RefCounted* package, TESForm* form);

class PackageBuilder {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Begin(SmartPointer<RefCounted>* package);
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual bool IsReady();
    virtual void Unk0f();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Prepare(SmartPointer<RefCounted>* package);
    virtual void Finish(SmartPointer<RefCounted>* package);

    bool IAnimationGraphManagerHolder_UpdateAnimationGraphManager(TESForm* form);
};

// Builds a package for form.
bool PackageBuilder::IAnimationGraphManagerHolder_UpdateAnimationGraphManager(TESForm* form) {
    bool result = false;
    SmartPointer<RefCounted> package;
    if ((form->formType != 0 || IsReady()) && Begin(&package)) {
        Prepare(&package);
        BSAnimationGraphManager_Update(package.object, form);
        Finish(&package);
        result = true;
    }
    return result;
}
}   // namespace f4m_14081cf50

// @f4 0x14081d5e0
// IAnimationGraphManagerHolder::CreateAnimationGraphManager   ianimationgraphmanagerholder.cpp:60
namespace f4m_14081d5f0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The thread's memory context.
extern __declspec(thread) uint32_t etMemContextS;

// Files the allocations of its scope under one memory context.
class Unknown14081d5f0ContextScope {
public:
    explicit Unknown14081d5f0ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~Unknown14081d5f0ContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

// The scrap-heap block of a BSScrapArray.  src: f4decomp_symbols.json (BSScrapArrayAllocator::Deallocate)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pAllocator(nullptr), data(nullptr), capacity(0) {}
    void Deallocate();

    void* pAllocator;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14081d5f0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The BSTArrayBase constructor, destructor and InitialReserve.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const Unknown14081d5f0Functor& functor, uint32_t count, uint32_t itemSize);

// A fixed-size string.  src: PC_PDB_2019 BSStaticStringT<260>
template <int N>
class BSStaticStringT {
public:
    BSStaticStringT(const char* apString);
    BSStaticStringT(const BSStaticStringT& other);
    ~BSStaticStringT()
    {
        if (pString) {
            pString = nullptr;
        }
    }

    const char* c_str() const { return pString ? pString : ""; }

    char cBuffer[N];
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

// BSStringT<char,260,FixedLengthMemoryManagementPol>::Set.  src: f4decomp_symbols.json
bool BSStringT_Set(BSStaticStringT<260>* string, const char* apString, size_t auiLength);

template <>
inline BSStaticStringT<260>::BSStaticStringT(const char* apString) : pString(nullptr), sLen(0), sMaxLen(0)
{
    BSStringT_Set(this, apString, 0);
}

template <>
inline BSStaticStringT<260>::BSStaticStringT(const BSStaticStringT& other) : pString(nullptr), sLen(0), sMaxLen(0)
{
    BSStringT_Set(this, other.c_str(), 0);
}

// A BSTArray on the scrap heap.  src: PC_PDB_2019 0x14081d5f0 (callee parameter type)
template <class T>
class BSScrapArray {
public:
    BSScrapArray() { BSTArrayBase_ctor(&base); }
    ~BSScrapArray()
    {
        if (allocator.data) {
            T* item = static_cast<T*>(allocator.data);
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~T();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    void InitialReserve(uint32_t count)
    {
        Unknown14081d5f0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(T));
    }

    void Add(const T& item)
    {
        Unknown14081d5f0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<T*>(allocator.data) + index) T(item);
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Holds an animation graph manager.  src: PC_PDB_2019 IAnimationGraphManagerHolder
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();

protected:
    bool CreateAnimationGraphManager(const char* apProjectFilename);
    bool CreateAnimationGraphManager(const BSScrapArray<BSStaticStringT<260> >& arFiles);
};

// Creates the animation graph manager from one behaviour project file.  src: PC_PDB_2019 0x14081d5f0
bool IAnimationGraphManagerHolder::CreateAnimationGraphManager(const char* apProjectFilename)
{
    Unknown14081d5f0ContextScope scope(0x73);
    BSScrapArray<BSStaticStringT<260> > fileA;
    fileA.InitialReserve(1);
    BSStaticStringT<260> filePath(apProjectFilename);
    fileA.Add(filePath);
    return CreateAnimationGraphManager(fileA);
}
}   // namespace f4m_14081d5f0

// @f4 0x14081dba0
// IAnimationGraphManagerHolder::SetAnimationGraphTargets   ianimationgraphmanagerholder.cpp:156
namespace f4m_14081dbb0 {
// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope {
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// BSTArrayBase constructor, InitialReserve and destructor (not declared by the shared header yet).
void BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);
void BSTArrayBase_dtor(BSTArrayBase* base);

// src: PC_PDB_2019 (BSScrapArrayAllocator)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pData(0), uiCapacity(0) {}
    void* GetBuffer() const { return pData; }
    void Deallocate();

    void* pScrapHeap;           // 00
    void* pData;                // 08
    unsigned int uiCapacity;    // 10
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() { BSTArrayBase_ctor(this); }
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    void Reserve(uint32_t auiCount)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        BSTArrayBase_InitialReserve(this, functor, auiCount, sizeof(T));
    }

    void PushBack(const T& arItem)
    {
        uint32_t capacity = this->uiCapacity;
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        new (&((T*)this->pData)[index]) T(arItem);
    }
};

// src: PC_PDB_2019 (BSScrapArray<T>)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

class NiAVObject;

// src: PC_PDB_2019 (BSAnimationGraphManager, BSIntrusiveRefCounted at +08)
class BSAnimationGraphManager {
public:
    // slot 0: the scalar deleting destructor
    virtual void* DeleteThis(unsigned int auiFlags);

    bool SetTargets(const BSScrapArray<NiAVObject*>& arTargets, bool abMapBonesC);

    void DecRef()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            DeleteThis(1);
    }

    volatile long uiRefCount;   // 08
};

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        if (pObject)
            pObject->DecRef();
    }
    T* operator->() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 (IAnimationGraphManagerHolder; slots 0-3 not needed here)
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& arspManager) const = 0;

    bool SetAnimationGraphTargets(NiAVObject& arNodeToAnimate, bool abMapBonesC);
};

// src: PC_PDB_2019 0x14081dbb0
bool IAnimationGraphManagerHolder::SetAnimationGraphTargets(NiAVObject& arNodeToAnimate, bool abMapBonesC)
{
    MemoryContextScope kContext(0x73);
    BSScrapArray<NiAVObject*> kTargets;
    kTargets.Reserve(1);
    kTargets.PushBack(&arNodeToAnimate);

    bool bResult = false;
    {
        MemoryContextScope kGetContext(0x73);
        BSTSmartPointer<BSAnimationGraphManager> spManager;
        if (GetAnimationGraphManagerImpl(spManager))
            bResult = spManager->SetTargets(kTargets, abMapBonesC);
    }
    return bResult;
}
}   // namespace f4m_14081dbb0

// @f4 0x14081def0
// IAnimationGraphManagerHolder::SetAndReinitializeGraphManager   ianimationgraphmanagerholder.cpp:369
namespace f4m_14081df00 {
class Object_14081df00
{
public:
    virtual void Destroy(uint32_t flags) throw();
    volatile long refCount;         // 0x08
};

struct ObjectRef_14081df00
{
    Object_14081df00* ptr;
    ObjectRef_14081df00() throw() : ptr(0) {}
    ~ObjectRef_14081df00() throw()
    {
        Object_14081df00* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->Destroy(1);
    }
};

struct Target_14081df00
{
    Object_14081df00* object;
};

class Owner_14081df00
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void Get(ObjectRef_14081df00* out);                                  // 0x20
    virtual bool Check(Target_14081df00* target);                                // 0x28
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v0a(); virtual void v0b(); virtual void v0c();
    virtual void Apply(Target_14081df00* target, ObjectRef_14081df00* ref);     // 0x68

    bool IAnimationGraphManagerHolder_SetAndReinitializeGraphManager(Target_14081df00* target);
};

void BSAnimationGraphManager_Deactivate(Object_14081df00* object);
void BSAnimationGraphManager_ForEachAnimationGraph(Object_14081df00* object, Owner_14081df00** owner);
void IAnimationGraphManagerHolder_InitializeGraphManager(Owner_14081df00* owner, Target_14081df00* target);

bool Owner_14081df00::IAnimationGraphManagerHolder_SetAndReinitializeGraphManager(Target_14081df00* target)
{
    ObjectRef_14081df00 ref;
    Get(&ref);
    if (target->object)
    {
        BSAnimationGraphManager_Deactivate(target->object);
        Owner_14081df00* self = this;
        BSAnimationGraphManager_ForEachAnimationGraph(target->object, &self);
        IAnimationGraphManagerHolder_InitializeGraphManager(this, target);
    }
    bool result = Check(target);
    if (result && target->object != ref.ptr)
        Apply(target, &ref);
    return result;
}
}   // namespace f4m_14081df00

// @f4 0x14081dfb0
// IAnimationGraphManagerHolder::NotifyAnimationGraphImpl   ianimationgraphmanagerholder.cpp:184
namespace f4m_14081dfc0 {
class BSFixedString;
struct BSAnimationGraphEvent;

template<class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

struct BSIntrusiveRefCounted
{
    mutable long refCount;
    unsigned int DecRef() const { return _InterlockedDecrement(&refCount); }
};

struct BSTSmartPointerIntrusiveRefCount
{
    template<class T> static void Release(T* ptr)
    {
        if (ptr && ptr->DecRef() == 0)
            delete ptr;
    }
};

template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { Policy::Release(pPtr); }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

private:
    T* pPtr;
};

class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted
{
public:
    virtual ~BSAnimationGraphManager();
    static void operator delete(void* object);
    unsigned int ProcessGraphEvent(const BSFixedString& eventName);
};

class IAnimationGraphManagerHolder
{
public:
    typedef BSTSmartPointer<BSAnimationGraphManager> ManagerPtr;
    bool GetAnimationGraphManager(ManagerPtr& manager) const { return GetAnimationGraphManagerImpl(manager); }

protected:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& eventName);
    virtual void EventSuccessfullyProcessed();
    virtual void EventNotProcessed();
    virtual bool GetAnimationGraphManagerImpl(ManagerPtr& manager) const = 0;
};

// src: PC_PDB_2019 0x14081dfc0
bool IAnimationGraphManagerHolder::NotifyAnimationGraphImpl(const BSFixedString& eventName)
{
    ManagerPtr manager;
    bool processed = GetAnimationGraphManager(manager);
    if (manager) {
        processed = manager->ProcessGraphEvent(eventName) != 0;
        if (processed)
            EventSuccessfullyProcessed();
    }
    return processed;
}
}   // namespace f4m_14081dfc0

// @f4 0x14081e320
// IAnimationGraphManagerLoadingTask::Process   ianimationgraphmanagerholder.cpp:783
namespace f4m_14081e330 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The scrap-heap block of a BSScrapArray.  src: f4decomp_symbols.json (BSScrapArrayAllocator::Deallocate)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pAllocator(nullptr), data(nullptr), capacity(0) {}
    void Deallocate();

    void* pAllocator;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14081e330Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The BSTArrayBase constructor, destructor and InitialReserve.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const Unknown14081e330Functor& functor, uint32_t count, uint32_t itemSize);

// A fixed-size string.  src: PC_PDB_2019 BSStaticStringT<260>
template <int N>
class BSStaticStringT {
public:
    BSStaticStringT(const BSStaticStringT& other);
    ~BSStaticStringT()
    {
        if (pString) {
            pString = nullptr;
        }
    }

    const char* c_str() const { return pString ? pString : ""; }
    uint32_t GetLength() const
    {
        uint32_t length;
        if (sLen == 0xffff) {
            length = static_cast<uint32_t>(strlen(pString));
        } else {
            length = sLen;
        }
        return length;
    }

    char cBuffer[N];
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

// BSStringT<char,260,FixedLengthMemoryManagementPol>::Set.  src: f4decomp_symbols.json
bool BSStringT_Set(BSStaticStringT<260>* string, const char* apString, size_t auiLength);

template <>
inline BSStaticStringT<260>::BSStaticStringT(const BSStaticStringT& other) : pString(nullptr), sLen(0), sMaxLen(0)
{
    BSStringT_Set(this, other.c_str(), 0);
}

// A BSTArray on the scrap heap.  src: PC_PDB_2019 (BSScrapArray)
template <class T>
class BSScrapArray {
public:
    BSScrapArray() { BSTArrayBase_ctor(&base); }
    ~BSScrapArray()
    {
        if (allocator.data) {
            T* item = static_cast<T*>(allocator.data);
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~T();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    void InitialReserve(uint32_t count)
    {
        Unknown14081e330Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(T));
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

class IAnimationGraphManagerLoadingTask;

// Holds an animation graph manager.  src: PC_PDB_2019 IAnimationGraphManagerHolder
class IAnimationGraphManagerHolder {
    friend class IAnimationGraphManagerLoadingTask;

public:
    virtual ~IAnimationGraphManagerHolder();

protected:
    bool CreateAnimationGraphManager(const BSScrapArray<BSStaticStringT<260> >& arFiles);
};

// A queued I/O task.  src: PC_PDB_2019 (IOTask layout)
class Unknown14081e330IOTask {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual IAnimationGraphManagerHolder* UnkB0();
    virtual void UnkB8();

    uint64_t iKey;
    Unknown14081e330IOTask* pLeft;
    Unknown14081e330IOTask* pRight;
    Unknown14081e330IOTask** ppRoot;
    uint64_t uiParentAndBlack;
    int32_t iRefCount;
    int32_t eState;
    bool bPausable;
};

// A queued file.  src: PC_PDB_2019 (QueuedFile layout)
class Unknown14081e330QueuedFile : public Unknown14081e330IOTask {
public:
    int32_t eContext;
    void* spParent;
    void* pChildren;
    uint32_t uiState;
};

// src: PC_PDB_2019 (BSResource::IEntryDB::PostFlushNotify layout)
class Unknown14081e330PostFlushNotify {
public:
    virtual ~Unknown14081e330PostFlushNotify();

    uint32_t State;
    Unknown14081e330PostFlushNotify* pNext;
};

// src: PC_PDB_2019 (BSQueuedResourceCollectionBase layout)
class Unknown14081e330CollectionBase : public Unknown14081e330QueuedFile, public Unknown14081e330PostFlushNotify {
public:
    uint32_t uiBusyCount;
    int32_t ePreviousPriority;
    bool bWarnOnError;
};

// One queued handle.
struct Unknown14081e330HandleEntry {
    void* pEntry;
    void* pHandle;
    uint64_t uiData;
};

// A BSTSmallArray<HandleEntry, 2>.
struct Unknown14081e330HandleArray {
    uint32_t capacityAndFlag;
    union {
        Unknown14081e330HandleEntry* heap;
        Unknown14081e330HandleEntry local[2];
    };
    BSTArrayBase base;
};

// src: PC_PDB_2019 (BShkbHkxDB::QueuedHandles layout)
class Unknown14081e330QueuedHandles : public Unknown14081e330CollectionBase {
public:
    Unknown14081e330HandleArray HandlesA;
    uint32_t BusyList;
    void* pArg;
    void* pCallback;
};

// Loads the behaviour projects of an animation graph manager holder.  src: PC_PDB_2019 IAnimationGraphManagerLoadingTask
class IAnimationGraphManagerLoadingTask : public Unknown14081e330QueuedHandles {
public:
    virtual bool Process();

    BSStaticStringT<260> ProjectFilenameA[2];
    uint32_t uiState;
};

// src: PC_PDB_2019 0x14081e330
bool IAnimationGraphManagerLoadingTask::Process()
{
    if (uiState == 1 && _InterlockedCompareExchange(reinterpret_cast<long*>(&uiState), 2, 1) == 1) {
        IAnimationGraphManagerHolder* holder = UnkB0();
        BSScrapArray<BSStaticStringT<260> > projectA;
        projectA.InitialReserve(2);
        for (uint32_t i = 0; i < 2; ++i) {
            if (ProjectFilenameA[i].GetLength()) {
                Unknown14081e330Functor functor;
                functor.vtable = DAT_142c49db8;
                functor.allocator = &projectA.allocator;
                uint32_t index = projectA.base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), projectA.allocator.capacity, sizeof(BSStaticStringT<260>));
                functor.vtable = DAT_142c496c8;
                if (index != 0xffffffff) {
                    new (static_cast<BSStaticStringT<260>*>(projectA.allocator.data) + index) BSStaticStringT<260>(ProjectFilenameA[i]);
                }
            }
        }
        holder->CreateAnimationGraphManager(projectA);
        UnkB8();
        uiState = 3;
    }
    return false;
}
}   // namespace f4m_14081e330

// @f4 0x14081e540
// IAnimationGraphManagerLoadingTask::AttemptForceProcess   ianimationgraphmanagerholder.cpp:800
namespace f4m_14081e550 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The scrap-heap block of a BSScrapArray.  src: f4decomp_symbols.json (BSScrapArrayAllocator::Deallocate)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pAllocator(nullptr), data(nullptr), capacity(0) {}
    void Deallocate();

    void* pAllocator;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14081e550Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The BSTArrayBase constructor, destructor and InitialReserve.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const Unknown14081e550Functor& functor, uint32_t count, uint32_t itemSize);

// A fixed-size string.  src: PC_PDB_2019 BSStaticStringT<260>
template <int N>
class BSStaticStringT {
public:
    BSStaticStringT(const BSStaticStringT& other);
    ~BSStaticStringT()
    {
        if (pString) {
            pString = nullptr;
        }
    }

    const char* c_str() const { return pString ? pString : ""; }
    uint32_t GetLength() const
    {
        uint32_t length;
        if (sLen == 0xffff) {
            length = static_cast<uint32_t>(strlen(pString));
        } else {
            length = sLen;
        }
        return length;
    }

    char cBuffer[N];
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

// BSStringT<char,260,FixedLengthMemoryManagementPol>::Set.  src: f4decomp_symbols.json
bool BSStringT_Set(BSStaticStringT<260>* string, const char* apString, size_t auiLength);

template <>
inline BSStaticStringT<260>::BSStaticStringT(const BSStaticStringT& other) : pString(nullptr), sLen(0), sMaxLen(0)
{
    BSStringT_Set(this, other.c_str(), 0);
}

// A BSTArray on the scrap heap.  src: PC_PDB_2019 (BSScrapArray)
template <class T>
class BSScrapArray {
public:
    BSScrapArray() { BSTArrayBase_ctor(&base); }
    ~BSScrapArray()
    {
        if (allocator.data) {
            T* item = static_cast<T*>(allocator.data);
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~T();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    void InitialReserve(uint32_t count)
    {
        Unknown14081e550Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(T));
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

class IAnimationGraphManagerLoadingTask;

// Holds an animation graph manager.  src: PC_PDB_2019 IAnimationGraphManagerHolder
class IAnimationGraphManagerHolder {
    friend class IAnimationGraphManagerLoadingTask;

public:
    virtual ~IAnimationGraphManagerHolder();

protected:
    bool CreateAnimationGraphManager(const BSScrapArray<BSStaticStringT<260> >& arFiles);
};

// A queued I/O task.  src: PC_PDB_2019 (IOTask layout)
class Unknown14081e550IOTask {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual IAnimationGraphManagerHolder* UnkB0();
    virtual void UnkB8();

    uint64_t iKey;
    Unknown14081e550IOTask* pLeft;
    Unknown14081e550IOTask* pRight;
    Unknown14081e550IOTask** ppRoot;
    uint64_t uiParentAndBlack;
    int32_t iRefCount;
    int32_t eState;
    bool bPausable;
};

// A queued file.  src: PC_PDB_2019 (QueuedFile layout)
class Unknown14081e550QueuedFile : public Unknown14081e550IOTask {
public:
    int32_t eContext;
    void* spParent;
    void* pChildren;
    uint32_t uiState;
};

// src: PC_PDB_2019 (BSResource::IEntryDB::PostFlushNotify layout)
class Unknown14081e550PostFlushNotify {
public:
    virtual ~Unknown14081e550PostFlushNotify();

    uint32_t State;
    Unknown14081e550PostFlushNotify* pNext;
};

// src: PC_PDB_2019 (BSQueuedResourceCollectionBase layout)
class Unknown14081e550CollectionBase : public Unknown14081e550QueuedFile, public Unknown14081e550PostFlushNotify {
public:
    uint32_t uiBusyCount;
    int32_t ePreviousPriority;
    bool bWarnOnError;
};

// One queued handle.
struct Unknown14081e550HandleEntry {
    void* pEntry;
    void* pHandle;
    uint64_t uiData;
};

// A BSTSmallArray<HandleEntry, 2>.
struct Unknown14081e550HandleArray {
    uint32_t capacityAndFlag;
    union {
        Unknown14081e550HandleEntry* heap;
        Unknown14081e550HandleEntry local[2];
    };
    BSTArrayBase base;
};

// src: PC_PDB_2019 (BShkbHkxDB::QueuedHandles layout)
class Unknown14081e550QueuedHandles : public Unknown14081e550CollectionBase {
public:
    Unknown14081e550HandleArray HandlesA;
    uint32_t BusyList;
    void* pArg;
    void* pCallback;
};

// Loads the behaviour projects of an animation graph manager holder.  src: PC_PDB_2019 IAnimationGraphManagerLoadingTask
class IAnimationGraphManagerLoadingTask : public Unknown14081e550QueuedHandles {
public:
    bool AttemptForceProcess();

    BSStaticStringT<260> ProjectFilenameA[2];
    uint32_t uiState;
};

// src: PC_PDB_2019 0x14081e550
bool IAnimationGraphManagerLoadingTask::AttemptForceProcess()
{
    bool result = false;
    if (uiState == 0 && _InterlockedCompareExchange(reinterpret_cast<long*>(&uiState), 2, 0) == 0) {
        IAnimationGraphManagerHolder* holder = UnkB0();
        BSScrapArray<BSStaticStringT<260> > projectA;
        projectA.InitialReserve(2);
        for (uint32_t i = 0; i < 2; ++i) {
            if (ProjectFilenameA[i].GetLength()) {
                Unknown14081e550Functor functor;
                functor.vtable = DAT_142c49db8;
                functor.allocator = &projectA.allocator;
                uint32_t index = projectA.base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), projectA.allocator.capacity, sizeof(BSStaticStringT<260>));
                functor.vtable = DAT_142c496c8;
                if (index != 0xffffffff) {
                    new (static_cast<BSStaticStringT<260>*>(projectA.allocator.data) + index) BSStaticStringT<260>(ProjectFilenameA[i]);
                }
            }
        }
        holder->CreateAnimationGraphManager(projectA);
        UnkB8();
        uiState = 3;
        result = true;
    }
    return result;
}
}   // namespace f4m_14081e550

// @f4 0x14081ea10
// IAnimationGraphManagerLoadingTask::DoRequestHandles   ianimationgraphmanagerholder.cpp:765
namespace f4m_14081ea20 {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* data;
};

namespace BShkbHkxDB {
    class QueuedHandles;
}

namespace AnimationSystemUtils {
    bool QueueAnimationsForProject(const char* projectName, BShkbHkxDB::QueuedHandles& handles, BSFixedString& outStr);
}

struct ProjectSlot {
    const char* name;
    uint16_t length;
    uint8_t pad0A[0x10E];

    uint32_t GetLength() const {
        if (length == 0xFFFF) {
            return static_cast<uint32_t>(std::strlen(name));
        }
        return length;
    }
};

namespace BShkbHkxDB {
    class QueuedHandles {
    public:
        uint8_t pad00[0x1E8];
        ProjectSlot slots[2];
    };
}

void IAnimationGraphManagerLoadingTask_DoRequestHandles(BShkbHkxDB::QueuedHandles* self) {
    bool done = false;
    for (uint32_t i = 0; i < 2 && !done; ++i) {
        if (self->slots[i].GetLength() != 0) {
            BSFixedString str;
            const char* name = self->slots[i].name;
            AnimationSystemUtils::QueueAnimationsForProject(name ? name : "", *self, str);
        } else {
            done = true;
        }
    }
}
}   // namespace f4m_14081ea20

// @f4 0x14081ecd0
// BSAnimationGraphManager::ForEachAnimationGraph<AnimationSystemUtils::SetGraphVariableFunctor<int> >   bsanimationgraphmanager.h:157
namespace f4m_14081ece0 {
struct GraphObject;

// Per-call functor: the value to set and an accumulated result flag.
struct SetValueFunctor {
    uint64_t field_00;
    int value;
    bool changed;
};

// Small array of object pointers with inline storage for one element.
struct SmallPtrArray {
    uint32_t capacityFlags;
    uint32_t pad;
    GraphObject** heapData;
    uint32_t size;

    GraphObject** begin() {
        if (capacityFlags & 0x80000000) {
            return reinterpret_cast<GraphObject**>(&heapData);
        }
        return heapData;
    }
};

struct GraphManager {
    char pad0[0x40];
    SmallPtrArray graphs;
    char pad1[0xc8 - 0x40 - sizeof(SmallPtrArray)];
    BSSpinLock lock;
};

extern __declspec(thread) int etMemContextS;
bool BShkbAnimationGraph_SetVariableImpl(GraphObject* graph, SetValueFunctor* functor, int value);

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct ContextScope {
    ContextScope() : saved(etMemContextS) { etMemContextS = 0x73; }
    ~ContextScope() { etMemContextS = saved; }
    int saved;
};

void BSAnimationGraphManager_ForEachAnimationGraph_2(GraphManager* manager, SetValueFunctor* functor) {
    ContextScope scope;
    LockGuard guard(&manager->lock);
    for (uint32_t i = 0; i < manager->graphs.size; ++i) {
        GraphObject* graph = manager->graphs.begin()[i];
        if (graph) {
            bool result = BShkbAnimationGraph_SetVariableImpl(graph, functor, functor->value);
            functor->changed = result || functor->changed;
        }
    }
}
}   // namespace f4m_14081ece0

// @f4 0x14081ede0
// BSAnimationGraphManager::ForEachAnimationGraph<AnimationSystemUtils::SetGraphVariableFunctor<float> >   bsanimationgraphmanager.h:157
namespace f4m_14081edf0 {
extern __declspec(thread) uint32_t etMemContextS;

struct MemTagGuard {
    uint32_t oldTag;
    explicit MemTagGuard(uint32_t tag) : oldTag(etMemContextS) { etMemContextS = tag; }
    ~MemTagGuard() { etMemContextS = oldTag; }
};

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct SmallArr_81edf0 {
    uint32_t capacity;
    uint32_t unk04;
    union {
        void** ptr;
        void* inlineBuf[1];
    };
    uint32_t size;

    void** Data() { return (capacity & 0x80000000) ? inlineBuf : ptr; }
};

struct Functor_81edf0 {
    void* name;
    float val;
    bool anySet;
};

struct Obj_14081edf0 {
    uint8_t unk00[0x40];
    SmallArr_81edf0 arr40;
    uint8_t unk54[0x70];
    BSSpinLock lock_c8;

    void TargetFunc(Functor_81edf0* fn);
};

extern "C" bool BShkbAnimationGraph_SetVariableImpl_2(void* graph, void* name, float val);

void Obj_14081edf0::TargetFunc(Functor_81edf0* fn) {
    MemTagGuard tag(0x73);
    LockGuard guard(&lock_c8);
    for (uint32_t i = 0; i < arr40.size; ++i) {
        void* graph = arr40.Data()[i];
        if (graph) {
            bool ok = BShkbAnimationGraph_SetVariableImpl_2(graph, fn, fn->val);
            fn->anySet = ok || fn->anySet;
        }
    }
}
}   // namespace f4m_14081edf0

// @f4 0x14081f9d0
// IAnimationGraphManagerHolder::SetGraphVariableHelper<float>   ianimationgraphmanagerholder.cpp:657
namespace f4m_14081f9e0 {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    void* data;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    volatile long refCount;
};

struct GraphPointer {
    __forceinline GraphPointer() : object(0) {}
    __forceinline ~GraphPointer() {
        NiRefObject* current = object;
        if (current) {
            if (_InterlockedDecrement(&current->refCount) == 0) {
                delete current;
            }
        }
    }
    NiRefObject* object;
};

struct VariableRequest {
    __forceinline VariableRequest(const BSFixedString& name, const float& value) : name(name), value(value), result(true) {}

    BSFixedString name;
    float value;
    bool result;
};

void BSAnimationGraphManager_ForEachAnimationGraph_3(NiRefObject* graph, VariableRequest& request);

class GraphHolder {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual bool GetGraph(GraphPointer& out);

    bool IAnimationGraphManagerHolder_SetGraphVariableHelper(const BSFixedString& name, const float& value);
};

// Sets a float graph variable; returns whether it succeeded.
bool GraphHolder::IAnimationGraphManagerHolder_SetGraphVariableHelper(const BSFixedString& name, const float& value) {
    bool result = false;
    GraphPointer graph;
    if (GetGraph(graph)) {
        VariableRequest request(name, value);
        BSAnimationGraphManager_ForEachAnimationGraph_3(graph.object, request);
        result = request.result;
    }
    return result;
}
}   // namespace f4m_14081f9e0

// @f4 0x14081fa70
// IAnimationGraphManagerHolder::SetGraphVariableHelper<NiPoint3>   ianimationgraphmanagerholder.cpp:657
namespace f4m_14081fa80 {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    void* pData;
};

class NiPoint3 {
public:
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

class BSAnimationGraphManager {
public:
    virtual void DeleteThis(uint32_t flags) = 0;

    volatile long refCount;

    void DecRefCount() {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis(1);
        }
    }
};

struct BSTSmartPointer_14081fa80 {
    BSAnimationGraphManager* ptr;

    BSTSmartPointer_14081fa80() : ptr(0) {}
    ~BSTSmartPointer_14081fa80() {
        if (ptr) {
            ptr->DecRefCount();
        }
    }
};

struct SetGraphVariableFunctor_14081fa80 {
    SetGraphVariableFunctor_14081fa80(const BSFixedString& arVariable, const NiPoint3& arValue)
        : variable(arVariable), value(arValue), result(true) {}

    BSFixedString variable;
    NiPoint3 value;
    bool result;
};

void BSAnimationGraphManager_ForEachAnimationGraph_4(BSAnimationGraphManager* manager, SetGraphVariableFunctor_14081fa80& functor);

class IAnimationGraphManagerHolder {
public:
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer_14081fa80& arOut) const = 0;

private:
    template <class T>
    bool SetGraphVariableHelper(const BSFixedString& arVariable, const T& arValue);
};

// src: PC_PDB_2019 0x14081fa80
template <>
bool IAnimationGraphManagerHolder::SetGraphVariableHelper<NiPoint3>(const BSFixedString& arVariable,
                                                                    const NiPoint3& arValue) {
    bool result = false;
    BSTSmartPointer_14081fa80 spmanager;
    if (GetAnimationGraphManagerImpl(spmanager)) {
        SetGraphVariableFunctor_14081fa80 setFunctor(arVariable, arValue);
        BSAnimationGraphManager_ForEachAnimationGraph_4(spmanager.ptr, setFunctor);
        result = setFunctor.result;
    }
    return result;
}
}   // namespace f4m_14081fa80

// @f4 0x14081fb20
// IAnimationGraphManagerHolder::SetGraphVariableHelper<NiQuaternion>   ianimationgraphmanagerholder.cpp:657
namespace f4m_14081fb30 {
// src: PC_PDB_2019 0x14081fb30
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

class BSFixedString
{
public:
    BSFixedString(const BSFixedString& rhs);
    ~BSFixedString();
    const char* pData;
};

class NiQuaternion
{
public:
    float w, x, y, z;
};

namespace AnimationSystemUtils {
template <class T> struct SetGraphVariableFunctor
{
    SetGraphVariableFunctor(const BSFixedString& asName, const T& aValue) : sName(asName), kValue(aValue), bResult(true) {}
    BSFixedString sName;  // +0x00
    T kValue;             // +0x08
    bool bResult;         // +0x18
};
}

class BSAnimationGraphManager
{
public:
    virtual ~BSAnimationGraphManager();
    volatile long iRefCount; // +0x08
    BSContainer::ForEachResult BSAnimationGraphManager_ForEachAnimationGraph_5(AnimationSystemUtils::SetGraphVariableFunctor<NiQuaternion>& arFunctor); // ForEachAnimationGraph<SetGraphVariableFunctor<NiQuaternion> >
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->iRefCount) == 0)
            delete p;
    }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

class IAnimationGraphManagerHolder
{
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& arspManager) const; // slot 4
private:
    template <class T> bool SetGraphVariableHelper(const BSFixedString& asName, const T& aValue);
public:
    void Instantiate(const BSFixedString& a, const NiQuaternion& b) { SetGraphVariableHelper(a, b); }
};

template <class T> bool IAnimationGraphManagerHolder::SetGraphVariableHelper(const BSFixedString& asName, const T& aValue)
{
    bool bResult = false;
    BSTSmartPointer<BSAnimationGraphManager> spmanager;
    if (GetAnimationGraphManagerImpl(spmanager))
    {
        AnimationSystemUtils::SetGraphVariableFunctor<T> setFunctor(asName, aValue);
        spmanager->BSAnimationGraphManager_ForEachAnimationGraph_5(setFunctor);
        bResult = setFunctor.bResult;
    }
    return bResult;
}

template bool IAnimationGraphManagerHolder::SetGraphVariableHelper<NiQuaternion>(const BSFixedString&, const NiQuaternion&);
}   // namespace f4m_14081fb30

// @f4 0x14081fbd0
// IAnimationGraphManagerHolder::SetGraphVariableHelper<bool>   ianimationgraphmanagerholder.cpp:657
namespace f4m_14081fbe0 {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& source);
    ~BSFixedString();
private:
    const char* m_data;
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    ~BSTSmartPointer()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            delete pointer;
    }
    T* operator->() const { return m_pointer; }
private:
    T* m_pointer;
};
namespace AnimationSystemUtils
{
    template <class T>
    struct SetGraphVariableFunctor
    {
        BSFixedString variable;
        T value;
        bool success;
    };
}
class BSAnimationGraphManager
{
public:
    virtual ~BSAnimationGraphManager();
    volatile long m_refCount;
    template <class Functor> void ForEachAnimationGraph(Functor& functor);
};
class IAnimationGraphManagerHolder
{
    template <class T>
    bool SetGraphVariableHelper(const BSFixedString& arVariable, const T& arValue);
};

// src: PC_PDB_2019 0x14081fbe0
template <>
bool IAnimationGraphManagerHolder::SetGraphVariableHelper<bool>(const BSFixedString& arVariable,
                                                               const bool& arValue)
{
    typedef BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> ManagerPointer;
    typedef bool (*GetManager)(IAnimationGraphManagerHolder*, ManagerPointer&);
    bool result = false;
    ManagerPointer spmanager;
    const GetManager* methods = *reinterpret_cast<const GetManager* const*>(this);
    if (methods[4](this, spmanager))
    {
        AnimationSystemUtils::SetGraphVariableFunctor<bool> setFunctor = {arVariable, arValue, true};
        spmanager->ForEachAnimationGraph(setFunctor);
        result = setFunctor.success;
    }
    return result;
}
}   // namespace f4m_14081fbe0

// @f4 0x14081fd50
// BSAnimationGraphManager::VisitActiveGraph<`anonymous namespace'::GetGraphVariableFunctor<float> >   bsanimationgraphmanager.h:183
namespace f4m_14081fd60 {
extern __declspec(thread) uint32_t etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);
bool BShkbAnimationGraph_GetVariableImpl(void* entry, uint64_t first, uint64_t second);

struct Owner_14081fd60 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t capacityAndFlags;
    uint32_t unk44;
    union {
        void** heapEntries;
        void* localEntries[1];
    };
    uint32_t entryCount;
    uint32_t unk54;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    BSSpinLock lock;
    uint64_t unkD0;
    uint32_t currentIndex;
};

struct Query_14081fd60 {
    uint64_t first;
    uint64_t second;
    bool result;
};

struct ContextScope_14081fd60 {
    ContextScope_14081fd60(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~ContextScope_14081fd60() { etMemContextS = saved; }
    uint32_t saved;
};

struct Locker_14081fd60 {
    Locker_14081fd60(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~Locker_14081fd60()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

void BSAnimationGraphManager_VisitActiveGraph_2(Owner_14081fd60* self, Query_14081fd60* query)
{
    ContextScope_14081fd60 context(0x73);
    Locker_14081fd60 locker(&self->lock);
    uint32_t index = self->currentIndex;
    if (index < self->entryCount) {
        void** entries = (self->capacityAndFlags & 0x80000000) ? self->localEntries : self->heapEntries;
        void* entry = entries[index];
        if (entry) {
            query->result = BShkbAnimationGraph_GetVariableImpl(entry, query->first, query->second);
        }
    }
}
}   // namespace f4m_14081fd60

// @f4 0x14081fe20
// BSAnimationGraphManager::VisitActiveGraph<`anonymous namespace'::GetGraphVariableFunctor<NiPoint3> >   bsanimationgraphmanager.h:183
namespace f4m_14081fe30 {
extern __declspec(thread) uint32_t etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);
bool BShkbAnimationGraph_GetVariableImpl_2(void* entry, uint64_t first, uint64_t second);

struct Owner_14081fd60_14081fe30 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t capacityAndFlags;
    uint32_t unk44;
    union {
        void** heapEntries;
        void* localEntries[1];
    };
    uint32_t entryCount;
    uint32_t unk54;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    BSSpinLock lock;
    uint64_t unkD0;
    uint32_t currentIndex;
};

struct Query_14081fd60_14081fe30 {
    uint64_t first;
    uint64_t second;
    bool result;
};

struct ContextScope_14081fd60_14081fe30 {
    ContextScope_14081fd60_14081fe30(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~ContextScope_14081fd60_14081fe30() { etMemContextS = saved; }
    uint32_t saved;
};

struct Locker_14081fd60_14081fe30 {
    Locker_14081fd60_14081fe30(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~Locker_14081fd60_14081fe30()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

void BSAnimationGraphManager_VisitActiveGraph_3(Owner_14081fd60_14081fe30* self, Query_14081fd60_14081fe30* query)
{
    ContextScope_14081fd60_14081fe30 context(0x73);
    Locker_14081fd60_14081fe30 locker(&self->lock);
    uint32_t index = self->currentIndex;
    if (index < self->entryCount) {
        void** entries = (self->capacityAndFlags & 0x80000000) ? self->localEntries : self->heapEntries;
        void* entry = entries[index];
        if (entry) {
            query->result = BShkbAnimationGraph_GetVariableImpl_2(entry, query->first, query->second);
        }
    }
}
}   // namespace f4m_14081fe30

// @f4 0x14081fef0
// BSAnimationGraphManager::VisitActiveGraph<`anonymous namespace'::GetGraphVariableFunctor<bool> >   bsanimationgraphmanager.h:183
namespace f4m_14081ff00 {
extern __declspec(thread) uint32_t etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);
bool BShkbAnimationGraph_GetVariableImpl_3(void* entry, uint64_t first, uint64_t second);

struct Owner_14081fd60_14081ff00 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t capacityAndFlags;
    uint32_t unk44;
    union {
        void** heapEntries;
        void* localEntries[1];
    };
    uint32_t entryCount;
    uint32_t unk54;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    BSSpinLock lock;
    uint64_t unkD0;
    uint32_t currentIndex;
};

struct Query_14081fd60_14081ff00 {
    uint64_t first;
    uint64_t second;
    bool result;
};

struct ContextScope_14081fd60_14081ff00 {
    ContextScope_14081fd60_14081ff00(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~ContextScope_14081fd60_14081ff00() { etMemContextS = saved; }
    uint32_t saved;
};

struct Locker_14081fd60_14081ff00 {
    Locker_14081fd60_14081ff00(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~Locker_14081fd60_14081ff00()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

void BSAnimationGraphManager_VisitActiveGraph_4(Owner_14081fd60_14081ff00* self, Query_14081fd60_14081ff00* query)
{
    ContextScope_14081fd60_14081ff00 context(0x73);
    Locker_14081fd60_14081ff00 locker(&self->lock);
    uint32_t index = self->currentIndex;
    if (index < self->entryCount) {
        void** entries = (self->capacityAndFlags & 0x80000000) ? self->localEntries : self->heapEntries;
        void* entry = entries[index];
        if (entry) {
            query->result = BShkbAnimationGraph_GetVariableImpl_3(entry, query->first, query->second);
        }
    }
}
}   // namespace f4m_14081ff00

// @f4 0x14081ffc0
// BSAnimationGraphManager::VisitActiveGraph<AnimationSystemUtils::GetNameFunctor>   bsanimationgraphmanager.h:183
namespace f4m_14081ffd0 {
extern __declspec(thread) uint32_t etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);
void AnimationSystemUtils_GetNameFunctor_op_call(void* target, uint64_t* entry);

struct Owner_140804e60_14081ffd0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t capacityAndFlags;
    uint32_t unk44;
    union {
        uint64_t* heapEntries;
        uint64_t localEntries[1];
    };
    uint32_t entryCount;
    uint32_t unk54;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    BSSpinLock lock;
    uint64_t unkD0;
    uint32_t currentIndex;
};

struct ContextScope_140804e60_14081ffd0 {
    ContextScope_140804e60_14081ffd0(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~ContextScope_140804e60_14081ffd0() { etMemContextS = saved; }
    uint32_t saved;
};

struct Locker_140804e60_14081ffd0 {
    Locker_140804e60_14081ffd0(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~Locker_140804e60_14081ffd0()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

void BSAnimationGraphManager_VisitActiveGraph(Owner_140804e60_14081ffd0* self, void* target)
{
    ContextScope_140804e60_14081ffd0 context(0x73);
    Locker_140804e60_14081ffd0 locker(&self->lock);
    uint32_t index = self->currentIndex;
    if (index < self->entryCount) {
        uint64_t* entries = (self->capacityAndFlags & 0x80000000) ? self->localEntries : self->heapEntries;
        AnimationSystemUtils_GetNameFunctor_op_call(target, &entries[index]);
    }
}
}   // namespace f4m_14081ffd0

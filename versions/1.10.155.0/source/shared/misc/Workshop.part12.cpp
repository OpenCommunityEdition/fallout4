#include "f4_common.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <functional>

// @f4 0x14023d040
// Workshop::RequestStoreCallback::operator()   workshop.cpp:8402
namespace f4m_14023d050 {
// src: RTTI and modding community
class TESForm {
public:
    virtual ~TESForm();
    bool IsCreated() const;

private:
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    long refCount;
};

// src: RTTI and the reference count mask
class BSHandleRefObject : public NiRefObject {
public:
    void IncRef() { _InterlockedIncrement(&refCount); }

    void DecRef() {
        const long count = _InterlockedExchangeAdd(&refCount, -1) - 1;
        if ((count & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// src: RTTI and modding community
template <class Event>
class BSTEventSource {
public:
    void Notify(const Event& event);

private:
    struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase {};
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    BSSpinLock lock;
    bool notifying;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}
namespace ActorValueEvents {
struct ActorValueChangedEvent;
}

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

class TESObjectCELL;
class TESBoundObject;
class BGSInventoryList;
class BSExtraData;
struct LoadedRefData;

// src: reasoned from the flag check on the workshop power connection
enum class EXTRA_FLAGS_ENUM { kSkipPowerConnectionCheck = 0x40 };

class ExtraDataList {
public:
    bool GetExtraFlag(EXTRA_FLAGS_ENUM flag) const;
};

// src: RTTI and modding community
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner {
public:
    BSExtraData* GetExtraData(unsigned char type) const;

    BSTEventSource<ActorValueEvents::ActorValueChangedEvent> actorValueEvents;
    TESObjectCELL* parentCell;
    NiPoint3 rotation;
    NiPoint3 position;
    TESBoundObject* baseObject;
    LoadedRefData* loadedData;
    uint64_t unknownReferenceData;
    uint64_t unknownInventoryData;
    BGSInventoryList* inventoryList;
    ExtraDataList* extraList;
};

template <class T>
class NiPointer {
public:
    NiPointer() : ptr(nullptr) {}
    explicit NiPointer(T* object) : ptr(object) {}

    T* get() const { return ptr; }
    T* operator->() const { return ptr; }
    T& operator*() const { return *ptr; }

private:
    T* ptr;
};

class HandleManager;
class Actor;

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle {
public:
    bool operator==(const BSPointerHandle& other) const { return handle.value == other.handle.value; }

private:
    Handle handle;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    typedef T ObjectType;
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& object);

    static T* AcquirePointer(BSPointerHandle<T>& handle) {
        NiPointer<T> object;
        GetSmartPointer(handle, object);
        return object.get();
    }
};

template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<typename Interface::ObjectType> {
public:
    explicit BSPointerHandleSmartPointer(typename Interface::ObjectType* object)
        : NiPointer<typename Interface::ObjectType>(object) {}
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> ObjectRefHandleManager;
typedef BSPointerHandleSmartPointer<ObjectRefHandleManager> ObjectRefSmartPointer;

class IMessageBoxCallback {
public:
    virtual ~IMessageBoxCallback();
    virtual void operator()(char button) = 0;

private:
    long refCount;
};

// src: reasoned from the workshop selection update
struct PickRefUpdateEvent {
    ObjectRefHandle reference;
    bool selectionChanged;
    bool distanceChanged;
    bool connectionChanged;
};

class VatsEffectControl {
public:
    static void Disable(bool immediate);
};

namespace PowerUtils {
bool ItemIsPowerConnection(const TESObjectREFR& reference);
}

namespace Workshop {

// src: PC_PDB_2019 0x14023d050
struct ContextData {
    explicit ContextData(const Actor& actor);

private:
    const Actor* actor;
    TESObjectREFR* workshop;
    TESObjectCELL* cell;
    NiPoint3 position;
    NiPoint3 rotation;
};

class WorkshopMenuNode;
class ExtraData;

class RequestStoreCallback : public IMessageBoxCallback {
public:
    virtual void operator()(char acButtonPressed);

private:
    ObjectRefSmartPointer hStoreRef;
    const ContextData Context;
};

void CheckPowerConnection(ExtraData& extra, TESObjectREFR& item);
void FindAndRemoveHolotapeFromTerminal(TESObjectREFR& item);
void DestroyItem(const ContextData& context, ObjectRefSmartPointer& item, bool store,
                 bool awardResources, bool playEffects);
WorkshopMenuNode* GetSelectedWorkshopMenuNode(unsigned row, unsigned& column);
bool GetAvailableCount(unsigned& total, unsigned row, unsigned column);
void ToggleEditMode(const ContextData& context);

template <class Event>
BSTEventSource<Event>& QSource();

} // namespace Workshop

extern ObjectRefHandle Workshop_hCurrentWorkshop;
extern ObjectRefHandle Workshop_hPlacementItem;
extern const ObjectRefHandle BSUntypedPointerHandle_hNull;
extern unsigned short Workshop_uiCurrentRow;
extern bool Workshop_bActiveEdit;
extern Actor* pPlayer;

// src: PC_PDB_2019 0x14023d050
void Workshop::RequestStoreCallback::operator()(char acButtonPressed)
{
    TESObjectREFR* storeRef = hStoreRef.get();
    if (storeRef) {
        storeRef->IncRef();
    }
    ObjectRefSmartPointer spstoreRef(storeRef);
    if (acButtonPressed == 0 && storeRef) {
        TESObjectREFR& item = *storeRef;
        if (!item.IsCreated() && PowerUtils::ItemIsPowerConnection(item) &&
            !item.extraList->GetExtraFlag(EXTRA_FLAGS_ENUM::kSkipPowerConnectionCheck)) {
            TESObjectREFR* workshop = ObjectRefHandleManager::AcquirePointer(Workshop_hCurrentWorkshop);
            if (workshop) {
                BSExtraData* extra = workshop->GetExtraData(0xbf);
                if (extra) {
                    CheckPowerConnection(reinterpret_cast<ExtraData&>(*extra), item);
                }
                workshop->DecRef();
            }
        }

        FindAndRemoveHolotapeFromTerminal(item);
        DestroyItem(Context, spstoreRef, true, false, false);

        TESObjectREFR* currentRef = ObjectRefHandleManager::AcquirePointer(Workshop_hPlacementItem);
        if (hStoreRef.get() == currentRef) {
            VatsEffectControl::Disable(true);
            Workshop_hPlacementItem = BSUntypedPointerHandle_hNull;
        }

        unsigned column = 0;
        unsigned total = 0;
        if (GetSelectedWorkshopMenuNode(Workshop_uiCurrentRow, column) &&
            GetAvailableCount(total, Workshop_uiCurrentRow, column) && total != 0 &&
            (Workshop_hPlacementItem == BSUntypedPointerHandle_hNull || !Workshop_bActiveEdit)) {
            const ContextData workshopContext(*pPlayer);
            ToggleEditMode(workshopContext);
        }
        if (currentRef) {
            currentRef->DecRef();
        }
    }

    PickRefUpdateEvent tempEvent;
    tempEvent.distanceChanged = false;
    tempEvent.connectionChanged = false;
    tempEvent.selectionChanged = true;
    tempEvent.reference = Workshop_hPlacementItem;
    QSource<PickRefUpdateEvent>().Notify(tempEvent);
    if (storeRef) {
        storeRef->DecRef();
    }
}
}   // namespace f4m_14023d050

// @f4 0x14023d280
// Workshop::RunBedChecksLinkedRefChildVisitor::operator()   workshop.cpp:6998
namespace f4m_14023d290 {
struct Lk23d290Sub {
    void **vtbl;
    long refs;
};

struct Lk23d290Obj {
    char pad00[0x20];
    Lk23d290Sub sub;
};

int Workshop_CheckBed(Lk23d290Obj *obj);
int BSPointerHandleManagerInterface_GetSmartPointer(void *a, Lk23d290Obj **out);

int Workshop_RunBedChecksLinkedRefChildVisitor_op_call(void *unused, void *ctx)
{
    Lk23d290Obj *p = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(ctx, &p);
    Lk23d290Obj *obj = p;
    if (obj) {
        Workshop_CheckBed(obj);
        Lk23d290Sub *sub = &obj->sub;
        if (((_InterlockedExchangeAdd(&sub->refs, -1) - 1) & 0x3ff) == 0) {
            ((void (*)(void *))sub->vtbl[1])(sub);
        }
    }
    return 1;
}
}   // namespace f4m_14023d290

// @f4 0x14023d520
// BSTArray<BSTTuple3<TESObjectREFR *,float,unsigned int>,BSTArrayHeapAllocator>::`scalar deleting destructor'
namespace f4m_14023d530 {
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
}   // namespace f4m_14023d530

// @f4 0x14023d5a0
// BSTArray<BSTTuple<TESBoundObject *,unsigned int>,BSTArrayHeapAllocator>::`scalar deleting destructor'
namespace f4m_14023d5b0 {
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
void* BSTArray_scalar_deleting_destructor_2(ArrayObject* object, uint32_t flags)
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
}   // namespace f4m_14023d5b0

// @f4 0x14023db90
// std::_Func_impl<std::_Callable_obj<<lambda_929d9fe29ecc0b2964e28461ef73ac26>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridConnection const &,std::_Nil,std::_Nil,s
namespace f4m_14023dba0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c666c8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_destructor_5(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c666c8;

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
}   // namespace f4m_14023dba0

// @f4 0x14023dbe0
// std::_Func_impl<std::_Callable_obj<<lambda_9656ec2329d67b8d2c13d09269547511>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridConnection const &,std::_Nil,std::_Nil,s
namespace f4m_14023dbf0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c666c8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_destructor_6(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c666c8;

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
}   // namespace f4m_14023dbf0

// @f4 0x14023dc30
// std::_Func_impl<std::_Callable_obj<<lambda_99b9e662d59d0132ee41231142149a68>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridConnection const &,std::_Nil,std::_Nil,s
namespace f4m_14023dc40 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const uint8_t DAT_142c666c8[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct GridConnectionCallable
{
    const void* dispatch;
};

GridConnectionCallable* std_Func_impl_scalar_deleting_destructor_7(GridConnectionCallable* callable, uint32_t deletionFlags)
{
    callable->dispatch = DAT_142c666c8;
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, callable, false);
    }
    return callable;
}
}   // namespace f4m_14023dc40

// @f4 0x14023dd70
// std::_Func_impl<std::_Callable_obj<<lambda_e0e0472162cfbe6e8d034c0e6eba28aa>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridAdjacencyMapNode &,std::_Nil,std::_Nil,s
namespace f4m_14023dd80 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c66708;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_destructor_11(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c66708;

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
}   // namespace f4m_14023dd80

// @f4 0x14023ddc0
// std::_Func_impl<std::_Callable_obj<<lambda_f84b8c60e39bd2e01c8ba533b9b1d54f>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridAdjacencyMapNode &,std::_Nil,std::_Nil,s
namespace f4m_14023ddd0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c66708;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_destructor_12(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c66708;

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
}   // namespace f4m_14023ddd0

// @f4 0x14023de10
// Workshop::CheckBuildRadiusCollector::`scalar deleting destructor'
namespace f4m_14023de20 {
// The SDK headers are not reachable from the checker's include path — declare
// the import directly so the call binds to the image's __imp_ thunk.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);

// Private stand-ins (Q5 debt).
class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

struct ObjectRegisterer {
    virtual void open();
    virtual void close();
    virtual void registerObject(void* object, unsigned int size);   // vft[2] = +0x10
};

extern unsigned int hkMemoryRouter_s_memoryRouter;   // slot index into the per-thread block

// Initializes the base object in place; when the request flag is set, hands
// the finished object to the thread's registry with its record size.
hkBaseObject* Workshop_CheckBuildRadiusCollector_scalar_deleting_destructor(hkBaseObject* self, unsigned char flags)
{
    self->hkBaseObject::hkBaseObject();

    if ((flags & 1) != 0) {
        void* threadBlock = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ObjectRegisterer* registrar = *reinterpret_cast<ObjectRegisterer**>(
            static_cast<char*>(threadBlock) + 0x58);
        registrar->registerObject(self, 0xA0);
    }

    return self;
}
}   // namespace f4m_14023de20

// @f4 0x14023de50
// Workshop::ForwardCastCollector::`scalar deleting destructor'
namespace f4m_14023de60 {
// Declare the import directly: the checker's include path lacks the SDK um headers.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);

// Private stand-ins (Q5 debt).
class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

struct ObjectRegisterer {
    virtual void open();
    virtual void close();
    virtual void registerObject(void* object, unsigned int size);   // vft[2] = +0x10
};

extern unsigned int hkMemoryRouter_s_memoryRouter;   // slot index into the per-thread block

// Twin of the base-object initializer for its sibling allocation site.
hkBaseObject* Workshop_ForwardCastCollector_scalar_deleting_destructor(hkBaseObject* self, unsigned char flags)
{
    self->hkBaseObject::hkBaseObject();

    if ((flags & 1) != 0) {
        void* threadBlock = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ObjectRegisterer* registrar = *reinterpret_cast<ObjectRegisterer**>(
            static_cast<char*>(threadBlock) + 0x58);
        registrar->registerObject(self, 0xA0);
    }

    return self;
}
}   // namespace f4m_14023de60

// @f4 0x14023de90
// Workshop::GroundIntersectCollector::`scalar deleting destructor'
namespace f4m_14023dea0 {
// Declare the import directly: the checker's include path lacks the SDK um headers.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);

// Private stand-ins (Q5 debt).
class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

struct ObjectRegisterer {
    virtual void open();
    virtual void close();
    virtual void registerObject(void* object, unsigned int size);   // vft[2] = +0x10
};

extern unsigned int hkMemoryRouter_s_memoryRouter;   // slot index into the per-thread block

// Third allocation site of the base-object initializer.
hkBaseObject* Workshop_GroundIntersectCollector_scalar_deleting_destructor(hkBaseObject* self, unsigned char flags)
{
    self->hkBaseObject::hkBaseObject();

    if ((flags & 1) != 0) {
        void* threadBlock = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ObjectRegisterer* registrar = *reinterpret_cast<ObjectRegisterer**>(
            static_cast<char*>(threadBlock) + 0x58);
        registrar->registerObject(self, 0xA0);
    }

    return self;
}
}   // namespace f4m_14023dea0

// @f4 0x14023ded0
// ExamineConfirmMenu::ICallback::`scalar deleting destructor'
namespace f4m_14023dee0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c632e0;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* ExamineConfirmMenu_ICallback_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c632e0;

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
}   // namespace f4m_14023dee0

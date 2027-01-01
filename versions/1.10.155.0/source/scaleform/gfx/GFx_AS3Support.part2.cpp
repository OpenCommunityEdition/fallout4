#include "f4_common.h"
#include <new>
#include <windows.h>

// @f4 0x1422ee3b0
// Scaleform::GFx::AS3Support::CreateCharacterInstance   gfx_as3support.cpp:273
namespace f4m_1422ee3c0 {
namespace Scaleform {
namespace GFx {
class ASMovieRootBase;
class InteractiveObject;
class MovieDefImpl;
class ResourceId {
public:
  unsigned id;
  ResourceId(const ResourceId &other) : id(other.id) {}
};
struct DefinitionMethods {
  void *resourceMethods[4];
  unsigned (*getType)(const void *);
};
class CharacterDef {
public:
  DefinitionMethods *methods;
};
struct CharacterCreateInfo {
  CharacterDef *definition;
  MovieDefImpl *binding;
};
struct Heap;
struct HeapMethods {
  void *heapMethods[10];
  void *(*alloc)(Heap *, unsigned __int64, const void *);
};
struct Heap {
  HeapMethods *methods;
  void *allocate(unsigned size) { return methods->alloc(this, size, 0); }
};
struct Movie {
  char state[0x18];
  ASMovieRootBase *root;
  char movieState[0x20];
  Heap *heap;
};
class TimelineDef : public CharacterDef {};
class Sprite {
public:
  Sprite(TimelineDef *, MovieDefImpl *, ASMovieRootBase *, InteractiveObject *,
         ResourceId, bool);
  char displayData[320];
};
class ButtonDef : public CharacterDef {};
class Button {
public:
  Button(ButtonDef *, MovieDefImpl *, ASMovieRootBase *, InteractiveObject *,
         ResourceId);
  char displayData[368];
};
struct TextFieldDef : public CharacterDef {};
class TextField {
public:
  TextField(TextFieldDef *, MovieDefImpl *, ASMovieRootBase *,
            InteractiveObject *, ResourceId);
  char displayData[328];
};
class StaticTextDef : public CharacterDef {};
class StaticTextCharacter {
public:
  StaticTextCharacter(StaticTextDef *, MovieDefImpl *, ASMovieRootBase *,
                      InteractiveObject *, ResourceId);
  char displayData[384];
};
namespace AS3 {
class ShapeObject {
public:
  ShapeObject(CharacterDef *, ASMovieRootBase *, InteractiveObject *,
              ResourceId);
  char displayData[216];
};
class AvmBitmap {
public:
  AvmBitmap(ASMovieRootBase *, const CharacterCreateInfo &, InteractiveObject *,
            ResourceId);
  char displayData[216];
};
class AvmMovieClip {
public:
  explicit AvmMovieClip(Sprite *);
  char scriptData[112];
};
class AvmSprite {
public:
  explicit AvmSprite(Sprite *);
  char scriptData[112];
};
class AvmButton {
public:
  explicit AvmButton(Button *);
  char scriptData[80];
};
class AvmTextField {
public:
  explicit AvmTextField(TextField *);
  char scriptData[80];
};
class AvmStaticText {
public:
  explicit AvmStaticText(StaticTextCharacter *);
  char scriptData[56];
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;
void *GFx_AS3Support_CreateCharacterInstance(void *, Movie *movie, const CharacterCreateInfo &info,
                    InteractiveObject *parent, ResourceId id, int kind) {
  if (!kind)
    kind = info.definition->methods->getType(info.definition);
  switch (kind) {
  case 1:
    return new (movie->heap->allocate(sizeof(ShapeObject)))
        ShapeObject(info.definition, movie->root, parent, id);
  case 3: {
    char *storage = static_cast<char *>(
        movie->heap->allocate(sizeof(Sprite) + sizeof(AvmMovieClip)));
    Sprite *display =
        new (storage) Sprite(static_cast<TimelineDef *>(info.definition),
                             info.binding, movie->root, parent, id, false);
    new (storage + sizeof(Sprite)) AvmMovieClip(display);
    return display;
  }
  case 9: {
    char *storage = static_cast<char *>(
        movie->heap->allocate(sizeof(Sprite) + sizeof(AvmSprite)));
    Sprite *display =
        new (storage) Sprite(static_cast<TimelineDef *>(info.definition),
                             info.binding, movie->root, parent, id, false);
    new (storage + sizeof(Sprite)) AvmSprite(display);
    return display;
  }
  case 6: {
    char *storage = static_cast<char *>(
        movie->heap->allocate(sizeof(Button) + sizeof(AvmButton)));
    Button *display =
        new (storage) Button(static_cast<ButtonDef *>(info.definition),
                             info.binding, movie->root, parent, id);
    new (storage + sizeof(Button)) AvmButton(display);
    return display;
  }
  case 4: {
    char *storage = static_cast<char *>(
        movie->heap->allocate(sizeof(TextField) + sizeof(AvmTextField)));
    TextField *display =
        new (storage) TextField(static_cast<TextFieldDef *>(info.definition),
                                info.binding, movie->root, parent, id);
    new (storage + sizeof(TextField)) AvmTextField(display);
    return display;
  }
  case 5: {
    char *storage = static_cast<char *>(movie->heap->allocate(
        sizeof(StaticTextCharacter) + sizeof(AvmStaticText)));
    StaticTextCharacter *display = new (storage)
        StaticTextCharacter(static_cast<StaticTextDef *>(info.definition),
                            info.binding, movie->root, parent, id);
    new (storage + sizeof(StaticTextCharacter)) AvmStaticText(display);
    return display;
  }
  case 8:
    return new (movie->heap->allocate(sizeof(AvmBitmap)))
        AvmBitmap(movie->root, info, parent, id);
  default:
    return 0;
  }
}
}   // namespace f4m_1422ee3c0

// @f4 0x1422ee720
// Scaleform::GFx::AS3Support::CreateMemoryContext   gfx_as3support.cpp:229
namespace f4m_1422ee730 {
namespace Scaleform {
class MemoryHeap;
// src: Scaleform Kernel/SF_RefCount.h (RefCountImplCore: vtable, then `volatile int RefCount`, starting at 1). The
// game's Scaleform constructors keep the RefCountImplCore vtable store before the count store (kept copies
// 0x14205dd20 ASRefCountCollector, 0x1421ab1e0 ASStringManager), which only the volatile count reproduces.
class RefCountImplCore {
public:
    virtual ~RefCountImplCore();
    RefCountImplCore() : RefCount(1) {}
    // SF_HEAP_NEW(heap): the object is allocated on the given heap
    static void* operator new(size_t sz, MemoryHeap* pheap);
    static void operator delete(void*, MemoryHeap*) {}
    volatile int RefCount;
};
class RefCountVImpl : public RefCountImplCore { public: void Release(); };
class MemoryHeap {
public:
    struct HeapDesc {
        unsigned Flags, MinAlign;
        size_t Granularity, Reserve, Threshold, LimitBeforeCollection, Limit, HeapId;
        void* Arena;
    };
    struct LimitHandler {
        virtual bool OnExceedLimit(MemoryHeap*, size_t) = 0;
        virtual void OnFreeSegment(MemoryHeap*, size_t) = 0;
        unsigned UserDebugFlags;
        LimitHandler() : UserDebugFlags(0) {}
    };
    virtual ~MemoryHeap();
    virtual void AddRef();
    virtual void Release();
    virtual void SetTracer(void*);
    virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&);
    virtual void SetLimitHandler(LimitHandler*);
    virtual void SetLimit(size_t);
    virtual size_t GetLimit();
    virtual void SetHeapId(size_t);
    virtual size_t GetHeapId();
    virtual void* Alloc(size_t, const void*);
    void AssignToCurrentThread();
    void ReleaseOnFree(void*);
};
// src: Scaleform Kernel/SF_RefCount.h (Ptr<C>: assigning an object reference takes it over without AddRef)
template <class C>
class Ptr {
public:
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    Ptr& operator=(C& robj)
    {
        if (pObject)
            pObject->Release();
        pObject = &robj;
        return *this;
    }
    C* operator->() const { return pObject; }
    C* GetPtr() const { return pObject; }

    C* pObject;
};
namespace GFx {
struct MemoryParams {
    MemoryHeap::HeapDesc Desc;
    float HeapLimitMultiplier;
    unsigned MaxCollectionRoots, FramesBetweenCollections, InitialDynamicLimit;
    unsigned RunsToUpgradeGen, RunsToCollectYoung, RunsToCollectOld;
};
// src: map name (ASStringManager constructor 0x1421ab1e0); 0xa0 bytes, members not modelled
class ASStringManager : public RefCountVImpl { public: ASStringManager(MemoryHeap*); char unk010[0xa0 - 0x10]; };
class MemoryContext : public RefCountVImpl {};
namespace AS3 {
// src: map names (ASRefCountCollector constructor 0x14205dd20, SetParams 0x1420d0f80); 0xe8 bytes, members not modelled
class ASRefCountCollector : public RefCountVImpl {
public:
    ASRefCountCollector();
    void SetParams(unsigned, unsigned, unsigned, unsigned, unsigned);
    char unk010[0xe8 - 0x10];
};
class MemoryContextImpl : public MemoryContext {
public:
    // src: map names (MemoryContextImpl::HeapLimit: OnExceedLimit 0x1420bb3c0, OnFreeSegment 0x1420bbbb0)
    class HeapLimit : public MemoryHeap::LimitHandler {
    public:
        virtual bool OnExceedLimit(MemoryHeap*, size_t);
        virtual void OnFreeSegment(MemoryHeap*, size_t);
        MemoryContextImpl* Context;
        size_t UserLevelLimit, LastCollectionFootprint, CurrentLimit;
        float HeapLimitMultiplier;
        HeapLimit() : UserLevelLimit(0),
            LastCollectionFootprint(0), CurrentLimit(0), HeapLimitMultiplier(0.25f) {}
    };
    virtual ~MemoryContextImpl();
    MemoryHeap* Heap;
    Ptr<ASStringManager> StringManager;
    Ptr<ASRefCountCollector> Collector;
    Ptr<RefCountVImpl> TextAllocator;
    HeapLimit Limiter;
    MemoryContextImpl() : Heap(0) { Limiter.Context = this; }
};
}
struct AS3Support {
    virtual MemoryContext* CreateMemoryContext(const char*, const MemoryParams&, bool);
};
}
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap
inline void* Scaleform::RefCountImplCore::operator new(size_t sz, MemoryHeap* pheap) { return pheap->Alloc(sz, 0); }
namespace Scaleform { namespace GFx {
// src: PC_PDB_2019 0x1422ee730
MemoryContext* AS3Support::CreateMemoryContext(const char* heapName, const MemoryParams& memParams, bool debugHeap)
{
    MemoryHeap::HeapDesc desc = memParams.Desc;
    desc.Flags |= (debugHeap ? 0x1000 : 0) | 3;
    desc.HeapId = 3;
    desc.Limit = memParams.InitialDynamicLimit == 0xffffffff ? 0x20000 : memParams.InitialDynamicLimit;
    MemoryHeap* heap = Scaleform_Memory_pGlobalHeap->CreateHeap(heapName, desc);
    heap->AssignToCurrentThread();
    AS3::MemoryContextImpl* context = new (heap) AS3::MemoryContextImpl;
    context->Heap = heap;
    context->Collector = *new (heap) AS3::ASRefCountCollector;
    context->Collector->SetParams(memParams.FramesBetweenCollections, memParams.MaxCollectionRoots,
        memParams.RunsToUpgradeGen, memParams.RunsToCollectYoung, memParams.RunsToCollectOld);
    context->StringManager = *new (heap) ASStringManager(heap);
    context->Limiter.UserLevelLimit = memParams.Desc.Limit;
    context->Limiter.HeapLimitMultiplier = memParams.HeapLimitMultiplier;
    heap->SetLimitHandler(&context->Limiter);
    heap->ReleaseOnFree(context);
    return context;
}
}}
}   // namespace f4m_1422ee730

// @f4 0x1422eec00
// Scaleform::GFx::AS3::DoAbc::Execute   gfx_as3support.cpp:56
namespace f4m_1422eec10 {
void Scaleform_RefCountImpl_Release(void* object) throw();
extern const char DAT_142ee8ac0[];

namespace Scaleform {

template <class T>
class Ptr
{
public:
    T* pObject;
    ~Ptr() { if (pObject) Scaleform_RefCountImpl_Release(pObject); }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
};

class Log
{
public:
    void LogError(const char* fmt, ...);
};

namespace GFx {

class StateBag
{
public:
    Ptr<Log> GetLog() const;
};

class NamedObject
{
public:
    virtual void Dummy0(); virtual void Dummy1(); virtual void Dummy2(); virtual void Dummy3();
    virtual void Dummy4(); virtual void Dummy5(); virtual void Dummy6(); virtual void Dummy7();
    virtual void Dummy8(); virtual void Dummy9(); virtual void Dummy10(); virtual void Dummy11();
    virtual const char* GetName();                  // 0x60
};

class DisplayObjContainer
{
public:
    virtual void Dummy0(); virtual void Dummy1(); virtual void Dummy2(); virtual void Dummy3();
    virtual void Dummy4(); virtual void Dummy5(); virtual void Dummy6(); virtual void Dummy7();
    virtual void Dummy8(); virtual void Dummy9(); virtual void Dummy10(); virtual void Dummy11();
    virtual void Dummy12(); virtual void Dummy13(); virtual void Dummy14(); virtual void Dummy15();
    virtual void Dummy16(); virtual void Dummy17(); virtual void Dummy18(); virtual void Dummy19();
    virtual void Dummy20(); virtual void Dummy21(); virtual void Dummy22(); virtual void Dummy23();
    virtual void Dummy24(); virtual void Dummy25(); virtual void Dummy26(); virtual void Dummy27();
    virtual void Dummy28(); virtual void Dummy29(); virtual void Dummy30(); virtual void Dummy31();
    virtual void Dummy32(); virtual void Dummy33(); virtual void Dummy34(); virtual void Dummy35();
    virtual void Dummy36(); virtual void Dummy37(); virtual void Dummy38(); virtual void Dummy39();
    virtual void Dummy40(); virtual void Dummy41(); virtual void Dummy42(); virtual void Dummy43();
    virtual void Dummy44(); virtual void Dummy45(); virtual void Dummy46(); virtual void Dummy47();
    virtual void Dummy48(); virtual void Dummy49(); virtual void Dummy50(); virtual void Dummy51();
    virtual void Dummy52(); virtual void Dummy53(); virtual void Dummy54(); virtual void Dummy55();
    virtual void Dummy56(); virtual void Dummy57(); virtual void Dummy58(); virtual void Dummy59();
    virtual void Dummy60(); virtual void Dummy61(); virtual void Dummy62(); virtual void Dummy63();
    virtual void Dummy64(); virtual void Dummy65();
    virtual NamedObject* GetCharacterDef();         // 0x210

    char pad08[0x65];
    uint8_t AvmObjOffset;                           // 0x6d
};

struct MovieImplHolder
{
    char pad00[0x10];
    char* pMovie;                                   // 0x10
};

struct RootHolder
{
    char pad00[0x20];
    MovieImplHolder* pHolder;                       // 0x20
};

namespace AS3 {

class AbcDataBuffer;
class MovieRoot
{
public:
    bool ExecuteAbc(AbcDataBuffer* abc, DisplayObjContainer* container);
};

class AvmDisplayObj
{
public:
    MovieRoot* GetAS3Root() const;

    char pad00[0x18];
    RootHolder* pDispObj;                           // 0x18
};

class ExecuteTag
{
public:
    virtual void Dummy0();
};

// src: PC_PDB_2019 0x1422eec10
class DoAbc : public ExecuteTag
{
public:
    virtual void Execute(DisplayObjContainer* m);

    AbcDataBuffer* pAbc;                            // 8
};

void DoAbc::Execute(DisplayObjContainer* m)
{
    AvmDisplayObj* avm = (AvmDisplayObj*)((uint32_t*)m + m->AvmObjOffset);
    AbcDataBuffer* abc = pAbc;
    if (!avm->GetAS3Root()->ExecuteAbc(abc, m))
    {
        Log* log = ((StateBag*)(avm->pDispObj->pHolder->pMovie + 0x10))->GetLog();
        if (log)
        {
            NamedObject* obj = m->GetCharacterDef();
            ((StateBag*)(avm->pDispObj->pHolder->pMovie + 0x10))->GetLog()->LogError(DAT_142ee8ac0, obj->GetName());
        }
    }
}

}}}
}   // namespace f4m_1422eec10


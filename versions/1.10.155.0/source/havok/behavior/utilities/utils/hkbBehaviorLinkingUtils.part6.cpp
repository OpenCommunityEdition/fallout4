#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <limits.h>
#include <new>
#include <xmmintrin.h>
#include <cstdint>
#include "BSTArray.h"

// @f4 0x1418b1cb0
// hkbBehaviorLinkingUtils::linkCharacterAndBehaviors   hkbbehaviorlinkingutils.cpp:49
namespace f4m_1418b1cc0 {
class Allocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* block, uint32_t size);
};

extern Allocator hkContainerHeapAllocator_s_alloc;
inline Allocator& GetAllocator() { return hkContainerHeapAllocator_s_alloc; }

struct ScrapArray {
    void* data;
    uint32_t size;
    int32_t capacity;
    ScrapArray() : data(0), size(0), capacity(0x80000000) {}
    uint32_t Count() const { return capacity & 0x3fffffff; }
};

struct Entry { uint64_t a; uint64_t b; };
struct Item {
    uint8_t pad[0x1ab];
    uint8_t skip;
};

struct Inner {
    uint8_t pad[0xb0];
    void* table;
};

struct Manager {
    uint8_t pad[0x40];
    Inner* inner;
};

struct Owner {
    uint8_t pad[0x78];
    Manager* manager;
};

void hkbBehaviorLinkingUtils_linkCharacterProperties(Manager* m, void* a);
void hkbBehaviorLinkingUtils_linkBehavior(Item* item, void* a, void* b, void* c, void* d);
void hkbBehaviorLinkingUtils_linkClipBindings(void* table, Item* item, ScrapArray* out);

void hkbBehaviorLinkingUtils_linkCharacterAndBehaviors(Owner* self, Item* item, void* a, void* b, void* c, void* d)
{
    if (!item) return;
    Manager* m = self->manager;
    if (item->skip) return;
    hkbBehaviorLinkingUtils_linkCharacterProperties(m, d);
    hkbBehaviorLinkingUtils_linkBehavior(item, a, b, c, d);
    Inner* inner = m->inner;
    ScrapArray out;
    hkbBehaviorLinkingUtils_linkClipBindings(inner->table, item, &out);
    int32_t cap = out.capacity;
    out.size = 0;
    if (cap >= 0)
        GetAllocator().Free(out.data, ((uint32_t)cap & 0x3fffffff) * sizeof(Entry));
}
}   // namespace f4m_1418b1cc0

// @f4 0x1418b1da0
// hkbBehaviorLinkingUtils::linkCharacterAndBehaviors   hkbbehaviorlinkingutils.cpp:39
namespace f4m_1418b1db0 {
struct Object;

struct Object
{
	char pad00[0x80];
	unsigned __int64 u80;
};

void hkbBehaviorLinkingUtils_linkCharacterAndBehaviors(Object*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void hkbBehaviorLinkingUtils_linkCharacterAndBehaviors_2(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	hkbBehaviorLinkingUtils_linkCharacterAndBehaviors(apThis, apThis->u80, auiArg1, auiArg2, auiArg3, auiArg4);
}
}   // namespace f4m_1418b1db0

// @f4 0x1418b1dd0
// hkbBehaviorLinkingUtils::unlinkCharacterAndBehaviors   hkbbehaviorlinkingutils.cpp:84
namespace f4m_1418b1de0 {
// src: reasoned layout: a flag at +0x1ab
struct Item_1418b1de0 {
    char unk000[0x1ab];
    bool active;  // 1ab
};

void hkbBehaviorLinkingUtils_unlinkBehavior(Item_1418b1de0* item);

// src: reasoned; hkbBehaviorLinkingUtils_unlinkBehavior on the item when it is set and active. Name unknown.
void hkbBehaviorLinkingUtils_unlinkCharacterAndBehaviors(void* unused, Item_1418b1de0* item)
{
    if (item && item->active) {
        hkbBehaviorLinkingUtils_unlinkBehavior(item);
    }
}
}   // namespace f4m_1418b1de0

// @f4 0x1418b1df0
// hkbBehaviorLinkingUtils::unlinkCharacterAndBehaviors   hkbbehaviorlinkingutils.cpp:79
namespace f4m_1418b1e00 {
// src: reasoned layout: an item pointer at +0x80
struct Owner_1418b1e00 {
    char unk00[0x80];
    void* item;  // 80
};

void hkbBehaviorLinkingUtils_unlinkCharacterAndBehaviors(void* unused, void* item);

// src: reasoned; hkbBehaviorLinkingUtils_unlinkCharacterAndBehaviors on the owner and its +0x80 item. Name unknown.
void hkbBehaviorLinkingUtils_unlinkCharacterAndBehaviors_2(Owner_1418b1e00* owner)
{
    hkbBehaviorLinkingUtils_unlinkCharacterAndBehaviors(owner, owner->item);
}
}   // namespace f4m_1418b1e00

// @f4 0x1418b2440
// hkbBehaviorLinkingUtils::linkBehaviorVariables   hkbbehaviorlinkingutils.cpp:498
namespace f4m_1418b2450 {
// A reference-counted object: the low 16 bits of the counter word count references.
struct Referenced_1418b2450
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void Destroy(); // slot 3

    void RemoveReference()
    {
        if (memSize != 0)
        {
            uint32_t oldValue;
            uint32_t newValue;
            do
            {
                oldValue = counter;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(&counter, newValue, oldValue)) != oldValue);
            if ((newValue & 0xFFFF) == 0)
            {
                Destroy();
            }
        }
    }

    union
    {
        volatile long counter; // 0x08
        struct
        {
            uint16_t references; // 0x08
            uint16_t memSize;    // 0x0A, zero for objects that are never freed
        };
    };
};

struct Source_1418b2450;

Referenced_1418b2450* hkbSymbolLinker_link(Source_1418b2450* source, void* items, uint32_t count);

struct Layout_1418b2450
{
    uint8_t  unk00[0x30];
    void*    items; // 0x30
    uint32_t count; // 0x38
};

struct Setup_1418b2450
{
    uint8_t           unk00[0x68];
    Layout_1418b2450* layout; // 0x68
};

struct Owner_1418b2450
{
    void hkbBehaviorGraph_setVariableIdMap(Referenced_1418b2450* object);
    void hkbBehaviorLinkingUtils_linkBehaviorVariables(Source_1418b2450* source);

    uint8_t          unk00[0xC8];
    Setup_1418b2450* setup; // 0xC8
};

// Builds an object from the source for this owner's layout, hands it over and drops the local reference.
void Owner_1418b2450::hkbBehaviorLinkingUtils_linkBehaviorVariables(Source_1418b2450* source)
{
    const Layout_1418b2450& layout = *setup->layout;
    uint32_t count = layout.count;
    void* items = layout.items;
    Referenced_1418b2450* object = hkbSymbolLinker_link(source, items, count);
    hkbBehaviorGraph_setVariableIdMap(object);
    if (object)
    {
        object->RemoveReference();
    }
}
}   // namespace f4m_1418b2450

// @f4 0x1418b24d0
// hkbBehaviorLinkingUtils::linkBehaviorEvents   hkbbehaviorlinkingutils.cpp:512
namespace f4m_1418b24e0 {
extern "C" void* hkbSymbolLinker_link(void* self, void* a, uint32_t b);
extern "C" void hkbBehaviorGraph_setEventIdMap(void* self, void* p);

struct Cls_1418b24e0 {
    uint8_t unk00[0xc8];
    void* f0c8;
};

struct Cls_1418b24e0_ref {
    void* vtable;
    volatile long refCount;
    uint16_t unk0c;
    uint16_t unk0e;
};

extern "C" void hkbBehaviorLinkingUtils_linkBehaviorEvents(Cls_1418b24e0* self, void* a)
{
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->f0c8) + 0x68);
    uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x18);
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x10);
    void* result = hkbSymbolLinker_link(a, data, count);
    hkbBehaviorGraph_setEventIdMap(self, result);
    Cls_1418b24e0_ref* obj = static_cast<Cls_1418b24e0_ref*>(result);
    if (obj != nullptr && *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(obj) + 0xa) != 0) {
        long old;
        long val;
        do {
            old = obj->refCount;
            val = (old - 1) ^ old;
            val = (val & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&obj->refCount, val, old) != old);
        if ((val & 0xFFFF) == 0) {
            void** vt = *reinterpret_cast<void***>(obj);
            typedef void (*DtorFn)(void*);
            DtorFn dtor = reinterpret_cast<DtorFn>(vt[3]);
            dtor(obj);
        }
    }
}
}   // namespace f4m_1418b24e0

// @f4 0x1418b2560
// hkbBehaviorLinkingUtils::linkSequenceVariables   hkbbehaviorlinkingutils.cpp:540
namespace f4m_1418b2570 {
// src: PC_PDB_2019 0x1418b2570
union PackedReferenceCount{long bits;struct{unsigned short references,size;}words;struct{unsigned references:16;unsigned size:16;}fields;};
class HavokReference{public:virtual void slot0();virtual void slot1();virtual void slot2();virtual void DeleteThis();PackedReferenceCount count;void Add(){if(count.words.size){long before,after;do{before=count.bits;PackedReferenceCount next;next.bits=before;++next.fields.references;after=next.bits;}while(_InterlockedCompareExchange(&count.bits,after,before)!=before);}}void Drop(){if(count.words.size){long before,after;do{before=count.bits;PackedReferenceCount next;next.bits=before;--next.fields.references;after=next.bits;}while(_InterlockedCompareExchange(&count.bits,after,before)!=before);if((unsigned short)after==0)DeleteThis();}}};
struct MapStorage{void*data;int count,capacity;};void*hkMapBase_findKey(MapStorage*,uint64_t);void hkMapBase_remove(MapStorage*,void*);
class hkbSymbolIdMap:public HavokReference{public:virtual void slot4();virtual int GetGlobalId(int);int*ids;void*field18;MapStorage map;};
class hkbSymbolLinker{public:void*names;int size,capacity;hkbSymbolIdMap*hkbSymbolLinker_link(const char**,int);};
class hkbSequenceStringData{public:void*f0;void*f8;void*f10;void*f18;const char**names;int size;};
template<class T>class hkRefPtr{public:T*p;void Assign(const hkRefPtr&other){if(other.p)other.p->Add();if(p)p->Drop();p=other.p;}};
class hkbSequence{public:void*f0;void*f8;void*f10;void*f18;void*f20;void*f28;void*f30;void*f38;void*f40;void*f48;void*f50;void*f58;void*f60;void*f68;void*f70;void*f78;void*f80;void*f88;void*f90;void*f98; hkbSequenceStringData*stringData;hkRefPtr<hkbSymbolIdMap>variableIdMap;};
class hkbBehaviorLinkingUtils{public:static void linkSequenceVariables(hkbSequence&,hkbSymbolLinker&);};
void hkbBehaviorLinkingUtils::linkSequenceVariables(hkbSequence&sequence,hkbSymbolLinker&linker){hkbSequenceStringData*strings=sequence.stringData;int originalSize=linker.size;hkRefPtr<hkbSymbolIdMap>result;result.p=linker.hkbSymbolLinker_link(strings->names,strings->size);int newSize=linker.size;if(newSize>originalSize){for(int i=originalSize;i<newSize;++i){result.p->ids[result.p->GetGlobalId(originalSize)]=-1;hkMapBase_remove(&result.p->map,hkMapBase_findKey(&result.p->map,(uint64_t)originalSize));}}sequence.variableIdMap.Assign(result);result.p->Drop();}
}   // namespace f4m_1418b2570

// @f4 0x1418b27b0
// hkbBehaviorLinkingUtils::linkCharacterProperties   hkbbehaviorlinkingutils.cpp:569
namespace f4m_1418b27c0 {
class hkStringPtr;
class hkbSymbolLinker;
class hkbSymbolIdMap : public hkReferencedObject {};
class hkbCharacterStringData { public: char pad[0x50]; const hkStringPtr* names; int numNames; int getSize() const { return numNames; } const hkStringPtr* begin() const { return names; } };
class hkbCharacterData { public: char pad[0xb0]; hkbCharacterStringData* stringData; };

class hkbCharacterSetup;
extern hkbSymbolIdMap* hkbSymbolLinker_link(hkbSymbolLinker* self, const hkStringPtr* symbolNames, int numSymbolNames);
extern void hkbCharacterSetup_setCharacterPropertyIdMap(hkbCharacterSetup* self, hkbSymbolIdMap* map);

class hkbCharacterSetup { public: char pad[0x40]; hkbCharacterData* data; };
struct hkbBehaviorLinkingUtils {
    static void linkCharacterProperties(hkbCharacterSetup& characterSetup, hkbSymbolLinker& characterPropertyLinker);
};

// src: PC_PDB_2019 0x1418b27c0
void hkbBehaviorLinkingUtils::linkCharacterProperties(hkbCharacterSetup& characterSetup, hkbSymbolLinker& characterPropertyLinker)
{
    hkbCharacterStringData* sd = characterSetup.data->stringData;
    hkbSymbolIdMap* map = hkbSymbolLinker_link(&characterPropertyLinker, sd->begin(), sd->getSize());
    hkbCharacterSetup_setCharacterPropertyIdMap(&characterSetup, map);
    if (map) map->removeReference();
}
}   // namespace f4m_1418b27c0

// @f4 0x1418b2840
// hkbBehaviorLinkingUtils::linkBehaviorCharacterProperties   hkbbehaviorlinkingutils.cpp:526
namespace f4m_1418b2850 {
class hkReferencedObject {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void DeleteThis();
    uint16_t memSizeAndFlags;
    uint16_t referenceCount;
};

struct SourceInfo {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* data;
    uint32_t count;
};

struct SourceHolder {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* field40;
    void* field48;
    void* field50;
    void* field58;
    void* field60;
    SourceInfo* info;
};

struct Builder {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* field40;
    void* field48;
    void* field50;
    void* field58;
    void* field60;
    void* field68;
    void* field70;
    void* field78;
    void* field80;
    void* field88;
    void* field90;
    void* field98;
    void* fielda0;
    void* fielda8;
    void* fieldb0;
    void* fieldb8;
    void* fieldc0;
    SourceHolder* holder;
};

hkReferencedObject* hkbSymbolLinker_link(void* arg, void* data, uint32_t count);
void hkbBehaviorGraph_setCharacterPropertyIdMap(Builder* self, hkReferencedObject* object);

// hkbBehaviorLinkingUtils_linkBehaviorCharacterProperties: builds the shared object from the source data, hands it over and drops the local reference.
void hkbBehaviorLinkingUtils_linkBehaviorCharacterProperties(Builder* self, void* arg)
{
    SourceInfo* info = self->holder->info;
    uint32_t count = info->count;
    void* data = info->data;
    hkReferencedObject* object = hkbSymbolLinker_link(arg, data, count);
    hkbBehaviorGraph_setCharacterPropertyIdMap(self, object);
    if (object && object->referenceCount != 0) {
        long old;
        long updated;
        do {
            old = *(long*)&object->memSizeAndFlags;
            updated = (old & 0xffff0000) | ((old - 1) & 0xffff);
        } while (_InterlockedCompareExchange((long*)&object->memSizeAndFlags, updated, old) != old);
        if ((uint16_t)updated == 0)
            object->DeleteThis();
    }
}
}   // namespace f4m_1418b2850

// @f4 0x1418b2b30
// hkbBehaviorLinkingUtils::SplitAnnotationToEventAndPayload   hkbbehaviorlinkingutils.cpp:654
namespace f4m_1418b2b40 {
class hkbBehaviorLinkingUtils {
public:
    static unsigned int SplitAnnotationToEventAndPayload(const char *apAnnotation, hkStringBuf &arEventName, hkStringBuf &arPayload);
};

// src: PC_PDB_2019 0x1418b2b40
unsigned int hkbBehaviorLinkingUtils::SplitAnnotationToEventAndPayload(const char *apAnnotation, hkStringBuf &arEventName, hkStringBuf &arPayload)
{
    arEventName = apAnnotation;
    unsigned int result = 0;
    int dot = arEventName.indexOf(0x2e);
    if (dot != -1) {
        int start = dot + 1;
        if (start != arEventName.getLength()) {
            arPayload = arEventName.cString();
            arPayload.chompStart(start);
            arEventName.chompEnd(arEventName.getLength() - dot);
            result = 1;
        }
    }
    return result;
}
}   // namespace f4m_1418b2b40

// @f4 0x1418b33d0
// hkbBehaviorLinkingUtils::convertAnnotationsToTriggers   hkbbehaviorlinkingutils.cpp:828
namespace f4m_1418b33e0 {
struct hkContainerHeapAllocator
{
};

template <class T, class Allocator = hkContainerHeapAllocator>
class hkStringMap
{
public:
    uint64_t unk00[3];
};

struct hkReferencedObject
{
    virtual ~hkReferencedObject();
    virtual void v1();
    virtual void v2();
    virtual void deleteReferencedObject();

    union
    {
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void removeReference()
    {
        if (m_memSizeAndFlags != 0)
        {
            long oldVal;
            long newVal;
            do
            {
                oldVal = m_refAndFlags;
                newVal = (oldVal & ~0xffff) | ((oldVal - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_refAndFlags, newVal, oldVal) != oldVal);

            if (static_cast<uint16_t>(newVal) == 0)
            {
                deleteReferencedObject();
            }
        }
    }
};

struct TriggerEntry
{
    uint64_t unk00;
    uint64_t unk08;
    hkReferencedObject* payload;

    void Clear()
    {
        if (payload)
        {
            payload->removeReference();
        }
        payload = 0;
    }
};

template <class T>
void destructArray(T* data, int32_t count)
{
    for (int32_t i = count - 1; i >= 0; --i)
    {
        data[i].Clear();
    }
}

class hkbAnimationBindingWithTriggers
{
public:
    uint64_t unk00;
    uint64_t unk08;
    void* m_binding;
    TriggerEntry* m_triggersData;
    int32_t m_triggersSize;
    int32_t m_triggersCapacityAndFlags;

    void clearTriggers()
    {
        destructArray(m_triggersData, m_triggersSize);
        m_triggersSize = 0;
    }
};

class hkbAnimationBindingSet
{
public:
    uint64_t unk00;
    uint64_t unk08;
    hkbAnimationBindingWithTriggers** m_bindingsData;
    int32_t m_bindingsSize;
    int32_t m_bindingsCapacityAndFlags;
};

class hkbBehaviorLinkingUtils
{
public:
    static void convertAnnotationsToTriggers(
        hkbAnimationBindingWithTriggers* binding,
        hkStringMap<int, hkContainerHeapAllocator> const& annotationToEventIdMap);
    static void convertAnnotationsToTriggers(
        hkbAnimationBindingSet* animationBindingSet,
        hkStringMap<int, hkContainerHeapAllocator> const& annotationToEventIdMap);
};

// src: PC_PDB_2019 0x1418b33e0
void hkbBehaviorLinkingUtils::convertAnnotationsToTriggers(
    hkbAnimationBindingSet* animationBindingSet,
    hkStringMap<int, hkContainerHeapAllocator> const& annotationToEventIdMap)
{
    int32_t numBindings = animationBindingSet->m_bindingsSize;
    for (int32_t i = 0; i < numBindings; ++i)
    {
        hkbAnimationBindingWithTriggers* binding = animationBindingSet->m_bindingsData[i];
        binding->clearTriggers();
        if (binding->m_binding != 0)
        {
            convertAnnotationsToTriggers(binding, annotationToEventIdMap);
        }
    }
}
}   // namespace f4m_1418b33e0

// @f4 0x1418b34d0
// hkbBehaviorLinkingUtils::removeAnnotationTriggers   hkbbehaviorlinkingutils.cpp:845
namespace f4m_1418b34e0 {
struct PhysicsWorld;
struct PhysicsBody
{
    uint8_t bodyState[0xc0];
    PhysicsWorld* world;
};
struct CollisionObject
{
    uint8_t objectState[0x43];
    uint8_t type;
};
struct OverlapEntry
{
    CollisionObject* object;
    uintptr_t contact;
};

struct PhysicsAllocator
{
    virtual void* Allocate(int32_t bytes);
    virtual void* AllocateBuffer(int32_t& bytes);
    virtual void Free(void* address, int32_t bytes);
    virtual void Reserve(int32_t bytes);
    virtual void FreeBuffer(void* address, int32_t bytes);
};
extern PhysicsAllocator hkContainerTempAllocator_s_alloc;

struct OverlapArray
{
    OverlapEntry* entries;
    int32_t count;
    int32_t capacityAndFlags;

    OverlapArray() : entries(0), count(0), capacityAndFlags(INT_MIN) {}

    void ClearAndFree()
    {
        const int32_t capacity = capacityAndFlags;
        count = 0;
        if (capacity >= 0)
        {
            PhysicsAllocator* allocator = &hkContainerTempAllocator_s_alloc;
            allocator->FreeBuffer(entries, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(OverlapEntry)));
        }
    }
};

void hkbUtils_collectNodesLeafFirst(PhysicsWorld* world, PhysicsBody* body, int32_t queryType, OverlapArray* overlaps);
void hkbClipGenerator_removeAnnotationTriggers(CollisionObject* object);

void hkbBehaviorLinkingUtils_removeAnnotationTriggers(PhysicsBody* body)
{
    OverlapArray overlaps;
    hkbUtils_collectNodesLeafFirst(body->world, body, 4, &overlaps);
    ptrdiff_t remaining = overlaps.count;
    if (remaining > 0)
    {
        size_t index = 0;
        do
        {
            CollisionObject* object = overlaps.entries[index].object;
            if (object->type == 4)
                hkbClipGenerator_removeAnnotationTriggers(object);
            ++index;
        } while (--remaining != 0);
    }
    overlaps.ClearAndFree();
}
}   // namespace f4m_1418b34e0

// @f4 0x1418b4170
// hkbBehaviorLinkingUtils::connectAllReferenceBehaviors   hkbbehaviorlinkingutils.cpp:1186
namespace f4m_1418b4180 {
class hkbBehaviorGraph;
class hkbNode { public:
  char m_pad[0x88];
  hkStringPtr m_name;
};
class hkbGenerator : public hkbNode {};
class hkbBehaviorReferenceGenerator : public hkbGenerator { public:
  void setBehavior(hkbBehaviorGraph *behavior) throw();
};
class hkbBehaviorGraph : public hkbGenerator {};

extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;
struct BehaviorTempAllocator {
  hkMemoryAllocator &get(const void *) const { return hkContainerTempAllocator_s_alloc; }
};
template <class V, class A> class hkStorageStringMap { public: char m_pad[0x20]; };
extern const hkClass hkbBehaviorReferenceGeneratorClass;
extern void hkbUtils_collectNodesByClass(const hkClass &, hkbNode *, const hkbBehaviorGraph *, int, void *) throw();
class NameBuf;
extern void hkStringBuf_ctor(NameBuf *self, const char *s) throw();
extern int hkStringBuf_lastIndexOf(const NameBuf *self, char c, int start, int end) throw();
extern void hkStringBuf_slice(NameBuf *self, int startOffset, int length) throw();
inline hkMemoryAllocator &getTempAllocator() { return hkContainerTempAllocator_s_alloc; }
class NameBuf {
public:
  NameBuf(const char *s) throw() { hkStringBuf_ctor(this, s); }
  ~NameBuf() throw() {
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
      getTempAllocator().bufFree(m_data, m_capacityAndFlags & 0x3fffffff);
    }
  }
  int lastIndexOf(char c) const throw() { return hkStringBuf_lastIndexOf(this, c, 0, 0x7fffffff); }
  void slice(int start, int length) throw() { hkStringBuf_slice(this, start, length); }
  const char *cString() const throw() { return m_data; }
  char *m_data;
  int m_size;
  int m_capacityAndFlags;
  char m_inplace[128];
};
extern unsigned __int64 hkCachedHashMap_getWithDefault(void *self, unsigned __int64 key, unsigned __int64 def) throw();

class hkbBehaviorLinkingUtils {
public:
  static void connectAllReferenceBehaviors(hkbGenerator *node, const hkStorageStringMap<hkbBehaviorGraph *, hkContainerHeapAllocator> &referenceBehaviors) throw();
};

// src: PC_PDB_2019 0x1418b4180
void hkbBehaviorLinkingUtils::connectAllReferenceBehaviors(hkbGenerator *node, const hkStorageStringMap<hkbBehaviorGraph *, hkContainerHeapAllocator> &referenceBehaviors) throw()
{
  hkArray<hkbBehaviorReferenceGenerator *, BehaviorTempAllocator> behaviorReferenceInstances;
  hkbUtils_collectNodesByClass(hkbBehaviorReferenceGeneratorClass, node, 0, 12, &behaviorReferenceInstances);
  for (int i = 0; i < behaviorReferenceInstances.getSize(); ++i) {
    hkbBehaviorReferenceGenerator *ref = behaviorReferenceInstances[i];
    const char *s = ref->m_name.cString();
    if (!s) {
      ref->setBehavior(0);
    } else {
      NameBuf name(s);
      int dot = name.lastIndexOf(0x2e);
      if (dot != -1) name.slice(0, dot);
      hkbBehaviorGraph *behavior = (hkbBehaviorGraph *)hkCachedHashMap_getWithDefault((void *)&referenceBehaviors, (unsigned __int64)name.cString(), 0);
      ref->setBehavior(behavior);
      if (behavior) connectAllReferenceBehaviors(behavior, referenceBehaviors);
    }
  }
}
}   // namespace f4m_1418b4180

// @f4 0x1418b4330
// hkbBehaviorLinkingUtils::copyIdMappersAndAnimationBindings   hkbbehaviorlinkingutils.cpp:1227
namespace f4m_1418b4340 {
extern "C" void hkbBehaviorLinkingUtils_copyIdMappersAndAnimationBindingsInternal(void* self, void* a2, void* a3);
extern "C" void hkMapBase_clearAndDeallocate(void* self, const float* value);
extern "C" void hkMapBase_dtor(void* self);
extern "C" float hkContainerHeapAllocator_s_alloc;

struct Local_1418b4340 {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

extern "C" void hkbBehaviorLinkingUtils_copyIdMappersAndAnimationBindings(void* a1, void* a2)
{
    Local_1418b4340 local;
    local.unk00 = nullptr;
    local.unk08 = 0;
    local.unk0c = 0xFFFFFFFF;
    hkbBehaviorLinkingUtils_copyIdMappersAndAnimationBindingsInternal(a1, a2, &local);
    hkMapBase_clearAndDeallocate(&local, &hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(&local);
}
}   // namespace f4m_1418b4340

// @f4 0x1418b4380
// hkbBehaviorLinkingUtils::compileExpressions   hkbbehaviorlinkingutils.cpp:1330
namespace f4m_1418b4390 {
// Layouts this function needs; include/ does not declare these types yet.
// Field names are offsets, not meanings: only what this function reads is known.

struct Owner {
    char unknown_00[0xc0];
    void* field_c0;
};

// One result of the enumeration: a record, and a value kept beside it.
struct RefEntry {
    void* field_00;
    void* field_08;
};

// The list the enumeration returns. A negative capacity means the block is not ours to free.
struct RefList {
    RefEntry* entries;
    int count;
    int capacity;
};

struct Record;

struct RecordVtbl {
    char unknown_00[0x70];
    void (*field_70)(Record* self, struct Collector* out);
};

struct Record {
    RecordVtbl* vftable;
    char unknown_08[0x3b];
    unsigned char field_43;
    char unknown_44[0x8c];
    void** field_d0;
    int field_d8;
    char unknown_dc[4];
    struct RefBlock* field_e0;
};

// A block whose elements start after a 0x10-byte header.
struct RefBlock {
    char header[0x10];
};

struct Item {
    char unknown_00[0x50];
    RefBlock* field_50;
};

struct Collector {
    char unknown_00[0x10];
    void* field_10;
    char unknown_18[0x48];
};

struct PoolVtbl {
    char unknown_00[0x20];
    void (*field_20)(struct Pool* self, void* block, unsigned int size);
};

struct Pool {
    PoolVtbl* vftable;
};

extern Pool hkContainerTempAllocator_s_alloc;

extern void hkbUtils_collectNodesLeafFirst(void* source, void* owner, unsigned int mode, RefList* out);
extern void hkbContext_ctor(Collector* self, unsigned int a, unsigned int b, unsigned int c);
extern void hkbContext_dtor(Collector* self);
extern void hkbBehaviorLinkingUtils_compileExpressionConditions(Collector* self, void* block);

void hkbBehaviorLinkingUtils_compileExpressions(Owner* owner, bool copyAll)
{
    RefList list;
    list.entries = 0;
    list.count = 0;
    list.capacity = (int)0x80000000;

    hkbUtils_collectNodesLeafFirst(owner->field_c0, owner, copyAll ? 0u : 8u, &list);

    Collector collector;
    hkbContext_ctor(&collector, 0u, 0u, 0u);

    __int64 remaining = list.count;
    if (remaining > 0) {
        unsigned __int64 index = 0;
        do {
            collector.field_10 = list.entries[index].field_08;
            Record* record = (Record*)list.entries[index].field_00;
            unsigned int kind = record->field_43;

            if (kind == 0x49) {
                record->vftable->field_70(record, &collector);
            } else if (kind == 8) {
                int total = record->field_d8;
                for (int i = 0; i < total; ++i) {
                    Item* item = (Item*)record->field_d0[i];
                    if (item->field_50 != 0)
                        hkbBehaviorLinkingUtils_compileExpressionConditions(&collector, item->field_50 + 1);
                }

                if (record->field_e0 != 0) {
                    RefBlock* tail = record->field_e0 + 1;
                    if (tail != 0)
                        hkbBehaviorLinkingUtils_compileExpressionConditions(&collector, tail);
                }
            }

            ++index;
        } while (--remaining != 0);
    }

    hkbContext_dtor(&collector);

    list.count = 0;
    if (list.capacity >= 0) {
        unsigned int blocks = (unsigned int)list.capacity & 0x3fffffff;
        hkContainerTempAllocator_s_alloc.vftable->field_20(&hkContainerTempAllocator_s_alloc, list.entries, blocks * 0x10);
    }
}
}   // namespace f4m_1418b4390

// @f4 0x1418b4520
// hkbBehaviorLinkingUtils::precomputeNodeTemplates   hkbbehaviorlinkingutils.cpp:1380
namespace f4m_1418b4530 {
extern "C" void hkbUtils_collectNodesLeafFirst(void* field, void* arg, uint32_t zero, void* array);
extern "C" uint8_t hkContainerTempAllocator_s_alloc[];

// One entry of the temporary list.  src: reasoned name
struct Entry
{
    void* m_pObject;  // 0x00
    void* m_pValue;   // 0x08
};

// src: reasoned name
struct Array
{
    Entry*   m_pData;      // 0x00
    uint32_t m_uSize;      // 0x08
    uint32_t m_uCapacity;  // 0x0c
};

// src: reasoned name
struct Self
{
    uint8_t m_auGap00[0x10];
    void*   m_pField10;  // 0x10
};

// src: reasoned name
struct Arg
{
    uint8_t m_auGap000[0xc0];
    void*   m_pFieldC0;  // 0xc0
};

// The object's vtable slot 0x70.  src: reasoned name
typedef void (*EntryMethod)(void* object, void* self);

// The global allocator's virtual Deallocate.  src: reasoned name
typedef void (*DeallocateFn)(void* allocator, void* data, uint32_t size);

// src: reasoned name — forwards each entry to its object.
void hkbBehaviorLinkingUtils_precomputeNodeTemplates(Self* self, Arg* arg)
{
    Array array;
    array.m_pData = NULL;
    array.m_uSize = 0;
    array.m_uCapacity = 0x80000000;

    hkbUtils_collectNodesLeafFirst(arg->m_pFieldC0, arg, 0, &array);

    void* saved = self->m_pField10;
    for (int i = 0; i < (int)array.m_uSize; ++i)
    {
        self->m_pField10 = array.m_pData[i].m_pValue;
        void* object = array.m_pData[i].m_pObject;
        ((EntryMethod*)*(void***)object)[14](object, self);
    }
    self->m_pField10 = saved;

    array.m_uSize = 0;
    if ((int)array.m_uCapacity >= 0)
        ((DeallocateFn*)*(void***)hkContainerTempAllocator_s_alloc)[4](hkContainerTempAllocator_s_alloc, array.m_pData, (array.m_uCapacity & 0x3fffffff) * 16);
}
}   // namespace f4m_1418b4530

// @f4 0x1418b52e0
// hkbBehaviorLinkingUtils::compileExpressionConditions   hkbbehaviorlinkingutils.cpp:1310
namespace f4m_1418b52f0 {
class HkB_FUN_1418b52f0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void* Get(void* arg);
};

class HkA_FUN_1418b52f0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual HkB_FUN_1418b52f0* Get();
};

extern HkA_FUN_1418b52f0* hkSingleton_s_instance;
extern char hkbExpressionConditionClass;

char* hkClass_isSuperClass(void* table, void* out, void* key);
void hkbExpressionCondition_compile(void* item, void* ctx);

struct Elem_FUN_1418b52f0
{
    char pad[0x28];
    void* ref;
    char pad2[0x48 - 0x30];
};

struct List_FUN_1418b52f0
{
    Elem_FUN_1418b52f0* data;
    int size;
};

void hkbBehaviorLinkingUtils_compileExpressionConditions(void* ctx, List_FUN_1418b52f0* list)
{
    int n = list->size;
    for (int i = 0; i < n; ++i)
    {
        Elem_FUN_1418b52f0* e = &list->data[i];
        if (e->ref)
        {
            char tmp[8];
            HkB_FUN_1418b52f0* a = hkSingleton_s_instance->Get();
            void* b = a->Get(e->ref);
            if (*hkClass_isSuperClass(&hkbExpressionConditionClass, tmp, b))
                hkbExpressionCondition_compile(e->ref, ctx);
        }
    }
}
}   // namespace f4m_1418b52f0

// @f4 0x1418b5380
// hkbBehaviorLinkingUtils::buildClipNameDataToBundleNameData   hkbbehaviorlinkingutils.cpp:891
namespace f4m_1418b5390 {
class Dummy;
struct hkStringMapOperations {};
extern const char *BSConvertStringData_f(const char *apAnimationName) throw();

template <class Ops, class A> class hkCachedHashMap {
public:
  hkCachedHashMap(Ops ops) throw();
  hkResult get(hkUlong key, hkUlong *out) const throw();
  void insert(hkUlong key, hkUlong val) throw();
  Dummy *findOrInsertKey(hkUlong key, hkUlong val) throw();
  hkUlong m_pad[3];
};

template <class V, class A> class hkStringMap {
public:
  hkStringMap() : m_map(hkStringMapOperations()) {}
  void insert(const char *key, V val) { m_map.insert((hkUlong)key, (hkUlong)val); }
  void findOrInsertKey(const char *key, V val) { m_map.findOrInsertKey((hkUlong)key, (hkUlong)val); }
  hkResult get(const char *key, V *out) const { hkUlong tmp; if (m_map.get((hkUlong)key, &tmp) == HK_SUCCESS) { *out = (V)tmp; return HK_SUCCESS; } return HK_FAILURE; }
  hkCachedHashMap<hkStringMapOperations, A> m_map;
};

struct hkbBundleStrings {
  hkStringPtr m_bundleName;
  hkArray<hkStringPtr> m_animationNames;
};
class hkbCharacterStringData {
public:
  char m_pad[0x30];
  hkArray<hkbBundleStrings> m_bundleNames;
};

class hkbBehaviorLinkingUtils {
public:
  struct BundleBindingInfo {
    int m_startingIndex;
    hkStringMap<int, hkContainerHeapAllocator> m_animationNameToIndex;
  };
  static void buildClipNameDataToBundleNameData(const hkbCharacterStringData *stringData,
      hkStringMap<BundleBindingInfo *, hkContainerHeapAllocator> &bundleNameToInfoMap,
      hkArray<BundleBindingInfo> &bundleInfoMapStorage,
      hkStringMap<int, hkContainerHeapAllocator> &looseAnimationNameToIdxMap);
};

// src: PC_PDB_2019 0x1418b5390
void hkbBehaviorLinkingUtils::buildClipNameDataToBundleNameData(const hkbCharacterStringData *stringData,
    hkStringMap<BundleBindingInfo *, hkContainerHeapAllocator> &bundleNameToInfoMap,
    hkArray<BundleBindingInfo> &bundleInfoMapStorage,
    hkStringMap<int, hkContainerHeapAllocator> &looseAnimationNameToIdxMap)
{
  int animIndex = 0;
  for (int i = 0; i < stringData->m_bundleNames.getSize(); ++i) {
    const hkbBundleStrings &bundle = stringData->m_bundleNames[i];
    BundleBindingInfo *info = 0;
    if (bundle.m_bundleName.cString()) {
      if (bundleNameToInfoMap.get(bundle.m_bundleName.cString(), &info) != HK_SUCCESS) {
        info = &bundleInfoMapStorage.expandOne();
        bundleNameToInfoMap.insert(BSConvertStringData_f(bundle.m_bundleName.cString()), info);
      }
      info->m_startingIndex = animIndex;
    }
    for (int j = 0; j < bundle.m_animationNames.getSize(); ++j) {
      const char *animName = BSConvertStringData_f(bundle.m_animationNames[j].cString());
      if (info) info->m_animationNameToIndex.insert(animName, j);
      looseAnimationNameToIdxMap.findOrInsertKey(animName, animIndex + j);
    }
    animIndex += bundle.m_animationNames.getSize();
  }
}
}   // namespace f4m_1418b5390

// @f4 0x1418b5540
// BSConvertStringData   hkbbehaviorlinkingutils.cpp:872
namespace f4m_1418b5550 {
char* hkString_strRchr(char* string, int ch);
int hkString_strLen(char* string);
int hkString_toLower(int ch);

char* BSConvertStringData_f(char* string)
{
    char* found = hkString_strRchr(string, 0x5c);
    if (!found)
        return string;
    int length = hkString_strLen(found);
    for (int i = 0; i < length; ++i)
        found[i] = (char)hkString_toLower((unsigned char)found[i]);
    return found;
}
}   // namespace f4m_1418b5550

// @f4 0x1418b55c0
// _reactivateClip   hkbbehaviorlinkingutils.cpp:1062
namespace f4m_1418b55d0 {
extern "C" void hkStringPtr_ctor(void* self);
extern "C" void hkStringPtr_dtor(void* self);

struct Cls_1418b55d0 {
    uint8_t unk00[0x42];
    uint8_t unk42;
};

struct Arg_1418b55d0 {
    uint8_t unk00[8];
    void* unk08;
};

struct Obj_1418b55d0 {
    uint8_t unk00[0x1ae];
    uint8_t unk1ae;
};

extern "C" void reactivateClip(Arg_1418b55d0* self, Cls_1418b55d0* obj)
{
    if (obj == nullptr) {
        return;
    }
    if (*(void**)((uint8_t*)obj + 0xe8) == nullptr) {
        return;
    }
    void** vtbl = *reinterpret_cast<void***>(obj);
    reinterpret_cast<void(*)(void*, Arg_1418b55d0*)>(vtbl[0x0a])(obj, self);
    void** vtbl2 = *reinterpret_cast<void***>(obj);
    reinterpret_cast<void(*)(void*, Arg_1418b55d0*)>(vtbl2[0x07])(obj, self);

    uint8_t local[8];
    hkStringPtr_ctor(local);

    if (obj->unk42 != 1) {
        void* rax = self->unk08;
        if (rax == nullptr) {
            void* p = *reinterpret_cast<void**>(self);
            rax = *reinterpret_cast<void**>((uint8_t*)p + 0x80);
        }
        if (reinterpret_cast<Obj_1418b55d0*>(rax)->unk1ae != 0) {
            void** vtbl3 = *reinterpret_cast<void***>(obj);
            void* p2 = *reinterpret_cast<void**>(self);
            bool r = reinterpret_cast<bool(*)(void*, void*, void*)>(vtbl3[0x0d])(obj, p2, local);
            if (!r) {
                hkStringPtr_dtor(local);
                return;
            }
        }
        void* rdx = *reinterpret_cast<void**>((uint8_t*)obj + 0x48);
        void** vtbl4 = *reinterpret_cast<void***>(obj);
        rdx = (uint8_t*)rdx + 0x28;
        reinterpret_cast<void(*)(void*, void*, Arg_1418b55d0*)>(vtbl4[0x1d])(obj, rdx, self);
    }

    hkStringPtr_dtor(local);
}
}   // namespace f4m_1418b55d0

// @f4 0x1418b5750
// hkbVariableValueSet::addWord<int>   hkbvariablevalueset.inl:98
namespace f4m_1418b5760 {
struct IntArray {
    int32_t* data;      
    uint32_t unk08;     
    uint32_t unk0c;     
};

struct IntArrayOwner_1418b5760 {
    uint32_t unk00;     
    uint32_t unk04;     
    uint32_t unk08;     
    uint32_t unk0c;     
    uint32_t unk10;     
    uint32_t unk14;     
    uint32_t unk18;     
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, IntArray* array, uint32_t allocatorTag);

uint32_t hkbVariableValueSet_addWord(IntArrayOwner_1418b5760* owner, int32_t value)
{
    uint32_t previous = owner->unk18;
    IntArray* array = (IntArray*)&owner->unk10;

    if (array->unk08 == (array->unk0c & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 4);

    array->data[(int64_t)(int32_t)array->unk08] = value;
    array->unk08++;
    return previous;
}
}   // namespace f4m_1418b5760

// @f4 0x1418b5b00
// hkLocalArray<hkbBehaviorLinkingUtils::BundleBindingInfo>::hkLocalArray<hkbBehaviorLinkingUtils::BundleBindingInfo>   hklocalarray.h:35
namespace f4m_1418b5b10 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// class key unknown (no RTTI)
class hkbBehaviorLinkingUtils {
public:
    // class key unknown (no RTTI)
    struct BundleBindingInfo {
        uint8_t data[0x20];  // src: reasoned (the size the code uses)
    };
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hkbBehaviorLinkingUtils::BundleBindingInfo>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hkbBehaviorLinkingUtils::BundleBindingInfo>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_1418b5b10

// @f4 0x1418b6130
// hkbBehaviorGraphData::operator new   hkbbehaviorgraphdata.h:30
namespace f4m_1418b6140 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkbBehaviorGraphData_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_1418b6140

// @f4 0x1418b6160
// hkbBehaviorGraphStringData::operator new   hkbbehaviorgraphstringdata.h:25
namespace f4m_1418b6170 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkbBehaviorGraphStringData_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_1418b6170

// @f4 0x1418b61d0
// hkbBehaviorGraphStringData::operator delete   hkbbehaviorgraphstringdata.h:25
namespace f4m_1418b61e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;

struct DispatchVtable {
    void* field_0;
    void* field_8;
    void* (*dispatch)(void* object, void* owner, uint32_t index);
};

struct DispatchObject {
    DispatchVtable* vtable;
};

struct ThreadContext {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    DispatchObject* dispatcher;
};

struct RoutedHandle {
    uint64_t field_0;
    uint16_t field_8;
    uint16_t id;
};

void* hkbBehaviorGraphStringData_op_delete(RoutedHandle* handle, uint64_t fallbackIndex)
{
    uint32_t index = static_cast<uint32_t>(fallbackIndex);
    if (handle->id != 0xffff) {
        index = handle->id;
    }
    ThreadContext* context = static_cast<ThreadContext*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    return context->dispatcher->vtable->dispatch(context->dispatcher, handle, index);
}
}   // namespace f4m_1418b61e0

// @f4 0x1418b6380
// hkbBehaviorGraphStringData::`scalar deleting destructor'
namespace f4m_1418b6390 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbBehaviorGraphStringData_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1418b6390(hkObj* self, uint32_t flags) {
    hkbBehaviorGraphStringData_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x50 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1418b6390

// @f4 0x1418b64d0
// hkArrayBase<hkbAnimationBindingWithTriggers *>::_expandBy   hkarray.inl:351
namespace f4m_1418b64e0 {
struct Buffer {
    uint64_t* data;
    int32_t count;
    int32_t capacity;
};

extern "C" void hkArrayUtil_reserve(uint32_t* amount, void* source, Buffer* buffer, int32_t requiredCapacity, int32_t elementSize);

uint64_t* hkArrayBase_expandBy(Buffer* object, void* source, uint32_t count)
{
    int64_t index = object->count;
    int32_t capacity = object->capacity & 0x3fffffff;
    int32_t required = (int32_t)(index + count);
    if (capacity < required) {
        capacity += capacity;
        if (required < capacity) required = capacity;
        uint32_t newCount;
        hkArrayUtil_reserve(&newCount, source, object, required, 8);
    }
    uint64_t* data = object->data;
    object->count += (int32_t)count;
    return data + index;
}
}   // namespace f4m_1418b64e0

// @f4 0x1418b67a0
// hkArrayBase<hkbAnimationBindingWithTriggers *>::_reserve   hkarray.inl:76
namespace f4m_1418b67b0 {
struct HashSlot_1418b67b0
{
    uint32_t value;
};

struct HashTable_1418b67b0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_1418b67b0* slot, void* key, HashTable_1418b67b0* table, int capacity, int mode);

HashSlot_1418b67b0* hkArrayBase_reserve(HashTable_1418b67b0* table, HashSlot_1418b67b0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1418b67b0

// @f4 0x1418b6ba0
// hkArray<hkbAnimationBindingWithTriggers *,hkContainerHeapAllocator>::expandBy   hkarray.h:352
namespace f4m_1418b6bb0 {
// src: placeholder name hkArray_expandBy (the real member is an hkArray method; shape and callee from local disassembly)
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct hkResult { int res; hkResult(int r) : res(r) {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator &allocator, void *array, int numElem, int sizeElem); };
struct hkElemStub_1418b6bb0 { char bytes[8]; };
struct hkArrayStub_1418b6bb0 {
    hkElemStub_1418b6bb0 *data; int size; int capacityAndFlags;
    hkElemStub_1418b6bb0 *hkArray_expandBy(int n);
};
hkElemStub_1418b6bb0 *hkArrayStub_1418b6bb0::hkArray_expandBy(int n)
{
    int oldSize = size;
    int newSize = oldSize + n;
    int cap = capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int want = cap * 2;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newSize < want ? want : newSize, 8);
    }
    hkElemStub_1418b6bb0 *p = data + oldSize;
    size += n;
    return p;
}
}   // namespace f4m_1418b6bb0

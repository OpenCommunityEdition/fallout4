#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stdint.h>
#include <windows.h>

// @f4 0x1416a5660
// BSAnimGraphVisit::BShkbVisitor::~BShkbVisitor   bsanimationgraphvisitation.cpp:51
namespace f4m_1416a5670 {
struct BehaviorGraph
{
    void** dispatch;
    union
    {
        volatile long referenceState;
        struct
        {
            uint16_t referenceCount;
            uint16_t allocationTag;
        } fields;
    };

    void Release()
    {
        if (fields.allocationTag)
        {
            long previous;
            long next;
            do
            {
                previous = referenceState;
                next = (previous & ~0xffff) | ((previous - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&referenceState, next, previous) != previous);

            if (static_cast<uint16_t>(next) == 0)
            {
                typedef void (*DeleteGraph)(BehaviorGraph*);
                reinterpret_cast<DeleteGraph>(dispatch[3])(this);
            }
        }
    }
};

struct BShkbVisitor
{
    const void* const* dispatch;
    BehaviorGraph* graph;
};

extern const void* const DAT_142c896c8[];

void BSAnimGraphVisit_BShkbVisitor_dtor(BShkbVisitor* visitor)
{
    visitor->dispatch = DAT_142c896c8;
    BehaviorGraph* graph = visitor->graph;
    if (graph)
        graph->Release();
}
}   // namespace f4m_1416a5670

// @f4 0x1416a56d0
// BSAnimGraphVisit::BShkbVisitor::SetCharacter   bsanimationgraphvisitation.cpp:66
namespace f4m_1416a56e0 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An object holding a reference-counted Havok object at +8.  src: reasoned
struct HavokReferenceOwner_1416a56e0 {
    void SetReference(hkReferencedObject& replacement);

    void* unk00;
    hkReferencedObject* object;
};

// src: reasoned name (drops the old object, then keeps a reference to the new one)
void HavokReferenceOwner_1416a56e0::SetReference(hkReferencedObject& replacement)
{
    if (object)
        object->removeReference();
    object = &replacement;
    replacement.addReference();
}
}   // namespace f4m_1416a56e0

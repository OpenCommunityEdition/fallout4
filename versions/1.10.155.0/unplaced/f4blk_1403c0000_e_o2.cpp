#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "BSSpinLock.h"


// 1.10.163: 0x1403cef30
namespace f4m_1403cef30 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct Handle_1403cef30
{
    char pad00[0x20];
    struct Ref
    {
        virtual ~Ref();
        virtual void DeleteThis();
        long refs;              // 0x08
    } ref;                      // 0x20 (refs at 0x28)
    char pad30[0x10];
};

struct Child_1403cef30;
Handle_1403cef30* FUN_140408580(Child_1403cef30* child);
void FUN_1403c9fb0(void* ctx, Handle_1403cef30* handle);

struct Owner_1403cef30
{
    char pad00[0x128];
    Child_1403cef30** children;     // 0x128
    uint16_t pad130;
    uint16_t count;                 // 0x132

    int FUN_1403cef30(void** ctx);
};

int Owner_1403cef30::FUN_1403cef30(void** ctx)
{
    uint32_t i = 0;
    bool done = false;
    while (!done)
    {
        if (i >= count)
        {
            done = true;
        }
        else
        {
            Child_1403cef30* child = children[i];
            if (child)
            {
                Handle_1403cef30* h = FUN_140408580(child);
                if (h)
                {
                    _InterlockedIncrement(&h->ref.refs);
                    FUN_1403c9fb0(*ctx, h);
                    Handle_1403cef30::Ref* r = &h->ref;
                    if ((AtomicDecrement(&r->refs) & 0x3ff) == 0)
                        r->DeleteThis();
                }
            }
            ++i;
        }
    }
    return true;
}
}   // namespace f4m_1403cef30

// 1.10.163: 0x1403cefd0
namespace f4m_1403cefd0 {
struct RunAnimationsParams;
class NiAVObject;
class TESObjectREFR;

namespace CELLJobs
{
    void Queue3D(NiAVObject* apObject, const RunAnimationsParams& arParams, bool abFlag);
}

struct TESObjectREFRVTable
{
    void (*methods[0x5b0 / sizeof(void*)])();
    void* (*GetReferenceData)(TESObjectREFR* apThis);
};

class TESObjectREFR
{
public:
    const TESObjectREFRVTable* vtable;

    void* GetReferenceData()
    {
        return vtable->GetReferenceData(this);
    }
};

class NiAVObject
{
public:
    uint8_t objectState[0x110];
    TESObjectREFR* userData;
};

class NiNode : public NiAVObject
{
public:
    uint64_t nodeFlags;
    uint64_t childArrayVtable;
    NiAVObject** childrenBase;
    uint16_t childrenCapacity;
    uint16_t childrenCount;

    bool GetChildAt(uint32_t auiIndex, NiAVObject*& arpChild) const
    {
        if (auiIndex >= childrenCount)
            return false;
        arpChild = childrenBase[auiIndex];
        return true;
    }

    int32_t FUN_1403cefd0(const RunAnimationsParams* const& arpParams);
};

int32_t NiNode::FUN_1403cefd0(const RunAnimationsParams* const& arpParams)
{
    uint32_t uiIndex = 0;
    NiAVObject* pChild = 0;
    while (GetChildAt(uiIndex, pChild))
    {
        if (pChild)
        {
            TESObjectREFR* pRef = pChild->userData;
            if (!pRef || !pRef->GetReferenceData())
            {
                CELLJobs::Queue3D(pChild, *arpParams, true);
            }
        }
        ++uiIndex;
    }
    return 1;
}
}   // namespace f4m_1403cefd0

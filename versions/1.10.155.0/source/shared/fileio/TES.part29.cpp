#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x140107350
// `anonymous namespace'::FilterReferencesForAllKeywordsOfSet<`anonymous namespace'::CollectReferences>::operator()   tes.cpp:10659
namespace f4m_140107360 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140107360Functor {
    const void* const* vtable;
    void* allocator;
};

class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* Data() const { return static_cast<T*>(this->data); }
};

class BGSKeyword;
class TBO_InstanceData;

class BGSKeywordForm {
public:
    virtual void Unknown00();
    virtual bool HasKeyword(const BGSKeyword* akKeyword, const TBO_InstanceData* akData) const;
};

class TESObjectREFR {
public:
    char pad00[0x28];
    volatile long refCount;
    char pad2c[0x24];
    BGSKeywordForm keywordForm;
};

template <class T>
class NiPointer {
public:
    __forceinline NiPointer(const NiPointer& other) : ptr(other.ptr) {
        T* object = other.ptr;
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        ptr = object;
    }

    T* ptr;
};

namespace {

struct CollectReferences {
    BSTArray<NiPointer<TESObjectREFR>, BSScrapArrayAllocator>& references;

    __forceinline void operator()(NiPointer<TESObjectREFR>& aspRef) const
    {
        uint32_t capacity = references.capacity;
        BSTArray<NiPointer<TESObjectREFR>, BSScrapArrayAllocator>& array = references;
        Unknown140107360Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &array;
        uint32_t index = array.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, 8);
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&array.Data()[index]) NiPointer<TESObjectREFR>(aspRef);
        }
    }
};

template <class Collector>
struct FilterReferencesForAllKeywordsOfSet {
    const BSTArray<BGSKeyword*, BSScrapArrayAllocator>& keywords;
    Collector& collector;

    int operator()(NiPointer<TESObjectREFR>& aspRef) const;
};

// src: PC_PDB_2019 0x140107360
template <class Collector>
int FilterReferencesForAllKeywordsOfSet<Collector>::operator()(NiPointer<TESObjectREFR>& aspRef) const
{
    if (aspRef.ptr) {
        bool hasAll = true;
        for (uint32_t i = 0; i < keywords.size && hasAll; ++i) {
            BGSKeywordForm& form = aspRef.ptr->keywordForm;
            hasAll = form.HasKeyword(keywords.Data()[i], 0);
        }
        if (hasAll) {
            collector(aspRef);
        }
    }
    return 1;
}

template int FilterReferencesForAllKeywordsOfSet<CollectReferences>::operator()(NiPointer<TESObjectREFR>&) const;

} // namespace
}   // namespace f4m_140107360

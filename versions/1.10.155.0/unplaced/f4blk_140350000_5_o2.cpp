#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "NiTransform.h"
#include "BSFixedString.h"
#include "NiPointer_NiTexture.h"
#include <new>
#include "BSSpinLock.h"


// 1.10.163: 0x140355150
namespace f4m_140355150 {
bool FUN_140568cd0(void* obj, uint32_t type);

struct SmallArray {
    uint32_t capacity;
    uint32_t pad4;
    union {
        void** heap;
        void* local[1];
    };
    uint32_t count;

    bool empty() const {
        return count == 0;
    }
    void** data() {
        return (capacity & 0x80000000) ? local : heap;
    }
    void** begin() {
        return empty() ? nullptr : data();
    }
    void** end() {
        return empty() ? nullptr : data() + count;
    }
};

int FUN_140355150(SmallArray* arr, bool** out)
{
    void** it = arr->begin();
    void** end = arr->end();
    int result = 1;
    while (it != end) {
        void* item = *it;
        **out = item && FUN_140568cd0(item, 0x11);
        result = (**out == false);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140355150

// 1.10.163: 0x140355210
namespace f4m_140355210 {
namespace BSContainer {
// src: PDB 1.10.155 (BSVisit::BSVisitControl)
enum ForEachResult {
    kStop = 0,
    kContinue = 1,
};
}  // namespace BSContainer

struct BGSModTemplateItem;  // src: PDB 1.10.155

// BSTArray<BGSMod::Template::Item*, BSTArrayHeapAllocator>  src: PDB 1.10.155
class ModItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BGSModTemplateItem** begin() const
    {
        BGSModTemplateItem** p;
        if (size == 0)
            p = nullptr;
        else
            p = static_cast<BGSModTemplateItem**>(data);
        return p;
    }

    BGSModTemplateItem** end() const
    {
        BGSModTemplateItem** p;
        if (size == 0)
            p = nullptr;
        else
            p = static_cast<BGSModTemplateItem**>(data) + size;
        return p;
    }
};

// The closure captured by the HasObject lambda.  src: PDB 1.10.155
struct HasObjectFunctor {
    bool* bresult;  // +0x00
    void* context;  // +0x08
};

// BGSMod::Container::ForEachPropertyMod  src: PDB 1.10.155
BSContainer::ForEachResult FUN_1403564d0(void* container, HasObjectFunctor* functor);

// BGSMod::Container::ForEachAttachmentMod  src: PDB 1.10.155
void FUN_140355450(void* container, void** functorPtr);

// BSTArray<BGSMod::Template::Item *,BSTArrayHeapAllocator>::ForEach<<lambda_6f21784653a1b39cf7874370a81a1852> >  // src: PC_PDB_2019 0x140355210
BSContainer::ForEachResult FUN_140355210(ModItemArray* array, const HasObjectFunctor* functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSModTemplateItem** it = array->begin(), **itEnd = array->end(); it != itEnd; ++it)
    {
        HasObjectFunctor arFunctor = *functor;
        char* container = reinterpret_cast<char*>(*it) + 0x10;
        if (FUN_1403564d0(container, &arFunctor) == BSContainer::kContinue)
        {
            void* arFunctorPtr = &arFunctor;
            FUN_140355450(container, &arFunctorPtr);
        }
        result = *functor->bresult ? BSContainer::kStop : BSContainer::kContinue;
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace f4m_140355210

// 1.10.163: 0x1403552e0
namespace f4m_1403552e0 {
// Each element is tested against two values carried by the caller's context.
int FUN_140355540(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int FUN_1403552e0(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = FUN_140355540(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1403552e0

// 1.10.163: 0x140355360
namespace f4m_140355360 {
struct Object_140355360;
struct Object2_140355360;
struct Object3_140355360;

struct Object_140355360
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x8];
    int m18; // +0x18
};

struct Object2_140355360
{
    Object3_140355360* m0; // +0x0
    void* m8; // +0x8
};

struct Object3_140355360
{
    unsigned char m0; // +0x0
};

unsigned char FUN_14035af70(void*, void*, void*);

int FUN_140355360(Object_140355360* apArg1, Object2_140355360* apArg2)
{
    void* value;
    if (apArg1->m18 == 0)
    {
        value = 0;
    }
    else
    {
        value = apArg1->m8;
    }
    void* value2;
    if (apArg1->m18 == 0)
    {
        value2 = 0;
    }
    else
    {
        value2 = (uint8_t*)apArg1->m8 + ((unsigned __int64)(unsigned int)apArg1->m18) * 8;
    }
    void* value7 = value;
    if ((void*)value != (void*)value2)
    {
        void* cur = value;
        void* value6;
        do
        {
            int value5;
            if ((FUN_14035af70(apArg2->m8, cur, cur)) == 0 && apArg2->m0->m0 == 0)
            {
                value5 = 0;
            }
            else
            {
                value5 = 1;
            }
            value6 = apArg2->m0;
            apArg2->m0->m0 = value5;
            cur = (uint8_t*)cur + 0x8;
        } while (((void*)(cur)) != (void*)value2);
        value7 = cur;
    }
    return 1;
}
}   // namespace f4m_140355360

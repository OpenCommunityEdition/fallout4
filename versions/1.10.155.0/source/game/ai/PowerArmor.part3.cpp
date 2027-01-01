#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include <new>
#include "Actor.h"
#include "BSSpinLock.h"
#include <emmintrin.h>
#include "BaseFormComponent.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <cstdint>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"

// @f4 0x1409d72a0
// BSTArray<BGSMod::Attachment::Mod const *,BSScrapArrayAllocator>::Add<BGSMod::Attachment::Mod *>   bstarray.inl:629
namespace f4m_1409d72b0 {
// BSTArray<T*, BSScrapArrayAllocator>::push_back: appends one pointer to a scrap-heap array, returns its index.

template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t push_back(T value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

uint32_t BSTArray_Add_6(ScrapArray<void*>* array, void* item)
{
    return array->push_back(item);
}
}   // namespace f4m_1409d72b0

// @f4 0x1409dca40
// BSTArray<BGSMod::Attachment::Mod const *,BSScrapArrayAllocator>::Add   bstarray.inl:602
namespace f4m_1409dca50 {
struct Object;
struct Arg1;
struct Elem2_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Arg1
{
	unsigned __int64 u0;
};

struct Elem2_8
{
	unsigned __int64 u0;
};



unsigned int BSTArray_Add_8(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, v0, 8);
	Elem2_8* v1 = (Elem2_8*)&((Elem2_8*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = apArg1->u0;
	}
	return r0;
}
}   // namespace f4m_1409dca50

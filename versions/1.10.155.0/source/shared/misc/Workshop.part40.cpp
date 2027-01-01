#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include <string.h>
#include <vector>
#include <functional>

// @f4 0x14024ed80
// std::_Func_impl<std::_Callable_obj<<lambda_929d9fe29ecc0b2964e28461ef73ac26>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridConnection const &,std::_Nil,std::_Nil,s   functional:239
namespace f4m_14024ed90 {
// FuncImpl::_Copy: std::_Func_impl<...>::_Copy, virtual slot 0. // src: RTTI (owner in pack.json)

extern "C" {
    extern int DAT_1438cce00;
    extern char DAT_1438cc980[];
    extern char DAT_142c66988[];
    extern void* DAT_142c17848;
    void MemoryManager_UpdateInitState(void*, void*);
    void* MemoryManager_Allocate(void*, unsigned long long, unsigned long long, unsigned long long);
}

__declspec(noreturn) inline void bad_alloc()
{
    ((void(*)())DAT_142c17848)();
}

struct CallableState {
    unsigned long long word0;
    unsigned long long word1;
    unsigned long long word2;
};

struct FuncImpl {
    void* vptr;
    CallableState callable;
    char allocator;

    void* _Copy(void* where);
};

void* FuncImpl::_Copy(void* where)
{
    if (where == 0) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        void* p = 0;
        if ((p = MemoryManager_Allocate(&DAT_1438cc980, 0x28, 0, 0)) == 0)
            bad_alloc();
        where = p;
    }
    *(void**)where = (void*)DAT_142c66988;
    ((unsigned long long*)where)[1] = callable.word0;
    ((unsigned long long*)where)[2] = callable.word1;
    ((unsigned long long*)where)[3] = callable.word2;
    return where;
}
}   // namespace f4m_14024ed90

// @f4 0x14024ee00
// std::_Func_impl<std::_Callable_obj<<lambda_9656ec2329d67b8d2c13d09269547511>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridConnection const &,std::_Nil,std::_Nil,s   functional:239
namespace f4m_14024ee10 {
struct MemoryManager;
struct GridConnectionVisitorVTable;
struct GridConnectionVisitorContext;

struct GridConnectionVisitor
{
    const GridConnectionVisitorVTable* vtable;
    GridConnectionVisitorContext* context;
    std::allocator<GridConnectionVisitor> allocator;
};

extern const GridConnectionVisitorVTable DAT_142c66a08;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

GridConnectionVisitor* std_Func_impl_Copy_5(const GridConnectionVisitor* visitor,
                                    GridConnectionVisitor* destination)
{
    if (!destination)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        destination = static_cast<GridConnectionVisitor*>(
            MemoryManager_Allocate(&DAT_1438cc980, sizeof(GridConnectionVisitor), 0, false));
        if (!destination)
            std::_Xbad_alloc();
    }

    destination->vtable = &DAT_142c66a08;
    destination->context = visitor->context;
    return destination;
}
}   // namespace f4m_14024ee10

// @f4 0x14024ef60
// std::_Func_impl<std::_Callable_obj<<lambda_ad2bacf630a3b2a6c2dc56862e4d85e3>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridAdjacencyMapNode &,std::_Nil,std::_Nil,s   functional:239
namespace f4m_14024ef70 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	char pad28[0x8];
};
extern void* DAT_142c66788[];

Object* std_Func_impl_Copy_8(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x30, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_142c66788;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	pObject->u20 = apThis->u20;
	return pObject;
}
}   // namespace f4m_14024ef70

#include "f4_common.h"
#include <xutility>
#include "MemoryManager.h"
#include <functional>

// @f4 0x14024eff0
// std::_Func_impl<std::_Callable_obj<<lambda_c29ad068b1cc55bbae20d4bf0f356e1f>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridAdjacencyMapNode &,std::_Nil,std::_Nil,s   functional:239
namespace f4m_14024f000 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142c669c8;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Copy(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Copy(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_142c669c8;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_14024f000

// @f4 0x14024f3e0
// std::_Func_impl<std::_Callable_obj<<lambda_a3113fde1043ec947d3abfa6f74f6964>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridAdjacencyMapNode &,std::_Nil,std::_Nil,s   functional:239
namespace f4m_14024f3f0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_a3113fde...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct Lambdaa3113fdeFuncImpl
{
    virtual Lambdaa3113fdeFuncImpl* _Copy(void* where) = 0;
    virtual Lambdaa3113fdeFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaa3113fdeFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdaa3113fdeFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14024f3f0

// @f4 0x14024f440
// std::_Func_impl<std::_Callable_obj<<lambda_ad2bacf630a3b2a6c2dc56862e4d85e3>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridAdjacencyMapNode &,std::_Nil,std::_Nil,s   functional:239
namespace f4m_14024f450 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_ad2bacf6...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct Lambdaad2bacf6FuncImpl
{
    virtual Lambdaad2bacf6FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaad2bacf6FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaad2bacf6FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdaad2bacf6FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14024f450

// @f4 0x14024f4a0
// std::_Func_impl<std::_Callable_obj<<lambda_c29ad068b1cc55bbae20d4bf0f356e1f>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridAdjacencyMapNode &,std::_Nil,std::_Nil,s   functional:239
namespace f4m_14024f4b0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_c29ad068...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct Lambdac29ad068FuncImpl
{
    virtual Lambdac29ad068FuncImpl* _Copy(void* where) = 0;
    virtual Lambdac29ad068FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdac29ad068FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdac29ad068FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14024f4b0

// @f4 0x14024f500
// std::_Func_impl<std::_Callable_obj<<lambda_e0e0472162cfbe6e8d034c0e6eba28aa>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridAdjacencyMapNode &,std::_Nil,std::_Nil,s   functional:239
namespace f4m_14024f510 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_e0e04721...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct Lambdae0e04721FuncImpl
{
    virtual Lambdae0e04721FuncImpl* _Copy(void* where) = 0;
    virtual Lambdae0e04721FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdae0e04721FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdae0e04721FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14024f510

// @f4 0x14024f560
// std::_Func_impl<std::_Callable_obj<<lambda_f84b8c60e39bd2e01c8ba533b9b1d54f>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridAdjacencyMapNode &,std::_Nil,std::_Nil,s   functional:239
namespace f4m_14024f570 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_f84b8c60...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct Lambdaf84b8c60FuncImpl
{
    virtual Lambdaf84b8c60FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaf84b8c60FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaf84b8c60FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdaf84b8c60FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14024f570

// @f4 0x14024f610
// std::_Func_impl<std::_Callable_obj<<lambda_9656ec2329d67b8d2c13d09269547511>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridConnection const &,std::_Nil,std::_Nil,s   functional:239
namespace f4m_14024f620 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_9656ec23_op_call(void*);

void std_Func_impl_Do_call_6(Object* apArg1)
{
    lambda_9656ec23_op_call(&apArg1->m8);
}
}   // namespace f4m_14024f620

// @f4 0x14024f620
// std::_Func_impl<std::_Callable_obj<<lambda_99b9e662d59d0132ee41231142149a68>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridConnection const &,std::_Nil,std::_Nil,s   functional:239
namespace f4m_14024f630 {
namespace BSContainer {
enum ForEachResult { FOR_EACH_RESULT_CONTINUE = 1 };
}

namespace PowerUtils {
struct GridConnection {
    uint32_t uiConnection;
    uint32_t uiConnector;
};

class PowerGrid;
}

namespace std {
struct _Nil {};
}

struct LambdaCallable {
    uint32_t node;
    uint8_t pad04[4];
    PowerUtils::PowerGrid* grid;
};

struct FuncImplLambda {
    uint8_t pad0[8];
    LambdaCallable* callable;
    PowerUtils::PowerGrid** gridPtr;
};

void PowerUtils_PowerGrid_AddEdgeToNode(PowerUtils::PowerGrid* grid, uint32_t a, uint32_t b, uint32_t c);

// src: PC_PDB_2019 0x14024f630
BSContainer::ForEachResult FuncImplLambda_Do_call(FuncImplLambda* obj, const PowerUtils::GridConnection& _V0)
{
    LambdaCallable* callable = obj->callable;
    uint32_t node = callable->node;
    uint32_t connector = _V0.uiConnector;
    uint32_t connection = _V0.uiConnection;
    PowerUtils::PowerGrid* grid = *obj->gridPtr;
    if (node != connection)
    {
        PowerUtils_PowerGrid_AddEdgeToNode(grid, node, connection, connector);
        PowerUtils_PowerGrid_AddEdgeToNode(grid, connection, node, connector);
    }
    return BSContainer::FOR_EACH_RESULT_CONTINUE;
}
}   // namespace f4m_14024f630

// @f4 0x14024f690
// std::_Func_impl<std::_Callable_obj<<lambda_a3113fde1043ec947d3abfa6f74f6964>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridAdjacencyMapNode &,std::_Nil,std::_Nil,s   functional:239
namespace f4m_14024f6a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_a3113fde_op_call(void*);

void std_Func_impl_Do_call_7(Object* apArg1)
{
    lambda_a3113fde_op_call(&apArg1->m8);
}
}   // namespace f4m_14024f6a0

// @f4 0x14024f6a0
// std::_Func_impl<std::_Callable_obj<<lambda_ad2bacf630a3b2a6c2dc56862e4d85e3>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridAdjacencyMapNode &,std::_Nil,std::_Nil,s   functional:239
namespace f4m_14024f6b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_ad2bacf6_op_call(void*);

void std_Func_impl_Do_call_8(Object* apArg1)
{
    lambda_ad2bacf6_op_call(&apArg1->m8);
}
}   // namespace f4m_14024f6b0

// @f4 0x14024f6b0
// std::_Func_impl<std::_Callable_obj<<lambda_c29ad068b1cc55bbae20d4bf0f356e1f>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridAdjacencyMapNode &,std::_Nil,std::_Nil,s   functional:239
namespace f4m_14024f6c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_c29ad068_op_call(void*);

void std_Func_impl_Do_call_9(Object* apArg1)
{
    lambda_c29ad068_op_call(&apArg1->m8);
}
}   // namespace f4m_14024f6c0

// @f4 0x14024f720
// std::_Func_impl<std::_Callable_obj<<lambda_f84b8c60e39bd2e01c8ba533b9b1d54f>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridAdjacencyMapNode &,std::_Nil,std::_Nil,s   functional:239
namespace f4m_14024f730 {
enum class ForEachResult : int;
struct GridAdjacencyMapNode;
struct GridAdjacencyMap;

struct GridAdjacencyCallback
{
    GridAdjacencyMap* map;
};

ForEachResult lambda_f84b8c60_op_call(GridAdjacencyCallback* callback, GridAdjacencyMapNode& node);

class GridAdjacencyVisitor
{
public:
    ForEachResult std_Func_impl_Do_call_11(GridAdjacencyMapNode& node);

private:
    const void* vtable;
    GridAdjacencyCallback callback;
};

ForEachResult GridAdjacencyVisitor::std_Func_impl_Do_call_11(GridAdjacencyMapNode& node)
{
    return lambda_f84b8c60_op_call(&callback, node);
}
}   // namespace f4m_14024f730

// @f4 0x14024f730
// std::_Callable_base<<lambda_054c0f92026acdc3af737f9060c8d16c>,0>::_Get   xrefwrap:326
namespace f4m_14024f740 {
// Returns the object itself.
void* std_Callable_base_Get(void* self) { return self; }
}   // namespace f4m_14024f740

// @f4 0x14024f740
// std::_Callable_base<<lambda_054c0f92026acdc3af737f9060c8d16c>,0>::_Get   xrefwrap:321
namespace f4m_14024f750 {
// Returns the object itself.
void* std_Callable_base_Get_2(void* self) { return self; }
}   // namespace f4m_14024f750

// @f4 0x14024f750
// std::_Callable_base<<lambda_0fbe6c20cb848d3946f7eb3dad25598a>,0>::_Get   xrefwrap:326
namespace f4m_14024f760 {
// Returns the object itself.
void* std_Callable_base_Get_3(void* self) { return self; }
}   // namespace f4m_14024f760

// @f4 0x14024f760
// std::_Callable_base<<lambda_0fbe6c20cb848d3946f7eb3dad25598a>,0>::_Get   xrefwrap:321
namespace f4m_14024f770 {
// Returns the object itself.
void* std_Callable_base_Get_4(void* self) { return self; }
}   // namespace f4m_14024f770

// @f4 0x14024f770
// std::_Callable_base<<lambda_1e2e2f3207944ac8aaf62ff35af4ee45>,0>::_Get   xrefwrap:326
namespace f4m_14024f780 {
// Returns the object itself.
void* std_Callable_base_Get_5(void* self) { return self; }
}   // namespace f4m_14024f780

// @f4 0x14024f780
// std::_Callable_base<<lambda_1e2e2f3207944ac8aaf62ff35af4ee45>,0>::_Get   xrefwrap:321
namespace f4m_14024f790 {
// Returns the object itself.
void* std_Callable_base_Get_6(void* self) { return self; }
}   // namespace f4m_14024f790

// @f4 0x14024f790
// std::_Callable_base<<lambda_8ecb0e8b234fd35dc5ae505953507ccb>,0>::_Get   xrefwrap:326
namespace f4m_14024f7a0 {
// Returns the object itself.
void* std_Callable_base_Get_7(void* self) { return self; }
}   // namespace f4m_14024f7a0

// @f4 0x14024f7a0
// std::_Callable_base<<lambda_8ecb0e8b234fd35dc5ae505953507ccb>,0>::_Get   xrefwrap:321
namespace f4m_14024f7b0 {
// Returns the object itself.
void* std_Callable_base_Get_8(void* self) { return self; }
}   // namespace f4m_14024f7b0

// @f4 0x14024f7b0
// std::_Callable_base<<lambda_929d9fe29ecc0b2964e28461ef73ac26>,0>::_Get   xrefwrap:326
namespace f4m_14024f7c0 {
// Returns the object itself.
void* std_Callable_base_Get_9(void* self) { return self; }
}   // namespace f4m_14024f7c0

// @f4 0x14024f7c0
// std::_Callable_base<<lambda_929d9fe29ecc0b2964e28461ef73ac26>,0>::_Get   xrefwrap:321
namespace f4m_14024f7d0 {
// Returns the object itself.
void* std_Callable_base_Get_10(void* self) { return self; }
}   // namespace f4m_14024f7d0

// @f4 0x14024f7d0
// std::_Callable_base<<lambda_9656ec2329d67b8d2c13d09269547511>,0>::_Get   xrefwrap:326
namespace f4m_14024f7e0 {
// Returns the object itself.
void* std_Callable_base_Get_11(void* self) { return self; }
}   // namespace f4m_14024f7e0

// @f4 0x14024f7e0
// std::_Callable_base<<lambda_9656ec2329d67b8d2c13d09269547511>,0>::_Get   xrefwrap:321
namespace f4m_14024f7f0 {
// Returns the object itself.
void* std_Callable_base_Get_12(void* self) { return self; }
}   // namespace f4m_14024f7f0

// @f4 0x14024f7f0
// std::_Callable_base<<lambda_99b9e662d59d0132ee41231142149a68>,0>::_Get   xrefwrap:326
namespace f4m_14024f800 {
// Returns the object itself.
void* std_Callable_base_Get_13(void* self) { return self; }
}   // namespace f4m_14024f800

// @f4 0x14024f800
// std::_Callable_base<<lambda_99b9e662d59d0132ee41231142149a68>,0>::_Get   xrefwrap:321
namespace f4m_14024f810 {
// Returns the object itself.
void* std_Callable_base_Get_14(void* self) { return self; }
}   // namespace f4m_14024f810

// @f4 0x14024f810
// std::_Callable_base<<lambda_a3113fde1043ec947d3abfa6f74f6964>,0>::_Get   xrefwrap:326
namespace f4m_14024f820 {
// Returns the object itself.
void* std_Callable_base_Get_15(void* self) { return self; }
}   // namespace f4m_14024f820

// @f4 0x14024f820
// std::_Callable_base<<lambda_a3113fde1043ec947d3abfa6f74f6964>,0>::_Get   xrefwrap:321
namespace f4m_14024f830 {
// Returns the object itself.
void* std_Callable_base_Get_16(void* self) { return self; }
}   // namespace f4m_14024f830

// @f4 0x14024f830
// std::_Callable_base<<lambda_ad2bacf630a3b2a6c2dc56862e4d85e3>,0>::_Get   xrefwrap:326
namespace f4m_14024f840 {
// Returns the object itself.
void* std_Callable_base_Get_17(void* self) { return self; }
}   // namespace f4m_14024f840

// @f4 0x14024f840
// std::_Callable_base<<lambda_ad2bacf630a3b2a6c2dc56862e4d85e3>,0>::_Get   xrefwrap:321
namespace f4m_14024f850 {
// Returns the object itself.
void* std_Callable_base_Get_18(void* self) { return self; }
}   // namespace f4m_14024f850

// @f4 0x14024f850
// std::_Callable_base<<lambda_c29ad068b1cc55bbae20d4bf0f356e1f>,0>::_Get   xrefwrap:326
namespace f4m_14024f860 {
// Returns the object itself.
void* std_Callable_base_Get_19(void* self) { return self; }
}   // namespace f4m_14024f860

// @f4 0x14024f860
// std::_Callable_base<<lambda_c29ad068b1cc55bbae20d4bf0f356e1f>,0>::_Get   xrefwrap:321
namespace f4m_14024f870 {
// Returns the object itself.
void* std_Callable_base_Get_20(void* self) { return self; }
}   // namespace f4m_14024f870

// @f4 0x14024f870
// std::_Callable_base<<lambda_e0e0472162cfbe6e8d034c0e6eba28aa>,0>::_Get   xrefwrap:326
namespace f4m_14024f880 {
// Returns the object itself.
void* std_Callable_base_Get_21(void* self) { return self; }
}   // namespace f4m_14024f880

// @f4 0x14024f880
// std::_Callable_base<<lambda_e0e0472162cfbe6e8d034c0e6eba28aa>,0>::_Get   xrefwrap:321
namespace f4m_14024f890 {
// Returns the object itself.
void* std_Callable_base_Get_22(void* self) { return self; }
}   // namespace f4m_14024f890

// @f4 0x14024f890
// std::_Callable_base<<lambda_f84b8c60e39bd2e01c8ba533b9b1d54f>,0>::_Get   xrefwrap:326
namespace f4m_14024f8a0 {
// Returns the object itself.
void* std_Callable_base_Get_23(void* self) { return self; }
}   // namespace f4m_14024f8a0

// @f4 0x14024f8a0
// std::_Callable_base<<lambda_f84b8c60e39bd2e01c8ba533b9b1d54f>,0>::_Get   xrefwrap:321
namespace f4m_14024f8b0 {
// Returns the object itself.
void* std_Callable_base_Get_24(void* self) { return self; }
}   // namespace f4m_14024f8b0

// @f4 0x14024f920
// std::_Func_impl<std::_Callable_obj<<lambda_a3113fde1043ec947d3abfa6f74f6964>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridAdjacencyMapNode &,std::_Nil,std::_Nil,s   functional:239
namespace f4m_14024f930 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_8(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14024f930

// @f4 0x14024f930
// std::_Func_impl<std::_Callable_obj<<lambda_ad2bacf630a3b2a6c2dc56862e4d85e3>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridAdjacencyMapNode &,std::_Nil,std::_Nil,s   functional:239
namespace f4m_14024f940 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_9(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14024f940

// @f4 0x14024f940
// std::_Func_impl<std::_Callable_obj<<lambda_c29ad068b1cc55bbae20d4bf0f356e1f>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridAdjacencyMapNode &,std::_Nil,std::_Nil,s   functional:239
namespace f4m_14024f950 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_10(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14024f950

// @f4 0x14024f950
// std::_Func_impl<std::_Callable_obj<<lambda_e0e0472162cfbe6e8d034c0e6eba28aa>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridAdjacencyMapNode &,std::_Nil,std::_Nil,s   functional:239
namespace f4m_14024f960 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_11(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14024f960

// @f4 0x14024f960
// std::_Func_impl<std::_Callable_obj<<lambda_f84b8c60e39bd2e01c8ba533b9b1d54f>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridAdjacencyMapNode &,std::_Nil,std::_Nil,s   functional:239
namespace f4m_14024f970 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_12(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14024f970

// @f4 0x14024fa10
// std::_Func_impl<std::_Callable_obj<<lambda_0fbe6c20cb848d3946f7eb3dad25598a>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridConnection const &,std::_Nil,std::_Nil,s   functional:239
namespace f4m_14024fa20 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142c66948;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Move_2(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Move_2(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_142c66948;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_14024fa20

// @f4 0x14024fb80
// std::_Func_impl<std::_Callable_obj<<lambda_929d9fe29ecc0b2964e28461ef73ac26>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridConnection const &,std::_Nil,std::_Nil,s   functional:239
namespace f4m_14024fb90 {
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
	char pad20[0x8];
};
extern void* DAT_142c66988[];

Object* std_Func_impl_Move_5(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x28, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_142c66988;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	return pObject;
}
}   // namespace f4m_14024fb90

// @f4 0x14024fc00
// std::_Func_impl<std::_Callable_obj<<lambda_9656ec2329d67b8d2c13d09269547511>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridConnection const &,std::_Nil,std::_Nil,s   functional:239
namespace f4m_14024fc10 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_142c66a08;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move_6(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_142c66a08;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_14024fc10

// @f4 0x14024fc70
// std::_Func_impl<std::_Callable_obj<<lambda_99b9e662d59d0132ee41231142149a68>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridConnection const &,std::_Nil,std::_Nil,s   functional:239
namespace f4m_14024fc80 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142c66908;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Move_7(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Move_7(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_142c66908;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_14024fc80

// @f4 0x14024fd60
// std::_Func_impl<std::_Callable_obj<<lambda_ad2bacf630a3b2a6c2dc56862e4d85e3>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridAdjacencyMapNode &,std::_Nil,std::_Nil,s   functional:239
namespace f4m_14024fd70 {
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

Object* std_Func_impl_Move_9(Object* apThis, void* apWhere)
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
}   // namespace f4m_14024fd70

// @f4 0x14024fdf0
// std::_Func_impl<std::_Callable_obj<<lambda_c29ad068b1cc55bbae20d4bf0f356e1f>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridAdjacencyMapNode &,std::_Nil,std::_Nil,s   functional:239
namespace f4m_14024fe00 {
struct MemoryManager;
struct GridVisitorOperations;
struct GridVisitorContext;
struct GridAdjacencyMap;

struct GridVisitor
{
    const GridVisitorOperations* operations;
    GridVisitorContext* context;
    GridAdjacencyMap* adjacencyMap;
    std::allocator<GridVisitor> allocator;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const GridVisitorOperations DAT_142c669c8;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

GridVisitor* std_Func_impl_Move_10(const GridVisitor* source, GridVisitor* destination)
{
    if (!destination)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        destination = static_cast<GridVisitor*>(
            MemoryManager_Allocate(&DAT_1438cc980, sizeof(GridVisitor), 0, false));
        if (!destination)
            std::_Xbad_alloc();
    }

    destination->operations = &DAT_142c669c8;
    destination->context = source->context;
    destination->adjacencyMap = source->adjacencyMap;
    return destination;
}
}   // namespace f4m_14024fe00

// @f4 0x14024ff60
// std::_Func_impl<std::_Callable_obj<<lambda_054c0f92026acdc3af737f9060c8d16c>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridAdjacencyMapNode &,std::_Nil,std::_Nil,s   functional:239
namespace f4m_14024ff70 {
// src: reasoned name

extern unsigned char DAT_1436dc470[];

void* std_Func_impl_Target_type()
{
    return DAT_1436dc470;
}
}   // namespace f4m_14024ff70

// @f4 0x14024ff70
// std::_Func_impl<std::_Callable_obj<<lambda_0fbe6c20cb848d3946f7eb3dad25598a>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridConnection const &,std::_Nil,std::_Nil,s   functional:239
namespace f4m_14024ff80 {
// src: reasoned name

extern unsigned char DAT_1436dc5b0[];

void* std_Func_impl_Target_type_2()
{
    return DAT_1436dc5b0;
}
}   // namespace f4m_14024ff80

// @f4 0x14024ff80
// std::_Func_impl<std::_Callable_obj<<lambda_1e2e2f3207944ac8aaf62ff35af4ee45>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridAdjacencyMapNode &,std::_Nil,std::_Nil,s   functional:239
namespace f4m_14024ff90 {
// src: reasoned name

extern unsigned char DAT_1436dc430[];

void* std_Func_impl_Target_type_3()
{
    return DAT_1436dc430;
}
}   // namespace f4m_14024ff90

// @f4 0x14024ff90
// std::_Func_impl<std::_Callable_obj<<lambda_8ecb0e8b234fd35dc5ae505953507ccb>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridAdjacencyMapNode &,std::_Nil,std::_Nil,s   functional:239
namespace f4m_14024ffa0 {
// src: reasoned name

extern unsigned char DAT_1436dc4f0[];

void* std_Func_impl_Target_type_4()
{
    return DAT_1436dc4f0;
}
}   // namespace f4m_14024ffa0

// @f4 0x14024ffa0
// std::_Func_impl<std::_Callable_obj<<lambda_929d9fe29ecc0b2964e28461ef73ac26>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridConnection const &,std::_Nil,std::_Nil,s   functional:239
namespace f4m_14024ffb0 {
// src: reasoned name

extern unsigned char DAT_1436dc5f0[];

void* std_Func_impl_Target_type_5()
{
    return DAT_1436dc5f0;
}
}   // namespace f4m_14024ffb0

// @f4 0x14024ffb0
// std::_Func_impl<std::_Callable_obj<<lambda_9656ec2329d67b8d2c13d09269547511>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridConnection const &,std::_Nil,std::_Nil,s   functional:239
namespace f4m_14024ffc0 {
// src: reasoned name

extern unsigned char DAT_1436dc670[];

void* std_Func_impl_Target_type_6()
{
    return DAT_1436dc670;
}
}   // namespace f4m_14024ffc0

// @f4 0x14024ffc0
// std::_Func_impl<std::_Callable_obj<<lambda_99b9e662d59d0132ee41231142149a68>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridConnection const &,std::_Nil,std::_Nil,s   functional:239
namespace f4m_14024ffd0 {
// src: reasoned name

extern unsigned char DAT_1436dc570[];

void* std_Func_impl_Target_type_7()
{
    return DAT_1436dc570;
}
}   // namespace f4m_14024ffd0

// @f4 0x14024ffd0
// std::_Func_impl<std::_Callable_obj<<lambda_a3113fde1043ec947d3abfa6f74f6964>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridAdjacencyMapNode &,std::_Nil,std::_Nil,s   functional:239
namespace f4m_14024ffe0 {
// src: reasoned name

extern unsigned char DAT_1436dc530[];

void* std_Func_impl_Target_type_8()
{
    return DAT_1436dc530;
}
}   // namespace f4m_14024ffe0

// @f4 0x14024ffe0
// std::_Func_impl<std::_Callable_obj<<lambda_ad2bacf630a3b2a6c2dc56862e4d85e3>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridAdjacencyMapNode &,std::_Nil,std::_Nil,s   functional:239
namespace f4m_14024fff0 {
// src: reasoned name

extern unsigned char DAT_1436dc3f0[];

void* std_Func_impl_Target_type_9()
{
    return DAT_1436dc3f0;
}
}   // namespace f4m_14024fff0

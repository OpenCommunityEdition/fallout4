// @f4 0x14130c140
// std::function<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::function<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::SingleSimpleArgument<unsigned int>,BSTThreadScrapSTLAllocator<vo   functional:618
#include "f4_common.h"
#include "MemoryManager.h"

class ScrapHeap;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142d8f3d8[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Lambda
{
	int f0;
	void* f8;
	Lambda(const Lambda& o) : f0(o.f0), f8(o.f8) {}
};
struct FuncImpl
{
	void** vptr;
	Lambda kLambda;
	void* pAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(DAT_142d8f3d8), kLambda(a) {}
};

void* std_function_ctor(char* apThis, void* apA, void* apB, const Lambda* apLambda)
{
	*reinterpret_cast<FuncImpl**>(apThis + 0x18) = new (Heap()) FuncImpl(*apLambda, Allocator());
	return apThis;
}

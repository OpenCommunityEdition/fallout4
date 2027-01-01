// @f4 0x142780100
// std::_Func_class<BSScript::Variable *,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_alloc<<lambda_b39e63306dfe21c8d851a1aba608fa50> &,BSTThreadScrapSTLAlloc   functional:515
#include "f4_common.h"
#include "MemoryManager.h"

class ScrapHeap;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_143081688[];
struct Lambda { void* a; void* b; };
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
struct FuncImpl
{
	void** vptr;
	Lambda kLambda;
	void* pAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(DAT_143081688), kLambda(a) {}
};

void std_Func_class_Reset_alloc(char* apThis, const Lambda* apLambda)
{
	*reinterpret_cast<FuncImpl**>(apThis + 0x18) = new (Heap()) FuncImpl(*apLambda, Allocator());
}

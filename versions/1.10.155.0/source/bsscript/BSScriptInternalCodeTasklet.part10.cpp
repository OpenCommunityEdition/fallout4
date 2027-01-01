// @f4 0x14277d120
// BSTThreadScrapFunction<BSScript::Variable * __cdecl(BSScript::Variable &)>::BSTThreadScrapFunction<BSScript::Variable * __cdecl(BSScript::Variable &)><<lambda_4651b87cc57a2dfcf69d0bfe8de014d9> >   bstscrapfunction.h:74
#include "f4_common.h"
#include "MemoryManager.h"

#include "f4_common.h"

class ScrapHeap;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_143081548[];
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
	FuncImpl(const Lambda& a, const Allocator&) : vptr(DAT_143081548), kLambda(a) {}
};

inline void Reset(char* apThis, Lambda aLambda)
{
	*reinterpret_cast<FuncImpl**>(apThis + 0x18) = new (Heap()) FuncImpl(aLambda, Allocator());
}

void* BSTThreadScrapFunction_ctor(char* apThis, const Lambda* apLambda)
{
	Reset(apThis, *apLambda);
	return apThis;
}

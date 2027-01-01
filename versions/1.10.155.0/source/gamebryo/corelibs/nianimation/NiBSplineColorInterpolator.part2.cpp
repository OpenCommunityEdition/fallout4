#include "f4_common.h"
#include "NiObject.h"
#include <new>
#include <cfloat>

// @f4 0x141c36300
// NiBSplineColorInterpolator::CreateClone   nibsplinecolorinterpolator.cpp:142
namespace f4m_141c36310 {
// src: checked FO4 clone template; target RTTI identifies NiBSplineColorInterpolator. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};extern int DAT_1438cce00;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
struct Clone;struct Ctor_FUN_141c55eb0{virtual ~Ctor_FUN_141c55eb0();void* field8;void* field10;void* field18;void* field20;void* field28;Ctor_FUN_141c55eb0(void*,void*);void NiBSplineInterpolator_CopyMembers(Ctor_FUN_141c55eb0*,Clone*);};struct Color{float r,g,b,a;Color(float v):r(v),g(v),b(v),a(v){}Color& operator=(const Color& c){r=c.r;g=c.g;b=c.b;a=c.a;return *this;}};
struct NiBSplineColorInterpolator:Ctor_FUN_141c55eb0{Color color;unsigned handle;NiBSplineColorInterpolator():Ctor_FUN_141c55eb0(0,0),color(0.f),handle(0xffff){}virtual ~NiBSplineColorInterpolator();NiBSplineColorInterpolator* NiBSplineColorInterpolator_CreateClone(Clone&);};
NiBSplineColorInterpolator* NiBSplineColorInterpolator::NiBSplineColorInterpolator_CreateClone(Clone& clone){Tag tag(0x74);if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);void* memory=DAT_1438cc980.MemoryManager_Allocate(sizeof(NiBSplineColorInterpolator),0,false);NiBSplineColorInterpolator* result=memory?new(memory)NiBSplineColorInterpolator:0;NiBSplineInterpolator_CopyMembers(result,&clone);result->color=color;result->handle=handle;return result;}
}   // namespace f4m_141c36310

// @f4 0x141c36590
// NiBSplineColorInterpolator::CreateObject   nibsplinecolorinterpolator.cpp:158
namespace f4m_141c365a0 {
// MemoryManager singleton storage (cbuffer, initialized data) and its init fence (uiinitFence, bss).
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// The memory context of the current thread; scopes set it while they run.
extern __declspec(thread) uint32_t etMemContextS;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

// Sets the thread's memory context for the lifetime of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};

class NiBSplineData;
class NiBSplineBasisData;

class NiBSplineInterpolator : public NiObject {
protected:
    NiBSplineInterpolator(NiBSplineData* apData, NiBSplineBasisData* apBasisData);
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
};

class NiColorA {
public:
    NiColorA() : r(0.0f), g(0.0f), b(0.0f), a(0.0f) {}
    float r, g, b, a;
};

class NiBSplineColorInterpolator : public NiBSplineInterpolator {
public:
    NiBSplineColorInterpolator() : NiBSplineInterpolator(0, 0), m_kColorACPHandle(0xFFFF) {}
    virtual ~NiBSplineColorInterpolator();
    static NiObject* CreateObject();

    NiColorA m_kColorAValue;
    unsigned int m_kColorACPHandle;
    unsigned int m_kBasisHandle;
};

// src: PC_PDB_2019 0x141c365a0
NiObject* NiBSplineColorInterpolator::CreateObject() {
    ScopedMemoryContext kContext(0x74);
    void* pMem = MemoryManager::GetSingleton().Allocate(sizeof(NiBSplineColorInterpolator), 0, false);
    return pMem ? new (pMem) NiBSplineColorInterpolator : 0;
}
}   // namespace f4m_141c365a0

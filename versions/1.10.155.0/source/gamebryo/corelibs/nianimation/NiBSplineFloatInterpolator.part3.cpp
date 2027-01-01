#include "f4_common.h"
#include <new>

// @f4 0x141c38540
// NiBSplineFloatInterpolator::CreateClone   nibsplinefloatinterpolator.cpp:139
namespace f4m_141c38550 {
// src: checked FO4 clone template; target RTTI identifies NiBSplineFloatInterpolator. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};extern int DAT_1438cce00;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
struct Clone;struct Ctor_FUN_141c55eb0{virtual ~Ctor_FUN_141c55eb0();void* field8;void* field10;void* field18;void* field20;void* field28;Ctor_FUN_141c55eb0(void*,void*);void NiBSplineInterpolator_CopyMembers(Ctor_FUN_141c55eb0*,Clone*);};struct Color{float r,g,b,a;Color(float v):r(v),g(v),b(v),a(v){}Color& operator=(const Color& c){r=c.r;g=c.g;b=c.b;a=c.a;return *this;}};
struct NiBSplineFloatInterpolator:Ctor_FUN_141c55eb0{float value;unsigned handle;NiBSplineFloatInterpolator():Ctor_FUN_141c55eb0(0,0),value(0.f),handle(0xffff){}virtual ~NiBSplineFloatInterpolator();NiBSplineFloatInterpolator* NiBSplineFloatInterpolator_CreateClone(Clone&);};
NiBSplineFloatInterpolator* NiBSplineFloatInterpolator::NiBSplineFloatInterpolator_CreateClone(Clone& clone){Tag tag(0x74);if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);void* memory=DAT_1438cc980.MemoryManager_Allocate(sizeof(NiBSplineFloatInterpolator),0,false);NiBSplineFloatInterpolator* result=memory?new(memory)NiBSplineFloatInterpolator:0;NiBSplineInterpolator_CopyMembers(result,&clone);result->value=value;result->handle=handle;return result;}
}   // namespace f4m_141c38550

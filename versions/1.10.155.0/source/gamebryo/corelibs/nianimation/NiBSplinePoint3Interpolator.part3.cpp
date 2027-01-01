#include "f4_common.h"
#include <new>

// @f4 0x141c38bb0
// NiBSplinePoint3Interpolator::CreateClone   nibsplinepoint3interpolator.cpp:142
namespace f4m_141c38bc0 {
// src: checked FO4 clone template; target RTTI identifies NiBSplinePoint3Interpolator. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};extern int DAT_1438cce00;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
struct Clone;struct Ctor_FUN_141c55eb0{virtual ~Ctor_FUN_141c55eb0();void* field8;void* field10;void* field18;void* field20;void* field28;Ctor_FUN_141c55eb0(void*,void*);void NiBSplineInterpolator_CopyMembers(Ctor_FUN_141c55eb0*,Clone*);};struct Color{float r,g,b;Color(float v):r(v),g(v),b(v){}Color& operator=(const Color& c){r=c.r;g=c.g;b=c.b;return *this;}};
struct NiBSplinePoint3Interpolator:Ctor_FUN_141c55eb0{Color color;unsigned handle;NiBSplinePoint3Interpolator():Ctor_FUN_141c55eb0(0,0),color(0.f),handle(0xffff){}virtual ~NiBSplinePoint3Interpolator();NiBSplinePoint3Interpolator* NiBSplinePoint3Interpolator_CreateClone(Clone&);};
NiBSplinePoint3Interpolator* NiBSplinePoint3Interpolator::NiBSplinePoint3Interpolator_CreateClone(Clone& clone){Tag tag(0x74);if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);void* memory=DAT_1438cc980.MemoryManager_Allocate(sizeof(NiBSplinePoint3Interpolator),0,false);NiBSplinePoint3Interpolator* result=memory?new(memory)NiBSplinePoint3Interpolator:0;NiBSplineInterpolator_CopyMembers(result,&clone);result->color=color;result->handle=handle;return result;}
}   // namespace f4m_141c38bc0

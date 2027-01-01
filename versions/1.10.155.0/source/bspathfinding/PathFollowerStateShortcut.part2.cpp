#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "hkcdRay.h"

// @f4 0x1425693e0
// PathFollowerStateShortcut::~PathFollowerStateShortcut   pathfollowerstateshortcut.cpp:52
namespace f4m_1425693f0 {
struct Ref {
 virtual void Delete(unsigned); virtual void slot1(); virtual void slot2(); virtual void Release();
 union { long refs; struct { unsigned short count, flags; }; };
 void Add(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old+1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);}}
 void Drop() { if(flags) { long old,next; do { old=refs; next=(old&0xffff0000)|((old-1)&0xffff); } while(_InterlockedCompareExchange(&refs,next,old)!=old); if((unsigned short)next==0) Release(); } }
};

extern __declspec(thread) int etMemContextS;
struct Context { int previous;Context(int value):previous(etMemContextS){etMemContextS=value;}~Context(){etMemContextS=previous;} };

extern void* DAT_143036960[];
struct Object {void** vtable;void* unknown;Ref* ref;void IPathFollowerState_dtor();void PathFollowerStateShortcut_dtor();};
void Object::PathFollowerStateShortcut_dtor(){vtable=DAT_143036960;{Context context(0x32);if(ref)ref->Drop();ref=0;}if(ref)ref->Drop();ref=0;IPathFollowerState_dtor();}
}   // namespace f4m_1425693f0


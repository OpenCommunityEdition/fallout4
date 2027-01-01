#include "f4_common.h"
#include <new>

// @f4 0x141ba83b0
// NiPointLight::CreateClone   nipointlight.cpp:34
namespace f4m_141ba83c0 {
// src: checked FO4 clone template; target RTTI identifies NiPointLight. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};extern int DAT_1438cce00;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
struct Clone;struct __declspec(align(16)) Ctor_FUN_141bb5ae0{virtual ~Ctor_FUN_141bb5ae0();void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;void* field130;void* field138;void* field140;void* field148;void* field150;void* field158;void* field160;void* field168;Ctor_FUN_141bb5ae0();void NiLight_CopyMembers(Ctor_FUN_141bb5ae0*,Clone*);};struct Point{float x,y,z;Point& operator=(const Point& p){x=p.x;y=p.y;z=p.z;return *this;}Point(){}Point(float a,float b,float c):x(a),y(b),z(c){}};
struct NiPointLight:Ctor_FUN_141bb5ae0{Point direction,other;NiPointLight(){direction.x=0;direction.y=1;direction.z=2;}virtual ~NiPointLight();NiPointLight* NiPointLight_CreateClone(Clone&);};
NiPointLight* NiPointLight::NiPointLight_CreateClone(Clone& clone){Tag tag(0x3b);if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);void* memory=DAT_1438cc980.MemoryManager_Allocate(sizeof(NiPointLight),16,true);NiPointLight* result=memory?new(memory)NiPointLight:0;NiLight_CopyMembers(result,&clone);result->direction=direction;return result;}
}   // namespace f4m_141ba83c0

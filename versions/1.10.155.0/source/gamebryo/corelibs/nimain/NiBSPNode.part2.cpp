#include "f4_common.h"
#include "NiPoint3.h"
#include <cmath>
#include <math.h>

// @f4 0x141bd0950
// NiBSPNode::OnVisible   nibspnode.cpp:52
namespace f4m_141bd0960 {
struct Vector{float x,y,z;};struct Plane{Vector normal;float distance;int Classify(const Vector& v)const{float d=normal.x*v.x+normal.y*v.y+normal.z*v.z-distance;int side;if(d<0)side=2;else side=d>0;return side;}};
struct Data{void* p0;void* p8;void* p10;void* p18;void* p20;void* p28;void* p30;void* p38;void* p40;void* p48;void* p50;void* p58;void* p60;void* p68;Vector second;unsigned field7c;void* p80;void* p88;void* p90;void* p98;Vector first;};struct Input{void* p0;void* p8;void* p10;Data* data;};struct Child{void NiAVObject_Cull(Input&);};struct Pair{Child* first;Child* second;};struct Object{void* p0;void* p8;void* p10;void* p18;void* p20;void* p28;void* p30;void* p38;void* p40;void* p48;void* p50;void* p58;void* p60;void* p68;void* p70;void* p78;void* p80;void* p88;void* p90;void* p98;void* pa0;void* pa8;void* pb0;void* pb8;void* pc0;void* pc8;void* pd0;void* pd8;void* pe0;void* pe8;void* pf0;void* pf8;void* p100;void* p108;void* p110;void* p118;void* p120;Pair* children;void* p130;void* p138;void* p140;void* p148;Plane plane;void NiBSPNode_OnVisible(Input&);};void Object::NiBSPNode_OnVisible(Input& input){Data* data=input.data;int r=plane.Classify(data->first);if(r==0){Vector v;v.x=data->second.x;v.y=data->second.y;v.z=data->second.z;r=plane.Classify(v);}Pair* p=children;Child* a=p->first;Child* b=p->second;if(r==2){if(b)b->NiAVObject_Cull(input);if(a)a->NiAVObject_Cull(input);}else{if(a)a->NiAVObject_Cull(input);if(b)b->NiAVObject_Cull(input);}}
}   // namespace f4m_141bd0960

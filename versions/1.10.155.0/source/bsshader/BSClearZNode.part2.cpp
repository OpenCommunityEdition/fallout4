#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"

// @f4 0x14289a470
// BSClearZNode::CreateClone   bsclearznode.cpp:48
namespace f4m_14289a480 {
extern int DAT_1438cce00;struct Allocator{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Allocator DAT_1438cc980;
extern void* DAT_14309a698[];struct Clone;struct Node{void* vtable;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;void* field130;void* field138;bool flag140,flag141;unsigned short field142;float value144,value148;void NiNode_ctor(unsigned);void NiNode_CopyMembers(Node*,Clone*);Node* BSClearZNode_CreateClone(Clone&);};
Node* Node::BSClearZNode_CreateClone(Clone& clone){if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);Node* result=(Node*)DAT_1438cc980.MemoryManager_Allocate(0x150,16,true);if(result){result->NiNode_ctor(0);result->vtable=DAT_14309a698;result->flag140=false;result->flag141=false;result->value148=100.0f;result->value144=283840.0f;}else result=0;NiNode_CopyMembers(result,&clone);return result;}
}   // namespace f4m_14289a480

// @f4 0x142b4f4d0
// `dynamic initializer for 'BSClearZNode::ms_RTTI''   bsclearznode.cpp:18
namespace f4m_142b4f4e0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSClearZNode_ms_RTTI;
extern TypeInfo NiNode_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSClearZNode type by name.  src: STRING "BSClearZNode"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSClearZNode_ms_RTTI, "BSClearZNode", &NiNode_ms_RTTI);
}
}   // namespace f4m_142b4f4e0

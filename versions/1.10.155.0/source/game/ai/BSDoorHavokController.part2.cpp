#include "f4_common.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x140e909d0
// BSDoorHavokController::CreateClone   bsdoorhavokcontroller.cpp:161
namespace f4m_140e909e0 {
extern MemoryManager DAT_1438cc980;extern int DAT_1438cce00;void MemoryManager_UpdateInitState(MemoryManager*,int*);
struct Clone;
struct UnknownBase_FUN_141ba68d0 {virtual void slot0();void* field8;unsigned short flags,field12;unsigned int field14;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
UnknownBase_FUN_141ba68d0();};
// src: original RTTI BSDoorHavokController.
struct BSDoorHavokController:UnknownBase_FUN_141ba68d0 {unsigned char field48;BSDoorHavokController():field48(0){}void NiTimeController_CopyMembers(BSDoorHavokController*,Clone*);BSDoorHavokController* BSDoorHavokController_CreateClone(Clone*);};
BSDoorHavokController* BSDoorHavokController::BSDoorHavokController_CreateClone(Clone* clone){if(DAT_1438cce00!=2)MemoryManager_UpdateInitState(&DAT_1438cc980,&DAT_1438cce00);void* storage=DAT_1438cc980.Allocate(sizeof(BSDoorHavokController),0,false);BSDoorHavokController* result=storage?new(storage)BSDoorHavokController:0;NiTimeController_CopyMembers(result,clone);result->flags&=(unsigned short)~8;return result;}
}   // namespace f4m_140e909e0

#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x141cc7260
// BSMultiBoundSphere::CreateClone   bsmultiboundsphere.cpp:46
namespace f4m_141cc7270 {
extern MemoryManager DAT_1438cc980;extern int DAT_1438cce00;void MemoryManager_UpdateInitState(MemoryManager*,int*);
struct Clone;struct Vector {float x,y,z;};
struct __declspec(novtable) Base_FUN_141cc2c50 {
virtual void slot0();
virtual void slot1();
virtual void slot2();
virtual void slot3();
virtual void slot4();
virtual void slot5();
virtual void slot6();
virtual void slot7();
virtual void slot8();
virtual void slot9();
virtual void slot10();
virtual void slot11();
virtual void slot12();
virtual void slot13();
virtual void slot14();
virtual void slot15();
virtual void slot16();
virtual void slot17();
virtual void slot18();
virtual void slot19();
virtual void slot20();
virtual void slot21();
virtual void slot22();
virtual void slot23();
virtual void slot24();
virtual void slot25();
virtual void slot26();
virtual void slot27();
virtual void slot28();
virtual void slot29();
virtual void slot30();
virtual void slot31();
virtual void slot32();
virtual void slot33();
virtual void slot34();
virtual void slot35();
virtual void slot36();
virtual void slot37();
virtual void slot38();
virtual void slot39();
virtual void slot40();
virtual void slot41();
virtual void slot42();
virtual void slot43();
virtual void slot44();
virtual void slot45();
virtual void slot46();
virtual void slot47();
virtual void SetCenter(const Vector*);void* field8;void* field10;Base_FUN_141cc2c50();};
// src: RTTI BSMultiBoundSphere in original vtable installation.
struct BSMultiBoundSphere:Base_FUN_141cc2c50 {Vector center;unsigned radius;BSMultiBoundSphere(){};void BSMultiBoundShape_CopyMembers(BSMultiBoundSphere*,Clone*);BSMultiBoundSphere* BSMultiBoundSphere_CreateClone(Clone*);};
BSMultiBoundSphere* BSMultiBoundSphere::BSMultiBoundSphere_CreateClone(Clone* clone){if(DAT_1438cce00!=2)MemoryManager_UpdateInitState(&DAT_1438cc980,&DAT_1438cce00);void* storage=DAT_1438cc980.Allocate(sizeof(BSMultiBoundSphere),0,false);BSMultiBoundSphere* result=storage?new(storage)BSMultiBoundSphere:0;BSMultiBoundShape_CopyMembers(result,clone);result->SetCenter(&center);result->radius=radius;return result;}
}   // namespace f4m_141cc7270

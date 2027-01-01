#include "f4_common.h"
#include "TESForm.h"
#include <stddef.h>

// @f4 0x140722bf0
// TESDialoguePackageData::LoadGame   packagedatadialogue.cpp:265
namespace f4m_140722c00 {
struct Buffer{void BGSLoadGameBuffer_LoadDataEndian(void*,unsigned,unsigned);void BGSLoadGameBuffer_LoadFormID(unsigned*);};
class TESTopic:public TESForm{};TESForm* TESForm_GetFormByNumericID(unsigned);
extern int DAT_1438cce00;struct Allocator{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Allocator DAT_1438cc980;
struct Part_FUN_1407264f0{char data[32];Part_FUN_1407264f0();void PackageLocation_LoadGame(Buffer*);static void* operator new(size_t n){if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);return DAT_1438cc980.MemoryManager_Allocate(n,0,false);}};
struct Object{void* p0;unsigned f8,fc;TESTopic* topic;Part_FUN_1407264f0* part;unsigned char f20,f21,f22,f23;unsigned f24;unsigned char f28;unsigned f2c;void TESDialoguePackageData_LoadGame(Buffer*);};
void Object::TESDialoguePackageData_LoadGame(Buffer* b){b->BGSLoadGameBuffer_LoadDataEndian(&f8,4,4);b->BGSLoadGameBuffer_LoadDataEndian(&f20,1,1);b->BGSLoadGameBuffer_LoadDataEndian(&f21,1,1);b->BGSLoadGameBuffer_LoadDataEndian(&f22,1,1);b->BGSLoadGameBuffer_LoadDataEndian(&f24,4,4);b->BGSLoadGameBuffer_LoadDataEndian(&f28,1,1);b->BGSLoadGameBuffer_LoadDataEndian(&f2c,4,4);unsigned id=0;b->BGSLoadGameBuffer_LoadFormID(&id);topic=dynamic_cast<TESTopic*>(TESForm_GetFormByNumericID(id));bool present=false;b->BGSLoadGameBuffer_LoadDataEndian(&present,1,1);if(present){part=new Part_FUN_1407264f0;part->PackageLocation_LoadGame(b);}}
}   // namespace f4m_140722c00

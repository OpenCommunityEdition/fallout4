#include "f4_common.h"
#include <string.h>
#include "Setting.h"

// @f4 0x1402e0a90
// BGSTransform::Load   bgstransform.cpp:38
namespace f4m_1402e0aa0 {
// src: PC_PDB_2019 0x1402e0aa0
class TESFile{public:void*f0;void*f8;void*f10;void*f18;void*f20;void*f28;void*f30;void*f38;void*f40;void*f48;void*f50;void*f58;void*f60;void*f68;void*f70;void*f78;void*f80;void*f88;void*f90;void*f98;void*fa0;void*fa8;void*fb0;void*fb8;void*fc0;void*fc8;void*fd0;void*fd8;void*fe0;void*fe8;void*ff0;void*ff8;void*f100;void*f108;void*f110;void*f118;void*f120;void*f128;void*f130;void*f138;void*f140;void*f148;void*f150;void*f158;void*f160;void*f168;void*f170;void*f178;void*f180;void*f188;void*f190;void*f198;void*f1a0;void*f1a8;void*f1b0;void*f1b8;void*f1c0;void*f1c8;void*f1d0;void*f1d8;void*f1e0;void*f1e8;void*f1f0;void*f1f8;void*f200;void*f208;void*f210;void*f218;void*f220;void*f228;void*f230;void*f238;void*f240;void*f248;void*f250;void*f258;void*f260;void*f268;void*f270;void*f278;void*f280;void*f288;void*f290;void*f298;void*f2a0;void*f2a8;void*f2b0;unsigned m_actualChunkSize;};
unsigned char TESFile_GetTESForm(TESFile*);int TESFile_GetTESChunk(TESFile*);bool TESFile_NextChunk(TESFile*);bool TESFile_GetChunkData(TESFile*,void*,unsigned);
class TESForm{public:virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void slot4();virtual void slot5();virtual void slot6();virtual void slot7();virtual void slot8();virtual void slot9();virtual void slot10();virtual void slot11();virtual void slot12();virtual void slot13();virtual void slot14();virtual void slot15();virtual void slot16();virtual void slot17();virtual void slot18();virtual void slot19();virtual void slot20();virtual void slot21();virtual void slot22();virtual void slot23();virtual void slot24();virtual void slot25();virtual void slot26();virtual void slot27();virtual void slot28();virtual void slot29();virtual void slot30();virtual void slot31();virtual void slot32();virtual void slot33();virtual void slot34();virtual void slot35();virtual void slot36();virtual void slot37();virtual void slot38();virtual void slot39();virtual void slot40();virtual void slot41();virtual void slot42();virtual void ReadBounds(TESFile*);virtual void slot44();virtual void ReadPattern(TESFile*);virtual void slot46();virtual void slot47();virtual void slot48();virtual void slot49();virtual void slot50();virtual void slot51();virtual void slot52();virtual void slot53();virtual void slot54();virtual void slot55();virtual void slot56();virtual void slot57();virtual void slot58();virtual void SetEditorID(const char*);virtual void slot60();virtual void slot61();virtual void slot62();virtual void slot63();virtual void slot64();virtual void slot65();virtual void slot66();virtual void slot67();virtual void*GetObjectTemplate();void*f8;void*f10;void*f18;};
void TESForm_LoadForm(TESForm*,TESFile*);void TESForm_SetInitialized(TESForm*,bool);void TESForm_LoadVMData(TESForm*,TESFile*);void TESForm_LoadSoundTagComponent(TESForm*,TESFile*);void Template_Items_Load(void*,TESFile*);
extern __declspec(thread) int etMemContextS;class AllocationContext{public:int previous;AllocationContext():previous(etMemContextS){etMemContextS=98;}~AllocationContext(){etMemContextS=previous;}};
class MemoryManager{public:class AutoScrapBuffer{public:void*data;AutoScrapBuffer(size_t,size_t);~AutoScrapBuffer();};};
class BGSTransform:public TESForm{public:struct TransformData{float translation[3],rotation[3],scale[3];}Data;virtual bool Load(TESFile*);};
bool BGSTransform::Load(TESFile*apFile){if(TESFile_GetTESForm(apFile)!=7)return false;TESForm_LoadForm(this,apFile);TESForm_SetInitialized(this,false);int chunk=TESFile_GetTESChunk(apFile);while(chunk){switch(chunk){
case 0x44494445:{AllocationContext context;MemoryManager::AutoScrapBuffer buffer(apFile->m_actualChunkSize,8);char*name=(char*)buffer.data;TESFile_GetChunkData(apFile,name,apFile->m_actualChunkSize);SetEditorID(name);break;}
case 0x44414d56:TESForm_LoadVMData(this,apFile);break;
case 0x444e424f:ReadBounds(apFile);break;
case 0x41544144:TESFile_GetChunkData(apFile,&Data,0x24);break;
case 0x4e525450:ReadPattern(apFile);break;
case 0x4554424f:case 0x4c4d424f:case 0x544c424f:{void*objectTemplate=GetObjectTemplate();if(objectTemplate)Template_Items_Load(objectTemplate,apFile);break;}
case 0x50435453:TESForm_LoadSoundTagComponent(this,apFile);break;
}if(!TESFile_NextChunk(apFile))break;chunk=TESFile_GetTESChunk(apFile);}return true;}
}   // namespace f4m_1402e0aa0

// @f4 0x142b62700
// `anonymous namespace'::`dynamic atexit destructor for 'sTransformFactory''
namespace f4m_142b62710 {
// Destroys the global ConcreteFormFactory<BGSTransform, 7>: clears the factory slot of form type 7 (0x7), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b62710 {
public:
    virtual ~FormFactoryBase_142b62710() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSTransform;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b62710 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for BGSTransform (form type 7).
extern ConcreteFormFactory<BGSTransform, 7> sTransformFactory_f;

// Destroys the global factory at shutdown.
void destroy_sTransformFactory()
{
    sTransformFactory_f.ConcreteFormFactory<BGSTransform, 7>::~ConcreteFormFactory();
}
}   // namespace f4m_142b62710

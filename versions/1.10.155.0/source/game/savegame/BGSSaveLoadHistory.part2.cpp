#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include "Setting.h"

// @f4 0x140ce9d50
// BGSSaveLoadHistory::Save   bgssaveloadhistory.cpp:67
namespace f4m_140ce9d60 {
class BGSSaveLoadFile;
class BGSSaveLoadBuffer {public:char*pBuffer;};
class BGSSaveGameBuffer {
public:BGSSaveGameBuffer();virtual ~BGSSaveGameBuffer();
 BGSSaveLoadBuffer Buffer;unsigned iBufferSize,iBufferPosition;
 void SaveString(const char*,unsigned);void Save(BGSSaveLoadFile*);
 void SaveDataEndian(const void*,unsigned,unsigned,unsigned);
 void SaveData(const int*data,unsigned bytes,unsigned metadata){
  if(bytes==sizeof(int)){
   int value=*data;
   unsigned end=iBufferPosition+bytes;
   if(end>iBufferSize)ExpandBuffer(end);
   *reinterpret_cast<int*>(Buffer.pBuffer+iBufferPosition)=value;
   iBufferPosition=end;
  }else SaveDataEndian(data,bytes,sizeof(int),metadata);
 }protected:void ExpandBuffer(unsigned);
};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {public:const T&operator[](unsigned i)const{return static_cast<const T*>(this->data)[i];}};
class BGSSaveLoadHistory {BSTArray<char*> Notes;public:void Save(BGSSaveLoadFile*);};
// src: PC_PDB_2019 0x140ce9d60
void BGSSaveLoadHistory::Save(BGSSaveLoadFile*apFile){
 BGSSaveGameBuffer saveBuffer;
 int icount=Notes.size;
 saveBuffer.SaveData(&icount,sizeof(icount),0);
 for(unsigned i=0;i<static_cast<unsigned>(icount);++i)saveBuffer.SaveString(Notes[i],0);
 saveBuffer.Save(apFile);
}


}   // namespace f4m_140ce9d60

// @f4 0x142a9cc30
// `dynamic initializer for 'bUseSaveGameHistory''   bgssaveloadhistory.cpp:17
namespace f4m_142a9cc40 {
// src: PC_PDB_2019 0x142a9cc40: bUseSaveGameHistory. One definition, two functions: its dynamic initializer 0x142a9cc40 and its atexit
// destructor 0x142bd82e0.
SettingT<INISettingCollection> bUseSaveGameHistory("bUseSaveGameHistory:SaveGame", false);
}   // namespace f4m_142a9cc40

// @f4 0x142bd82d0
// `dynamic atexit destructor for 'bUseSaveGameHistory''
namespace f4m_142bd82e0 {
// src: PC_PDB_2019 0x142a9cc40: bUseSaveGameHistory. One definition, two functions: its dynamic initializer 0x142a9cc40 and its atexit
// destructor 0x142bd82e0.
SettingT<INISettingCollection> bUseSaveGameHistory("bUseSaveGameHistory:SaveGame", false);
}   // namespace f4m_142bd82e0

#include "f4_common.h"
#include <new>
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>
#include "NiRefObject.h"
#include <stdint.h>
#include <cstdint>
#include <stddef.h>
#include "NiObject.h"

// @f4 0x141bd8fa0
// NiAdditionalGeometryData::SaveBinary   niadditionalgeometrydata.cpp:975
namespace f4m_141bd8fb0 {
// src: PC_PDB_2019 0x141bd8fb0
class Writer{public:virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void slot4();virtual void slot5();virtual size_t Write(const void*,unsigned);size_t written;};
class NiStream{public:void*f0;void*f8;void*f10;void*f18;void*f20;void*f28;void*f30;void*f38;void*f40;void*f48;void*f50;void*f58;void*f60;void*f68;void*f70;void*f78;void*f80;void*f88;void*f90;void*f98;void*fa0;void*fa8;void*fb0;void*fb8;void*fc0;void*fc8;void*fd0;void*fd8;void*fe0;void*fe8;void*ff0;void*ff8;void*f100;void*f108;void*f110;void*f118;void*f120;void*f128;void*f130;void*f138;void*f140;void*f148;void*f150;void*f158;void*f160;void*f168;void*f170;void*f178;void*f180;void*f188;void*f190;void*f198;void*f1a0;void*f1a8;void*f1b0;void*f1b8;void*f1c0;void*f1c8;void*f1d0;void*f1d8;void*f1e0;void*f1e8;void*f1f0;void*f1f8;void*f200;void*f208;void*f210;void*f218;void*f220;void*f228;void*f230;void*f238;void*f240;void*f248;void*f250;void*f258;void*f260;void*f268;void*f270;void*f278;void*f280;void*f288;void*f290;void*f298;void*f2a0;void*f2a8;void*f2b0;void*f2b8;void*f2c0;void*f2c8;void*f2d0;void*f2d8;void*f2e0;void*f2e8;void*f2f0;void*f2f8;void*f300;void*f308;void*f310;void*f318;void*f320;void*f328;void*f330;void*f338;void*f340;void*f348;void*f350;void*f358;void*f360;void*f368;void*f370;void*f378;void*f380;void*f388;void*f390;void*f398; Writer*writer;};
inline void WriteBytes(NiStream&stream,const void*data,unsigned n){Writer*writer=stream.writer;writer->written+=writer->Write(data,n);}
class NiObject{public:virtual void SaveBinary(NiStream&);void*f8;};
class NiAdditionalGeometryData:public NiObject{public:class NiAGDDataStream{public:unsigned field0,field4,field8;void SaveBinary(NiStream&);};class NiAGDDataBlock{public:unsigned field0,field4;void*data;void*field10;void SaveBinary(NiStream&,NiAGDDataStream*,unsigned,unsigned short);};unsigned m_uiRevID;unsigned short m_usVertexCount;unsigned char m_uiDataStreamCount;bool bIsBSPackedAGD;NiAGDDataStream*m_pkDataStreamEntries;NiAGDDataBlock DataBlock;virtual void SaveBinary(NiStream&);};
void NiAdditionalGeometryData::SaveBinary(NiStream&kStream){NiObject::SaveBinary(kStream);WriteBytes(kStream,&m_usVertexCount,2);unsigned count=m_uiDataStreamCount;WriteBytes(kStream,&count,4);for(unsigned i=0;i<m_uiDataStreamCount;++i)m_pkDataStreamEntries[i].SaveBinary(kStream);count=1;WriteBytes(kStream,&count,4);bool present=DataBlock.data!=0;WriteBytes(kStream,&present,1);if(present)DataBlock.SaveBinary(kStream,m_pkDataStreamEntries,m_uiDataStreamCount,m_usVertexCount);}
}   // namespace f4m_141bd8fb0

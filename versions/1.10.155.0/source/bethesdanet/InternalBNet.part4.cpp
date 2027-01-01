#include "f4_common.h"
#include <stdint.h>

// @f4 0x1425f9fe0
// ??_G?$Composite@UThreadSafe@ta@bnet@@@bnet@@UEAAPEAXI@Z
namespace f4m_1425f9ff0 {
extern void detail_Composite_dtor(void*);
extern void ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor(void*);
extern void eh_vector_destructor_iterator(void*,unsigned __int64,int,void(*)(void*));
extern void FreeDefaultAlignedAllocation(void*);
namespace bnet {
class Job; template<class T> class UniquePtr;
template<class T> class IProducerConsumerQueue { public: virtual ~IProducerConsumerQueue(){} unsigned __int64 field08; };
}
struct __declspec(novtable) CompositeStorage {  unsigned __int64 field08; unsigned __int64 field10; unsigned __int64 field18; unsigned __int64 field20; unsigned __int64 field28; unsigned __int64 field30; unsigned __int64 field38; unsigned __int64 field40; unsigned __int64 field48; unsigned __int64 field50; unsigned __int64 field58; unsigned __int64 field60; unsigned __int64 field68; unsigned __int64 field70; unsigned __int64 field78; unsigned __int64 field80; unsigned __int64 field88; unsigned __int64 field90; unsigned __int64 field98; unsigned __int64 fielda0; unsigned __int64 fielda8; unsigned __int64 fieldb0; unsigned __int64 fieldb8; unsigned __int64 fieldc0; unsigned __int64 fieldc8; unsigned __int64 fieldd0; unsigned __int64 fieldd8; unsigned __int64 fielde0; virtual ~CompositeStorage(){detail_Composite_dtor(this);} };
struct QueueEntry { unsigned __int64 field00,field08,field10,field18,field20,field28,field30,field38; };
struct Queue { bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job> > interface; QueueEntry entries[2]; ~Queue(){eh_vector_destructor_iterator(entries,sizeof(QueueEntry),2,ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor);} };
struct Record { CompositeStorage composite; Queue queue; };
void* FUN_1425fa060(Record* object,unsigned int flags) {
 object->~Record(); if(flags&1) FreeDefaultAlignedAllocation(object); return object;
}
}   // namespace f4m_1425f9ff0

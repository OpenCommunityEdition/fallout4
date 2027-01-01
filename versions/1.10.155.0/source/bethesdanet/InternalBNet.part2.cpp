#include "f4_common.h"
#include <new>
#include <type_traits>
#include <algorithm>
#include <cstring>
#include <intrin.h>

// @f4 0x1425fa060
// ??_G?$Parallel@UThreadSafe@ta@bnet@@UNoErrorPropagation@23@@bnet@@UEAAPEAXI@Z
namespace f4m_1425fa070 {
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
}   // namespace f4m_1425fa070

// @f4 0x1425fa110
// ??_GJobProcessorCollection@bnet@@UEAAPEAXI@Z
namespace f4m_1425fa120 {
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
void* FUN_1425fa110(Record* object,unsigned int flags) {
 object->~Record(); if(flags&1) FreeDefaultAlignedAllocation(object); return object;
}
}   // namespace f4m_1425fa120

// @f4 0x1425fa190
// ??_GUserProcessorCollection@bnet@@UEAAPEAXI@Z
namespace f4m_1425fa1a0 {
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
void* FUN_1425fa190(Record* object,unsigned int flags) {
 object->~Record(); if(flags&1) FreeDefaultAlignedAllocation(object); return object;
}
}   // namespace f4m_1425fa1a0

// @f4 0x1425fa210
// ??_GUserQueue@bnet@@UEAAPEAXI@Z
namespace f4m_1425fa220 {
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
void* FUN_1425fa210(Record* object,unsigned int flags) {
 object->~Record(); if(flags&1) FreeDefaultAlignedAllocation(object); return object;
}
}   // namespace f4m_1425fa220

// @f4 0x1425fa5d0
// ?Append@?$FixedString@D$0CF@$0A@$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@AEAAXPEBD_K@Z
namespace f4m_1425fa5e0 {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern char DAT_1430383c0[];
extern void bnet_Logger_Log(int32_t level, const char* tag, const char* msg);

struct FixedString_1425fa5e0 {
    uint64_t m_header;
    size_t m_length;
    char m_buf[0x25];

    // src: reasoned name (append character range to fixed-capacity string buffer)
    void Append(const char* src, size_t count);
};

void FixedString_1425fa5e0::Append(const char* src, size_t count) {
    if (src) {
        if (count == 0) {
            return;
        }
        if (m_length + count > static_cast<size_t>(0x24)) {
            if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
                bnet_Logger_Log(4, DAT_1430383c0, "Source is bigger than available space on buffer");
            }
        }
        size_t copyLen = std::min(static_cast<size_t>(0x24) - m_length, count);
        memcpy(m_buf + m_length, src, copyLen);
        m_length += copyLen;
        m_buf[m_length] = '\0';
    } else if (count != 0) {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
    }
}
}   // namespace f4m_1425fa5e0

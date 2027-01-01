#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include <stdarg.h>
#include <stdint.h>

// @f4 0x1421c2ad0
// Scaleform::GFx::AS3::ClassTraits::fl_net::FileFilter::FileFilter   as3_obj_net_filefilter.cpp:61
namespace f4m_1421c2ae0 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void fl_Object_ctor(ConstructedObject* object);

extern const char DAT_142ec72e0;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* fl_net_FileFilter_ctor(ConstructedObject* object)
{
    fl_Object_ctor(object);
    object->vtable = &DAT_142ec72e0;
    return object;
}
}   // namespace f4m_1421c2ae0

// @f4 0x1421c2b00
// Scaleform::GFx::AS3::ClassTraits::fl_net::FileReference::FileReference   as3_obj_net_filereference.cpp:80
namespace f4m_1421c2b10 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec7340[];
void fl_events_EventDispatcher_ctor(void*);

void* fl_net_FileReference_ctor(Object* apArg1)
{
    fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = DAT_142ec7340;
    return apArg1;
}
}   // namespace f4m_1421c2b10

// @f4 0x1421c2b30
// Scaleform::GFx::AS3::ClassTraits::fl_net::FileReferenceList::FileReferenceList   as3_obj_net_filereferencelist.cpp:54
namespace f4m_1421c2b40 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec7520[];
void fl_events_EventDispatcher_ctor(void*);

void* fl_net_FileReferenceList_ctor(Object* apArg1)
{
    fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = DAT_142ec7520;
    return apArg1;
}
}   // namespace f4m_1421c2b40

// @f4 0x1421c2b60
// Scaleform::GFx::AS3::ClassTraits::fl_net::IDynamicPropertyOutput::IDynamicPropertyOutput   as3_obj_net_idynamicpropertyoutput.cpp:51
namespace f4m_1421c2b70 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec7580[];
void fl_Object_ctor(void*);

void* fl_net_IDynamicPropertyOutput_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ec7580;
    return apArg1;
}
}   // namespace f4m_1421c2b70

// @f4 0x1421c2b90
// Scaleform::GFx::AS3::ClassTraits::fl_net::IDynamicPropertyWriter::IDynamicPropertyWriter   as3_obj_net_idynamicpropertywriter.cpp:52
namespace f4m_1421c2ba0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec75e0[];
void fl_Object_ctor(void*);

void* fl_net_IDynamicPropertyWriter_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ec75e0;
    return apArg1;
}
}   // namespace f4m_1421c2ba0

// @f4 0x1421c2bd0
// Scaleform::GFx::AS3::ClassTraits::fl_net::LocalConnection::LocalConnection   as3_obj_net_localconnection.cpp:65
namespace f4m_1421c2be0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec7640[];
void fl_events_EventDispatcher_ctor(void*);

void* fl_net_LocalConnection_ctor(Object* apArg1)
{
    fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = DAT_142ec7640;
    return apArg1;
}
}   // namespace f4m_1421c2be0

// @f4 0x1421c2c00
// Scaleform::GFx::AS3::ClassTraits::fl_net::NetConnection::NetConnection   as3_obj_net_netconnection.cpp:266
namespace f4m_1421c2c10 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec77c0[];
void fl_events_EventDispatcher_ctor(void*);

void* fl_net_NetConnection_ctor(Object* apArg1)
{
    fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = DAT_142ec77c0;
    return apArg1;
}
}   // namespace f4m_1421c2c10

// @f4 0x1421c2c30
// Scaleform::GFx::AS3::InstanceTraits::fl_net::NetConnection::NetConnection   as3_obj_net_netconnection.cpp:244
namespace f4m_1421c2c40 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec7740[];
void fl_events_EventDispatcher_ctor_2(void*);

void* fl_net_NetConnection_ctor_2(Object* apArg1)
{
    fl_events_EventDispatcher_ctor_2(apArg1);
    apArg1->m0 = DAT_142ec7740;
    return apArg1;
}
}   // namespace f4m_1421c2c40

// @f4 0x1421c2c60
// Scaleform::GFx::AS3::Instances::fl_net::NetConnection::NetConnection   as3_obj_net_netconnection.cpp:84
namespace f4m_1421c2c70 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec76a0[];
void fl_events_EventDispatcher_ctor_3(void*);

void* fl_net_NetConnection_ctor_3(Object* apArg1)
{
    fl_events_EventDispatcher_ctor_3(apArg1);
    apArg1->m0 = DAT_142ec76a0;
    return apArg1;
}
}   // namespace f4m_1421c2c70

// @f4 0x1421c2cb0
// Scaleform::GFx::AS3::ClassTraits::fl_net::ObjectEncoding::ObjectEncoding   as3_obj_net_objectencoding.cpp:74
namespace f4m_1421c2cc0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec7cc0[];
void fl_Object_ctor(void*);

void* fl_net_ObjectEncoding_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ec7cc0;
    return apArg1;
}
}   // namespace f4m_1421c2cc0

// @f4 0x1421c2ce0
// Scaleform::GFx::AS3::Classes::fl_net::ObjectEncoding::ObjectEncoding   as3_obj_net_objectencoding.cpp:53
namespace f4m_1421c2cf0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    int m50; // +0x50
    int m54; // +0x54
    int m58; // +0x58
};

extern unsigned char DAT_142ec7d20[];
void AS3_Class_ctor(void*);

void* fl_net_ObjectEncoding_ctor_2(Object* apArg1)
{
    AS3_Class_ctor(apArg1);
    apArg1->m0 = DAT_142ec7d20;
    apArg1->m50 = 0;
    apArg1->m54 = 3;
    apArg1->m58 = 3;
    return apArg1;
}
}   // namespace f4m_1421c2cf0

// @f4 0x1421c2d20
// Scaleform::GFx::AS3::ClassTraits::fl_net::Responder::Responder   as3_obj_net_responder.cpp:37
namespace f4m_1421c2d30 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec7df0[];
void fl_Object_ctor(void*);

void* fl_net_Responder_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ec7df0;
    return apArg1;
}
}   // namespace f4m_1421c2d30

// @f4 0x1421c2d50
// Scaleform::GFx::AS3::ClassTraits::fl_net::SharedObject::SharedObject   as3_obj_net_sharedobject.cpp:848
namespace f4m_1421c2d60 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec7fc0[];
void fl_events_EventDispatcher_ctor(void*);

void* fl_net_SharedObject_ctor(Object* apArg1)
{
    fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = DAT_142ec7fc0;
    return apArg1;
}
}   // namespace f4m_1421c2d60

// @f4 0x1421c2d80
// Scaleform::GFx::AS3::Classes::fl_net::SharedObject::SharedObject   as3_obj_net_sharedobject.cpp:733
namespace f4m_1421c2d90 {
extern uint8_t DAT_142ec8020[];
extern void AS3_Class_ctor(void);

uint64_t * fl_net_SharedObject_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ec8020);
  argument1[10] = 0;
  return argument1;
}
}   // namespace f4m_1421c2d90

// @f4 0x1421c2db0
// Scaleform::GFx::AS3::InstanceTraits::fl_net::SharedObject::SharedObject   as3_obj_net_sharedobject.cpp:713
namespace f4m_1421c2dc0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec7f40[];
void fl_events_EventDispatcher_ctor_2(void*);

void* fl_net_SharedObject_ctor_3(Object* apArg1)
{
    fl_events_EventDispatcher_ctor_2(apArg1);
    apArg1->m0 = DAT_142ec7f40;
    return apArg1;
}
}   // namespace f4m_1421c2dc0

// @f4 0x1421c2de0
// Scaleform::GFx::AS3::Instances::fl_net::SharedObject::SharedObject   as3_obj_net_sharedobject.cpp:325
namespace f4m_1421c2df0 {
extern uint8_t DAT_142ec7ea0[];
extern void Scaleform_String_ctor(uint64_t);
extern void fl_events_EventDispatcher_ctor_3(void);

uint64_t * fl_net_SharedObject_ctor_4(uint64_t *argument1)
{
  fl_events_EventDispatcher_ctor_3();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ec7ea0);
  argument1[0xb] = 0;
  Scaleform_String_ctor((uint64_t)(argument1 + 0xc));
  Scaleform_String_ctor((uint64_t)(argument1 + 0xd));
  return argument1;
}
}   // namespace f4m_1421c2df0

// @f4 0x1421c2e20
// Scaleform::GFx::AS3::ClassTraits::fl_net::SharedObjectFlushStatus::SharedObjectFlushStatus   as3_obj_net_sharedobjectflushstatus.cpp:57
namespace f4m_1421c2e30 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec80f0[];
void fl_Object_ctor(void*);

void* fl_net_SharedObjectFlushStatus_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ec80f0;
    return apArg1;
}
}   // namespace f4m_1421c2e30

// @f4 0x1421c2e50
// Scaleform::GFx::AS3::Classes::fl_net::SharedObjectFlushStatus::SharedObjectFlushStatus   as3_obj_net_sharedobjectflushstatus.cpp:37
namespace f4m_1421c2e60 {
struct Object_1421c2e60
{
    const void* vtable;          
    uint8_t unk08[0x48];         
    const char* flushed;         
    const char* pending;         
};

void AS3_Class_ctor(Object_1421c2e60* object);

extern const char DAT_142ec8150;

Object_1421c2e60* fl_net_SharedObjectFlushStatus_ctor_2(Object_1421c2e60* object)
{
    AS3_Class_ctor(object);
    object->vtable = &DAT_142ec8150;
    object->flushed = "flushed";
    object->pending = "pending";
    return object;
}
}   // namespace f4m_1421c2e60

// @f4 0x1421c2eb0
// Scaleform::GFx::AS3::ClassTraits::fl_net::Socket::Socket   as3_obj_net_socket.cpp:1227
namespace f4m_1421c2ec0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec87b0[];
void fl_events_EventDispatcher_ctor(void*);

void* fl_net_Socket_ctor(Object* apArg1)
{
    fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = DAT_142ec87b0;
    return apArg1;
}
}   // namespace f4m_1421c2ec0

// @f4 0x1421c2ee0
// Scaleform::GFx::AS3::InstanceTraits::fl_net::Socket::Socket   as3_obj_net_socket.cpp:1205
namespace f4m_1421c2ef0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec8730[];
void fl_events_EventDispatcher_ctor_2(void*);

void* fl_net_Socket_ctor_2(Object* apArg1)
{
    fl_events_EventDispatcher_ctor_2(apArg1);
    apArg1->m0 = DAT_142ec8730;
    return apArg1;
}
}   // namespace f4m_1421c2ef0

// @f4 0x1421c2f40
// Scaleform::GFx::AS3::ClassTraits::fl_net::URLLoader::URLLoader   as3_obj_net_urlloader.cpp:269
namespace f4m_1421c2f50 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec8aa0[];
void fl_events_EventDispatcher_ctor(void*);

void* fl_net_URLLoader_ctor(Object* apArg1)
{
    fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = DAT_142ec8aa0;
    return apArg1;
}
}   // namespace f4m_1421c2f50

// @f4 0x1421c2f70
// Scaleform::GFx::AS3::InstanceTraits::fl_net::URLLoader::URLLoader   as3_obj_net_urlloader.cpp:247
namespace f4m_1421c2f80 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec8a20[];
void fl_events_EventDispatcher_ctor_2(void*);

void* fl_net_URLLoader_ctor_2(Object* apArg1)
{
    fl_events_EventDispatcher_ctor_2(apArg1);
    apArg1->m0 = DAT_142ec8a20;
    return apArg1;
}
}   // namespace f4m_1421c2f80

// @f4 0x1421c3010
// Scaleform::GFx::AS3::ClassTraits::fl_net::URLLoaderDataFormat::URLLoaderDataFormat   as3_obj_net_urlloaderdataformat.cpp:59
namespace f4m_1421c3020 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec8ce0[];
void fl_Object_ctor(void*);

void* fl_net_URLLoaderDataFormat_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ec8ce0;
    return apArg1;
}
}   // namespace f4m_1421c3020

// @f4 0x1421c3090
// Scaleform::GFx::AS3::ClassTraits::fl_net::URLRequest::URLRequest   as3_obj_net_urlrequest.cpp:394
namespace f4m_1421c30a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec74c0[];
void fl_Object_ctor(void*);

void* fl_net_URLRequest_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ec74c0;
    return apArg1;
}
}   // namespace f4m_1421c30a0

// @f4 0x1421c30c0
// Scaleform::GFx::AS3::InstanceTraits::fl_net::URLRequest::URLRequest   as3_obj_net_urlrequest.cpp:372
namespace f4m_1421c30d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec7440[];
void fl_Object_ctor_2(void*);

void* fl_net_URLRequest_ctor_2(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142ec7440;
    return apArg1;
}
}   // namespace f4m_1421c30d0

// @f4 0x1421c31b0
// Scaleform::GFx::AS3::ClassTraits::fl_net::URLRequestHeader::URLRequestHeader   as3_obj_net_urlrequestheader.cpp:99
namespace f4m_1421c31c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec92c0[];
void fl_Object_ctor(void*);

void* fl_net_URLRequestHeader_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ec92c0;
    return apArg1;
}
}   // namespace f4m_1421c31c0

// @f4 0x1421c31e0
// Scaleform::GFx::AS3::InstanceTraits::fl_net::URLRequestHeader::URLRequestHeader   as3_obj_net_urlrequestheader.cpp:77
namespace f4m_1421c31f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec9240[];
void fl_Object_ctor_2(void*);

void* fl_net_URLRequestHeader_ctor_2(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142ec9240;
    return apArg1;
}
}   // namespace f4m_1421c31f0

// @f4 0x1421c3280
// Scaleform::GFx::AS3::ClassTraits::fl_net::URLRequestMethod::URLRequestMethod   as3_obj_net_urlrequestmethod.cpp:65
namespace f4m_1421c3290 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec9320[];
void fl_Object_ctor(void*);

void* fl_net_URLRequestMethod_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ec9320;
    return apArg1;
}
}   // namespace f4m_1421c3290

// @f4 0x1421c32b0
// Scaleform::GFx::AS3::Classes::fl_net::URLRequestMethod::URLRequestMethod   as3_obj_net_urlrequestmethod.cpp:41
namespace f4m_1421c32c0 {
extern uint8_t DAT_142e3eb88[];
extern uint8_t DAT_142ec6b8c[];
extern uint8_t DAT_142ec6b90[];
extern uint8_t DAT_142ec7250[];
extern uint8_t DAT_142ec9380[];
extern void AS3_Class_ctor(void);

uint64_t * fl_net_URLRequestMethod_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ec9380);
  argument1[10] = (uint64_t)"DELETE";
  argument1[0xb] = reinterpret_cast<uint64_t>(DAT_142ec6b8c);
  argument1[0xc] = reinterpret_cast<uint64_t>(DAT_142e3eb88);
  argument1[0xd] = (uint64_t)"OPTIONS";
  argument1[0xe] = reinterpret_cast<uint64_t>(DAT_142ec6b90);
  argument1[0xf] = reinterpret_cast<uint64_t>(DAT_142ec7250);
  return argument1;
}
}   // namespace f4m_1421c32c0

// @f4 0x1421c3320
// Scaleform::GFx::AS3::ClassTraits::fl_net::URLStream::URLStream   as3_obj_net_urlstream.cpp:95
namespace f4m_1421c3330 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec9450[];
void fl_events_EventDispatcher_ctor(void*);

void* fl_net_URLStream_ctor(Object* apArg1)
{
    fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = DAT_142ec9450;
    return apArg1;
}
}   // namespace f4m_1421c3330

// @f4 0x1421c3350
// Scaleform::GFx::AS3::ClassTraits::fl_net::URLVariables::URLVariables   as3_obj_net_urlvariables.cpp:233
namespace f4m_1421c3360 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec8c20[];
void fl_Object_ctor(void*);

void* fl_net_URLVariables_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ec8c20;
    return apArg1;
}
}   // namespace f4m_1421c3360

// @f4 0x1421c3380
// Scaleform::GFx::AS3::InstanceTraits::fl_net::URLVariables::URLVariables   as3_obj_net_urlvariables.cpp:211
namespace f4m_1421c3390 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec8ba0[];
void fl_Object_ctor_2(void*);

void* fl_net_URLVariables_ctor_2(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142ec8ba0;
    return apArg1;
}
}   // namespace f4m_1421c3390

// @f4 0x1421c33b0
// Scaleform::GFx::AS3::Instances::fl_net::URLVariables::URLVariables   as3_obj_net_urlvariables.cpp:43
namespace f4m_1421c33c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec8b00[];
void fl_Object_ctor_3(void*);

void* fl_net_URLVariables_ctor_3(Object* apArg1)
{
    fl_Object_ctor_3(apArg1);
    apArg1->m0 = DAT_142ec8b00;
    return apArg1;
}
}   // namespace f4m_1421c33c0

// @f4 0x1421c33e0
// Scaleform::GFx::AS3::ClassTraits::fl_net::XMLSocket::XMLSocket   as3_obj_net_xmlsocket.cpp:57
namespace f4m_1421c33f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec94b0[];
void fl_events_EventDispatcher_ctor(void*);

void* fl_net_XMLSocket_ctor(Object* apArg1)
{
    fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = DAT_142ec94b0;
    return apArg1;
}
}   // namespace f4m_1421c33f0

// @f4 0x1421c3600
// Scaleform::GFx::AS3::DefArgs3<Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &,bool>::~DefArgs3<Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &,bool>
namespace f4m_1421c3610 {
struct FlagObject_1421c3580;
struct RefCounted_1421cb470;

struct Target_1421c3610
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;              
};

struct Item_1421c3610
{
    Target_1421c3610* target;      
    uint32_t flags;                
};
void AS3_Value_ReleaseWeakRef(FlagObject_1421c3580*);
void AS3_Value_ReleaseInternal(FlagObject_1421c3580*);
void GFx_ASStringNode_ReleaseNode(RefCounted_1421cb470*);

void AS3_DefArgs3_dtor_2(Item_1421c3610* item)
{
    uint32_t flags = item->flags;
    if ((int32_t)(flags & 0x1f) > 9)
    {
        uint8_t flagByte = static_cast<uint8_t>(flags >> 9);
        if ((flagByte & 1) != 0)
            AS3_Value_ReleaseWeakRef((FlagObject_1421c3580*)&item->flags);
        else
            AS3_Value_ReleaseInternal((FlagObject_1421c3580*)&item->flags);
    }
    Target_1421c3610* target = item->target;
    if (--target->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefCounted_1421cb470*)target);
}
}   // namespace f4m_1421c3610

// @f4 0x1421c36a0
// Scaleform::GFx::AS3::DefArgs4<Scaleform::GFx::ASString const &,Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &,bool>::~DefArgs4<Scaleform::GFx::ASString const &,Scaleform::GFx::ASS
namespace f4m_1421c36b0 {
struct FlagObject_1421c3580;
struct RefCounted_1421cb470;

struct RefCounted_1421c36b0
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint32_t refCount;               
};

struct FlagObject_1421c36b0
{
    uint32_t flags;                  
};

struct Holder_1421c36b0
{
    RefCounted_1421c36b0* first;     
    RefCounted_1421c36b0* second;    
    FlagObject_1421c36b0 flags;      
};
void AS3_Value_ReleaseWeakRef(FlagObject_1421c3580*);
void AS3_Value_ReleaseInternal(FlagObject_1421c3580*);
void GFx_ASStringNode_ReleaseNode(RefCounted_1421cb470*);

void AS3_DefArgs4_dtor(Holder_1421c36b0* holder)
{
    FlagObject_1421c36b0* flagObject = &holder->flags;
    int32_t value = (int32_t)flagObject->flags;

    if ((value & 0x1F) > 9)
    {
        if ((uint8_t)((uint32_t)value >> 9) & 1)
            AS3_Value_ReleaseWeakRef((FlagObject_1421c3580*)flagObject);
        else
            AS3_Value_ReleaseInternal((FlagObject_1421c3580*)flagObject);
    }

    RefCounted_1421c36b0* second = holder->second;
    if (--second->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefCounted_1421cb470*)second);

    RefCounted_1421c36b0* first = holder->first;
    if (--first->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefCounted_1421cb470*)first);
}
}   // namespace f4m_1421c36b0

// @f4 0x1421c3700
// Scaleform::GFx::AS3::DefArgs4<Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &,bool,long>::~DefArgs4<Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &,bool,long>
namespace f4m_1421c3710 {
struct FlagObject_1421c3580;
struct RefCounted_1421cb470;

struct Target_1421c3710
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;              
};

struct Item_1421c3710
{
    Target_1421c3710* target;      
    uint32_t flags;                
};
void AS3_Value_ReleaseWeakRef(FlagObject_1421c3580*);
void AS3_Value_ReleaseInternal(FlagObject_1421c3580*);
void GFx_ASStringNode_ReleaseNode(RefCounted_1421cb470*);

void AS3_DefArgs4_dtor_2(Item_1421c3710* item)
{
    uint32_t flags = item->flags;
    if ((int32_t)(flags & 0x1f) > 9)
    {
        uint8_t flagByte = static_cast<uint8_t>(flags >> 9);
        if ((flagByte & 1) != 0)
            AS3_Value_ReleaseWeakRef((FlagObject_1421c3580*)&item->flags);
        else
            AS3_Value_ReleaseInternal((FlagObject_1421c3580*)&item->flags);
    }
    Target_1421c3710* target = item->target;
    if (--target->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefCounted_1421cb470*)target);
}
}   // namespace f4m_1421c3710

// @f4 0x1421c3750
// Scaleform::GFx::AS3::DefArgs5<Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &,bool,long,bool>::~DefArgs5<Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &,bool,lo
namespace f4m_1421c3760 {
struct FlagObject_1421c3580;
struct RefCounted_1421cb470;

struct Target_1421c3760
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;              
};

struct Item_1421c3760
{
    Target_1421c3760* target;      
    uint32_t flags;                
};
void AS3_Value_ReleaseWeakRef(FlagObject_1421c3580*);
void AS3_Value_ReleaseInternal(FlagObject_1421c3580*);
void GFx_ASStringNode_ReleaseNode(RefCounted_1421cb470*);

void AS3_DefArgs5_dtor(Item_1421c3760* item)
{
    uint32_t flags = item->flags;
    if ((int32_t)(flags & 0x1f) > 9)
    {
        uint8_t flagByte = static_cast<uint8_t>(flags >> 9);
        if ((flagByte & 1) != 0)
            AS3_Value_ReleaseWeakRef((FlagObject_1421c3580*)&item->flags);
        else
            AS3_Value_ReleaseInternal((FlagObject_1421c3580*)&item->flags);
    }
    Target_1421c3760* target = item->target;
    if (--target->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefCounted_1421cb470*)target);
}
}   // namespace f4m_1421c3760

// @f4 0x1421c3e60
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::ASString,unsigned long,Scaleform::GFx::ASString const &>::~UnboxArgV2<Scaleform::GFx::ASString,unsigned long,Scaleform::GFx::ASString const &>
namespace f4m_1421c3e70 {
struct RefCounted_1421cb470;

struct RefCountedItem_1421c3e70
{
    uint8_t unk00[0x18];
    int32_t refCount;
};

struct OwnerObject_1421c3e70
{
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct TaskObject_1421c3e70
{
    RefCountedItem_1421c3e70* firstAt00;
    void* contextAt08;
    RefCountedItem_1421c3e70* secondAt10;
    uint8_t unk18[8];
    RefCountedItem_1421c3e70* itemAt20;
};
void GFx_ASStringNode_ReleaseNode(RefCounted_1421cb470*);
void AS3_Value_AssignUnsafe_2(void* context, void* data);

void AS3_UnboxArgV2_dtor(TaskObject_1421c3e70* task)
{
    RefCountedItem_1421c3e70* first = task->itemAt20;
    if (--first->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefCounted_1421cb470*)first);

    OwnerObject_1421c3e70* owner = (OwnerObject_1421c3e70*)task->firstAt00;
    if (owner->flagA8 == 0)
        AS3_Value_AssignUnsafe_2(task->contextAt08, &task->secondAt10);

    RefCountedItem_1421c3e70* second = task->secondAt10;
    if (--second->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefCounted_1421cb470*)second);
}
}   // namespace f4m_1421c3e70

// @f4 0x1421c3f90
// Scaleform::GFx::AS3::ASSharedObjectLoader::~ASSharedObjectLoader
namespace f4m_1421c3fa0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImplCore_dtor(Object*);

void AS3_ASSharedObjectLoader_dtor(Object* apArg1)
{
    if (apArg1->m20 != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1->m20);
    }
    Scaleform_RefCountNTSImplCore_dtor(apArg1);
}
}   // namespace f4m_1421c3fa0

// @f4 0x1421c4020
// Scaleform::GFx::AS3::ClassTraits::fl_events::EventDispatcher::~EventDispatcher
namespace f4m_1421c4030 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1421c4030 : public Traits {
    virtual ~TraitsSub_1421c4030();
};

TraitsSub_1421c4030::~TraitsSub_1421c4030() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1421c4030

// @f4 0x1421c4090
// Scaleform::GFx::AS3::ClassTraits::fl_net::FileFilter::~FileFilter
namespace f4m_1421c40a0 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1421c40a0 : public Traits {
    virtual ~TraitsSub_1421c40a0();
};

TraitsSub_1421c40a0::~TraitsSub_1421c40a0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1421c40a0

// @f4 0x1421c40f0
// Scaleform::GFx::AS3::ClassTraits::fl_net::FileReference::~FileReference
namespace f4m_1421c4100 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1421c4100 : public Traits {
    virtual ~TraitsSub_1421c4100();
};

TraitsSub_1421c4100::~TraitsSub_1421c4100() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1421c4100

// @f4 0x1421c4150
// Scaleform::GFx::AS3::ClassTraits::fl_net::FileReferenceList::~FileReferenceList
namespace f4m_1421c4160 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1421c4160 : public Traits {
    virtual ~TraitsSub_1421c4160();
};

TraitsSub_1421c4160::~TraitsSub_1421c4160() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1421c4160

// @f4 0x1421c41b0
// Scaleform::GFx::AS3::ClassTraits::fl_net::IDynamicPropertyOutput::~IDynamicPropertyOutput
namespace f4m_1421c41c0 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1421c41c0 : public Traits {
    virtual ~TraitsSub_1421c41c0();
};

TraitsSub_1421c41c0::~TraitsSub_1421c41c0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1421c41c0

// @f4 0x1421c4210
// Scaleform::GFx::AS3::ClassTraits::fl_net::IDynamicPropertyWriter::~IDynamicPropertyWriter
namespace f4m_1421c4220 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1421c4220 : public Traits {
    virtual ~TraitsSub_1421c4220();
};

TraitsSub_1421c4220::~TraitsSub_1421c4220() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1421c4220

// @f4 0x1421c4270
// Scaleform::GFx::AS3::ClassTraits::fl_net::LocalConnection::~LocalConnection
namespace f4m_1421c4280 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1421c4280 : public Traits {
    virtual ~TraitsSub_1421c4280();
};

TraitsSub_1421c4280::~TraitsSub_1421c4280() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1421c4280

// @f4 0x1421c42d0
// Scaleform::GFx::AS3::ClassTraits::fl_net::NetConnection::~NetConnection
namespace f4m_1421c42e0 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1421c42e0 : public Traits {
    virtual ~TraitsSub_1421c42e0();
};

TraitsSub_1421c42e0::~TraitsSub_1421c42e0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1421c42e0

// @f4 0x1421c4350
// Scaleform::GFx::AS3::ClassTraits::fl_net::ObjectEncoding::~ObjectEncoding
namespace f4m_1421c4360 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1421c4360 : public Traits {
    virtual ~TraitsSub_1421c4360();
};

TraitsSub_1421c4360::~TraitsSub_1421c4360() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1421c4360

// @f4 0x1421c43c0
// Scaleform::GFx::AS3::ClassTraits::fl_net::Responder::~Responder
namespace f4m_1421c43d0 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1421c43d0 : public Traits {
    virtual ~TraitsSub_1421c43d0();
};

TraitsSub_1421c43d0::~TraitsSub_1421c43d0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1421c43d0

// @f4 0x1421c4420
// Scaleform::GFx::AS3::ClassTraits::fl_net::SharedObject::~SharedObject
namespace f4m_1421c4430 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1421c4430 : public Traits {
    virtual ~TraitsSub_1421c4430();
};

TraitsSub_1421c4430::~TraitsSub_1421c4430() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1421c4430

// @f4 0x1421c4480
// Scaleform::GFx::AS3::Classes::fl_net::SharedObject::~SharedObject
namespace f4m_1421c4490 {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};

void AS3_Class_dtor(void*);
void Scaleform_HashSetBase_dtor_2(void*);

void fl_net_SharedObject_dtor(Object* apArg1)
{
    Scaleform_HashSetBase_dtor_2(&apArg1->m50);
    AS3_Class_dtor(apArg1);
}
}   // namespace f4m_1421c4490

// @f4 0x1421c4550
// Scaleform::GFx::AS3::ClassTraits::fl_net::SharedObjectFlushStatus::~SharedObjectFlushStatus
namespace f4m_1421c4560 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1421c4560 : public Traits {
    virtual ~TraitsSub_1421c4560();
};

TraitsSub_1421c4560::~TraitsSub_1421c4560() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1421c4560

// @f4 0x1421c45d0
// Scaleform::GFx::AS3::ClassTraits::fl_net::Socket::~Socket
namespace f4m_1421c45e0 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1421c45e0 : public Traits {
    virtual ~TraitsSub_1421c45e0();
};

TraitsSub_1421c45e0::~TraitsSub_1421c45e0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1421c45e0

// @f4 0x1421c4650
// Scaleform::GFx::AS3::ClassTraits::fl_net::URLLoader::~URLLoader
namespace f4m_1421c4660 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1421c4660 : public Traits {
    virtual ~TraitsSub_1421c4660();
};

TraitsSub_1421c4660::~TraitsSub_1421c4660() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1421c4660

// @f4 0x1421c4720
// Scaleform::GFx::AS3::ClassTraits::fl_net::URLLoaderDataFormat::~URLLoaderDataFormat
namespace f4m_1421c4730 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1421c4730 : public Traits {
    virtual ~TraitsSub_1421c4730();
};

TraitsSub_1421c4730::~TraitsSub_1421c4730() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1421c4730

// @f4 0x1421c4790
// Scaleform::GFx::AS3::ClassTraits::fl_net::URLRequest::~URLRequest
namespace f4m_1421c47a0 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1421c47a0 : public Traits {
    virtual ~TraitsSub_1421c47a0();
};

TraitsSub_1421c47a0::~TraitsSub_1421c47a0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1421c47a0

// @f4 0x1421c4890
// Scaleform::GFx::AS3::ClassTraits::fl_net::URLRequestHeader::~URLRequestHeader
namespace f4m_1421c48a0 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1421c48a0 : public Traits {
    virtual ~TraitsSub_1421c48a0();
};

TraitsSub_1421c48a0::~TraitsSub_1421c48a0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1421c48a0

// @f4 0x1421c4940
// Scaleform::GFx::AS3::ClassTraits::fl_net::URLRequestMethod::~URLRequestMethod
namespace f4m_1421c4950 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1421c4950 : public Traits {
    virtual ~TraitsSub_1421c4950();
};

TraitsSub_1421c4950::~TraitsSub_1421c4950() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1421c4950

// @f4 0x1421c49b0
// Scaleform::GFx::AS3::ClassTraits::fl_net::URLStream::~URLStream
namespace f4m_1421c49c0 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1421c49c0 : public Traits {
    virtual ~TraitsSub_1421c49c0();
};

TraitsSub_1421c49c0::~TraitsSub_1421c49c0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1421c49c0

// @f4 0x1421c4a10
// Scaleform::GFx::AS3::ClassTraits::fl_net::URLVariables::~URLVariables
namespace f4m_1421c4a20 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1421c4a20 : public Traits {
    virtual ~TraitsSub_1421c4a20();
};

TraitsSub_1421c4a20::~TraitsSub_1421c4a20() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1421c4a20

// @f4 0x1421c4a90
// Scaleform::GFx::AS3::ClassTraits::fl_net::XMLSocket::~XMLSocket
namespace f4m_1421c4aa0 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1421c4aa0 : public Traits {
    virtual ~TraitsSub_1421c4aa0();
};

TraitsSub_1421c4aa0::~TraitsSub_1421c4aa0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1421c4aa0

// @f4 0x1421c5030
// Scaleform::GFx::AS3::ASSharedObjectLoader::`scalar deleting destructor'
namespace f4m_1421c5040 {
struct Manager_1421c5040
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* arg);
};

extern Manager_1421c5040* Scaleform_Memory_pGlobalHeap;

struct TargetObject_1421c5040
{
    uint64_t unk00;     
    uint64_t unk08;     
    uint64_t unk10;     
    uint64_t unk18;     
    void* unk20;        
};

void Scaleform_RefCountNTSImplCore_dtor(TargetObject_1421c5040* obj);

TargetObject_1421c5040* AS3_ASSharedObjectLoader_scalar_deleting_destructor(TargetObject_1421c5040* obj, uint32_t flag)
{
    void* child = obj->unk20;
    if (child)
        Scaleform_Memory_pGlobalHeap->unk60(child);

    Scaleform_RefCountNTSImplCore_dtor(obj);

    if ((uint8_t)flag & 1)
        Scaleform_Memory_pGlobalHeap->unk60(obj);

    return obj;
}
}   // namespace f4m_1421c5040

// @f4 0x1421c5090
// Scaleform::GFx::AS3::ClassTraits::fl_net::FileFilter::`scalar deleting destructor'
namespace f4m_1421c50a0 {
// src: PC_PDB_2019 0x1421c50a0

extern "C" void AS3_RefCountBaseGC_ReleaseInternal(const void* obj);
extern "C" void AS3_Traits_dtor(void* obj);

struct ScaleformMemoryHeap {
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Free(void* ptr) = 0;
};

extern "C" ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

struct ScaleformRefCountBaseGC {
    uint8_t pad00[0x20];
    uint32_t refCount;
};

struct ScaleformFileFilterClassTraits {
    uint8_t pad00[0xC8];
    ScaleformRefCountBaseGC* instanceTraits;
};

extern "C" void* fl_net_FileFilter_scalar_deleting_destructor(ScaleformFileFilterClassTraits* self, unsigned int flags) {
    ScaleformRefCountBaseGC* ptr = self->instanceTraits;
    if (ptr) {
        uintptr_t raw = reinterpret_cast<uintptr_t>(ptr);
        if (raw & 1) {
            self->instanceTraits = reinterpret_cast<ScaleformRefCountBaseGC*>(raw - 1);
        } else {
            uint32_t rc = ptr->refCount;
            if ((rc & 0x3FFFFFu) != 0) {
                ptr->refCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(ptr);
            }
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_1421c50a0

// @f4 0x1421c5170
// Scaleform::GFx::AS3::ClassTraits::fl_net::FileReferenceList::`scalar deleting destructor'
namespace f4m_1421c5180 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_1421c5180(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_1421c5180

// @f4 0x1421c51e0
// Scaleform::GFx::AS3::ClassTraits::fl_net::IDynamicPropertyOutput::`scalar deleting destructor'
namespace f4m_1421c51f0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_1421c51f0(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_1421c51f0

// @f4 0x1421c5250
// Scaleform::GFx::AS3::ClassTraits::fl_net::IDynamicPropertyWriter::`scalar deleting destructor'
namespace f4m_1421c5260 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_1421c5260(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_1421c5260

// @f4 0x1421c52c0
// Scaleform::GFx::AS3::ClassTraits::fl_net::LocalConnection::`scalar deleting destructor'
namespace f4m_1421c52d0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_1421c52d0(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_1421c52d0

// @f4 0x1421c5330
// Scaleform::GFx::AS3::ClassTraits::fl_net::NetConnection::`scalar deleting destructor'
namespace f4m_1421c5340 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_1421c5340(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_1421c5340

// @f4 0x1421c53a0
// Scaleform::GFx::AS3::InstanceTraits::fl_net::NetConnection::`scalar deleting destructor'
namespace f4m_1421c53b0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_net_NetConnection_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421c53b0

// @f4 0x1421c5420
// Scaleform::GFx::AS3::ClassTraits::fl_net::ObjectEncoding::`scalar deleting destructor'
namespace f4m_1421c5430 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_1421c5430(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_1421c5430

// @f4 0x1421c5490
// Scaleform::GFx::AS3::Classes::fl_net::ObjectEncoding::`scalar deleting destructor'
namespace f4m_1421c54a0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_net_ObjectEncoding_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421c54a0

// @f4 0x1421c54d0
// Scaleform::GFx::AS3::ClassTraits::fl_net::Responder::`scalar deleting destructor'
namespace f4m_1421c54e0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_1421c54e0(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_1421c54e0

// @f4 0x1421c5540
// Scaleform::GFx::AS3::ClassTraits::fl_net::SharedObject::`scalar deleting destructor'
namespace f4m_1421c5550 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_1421c5550(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_1421c5550

// @f4 0x1421c55b0
// Scaleform::GFx::AS3::Classes::fl_net::SharedObject::`scalar deleting destructor'
namespace f4m_1421c55c0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*);
void Scaleform_HashSetBase_dtor_2(void*, int);

void* fl_net_SharedObject_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    Scaleform_HashSetBase_dtor_2(&apArg1->m50, apArg2);
    AS3_Class_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421c55c0

// @f4 0x1421c5600
// Scaleform::GFx::AS3::InstanceTraits::fl_net::SharedObject::`scalar deleting destructor'
namespace f4m_1421c5610 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_net_SharedObject_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421c5610

// @f4 0x1421c5680
// Scaleform::GFx::AS3::ClassTraits::fl_net::SharedObjectFlushStatus::`scalar deleting destructor'
namespace f4m_1421c5690 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_1421c5690(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_1421c5690

// @f4 0x1421c56f0
// Scaleform::GFx::AS3::Classes::fl_net::SharedObjectFlushStatus::`scalar deleting destructor'
namespace f4m_1421c5700 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_net_SharedObjectFlushStatus_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421c5700

// @f4 0x1421c5730
// Scaleform::GFx::SharedObjectVisitor::`scalar deleting destructor'
namespace f4m_1421c5740 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImplCore_dtor(void*, int);

void* GFx_SharedObjectVisitor_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Scaleform_RefCountNTSImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421c5740

// @f4 0x1421c5770
// Scaleform::GFx::AS3::ClassTraits::fl_net::Socket::`scalar deleting destructor'
namespace f4m_1421c5780 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_1421c5780(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_1421c5780

// @f4 0x1421c57e0
// Scaleform::GFx::AS3::InstanceTraits::fl_net::Socket::`scalar deleting destructor'
namespace f4m_1421c57f0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_net_Socket_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421c57f0

// @f4 0x1421c5860
// Scaleform::GFx::AS3::ClassTraits::fl_net::URLLoader::`scalar deleting destructor'
namespace f4m_1421c5870 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_1421c5870(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_1421c5870

// @f4 0x1421c58d0
// Scaleform::GFx::AS3::InstanceTraits::fl_net::URLLoader::`scalar deleting destructor'
namespace f4m_1421c58e0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_net_URLLoader_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421c58e0

// @f4 0x1421c5990
// Scaleform::GFx::AS3::ClassTraits::fl_net::URLLoaderDataFormat::`scalar deleting destructor'
namespace f4m_1421c59a0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_1421c59a0(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_1421c59a0

// @f4 0x1421c5a40
// Scaleform::GFx::AS3::ClassTraits::fl_net::URLRequest::`scalar deleting destructor'
namespace f4m_1421c5a50 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_1421c5a50(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_1421c5a50

// @f4 0x1421c5ab0
// Scaleform::GFx::AS3::InstanceTraits::fl_net::URLRequest::`scalar deleting destructor'
namespace f4m_1421c5ac0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_net_URLRequest_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421c5ac0

// @f4 0x1421c5b30
// Scaleform::GFx::AS3::ClassTraits::fl_net::URLRequestHeader::`scalar deleting destructor'
namespace f4m_1421c5b40 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_1421c5b40(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_1421c5b40

// @f4 0x1421c5ba0
// Scaleform::GFx::AS3::InstanceTraits::fl_net::URLRequestHeader::`scalar deleting destructor'
namespace f4m_1421c5bb0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_net_URLRequestHeader_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421c5bb0

// @f4 0x1421c5c40
// Scaleform::GFx::AS3::ClassTraits::fl_net::URLRequestMethod::`scalar deleting destructor'
namespace f4m_1421c5c50 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_1421c5c50(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_1421c5c50

// @f4 0x1421c5cb0
// Scaleform::GFx::AS3::Classes::fl_net::URLRequestMethod::`scalar deleting destructor'
namespace f4m_1421c5cc0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_net_URLRequestMethod_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421c5cc0

// @f4 0x1421c5d60
// Scaleform::GFx::AS3::ClassTraits::fl_net::URLVariables::`scalar deleting destructor'
namespace f4m_1421c5d70 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_1421c5d70(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_1421c5d70

// @f4 0x1421c5dd0
// Scaleform::GFx::AS3::InstanceTraits::fl_net::URLVariables::`scalar deleting destructor'
namespace f4m_1421c5de0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_net_URLVariables_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421c5de0

// @f4 0x1421c5e10
// Scaleform::GFx::AS3::Instances::fl_net::URLVariables::`scalar deleting destructor'
namespace f4m_1421c5e20 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Instance_dtor(void*, int);

void* fl_net_URLVariables_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    AS3_Instance_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421c5e20

// @f4 0x1421c5e50
// Scaleform::GFx::AS3::ClassTraits::fl_net::XMLSocket::`scalar deleting destructor'
namespace f4m_1421c5e60 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_1421c5e60(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_1421c5e60

// @f4 0x1421c6160
// Scaleform::GFx::AS3::Instances::fl_net::URLRequest::AS3Constructor   as3_obj_net_urlrequest.cpp:293
namespace f4m_1421c6170 {
namespace Scaleform
{
namespace GFx
{

class ASString
{
public:
	unsigned char m_data[8];
};

namespace AS3
{

class CheckResult
{
public:
	CheckResult(bool result);
	~CheckResult()
	{
	}
	void DoNotCheck() const
	{
	}

private:
	bool Result;
};

class Value
{
public:
	CheckResult Convert2String(ASString& result) const;
};

namespace Instances
{
namespace fl_net
{

class URLRequest
{
public:
	virtual void AS3Constructor(unsigned int argc, const Value* argv);

private:
	unsigned char m_head[0x38];
	ASString m_url;
};

// src: PC_PDB_2019 0x1421c6170
void URLRequest::AS3Constructor(unsigned int argc, const Value* argv)
{
	if (argc < 1)
		return;
	argv[0].Convert2String(m_url).DoNotCheck();
}

}
}
}
}
}
}   // namespace f4m_1421c6170

// @f4 0x1421c6190
// Scaleform::GFx::AS3::Instances::fl_net::URLRequestHeader::AS3Constructor   as3_obj_net_urlrequestheader.cpp:47
namespace f4m_1421c61a0 {
struct Source_1421c61a0
{
    uint8_t unk00[0x40];
    uint32_t field40;   
    uint32_t field44;   
    uint32_t field48;   
    uint32_t field4c;   
};

struct Dest_1421c61a0
{
    uint8_t unk00[0x20];
    uint8_t unk20[0x20];
};

void AS3_Value_Convert2String(Dest_1421c61a0* dest, uint32_t* unused, uint32_t* source);

void fl_net_URLRequestHeader_AS3Constructor(Source_1421c61a0* source, uint32_t count, Dest_1421c61a0* dest)
{
    if (count < 1)
        return;

    uint32_t unused;
    AS3_Value_Convert2String(dest, &unused, &source->field40);

    if (count >= 2)
        AS3_Value_Convert2String((Dest_1421c61a0*)((uint8_t*)dest + 0x20), &unused, &source->field48);
}
}   // namespace f4m_1421c61a0

// @f4 0x1421c6be0
// Scaleform::GFx::AS3::ASSharedObjectLoader::End   as3_obj_net_sharedobject.cpp:228
namespace f4m_1421c6bf0 {
// Empty stub: returns immediately without touching any state.
void AS3_ASSharedObjectLoader_End() {
}
}   // namespace f4m_1421c6bf0

// @f4 0x1421c75f0
// Scaleform::GFx::AS3::Instances::fl_net::URLRequest::GetUrl   as3_obj_net_urlrequest.cpp:304
namespace f4m_1421c7600 {
struct Obj_1421c7600
{
    char pad[64];
    char f;
    void* fl_net_URLRequest_GetUrl();
};

void* Obj_1421c7600::fl_net_URLRequest_GetUrl()
{
    return &f;
}
}   // namespace f4m_1421c7600

// @f4 0x1421c7de0
// Scaleform::GFx::AS3::ASSharedObjectLoader::PopArray   as3_obj_net_sharedobject.cpp:218
namespace f4m_1421c7df0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
};


void AS3_ASSharedObjectLoader_PopArray(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s5();
    return;
}
}   // namespace f4m_1421c7df0

// @f4 0x1421c9530
// Scaleform::GFx::AS3::Instances::fl_net::URLLoader::addEventListener   as3_obj_net_urlloader.cpp:61
namespace f4m_1421c9540 {
namespace Scaleform { namespace GFx { class ASString; namespace AS3 {
class Value;
namespace Instances { namespace fl_events {
class EventDispatcher
{
public:
    void addEventListener(const Value&, const ASString&, const Value&, bool, long, bool);
};
}}
}}}

void fl_net_URLLoader_addEventListener(Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher* self, const Scaleform::GFx::AS3::Value& result, const Scaleform::GFx::ASString& type, const Scaleform::GFx::AS3::Value& listener, bool capture, long priority, bool weak)
{
    self->addEventListener(result, type, listener, capture, priority, weak);
}
}   // namespace f4m_1421c9540

// @f4 0x1421c95e0
// Scaleform::GFx::AS3::Instances::fl_net::Socket::bytesAvailableGet   as3_obj_net_socket.cpp:141
namespace f4m_1421c95f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_bytesAvailableGet()
{
}
}   // namespace f4m_1421c95f0

// @f4 0x1421c95f0
// Scaleform::GFx::AS3::Instances::fl_net::Socket::bytesPendingGet   as3_obj_net_socket.cpp:151
namespace f4m_1421c9600 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_bytesPendingGet()
{
}
}   // namespace f4m_1421c9600

// @f4 0x1421c97e0
// Scaleform::GFx::AS3::Instances::fl_net::Socket::close   as3_obj_net_socket.cpp:268
namespace f4m_1421c97f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_close()
{
}
}   // namespace f4m_1421c97f0

// @f4 0x1421c9890
// Scaleform::GFx::AS3::Instances::fl_net::Socket::connect   as3_obj_net_socket.cpp:282
namespace f4m_1421c98a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_connect()
{
}
}   // namespace f4m_1421c98a0

// @f4 0x1421c98d0
// Scaleform::GFx::AS3::Instances::fl_net::Socket::connectedGet   as3_obj_net_socket.cpp:161
namespace f4m_1421c98e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_connectedGet()
{
}
}   // namespace f4m_1421c98e0

// @f4 0x1421c9a00
// Scaleform::GFx::AS3::Instances::fl_net::URLRequest::dataGet   as3_obj_net_urlrequest.cpp:141
namespace f4m_1421c9a10 {
namespace Scaleform {
namespace GFx {

class ASString;

namespace AS3 {

class Value
{
public:
    void Assign(const Value& other);
    void Assign(const ASString& text);

    uint64_t unk00, unk08, unk10, unk18;
};

namespace Instances {
namespace fl_net {

class URLRequest
{
public:
    void dataGet(Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40;
    Value data;
};

// src: STRING "data" (property getter of the ActionScript class flash.net.URLRequest)
void URLRequest::dataGet(Value& result)
{
    result.Assign(data);
}

}
}
}
}
}
}   // namespace f4m_1421c9a10

// @f4 0x1421c9a10
// Scaleform::GFx::AS3::Instances::fl_net::URLRequest::dataSet   as3_obj_net_urlrequest.cpp:147
namespace f4m_1421c9a20 {
namespace Scaleform {
namespace GFx {

class ASString;

namespace AS3 {

class Value
{
public:
    void Assign(const Value& other);
    void Assign(const ASString& text);

    uint64_t unk00, unk08, unk10, unk18;
};

namespace Instances {
namespace fl_net {

class URLRequest
{
public:
    void dataSet(const Value& result, const Value& value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40;
    Value data;
};

// src: STRING "data" (property setter of the ActionScript class flash.net.URLRequest)
void URLRequest::dataSet(const Value&, const Value& value)
{
    data.Assign(value);
}

}
}
}
}
}
}   // namespace f4m_1421c9a20

// @f4 0x1421c9ff0
// Scaleform::GFx::AS3::Instances::fl_net::Socket::endianGet   as3_obj_net_socket.cpp:171
namespace f4m_1421ca000 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_endianGet()
{
}
}   // namespace f4m_1421ca000

// @f4 0x1421ca200
// Scaleform::GFx::AS3::Instances::fl_net::Socket::flush   as3_obj_net_socket.cpp:296
namespace f4m_1421ca210 {
// Empty stub: returns immediately without touching any state.
void fl_net_Socket_flush() {
}
}   // namespace f4m_1421ca210

// @f4 0x1421ca890
// Scaleform::GFx::AS3::Instances::fl_net::Socket::localPortGet   as3_obj_net_socket.cpp:207
namespace f4m_1421ca8a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_localPortGet()
{
}
}   // namespace f4m_1421ca8a0

// @f4 0x1421caab0
// Scaleform::GFx::AS3::Instances::fl_net::Socket::objectEncodingSet   as3_obj_net_socket.cpp:223
namespace f4m_1421caac0 {
struct Record_1421caac0 { unsigned char unknown[0x58]; unsigned value : 3; };

void fl_net_Socket_objectEncodingSet(Record_1421caac0* self, void*, unsigned value)
{
    self->value = value;
}
}   // namespace f4m_1421caac0

// @f4 0x1421cab20
// Scaleform::GFx::AS3::Instances::fl_net::Socket::readBoolean   as3_obj_net_socket.cpp:303
namespace f4m_1421cab30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_readBoolean()
{
}
}   // namespace f4m_1421cab30

// @f4 0x1421cab30
// Scaleform::GFx::AS3::Instances::fl_net::Socket::readByte   as3_obj_net_socket.cpp:324
namespace f4m_1421cab40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_readByte()
{
}
}   // namespace f4m_1421cab40

// @f4 0x1421cab40
// Scaleform::GFx::AS3::Instances::fl_net::Socket::readBytes   as3_obj_net_socket.cpp:348
namespace f4m_1421cab50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_readBytes()
{
}
}   // namespace f4m_1421cab50

// @f4 0x1421cab50
// Scaleform::GFx::AS3::Instances::fl_net::Socket::readDouble   as3_obj_net_socket.cpp:384
namespace f4m_1421cab60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_readDouble()
{
}
}   // namespace f4m_1421cab60

// @f4 0x1421cab60
// Scaleform::GFx::AS3::Instances::fl_net::Socket::readFloat   as3_obj_net_socket.cpp:408
namespace f4m_1421cab70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_readFloat()
{
}
}   // namespace f4m_1421cab70

// @f4 0x1421cab70
// Scaleform::GFx::AS3::Instances::fl_net::Socket::readInt   as3_obj_net_socket.cpp:433
namespace f4m_1421cab80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_readInt()
{
}
}   // namespace f4m_1421cab80

// @f4 0x1421cab80
// Scaleform::GFx::AS3::Instances::fl_net::Socket::readMultiByte   as3_obj_net_socket.cpp:456
namespace f4m_1421cab90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_readMultiByte()
{
}
}   // namespace f4m_1421cab90

// @f4 0x1421cabc0
// Scaleform::GFx::AS3::Instances::fl_net::Socket::readShort   as3_obj_net_socket.cpp:539
namespace f4m_1421cabd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_readShort()
{
}
}   // namespace f4m_1421cabd0

// @f4 0x1421cabd0
// Scaleform::GFx::AS3::Instances::fl_net::Socket::readUTF   as3_obj_net_socket.cpp:638
namespace f4m_1421cabe0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_readUTF()
{
}
}   // namespace f4m_1421cabe0

// @f4 0x1421cabe0
// Scaleform::GFx::AS3::Instances::fl_net::Socket::readUTFBytes   as3_obj_net_socket.cpp:672
namespace f4m_1421cabf0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_readUTFBytes()
{
}
}   // namespace f4m_1421cabf0

// @f4 0x1421cabf0
// Scaleform::GFx::AS3::Instances::fl_net::Socket::readUnsignedByte   as3_obj_net_socket.cpp:564
namespace f4m_1421cac00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_readUnsignedByte()
{
}
}   // namespace f4m_1421cac00

// @f4 0x1421cac00
// Scaleform::GFx::AS3::Instances::fl_net::Socket::readUnsignedInt   as3_obj_net_socket.cpp:588
namespace f4m_1421cac10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_readUnsignedInt()
{
}
}   // namespace f4m_1421cac10

// @f4 0x1421cac10
// Scaleform::GFx::AS3::Instances::fl_net::Socket::readUnsignedShort   as3_obj_net_socket.cpp:613
namespace f4m_1421cac20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_readUnsignedShort()
{
}
}   // namespace f4m_1421cac20

// @f4 0x1421cac20
// Scaleform::GFx::AS3::Instances::fl_net::Socket::remoteAddressGet   as3_obj_net_socket.cpp:230
namespace f4m_1421cac30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_remoteAddressGet()
{
}
}   // namespace f4m_1421cac30

// @f4 0x1421cb160
// Scaleform::GFx::AS3::Instances::fl_net::Socket::timeoutGet   as3_obj_net_socket.cpp:247
namespace f4m_1421cb170 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_timeoutGet()
{
}
}   // namespace f4m_1421cb170

// @f4 0x1421cb170
// Scaleform::GFx::AS3::Instances::fl_net::Socket::timeoutSet   as3_obj_net_socket.cpp:257
namespace f4m_1421cb180 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_timeoutSet()
{
}
}   // namespace f4m_1421cb180

// @f4 0x1421cb5c0
// Scaleform::GFx::AS3::Instances::fl_net::Socket::writeBoolean   as3_obj_net_socket.cpp:698
namespace f4m_1421cb5d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_writeBoolean()
{
}
}   // namespace f4m_1421cb5d0

// @f4 0x1421cb5d0
// Scaleform::GFx::AS3::Instances::fl_net::Socket::writeByte   as3_obj_net_socket.cpp:715
namespace f4m_1421cb5e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_writeByte()
{
}
}   // namespace f4m_1421cb5e0

// @f4 0x1421cb5e0
// Scaleform::GFx::AS3::Instances::fl_net::Socket::writeBytes   as3_obj_net_socket.cpp:732
namespace f4m_1421cb5f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_writeBytes()
{
}
}   // namespace f4m_1421cb5f0

// @f4 0x1421cb5f0
// Scaleform::GFx::AS3::Instances::fl_net::Socket::writeDouble   as3_obj_net_socket.cpp:774
namespace f4m_1421cb600 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_writeDouble()
{
}
}   // namespace f4m_1421cb600

// @f4 0x1421cb600
// Scaleform::GFx::AS3::Instances::fl_net::Socket::writeFloat   as3_obj_net_socket.cpp:792
namespace f4m_1421cb610 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_writeFloat()
{
}
}   // namespace f4m_1421cb610

// @f4 0x1421cb610
// Scaleform::GFx::AS3::Instances::fl_net::Socket::writeInt   as3_obj_net_socket.cpp:811
namespace f4m_1421cb620 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_writeInt()
{
}
}   // namespace f4m_1421cb620

// @f4 0x1421cb620
// Scaleform::GFx::AS3::Instances::fl_net::Socket::writeMultiByte   as3_obj_net_socket.cpp:829
namespace f4m_1421cb630 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_writeMultiByte()
{
}
}   // namespace f4m_1421cb630

// @f4 0x1421cb660
// Scaleform::GFx::AS3::Instances::fl_net::Socket::writeShort   as3_obj_net_socket.cpp:887
namespace f4m_1421cb670 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_writeShort()
{
}
}   // namespace f4m_1421cb670

// @f4 0x1421cb670
// Scaleform::GFx::AS3::Instances::fl_net::Socket::writeUTF   as3_obj_net_socket.cpp:925
namespace f4m_1421cb680 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_writeUTF()
{
}
}   // namespace f4m_1421cb680

// @f4 0x1421cb680
// Scaleform::GFx::AS3::Instances::fl_net::Socket::writeUTFBytes   as3_obj_net_socket.cpp:950
namespace f4m_1421cb690 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_writeUTFBytes()
{
}
}   // namespace f4m_1421cb690

// @f4 0x1421cb690
// Scaleform::GFx::AS3::Instances::fl_net::Socket::writeUnsignedInt   as3_obj_net_socket.cpp:907
namespace f4m_1421cb6a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_writeUnsignedInt()
{
}
}   // namespace f4m_1421cb6a0

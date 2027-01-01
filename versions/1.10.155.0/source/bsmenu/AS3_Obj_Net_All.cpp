#include <stddef.h>
#include <string.h>
#include "scaleform/gfx/as3/as3_flashui.h"
#include "scaleform/gfx/as3/as3_marshalling.h"
#include "scaleform/gfx/as3/as3_movieroot.h"
#include "scaleform/gfx/as3/as3_traits.h"
#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/gfx/as3/as3_vm.h"
#include "scaleform/gfx/as3/obj/as3_obj_array.h"
#include "scaleform/gfx/as3/obj/as3_obj_boolean.h"
#include "scaleform/gfx/as3/obj/as3_obj_date.h"
#include "scaleform/gfx/as3/obj/as3_obj_function.h"
#include "scaleform/gfx/as3/obj/as3_obj_int.h"
#include "scaleform/gfx/as3/obj/as3_obj_number.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_string.h"
#include "scaleform/gfx/as3/obj/as3_obj_uint.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.h"
#include "scaleform/gfx/as3/obj/net/as3_obj_net_filefilter.h"
#include "scaleform/gfx/as3/obj/net/as3_obj_net_filereference.h"
#include "scaleform/gfx/as3/obj/net/as3_obj_net_filereferencelist.h"
#include "scaleform/gfx/as3/obj/net/as3_obj_net_idynamicpropertyoutput.h"
#include "scaleform/gfx/as3/obj/net/as3_obj_net_idynamicpropertywriter.h"
#include "scaleform/gfx/as3/obj/net/as3_obj_net_localconnection.h"
#include "scaleform/gfx/as3/obj/net/as3_obj_net_netconnection.h"
#include "scaleform/gfx/as3/obj/net/as3_obj_net_objectencoding.h"
#include "scaleform/gfx/as3/obj/net/as3_obj_net_responder.h"
#include "scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.h"
#include "scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.local.h"
#include "scaleform/gfx/as3/obj/net/as3_obj_net_sharedobjectflushstatus.h"
#include "scaleform/gfx/as3/obj/net/as3_obj_net_socket.h"
#include "scaleform/gfx/as3/obj/net/as3_obj_net_urlloader.h"
#include "scaleform/gfx/as3/obj/net/as3_obj_net_urlloaderdataformat.h"
#include "scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.h"
#include "scaleform/gfx/as3/obj/net/as3_obj_net_urlrequestheader.h"
#include "scaleform/gfx/as3/obj/net/as3_obj_net_urlrequestmethod.h"
#include "scaleform/gfx/as3/obj/net/as3_obj_net_urlstream.h"
#include "scaleform/gfx/as3/obj/net/as3_obj_net_urlvariables.h"
#include "scaleform/gfx/as3/obj/net/as3_obj_net_xmlsocket.h"
#include "scaleform/gfx/as3/obj/utils/as3_obj_utils_bytearray.h"
#include "scaleform/gfx/as3/obj/utils/as3_obj_utils_idatainput.h"
#include "scaleform/gfx/as3/obj/utils/as3_obj_utils_idataoutput.h"
#include "scaleform/gfx/gfx_asstring.h"
#include "scaleform/gfx/gfx_sharedobject.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_refcount.h"

#undef DELETE
#undef TEXT

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_net {

FileFilter::FileFilter(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> FileFilter::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) FileFilter(vm, AS3::fl_net::FileFilterCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_net::FileFilterCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_net {

const TypeInfo *FileFilter_tit[9] = {
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
};

const ThunkInfo FileFilter_ti[6] = {
    {&ThunkInfo::EmptyFunc, &FileFilter_tit[0], "description", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &FileFilter_tit[1], "description", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &FileFilter_tit[3], "extension", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &FileFilter_tit[4], "extension", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &FileFilter_tit[6], "macType", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &FileFilter_tit[7], "macType", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
};

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_net {

const TypeInfo FileFilterTI = {
    TypeInfo::CompileTime | TypeInfo::Final | TypeInfo::NotImplemented,
    sizeof(ClassTraits::fl_net::FileFilter::InstanceType),
    0, 0, 6, 0,
    "FileFilter", "flash.net", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo FileFilterCI = {
    &FileFilterTI,
    ClassTraits::fl_net::FileFilter::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_net::FileFilter_ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_net {

FileReference::FileReference(VM &vm, const ClassInfo &ci) : fl_events::EventDispatcher(vm, ci) {}

Pickable<Traits> FileReference::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) FileReference(vm, AS3::fl_net::FileReferenceCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_net::FileReferenceCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_net {

const TypeInfo *FileReference_tit[19] = {
    &AS3::fl::DateTI,
    &AS3::fl::StringTI,
    &AS3::fl::StringTI,
    &AS3::fl::DateTI,
    &AS3::fl::StringTI,
    &AS3::fl::NumberTI,
    &AS3::fl::StringTI,
    &AS3::fl::BooleanTI, &AS3::fl::ArrayTI,
    NULL,
    NULL, &AS3::fl_net::URLRequestTI, &AS3::fl::StringTI,
    NULL, &AS3::fl_net::URLRequestTI, &AS3::fl::StringTI, &AS3::fl::BooleanTI,
    NULL, &AS3::fl_net::URLRequestTI,
};

const Abc::ConstValue FileReference_dva[3] = {
    {Abc::CONSTANT_Null, 0}, {Abc::CONSTANT_Utf8, 10}, {Abc::CONSTANT_False, 0},
};

const ThunkInfo FileReference_ti[12] = {
    {&ThunkInfo::EmptyFunc, &FileReference_tit[0], "creationDate", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &FileReference_tit[1], "creator", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &FileReference_tit[2], "extension", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &FileReference_tit[3], "modificationDate", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &FileReference_tit[4], "name", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &FileReference_tit[5], "size", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &FileReference_tit[6], "type", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &FileReference_tit[7], "browse", NULL, Abc::NS_Public, CT_Method, 0, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &FileReference_tit[9], "cancel", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &FileReference_tit[10], "download", NULL, Abc::NS_Public, CT_Method, 1, 2, 0, 1, &FileReference_dva[0]},
    {&ThunkInfo::EmptyFunc, &FileReference_tit[13], "upload", NULL, Abc::NS_Public, CT_Method, 1, 3, 0, 2, &FileReference_dva[1]},
    {&ThunkInfo::EmptyFunc, &FileReference_tit[17], "uploadUnencoded", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
};

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_net {

const TypeInfo FileReferenceTI = {
    TypeInfo::CompileTime | TypeInfo::NotImplemented,
    sizeof(ClassTraits::fl_net::FileReference::InstanceType),
    0, 0, 12, 0,
    "FileReference", "flash.net", &AS3::fl_events::EventDispatcherTI,
    TypeInfo::None
};

const ClassInfo FileReferenceCI = {
    &FileReferenceTI,
    ClassTraits::fl_net::FileReference::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_net::FileReference_ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_net {

FileReferenceList::FileReferenceList(VM &vm, const ClassInfo &ci) : fl_events::EventDispatcher(vm, ci) {}

Pickable<Traits> FileReferenceList::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) FileReferenceList(vm, AS3::fl_net::FileReferenceListCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_net::FileReferenceListCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_net {

const TypeInfo *FileReferenceList_tit[3] = {
    &AS3::fl::ArrayTI,
    &AS3::fl::BooleanTI, &AS3::fl::ArrayTI,
};

const ThunkInfo FileReferenceList_ti[2] = {
    {&ThunkInfo::EmptyFunc, &FileReferenceList_tit[0], "fileList", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &FileReferenceList_tit[1], "browse", NULL, Abc::NS_Public, CT_Method, 0, 1, 0, 0, NULL},
};

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_net {

const TypeInfo FileReferenceListTI = {
    TypeInfo::CompileTime | TypeInfo::NotImplemented,
    sizeof(ClassTraits::fl_net::FileReferenceList::InstanceType),
    0, 0, 2, 0,
    "FileReferenceList", "flash.net", &AS3::fl_events::EventDispatcherTI,
    TypeInfo::None
};

const ClassInfo FileReferenceListCI = {
    &FileReferenceListTI,
    ClassTraits::fl_net::FileReferenceList::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_net::FileReferenceList_ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_net {

IDynamicPropertyOutput::IDynamicPropertyOutput(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> IDynamicPropertyOutput::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) IDynamicPropertyOutput(vm, AS3::fl_net::IDynamicPropertyOutputCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_net::IDynamicPropertyOutputCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_net {

const TypeInfo *IDynamicPropertyOutput_tit[3] = {
    NULL, &AS3::fl::StringTI, NULL,
};

const ThunkInfo IDynamicPropertyOutput_ti[1] = {
    {&ThunkInfo::EmptyFunc, &IDynamicPropertyOutput_tit[0], "writeDynamicProperty", "flash.net:IDynamicPropertyOutput", Abc::NS_Public,
     CT_Method, 2, 2, 0, 0, NULL},
};

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_net {

const TypeInfo IDynamicPropertyOutputTI = {
    TypeInfo::CompileTime | TypeInfo::TypeInterface,
    sizeof(ClassTraits::fl_net::IDynamicPropertyOutput::InstanceType),
    0, 0, 1, 0,
    "IDynamicPropertyOutput", "flash.net", NULL,
    TypeInfo::None
};

const ClassInfo IDynamicPropertyOutputCI = {
    &IDynamicPropertyOutputTI,
    ClassTraits::fl_net::IDynamicPropertyOutput::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_net::IDynamicPropertyOutput_ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_net {

IDynamicPropertyWriter::IDynamicPropertyWriter(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> IDynamicPropertyWriter::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) IDynamicPropertyWriter(vm, AS3::fl_net::IDynamicPropertyWriterCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_net::IDynamicPropertyWriterCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_net {

const TypeInfo *IDynamicPropertyWriter_tit[3] = {
    NULL, &AS3::fl::ObjectTI, &AS3::fl_net::IDynamicPropertyOutputTI,
};

const ThunkInfo IDynamicPropertyWriter_ti[1] = {
    {&ThunkInfo::EmptyFunc, &IDynamicPropertyWriter_tit[0], "writeDynamicProperties", "flash.net:IDynamicPropertyWriter", Abc::NS_Public,
     CT_Method, 2, 2, 0, 0, NULL},
};

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_net {

const TypeInfo IDynamicPropertyWriterTI = {
    TypeInfo::CompileTime | TypeInfo::TypeInterface,
    sizeof(ClassTraits::fl_net::IDynamicPropertyWriter::InstanceType),
    0, 0, 1, 0,
    "IDynamicPropertyWriter", "flash.net", NULL,
    TypeInfo::None
};

const ClassInfo IDynamicPropertyWriterCI = {
    &IDynamicPropertyWriterTI,
    ClassTraits::fl_net::IDynamicPropertyWriter::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_net::IDynamicPropertyWriter_ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_net {

LocalConnection::LocalConnection(VM &vm, const ClassInfo &ci) : fl_events::EventDispatcher(vm, ci) {}

Pickable<Traits> LocalConnection::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) LocalConnection(vm, AS3::fl_net::LocalConnectionCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_net::LocalConnectionCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_net {

const TypeInfo *LocalConnection_tit[12] = {
    &AS3::fl::ObjectTI,
    NULL, &AS3::fl::ObjectTI,
    &AS3::fl::StringTI,
    NULL,
    NULL,
    NULL,
    NULL, &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI, &AS3::fl::StringTI,
};

const ThunkInfo LocalConnection_ti[8] = {
    {&ThunkInfo::EmptyFunc, &LocalConnection_tit[0], "client", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &LocalConnection_tit[1], "client", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &LocalConnection_tit[3], "domain", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &LocalConnection_tit[4], "allowDomain", NULL, Abc::NS_Public, CT_Method, 0, SF_AS3_VARARGNUM, 1, 0, NULL},
    {&ThunkInfo::EmptyFunc, &LocalConnection_tit[5], "allowInsecureDomain", NULL, Abc::NS_Public, CT_Method, 0, SF_AS3_VARARGNUM, 1, 0,
     NULL},
    {&ThunkInfo::EmptyFunc, &LocalConnection_tit[6], "close", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &LocalConnection_tit[7], "connect", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &LocalConnection_tit[9], "send", NULL, Abc::NS_Public, CT_Method, 0, SF_AS3_VARARGNUM, 1, 0, NULL},
};

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_net {

const TypeInfo LocalConnectionTI = {
    TypeInfo::CompileTime | TypeInfo::NotImplemented,
    sizeof(ClassTraits::fl_net::LocalConnection::InstanceType),
    0, 0, 8, 0,
    "LocalConnection", "flash.net", &AS3::fl_events::EventDispatcherTI,
    TypeInfo::None
};

const ClassInfo LocalConnectionCI = {
    &LocalConnectionTI,
    ClassTraits::fl_net::LocalConnection::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_net::LocalConnection_ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace Impl {

template <>
Value GetMethodDefArg<Instances::fl_net::NetConnection, 11, 2, const Value &>(StringManager &) {
    return Value::GetNull();
}

}}}}  // namespace Scaleform::GFx::AS3::Impl

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_net::NetConnection, Instances::fl_net::NetConnection::mid_clientGet, SPtr<Instances::fl::Object>>
    TFunc_Instances_NetConnection_clientGet;
typedef ThunkFunc1<Instances::fl_net::NetConnection, Instances::fl_net::NetConnection::mid_clientSet, const Value, const Value &>
    TFunc_Instances_NetConnection_clientSet;
typedef ThunkFunc0<Instances::fl_net::NetConnection, Instances::fl_net::NetConnection::mid_connectedGet, bool>
    TFunc_Instances_NetConnection_connectedGet;
typedef ThunkFunc0<Instances::fl_net::NetConnection, Instances::fl_net::NetConnection::mid_connectedProxyTypeGet, ASString>
    TFunc_Instances_NetConnection_connectedProxyTypeGet;
typedef ThunkFunc1<Instances::fl_net::NetConnection, Instances::fl_net::NetConnection::mid_defaultObjectEncodingSet, const Value,
                    unsigned long> TFunc_Instances_NetConnection_defaultObjectEncodingSet;
typedef ThunkFunc0<Instances::fl_net::NetConnection, Instances::fl_net::NetConnection::mid_objectEncodingGet, unsigned long>
    TFunc_Instances_NetConnection_objectEncodingGet;
typedef ThunkFunc1<Instances::fl_net::NetConnection, Instances::fl_net::NetConnection::mid_objectEncodingSet, const Value, unsigned long>
    TFunc_Instances_NetConnection_objectEncodingSet;
typedef ThunkFunc0<Instances::fl_net::NetConnection, Instances::fl_net::NetConnection::mid_proxyTypeGet, ASString>
    TFunc_Instances_NetConnection_proxyTypeGet;
typedef ThunkFunc1<Instances::fl_net::NetConnection, Instances::fl_net::NetConnection::mid_proxyTypeSet, const Value, const ASString &>
    TFunc_Instances_NetConnection_proxyTypeSet;
typedef ThunkFunc0<Instances::fl_net::NetConnection, Instances::fl_net::NetConnection::mid_uriGet, ASString>
    TFunc_Instances_NetConnection_uriGet;
typedef ThunkFunc0<Instances::fl_net::NetConnection, Instances::fl_net::NetConnection::mid_usingTLSGet, bool>
    TFunc_Instances_NetConnection_usingTLSGet;
typedef ThunkFunc3<Instances::fl_net::NetConnection, Instances::fl_net::NetConnection::mid_addHeader, const Value, const ASString &,
                    bool, const Value &> TFunc_Instances_NetConnection_addHeader;
typedef ThunkFunc2<Instances::fl_net::NetConnection, Instances::fl_net::NetConnection::mid_call, Value, unsigned int, const Value *>
    TFunc_Instances_NetConnection_call;
typedef ThunkFunc0<Instances::fl_net::NetConnection, Instances::fl_net::NetConnection::mid_close, const Value>
    TFunc_Instances_NetConnection_close;
typedef ThunkFunc2<Instances::fl_net::NetConnection, Instances::fl_net::NetConnection::mid_connect, Value, unsigned int, const Value *>
    TFunc_Instances_NetConnection_connect;

template <> const TFunc_Instances_NetConnection_clientGet::TMethod TFunc_Instances_NetConnection_clientGet::Method
    = &Instances::fl_net::NetConnection::clientGet;
template <> const TFunc_Instances_NetConnection_clientSet::TMethod TFunc_Instances_NetConnection_clientSet::Method
    = &Instances::fl_net::NetConnection::clientSet;
template <> const TFunc_Instances_NetConnection_connectedGet::TMethod TFunc_Instances_NetConnection_connectedGet::Method
    = &Instances::fl_net::NetConnection::connectedGet;
template <> const TFunc_Instances_NetConnection_connectedProxyTypeGet::TMethod TFunc_Instances_NetConnection_connectedProxyTypeGet::Method
    = &Instances::fl_net::NetConnection::connectedProxyTypeGet;
template <> const TFunc_Instances_NetConnection_defaultObjectEncodingSet::TMethod TFunc_Instances_NetConnection_defaultObjectEncodingSet::Method
    = &Instances::fl_net::NetConnection::defaultObjectEncodingSet;
template <> const TFunc_Instances_NetConnection_objectEncodingGet::TMethod TFunc_Instances_NetConnection_objectEncodingGet::Method
    = &Instances::fl_net::NetConnection::objectEncodingGet;
template <> const TFunc_Instances_NetConnection_objectEncodingSet::TMethod TFunc_Instances_NetConnection_objectEncodingSet::Method
    = &Instances::fl_net::NetConnection::objectEncodingSet;
template <> const TFunc_Instances_NetConnection_proxyTypeGet::TMethod TFunc_Instances_NetConnection_proxyTypeGet::Method
    = &Instances::fl_net::NetConnection::proxyTypeGet;
template <> const TFunc_Instances_NetConnection_proxyTypeSet::TMethod TFunc_Instances_NetConnection_proxyTypeSet::Method
    = &Instances::fl_net::NetConnection::proxyTypeSet;
template <> const TFunc_Instances_NetConnection_uriGet::TMethod TFunc_Instances_NetConnection_uriGet::Method
    = &Instances::fl_net::NetConnection::uriGet;
template <> const TFunc_Instances_NetConnection_usingTLSGet::TMethod TFunc_Instances_NetConnection_usingTLSGet::Method
    = &Instances::fl_net::NetConnection::usingTLSGet;
template <> const TFunc_Instances_NetConnection_addHeader::TMethod TFunc_Instances_NetConnection_addHeader::Method
    = &Instances::fl_net::NetConnection::addHeader;
template <> const TFunc_Instances_NetConnection_call::TMethod TFunc_Instances_NetConnection_call::Method
    = &Instances::fl_net::NetConnection::call;
template <> const TFunc_Instances_NetConnection_close::TMethod TFunc_Instances_NetConnection_close::Method
    = &Instances::fl_net::NetConnection::close;
template <> const TFunc_Instances_NetConnection_connect::TMethod TFunc_Instances_NetConnection_connect::Method
    = &Instances::fl_net::NetConnection::connect;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_net {

NetConnection::NetConnection(InstanceTraits::Traits &t) : EventDispatcher(t) {}

void NetConnection::clientGet(SPtr<fl::Object> &) {
    WARN_NOT_IMPLEMENTED("instance::NetConnection::clientGet");
}

void NetConnection::clientSet(const Value &, const Value &) {
    WARN_NOT_IMPLEMENTED("instance::NetConnection::clientSet");
}

void NetConnection::connectedGet(bool &) {
    WARN_NOT_IMPLEMENTED("instance::NetConnection::connectedGet");
}

void NetConnection::connectedProxyTypeGet(ASString &) {
    WARN_NOT_IMPLEMENTED("instance::NetConnection::connectedProxyTypeGet");
}

void NetConnection::defaultObjectEncodingSet(const Value &, unsigned long) {
    WARN_NOT_IMPLEMENTED("instance::NetConnection::defaultObjectEncodingSet");
}

void NetConnection::objectEncodingGet(unsigned long &) {
    WARN_NOT_IMPLEMENTED("instance::NetConnection::objectEncodingGet");
}

void NetConnection::objectEncodingSet(const Value &, unsigned long) {
    WARN_NOT_IMPLEMENTED("instance::NetConnection::objectEncodingSet");
}

void NetConnection::proxyTypeGet(ASString &) {
    WARN_NOT_IMPLEMENTED("instance::NetConnection::proxyTypeGet");
}

void NetConnection::proxyTypeSet(const Value &, const ASString &) {
    WARN_NOT_IMPLEMENTED("instance::NetConnection::proxyTypeSet");
}

void NetConnection::uriGet(ASString &) {
    WARN_NOT_IMPLEMENTED("instance::NetConnection::uriGet");
}

void NetConnection::usingTLSGet(bool &) {
    WARN_NOT_IMPLEMENTED("instance::NetConnection::usingTLSGet");
}

void NetConnection::addHeader(const Value &, const ASString &, bool, const Value &) {
    WARN_NOT_IMPLEMENTED("instance::NetConnection::addHeader");
}

void NetConnection::call(Value &, unsigned int, const Value *const) {
    WARN_NOT_IMPLEMENTED("instance::NetConnection::call");
}

void NetConnection::close(const Value &) {
    WARN_NOT_IMPLEMENTED("instance::NetConnection::close");
}

void NetConnection::connect(Value &, unsigned int, const Value *const) {
    WARN_NOT_IMPLEMENTED("instance::NetConnection::connect");
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_net {

const TypeInfo *NetConnection::tit[25] = {
    &AS3::fl::ObjectTI,
    NULL, &AS3::fl::ObjectTI,
    &AS3::fl::BooleanTI,
    &AS3::fl::StringTI,
    NULL, &AS3::fl::uintTI,
    &AS3::fl::uintTI,
    NULL, &AS3::fl::uintTI,
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
    &AS3::fl::StringTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::StringTI, &AS3::fl::BooleanTI, &AS3::fl::ObjectTI,
    NULL, &AS3::fl::StringTI, &AS3::fl_net::ResponderTI,
    NULL,
    NULL, &AS3::fl::StringTI,
};

const ThunkInfo NetConnection::ti[15] = {
    {TFunc_Instances_NetConnection_clientGet::Func, &NetConnection::tit[0], "client", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_NetConnection_clientSet::Func, &NetConnection::tit[1], "client", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_NetConnection_connectedGet::Func, &NetConnection::tit[3], "connected", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_NetConnection_connectedProxyTypeGet::Func, &NetConnection::tit[4], "connectedProxyType", NULL, Abc::NS_Public,
     CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_NetConnection_defaultObjectEncodingSet::Func, &NetConnection::tit[5], "defaultObjectEncoding", NULL, Abc::NS_Public,
     CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_NetConnection_objectEncodingGet::Func, &NetConnection::tit[7], "objectEncoding", NULL, Abc::NS_Public, CT_Get, 0, 0,
     0, 0, NULL},
    {TFunc_Instances_NetConnection_objectEncodingSet::Func, &NetConnection::tit[8], "objectEncoding", NULL, Abc::NS_Public, CT_Set, 1, 1,
     0, 0, NULL},
    {TFunc_Instances_NetConnection_proxyTypeGet::Func, &NetConnection::tit[10], "proxyType", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_NetConnection_proxyTypeSet::Func, &NetConnection::tit[11], "proxyType", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0,
     NULL},
    {TFunc_Instances_NetConnection_uriGet::Func, &NetConnection::tit[13], "uri", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_NetConnection_usingTLSGet::Func, &NetConnection::tit[14], "usingTLS", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_NetConnection_addHeader::Func, &NetConnection::tit[15], "addHeader", NULL, Abc::NS_Public, CT_Method, 1, 3, 0, 0,
     NULL},
    {TFunc_Instances_NetConnection_call::Func, &NetConnection::tit[19], "call", NULL, Abc::NS_Public, CT_Method, 0, SF_AS3_VARARGNUM, 1,
     0, NULL},
    {TFunc_Instances_NetConnection_close::Func, &NetConnection::tit[22], "close", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_NetConnection_connect::Func, &NetConnection::tit[23], "connect", NULL, Abc::NS_Public, CT_Method, 0,
     SF_AS3_VARARGNUM, 1, 0, NULL},
};

NetConnection::NetConnection(VM &vm, const ClassInfo &ci) : fl_events::EventDispatcher(vm, ci) {}

void NetConnection::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<NetConnection &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_net {

NetConnection::NetConnection(VM &vm, const ClassInfo &ci) : fl_events::EventDispatcher(vm, ci) {}

Pickable<Traits> NetConnection::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) NetConnection(vm, AS3::fl_net::NetConnectionCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_net::NetConnectionCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_net {

const TypeInfo NetConnectionTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_net::NetConnection::InstanceType),
    0, 0, 15, 0,
    "NetConnection", "flash.net", &AS3::fl_events::EventDispatcherTI,
    TypeInfo::None
};

const ClassInfo NetConnectionCI = {
    &NetConnectionTI,
    ClassTraits::fl_net::NetConnection::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_net::NetConnection::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_net {

ObjectEncoding::ObjectEncoding(ClassTraits::Traits &t) :
    Class(t), AMF0(0), AMF3(3), DEFAULT(3) {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_net {

const MemberInfo ObjectEncoding::mi[3] = {
    {"AMF0", NULL, offsetof(Classes::fl_net::ObjectEncoding, AMF0), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"AMF3", NULL, offsetof(Classes::fl_net::ObjectEncoding, AMF3), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"DEFAULT", NULL, offsetof(Classes::fl_net::ObjectEncoding, DEFAULT), Abc::NS_Public, SlotInfo::BT_UInt, 1},
};

ObjectEncoding::ObjectEncoding(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> ObjectEncoding::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) ObjectEncoding(vm, AS3::fl_net::ObjectEncodingCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_net::ObjectEncodingCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_net {

const TypeInfo *ObjectEncoding_tit[2] = {
    NULL, &AS3::fl_net::IDynamicPropertyWriterTI,
};

const ThunkInfo ObjectEncoding_ti[1] = {
    {&ThunkInfo::EmptyFunc, &ObjectEncoding_tit[0], "dynamicPropertyWriter", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
};

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_net {

const TypeInfo ObjectEncodingTI = {
    TypeInfo::CompileTime | TypeInfo::Final | TypeInfo::NotImplemented,
    sizeof(ClassTraits::fl_net::ObjectEncoding::InstanceType),
    0, 3, 1, 0,
    "ObjectEncoding", "flash.net", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo ObjectEncodingCI = {
    &ObjectEncodingTI,
    ClassTraits::fl_net::ObjectEncoding::MakeClassTraits,
    NULL,
    ClassTraits::fl_net::ObjectEncoding::mi,
    InstanceTraits::fl_net::ObjectEncoding_ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_net {

Responder::Responder(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> Responder::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) Responder(vm, AS3::fl_net::ResponderCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_net::ResponderCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_net {

const TypeInfo ResponderTI = {
    TypeInfo::CompileTime | TypeInfo::NotImplemented,
    sizeof(ClassTraits::fl_net::Responder::InstanceType),
    0, 0, 0, 0,
    "Responder", "flash.net", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo ResponderCI = {
    &ResponderTI,
    ClassTraits::fl_net::Responder::MakeClassTraits,
    NULL,
    NULL,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_net

namespace Scaleform { namespace GFx { namespace AS3 {

ASSharedObjectLoader::ASSharedObjectLoader(VM *apVM, Instances::fl::Object *apObject) : pVM(apVM), pData(apObject), bArrayIsTop(false) {}

void ASSharedObjectLoader::PopArray() {
    PopObject();
}

void ASSharedObjectLoader::End() {}

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Impl {

template <>
ASString GetMethodDefArg<Instances::fl_net::SharedObject, 10, 1, const ASString &>(StringManager &sm) {
    return sm.CreateConstString("null", 4);
}

template <>
Value GetMethodDefArg<Instances::fl_net::SharedObject, 14, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
ASString GetMethodDefArg<Classes::fl_net::SharedObject, 0, 1, const ASString &>(StringManager &sm) {
    return sm.CreateConstString("null", 4);
}

template <>
ASString GetMethodDefArg<Classes::fl_net::SharedObject, 1, 1, const ASString &>(StringManager &sm) {
    return sm.CreateConstString("null", 4);
}

template <>
Value GetMethodDefArg<Classes::fl_net::SharedObject, 1, 2, const Value &>(StringManager &) {
    return Value(false);
}

}}}}  // namespace Scaleform::GFx::AS3::Impl

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_net::SharedObject, Instances::fl_net::SharedObject::mid_clientGet, SPtr<Instances::fl::Object>>
    TFunc_Instances_SharedObject_clientGet;
typedef ThunkFunc1<Instances::fl_net::SharedObject, Instances::fl_net::SharedObject::mid_clientSet, const Value, const Value &>
    TFunc_Instances_SharedObject_clientSet;
typedef ThunkFunc0<Instances::fl_net::SharedObject, Instances::fl_net::SharedObject::mid_dataGet, SPtr<Instances::fl::Object>>
    TFunc_Instances_SharedObject_dataGet;
typedef ThunkFunc1<Instances::fl_net::SharedObject, Instances::fl_net::SharedObject::mid_defaultObjectEncodingSet, const Value,
                    unsigned long> TFunc_Instances_SharedObject_defaultObjectEncodingSet;
typedef ThunkFunc1<Instances::fl_net::SharedObject, Instances::fl_net::SharedObject::mid_fpsSet, const Value, double>
    TFunc_Instances_SharedObject_fpsSet;
typedef ThunkFunc0<Instances::fl_net::SharedObject, Instances::fl_net::SharedObject::mid_objectEncodingGet, unsigned long>
    TFunc_Instances_SharedObject_objectEncodingGet;
typedef ThunkFunc1<Instances::fl_net::SharedObject, Instances::fl_net::SharedObject::mid_objectEncodingSet, const Value, unsigned long>
    TFunc_Instances_SharedObject_objectEncodingSet;
typedef ThunkFunc0<Instances::fl_net::SharedObject, Instances::fl_net::SharedObject::mid_sizeGet, unsigned long>
    TFunc_Instances_SharedObject_sizeGet;
typedef ThunkFunc0<Instances::fl_net::SharedObject, Instances::fl_net::SharedObject::mid_clear, const Value>
    TFunc_Instances_SharedObject_clear;
typedef ThunkFunc0<Instances::fl_net::SharedObject, Instances::fl_net::SharedObject::mid_close, const Value>
    TFunc_Instances_SharedObject_close;
typedef ThunkFunc2<Instances::fl_net::SharedObject, Instances::fl_net::SharedObject::mid_connect, const Value,
                    Instances::fl_net::NetConnection *, const ASString &> TFunc_Instances_SharedObject_connect;
typedef ThunkFunc1<Instances::fl_net::SharedObject, Instances::fl_net::SharedObject::mid_flush, ASString, long>
    TFunc_Instances_SharedObject_flush;
typedef ThunkFunc2<Instances::fl_net::SharedObject, Instances::fl_net::SharedObject::mid_send, Value, unsigned int, const Value *>
    TFunc_Instances_SharedObject_send;
typedef ThunkFunc1<Instances::fl_net::SharedObject, Instances::fl_net::SharedObject::mid_setDirty, const Value, const ASString &>
    TFunc_Instances_SharedObject_setDirty;
typedef ThunkFunc2<Instances::fl_net::SharedObject, Instances::fl_net::SharedObject::mid_setProperty, const Value, const ASString &,
                    const Value &> TFunc_Instances_SharedObject_setProperty;

template <> const TFunc_Instances_SharedObject_clientGet::TMethod TFunc_Instances_SharedObject_clientGet::Method
    = &Instances::fl_net::SharedObject::clientGet;
template <> const TFunc_Instances_SharedObject_clientSet::TMethod TFunc_Instances_SharedObject_clientSet::Method
    = &Instances::fl_net::SharedObject::clientSet;
template <> const TFunc_Instances_SharedObject_dataGet::TMethod TFunc_Instances_SharedObject_dataGet::Method
    = &Instances::fl_net::SharedObject::dataGet;
template <> const TFunc_Instances_SharedObject_defaultObjectEncodingSet::TMethod TFunc_Instances_SharedObject_defaultObjectEncodingSet::Method
    = &Instances::fl_net::SharedObject::defaultObjectEncodingSet;
template <> const TFunc_Instances_SharedObject_fpsSet::TMethod TFunc_Instances_SharedObject_fpsSet::Method
    = &Instances::fl_net::SharedObject::fpsSet;
template <> const TFunc_Instances_SharedObject_objectEncodingGet::TMethod TFunc_Instances_SharedObject_objectEncodingGet::Method
    = &Instances::fl_net::SharedObject::objectEncodingGet;
template <> const TFunc_Instances_SharedObject_objectEncodingSet::TMethod TFunc_Instances_SharedObject_objectEncodingSet::Method
    = &Instances::fl_net::SharedObject::objectEncodingSet;
template <> const TFunc_Instances_SharedObject_sizeGet::TMethod TFunc_Instances_SharedObject_sizeGet::Method
    = &Instances::fl_net::SharedObject::sizeGet;
template <> const TFunc_Instances_SharedObject_clear::TMethod TFunc_Instances_SharedObject_clear::Method
    = &Instances::fl_net::SharedObject::clear;
template <> const TFunc_Instances_SharedObject_close::TMethod TFunc_Instances_SharedObject_close::Method
    = &Instances::fl_net::SharedObject::close;
template <> const TFunc_Instances_SharedObject_connect::TMethod TFunc_Instances_SharedObject_connect::Method
    = &Instances::fl_net::SharedObject::connect;
template <> const TFunc_Instances_SharedObject_flush::TMethod TFunc_Instances_SharedObject_flush::Method
    = &Instances::fl_net::SharedObject::flush;
template <> const TFunc_Instances_SharedObject_send::TMethod TFunc_Instances_SharedObject_send::Method
    = &Instances::fl_net::SharedObject::send;
template <> const TFunc_Instances_SharedObject_setDirty::TMethod TFunc_Instances_SharedObject_setDirty::Method
    = &Instances::fl_net::SharedObject::setDirty;
template <> const TFunc_Instances_SharedObject_setProperty::TMethod TFunc_Instances_SharedObject_setProperty::Method
    = &Instances::fl_net::SharedObject::setProperty;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_net {

SharedObject::SharedObject(InstanceTraits::Traits &t) : EventDispatcher(t) {}

void SharedObject::clientGet(SPtr<fl::Object> &) {
    WARN_NOT_IMPLEMENTED("instance::SharedObject::clientGet");
}

void SharedObject::clientSet(const Value &, const Value &) {
    WARN_NOT_IMPLEMENTED("instance::SharedObject::clientSet");
}

void SharedObject::dataGet(SPtr<fl::Object> &result) {
    result = DataObj;
}

void SharedObject::defaultObjectEncodingSet(const Value &, unsigned long) {
    WARN_NOT_IMPLEMENTED("instance::SharedObject::defaultObjectEncodingSet");
}

void SharedObject::fpsSet(const Value &, double) {
    WARN_NOT_IMPLEMENTED("instance::SharedObject::fpsSet");
}

void SharedObject::objectEncodingGet(unsigned long &) {
    WARN_NOT_IMPLEMENTED("instance::SharedObject::objectEncodingGet");
}

void SharedObject::objectEncodingSet(const Value &, unsigned long) {
    WARN_NOT_IMPLEMENTED("instance::SharedObject::objectEncodingSet");
}

void SharedObject::sizeGet(unsigned long &) {
    WARN_NOT_IMPLEMENTED("instance::SharedObject::sizeGet");
}

void SharedObject::clear(const Value &) {
    WARN_NOT_IMPLEMENTED("instance::SharedObject::clear");
}

void SharedObject::close(const Value &) {
    WARN_NOT_IMPLEMENTED("instance::SharedObject::close");
}

void SharedObject::connect(const Value &, NetConnection *, const ASString &) {
    WARN_NOT_IMPLEMENTED("instance::SharedObject::connect");
}

void SharedObject::send(Value &, unsigned int, const Value *const) {
    WARN_NOT_IMPLEMENTED("instance::SharedObject::send");
}

void SharedObject::setDirty(const Value &, const ASString &) {
    WARN_NOT_IMPLEMENTED("instance::SharedObject::setDirty");
}

void SharedObject::setProperty(const Value &, const ASString &, const Value &) {
    WARN_NOT_IMPLEMENTED("instance::SharedObject::setProperty");
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_net {

const TypeInfo *SharedObject::tit[25] = {
    &AS3::fl::ObjectTI,
    NULL, &AS3::fl::ObjectTI,
    &AS3::fl::ObjectTI,
    NULL, &AS3::fl::uintTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::uintTI,
    NULL, &AS3::fl::uintTI,
    &AS3::fl::uintTI,
    NULL,
    NULL,
    NULL, &AS3::fl_net::NetConnectionTI, &AS3::fl::StringTI,
    &AS3::fl::StringTI, &AS3::fl::int_TI,
    NULL,
    NULL, &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI, &AS3::fl::ObjectTI,
};

const Abc::ConstValue SharedObject::dva[1] = {
    {Abc::CONSTANT_Null, 0},
};

const ThunkInfo SharedObject::ti[15] = {
    {TFunc_Instances_SharedObject_clientGet::Func, &SharedObject::tit[0], "client", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_SharedObject_clientSet::Func, &SharedObject::tit[1], "client", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_SharedObject_dataGet::Func, &SharedObject::tit[3], "data", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_SharedObject_defaultObjectEncodingSet::Func, &SharedObject::tit[4], "defaultObjectEncoding", NULL, Abc::NS_Public,
     CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_SharedObject_fpsSet::Func, &SharedObject::tit[6], "fps", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_SharedObject_objectEncodingGet::Func, &SharedObject::tit[8], "objectEncoding", NULL, Abc::NS_Public, CT_Get, 0, 0,
     0, 0, NULL},
    {TFunc_Instances_SharedObject_objectEncodingSet::Func, &SharedObject::tit[9], "objectEncoding", NULL, Abc::NS_Public, CT_Set, 1, 1,
     0, 0, NULL},
    {TFunc_Instances_SharedObject_sizeGet::Func, &SharedObject::tit[11], "size", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_SharedObject_clear::Func, &SharedObject::tit[12], "clear", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_SharedObject_close::Func, &SharedObject::tit[13], "close", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_SharedObject_connect::Func, &SharedObject::tit[14], "connect", NULL, Abc::NS_Public, CT_Method, 1, 2, 0, 1,
     &SharedObject::dva[0]},
    {TFunc_Instances_SharedObject_flush::Func, &SharedObject::tit[17], "flush", NULL, Abc::NS_Public, CT_Method, 0, 1, 0, 0, NULL},
    {TFunc_Instances_SharedObject_send::Func, &SharedObject::tit[19], "send", NULL, Abc::NS_Public, CT_Method, 0, SF_AS3_VARARGNUM, 1, 0,
     NULL},
    {TFunc_Instances_SharedObject_setDirty::Func, &SharedObject::tit[20], "setDirty", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_SharedObject_setProperty::Func, &SharedObject::tit[22], "setProperty", NULL, Abc::NS_Public, CT_Method, 1, 2, 0, 0,
     NULL},
};

SharedObject::SharedObject(VM &vm, const ClassInfo &ci) : fl_events::EventDispatcher(vm, ci) {}

void SharedObject::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<SharedObject &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_net {

SharedObject::SharedObject(ClassTraits::Traits &t) :
    Class(t), SharedObjects(Scaleform::GFx::ASStringHash<SPtr<Instances::fl_net::SharedObject> >(0)) {
}

void SharedObject::getRemote(SPtr<Instances::fl_net::SharedObject> &, const ASString &, const ASString &, const Value &, bool) {
    WARN_NOT_IMPLEMENTED("class_::SharedObject::getRemote");
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_net

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc3<Classes::fl_net::SharedObject, Classes::fl_net::SharedObject::mid_getLocal, SPtr<Instances::fl_net::SharedObject>,
                    const ASString &, const ASString &, bool> TFunc_Classes_SharedObject_getLocal;
typedef ThunkFunc4<Classes::fl_net::SharedObject, Classes::fl_net::SharedObject::mid_getRemote, SPtr<Instances::fl_net::SharedObject>,
                    const ASString &, const ASString &, const Value &, bool> TFunc_Classes_SharedObject_getRemote;

template <> const TFunc_Classes_SharedObject_getLocal::TMethod TFunc_Classes_SharedObject_getLocal::Method
    = &Classes::fl_net::SharedObject::getLocal;
template <> const TFunc_Classes_SharedObject_getRemote::TMethod TFunc_Classes_SharedObject_getRemote::Method
    = &Classes::fl_net::SharedObject::getRemote;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_net {

const TypeInfo *SharedObject::tit[9] = {
    &AS3::fl_net::SharedObjectTI, &AS3::fl::StringTI, &AS3::fl::StringTI, &AS3::fl::BooleanTI,
    &AS3::fl_net::SharedObjectTI, &AS3::fl::StringTI, &AS3::fl::StringTI, &AS3::fl::ObjectTI, &AS3::fl::BooleanTI,
};

const Abc::ConstValue SharedObject::dva[5] = {
    {Abc::CONSTANT_Null, 0}, {Abc::CONSTANT_False, 0}, {Abc::CONSTANT_Null, 0}, {Abc::CONSTANT_Undefined, 0}, {Abc::CONSTANT_False, 0},
};

const ThunkInfo SharedObject::ti[2] = {
    {TFunc_Classes_SharedObject_getLocal::Func, &SharedObject::tit[0], "getLocal", NULL, Abc::NS_Public, CT_Method, 1, 3, 0, 2,
     &SharedObject::dva[0]},
    {TFunc_Classes_SharedObject_getRemote::Func, &SharedObject::tit[4], "getRemote", NULL, Abc::NS_Public, CT_Method, 1, 4, 0, 3,
     &SharedObject::dva[2]},
};

SharedObject::SharedObject(VM &vm, const ClassInfo &ci) : fl_events::EventDispatcher(vm, ci) {}

Pickable<Traits> SharedObject::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) SharedObject(vm, AS3::fl_net::SharedObjectCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_net::SharedObjectCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_net {

const TypeInfo SharedObjectTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_net::SharedObject::InstanceType),
    2, 0, 15, 0,
    "SharedObject", "flash.net", &AS3::fl_events::EventDispatcherTI,
    TypeInfo::None
};

const ClassInfo SharedObjectCI = {
    &SharedObjectTI,
    ClassTraits::fl_net::SharedObject::MakeClassTraits,
    ClassTraits::fl_net::SharedObject::ti,
    NULL,
    InstanceTraits::fl_net::SharedObject::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_net {

SharedObjectFlushStatus::SharedObjectFlushStatus(ClassTraits::Traits &t) :
    Class(t), FLUSHED("flushed"), PENDING("pending") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_net {

const MemberInfo SharedObjectFlushStatus::mi[2] = {
    {"FLUSHED", NULL, offsetof(Classes::fl_net::SharedObjectFlushStatus, FLUSHED), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"PENDING", NULL, offsetof(Classes::fl_net::SharedObjectFlushStatus, PENDING), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

SharedObjectFlushStatus::SharedObjectFlushStatus(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> SharedObjectFlushStatus::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) SharedObjectFlushStatus(vm, AS3::fl_net::SharedObjectFlushStatusCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_net::SharedObjectFlushStatusCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_net {

const TypeInfo SharedObjectFlushStatusTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_net::SharedObjectFlushStatus::InstanceType),
    0, 2, 0, 0,
    "SharedObjectFlushStatus", "flash.net", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo SharedObjectFlushStatusCI = {
    &SharedObjectFlushStatusTI,
    ClassTraits::fl_net::SharedObjectFlushStatus::MakeClassTraits,
    NULL,
    ClassTraits::fl_net::SharedObjectFlushStatus::mi,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_net

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_net::Socket, Instances::fl_net::Socket::mid_bytesAvailableGet, unsigned long>
    TFunc_Instances_Socket_bytesAvailableGet;
typedef ThunkFunc0<Instances::fl_net::Socket, Instances::fl_net::Socket::mid_bytesPendingGet, unsigned long>
    TFunc_Instances_Socket_bytesPendingGet;
typedef ThunkFunc0<Instances::fl_net::Socket, Instances::fl_net::Socket::mid_connectedGet, bool> TFunc_Instances_Socket_connectedGet;
typedef ThunkFunc0<Instances::fl_net::Socket, Instances::fl_net::Socket::mid_endianGet, ASString> TFunc_Instances_Socket_endianGet;
typedef ThunkFunc1<Instances::fl_net::Socket, Instances::fl_net::Socket::mid_endianSet, const Value, const ASString &>
    TFunc_Instances_Socket_endianSet;
typedef ThunkFunc0<Instances::fl_net::Socket, Instances::fl_net::Socket::mid_localAddressGet, ASString>
    TFunc_Instances_Socket_localAddressGet;
typedef ThunkFunc0<Instances::fl_net::Socket, Instances::fl_net::Socket::mid_localPortGet, long> TFunc_Instances_Socket_localPortGet;
typedef ThunkFunc0<Instances::fl_net::Socket, Instances::fl_net::Socket::mid_objectEncodingGet, unsigned long>
    TFunc_Instances_Socket_objectEncodingGet;
typedef ThunkFunc1<Instances::fl_net::Socket, Instances::fl_net::Socket::mid_objectEncodingSet, const Value, unsigned long>
    TFunc_Instances_Socket_objectEncodingSet;
typedef ThunkFunc0<Instances::fl_net::Socket, Instances::fl_net::Socket::mid_remoteAddressGet, ASString>
    TFunc_Instances_Socket_remoteAddressGet;
typedef ThunkFunc0<Instances::fl_net::Socket, Instances::fl_net::Socket::mid_remotePortGet, long> TFunc_Instances_Socket_remotePortGet;
typedef ThunkFunc0<Instances::fl_net::Socket, Instances::fl_net::Socket::mid_timeoutGet, unsigned long> TFunc_Instances_Socket_timeoutGet;
typedef ThunkFunc1<Instances::fl_net::Socket, Instances::fl_net::Socket::mid_timeoutSet, const Value, unsigned long>
    TFunc_Instances_Socket_timeoutSet;
typedef ThunkFunc0<Instances::fl_net::Socket, Instances::fl_net::Socket::mid_close, const Value> TFunc_Instances_Socket_close;
typedef ThunkFunc2<Instances::fl_net::Socket, Instances::fl_net::Socket::mid_connect, const Value, const ASString &, long>
    TFunc_Instances_Socket_connect;
typedef ThunkFunc0<Instances::fl_net::Socket, Instances::fl_net::Socket::mid_flush, const Value> TFunc_Instances_Socket_flush;
typedef ThunkFunc0<Instances::fl_net::Socket, Instances::fl_net::Socket::mid_readBoolean, bool> TFunc_Instances_Socket_readBoolean;
typedef ThunkFunc0<Instances::fl_net::Socket, Instances::fl_net::Socket::mid_readByte, long> TFunc_Instances_Socket_readByte;
typedef ThunkFunc3<Instances::fl_net::Socket, Instances::fl_net::Socket::mid_readBytes, const Value, Instances::fl_utils::ByteArray *,
                    unsigned long, unsigned long> TFunc_Instances_Socket_readBytes;
typedef ThunkFunc0<Instances::fl_net::Socket, Instances::fl_net::Socket::mid_readDouble, double> TFunc_Instances_Socket_readDouble;
typedef ThunkFunc0<Instances::fl_net::Socket, Instances::fl_net::Socket::mid_readFloat, double> TFunc_Instances_Socket_readFloat;
typedef ThunkFunc0<Instances::fl_net::Socket, Instances::fl_net::Socket::mid_readInt, long> TFunc_Instances_Socket_readInt;
typedef ThunkFunc2<Instances::fl_net::Socket, Instances::fl_net::Socket::mid_readMultiByte, ASString, unsigned long, const ASString &>
    TFunc_Instances_Socket_readMultiByte;
typedef ThunkFunc0<Instances::fl_net::Socket, Instances::fl_net::Socket::mid_readObject, Value> TFunc_Instances_Socket_readObject;
typedef ThunkFunc0<Instances::fl_net::Socket, Instances::fl_net::Socket::mid_readShort, long> TFunc_Instances_Socket_readShort;
typedef ThunkFunc0<Instances::fl_net::Socket, Instances::fl_net::Socket::mid_readUnsignedByte, unsigned long>
    TFunc_Instances_Socket_readUnsignedByte;
typedef ThunkFunc0<Instances::fl_net::Socket, Instances::fl_net::Socket::mid_readUnsignedInt, unsigned long>
    TFunc_Instances_Socket_readUnsignedInt;
typedef ThunkFunc0<Instances::fl_net::Socket, Instances::fl_net::Socket::mid_readUnsignedShort, unsigned long>
    TFunc_Instances_Socket_readUnsignedShort;
typedef ThunkFunc0<Instances::fl_net::Socket, Instances::fl_net::Socket::mid_readUTF, ASString> TFunc_Instances_Socket_readUTF;
typedef ThunkFunc1<Instances::fl_net::Socket, Instances::fl_net::Socket::mid_readUTFBytes, ASString, unsigned long>
    TFunc_Instances_Socket_readUTFBytes;
typedef ThunkFunc1<Instances::fl_net::Socket, Instances::fl_net::Socket::mid_writeBoolean, const Value, bool>
    TFunc_Instances_Socket_writeBoolean;
typedef ThunkFunc1<Instances::fl_net::Socket, Instances::fl_net::Socket::mid_writeByte, const Value, long> TFunc_Instances_Socket_writeByte;
typedef ThunkFunc3<Instances::fl_net::Socket, Instances::fl_net::Socket::mid_writeBytes, const Value, Instances::fl_utils::ByteArray *,
                    unsigned long, unsigned long> TFunc_Instances_Socket_writeBytes;
typedef ThunkFunc1<Instances::fl_net::Socket, Instances::fl_net::Socket::mid_writeDouble, const Value, double>
    TFunc_Instances_Socket_writeDouble;
typedef ThunkFunc1<Instances::fl_net::Socket, Instances::fl_net::Socket::mid_writeFloat, const Value, double>
    TFunc_Instances_Socket_writeFloat;
typedef ThunkFunc1<Instances::fl_net::Socket, Instances::fl_net::Socket::mid_writeInt, const Value, long> TFunc_Instances_Socket_writeInt;
typedef ThunkFunc2<Instances::fl_net::Socket, Instances::fl_net::Socket::mid_writeMultiByte, const Value, const ASString &,
                    const ASString &> TFunc_Instances_Socket_writeMultiByte;
typedef ThunkFunc1<Instances::fl_net::Socket, Instances::fl_net::Socket::mid_writeObject, const Value, const Value &>
    TFunc_Instances_Socket_writeObject;
typedef ThunkFunc1<Instances::fl_net::Socket, Instances::fl_net::Socket::mid_writeShort, const Value, long>
    TFunc_Instances_Socket_writeShort;
typedef ThunkFunc1<Instances::fl_net::Socket, Instances::fl_net::Socket::mid_writeUnsignedInt, const Value, unsigned long>
    TFunc_Instances_Socket_writeUnsignedInt;
typedef ThunkFunc1<Instances::fl_net::Socket, Instances::fl_net::Socket::mid_writeUTF, const Value, const ASString &>
    TFunc_Instances_Socket_writeUTF;
typedef ThunkFunc1<Instances::fl_net::Socket, Instances::fl_net::Socket::mid_writeUTFBytes, const Value, const ASString &>
    TFunc_Instances_Socket_writeUTFBytes;

template <> const TFunc_Instances_Socket_bytesAvailableGet::TMethod TFunc_Instances_Socket_bytesAvailableGet::Method
    = &Instances::fl_net::Socket::bytesAvailableGet;
template <> const TFunc_Instances_Socket_bytesPendingGet::TMethod TFunc_Instances_Socket_bytesPendingGet::Method
    = &Instances::fl_net::Socket::bytesPendingGet;
template <> const TFunc_Instances_Socket_connectedGet::TMethod TFunc_Instances_Socket_connectedGet::Method
    = &Instances::fl_net::Socket::connectedGet;
template <> const TFunc_Instances_Socket_endianGet::TMethod TFunc_Instances_Socket_endianGet::Method
    = &Instances::fl_net::Socket::endianGet;
template <> const TFunc_Instances_Socket_endianSet::TMethod TFunc_Instances_Socket_endianSet::Method
    = &Instances::fl_net::Socket::endianSet;
template <> const TFunc_Instances_Socket_localAddressGet::TMethod TFunc_Instances_Socket_localAddressGet::Method
    = &Instances::fl_net::Socket::localAddressGet;
template <> const TFunc_Instances_Socket_localPortGet::TMethod TFunc_Instances_Socket_localPortGet::Method
    = &Instances::fl_net::Socket::localPortGet;
template <> const TFunc_Instances_Socket_objectEncodingGet::TMethod TFunc_Instances_Socket_objectEncodingGet::Method
    = &Instances::fl_net::Socket::objectEncodingGet;
template <> const TFunc_Instances_Socket_objectEncodingSet::TMethod TFunc_Instances_Socket_objectEncodingSet::Method
    = &Instances::fl_net::Socket::objectEncodingSet;
template <> const TFunc_Instances_Socket_remoteAddressGet::TMethod TFunc_Instances_Socket_remoteAddressGet::Method
    = &Instances::fl_net::Socket::remoteAddressGet;
template <> const TFunc_Instances_Socket_remotePortGet::TMethod TFunc_Instances_Socket_remotePortGet::Method
    = &Instances::fl_net::Socket::remotePortGet;
template <> const TFunc_Instances_Socket_timeoutGet::TMethod TFunc_Instances_Socket_timeoutGet::Method
    = &Instances::fl_net::Socket::timeoutGet;
template <> const TFunc_Instances_Socket_timeoutSet::TMethod TFunc_Instances_Socket_timeoutSet::Method
    = &Instances::fl_net::Socket::timeoutSet;
template <> const TFunc_Instances_Socket_close::TMethod TFunc_Instances_Socket_close::Method = &Instances::fl_net::Socket::close;
template <> const TFunc_Instances_Socket_connect::TMethod TFunc_Instances_Socket_connect::Method = &Instances::fl_net::Socket::connect;
template <> const TFunc_Instances_Socket_flush::TMethod TFunc_Instances_Socket_flush::Method = &Instances::fl_net::Socket::flush;
template <> const TFunc_Instances_Socket_readBoolean::TMethod TFunc_Instances_Socket_readBoolean::Method
    = &Instances::fl_net::Socket::readBoolean;
template <> const TFunc_Instances_Socket_readByte::TMethod TFunc_Instances_Socket_readByte::Method = &Instances::fl_net::Socket::readByte;
template <> const TFunc_Instances_Socket_readBytes::TMethod TFunc_Instances_Socket_readBytes::Method
    = &Instances::fl_net::Socket::readBytes;
template <> const TFunc_Instances_Socket_readDouble::TMethod TFunc_Instances_Socket_readDouble::Method
    = &Instances::fl_net::Socket::readDouble;
template <> const TFunc_Instances_Socket_readFloat::TMethod TFunc_Instances_Socket_readFloat::Method
    = &Instances::fl_net::Socket::readFloat;
template <> const TFunc_Instances_Socket_readInt::TMethod TFunc_Instances_Socket_readInt::Method = &Instances::fl_net::Socket::readInt;
template <> const TFunc_Instances_Socket_readMultiByte::TMethod TFunc_Instances_Socket_readMultiByte::Method
    = &Instances::fl_net::Socket::readMultiByte;
template <> const TFunc_Instances_Socket_readObject::TMethod TFunc_Instances_Socket_readObject::Method
    = &Instances::fl_net::Socket::readObject;
template <> const TFunc_Instances_Socket_readShort::TMethod TFunc_Instances_Socket_readShort::Method
    = &Instances::fl_net::Socket::readShort;
template <> const TFunc_Instances_Socket_readUnsignedByte::TMethod TFunc_Instances_Socket_readUnsignedByte::Method
    = &Instances::fl_net::Socket::readUnsignedByte;
template <> const TFunc_Instances_Socket_readUnsignedInt::TMethod TFunc_Instances_Socket_readUnsignedInt::Method
    = &Instances::fl_net::Socket::readUnsignedInt;
template <> const TFunc_Instances_Socket_readUnsignedShort::TMethod TFunc_Instances_Socket_readUnsignedShort::Method
    = &Instances::fl_net::Socket::readUnsignedShort;
template <> const TFunc_Instances_Socket_readUTF::TMethod TFunc_Instances_Socket_readUTF::Method = &Instances::fl_net::Socket::readUTF;
template <> const TFunc_Instances_Socket_readUTFBytes::TMethod TFunc_Instances_Socket_readUTFBytes::Method
    = &Instances::fl_net::Socket::readUTFBytes;
template <> const TFunc_Instances_Socket_writeBoolean::TMethod TFunc_Instances_Socket_writeBoolean::Method
    = &Instances::fl_net::Socket::writeBoolean;
template <> const TFunc_Instances_Socket_writeByte::TMethod TFunc_Instances_Socket_writeByte::Method
    = &Instances::fl_net::Socket::writeByte;
template <> const TFunc_Instances_Socket_writeBytes::TMethod TFunc_Instances_Socket_writeBytes::Method
    = &Instances::fl_net::Socket::writeBytes;
template <> const TFunc_Instances_Socket_writeDouble::TMethod TFunc_Instances_Socket_writeDouble::Method
    = &Instances::fl_net::Socket::writeDouble;
template <> const TFunc_Instances_Socket_writeFloat::TMethod TFunc_Instances_Socket_writeFloat::Method
    = &Instances::fl_net::Socket::writeFloat;
template <> const TFunc_Instances_Socket_writeInt::TMethod TFunc_Instances_Socket_writeInt::Method = &Instances::fl_net::Socket::writeInt;
template <> const TFunc_Instances_Socket_writeMultiByte::TMethod TFunc_Instances_Socket_writeMultiByte::Method
    = &Instances::fl_net::Socket::writeMultiByte;
template <> const TFunc_Instances_Socket_writeObject::TMethod TFunc_Instances_Socket_writeObject::Method
    = &Instances::fl_net::Socket::writeObject;
template <> const TFunc_Instances_Socket_writeShort::TMethod TFunc_Instances_Socket_writeShort::Method
    = &Instances::fl_net::Socket::writeShort;
template <> const TFunc_Instances_Socket_writeUnsignedInt::TMethod TFunc_Instances_Socket_writeUnsignedInt::Method
    = &Instances::fl_net::Socket::writeUnsignedInt;
template <> const TFunc_Instances_Socket_writeUTF::TMethod TFunc_Instances_Socket_writeUTF::Method = &Instances::fl_net::Socket::writeUTF;
template <> const TFunc_Instances_Socket_writeUTFBytes::TMethod TFunc_Instances_Socket_writeUTFBytes::Method
    = &Instances::fl_net::Socket::writeUTFBytes;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_net {

Socket::Socket(InstanceTraits::Traits &t) :
    EventDispatcher(t), ObjectEncodingValue(encDefault), EndianValue(endianBig) {
}

void Socket::bytesAvailableGet(unsigned long &result) {}

void Socket::bytesPendingGet(unsigned long &result) {}

void Socket::connectedGet(bool &result) {}

void Socket::endianGet(ASString &result) {}

void Socket::localAddressGet(ASString &) {
    WARN_NOT_IMPLEMENTED("instance::Socket::localAddressGet");
}

void Socket::localPortGet(long &result) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_net

void Scaleform::GFx::AS3::Instances::fl_net::Socket::objectEncodingGet(unsigned long &result) {
    result = ObjectEncodingValue;
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_net {

void Socket::objectEncodingSet(const Value &result, unsigned long value) {
    ObjectEncodingValue = static_cast<Socket::EncodingType>(value);
}

void Socket::remoteAddressGet(ASString &result) {}

void Socket::remotePortGet(long &) {
    WARN_NOT_IMPLEMENTED("instance::Socket::remotePortGet");
}

void Socket::timeoutGet(unsigned long &result) {}

void Socket::timeoutSet(const Value &result, unsigned long value) {}

void Socket::close(const Value &result) {}

void Socket::connect(const Value &result, const ASString &arASString, long aiValue) {}

void Socket::flush(const Value &result) {}

void Socket::readBoolean(bool &result) {}

void Socket::readByte(long &result) {}

void Socket::readBytes(const Value &result, fl_utils::ByteArray *apByteArray, unsigned long aiValue, unsigned long aiValue2) {}

void Socket::readDouble(double &result) {}

void Socket::readFloat(double &result) {}

void Socket::readInt(long &result) {}

void Socket::readMultiByte(ASString &arASString, unsigned long aiValue, const ASString &arASString2) {}

void Socket::readObject(Value &) {
    WARN_NOT_IMPLEMENTED("instance::Socket::readObject");
}

void Socket::readShort(long &result) {}

void Socket::readUnsignedByte(unsigned long &arValue) {}

void Socket::readUnsignedInt(unsigned long &arValue) {}

void Socket::readUnsignedShort(unsigned long &arValue) {}

void Socket::readUTF(ASString &result) {}

void Socket::readUTFBytes(ASString &arASString, unsigned long aiValue) {}

void Socket::writeBoolean(const Value &result, bool abValue) {}

void Socket::writeByte(const Value &result, long aiValue) {}

void Socket::writeBytes(const Value &result, fl_utils::ByteArray *apByteArray, unsigned long aiValue, unsigned long aiValue2) {}

void Socket::writeDouble(const Value &result, double adValue) {}

void Socket::writeFloat(const Value &result, double adValue) {}

void Socket::writeInt(const Value &result, long aiValue) {}

void Socket::writeMultiByte(const Value &result, const ASString &arASString, const ASString &arASString2) {}

void Socket::writeObject(const Value &, const Value &) {
    WARN_NOT_IMPLEMENTED("instance::Socket::writeObject");
}

void Socket::writeShort(const Value &result, long aiValue) {}

void Socket::writeUnsignedInt(const Value &result, unsigned long aiValue) {}

void Socket::writeUTF(const Value &result, const ASString &arASString) {}

void Socket::writeUTFBytes(const Value &result, const ASString &arASString) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_net {

const TypeInfo *Socket::tit[68] = {
    &AS3::fl::uintTI,
    &AS3::fl::uintTI,
    &AS3::fl::BooleanTI,
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
    &AS3::fl::StringTI,
    &AS3::fl::int_TI,
    &AS3::fl::uintTI,
    NULL, &AS3::fl::uintTI,
    &AS3::fl::StringTI,
    &AS3::fl::int_TI,
    &AS3::fl::uintTI,
    NULL, &AS3::fl::uintTI,
    NULL,
    NULL, &AS3::fl::StringTI, &AS3::fl::int_TI,
    NULL,
    &AS3::fl::BooleanTI,
    &AS3::fl::int_TI,
    NULL, &AS3::fl_utils::ByteArrayTI, &AS3::fl::uintTI, &AS3::fl::uintTI,
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    &AS3::fl::int_TI,
    &AS3::fl::StringTI, &AS3::fl::uintTI, &AS3::fl::StringTI,
    NULL,
    &AS3::fl::int_TI,
    &AS3::fl::uintTI,
    &AS3::fl::uintTI,
    &AS3::fl::uintTI,
    &AS3::fl::StringTI,
    &AS3::fl::StringTI, &AS3::fl::uintTI,
    NULL, &AS3::fl::BooleanTI,
    NULL, &AS3::fl::int_TI,
    NULL, &AS3::fl_utils::ByteArrayTI, &AS3::fl::uintTI, &AS3::fl::uintTI,
    NULL, &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    NULL, &AS3::fl::int_TI,
    NULL, &AS3::fl::StringTI, &AS3::fl::StringTI,
    NULL, NULL,
    NULL, &AS3::fl::int_TI,
    NULL, &AS3::fl::uintTI,
    NULL, &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
};

const ThunkInfo Socket::ti[42] = {
    {TFunc_Instances_Socket_bytesAvailableGet::Func, &Socket::tit[0], "bytesAvailable", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Socket_bytesPendingGet::Func, &Socket::tit[1], "bytesPending", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Socket_connectedGet::Func, &Socket::tit[2], "connected", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Socket_endianGet::Func, &Socket::tit[3], "endian", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Socket_endianSet::Func, &Socket::tit[4], "endian", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Socket_localAddressGet::Func, &Socket::tit[6], "localAddress", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Socket_localPortGet::Func, &Socket::tit[7], "localPort", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Socket_objectEncodingGet::Func, &Socket::tit[8], "objectEncoding", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Socket_objectEncodingSet::Func, &Socket::tit[9], "objectEncoding", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Socket_remoteAddressGet::Func, &Socket::tit[11], "remoteAddress", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Socket_remotePortGet::Func, &Socket::tit[12], "remotePort", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Socket_timeoutGet::Func, &Socket::tit[13], "timeout", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Socket_timeoutSet::Func, &Socket::tit[14], "timeout", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Socket_close::Func, &Socket::tit[16], "close", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Socket_connect::Func, &Socket::tit[17], "connect", NULL, Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
    {TFunc_Instances_Socket_flush::Func, &Socket::tit[20], "flush", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Socket_readBoolean::Func, &Socket::tit[21], "readBoolean", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Socket_readByte::Func, &Socket::tit[22], "readByte", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Socket_readBytes::Func, &Socket::tit[23], "readBytes", NULL, Abc::NS_Public, CT_Method, 1, 3, 0, 0, NULL},
    {TFunc_Instances_Socket_readDouble::Func, &Socket::tit[27], "readDouble", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Socket_readFloat::Func, &Socket::tit[28], "readFloat", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Socket_readInt::Func, &Socket::tit[29], "readInt", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Socket_readMultiByte::Func, &Socket::tit[30], "readMultiByte", NULL, Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
    {TFunc_Instances_Socket_readObject::Func, &Socket::tit[33], "readObject", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Socket_readShort::Func, &Socket::tit[34], "readShort", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Socket_readUnsignedByte::Func, &Socket::tit[35], "readUnsignedByte", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_Socket_readUnsignedInt::Func, &Socket::tit[36], "readUnsignedInt", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Socket_readUnsignedShort::Func, &Socket::tit[37], "readUnsignedShort", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_Socket_readUTF::Func, &Socket::tit[38], "readUTF", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Socket_readUTFBytes::Func, &Socket::tit[39], "readUTFBytes", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Socket_writeBoolean::Func, &Socket::tit[41], "writeBoolean", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Socket_writeByte::Func, &Socket::tit[43], "writeByte", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Socket_writeBytes::Func, &Socket::tit[45], "writeBytes", NULL, Abc::NS_Public, CT_Method, 1, 3, 0, 0, NULL},
    {TFunc_Instances_Socket_writeDouble::Func, &Socket::tit[49], "writeDouble", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Socket_writeFloat::Func, &Socket::tit[51], "writeFloat", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Socket_writeInt::Func, &Socket::tit[53], "writeInt", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Socket_writeMultiByte::Func, &Socket::tit[55], "writeMultiByte", NULL, Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
    {TFunc_Instances_Socket_writeObject::Func, &Socket::tit[58], "writeObject", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Socket_writeShort::Func, &Socket::tit[60], "writeShort", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Socket_writeUnsignedInt::Func, &Socket::tit[62], "writeUnsignedInt", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0,
     NULL},
    {TFunc_Instances_Socket_writeUTF::Func, &Socket::tit[64], "writeUTF", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Socket_writeUTFBytes::Func, &Socket::tit[66], "writeUTFBytes", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
};

Socket::Socket(VM &vm, const ClassInfo &ci) : fl_events::EventDispatcher(vm, ci) {}

void Socket::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<Socket &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_net {

Socket::Socket(VM &vm, const ClassInfo &ci) : fl_events::EventDispatcher(vm, ci) {}

Pickable<Traits> Socket::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) Socket(vm, AS3::fl_net::SocketCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_net::SocketCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_net {

static const TypeInfo *SocketImplements[3] = {&AS3::fl_utils::IDataInputTI, &AS3::fl_utils::IDataOutputTI, NULL};

const TypeInfo SocketTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_net::Socket::InstanceType),
    0, 0, 42, 0,
    "Socket", "flash.net", &AS3::fl_events::EventDispatcherTI,
    SocketImplements
};

const ClassInfo SocketCI = {
    &SocketTI,
    ClassTraits::fl_net::Socket::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_net::Socket::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_net

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc5<Instances::fl_net::URLLoader, Instances::fl_net::URLLoader::mid_addEventListener, const Value, const ASString &,
                    const Value &, bool, long, bool> TFunc_Instances_URLLoader_addEventListener;
typedef ThunkFunc0<Instances::fl_net::URLLoader, Instances::fl_net::URLLoader::mid_close, const Value> TFunc_Instances_URLLoader_close;
typedef ThunkFunc1<Instances::fl_net::URLLoader, Instances::fl_net::URLLoader::mid_load, const Value, Instances::fl_net::URLRequest *>
    TFunc_Instances_URLLoader_load;

template <> const TFunc_Instances_URLLoader_addEventListener::TMethod TFunc_Instances_URLLoader_addEventListener::Method
    = &Instances::fl_net::URLLoader::addEventListener;
template <> const TFunc_Instances_URLLoader_close::TMethod TFunc_Instances_URLLoader_close::Method = &Instances::fl_net::URLLoader::close;
template <> const TFunc_Instances_URLLoader_load::TMethod TFunc_Instances_URLLoader_load::Method = &Instances::fl_net::URLLoader::load;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_net {

URLLoader::URLLoader(InstanceTraits::Traits &t) :
    EventDispatcher(t), bytesLoaded(0), bytesTotal(0), dataFormat(GetVM().GetStringManager().CreateEmptyString()) {
    dataFormat = "text";
}

void URLLoader::addEventListener(const Value &result, const ASString &arASString, const Value &arValue2, bool abValue, long aiValue,
                                 bool abValue2) {
    fl_events::EventDispatcher::addEventListener(result, arASString, arValue2, abValue, aiValue, abValue2);
}

void URLLoader::close(const Value &) {
    WARN_NOT_IMPLEMENTED("URLLoader::close");
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_net

bool Scaleform::GFx::AS3::Instances::fl_net::URLLoader::IsLoadingText() const {
    return !strcmp(dataFormat.ToCStr(), "text");
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_net {

const TypeInfo *URLLoader::tit[9] = {
    NULL, &AS3::fl::StringTI, &AS3::fl::FunctionTI, &AS3::fl::BooleanTI, &AS3::fl::int_TI, &AS3::fl::BooleanTI,
    NULL,
    NULL, &AS3::fl_net::URLRequestTI,
};

const ThunkInfo URLLoader::ti[3] = {
    {TFunc_Instances_URLLoader_addEventListener::Func, &URLLoader::tit[0], "addEventListener", NULL, Abc::NS_Public, CT_Method, 2, 5, 0,
     0, NULL},
    {TFunc_Instances_URLLoader_close::Func, &URLLoader::tit[6], "close", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_URLLoader_load::Func, &URLLoader::tit[7], "load", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
};

const MemberInfo URLLoader::mi[4] = {
    {"bytesLoaded", NULL, offsetof(Instances::fl_net::URLLoader, bytesLoaded), Abc::NS_Public, SlotInfo::BT_UInt, 0},
    {"bytesTotal", NULL, offsetof(Instances::fl_net::URLLoader, bytesTotal), Abc::NS_Public, SlotInfo::BT_UInt, 0},
    {"data", NULL, offsetof(Instances::fl_net::URLLoader, data), Abc::NS_Public, SlotInfo::BT_Value, 0},
    {"dataFormat", NULL, offsetof(Instances::fl_net::URLLoader, dataFormat), Abc::NS_Public, SlotInfo::BT_String, 0},
};

URLLoader::URLLoader(VM &vm, const ClassInfo &ci) : fl_events::EventDispatcher(vm, ci) {}

void URLLoader::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<URLLoader &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_net {

URLLoader::URLLoader(VM &vm, const ClassInfo &ci) : fl_events::EventDispatcher(vm, ci) {}

Pickable<Traits> URLLoader::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) URLLoader(vm, AS3::fl_net::URLLoaderCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_net::URLLoaderCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_net {

const TypeInfo URLLoaderTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_net::URLLoader::InstanceType),
    0, 0, 3, 4,
    "URLLoader", "flash.net", &AS3::fl_events::EventDispatcherTI,
    TypeInfo::None
};

const ClassInfo URLLoaderCI = {
    &URLLoaderTI,
    ClassTraits::fl_net::URLLoader::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_net::URLLoader::ti,
    InstanceTraits::fl_net::URLLoader::mi,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_net {

URLLoaderDataFormat::URLLoaderDataFormat(ClassTraits::Traits &t) :
    Class(t), BINARY("binary"), TEXT("text"), VARIABLES("variables") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_net {

const MemberInfo URLLoaderDataFormat::mi[3] = {
    {"BINARY", NULL, offsetof(Classes::fl_net::URLLoaderDataFormat, BINARY), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"TEXT", NULL, offsetof(Classes::fl_net::URLLoaderDataFormat, TEXT), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"VARIABLES", NULL, offsetof(Classes::fl_net::URLLoaderDataFormat, VARIABLES), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

URLLoaderDataFormat::URLLoaderDataFormat(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> URLLoaderDataFormat::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) URLLoaderDataFormat(vm, AS3::fl_net::URLLoaderDataFormatCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_net::URLLoaderDataFormatCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_net {

const TypeInfo URLLoaderDataFormatTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_net::URLLoaderDataFormat::InstanceType),
    0, 3, 0, 0,
    "URLLoaderDataFormat", "flash.net", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo URLLoaderDataFormatCI = {
    &URLLoaderDataFormatTI,
    ClassTraits::fl_net::URLLoaderDataFormat::MakeClassTraits,
    NULL,
    ClassTraits::fl_net::URLLoaderDataFormat::mi,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_net

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_net::URLRequest, Instances::fl_net::URLRequest::mid_authenticateGet, bool>
    TFunc_Instances_URLRequest_authenticateGet;
typedef ThunkFunc1<Instances::fl_net::URLRequest, Instances::fl_net::URLRequest::mid_authenticateSet, const Value, bool>
    TFunc_Instances_URLRequest_authenticateSet;
typedef ThunkFunc0<Instances::fl_net::URLRequest, Instances::fl_net::URLRequest::mid_cacheResponseGet, bool>
    TFunc_Instances_URLRequest_cacheResponseGet;
typedef ThunkFunc1<Instances::fl_net::URLRequest, Instances::fl_net::URLRequest::mid_cacheResponseSet, const Value, bool>
    TFunc_Instances_URLRequest_cacheResponseSet;
typedef ThunkFunc0<Instances::fl_net::URLRequest, Instances::fl_net::URLRequest::mid_contentTypeGet, ASString>
    TFunc_Instances_URLRequest_contentTypeGet;
typedef ThunkFunc1<Instances::fl_net::URLRequest, Instances::fl_net::URLRequest::mid_contentTypeSet, const Value, const ASString &>
    TFunc_Instances_URLRequest_contentTypeSet;
typedef ThunkFunc0<Instances::fl_net::URLRequest, Instances::fl_net::URLRequest::mid_dataGet, Value> TFunc_Instances_URLRequest_dataGet;
typedef ThunkFunc1<Instances::fl_net::URLRequest, Instances::fl_net::URLRequest::mid_dataSet, const Value, const Value &>
    TFunc_Instances_URLRequest_dataSet;
typedef ThunkFunc0<Instances::fl_net::URLRequest, Instances::fl_net::URLRequest::mid_digestGet, ASString>
    TFunc_Instances_URLRequest_digestGet;
typedef ThunkFunc1<Instances::fl_net::URLRequest, Instances::fl_net::URLRequest::mid_digestSet, const Value, const ASString &>
    TFunc_Instances_URLRequest_digestSet;
typedef ThunkFunc0<Instances::fl_net::URLRequest, Instances::fl_net::URLRequest::mid_followRedirectsGet, bool>
    TFunc_Instances_URLRequest_followRedirectsGet;
typedef ThunkFunc1<Instances::fl_net::URLRequest, Instances::fl_net::URLRequest::mid_followRedirectsSet, const Value, bool>
    TFunc_Instances_URLRequest_followRedirectsSet;
typedef ThunkFunc0<Instances::fl_net::URLRequest, Instances::fl_net::URLRequest::mid_manageCookiesGet, bool>
    TFunc_Instances_URLRequest_manageCookiesGet;
typedef ThunkFunc1<Instances::fl_net::URLRequest, Instances::fl_net::URLRequest::mid_manageCookiesSet, const Value, bool>
    TFunc_Instances_URLRequest_manageCookiesSet;
typedef ThunkFunc0<Instances::fl_net::URLRequest, Instances::fl_net::URLRequest::mid_methodGet, ASString>
    TFunc_Instances_URLRequest_methodGet;
typedef ThunkFunc1<Instances::fl_net::URLRequest, Instances::fl_net::URLRequest::mid_methodSet, const Value, const ASString &>
    TFunc_Instances_URLRequest_methodSet;
typedef ThunkFunc0<Instances::fl_net::URLRequest, Instances::fl_net::URLRequest::mid_requestHeadersGet, SPtr<Instances::fl::Array>>
    TFunc_Instances_URLRequest_requestHeadersGet;
typedef ThunkFunc1<Instances::fl_net::URLRequest, Instances::fl_net::URLRequest::mid_requestHeadersSet, const Value,
                    Instances::fl::Array *> TFunc_Instances_URLRequest_requestHeadersSet;
typedef ThunkFunc0<Instances::fl_net::URLRequest, Instances::fl_net::URLRequest::mid_urlGet, ASString> TFunc_Instances_URLRequest_urlGet;
typedef ThunkFunc1<Instances::fl_net::URLRequest, Instances::fl_net::URLRequest::mid_urlSet, const Value, const ASString &>
    TFunc_Instances_URLRequest_urlSet;
typedef ThunkFunc0<Instances::fl_net::URLRequest, Instances::fl_net::URLRequest::mid_useCacheGet, bool>
    TFunc_Instances_URLRequest_useCacheGet;
typedef ThunkFunc1<Instances::fl_net::URLRequest, Instances::fl_net::URLRequest::mid_useCacheSet, const Value, bool>
    TFunc_Instances_URLRequest_useCacheSet;
typedef ThunkFunc0<Instances::fl_net::URLRequest, Instances::fl_net::URLRequest::mid_userAgentGet, ASString>
    TFunc_Instances_URLRequest_userAgentGet;
typedef ThunkFunc1<Instances::fl_net::URLRequest, Instances::fl_net::URLRequest::mid_userAgentSet, const Value, const ASString &>
    TFunc_Instances_URLRequest_userAgentSet;

template <> const TFunc_Instances_URLRequest_authenticateGet::TMethod TFunc_Instances_URLRequest_authenticateGet::Method
    = &Instances::fl_net::URLRequest::authenticateGet;
template <> const TFunc_Instances_URLRequest_authenticateSet::TMethod TFunc_Instances_URLRequest_authenticateSet::Method
    = &Instances::fl_net::URLRequest::authenticateSet;
template <> const TFunc_Instances_URLRequest_cacheResponseGet::TMethod TFunc_Instances_URLRequest_cacheResponseGet::Method
    = &Instances::fl_net::URLRequest::cacheResponseGet;
template <> const TFunc_Instances_URLRequest_cacheResponseSet::TMethod TFunc_Instances_URLRequest_cacheResponseSet::Method
    = &Instances::fl_net::URLRequest::cacheResponseSet;
template <> const TFunc_Instances_URLRequest_contentTypeGet::TMethod TFunc_Instances_URLRequest_contentTypeGet::Method
    = &Instances::fl_net::URLRequest::contentTypeGet;
template <> const TFunc_Instances_URLRequest_contentTypeSet::TMethod TFunc_Instances_URLRequest_contentTypeSet::Method
    = &Instances::fl_net::URLRequest::contentTypeSet;
template <> const TFunc_Instances_URLRequest_dataGet::TMethod TFunc_Instances_URLRequest_dataGet::Method
    = &Instances::fl_net::URLRequest::dataGet;
template <> const TFunc_Instances_URLRequest_dataSet::TMethod TFunc_Instances_URLRequest_dataSet::Method
    = &Instances::fl_net::URLRequest::dataSet;
template <> const TFunc_Instances_URLRequest_digestGet::TMethod TFunc_Instances_URLRequest_digestGet::Method
    = &Instances::fl_net::URLRequest::digestGet;
template <> const TFunc_Instances_URLRequest_digestSet::TMethod TFunc_Instances_URLRequest_digestSet::Method
    = &Instances::fl_net::URLRequest::digestSet;
template <> const TFunc_Instances_URLRequest_followRedirectsGet::TMethod TFunc_Instances_URLRequest_followRedirectsGet::Method
    = &Instances::fl_net::URLRequest::followRedirectsGet;
template <> const TFunc_Instances_URLRequest_followRedirectsSet::TMethod TFunc_Instances_URLRequest_followRedirectsSet::Method
    = &Instances::fl_net::URLRequest::followRedirectsSet;
template <> const TFunc_Instances_URLRequest_manageCookiesGet::TMethod TFunc_Instances_URLRequest_manageCookiesGet::Method
    = &Instances::fl_net::URLRequest::manageCookiesGet;
template <> const TFunc_Instances_URLRequest_manageCookiesSet::TMethod TFunc_Instances_URLRequest_manageCookiesSet::Method
    = &Instances::fl_net::URLRequest::manageCookiesSet;
template <> const TFunc_Instances_URLRequest_methodGet::TMethod TFunc_Instances_URLRequest_methodGet::Method
    = &Instances::fl_net::URLRequest::methodGet;
template <> const TFunc_Instances_URLRequest_methodSet::TMethod TFunc_Instances_URLRequest_methodSet::Method
    = &Instances::fl_net::URLRequest::methodSet;
template <> const TFunc_Instances_URLRequest_requestHeadersGet::TMethod TFunc_Instances_URLRequest_requestHeadersGet::Method
    = &Instances::fl_net::URLRequest::requestHeadersGet;
template <> const TFunc_Instances_URLRequest_requestHeadersSet::TMethod TFunc_Instances_URLRequest_requestHeadersSet::Method
    = &Instances::fl_net::URLRequest::requestHeadersSet;
template <> const TFunc_Instances_URLRequest_urlGet::TMethod TFunc_Instances_URLRequest_urlGet::Method
    = &Instances::fl_net::URLRequest::urlGet;
template <> const TFunc_Instances_URLRequest_urlSet::TMethod TFunc_Instances_URLRequest_urlSet::Method
    = &Instances::fl_net::URLRequest::urlSet;
template <> const TFunc_Instances_URLRequest_useCacheGet::TMethod TFunc_Instances_URLRequest_useCacheGet::Method
    = &Instances::fl_net::URLRequest::useCacheGet;
template <> const TFunc_Instances_URLRequest_useCacheSet::TMethod TFunc_Instances_URLRequest_useCacheSet::Method
    = &Instances::fl_net::URLRequest::useCacheSet;
template <> const TFunc_Instances_URLRequest_userAgentGet::TMethod TFunc_Instances_URLRequest_userAgentGet::Method
    = &Instances::fl_net::URLRequest::userAgentGet;
template <> const TFunc_Instances_URLRequest_userAgentSet::TMethod TFunc_Instances_URLRequest_userAgentSet::Method
    = &Instances::fl_net::URLRequest::userAgentSet;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_net {

void URLRequest::authenticateGet(bool &) {
    WARN_NOT_IMPLEMENTED("URLRequest::authenticateGet");
}

void URLRequest::authenticateSet(const Value &, bool) {
    WARN_NOT_IMPLEMENTED("URLRequest::authenticateSet");
}

void URLRequest::cacheResponseGet(bool &) {
    WARN_NOT_IMPLEMENTED("URLRequest::cacheResponseGet");
}

void URLRequest::cacheResponseSet(const Value &, bool) {
    WARN_NOT_IMPLEMENTED("URLRequest::cacheResponseSet");
}

void URLRequest::contentTypeGet(ASString &result) {
    result = ContentType;
}

void URLRequest::contentTypeSet(const Value &result, const ASString &value) {
    ContentType = value;
}

void URLRequest::dataGet(Value &result) {
    result.Assign(DataObj);
}

void URLRequest::dataSet(const Value &result, const Value &value) {
    DataObj.Assign(value);
}

void URLRequest::digestGet(ASString &) {
    WARN_NOT_IMPLEMENTED("URLRequest::digestGet");
}

void URLRequest::digestSet(const Value &, const ASString &) {
    WARN_NOT_IMPLEMENTED("URLRequest::digestSet");
}

void URLRequest::followRedirectsGet(bool &) {
    WARN_NOT_IMPLEMENTED("URLRequest::followRedirectsGet");
}

void URLRequest::followRedirectsSet(const Value &, bool) {
    WARN_NOT_IMPLEMENTED("URLRequest::followRedirectsSet");
}

void URLRequest::manageCookiesGet(bool &) {
    WARN_NOT_IMPLEMENTED("URLRequest::manageCookiesGet");
}

void URLRequest::manageCookiesSet(const Value &, bool) {
    WARN_NOT_IMPLEMENTED("URLRequest::manageCookiesSet");
}

void URLRequest::methodGet(ASString &result) {
    result = Method;
}

void URLRequest::methodSet(const Value &result, const ASString &value) {
    Method = value;
}

void URLRequest::requestHeadersGet(SPtr<fl::Array> &result) {
    result = Headers;
}

void URLRequest::urlGet(ASString &result) {
    result = Url;
}

void URLRequest::urlSet(const Value &result, const ASString &value) {
    Url = value;
}

void URLRequest::useCacheGet(bool &) {
    WARN_NOT_IMPLEMENTED("URLRequest::useCacheGet");
}

void URLRequest::useCacheSet(const Value &, bool) {
    WARN_NOT_IMPLEMENTED("URLRequest::useCacheSet");
}

void URLRequest::userAgentGet(ASString &) {
    WARN_NOT_IMPLEMENTED("URLRequest::userAgentGet");
}

void URLRequest::userAgentSet(const Value &, const ASString &) {
    WARN_NOT_IMPLEMENTED("URLRequest::userAgentSet");
}

SPtr<fl::Array> URLRequest::requestHeadersGet() {
    SPtr<fl::Array> result;
    requestHeadersGet(result);
    return result;
}

void URLRequest::ForEachChild_GC(Collector *prcc, GcOp op) const {
    Object::ForEachChild_GC(prcc, op);
    AS3::ForEachChild_GC(prcc, Headers, op);
}

void URLRequest::AS3Constructor(unsigned int auiValue, const Value *apValue) {
    if (auiValue >= 1)
        apValue->Convert2String(Url);
}

const ASString &URLRequest::GetUrl() const {
    return Url;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_net {

const TypeInfo *URLRequest::tit[36] = {
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
    NULL,
    NULL, NULL,
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
    &AS3::fl::ArrayTI,
    NULL, &AS3::fl::ArrayTI,
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
};

const ThunkInfo URLRequest::ti[24] = {
    {TFunc_Instances_URLRequest_authenticateGet::Func, &URLRequest::tit[0], "authenticate", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_URLRequest_authenticateSet::Func, &URLRequest::tit[1], "authenticate", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_URLRequest_cacheResponseGet::Func, &URLRequest::tit[3], "cacheResponse", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_URLRequest_cacheResponseSet::Func, &URLRequest::tit[4], "cacheResponse", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0,
     NULL},
    {TFunc_Instances_URLRequest_contentTypeGet::Func, &URLRequest::tit[6], "contentType", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_URLRequest_contentTypeSet::Func, &URLRequest::tit[7], "contentType", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_URLRequest_dataGet::Func, &URLRequest::tit[9], "data", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_URLRequest_dataSet::Func, &URLRequest::tit[10], "data", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_URLRequest_digestGet::Func, &URLRequest::tit[12], "digest", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_URLRequest_digestSet::Func, &URLRequest::tit[13], "digest", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_URLRequest_followRedirectsGet::Func, &URLRequest::tit[15], "followRedirects", NULL, Abc::NS_Public, CT_Get, 0, 0, 0,
     0, NULL},
    {TFunc_Instances_URLRequest_followRedirectsSet::Func, &URLRequest::tit[16], "followRedirects", NULL, Abc::NS_Public, CT_Set, 1, 1, 0,
     0, NULL},
    {TFunc_Instances_URLRequest_manageCookiesGet::Func, &URLRequest::tit[18], "manageCookies", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_URLRequest_manageCookiesSet::Func, &URLRequest::tit[19], "manageCookies", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0,
     NULL},
    {TFunc_Instances_URLRequest_methodGet::Func, &URLRequest::tit[21], "method", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_URLRequest_methodSet::Func, &URLRequest::tit[22], "method", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_URLRequest_requestHeadersGet::Func, &URLRequest::tit[24], "requestHeaders", NULL, Abc::NS_Public, CT_Get, 0, 0, 0,
     0, NULL},
    {TFunc_Instances_URLRequest_requestHeadersSet::Func, &URLRequest::tit[25], "requestHeaders", NULL, Abc::NS_Public, CT_Set, 1, 1, 0,
     0, NULL},
    {TFunc_Instances_URLRequest_urlGet::Func, &URLRequest::tit[27], "url", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_URLRequest_urlSet::Func, &URLRequest::tit[28], "url", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_URLRequest_useCacheGet::Func, &URLRequest::tit[30], "useCache", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_URLRequest_useCacheSet::Func, &URLRequest::tit[31], "useCache", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_URLRequest_userAgentGet::Func, &URLRequest::tit[33], "userAgent", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_URLRequest_userAgentSet::Func, &URLRequest::tit[34], "userAgent", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
};

URLRequest::URLRequest(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

void URLRequest::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<URLRequest &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_net {

URLRequest::URLRequest(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> URLRequest::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) URLRequest(vm, AS3::fl_net::URLRequestCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_net::URLRequestCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_net {

const TypeInfo URLRequestTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_net::URLRequest::InstanceType),
    0, 0, 24, 0,
    "URLRequest", "flash.net", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo URLRequestCI = {
    &URLRequestTI,
    ClassTraits::fl_net::URLRequest::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_net::URLRequest::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_net {

URLRequestHeader::URLRequestHeader(InstanceTraits::Traits &t) :
    Object(t), name(GetVM().GetStringManager().CreateEmptyString()), value(GetVM().GetStringManager().CreateEmptyString()) {
}

void URLRequestHeader::AS3Constructor(unsigned int auiValue, const Value *apValue) {
    if (auiValue >= 1) {
        apValue->Convert2String(name);
        if (auiValue >= 2)
            apValue[1].Convert2String(value);
    }
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_net {

const MemberInfo URLRequestHeader::mi[2] = {
    {"name", NULL, offsetof(Instances::fl_net::URLRequestHeader, name), Abc::NS_Public, SlotInfo::BT_String, 0},
    {"value", NULL, offsetof(Instances::fl_net::URLRequestHeader, value), Abc::NS_Public, SlotInfo::BT_String, 0},
};

URLRequestHeader::URLRequestHeader(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

void URLRequestHeader::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<URLRequestHeader &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_net {

URLRequestHeader::URLRequestHeader(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> URLRequestHeader::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) URLRequestHeader(vm, AS3::fl_net::URLRequestHeaderCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_net::URLRequestHeaderCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_net {

const TypeInfo URLRequestHeaderTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_net::URLRequestHeader::InstanceType),
    0, 0, 0, 2,
    "URLRequestHeader", "flash.net", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo URLRequestHeaderCI = {
    &URLRequestHeaderTI,
    ClassTraits::fl_net::URLRequestHeader::MakeClassTraits,
    NULL,
    NULL,
    NULL,
    InstanceTraits::fl_net::URLRequestHeader::mi,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_net {

URLRequestMethod::URLRequestMethod(ClassTraits::Traits &t) :
    Class(t), DELETE("DELETE"), GET("GET"), HEAD("HEAD"), OPTIONS("OPTIONS"), POST("POST"), PUT("PUT") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_net {

const MemberInfo URLRequestMethod::mi[6] = {
    {"DELETE", NULL, offsetof(Classes::fl_net::URLRequestMethod, DELETE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"GET", NULL, offsetof(Classes::fl_net::URLRequestMethod, GET), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"HEAD", NULL, offsetof(Classes::fl_net::URLRequestMethod, HEAD), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"OPTIONS", NULL, offsetof(Classes::fl_net::URLRequestMethod, OPTIONS), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"POST", NULL, offsetof(Classes::fl_net::URLRequestMethod, POST), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"PUT", NULL, offsetof(Classes::fl_net::URLRequestMethod, PUT), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

URLRequestMethod::URLRequestMethod(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> URLRequestMethod::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) URLRequestMethod(vm, AS3::fl_net::URLRequestMethodCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_net::URLRequestMethodCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_net {

const TypeInfo URLRequestMethodTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_net::URLRequestMethod::InstanceType),
    0, 6, 0, 0,
    "URLRequestMethod", "flash.net", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo URLRequestMethodCI = {
    &URLRequestMethodTI,
    ClassTraits::fl_net::URLRequestMethod::MakeClassTraits,
    NULL,
    ClassTraits::fl_net::URLRequestMethod::mi,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_net {

URLStream::URLStream(VM &vm, const ClassInfo &ci) : fl_events::EventDispatcher(vm, ci) {}

Pickable<Traits> URLStream::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) URLStream(vm, AS3::fl_net::URLStreamCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_net::URLStreamCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_net {

const TypeInfo *URLStream_tit[31] = {
    &AS3::fl::uintTI,
    &AS3::fl::BooleanTI,
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
    &AS3::fl::uintTI,
    NULL, &AS3::fl::uintTI,
    NULL,
    NULL, &AS3::fl_net::URLRequestTI,
    &AS3::fl::BooleanTI,
    &AS3::fl::int_TI,
    NULL, &AS3::fl_utils::ByteArrayTI, &AS3::fl::uintTI, &AS3::fl::uintTI,
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    &AS3::fl::int_TI,
    &AS3::fl::StringTI, &AS3::fl::uintTI, &AS3::fl::StringTI,
    NULL,
    &AS3::fl::int_TI,
    &AS3::fl::uintTI,
    &AS3::fl::uintTI,
    &AS3::fl::uintTI,
    &AS3::fl::StringTI,
    &AS3::fl::StringTI, &AS3::fl::uintTI,
};

const ThunkInfo URLStream_ti[22] = {
    {&ThunkInfo::EmptyFunc, &URLStream_tit[0], "bytesAvailable", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &URLStream_tit[1], "connected", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &URLStream_tit[2], "endian", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &URLStream_tit[3], "endian", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &URLStream_tit[5], "objectEncoding", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &URLStream_tit[6], "objectEncoding", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &URLStream_tit[8], "close", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &URLStream_tit[9], "load", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &URLStream_tit[11], "readBoolean", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &URLStream_tit[12], "readByte", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &URLStream_tit[13], "readBytes", NULL, Abc::NS_Public, CT_Method, 1, 3, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &URLStream_tit[17], "readDouble", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &URLStream_tit[18], "readFloat", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &URLStream_tit[19], "readInt", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &URLStream_tit[20], "readMultiByte", NULL, Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &URLStream_tit[23], "readObject", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &URLStream_tit[24], "readShort", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &URLStream_tit[25], "readUnsignedByte", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &URLStream_tit[26], "readUnsignedInt", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &URLStream_tit[27], "readUnsignedShort", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &URLStream_tit[28], "readUTF", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &URLStream_tit[29], "readUTFBytes", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
};

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_net {

static const TypeInfo *URLStreamImplements[2] = {&AS3::fl_utils::IDataInputTI, NULL};

const TypeInfo URLStreamTI = {
    TypeInfo::CompileTime | TypeInfo::NotImplemented,
    sizeof(ClassTraits::fl_net::URLStream::InstanceType),
    0, 0, 22, 0,
    "URLStream", "flash.net", &AS3::fl_events::EventDispatcherTI,
    URLStreamImplements
};

const ClassInfo URLStreamCI = {
    &URLStreamTI,
    ClassTraits::fl_net::URLStream::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_net::URLStream_ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_net

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc1<Instances::fl_net::URLVariables, Instances::fl_net::URLVariables::mid_decode, const Value, const ASString &>
    TFunc_Instances_URLVariables_decode;
typedef ThunkFunc0<Instances::fl_net::URLVariables, Instances::fl_net::URLVariables::mid_toString, ASString>
    TFunc_Instances_URLVariables_toString;

template <> const TFunc_Instances_URLVariables_decode::TMethod TFunc_Instances_URLVariables_decode::Method
    = &Instances::fl_net::URLVariables::decode;
template <> const TFunc_Instances_URLVariables_toString::TMethod TFunc_Instances_URLVariables_toString::Method
    = &Instances::fl_net::URLVariables::toString;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_net {

URLVariables::URLVariables(InstanceTraits::Traits &t) : Object(t) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_net {

const TypeInfo *URLVariables::tit[3] = {
    NULL, &AS3::fl::StringTI,
    &AS3::fl::StringTI,
};

const ThunkInfo URLVariables::ti[2] = {
    {TFunc_Instances_URLVariables_decode::Func, &URLVariables::tit[0], "decode", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_URLVariables_toString::Func, &URLVariables::tit[2], "toString", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

URLVariables::URLVariables(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

void URLVariables::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<URLVariables &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_net {

URLVariables::URLVariables(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> URLVariables::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) URLVariables(vm, AS3::fl_net::URLVariablesCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_net::URLVariablesCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_net {

const TypeInfo URLVariablesTI = {
    TypeInfo::CompileTime | TypeInfo::DynamicObject,
    sizeof(ClassTraits::fl_net::URLVariables::InstanceType),
    0, 0, 2, 0,
    "URLVariables", "flash.net", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo URLVariablesCI = {
    &URLVariablesTI,
    ClassTraits::fl_net::URLVariables::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_net::URLVariables::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_net {

XMLSocket::XMLSocket(VM &vm, const ClassInfo &ci) : fl_events::EventDispatcher(vm, ci) {}

Pickable<Traits> XMLSocket::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) XMLSocket(vm, AS3::fl_net::XMLSocketCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_net::XMLSocketCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_net {

const TypeInfo *XMLSocket_tit[7] = {
    &AS3::fl::BooleanTI,
    NULL,
    NULL, &AS3::fl::StringTI, &AS3::fl::int_TI,
    NULL, NULL,
};

const ThunkInfo XMLSocket_ti[4] = {
    {&ThunkInfo::EmptyFunc, &XMLSocket_tit[0], "connected", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &XMLSocket_tit[1], "close", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &XMLSocket_tit[2], "connect", NULL, Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &XMLSocket_tit[5], "send", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
};

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_net {

const TypeInfo XMLSocketTI = {
    TypeInfo::CompileTime | TypeInfo::NotImplemented,
    sizeof(ClassTraits::fl_net::XMLSocket::InstanceType),
    0, 0, 4, 0,
    "XMLSocket", "flash.net", &AS3::fl_events::EventDispatcherTI,
    TypeInfo::None
};

const ClassInfo XMLSocketCI = {
    &XMLSocketTI,
    ClassTraits::fl_net::XMLSocket::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_net::XMLSocket_ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_net

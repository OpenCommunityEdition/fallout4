#pragma once
#include "scaleform/gfx/as3/as3_marshalling.h"
#include "scaleform/gfx/as3/as3_vm.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/gfx/as3/obj/net/as3_obj_net_netconnection.h"
#include "scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.h"
#include "scaleform/gfx/as3/obj/net/as3_obj_net_socket.h"
#include "scaleform/gfx/as3/obj/net/as3_obj_net_urlloader.h"
#include "scaleform/gfx/as3/obj/net/as3_obj_net_urlrequestheader.h"
#include "scaleform/gfx/as3/obj/net/as3_obj_net_urlvariables.h"

// What the combined source of the package fl_net has inline: the default arguments of its methods and the constructors of its instances, for MakeInstance.

namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace Impl {

template <>
inline Value GetMethodDefArg<Instances::fl_net::NetConnection, 11, 2, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
inline ASString GetMethodDefArg<Instances::fl_net::SharedObject, 10, 1, const ASString &>(StringManager &sm) {
    return sm.CreateConstString("null", 4);
}

template <>
inline Value GetMethodDefArg<Instances::fl_net::SharedObject, 14, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
inline ASString GetMethodDefArg<Classes::fl_net::SharedObject, 0, 1, const ASString &>(StringManager &sm) {
    return sm.CreateConstString("null", 4);
}

template <>
inline ASString GetMethodDefArg<Classes::fl_net::SharedObject, 1, 1, const ASString &>(StringManager &sm) {
    return sm.CreateConstString("null", 4);
}

template <>
inline Value GetMethodDefArg<Classes::fl_net::SharedObject, 1, 2, const Value &>(StringManager &) {
    return Value(false);
}

}  // namespace Impl

inline Instances::fl_net::NetConnection::NetConnection(InstanceTraits::Traits &t) : EventDispatcher(t) { }

inline Instances::fl_net::SharedObject::SharedObject(InstanceTraits::Traits &t) : EventDispatcher(t) { }

inline Instances::fl_net::Socket::Socket(InstanceTraits::Traits &t) :
    EventDispatcher(t), ObjectEncodingValue(encDefault), EndianValue(endianBig) {
}

inline Instances::fl_net::URLLoader::URLLoader(InstanceTraits::Traits &t) :
    EventDispatcher(t), bytesLoaded(0), bytesTotal(0), dataFormat(GetVM().GetStringManager().CreateEmptyString()) {
    dataFormat = "text";
}

inline Instances::fl_net::URLRequestHeader::URLRequestHeader(InstanceTraits::Traits &t) :
    Object(t), name(GetVM().GetStringManager().CreateEmptyString()), value(GetVM().GetStringManager().CreateEmptyString()) {
}

inline Instances::fl_net::URLVariables::URLVariables(InstanceTraits::Traits &t) : Object(t) { }

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform

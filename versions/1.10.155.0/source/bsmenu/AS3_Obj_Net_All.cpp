#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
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
#include "scaleform/gfx/gfx_asstring.h"
#include "scaleform/gfx/gfx_sharedobject.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_net {

Responder::Responder(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_net {

SharedObjectFlushStatus::SharedObjectFlushStatus(ClassTraits::Traits &arTraits) : Class(arTraits), FLUSHED("flushed"), PENDING("pending") {}

URLRequestMethod::URLRequestMethod(ClassTraits::Traits &arTraits) : Class(arTraits), DELETE("DELETE"), GET("GET"), HEAD("HEAD"),
                                   OPTIONS("OPTIONS"), POST("POST"), PUT("PUT") {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_net {

URLVariables::URLVariables(InstanceTraits::Traits &arTraits) : fl::Object(arTraits) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_net

namespace Scaleform { namespace GFx { namespace AS3 {

ASSharedObjectLoader::ASSharedObjectLoader(VM *apVM, Instances::fl::Object *apObject) : pVM(apVM), pData(apObject), bArrayIsTop(false) {}

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_net {

void URLRequestHeader::AS3Constructor(unsigned int auiValue, const Value *apValue) {
    if (auiValue >= 1) {
        apValue->Convert2String(name);
        if (auiValue >= 2)
            apValue[1].Convert2String(value);
    }
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_net {

IDynamicPropertyOutput::IDynamicPropertyOutput(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

IDynamicPropertyWriter::IDynamicPropertyWriter(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_net {

ObjectEncoding::ObjectEncoding(ClassTraits::Traits &arTraits) : Class(arTraits), AMF0(0), AMF3(3), DEFAULT(3) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_net {

FileReferenceList::FileReferenceList(VM &arVM, const ClassInfo &arClassInfo) : fl_events::EventDispatcher(arVM, arClassInfo) {}

SharedObjectFlushStatus::SharedObjectFlushStatus(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

XMLSocket::XMLSocket(VM &arVM, const ClassInfo &arClassInfo) : fl_events::EventDispatcher(arVM, arClassInfo) {}

URLLoaderDataFormat::URLLoaderDataFormat(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

FileFilter::FileFilter(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_net {

void URLLoader::addEventListener(const Value &arValue, const ASString &arASString, const Value &arValue2, bool abValue, long aiValue,
                                 bool abValue2) {
    fl_events::EventDispatcher::addEventListener(arValue, arASString, arValue2, abValue, aiValue, abValue2);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_net {

LocalConnection::LocalConnection(VM &arVM, const ClassInfo &arClassInfo) : fl_events::EventDispatcher(arVM, arClassInfo) {}

URLRequestMethod::URLRequestMethod(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

ObjectEncoding::ObjectEncoding(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_net {

URLRequestHeader::URLRequestHeader(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_net {

FileReference::FileReference(VM &arVM, const ClassInfo &arClassInfo) : fl_events::EventDispatcher(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_net {

NetConnection::NetConnection(InstanceTraits::Traits &arTraits) : fl_events::EventDispatcher(arTraits) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_net {

URLStream::URLStream(VM &arVM, const ClassInfo &arClassInfo) : fl_events::EventDispatcher(arVM, arClassInfo) {}

URLRequestHeader::URLRequestHeader(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_net {

void Socket::bytesAvailableGet(unsigned long &arValue) {}

void URLRequest::dataGet(Value &arValue) {
    arValue.Assign(DataObj);
}

void URLRequest::dataSet(const Value &arValue, const Value &arValue2) {
    DataObj.Assign(arValue2);
}

void Socket::bytesPendingGet(unsigned long &arValue) {}

void Socket::connectedGet(bool &arValue) {}

void Socket::endianGet(ASString &arASString) {}

void Socket::localPortGet(long &arValue) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_net {

URLVariables::URLVariables(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 {

void ASSharedObjectLoader::PopArray() {
    PopObject();
}

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_net {

void Socket::objectEncodingSet(const Value &arValue, unsigned long aiValue) {
    ObjectEncodingValue = static_cast<Socket::EncodingType>(aiValue);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_net

namespace Scaleform { namespace GFx { namespace AS3 {

void ASSharedObjectLoader::End() {}

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_net {

void Socket::remoteAddressGet(ASString &arASString) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_net {

URLVariables::URLVariables(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_net {

NetConnection::NetConnection(VM &arVM, const ClassInfo &arClassInfo) : fl_events::EventDispatcher(arVM, arClassInfo) {}

URLLoader::URLLoader(VM &arVM, const ClassInfo &arClassInfo) : fl_events::EventDispatcher(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_net {

void Socket::timeoutGet(unsigned long &arValue) {}

void Socket::timeoutSet(const Value &arValue, unsigned long aiValue) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_net {

NetConnection::NetConnection(VM &arVM, const ClassInfo &arClassInfo) : fl_events::EventDispatcher(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_net {

void Socket::close(const Value &arValue) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_net {

URLLoader::URLLoader(VM &arVM, const ClassInfo &arClassInfo) : fl_events::EventDispatcher(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_net {

void Socket::connect(const Value &arValue, const ASString &arASString, long aiValue) {}

void URLRequest::AS3Constructor(unsigned int auiValue, const Value *apValue) {
    if (auiValue >= 1)
        apValue->Convert2String(Url);
}

void Socket::flush(const Value &arValue) {}

void Socket::readBoolean(bool &arValue) {}

const ASString &URLRequest::GetUrl() const {
    return Url;
}

void Socket::readByte(long &arValue) {}

SharedObject::SharedObject(InstanceTraits::Traits &arTraits) : fl_events::EventDispatcher(arTraits) {}

void Socket::readBytes(const Value &arValue, fl_utils::ByteArray *apByteArray, unsigned long aiValue, unsigned long aiValue2) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_net {

URLRequest::URLRequest(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_net {

void Socket::readDouble(double &arValue) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_net {

URLRequest::URLRequest(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_net {

void Socket::readFloat(double &arValue) {}

void Socket::readInt(long &arValue) {}

void Socket::readMultiByte(ASString &arASString, unsigned long aiValue, const ASString &arASString2) {}

void Socket::readShort(long &arValue) {}

void Socket::readUnsignedByte(unsigned long &arValue) {}

void Socket::readUnsignedInt(unsigned long &arValue) {}

void Socket::readUnsignedShort(unsigned long &arValue) {}

void Socket::readUTF(ASString &arASString) {}

void Socket::readUTFBytes(ASString &arASString, unsigned long aiValue) {}

void Socket::writeBoolean(const Value &arValue, bool abValue) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_net {

SharedObject::SharedObject(VM &arVM, const ClassInfo &arClassInfo) : fl_events::EventDispatcher(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_net {

void Socket::writeByte(const Value &arValue, long aiValue) {}

void Socket::writeBytes(const Value &arValue, fl_utils::ByteArray *apByteArray, unsigned long aiValue, unsigned long aiValue2) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_net {

SharedObject::SharedObject(ClassTraits::Traits &arTraits) : Class(arTraits) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_net {

void Socket::writeDouble(const Value &arValue, double adValue) {}

void Socket::writeFloat(const Value &arValue, double adValue) {}

void Socket::writeInt(const Value &arValue, long aiValue) {}

void Socket::writeMultiByte(const Value &arValue, const ASString &arASString, const ASString &arASString2) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_net {

SharedObject::SharedObject(VM &arVM, const ClassInfo &arClassInfo) : fl_events::EventDispatcher(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_net {

void Socket::writeShort(const Value &arValue, long aiValue) {}

void Socket::writeUnsignedInt(const Value &arValue, unsigned long aiValue) {}

void Socket::writeUTF(const Value &arValue, const ASString &arASString) {}

void Socket::writeUTFBytes(const Value &arValue, const ASString &arASString) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_net {

Socket::Socket(VM &arVM, const ClassInfo &arClassInfo) : fl_events::EventDispatcher(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_net

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_net {

Socket::Socket(VM &arVM, const ClassInfo &arClassInfo) : fl_events::EventDispatcher(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_net

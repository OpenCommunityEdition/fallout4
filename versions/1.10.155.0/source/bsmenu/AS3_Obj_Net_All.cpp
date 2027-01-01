#include "scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.local.h"
#include "scaleform/gfx/as3/obj/net/as3_obj_net_socket.h"
#include "scaleform/gfx/gfx_sharedobject.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform { namespace GFx { namespace AS3 {

ASSharedObjectLoader::ASSharedObjectLoader(VM *apVM, Instances::fl::Object *apObject) : pVM(apVM), pData(apObject), bArrayIsTop(false) {}

void ASSharedObjectLoader::PopArray() {
    PopObject();
}

void ASSharedObjectLoader::End() {}

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_net {

void Socket::timeoutGet(unsigned long &arValue) {}

void Socket::timeoutSet(const Value &arValue, unsigned long aiValue) {}

void Socket::writeBoolean(const Value &arValue, bool abValue) {}

void Socket::writeByte(const Value &arValue, long aiValue) {}

void Socket::writeBytes(const Value &arValue, fl_utils::ByteArray *apByteArray, unsigned long aiValue, unsigned long aiValue2) {}

void Socket::writeDouble(const Value &arValue, double adValue) {}

void Socket::writeFloat(const Value &arValue, double adValue) {}

void Socket::writeInt(const Value &arValue, long aiValue) {}

void Socket::writeMultiByte(const Value &arValue, const ASString &arASString, const ASString &arASString2) {}

void Socket::writeShort(const Value &arValue, long aiValue) {}

void Socket::writeUnsignedInt(const Value &arValue, unsigned long aiValue) {}

void Socket::writeUTF(const Value &arValue, const ASString &arASString) {}

void Socket::writeUTFBytes(const Value &arValue, const ASString &arASString) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_net

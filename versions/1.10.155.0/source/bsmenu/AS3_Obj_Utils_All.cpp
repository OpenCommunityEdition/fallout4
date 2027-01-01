#include <stddef.h>
#include <string.h>
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_flashui.h"
#include "scaleform/gfx/as3/as3_intervaltimer.h"
#include "scaleform/gfx/as3/as3_marshalling.h"
#include "scaleform/gfx/as3/as3_movieroot.h"
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/as3_slot.h"
#include "scaleform/gfx/as3/as3_traits.h"
#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/gfx/as3/as3_vm.h"
#include "scaleform/gfx/as3/obj/as3_obj_boolean.h"
#include "scaleform/gfx/as3/obj/as3_obj_int.h"
#include "scaleform/gfx/as3/obj/as3_obj_number.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_string.h"
#include "scaleform/gfx/as3/obj/as3_obj_uint.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_timerevent.h"
#include "scaleform/gfx/as3/obj/utils/as3_obj_utils_bytearray.h"
#include "scaleform/gfx/as3/obj/utils/as3_obj_utils_bytearray.local.h"
#include "scaleform/gfx/as3/obj/utils/as3_obj_utils_dictionary.h"
#include "scaleform/gfx/as3/obj/utils/as3_obj_utils_endian.h"
#include "scaleform/gfx/as3/obj/utils/as3_obj_utils_idatainput.h"
#include "scaleform/gfx/as3/obj/utils/as3_obj_utils_idataoutput.h"
#include "scaleform/gfx/as3/obj/utils/as3_obj_utils_iexternalizable.h"
#include "scaleform/gfx/as3/obj/utils/as3_obj_utils_proxy.h"
#include "scaleform/gfx/as3/obj/utils/as3_obj_utils_timer.h"
#include "scaleform/gfx/gfx_asmovierootbase.h"
#include "scaleform/gfx/gfx_playerimpl.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_refcount.h"
#include "sdk/zlib/zlib127/zlib.h"

namespace Scaleform { namespace GFx { namespace AS3 { Scaleform::GFx::AS3::CheckResult GetArrayInd(const Scaleform::GFx::AS3::Multiname &, unsigned long &); } } }

namespace Scaleform { namespace GFx { namespace AS3 {

void ZStream::SetInput(const unsigned char *apValue, unsigned long aiValue) {
    Stream.next_in = const_cast<unsigned char *>(apValue);
    Stream.avail_in = aiValue;
}

void ZStream::SetOutput(unsigned char *apValue, unsigned long aiValue) {
    Stream.next_out = apValue;
    Stream.avail_out = aiValue;
}

int ZStream::GetAvailOutput() const {
    return Stream.avail_out;
}

typedef ThunkFunc0<Instances::fl_utils::ByteArray, Instances::fl_utils::ByteArray::mid_bytesAvailableGet, unsigned long>
    TFunc_Instances_ByteArray_bytesAvailableGet;
typedef ThunkFunc0<Instances::fl_utils::ByteArray, Instances::fl_utils::ByteArray::mid_endianGet, ASString>
    TFunc_Instances_ByteArray_endianGet;
typedef ThunkFunc1<Instances::fl_utils::ByteArray, Instances::fl_utils::ByteArray::mid_endianSet, const Value, const ASString &>
    TFunc_Instances_ByteArray_endianSet;
typedef ThunkFunc0<Instances::fl_utils::ByteArray, Instances::fl_utils::ByteArray::mid_lengthGet, unsigned long>
    TFunc_Instances_ByteArray_lengthGet;
typedef ThunkFunc1<Instances::fl_utils::ByteArray, Instances::fl_utils::ByteArray::mid_lengthSet, const Value, unsigned long>
    TFunc_Instances_ByteArray_lengthSet;
typedef ThunkFunc0<Instances::fl_utils::ByteArray, Instances::fl_utils::ByteArray::mid_objectEncodingGet, unsigned long>
    TFunc_Instances_ByteArray_objectEncodingGet;
typedef ThunkFunc1<Instances::fl_utils::ByteArray, Instances::fl_utils::ByteArray::mid_objectEncodingSet, const Value, unsigned long>
    TFunc_Instances_ByteArray_objectEncodingSet;
typedef ThunkFunc0<Instances::fl_utils::ByteArray, Instances::fl_utils::ByteArray::mid_positionGet, unsigned long>
    TFunc_Instances_ByteArray_positionGet;
typedef ThunkFunc1<Instances::fl_utils::ByteArray, Instances::fl_utils::ByteArray::mid_positionSet, const Value, unsigned long>
    TFunc_Instances_ByteArray_positionSet;
typedef ThunkFunc0<Instances::fl_utils::ByteArray, Instances::fl_utils::ByteArray::mid_clear, const Value> TFunc_Instances_ByteArray_clear;
typedef ThunkFunc2<Instances::fl_utils::ByteArray, Instances::fl_utils::ByteArray::mid_compress, Value, unsigned int, const Value *>
    TFunc_Instances_ByteArray_compress;
typedef ThunkFunc0<Instances::fl_utils::ByteArray, Instances::fl_utils::ByteArray::mid_readBoolean, bool>
    TFunc_Instances_ByteArray_readBoolean;
typedef ThunkFunc0<Instances::fl_utils::ByteArray, Instances::fl_utils::ByteArray::mid_readByte, long> TFunc_Instances_ByteArray_readByte;
typedef ThunkFunc3<Instances::fl_utils::ByteArray, Instances::fl_utils::ByteArray::mid_readBytes, const Value,
                    Instances::fl_utils::ByteArray *, unsigned long, unsigned long> TFunc_Instances_ByteArray_readBytes;
typedef ThunkFunc0<Instances::fl_utils::ByteArray, Instances::fl_utils::ByteArray::mid_readDouble, double>
    TFunc_Instances_ByteArray_readDouble;
typedef ThunkFunc0<Instances::fl_utils::ByteArray, Instances::fl_utils::ByteArray::mid_readFloat, double>
    TFunc_Instances_ByteArray_readFloat;
typedef ThunkFunc0<Instances::fl_utils::ByteArray, Instances::fl_utils::ByteArray::mid_readInt, long> TFunc_Instances_ByteArray_readInt;
typedef ThunkFunc2<Instances::fl_utils::ByteArray, Instances::fl_utils::ByteArray::mid_readMultiByte, ASString, unsigned long,
                    const ASString &> TFunc_Instances_ByteArray_readMultiByte;
typedef ThunkFunc0<Instances::fl_utils::ByteArray, Instances::fl_utils::ByteArray::mid_readObject, Value>
    TFunc_Instances_ByteArray_readObject;
typedef ThunkFunc0<Instances::fl_utils::ByteArray, Instances::fl_utils::ByteArray::mid_readShort, long> TFunc_Instances_ByteArray_readShort;
typedef ThunkFunc0<Instances::fl_utils::ByteArray, Instances::fl_utils::ByteArray::mid_readUnsignedByte, unsigned long>
    TFunc_Instances_ByteArray_readUnsignedByte;
typedef ThunkFunc0<Instances::fl_utils::ByteArray, Instances::fl_utils::ByteArray::mid_readUnsignedInt, unsigned long>
    TFunc_Instances_ByteArray_readUnsignedInt;
typedef ThunkFunc0<Instances::fl_utils::ByteArray, Instances::fl_utils::ByteArray::mid_readUnsignedShort, unsigned long>
    TFunc_Instances_ByteArray_readUnsignedShort;
typedef ThunkFunc0<Instances::fl_utils::ByteArray, Instances::fl_utils::ByteArray::mid_readUTF, ASString> TFunc_Instances_ByteArray_readUTF;
typedef ThunkFunc1<Instances::fl_utils::ByteArray, Instances::fl_utils::ByteArray::mid_readUTFBytes, ASString, unsigned long>
    TFunc_Instances_ByteArray_readUTFBytes;
typedef ThunkFunc0<Instances::fl_utils::ByteArray, Instances::fl_utils::ByteArray::mid_toString, ASString>
    TFunc_Instances_ByteArray_toString;
typedef ThunkFunc2<Instances::fl_utils::ByteArray, Instances::fl_utils::ByteArray::mid_uncompress, Value, unsigned int, const Value *>
    TFunc_Instances_ByteArray_uncompress;
typedef ThunkFunc1<Instances::fl_utils::ByteArray, Instances::fl_utils::ByteArray::mid_writeBoolean, const Value, bool>
    TFunc_Instances_ByteArray_writeBoolean;
typedef ThunkFunc1<Instances::fl_utils::ByteArray, Instances::fl_utils::ByteArray::mid_writeByte, const Value, long>
    TFunc_Instances_ByteArray_writeByte;
typedef ThunkFunc3<Instances::fl_utils::ByteArray, Instances::fl_utils::ByteArray::mid_writeBytes, const Value,
                    Instances::fl_utils::ByteArray *, unsigned long, unsigned long> TFunc_Instances_ByteArray_writeBytes;
typedef ThunkFunc1<Instances::fl_utils::ByteArray, Instances::fl_utils::ByteArray::mid_writeDouble, const Value, double>
    TFunc_Instances_ByteArray_writeDouble;
typedef ThunkFunc1<Instances::fl_utils::ByteArray, Instances::fl_utils::ByteArray::mid_writeFloat, const Value, double>
    TFunc_Instances_ByteArray_writeFloat;
typedef ThunkFunc1<Instances::fl_utils::ByteArray, Instances::fl_utils::ByteArray::mid_writeInt, const Value, long>
    TFunc_Instances_ByteArray_writeInt;
typedef ThunkFunc2<Instances::fl_utils::ByteArray, Instances::fl_utils::ByteArray::mid_writeMultiByte, const Value, const ASString &,
                    const ASString &> TFunc_Instances_ByteArray_writeMultiByte;
typedef ThunkFunc1<Instances::fl_utils::ByteArray, Instances::fl_utils::ByteArray::mid_writeObject, const Value, const Value &>
    TFunc_Instances_ByteArray_writeObject;
typedef ThunkFunc1<Instances::fl_utils::ByteArray, Instances::fl_utils::ByteArray::mid_writeShort, const Value, long>
    TFunc_Instances_ByteArray_writeShort;
typedef ThunkFunc1<Instances::fl_utils::ByteArray, Instances::fl_utils::ByteArray::mid_writeUnsignedInt, const Value, unsigned long>
    TFunc_Instances_ByteArray_writeUnsignedInt;
typedef ThunkFunc1<Instances::fl_utils::ByteArray, Instances::fl_utils::ByteArray::mid_writeUTF, const Value, const ASString &>
    TFunc_Instances_ByteArray_writeUTF;
typedef ThunkFunc1<Instances::fl_utils::ByteArray, Instances::fl_utils::ByteArray::mid_writeUTFBytes, const Value, const Value &>
    TFunc_Instances_ByteArray_writeUTFBytes;
typedef ThunkFunc1<Instances::fl_utils::ByteArray, Instances::fl_utils::ByteArray::mid_writeFile, const Value, const ASString &>
    TFunc_Instances_ByteArray_writeFile;
typedef ThunkFunc0<Instances::fl_utils::ByteArray, Instances::fl_utils::ByteArray::mid_deflate, const Value>
    TFunc_Instances_ByteArray_deflate;
typedef ThunkFunc0<Instances::fl_utils::ByteArray, Instances::fl_utils::ByteArray::mid_inflate, const Value>
    TFunc_Instances_ByteArray_inflate;

template <> const TFunc_Instances_ByteArray_bytesAvailableGet::TMethod TFunc_Instances_ByteArray_bytesAvailableGet::Method
    = &Instances::fl_utils::ByteArray::bytesAvailableGet;
template <> const TFunc_Instances_ByteArray_endianGet::TMethod TFunc_Instances_ByteArray_endianGet::Method
    = &Instances::fl_utils::ByteArray::endianGet;
template <> const TFunc_Instances_ByteArray_endianSet::TMethod TFunc_Instances_ByteArray_endianSet::Method
    = &Instances::fl_utils::ByteArray::endianSet;
template <> const TFunc_Instances_ByteArray_lengthGet::TMethod TFunc_Instances_ByteArray_lengthGet::Method
    = &Instances::fl_utils::ByteArray::lengthGet;
template <> const TFunc_Instances_ByteArray_lengthSet::TMethod TFunc_Instances_ByteArray_lengthSet::Method
    = &Instances::fl_utils::ByteArray::lengthSet;
template <> const TFunc_Instances_ByteArray_objectEncodingGet::TMethod TFunc_Instances_ByteArray_objectEncodingGet::Method
    = &Instances::fl_utils::ByteArray::objectEncodingGet;
template <> const TFunc_Instances_ByteArray_objectEncodingSet::TMethod TFunc_Instances_ByteArray_objectEncodingSet::Method
    = &Instances::fl_utils::ByteArray::objectEncodingSet;
template <> const TFunc_Instances_ByteArray_positionGet::TMethod TFunc_Instances_ByteArray_positionGet::Method
    = &Instances::fl_utils::ByteArray::positionGet;
template <> const TFunc_Instances_ByteArray_positionSet::TMethod TFunc_Instances_ByteArray_positionSet::Method
    = &Instances::fl_utils::ByteArray::positionSet;
template <> const TFunc_Instances_ByteArray_clear::TMethod TFunc_Instances_ByteArray_clear::Method = &Instances::fl_utils::ByteArray::clear;
template <> const TFunc_Instances_ByteArray_compress::TMethod TFunc_Instances_ByteArray_compress::Method
    = &Instances::fl_utils::ByteArray::compress;
template <> const TFunc_Instances_ByteArray_readBoolean::TMethod TFunc_Instances_ByteArray_readBoolean::Method
    = &Instances::fl_utils::ByteArray::readBoolean;
template <> const TFunc_Instances_ByteArray_readByte::TMethod TFunc_Instances_ByteArray_readByte::Method
    = &Instances::fl_utils::ByteArray::readByte;
template <> const TFunc_Instances_ByteArray_readBytes::TMethod TFunc_Instances_ByteArray_readBytes::Method
    = &Instances::fl_utils::ByteArray::readBytes;
template <> const TFunc_Instances_ByteArray_readDouble::TMethod TFunc_Instances_ByteArray_readDouble::Method
    = &Instances::fl_utils::ByteArray::readDouble;
template <> const TFunc_Instances_ByteArray_readFloat::TMethod TFunc_Instances_ByteArray_readFloat::Method
    = &Instances::fl_utils::ByteArray::readFloat;
template <> const TFunc_Instances_ByteArray_readInt::TMethod TFunc_Instances_ByteArray_readInt::Method
    = &Instances::fl_utils::ByteArray::readInt;
template <> const TFunc_Instances_ByteArray_readMultiByte::TMethod TFunc_Instances_ByteArray_readMultiByte::Method
    = &Instances::fl_utils::ByteArray::readMultiByte;
template <> const TFunc_Instances_ByteArray_readObject::TMethod TFunc_Instances_ByteArray_readObject::Method
    = &Instances::fl_utils::ByteArray::readObject;
template <> const TFunc_Instances_ByteArray_readShort::TMethod TFunc_Instances_ByteArray_readShort::Method
    = &Instances::fl_utils::ByteArray::readShort;
template <> const TFunc_Instances_ByteArray_readUnsignedByte::TMethod TFunc_Instances_ByteArray_readUnsignedByte::Method
    = &Instances::fl_utils::ByteArray::readUnsignedByte;
template <> const TFunc_Instances_ByteArray_readUnsignedInt::TMethod TFunc_Instances_ByteArray_readUnsignedInt::Method
    = &Instances::fl_utils::ByteArray::readUnsignedInt;
template <> const TFunc_Instances_ByteArray_readUnsignedShort::TMethod TFunc_Instances_ByteArray_readUnsignedShort::Method
    = &Instances::fl_utils::ByteArray::readUnsignedShort;
template <> const TFunc_Instances_ByteArray_readUTF::TMethod TFunc_Instances_ByteArray_readUTF::Method
    = &Instances::fl_utils::ByteArray::readUTF;
template <> const TFunc_Instances_ByteArray_readUTFBytes::TMethod TFunc_Instances_ByteArray_readUTFBytes::Method
    = &Instances::fl_utils::ByteArray::readUTFBytes;
template <> const TFunc_Instances_ByteArray_toString::TMethod TFunc_Instances_ByteArray_toString::Method
    = &Instances::fl_utils::ByteArray::toString;
template <> const TFunc_Instances_ByteArray_uncompress::TMethod TFunc_Instances_ByteArray_uncompress::Method
    = &Instances::fl_utils::ByteArray::uncompress;
template <> const TFunc_Instances_ByteArray_writeBoolean::TMethod TFunc_Instances_ByteArray_writeBoolean::Method
    = &Instances::fl_utils::ByteArray::writeBoolean;
template <> const TFunc_Instances_ByteArray_writeByte::TMethod TFunc_Instances_ByteArray_writeByte::Method
    = &Instances::fl_utils::ByteArray::writeByte;
template <> const TFunc_Instances_ByteArray_writeBytes::TMethod TFunc_Instances_ByteArray_writeBytes::Method
    = &Instances::fl_utils::ByteArray::writeBytes;
template <> const TFunc_Instances_ByteArray_writeDouble::TMethod TFunc_Instances_ByteArray_writeDouble::Method
    = &Instances::fl_utils::ByteArray::writeDouble;
template <> const TFunc_Instances_ByteArray_writeFloat::TMethod TFunc_Instances_ByteArray_writeFloat::Method
    = &Instances::fl_utils::ByteArray::writeFloat;
template <> const TFunc_Instances_ByteArray_writeInt::TMethod TFunc_Instances_ByteArray_writeInt::Method
    = &Instances::fl_utils::ByteArray::writeInt;
template <> const TFunc_Instances_ByteArray_writeMultiByte::TMethod TFunc_Instances_ByteArray_writeMultiByte::Method
    = &Instances::fl_utils::ByteArray::writeMultiByte;
template <> const TFunc_Instances_ByteArray_writeObject::TMethod TFunc_Instances_ByteArray_writeObject::Method
    = &Instances::fl_utils::ByteArray::writeObject;
template <> const TFunc_Instances_ByteArray_writeShort::TMethod TFunc_Instances_ByteArray_writeShort::Method
    = &Instances::fl_utils::ByteArray::writeShort;
template <> const TFunc_Instances_ByteArray_writeUnsignedInt::TMethod TFunc_Instances_ByteArray_writeUnsignedInt::Method
    = &Instances::fl_utils::ByteArray::writeUnsignedInt;
template <> const TFunc_Instances_ByteArray_writeUTF::TMethod TFunc_Instances_ByteArray_writeUTF::Method
    = &Instances::fl_utils::ByteArray::writeUTF;
template <> const TFunc_Instances_ByteArray_writeUTFBytes::TMethod TFunc_Instances_ByteArray_writeUTFBytes::Method
    = &Instances::fl_utils::ByteArray::writeUTFBytes;
template <> const TFunc_Instances_ByteArray_writeFile::TMethod TFunc_Instances_ByteArray_writeFile::Method
    = &Instances::fl_utils::ByteArray::writeFile;
template <> const TFunc_Instances_ByteArray_deflate::TMethod TFunc_Instances_ByteArray_deflate::Method = &Instances::fl_utils::ByteArray::deflate;
template <> const TFunc_Instances_ByteArray_inflate::TMethod TFunc_Instances_ByteArray_inflate::Method = &Instances::fl_utils::ByteArray::inflate;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_utils {

ByteArray::ByteArray(InstanceTraits::Traits &t) :
    Object(t), Encoding(static_cast<Classes::fl_utils::ByteArray &>(t.GetConstructor()).GetDefEncoding()), Endian(endianBig),
    Position(0), Length(0) {
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_utils

void Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::bytesAvailableGet(unsigned long &result) {
    result = static_cast<unsigned long>(Data.GetSize()) - Position;
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_utils {

void ByteArray::lengthGet(unsigned long &result) {
    result = Length;
}

void ByteArray::lengthSet(const Value &result, unsigned long value) {
    Resize(value);
}

void ByteArray::positionGet(unsigned long &result) {
    result = Position;
}

void ByteArray::positionSet(const Value &result, unsigned long value) {
    Position = value;
}

void ByteArray::deflate(const Value &) {
    WARN_NOT_IMPLEMENTED("instance::ByteArray::deflate");
}

void ByteArray::inflate(const Value &) {
    WARN_NOT_IMPLEMENTED("instance::ByteArray::inflate");
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_utils

void Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::readBoolean(bool &result) {
    unsigned __int64 index = Position;
    if (index >= Data.GetSize()) {
        ThrowEOFError();
        return;
    }
    ++Position;
    result = Data.GetDataPtr()[index] != 0;
}

void Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::readByte(long &result) {
    unsigned __int64 index = Position;
    if (index >= Data.GetSize()) {
        ThrowEOFError();
        return;
    }
    ++Position;
    result = static_cast<signed char>(Data.GetDataPtr()[index]);
}

void Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::readBytes(const Scaleform::GFx::AS3::Value &result,
    Scaleform::GFx::AS3::Instances::fl_utils::ByteArray *bytes, unsigned long offset, unsigned long length) {
    unsigned long available = static_cast<unsigned long>(Data.GetSize()) - Position;
    if (!length) {
        length = available;
    } else if (length > available) {
        ThrowEOFError();
        return;
    }
    unsigned long newLength = offset + length;
    if (newLength >= bytes->Data.GetSize()) {
        unsigned __int64 size = bytes->Data.GetSize();
        if (newLength > size) {
            bytes->Data.Resize(newLength);
            memset(&bytes->Data.GetDataPtr()[size], 0, newLength - size);
        }
        bytes->Length = newLength;
        if (bytes->Position > bytes->Length)
            bytes->Position = bytes->Length;
    }
    if (Position + length > Data.GetSize()) {
        ThrowEOFError();
        return;
    }
    memcpy(&bytes->Data.GetDataPtr()[offset], &Data.GetDataPtr()[Position], length);
    Position += length;
}

void Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::readUnsignedByte(unsigned long &result) {
    unsigned __int64 index = Position;
    if (index >= Data.GetSize()) {
        ThrowEOFError();
        return;
    }
    ++Position;
    result = Data.GetDataPtr()[index];
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_utils {

void ByteArray::readUTFBytes(ASString &arASString, unsigned long aiValue) {
    ReadUTFBytes(arASString, aiValue);
}

void ByteArray::writeBoolean(const Value &result, bool abValue) {
    Write(abValue);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_utils

void Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::writeBytes(const Scaleform::GFx::AS3::Value &result,
    Scaleform::GFx::AS3::Instances::fl_utils::ByteArray *bytes, unsigned long offset, unsigned long length) {
    if (!bytes)
        return;
    unsigned long len = bytes->Length;
    unsigned long pos = offset;
    if (len < pos)
        pos = len;
    unsigned long count = length;
    if (!count)
        count = len - pos;
    unsigned long remaining = len - pos;
    if (count > remaining) {
        GetTraits().GetVM().ThrowRangeError(VM::Error(VM::eParamRangeError, GetTraits().GetVM()));
        return;
    }
    if (!count)
        return;
    Write(&bytes->Data.GetDataPtr()[pos], count);
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_utils {

CheckResult ByteArray::EOFError() {
    if (Position >= Data.GetSize()) {
        ThrowEOFError();
        return CheckResult(true);
    }
    return CheckResult(false);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_utils

void Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::Write(const void *src, unsigned long buff_size) {
    if (Position + buff_size >= Data.GetSize()) {
        unsigned long size = Position + buff_size;
        unsigned __int64 cur_size = Data.GetSize();
        if (size > cur_size) {
            Data.Resize(size);
            memset(&Data.GetDataPtr()[cur_size], 0, size - cur_size);
        }
        Length = size;
        if (Position > Length)
            Position = Length;
    } else if (Position + buff_size >= Length)
        Length = Position + buff_size;
    memcpy(&Data.GetDataPtr()[Position], src, buff_size);
    Position += buff_size;
}

void Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::Resize(unsigned long size) {
    unsigned __int64 oldSize = Data.GetSize();
    if (size > oldSize) {
        Data.Resize(size);
        memset(&Data.GetDataPtr()[oldSize], 0, size - oldSize);
    }
    Length = size;
    if (Position > Length)
        Position = Length;
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_utils {

void ByteArray::Set(unsigned long aiValue, unsigned char aucValue) {
    if (aiValue >= Length)
        Resize(aiValue + 1);
    Data[aiValue] = aucValue;
}

void ByteArray::Set(const void *apBuffer, unsigned __int64 aiValue) {
    Position = 0;
    Write(apBuffer, aiValue);
    Position = 0;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_utils

bool Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::HasProperty(const Scaleform::GFx::AS3::Multiname &prop_name,
    bool check_prototype) {
    unsigned long ind;
    if (AS3::GetArrayInd(prop_name, ind))
        return ind < Length;
    return Object::HasProperty(prop_name, check_prototype);
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_utils {

const TypeInfo *ByteArray::tit[68] = {
    &AS3::fl::uintTI,
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
    &AS3::fl::uintTI,
    NULL, &AS3::fl::uintTI,
    &AS3::fl::uintTI,
    NULL, &AS3::fl::uintTI,
    &AS3::fl::uintTI,
    NULL, &AS3::fl::uintTI,
    NULL,
    NULL,
    NULL,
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
    &AS3::fl::StringTI,
    NULL,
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
    NULL, NULL,
    NULL, &AS3::fl::StringTI,
};

const ThunkInfo ByteArray::ti[42] = {
    {TFunc_Instances_ByteArray_bytesAvailableGet::Func, &ByteArray::tit[0], "bytesAvailable", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_ByteArray_endianGet::Func, &ByteArray::tit[1], "endian", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_ByteArray_endianSet::Func, &ByteArray::tit[2], "endian", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_ByteArray_lengthGet::Func, &ByteArray::tit[4], "length", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_ByteArray_lengthSet::Func, &ByteArray::tit[5], "length", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_ByteArray_objectEncodingGet::Func, &ByteArray::tit[7], "objectEncoding", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_ByteArray_objectEncodingSet::Func, &ByteArray::tit[8], "objectEncoding", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0,
     NULL},
    {TFunc_Instances_ByteArray_positionGet::Func, &ByteArray::tit[10], "position", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_ByteArray_positionSet::Func, &ByteArray::tit[11], "position", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_ByteArray_clear::Func, &ByteArray::tit[13], "clear", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_ByteArray_compress::Func, &ByteArray::tit[14], "compress", NULL, Abc::NS_Public, CT_Method, 0, 1, 1, 0, NULL},
    {&ThunkInfo::EmptyFunc, &ByteArray::tit[15], "deflate", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &ByteArray::tit[16], "inflate", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_ByteArray_readBoolean::Func, &ByteArray::tit[17], "readBoolean", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_ByteArray_readByte::Func, &ByteArray::tit[18], "readByte", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_ByteArray_readBytes::Func, &ByteArray::tit[19], "readBytes", NULL, Abc::NS_Public, CT_Method, 1, 3, 0, 0, NULL},
    {TFunc_Instances_ByteArray_readDouble::Func, &ByteArray::tit[23], "readDouble", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_ByteArray_readFloat::Func, &ByteArray::tit[24], "readFloat", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_ByteArray_readInt::Func, &ByteArray::tit[25], "readInt", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_ByteArray_readMultiByte::Func, &ByteArray::tit[26], "readMultiByte", NULL, Abc::NS_Public, CT_Method, 2, 2, 0, 0,
     NULL},
    {TFunc_Instances_ByteArray_readObject::Func, &ByteArray::tit[29], "readObject", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_ByteArray_readShort::Func, &ByteArray::tit[30], "readShort", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_ByteArray_readUnsignedByte::Func, &ByteArray::tit[31], "readUnsignedByte", NULL, Abc::NS_Public, CT_Method, 0, 0, 0,
     0, NULL},
    {TFunc_Instances_ByteArray_readUnsignedInt::Func, &ByteArray::tit[32], "readUnsignedInt", NULL, Abc::NS_Public, CT_Method, 0, 0, 0,
     0, NULL},
    {TFunc_Instances_ByteArray_readUnsignedShort::Func, &ByteArray::tit[33], "readUnsignedShort", NULL, Abc::NS_Public, CT_Method, 0, 0,
     0, 0, NULL},
    {TFunc_Instances_ByteArray_readUTF::Func, &ByteArray::tit[34], "readUTF", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_ByteArray_readUTFBytes::Func, &ByteArray::tit[35], "readUTFBytes", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_ByteArray_toString::Func, &ByteArray::tit[37], "toString", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_ByteArray_uncompress::Func, &ByteArray::tit[38], "uncompress", NULL, Abc::NS_Public, CT_Method, 0, 1, 1, 0, NULL},
    {TFunc_Instances_ByteArray_writeBoolean::Func, &ByteArray::tit[39], "writeBoolean", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_ByteArray_writeByte::Func, &ByteArray::tit[41], "writeByte", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_ByteArray_writeBytes::Func, &ByteArray::tit[43], "writeBytes", NULL, Abc::NS_Public, CT_Method, 1, 3, 0, 0, NULL},
    {TFunc_Instances_ByteArray_writeDouble::Func, &ByteArray::tit[47], "writeDouble", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_ByteArray_writeFloat::Func, &ByteArray::tit[49], "writeFloat", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_ByteArray_writeInt::Func, &ByteArray::tit[51], "writeInt", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_ByteArray_writeMultiByte::Func, &ByteArray::tit[53], "writeMultiByte", NULL, Abc::NS_Public, CT_Method, 2, 2, 0, 0,
     NULL},
    {TFunc_Instances_ByteArray_writeObject::Func, &ByteArray::tit[56], "writeObject", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_ByteArray_writeShort::Func, &ByteArray::tit[58], "writeShort", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_ByteArray_writeUnsignedInt::Func, &ByteArray::tit[60], "writeUnsignedInt", NULL, Abc::NS_Public, CT_Method, 1, 1, 0,
     0, NULL},
    {TFunc_Instances_ByteArray_writeUTF::Func, &ByteArray::tit[62], "writeUTF", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_ByteArray_writeUTFBytes::Func, &ByteArray::tit[64], "writeUTFBytes", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0,
     NULL},
    {TFunc_Instances_ByteArray_writeFile::Func, &ByteArray::tit[66], "writeFile", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
};

ByteArray::ByteArray(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {
    SetArrayLike(true);
}

void ByteArray::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<ByteArray &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_utils

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_utils {

ByteArray::ByteArray(ClassTraits::Traits &t) :
    Class(t), DefEncoding(Instances::fl_utils::ByteArray::EncodingType(3)) {
}

void ByteArray::defaultObjectEncodingGet(unsigned long &result) {
    result = DefEncoding;
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_utils

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc1<Classes::fl_utils::ByteArray, Classes::fl_utils::ByteArray::mid_defaultObjectEncodingSet, const Value, unsigned long>
    TFunc_Classes_ByteArray_defaultObjectEncodingSet;
typedef ThunkFunc0<Classes::fl_utils::ByteArray, Classes::fl_utils::ByteArray::mid_defaultObjectEncodingGet, unsigned long>
    TFunc_Classes_ByteArray_defaultObjectEncodingGet;
typedef ThunkFunc1<Classes::fl_utils::ByteArray, Classes::fl_utils::ByteArray::mid_readFile, SPtr<Instances::fl_utils::ByteArray>,
                    const ASString &> TFunc_Classes_ByteArray_readFile;

template <> const TFunc_Classes_ByteArray_defaultObjectEncodingSet::TMethod TFunc_Classes_ByteArray_defaultObjectEncodingSet::Method
    = &Classes::fl_utils::ByteArray::defaultObjectEncodingSet;
template <> const TFunc_Classes_ByteArray_defaultObjectEncodingGet::TMethod TFunc_Classes_ByteArray_defaultObjectEncodingGet::Method
    = &Classes::fl_utils::ByteArray::defaultObjectEncodingGet;
template <> const TFunc_Classes_ByteArray_readFile::TMethod TFunc_Classes_ByteArray_readFile::Method
    = &Classes::fl_utils::ByteArray::readFile;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_utils {

const TypeInfo *ByteArray::tit[5] = {
    NULL, &AS3::fl::uintTI,
    &AS3::fl::uintTI,
    &AS3::fl_utils::ByteArrayTI, &AS3::fl::StringTI,
};

const ThunkInfo ByteArray::ti[3] = {
    {TFunc_Classes_ByteArray_defaultObjectEncodingSet::Func, &ByteArray::tit[0], "defaultObjectEncoding", NULL, Abc::NS_Public, CT_Set,
     1, 1, 0, 0, NULL},
    {TFunc_Classes_ByteArray_defaultObjectEncodingGet::Func, &ByteArray::tit[2], "defaultObjectEncoding", NULL, Abc::NS_Public, CT_Get,
     0, 0, 0, 0, NULL},
    {TFunc_Classes_ByteArray_readFile::Func, &ByteArray::tit[3], "readFile", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
};

ByteArray::ByteArray(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> ByteArray::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) ByteArray(vm, AS3::fl_utils::ByteArrayCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_utils::ByteArrayCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_utils

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_utils {

static const TypeInfo *ByteArrayImplements[3] = {&AS3::fl_utils::IDataInputTI, &AS3::fl_utils::IDataOutputTI, NULL};

const TypeInfo ByteArrayTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_utils::ByteArray::InstanceType),
    3, 0, 42, 0,
    "ByteArray", "flash.utils", &AS3::fl::ObjectTI,
    ByteArrayImplements
};

const ClassInfo ByteArrayCI = {
    &ByteArrayTI,
    ClassTraits::fl_utils::ByteArray::MakeClassTraits,
    ClassTraits::fl_utils::ByteArray::ti,
    NULL,
    InstanceTraits::fl_utils::ByteArray::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_utils

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_utils {

Dictionary::Dictionary(InstanceTraits::Traits &t) : Object(t), WeakKeys(false) {}

Dictionary::~Dictionary() {}

CheckResult Dictionary::SetProperty(const Multiname &arMultiname, const Value &arValue) {
    AddDynamicSlotValuePair(arMultiname.GetName(), arValue, SlotInfo::aNone);
    return CheckResult(true);
}

void Dictionary::AS3Constructor(unsigned int auiValue, const Value *apValue) {
    if (auiValue != 0 && apValue->Convert2Boolean())
        WeakKeys = true;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_utils

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_utils {

Dictionary::Dictionary(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {
    SetArrayLike(true);
    SetTraitsType(Traits_Dictionary);
}

void Dictionary::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<Dictionary &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_utils

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_utils {

Dictionary::Dictionary(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {
    SetTraitsType(Traits_Dictionary);
}

Pickable<Traits> Dictionary::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) Dictionary(vm, AS3::fl_utils::DictionaryCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_utils::DictionaryCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_utils

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_utils {

const TypeInfo DictionaryTI = {
    TypeInfo::CompileTime | TypeInfo::DynamicObject,
    sizeof(ClassTraits::fl_utils::Dictionary::InstanceType),
    0, 0, 0, 0,
    "Dictionary", "flash.utils", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo DictionaryCI = {
    &DictionaryTI,
    ClassTraits::fl_utils::Dictionary::MakeClassTraits,
    NULL,
    NULL,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_utils

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_utils {

Endian::Endian(ClassTraits::Traits &t) :
    Class(t), BIG_ENDIAN("bigEndian"), LITTLE_ENDIAN("littleEndian") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_utils

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_utils {

const MemberInfo Endian::mi[2] = {
    {"BIG_ENDIAN", NULL, offsetof(Classes::fl_utils::Endian, BIG_ENDIAN), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"LITTLE_ENDIAN", NULL, offsetof(Classes::fl_utils::Endian, LITTLE_ENDIAN), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

Endian::Endian(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> Endian::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) Endian(vm, AS3::fl_utils::EndianCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_utils::EndianCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_utils

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_utils {

const TypeInfo EndianTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_utils::Endian::InstanceType),
    0, 2, 0, 0,
    "Endian", "flash.utils", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo EndianCI = {
    &EndianTI,
    ClassTraits::fl_utils::Endian::MakeClassTraits,
    NULL,
    ClassTraits::fl_utils::Endian::mi,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_utils

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_utils {

IDataInput::IDataInput(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> IDataInput::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) IDataInput(vm, AS3::fl_utils::IDataInputCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_utils::IDataInputCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_utils

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_utils {

const TypeInfo *IDataInput_tit[27] = {
    &AS3::fl::uintTI,
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
    &AS3::fl::uintTI,
    NULL, &AS3::fl::uintTI,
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

const ThunkInfo IDataInput_ti[19] = {
    {&ThunkInfo::EmptyFunc, &IDataInput_tit[0], "bytesAvailable", "flash.utils:IDataInput", Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &IDataInput_tit[1], "endian", "flash.utils:IDataInput", Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &IDataInput_tit[2], "endian", "flash.utils:IDataInput", Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &IDataInput_tit[4], "objectEncoding", "flash.utils:IDataInput", Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &IDataInput_tit[5], "objectEncoding", "flash.utils:IDataInput", Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &IDataInput_tit[7], "readBoolean", "flash.utils:IDataInput", Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &IDataInput_tit[8], "readByte", "flash.utils:IDataInput", Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &IDataInput_tit[9], "readBytes", "flash.utils:IDataInput", Abc::NS_Public, CT_Method, 1, 3, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &IDataInput_tit[13], "readDouble", "flash.utils:IDataInput", Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &IDataInput_tit[14], "readFloat", "flash.utils:IDataInput", Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &IDataInput_tit[15], "readInt", "flash.utils:IDataInput", Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &IDataInput_tit[16], "readMultiByte", "flash.utils:IDataInput", Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &IDataInput_tit[19], "readObject", "flash.utils:IDataInput", Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &IDataInput_tit[20], "readShort", "flash.utils:IDataInput", Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &IDataInput_tit[21], "readUnsignedByte", "flash.utils:IDataInput", Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &IDataInput_tit[22], "readUnsignedInt", "flash.utils:IDataInput", Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &IDataInput_tit[23], "readUnsignedShort", "flash.utils:IDataInput", Abc::NS_Public, CT_Method, 0, 0, 0, 0,
     NULL},
    {&ThunkInfo::EmptyFunc, &IDataInput_tit[24], "readUTF", "flash.utils:IDataInput", Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &IDataInput_tit[25], "readUTFBytes", "flash.utils:IDataInput", Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
};

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_utils

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_utils {

const TypeInfo IDataInputTI = {
    TypeInfo::CompileTime | TypeInfo::TypeInterface,
    sizeof(ClassTraits::fl_utils::IDataInput::InstanceType),
    0, 0, 19, 0,
    "IDataInput", "flash.utils", NULL,
    TypeInfo::None
};

const ClassInfo IDataInputCI = {
    &IDataInputTI,
    ClassTraits::fl_utils::IDataInput::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_utils::IDataInput_ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_utils

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_utils {

IDataOutput::IDataOutput(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> IDataOutput::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) IDataOutput(vm, AS3::fl_utils::IDataOutputCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_utils::IDataOutputCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_utils

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_utils {

const TypeInfo *IDataOutput_tit[33] = {
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
    &AS3::fl::uintTI,
    NULL, &AS3::fl::uintTI,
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

const ThunkInfo IDataOutput_ti[16] = {
    {&ThunkInfo::EmptyFunc, &IDataOutput_tit[0], "endian", "flash.utils:IDataOutput", Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &IDataOutput_tit[1], "endian", "flash.utils:IDataOutput", Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &IDataOutput_tit[3], "objectEncoding", "flash.utils:IDataOutput", Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &IDataOutput_tit[4], "objectEncoding", "flash.utils:IDataOutput", Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &IDataOutput_tit[6], "writeBoolean", "flash.utils:IDataOutput", Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &IDataOutput_tit[8], "writeByte", "flash.utils:IDataOutput", Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &IDataOutput_tit[10], "writeBytes", "flash.utils:IDataOutput", Abc::NS_Public, CT_Method, 1, 3, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &IDataOutput_tit[14], "writeDouble", "flash.utils:IDataOutput", Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &IDataOutput_tit[16], "writeFloat", "flash.utils:IDataOutput", Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &IDataOutput_tit[18], "writeInt", "flash.utils:IDataOutput", Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &IDataOutput_tit[20], "writeMultiByte", "flash.utils:IDataOutput", Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &IDataOutput_tit[23], "writeObject", "flash.utils:IDataOutput", Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &IDataOutput_tit[25], "writeShort", "flash.utils:IDataOutput", Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &IDataOutput_tit[27], "writeUnsignedInt", "flash.utils:IDataOutput", Abc::NS_Public, CT_Method, 1, 1, 0, 0,
     NULL},
    {&ThunkInfo::EmptyFunc, &IDataOutput_tit[29], "writeUTF", "flash.utils:IDataOutput", Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &IDataOutput_tit[31], "writeUTFBytes", "flash.utils:IDataOutput", Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
};

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_utils

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_utils {

const TypeInfo IDataOutputTI = {
    TypeInfo::CompileTime | TypeInfo::TypeInterface,
    sizeof(ClassTraits::fl_utils::IDataOutput::InstanceType),
    0, 0, 16, 0,
    "IDataOutput", "flash.utils", NULL,
    TypeInfo::None
};

const ClassInfo IDataOutputCI = {
    &IDataOutputTI,
    ClassTraits::fl_utils::IDataOutput::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_utils::IDataOutput_ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_utils

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_utils {

IExternalizable::IExternalizable(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> IExternalizable::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) IExternalizable(vm, AS3::fl_utils::IExternalizableCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_utils::IExternalizableCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_utils

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_utils {

const TypeInfo *IExternalizable_tit[4] = {
    NULL, &AS3::fl_utils::IDataInputTI,
    NULL, &AS3::fl_utils::IDataOutputTI,
};

const ThunkInfo IExternalizable_ti[2] = {
    {&ThunkInfo::EmptyFunc, &IExternalizable_tit[0], "readExternal", "flash.utils:IExternalizable", Abc::NS_Public, CT_Method, 1, 1, 0,
     0, NULL},
    {&ThunkInfo::EmptyFunc, &IExternalizable_tit[2], "writeExternal", "flash.utils:IExternalizable", Abc::NS_Public, CT_Method, 1, 1, 0,
     0, NULL},
};

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_utils

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_utils {

const TypeInfo IExternalizableTI = {
    TypeInfo::CompileTime | TypeInfo::TypeInterface,
    sizeof(ClassTraits::fl_utils::IExternalizable::InstanceType),
    0, 0, 2, 0,
    "IExternalizable", "flash.utils", NULL,
    TypeInfo::None
};

const ClassInfo IExternalizableCI = {
    &IExternalizableTI,
    ClassTraits::fl_utils::IExternalizable::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_utils::IExternalizable_ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_utils

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc2<Instances::fl_utils::Proxy, Instances::fl_utils::Proxy::mid_flash_proxycallProperty, Value, unsigned int,
                    const Value *> TFunc_Instances_Proxy_flash_proxycallProperty;
typedef ThunkFunc1<Instances::fl_utils::Proxy, Instances::fl_utils::Proxy::mid_flash_proxydeleteProperty, bool, const Value &>
    TFunc_Instances_Proxy_flash_proxydeleteProperty;
typedef ThunkFunc1<Instances::fl_utils::Proxy, Instances::fl_utils::Proxy::mid_flash_proxygetDescendants, Value, const Value &>
    TFunc_Instances_Proxy_flash_proxygetDescendants;
typedef ThunkFunc1<Instances::fl_utils::Proxy, Instances::fl_utils::Proxy::mid_flash_proxygetProperty, Value, const Value &>
    TFunc_Instances_Proxy_flash_proxygetProperty;
typedef ThunkFunc1<Instances::fl_utils::Proxy, Instances::fl_utils::Proxy::mid_flash_proxyhasProperty, bool, const Value &>
    TFunc_Instances_Proxy_flash_proxyhasProperty;
typedef ThunkFunc1<Instances::fl_utils::Proxy, Instances::fl_utils::Proxy::mid_flash_proxyisAttribute, bool, const Value &>
    TFunc_Instances_Proxy_flash_proxyisAttribute;
typedef ThunkFunc1<Instances::fl_utils::Proxy, Instances::fl_utils::Proxy::mid_flash_proxynextName, ASString, long>
    TFunc_Instances_Proxy_flash_proxynextName;
typedef ThunkFunc1<Instances::fl_utils::Proxy, Instances::fl_utils::Proxy::mid_flash_proxynextNameIndex, long, long>
    TFunc_Instances_Proxy_flash_proxynextNameIndex;
typedef ThunkFunc1<Instances::fl_utils::Proxy, Instances::fl_utils::Proxy::mid_flash_proxynextValue, Value, long>
    TFunc_Instances_Proxy_flash_proxynextValue;
typedef ThunkFunc2<Instances::fl_utils::Proxy, Instances::fl_utils::Proxy::mid_flash_proxysetProperty, const Value, const Value &,
                    const Value &> TFunc_Instances_Proxy_flash_proxysetProperty;

template <> const TFunc_Instances_Proxy_flash_proxycallProperty::TMethod TFunc_Instances_Proxy_flash_proxycallProperty::Method
    = &Instances::fl_utils::Proxy::flash_proxycallProperty;
template <> const TFunc_Instances_Proxy_flash_proxydeleteProperty::TMethod TFunc_Instances_Proxy_flash_proxydeleteProperty::Method
    = &Instances::fl_utils::Proxy::flash_proxydeleteProperty;
template <> const TFunc_Instances_Proxy_flash_proxygetDescendants::TMethod TFunc_Instances_Proxy_flash_proxygetDescendants::Method
    = &Instances::fl_utils::Proxy::flash_proxygetDescendants;
template <> const TFunc_Instances_Proxy_flash_proxygetProperty::TMethod TFunc_Instances_Proxy_flash_proxygetProperty::Method
    = &Instances::fl_utils::Proxy::flash_proxygetProperty;
template <> const TFunc_Instances_Proxy_flash_proxyhasProperty::TMethod TFunc_Instances_Proxy_flash_proxyhasProperty::Method
    = &Instances::fl_utils::Proxy::flash_proxyhasProperty;
template <> const TFunc_Instances_Proxy_flash_proxyisAttribute::TMethod TFunc_Instances_Proxy_flash_proxyisAttribute::Method
    = &Instances::fl_utils::Proxy::flash_proxyisAttribute;
template <> const TFunc_Instances_Proxy_flash_proxynextName::TMethod TFunc_Instances_Proxy_flash_proxynextName::Method
    = &Instances::fl_utils::Proxy::flash_proxynextName;
template <> const TFunc_Instances_Proxy_flash_proxynextNameIndex::TMethod TFunc_Instances_Proxy_flash_proxynextNameIndex::Method
    = &Instances::fl_utils::Proxy::flash_proxynextNameIndex;
template <> const TFunc_Instances_Proxy_flash_proxynextValue::TMethod TFunc_Instances_Proxy_flash_proxynextValue::Method
    = &Instances::fl_utils::Proxy::flash_proxynextValue;
template <> const TFunc_Instances_Proxy_flash_proxysetProperty::TMethod TFunc_Instances_Proxy_flash_proxysetProperty::Method
    = &Instances::fl_utils::Proxy::flash_proxysetProperty;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_utils {

Proxy::Proxy(InstanceTraits::Traits &t) :
    Object(t), callPropertyInd(-1), deletePropertyInd(-1), getDescendantsInd(-1), getPropertyInd(-1), hasPropertyInd(-1),
    isAttributeInd(-1), nextNameInd(-1), nextNameIndexInd(-1), nextValueInd(-1), setPropertyInd(-1) {
}

void Proxy::flash_proxyisAttribute(bool &, const Value &) {
    WARN_NOT_IMPLEMENTED("instance::Proxy::flash_proxyisAttribute");
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_utils

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_utils {

const TypeInfo *Proxy::tit[21] = {
    NULL, NULL,
    &AS3::fl::BooleanTI, NULL,
    NULL, NULL,
    NULL, NULL,
    &AS3::fl::BooleanTI, NULL,
    &AS3::fl::BooleanTI, NULL,
    &AS3::fl::StringTI, &AS3::fl::int_TI,
    &AS3::fl::int_TI, &AS3::fl::int_TI,
    NULL, &AS3::fl::int_TI,
    NULL, NULL, NULL,
};

const ThunkInfo Proxy::ti[10] = {
    {TFunc_Instances_Proxy_flash_proxycallProperty::Func, &Proxy::tit[0], "callProperty", NS_AS3, Abc::NS_Public, CT_Method, 0,
     SF_AS3_VARARGNUM, 1, 0, NULL},
    {TFunc_Instances_Proxy_flash_proxydeleteProperty::Func, &Proxy::tit[2], "deleteProperty", NS_AS3, Abc::NS_Public, CT_Method, 1, 1, 0,
     0, NULL},
    {TFunc_Instances_Proxy_flash_proxygetDescendants::Func, &Proxy::tit[4], "getDescendants", NS_AS3, Abc::NS_Public, CT_Method, 1, 1, 0,
     0, NULL},
    {TFunc_Instances_Proxy_flash_proxygetProperty::Func, &Proxy::tit[6], "getProperty", NS_AS3, Abc::NS_Public, CT_Method, 1, 1, 0, 0,
     NULL},
    {TFunc_Instances_Proxy_flash_proxyhasProperty::Func, &Proxy::tit[8], "hasProperty", NS_AS3, Abc::NS_Public, CT_Method, 1, 1, 0, 0,
     NULL},
    {TFunc_Instances_Proxy_flash_proxyisAttribute::Func, &Proxy::tit[10], "isAttribute", NS_AS3, Abc::NS_Public, CT_Method, 1, 1, 0, 0,
     NULL},
    {TFunc_Instances_Proxy_flash_proxynextName::Func, &Proxy::tit[12], "nextName", NS_AS3, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Proxy_flash_proxynextNameIndex::Func, &Proxy::tit[14], "nextNameIndex", NS_AS3, Abc::NS_Public, CT_Method, 1, 1, 0,
     0, NULL},
    {TFunc_Instances_Proxy_flash_proxynextValue::Func, &Proxy::tit[16], "nextValue", NS_AS3, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Proxy_flash_proxysetProperty::Func, &Proxy::tit[18], "setProperty", NS_AS3, Abc::NS_Public, CT_Method, 2, 2, 0, 0,
     NULL},
};

Proxy::Proxy(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

void Proxy::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<Proxy &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_utils

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_utils {

Proxy::Proxy(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> Proxy::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) Proxy(vm, AS3::fl_utils::ProxyCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_utils::ProxyCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_utils

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_utils {

const TypeInfo ProxyTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_utils::Proxy::InstanceType),
    0, 0, 10, 0,
    "Proxy", "flash.utils", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo ProxyCI = {
    &ProxyTI,
    ClassTraits::fl_utils::Proxy::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_utils::Proxy::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_utils

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_utils::Timer, Instances::fl_utils::Timer::mid_currentCountGet, long> TFunc_Instances_Timer_currentCountGet;
typedef ThunkFunc0<Instances::fl_utils::Timer, Instances::fl_utils::Timer::mid_delayGet, double> TFunc_Instances_Timer_delayGet;
typedef ThunkFunc1<Instances::fl_utils::Timer, Instances::fl_utils::Timer::mid_delaySet, const Value, double>
    TFunc_Instances_Timer_delaySet;
typedef ThunkFunc0<Instances::fl_utils::Timer, Instances::fl_utils::Timer::mid_repeatCountGet, long> TFunc_Instances_Timer_repeatCountGet;
typedef ThunkFunc1<Instances::fl_utils::Timer, Instances::fl_utils::Timer::mid_repeatCountSet, const Value, long>
    TFunc_Instances_Timer_repeatCountSet;
typedef ThunkFunc0<Instances::fl_utils::Timer, Instances::fl_utils::Timer::mid_runningGet, bool> TFunc_Instances_Timer_runningGet;
typedef ThunkFunc0<Instances::fl_utils::Timer, Instances::fl_utils::Timer::mid_reset, const Value> TFunc_Instances_Timer_reset;
typedef ThunkFunc0<Instances::fl_utils::Timer, Instances::fl_utils::Timer::mid_start, const Value> TFunc_Instances_Timer_start;
typedef ThunkFunc0<Instances::fl_utils::Timer, Instances::fl_utils::Timer::mid_stop, const Value> TFunc_Instances_Timer_stop;

template <> const TFunc_Instances_Timer_currentCountGet::TMethod TFunc_Instances_Timer_currentCountGet::Method
    = &Instances::fl_utils::Timer::currentCountGet;
template <> const TFunc_Instances_Timer_delayGet::TMethod TFunc_Instances_Timer_delayGet::Method = &Instances::fl_utils::Timer::delayGet;
template <> const TFunc_Instances_Timer_delaySet::TMethod TFunc_Instances_Timer_delaySet::Method = &Instances::fl_utils::Timer::delaySet;
template <> const TFunc_Instances_Timer_repeatCountGet::TMethod TFunc_Instances_Timer_repeatCountGet::Method
    = &Instances::fl_utils::Timer::repeatCountGet;
template <> const TFunc_Instances_Timer_repeatCountSet::TMethod TFunc_Instances_Timer_repeatCountSet::Method
    = &Instances::fl_utils::Timer::repeatCountSet;
template <> const TFunc_Instances_Timer_runningGet::TMethod TFunc_Instances_Timer_runningGet::Method
    = &Instances::fl_utils::Timer::runningGet;
template <> const TFunc_Instances_Timer_reset::TMethod TFunc_Instances_Timer_reset::Method = &Instances::fl_utils::Timer::reset;
template <> const TFunc_Instances_Timer_start::TMethod TFunc_Instances_Timer_start::Method = &Instances::fl_utils::Timer::start;
template <> const TFunc_Instances_Timer_stop::TMethod TFunc_Instances_Timer_stop::Method = &Instances::fl_utils::Timer::stop;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_utils {

Timer::Timer(InstanceTraits::Traits &t) : EventDispatcher(t), RepeatCount(0), CurrentCount(0), Delay(0) {}

void Timer::currentCountGet(long &result) {
    if (pCoreTimer)
        result = pCoreTimer->GetCurrentCount();
    else
        result = CurrentCount;
}

void Timer::delayGet(double &result) {
    result = Delay;
}

void Timer::delaySet(const Value &result, double value) {
    Delay = value;
}

void Timer::repeatCountGet(long &result) {
    result = RepeatCount;
}

void Timer::repeatCountSet(const Value &result, long value) {
    RepeatCount = value;
}

void Timer::runningGet(bool &result) {
    if (pCoreTimer && pCoreTimer->IsActive())
        result = true;
    else
        result = false;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_utils

void Scaleform::GFx::AS3::Instances::fl_utils::Timer::stop(const Scaleform::GFx::AS3::Value &result) {
    if (pCoreTimer) {
        if ((*pCoreTimer).IsActive()) {
            MovieImpl *movie = static_cast<ASVM *>(&GetTraits().GetVM())->GetMovieImpl();
            movie->ClearIntervalTimer((*pCoreTimer).GetId());
        }
    }
    pCoreTimer.Clear();
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_utils {

const TypeInfo *Timer::tit[11] = {
    &AS3::fl::int_TI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::int_TI,
    NULL, &AS3::fl::int_TI,
    &AS3::fl::BooleanTI,
    NULL,
    NULL,
    NULL,
};

const ThunkInfo Timer::ti[9] = {
    {TFunc_Instances_Timer_currentCountGet::Func, &Timer::tit[0], "currentCount", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Timer_delayGet::Func, &Timer::tit[1], "delay", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Timer_delaySet::Func, &Timer::tit[2], "delay", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Timer_repeatCountGet::Func, &Timer::tit[4], "repeatCount", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Timer_repeatCountSet::Func, &Timer::tit[5], "repeatCount", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Timer_runningGet::Func, &Timer::tit[7], "running", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Timer_reset::Func, &Timer::tit[8], "reset", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Timer_start::Func, &Timer::tit[9], "start", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Timer_stop::Func, &Timer::tit[10], "stop", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

Timer::Timer(VM &vm, const ClassInfo &ci) : fl_events::EventDispatcher(vm, ci) {}

void Timer::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<Timer &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_utils

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_utils {

Timer::Timer(VM &vm, const ClassInfo &ci) : fl_events::EventDispatcher(vm, ci) {}

Pickable<Traits> Timer::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) Timer(vm, AS3::fl_utils::TimerCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_utils::TimerCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_utils

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_utils {

const TypeInfo TimerTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_utils::Timer::InstanceType),
    0, 0, 9, 0,
    "Timer", "flash.utils", &AS3::fl_events::EventDispatcherTI,
    TypeInfo::None
};

const ClassInfo TimerCI = {
    &TimerTI,
    ClassTraits::fl_utils::Timer::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_utils::Timer::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_utils

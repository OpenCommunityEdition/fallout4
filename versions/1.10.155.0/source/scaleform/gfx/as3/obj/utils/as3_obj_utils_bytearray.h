#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/kernel/sf_alg.h"
#include "scaleform/kernel/sf_array.h"

namespace Scaleform { struct ArrayDefaultPolicy; template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class AbsoluteIndex; class CheckResult; class Multiname; class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_utils { class ByteArray; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_utils { class ByteArray; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_utils { class ByteArray; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_utils { class ByteArray; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_utils {

extern const Scaleform::GFx::AS3::TypeInfo ByteArrayTI;
extern const Scaleform::GFx::AS3::ClassInfo ByteArrayCI;

}  // namespace fl_utils

namespace Instances {

namespace fl_utils {

class ByteArray : public Scaleform::GFx::AS3::Instances::fl::Object {
public:
    enum EncodingType {
        encAMF0,
        encAMF3 = 3,
    };
    enum EndianType {
        endianBig,
        endianLittle,
    };
    enum MethodID {
        mid_bytesAvailableGet,
        mid_endianGet,
        mid_endianSet,
        mid_lengthGet,
        mid_lengthSet,
        mid_objectEncodingGet,
        mid_objectEncodingSet,
        mid_positionGet,
        mid_positionSet,
        mid_clear,
        mid_compress,
        mid_deflate,
        mid_inflate,
        mid_readBoolean,
        mid_readByte,
        mid_readBytes,
        mid_readDouble,
        mid_readFloat,
        mid_readInt,
        mid_readMultiByte,
        mid_readObject,
        mid_readShort,
        mid_readUnsignedByte,
        mid_readUnsignedInt,
        mid_readUnsignedShort,
        mid_readUTF,
        mid_readUTFBytes,
        mid_toString,
        mid_uncompress,
        mid_writeBoolean,
        mid_writeByte,
        mid_writeBytes,
        mid_writeDouble,
        mid_writeFloat,
        mid_writeInt,
        mid_writeMultiByte,
        mid_writeObject,
        mid_writeShort,
        mid_writeUnsignedInt,
        mid_writeUTF,
        mid_writeUTFBytes,
        mid_writeFile,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_utils::ByteArray SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_utils::ByteArray ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_utils::ByteArray TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_utils::ByteArray;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_utils::ByteArrayTI; }
protected:
    ByteArray(Scaleform::GFx::AS3::InstanceTraits::Traits &, Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::EncodingType);
    ByteArray(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    void ThrowEOFError();
    void ThrowMemoryError();
    Scaleform::GFx::AS3::CheckResult EOFError();
    unsigned long GetAvailableNum() const { return Data.GetSize() - Position; }
    void Resize(unsigned long);
    static Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::EndianType GetNativeEndian() { return endianLittle; }
    static Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::EndianType GetDefaultEndian() { return endianBig; }
    Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::EndianType GetEndian() const { return Endian; }
    static bool IsUTF8BOM(const char *apString) { return *apString == -17 && apString[1] == -69 && apString[2] == -65; }
    static bool IsUTF16BE(const char *apString) { return *apString == -2 && apString[1] == -1; }
    static bool IsUTF16LE(const char *apString) { return *apString == -1 && apString[1] == -2; }
    Scaleform::GFx::AS3::CheckResult Read(void *, unsigned long);
    Scaleform::GFx::AS3::CheckResult CanRead(unsigned long aiValue) {
        return Scaleform::GFx::AS3::CheckResult(Position + aiValue <= Data.GetSize());
    }
    void Write(short);
    void Write(unsigned short v) {
        if (GetEndian() != GetNativeEndian())
            v = Alg::ByteUtil::SwapOrder(v);
        Write(&v, sizeof(v));
    }

    void Write(char);
    void Write(unsigned char);
    void Write(bool);
    void Write(const void *, unsigned long);
    unsigned short ReadU16();
    short ReadS16() {
        SInt16 v;
        const UInt32 end = Position + sizeof(v);
        if (end > Data.GetSize())
            ThrowEOFError();
        else {
            v = *reinterpret_cast<const SInt16 *>(Data.GetDataPtr() + Position);
            Position = end;
            if (GetEndian() != GetNativeEndian())
                v = Alg::ByteUtil::SwapOrder(v);
        }
        return v;
    }

    Scaleform::GFx::AS3::CheckResult ReadUTFBytes(Scaleform::GFx::ASString &, unsigned long);
public:
    void Get(void *, unsigned __int64);
    unsigned char Get(unsigned long) const;
    void Set(const void *, unsigned __int64);
    void Set(unsigned long, unsigned char);
    unsigned long GetLength() const { return Length; }
    void * GetDataPtr() { return Data.GetDataPtr(); }
    const void * GetDataPtr() const;
    virtual Scaleform::GFx::AS3::CheckResult SetProperty(const Scaleform::GFx::AS3::Multiname &, const Scaleform::GFx::AS3::Value &);
    virtual Scaleform::GFx::AS3::CheckResult GetProperty(const Scaleform::GFx::AS3::Multiname &, Scaleform::GFx::AS3::Value &);
    virtual void GetDynamicProperty(Scaleform::GFx::AS3::AbsoluteIndex, Scaleform::GFx::AS3::Value &);
    virtual bool HasProperty(const Scaleform::GFx::AS3::Multiname &, bool);
    unsigned long bytesAvailableGet();
    void bytesAvailableGet(unsigned long &);
    Scaleform::GFx::ASString endianGet();
    void endianGet(Scaleform::GFx::ASString &);
    void endianSet(const Scaleform::GFx::ASString &);
    void endianSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
    unsigned long lengthGet();
    void lengthGet(unsigned long &);
    void lengthSet(unsigned long value) { lengthSet(Value::GetUndefined(), value); }
    void lengthSet(const Scaleform::GFx::AS3::Value &, unsigned long);
    unsigned long objectEncodingGet();
    void objectEncodingGet(unsigned long &);
    void objectEncodingSet(unsigned long);
    void objectEncodingSet(const Scaleform::GFx::AS3::Value &, unsigned long);
    unsigned long positionGet();
    void positionGet(unsigned long &);
    void positionSet(unsigned long);
    void positionSet(const Scaleform::GFx::AS3::Value &, unsigned long);
    void clear();
    void clear(const Scaleform::GFx::AS3::Value &);
    void compress(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    void deflate(const Scaleform::GFx::AS3::Value &);
    void inflate(const Scaleform::GFx::AS3::Value &);
    bool readBoolean();
    void readBoolean(bool &);
    long readByte();
    void readByte(long &);
    void readBytes(Scaleform::GFx::AS3::Instances::fl_utils::ByteArray *, unsigned long, unsigned long);
    void readBytes(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_utils::ByteArray *, unsigned long, unsigned long);
    double readDouble();
    void readDouble(double &);
    double readFloat();
    void readFloat(double &);
    long readInt();
    void readInt(long &);
    Scaleform::GFx::ASString readMultiByte(unsigned long, const Scaleform::GFx::ASString &);
    void readMultiByte(Scaleform::GFx::ASString &, unsigned long, const Scaleform::GFx::ASString &);
    Scaleform::GFx::AS3::Value readObject();
    void readObject(Scaleform::GFx::AS3::Value &);
    long readShort();
    void readShort(long &);
    unsigned long readUnsignedByte();
    void readUnsignedByte(unsigned long &);
    unsigned long readUnsignedInt() {
        unsigned long ulValue;
        readUnsignedInt(ulValue);
        return ulValue;
    }
    void readUnsignedInt(unsigned long &);
    unsigned long readUnsignedShort();
    void readUnsignedShort(unsigned long &);
    Scaleform::GFx::ASString readUTF();
    void readUTF(Scaleform::GFx::ASString &);
    Scaleform::GFx::ASString readUTFBytes(unsigned long);
    void readUTFBytes(Scaleform::GFx::ASString &, unsigned long);
    Scaleform::GFx::ASString toString();
    void toString(Scaleform::GFx::ASString &);
    void uncompress(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    void writeBoolean(bool);
    void writeBoolean(const Scaleform::GFx::AS3::Value &, bool);
    void writeByte(long);
    void writeByte(const Scaleform::GFx::AS3::Value &, long);
    void writeBytes(Scaleform::GFx::AS3::Instances::fl_utils::ByteArray *, unsigned long, unsigned long);
    void writeBytes(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_utils::ByteArray *, unsigned long, unsigned long);
    void writeDouble(double);
    void writeDouble(const Scaleform::GFx::AS3::Value &, double);
    void writeFloat(double);
    void writeFloat(const Scaleform::GFx::AS3::Value &, double);
    void writeInt(long);
    void writeInt(const Scaleform::GFx::AS3::Value &, long);
    void writeMultiByte(const Scaleform::GFx::ASString &, const Scaleform::GFx::ASString &);
    void writeMultiByte(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &, const Scaleform::GFx::ASString &);
    void writeObject(const Scaleform::GFx::AS3::Value &);
    void writeObject(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    void writeShort(long);
    void writeShort(const Scaleform::GFx::AS3::Value &, long);
    void writeUnsignedInt(unsigned long aiValue) { writeUnsignedInt(Scaleform::GFx::AS3::Value::GetUndefined(), aiValue); }
    void writeUnsignedInt(const Scaleform::GFx::AS3::Value &, unsigned long);
    void writeUTF(const Scaleform::GFx::ASString &);
    void writeUTF(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
    void writeUTFBytes(const Scaleform::GFx::AS3::Value &);
    void writeUTFBytes(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    void writeFile(const Scaleform::GFx::ASString &);
    void writeFile(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
protected:
    static const char * ASCII_Names[0];
    static const char * UTF8_Names[0];
    static const char * UTF16_Names[0];
    Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::EncodingType Encoding : 3;  // 0x40
    Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::EndianType Endian : 2;  // 0x40
    unsigned long Position;  // 0x44
    unsigned long Length;  // 0x48
    Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy> Data;  // 0x50
};

}  // namespace fl_utils

}  // namespace Instances

namespace InstanceTraits {

namespace fl_utils {

class ByteArray : public Scaleform::GFx::AS3::InstanceTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_utils::ByteArray InstanceType;
    ByteArray(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_utils::ByteArray &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_utils::ByteArray &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[42];
    static const Scaleform::GFx::AS3::TypeInfo * tit[68];
};

}  // namespace fl_utils

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_utils {

class ByteArray : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_utils::ByteArray ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_utils::ByteArray InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_utils::ByteArray InstanceType;
    ByteArray(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[3];
    static const Scaleform::GFx::AS3::TypeInfo * tit[5];
};

}  // namespace fl_utils

}  // namespace ClassTraits

namespace Classes {

namespace fl_utils {

class ByteArray : public Scaleform::GFx::AS3::Class {
public:
    enum MethodID {
        mid_defaultObjectEncodingSet,
        mid_defaultObjectEncodingGet,
        mid_readFile,
    };
    typedef Scaleform::GFx::AS3::Classes::fl_utils::ByteArray SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_utils::ByteArray ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_utils::ByteArray;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_utils::ByteArrayTI; }
    ByteArray(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_utils::ByteArray & GetSelf();
public:
    Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::EncodingType GetDefEncoding() const { return DefEncoding; }
    void defaultObjectEncodingSet(unsigned long);
    void defaultObjectEncodingSet(const Scaleform::GFx::AS3::Value &, unsigned long);
    unsigned long defaultObjectEncodingGet();
    void defaultObjectEncodingGet(unsigned long &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray> readFile(const Scaleform::GFx::ASString &);
    void readFile(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray> &, const Scaleform::GFx::ASString &);
    Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::EncodingType DefEncoding;  // 0x50
};

}  // namespace fl_utils

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform

#pragma once
#include "scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_net { class Socket; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_net { class Socket; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_net { class Socket; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_utils { class ByteArray; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_net { class Socket; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_net {

extern const Scaleform::GFx::AS3::TypeInfo SocketTI;
extern const Scaleform::GFx::AS3::ClassInfo SocketCI;

}  // namespace fl_net

namespace Instances {

namespace fl_net {

class Socket : public Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher {
public:
    enum EncodingType {
        encAMF0,
        encAMF3 = 3,
        encDefault = 3,
    };
    enum EndianType {
        endianBig,
        endianLittle,
    };
    enum MethodID {
        mid_bytesAvailableGet,
        mid_bytesPendingGet,
        mid_connectedGet,
        mid_endianGet,
        mid_endianSet,
        mid_localAddressGet,
        mid_localPortGet,
        mid_objectEncodingGet,
        mid_objectEncodingSet,
        mid_remoteAddressGet,
        mid_remotePortGet,
        mid_timeoutGet,
        mid_timeoutSet,
        mid_close,
        mid_connect,
        mid_flush,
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
    };
    typedef Scaleform::GFx::AS3::Instances::fl_net::Socket SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_net::Socket ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_net::Socket TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_net::Socket;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_net::SocketTI; }
protected:
    Socket(Scaleform::GFx::AS3::InstanceTraits::Traits &);
public:
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
    static Scaleform::GFx::AS3::Instances::fl_net::Socket::EndianType GetNativeEndian();
    Scaleform::GFx::AS3::Instances::fl_net::Socket::EndianType GetEndian() const;
    static bool IsUTF8BOM(const char *);
    static bool IsUTF16BE(const char *);
    static bool IsUTF16LE(const char *);
    void ExecuteCloseEvent();
    void ExecuteConnectEvent();
    void ExecuteSocketDataEvent(unsigned long, unsigned long);
    void ExecuteIOErrorEvent(const char *);
protected:
    void ThrowEOFError();
    void ThrowIOError();
public:
    unsigned long bytesAvailableGet();
    void bytesAvailableGet(unsigned long &);
    unsigned long bytesPendingGet();
    void bytesPendingGet(unsigned long &);
    bool connectedGet();
    void connectedGet(bool &);
    Scaleform::GFx::ASString endianGet();
    void endianGet(Scaleform::GFx::ASString &);
    void endianSet(const Scaleform::GFx::ASString &);
    void endianSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
    Scaleform::GFx::ASString localAddressGet();
    void localAddressGet(Scaleform::GFx::ASString &);
    long localPortGet();
    void localPortGet(long &);
    unsigned long objectEncodingGet();
    void objectEncodingGet(unsigned long &);
    void objectEncodingSet(unsigned long);
    void objectEncodingSet(const Scaleform::GFx::AS3::Value &, unsigned long);
    Scaleform::GFx::ASString remoteAddressGet();
    void remoteAddressGet(Scaleform::GFx::ASString &);
    long remotePortGet();
    void remotePortGet(long &);
    unsigned long timeoutGet();
    void timeoutGet(unsigned long &);
    void timeoutSet(unsigned long);
    void timeoutSet(const Scaleform::GFx::AS3::Value &, unsigned long);
    void close();
    void close(const Scaleform::GFx::AS3::Value &);
    void connect(const Scaleform::GFx::ASString &, long) { Scaleform::GFx::AS3::Value::GetUndefined(); }
    void connect(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &, long);
    void flush();
    void flush(const Scaleform::GFx::AS3::Value &);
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
    unsigned long readUnsignedInt();
    void readUnsignedInt(unsigned long &);
    unsigned long readUnsignedShort();
    void readUnsignedShort(unsigned long &);
    Scaleform::GFx::ASString readUTF();
    void readUTF(Scaleform::GFx::ASString &);
    Scaleform::GFx::ASString readUTFBytes(unsigned long);
    void readUTFBytes(Scaleform::GFx::ASString &, unsigned long);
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
    void writeUnsignedInt(unsigned long);
    void writeUnsignedInt(const Scaleform::GFx::AS3::Value &, unsigned long);
    void writeUTF(const Scaleform::GFx::ASString &);
    void writeUTF(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
    void writeUTFBytes(const Scaleform::GFx::ASString &);
    void writeUTFBytes(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
protected:
    static const char * ASCII_Names[0];
    static const char * UTF8_Names[0];
    static const char * UTF16_Names[0];
    Scaleform::GFx::AS3::Instances::fl_net::Socket::EncodingType ObjectEncodingValue : 3;  // 0x58
    Scaleform::GFx::AS3::Instances::fl_net::Socket::EndianType EndianValue : 2;  // 0x58
};

}  // namespace fl_net

}  // namespace Instances

namespace InstanceTraits {

namespace fl_net {

class Socket : public Scaleform::GFx::AS3::InstanceTraits::fl_events::EventDispatcher {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_net::Socket InstanceType;
    Socket(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_net::Socket> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_net::Socket &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::Socket> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_net::Socket &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[42];
    static const Scaleform::GFx::AS3::TypeInfo * tit[68];
};

}  // namespace fl_net

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_net {

class Socket : public Scaleform::GFx::AS3::ClassTraits::fl_events::EventDispatcher {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_net::Socket InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_net::Socket InstanceType;
    Socket(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_net

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform

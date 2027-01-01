#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <locale.h>

// @f4 0x1416de060
// hkErrStream::hkErrStream   hkerror.cpp:15
namespace f4m_1416de070 {
class hkClass;

// src: Havok 2014.1.0 SDK (Common/Base/Object/hkBaseObject.h)
class hkBaseObject {
public:
    virtual ~hkBaseObject();
    virtual void __first_virtual_table_function__();
};

// src: Havok 2014.1.0 SDK (Common/Base/Object/hkReferencedObject.h and .inl)
class hkReferencedObject : public hkBaseObject {
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    void removeReference() const {
        if ((memSizeAndRefCount >> 16 & 0xFFFF) != 0) {
            uint32_t oldVal;
            uint32_t newVal;
            do {
                oldVal = memSizeAndRefCount;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(const_cast<uint32_t*>(&memSizeAndRefCount)), newVal, oldVal) != oldVal);
            if ((newVal & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    uint32_t memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK (Common/Base/System/Io/Writer/hkStreamWriter.h)
class hkStreamWriter : public hkReferencedObject {
};

// Stand-in for the error stream: a ref-counted object whose writer sits at offset 0x10.
// src: Havok 2014.1.0 SDK (Common/Base/System/Error/hkError.h, hkErrStream; Common/Base/System/Io/OStream/hkOStream.h, hkOstream)
struct hkErrStream {
    void* vtable;
    uint32_t memSizeAndRefCount;
    uint32_t field_0c;
    hkStreamWriter* writer;
};

extern char DAT_142dc0e20;

hkErrStream* hkOstream_ctor(hkErrStream* stream, int flag);
// A boolean wrapped in a class so that its size is fixed.  src: Havok 2014.1.0 SDK
class hkBool {
public:
    hkBool(bool b) { m_bool = static_cast<char>(b); }

    char m_bool;
};

hkStreamWriter* hkBufferedStreamWriter_ctor(void* memory, void* buf, int bufSize, hkBool isString);

// Builds a writer in the buffer's tail over the rest of the buffer and installs it as the stream's writer.
hkErrStream* hkErrStream_ctor(hkErrStream* stream, void* buf, int bufSize)
{
    hkOstream_ctor(stream, 0);
    stream->vtable = &DAT_142dc0e20;
    char* memory = static_cast<char*>(buf) - 0x30 + bufSize;
    hkStreamWriter* newWriter = memory ? hkBufferedStreamWriter_ctor(memory, buf, bufSize - 0x30, true) : 0;
    if (stream->writer && stream->writer != newWriter) {
        stream->writer->removeReference();
    }
    stream->writer = newWriter;
    return stream;
}
}   // namespace f4m_1416de070

// @f4 0x1416de120
// hkErrStream::~hkErrStream   hkerror.cpp:23
namespace f4m_1416de130 {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 u10;
};
extern void* DAT_142dc0e20[];
void hkOstream_dtor(Object* apThis);

void hkErrStream_dtor(Object* apThis)
{
	apThis->u10 = 0;
	apThis->pVtable = DAT_142dc0e20;
	hkOstream_dtor(apThis);
}
}   // namespace f4m_1416de130

// @f4 0x1416de140
// hkReferenceCountError   hkerror.cpp:30
namespace f4m_1416de150 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned short m8;
    void hkReferenceCountError_f(void* apArg2);
};

extern unsigned char DAT_142dc0e48[];
extern unsigned char DAT_142dc0e70[];
extern unsigned char DAT_142dc0e84[];
extern unsigned char DAT_142dc0e8c[];
extern unsigned char DAT_142dc0e90[];
extern unsigned char DAT_142dc0ec8[];
extern unsigned char DAT_142dc0f00[];
extern unsigned char DAT_142dc0f70[];
extern unsigned char DAT_142dc0f90[];
extern unsigned char DAT_142dc0fc8[];

int hkError_messageError(int, void*, const char*, int) throw();
void* hkErrStream_ctor(void*, void*, int);
void hkErrStream_dtor(void*);
void* hkOstream_op_shift_left(void*, void*);
void* hkOstream_op_shift_left_2(void*, void*);
void* hkOstream_op_shift_left_3(void*, int);
template<class T> inline T QLoad(const T& v) { return v; }

void Object::hkReferenceCountError_f(void* apArg2)
{
    unsigned char tmp[512];
    Object& self = *this;
    unsigned char tmp2[32];
    hkErrStream_ctor(tmp2, tmp, 0x200);
    int32_t value2 = QLoad(self.m8);
    void* result2 = hkOstream_op_shift_left_2(tmp2, DAT_142dc0e48);
    
    void* result3 = hkOstream_op_shift_left(result2, this);
    void* result5 = hkOstream_op_shift_left_3((hkOstream_op_shift_left_2(result3, DAT_142dc0e70)), value2);
    void* result6 = hkOstream_op_shift_left_2(result5, DAT_142dc0e84);
    void* result7 = hkOstream_op_shift_left_2(result6, apArg2);
    void* __restrict result8 = hkOstream_op_shift_left_2(result7, DAT_142dc0e8c);
    void* result9 = hkOstream_op_shift_left_2(result8, DAT_142dc0e90);
    void* result10 = hkOstream_op_shift_left_2(result9, DAT_142dc0ec8);
    void* result11 = hkOstream_op_shift_left_2(result10, DAT_142dc0f00);
    void* result12 = hkOstream_op_shift_left_2(result11, DAT_142dc0f70);
    hkOstream_op_shift_left_2(result12, DAT_142dc0f90);
    int result14 = hkError_messageError(0x2c66f2d8, tmp, (const char *)(DAT_142dc0fc8), 0x26);
    if (result14)
    {
        __debugbreak();
    }
    hkErrStream_dtor(tmp2);
}
}   // namespace f4m_1416de150

// @f4 0x1416de260
// hkErrorMessage   hkerror.cpp:44
namespace f4m_1416de270 {
extern "C" void hkErrStream_ctor(void* self, void* buf, uint32_t size);
extern "C" void hkOstream_op_shift_left_2(void* self, void* out);
extern "C" int hkError_messageError(uint32_t id, void* buf, const char* file, uint32_t line);
extern "C" void hkErrStream_dtor(void* self);

extern "C" const char DAT_142dc0fc8[];

extern "C" void hkErrorMessage_f(void* self)
{
    uint8_t buf40[0x200];
    uint8_t buf20[0x20];
    hkErrStream_ctor(buf20, buf40, 0x200);
    hkOstream_op_shift_left_2(buf20, self);
    if (hkError_messageError(0x2636fe25U, buf40, DAT_142dc0fc8, 0x2d) != 0) {
        __debugbreak();
    }
    hkErrStream_dtor(buf20);
}
}   // namespace f4m_1416de270

// @f4 0x142ae0c30
// `dynamic initializer for 'hkSingletonRegisterhkError''   hkerror.cpp:11
namespace f4m_142ae0c40 {
extern "C" {
    extern void* hkSingletonInitList_f;
    extern void* DAT_14382c868;
    extern float hkSingletonRegisterhkError_f;
}

void init_hkSingletonRegisterhkError() {
    void* temp = hkSingletonInitList_f;
    DAT_14382c868 = temp;
    hkSingletonInitList_f = (void*)&hkSingletonRegisterhkError_f;
}
}   // namespace f4m_142ae0c40

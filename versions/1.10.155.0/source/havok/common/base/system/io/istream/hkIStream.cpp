#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <windows.h>

// @f4 0x1417c9400
// hkIstream::hkIstream   hkistream.cpp:28
namespace f4m_1417c9410 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};


extern unsigned char DAT_142dc7970[];

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

void* hkIstream_ctor(Object* apArg1, void* apArg2)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142dc7970;
    if (apArg2 != 0)
    {
        HkAddReference(apArg2);
    }
    apArg1->m10 = apArg2;
    return apArg1;
}
}   // namespace f4m_1417c9410

// @f4 0x1417c9500
// hkIstream::hkIstream   hkistream.cpp:38
namespace f4m_1417c9510 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(int);
};


extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char DAT_142dc7970[];
void* hkMemoryStreamReader_ctor(void*, void*, int, int);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

Object* hkIstream_ctor_2(Object* apArg1, void* apArg2, int apArg3)
{
    apArg1->m8 = 0xffff0001;
    (&apArg1->m0)[0] = DAT_142dc7970;
    apArg1->m10 = 0;
    Object2* result = (Object2*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* result2 = result->m58->vf1(0 + 0x28);
    void* value4 = 0;
    if (result2 != 0)
    {
        void* result3 = hkMemoryStreamReader_ctor(result2, apArg2, apArg3, 0 + 2);
        value4 = result3;
    }
    if (apArg1->m10 != 0 && (void*)apArg1->m10 != (void*)value4)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = value4;
    return apArg1;
}
}   // namespace f4m_1417c9510

// @f4 0x1417c95d0
// hkIstream::hkIstream   hkistream.cpp:43
namespace f4m_1417c95e0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
    unsigned int m8;
    uint8_t padc[0x4];
    void* m10;
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58;
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char DAT_142dc7970[];
void* hkMemoryTrackStreamReader_ctor(void*, void*, int, int);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

Object* hkIstream_ctor_3(Object* apArg1, void* apArg2)
{
    apArg1->m8 = 0xffff0001;
    (&apArg1->m0)[0] = DAT_142dc7970;
    apArg1->m10 = 0;
    Object2* result = (Object2*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* result2 = result->m58->vf1(0x28);
    void* value4 = 0;
    if (result2 != 0)
    {
        void* result3 = hkMemoryTrackStreamReader_ctor(result2, apArg2, 2, 0);
        value4 = result3;
    }
    if (apArg1->m10 != 0 && (void*)apArg1->m10 != (void*)value4)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = value4;
    return apArg1;
}
}   // namespace f4m_1417c95e0

// @f4 0x1417c9690
// hkIstream::~hkIstream   hkistream.cpp:48
namespace f4m_1417c96a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};


extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142dc7970[];

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* hkIstream_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142dc7970;
    if (apArg1->m10 != 0)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = 0;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_1417c96a0

// @f4 0x1417c9710
// hkIstream::isOk   hkistream.cpp:52
namespace f4m_1417c9720 {
struct Result_1417c9720 {
    uint8_t value;
};

struct Provider_1417c9720 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Result_1417c9720* unk20(Result_1417c9720* out);
};

struct Holder_1417c9720 {
    uint64_t unk00;
    uint64_t unk08;
    Provider_1417c9720* provider;
};

Result_1417c9720* hkIstream_isOk(Holder_1417c9720* holder, Result_1417c9720* out) {
    Provider_1417c9720* provider = holder->provider;
    if (provider != 0) {
        provider->unk20(out);
    } else {
        out->value = 0;
    }
    return out;
}
}   // namespace f4m_1417c9720

// @f4 0x1417c9750
// hkIstream::operator>>   hkistream.cpp:225
namespace f4m_1417c9760 {
class hkBool {
public:
    unsigned char m_value;
};

class hkStreamReader {
public:
    virtual ~hkStreamReader() {}
    virtual void reservedFirst() {}
    virtual void reservedSecond() {}
    virtual void reservedThird() {}
    virtual void reservedFourth() {}
    virtual void reservedFifth() {}
    virtual int skip(int n) { return n; }
    virtual int peek(void* buf, int n) { return n; }
};

namespace hkString {
int strNcmp(const char* a, const char* b, int n);
}

void eatWhiteSpace(hkStreamReader& reader);

class hkIstream {
    char m_base[16];

public:
    hkStreamReader* m_streamReader;
    hkIstream& operator>>(hkBool& b);
};

hkIstream& hkIstream::operator>>(hkBool& b)  // src: PC_PDB_2019 0x1417c9760
{
    eatWhiteSpace(*m_streamReader);
    char buf[6];
    int len = m_streamReader->peek(buf, 6);

    if (len >= 4 && hkString::strNcmp(buf, "true", 4) == 0) {
        char c = buf[4];
        if (len == 4 || c == ' ' || c == '\t' || c == '\n' || c == '\r') {
            b.m_value = 1;
            m_streamReader->skip(4);
            return *this;
        }
    }

    if (len >= 5 && hkString::strNcmp(buf, "false", 4) == 0) {
        char c = buf[5];
        if (len == 5 || c == ' ' || c == '\t' || c == '\n' || c == '\r') {
            b.m_value = 0;
            m_streamReader->skip(5);
            return *this;
        }
    }

    if (len == 0) m_streamReader->skip(len + 1);
    b.m_value = 0;
    return *this;
}
}   // namespace f4m_1417c9760

// @f4 0x1417c9860
// hkIstream::operator>>   hkistream.cpp:259
namespace f4m_1417c9870 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5(void*, int);
};


void* hkIstream_op_shift_right(Object* apArg1, void* apArg2)
{
    apArg1->m10->vf5(apArg2, 1);
    return apArg1;
}
}   // namespace f4m_1417c9870

// @f4 0x1417c9890
// hkIstream::operator>>   hkistream.cpp:281
namespace f4m_1417c98a0 {
extern uint64_t readInteger64_f(uint64_t, uint64_t);

int64_t hkIstream_op_shift_right_2(int64_t argument1,short *argument2)
{
  short value1;
  char buffer8 [8];

  value1 = (short)readInteger64_f((uint64_t)(*(uint64_t *)(argument1 + 0x10)), (uint64_t)(buffer8));
  if (buffer8[0] != '\0') {
    value1 = -value1;
  }
  *argument2 = value1;
  return argument1;
}
}   // namespace f4m_1417c98a0

// @f4 0x1417c98d0
// hkIstream::operator>>   hkistream.cpp:287
namespace f4m_1417c98e0 {
extern uint64_t readInteger64_f(uint64_t, uint64_t);

int64_t hkIstream_op_shift_right_3(int64_t argument1,short *argument2)
{
  short value1;
  char buffer8 [8];

  value1 = (short)readInteger64_f((uint64_t)(*(uint64_t *)(argument1 + 0x10)), (uint64_t)(buffer8));
  if (buffer8[0] != '\0') {
    value1 = -value1;
  }
  *argument2 = value1;
  return argument1;
}
}   // namespace f4m_1417c98e0

// @f4 0x1417c9910
// hkIstream::operator>>   hkistream.cpp:294
namespace f4m_1417c9920 {
struct Context_1417c9920 {
    uint64_t unk00;
    uint64_t unk08;
    void* inner;
};

struct ResultSlot_1417c9920 {
    uint8_t flag;
};

int readInteger64_f(void* inner, ResultSlot_1417c9920* out);

Context_1417c9920* hkIstream_op_shift_right_4(Context_1417c9920* context, int* result)
{
    ResultSlot_1417c9920 slot;
    int value = readInteger64_f(context->inner, &slot);
    if (slot.flag != 0)
        value = -value;
    *result = value;
    return context;
}
}   // namespace f4m_1417c9920

// @f4 0x1417c9950
// hkIstream::operator>>   hkistream.cpp:300
namespace f4m_1417c9960 {
struct ResultSlot_1417c9920;

struct Context_1417c9960 {
    uint64_t unk00;
    uint64_t unk08;
    void* inner;
};

struct ResultSlot_1417c9960 {
    uint8_t flag;
};
int readInteger64_f(void*,ResultSlot_1417c9920*);

Context_1417c9960* hkIstream_op_shift_right_5(Context_1417c9960* context, int* result)
{
    ResultSlot_1417c9960 slot;
    int value = readInteger64_f(context->inner, (ResultSlot_1417c9920*)&slot);
    if (slot.flag != 0)
        value = -value;
    *result = value;
    return context;
}
}   // namespace f4m_1417c9960

// @f4 0x1417c9990
// hkIstream::operator>>   hkistream.cpp:306
namespace f4m_1417c99a0 {
struct Holder_1417c99a0 {
    uint64_t unk00;
    uint64_t unk08;
    void* inner;
};

float readFloat_f(void* inner);

Holder_1417c99a0* hkIstream_op_shift_right_6(Holder_1417c99a0* self, float* out)
{
    *out = readFloat_f(self->inner);
    return self;
}
}   // namespace f4m_1417c99a0

// @f4 0x1417c99d0
// hkIstream::operator>>   hkistream.cpp:312
namespace f4m_1417c99e0 {
struct DataHolder_1417c99e0 {
    void* unk00;
    void* unk08;
    void* source;
};

float readFloat_f(void* source);

DataHolder_1417c99e0* hkIstream_op_shift_right_7(DataHolder_1417c99e0* holder, double* out)
{
    float value = readFloat_f(holder->source);
    *out = (double)value;
    return holder;
}
}   // namespace f4m_1417c99e0

// @f4 0x1417c9a10
// hkIstream::operator>>   hkistream.cpp:320
namespace f4m_1417c9a20 {
struct ResultHolder_1417c9a20
{
    uint8_t flag;
};

struct SourceObject_1417c9a20
{
    uint64_t unk00;
    uint64_t unk08;
    void* provider;
};

int64_t readInteger64_f(void* provider, ResultHolder_1417c9a20* result);

SourceObject_1417c9a20* hkIstream_op_shift_right_8(SourceObject_1417c9a20* source, int64_t* output)
{
    ResultHolder_1417c9a20 result;
    int64_t value = readInteger64_f(source->provider, &result);
    if (result.flag != 0)
        value = -value;
    *output = value;
    return source;
}
}   // namespace f4m_1417c9a20

// @f4 0x1417c9a50
// hkIstream::operator>>   hkistream.cpp:326
namespace f4m_1417c9a60 {
extern uint64_t readInteger64_f(uint64_t, uint64_t);

int64_t hkIstream_op_shift_right_9(int64_t argument1,int64_t *argument2)
{
  int64_t value1;
  char buffer8 [8];

  value1 = readInteger64_f((uint64_t)(*(uint64_t *)(argument1 + 0x10)), (uint64_t)(buffer8));
  if (buffer8[0] != '\0') {
    value1 = -value1;
  }
  *argument2 = value1;
  return argument1;
}
}   // namespace f4m_1417c9a60

// @f4 0x1417c9c90
// hkIstream::getline   hkistream.cpp:378
namespace f4m_1417c9ca0 {
class hkStreamReader : public hkReferencedObject
{
public:
    virtual hkBool isOk() const = 0;
    virtual int read(void* buf, int nbytes) = 0;
    virtual int skip(int nbytes);
    virtual int peek(void* buf, int n);
};

void eatWhiteSpace(hkStreamReader& reader);

class hkIstream : public hkReferencedObject
{
public:
    int getline(char* str, int maxsize, char delim = '\n');

protected:
    hkRefPtr<hkStreamReader> m_streamReader;
};

// Reads up to the delimiter; returns chars read, or -1 if maxsize was reached first.
// src: PC_PDB_2019 0x1417c9ca0
int hkIstream::getline(char* str, int maxsize, char delim)
{
    eatWhiteSpace(*m_streamReader);
    int nbytes = m_streamReader->peek(str, maxsize);
    for (int i = 0; i < nbytes; ++i)
    {
        if (str[i] == delim)
        {
            str[i] = 0;
            m_streamReader->skip(i + 1);
            return i;
        }
    }
    if (nbytes > 0 && nbytes < maxsize)
    {
        // end of file before the delimiter
        m_streamReader->skip(nbytes);
        str[nbytes] = 0;
        return nbytes;
    }
    if (nbytes == 0 && maxsize > 0)
    {
        m_streamReader->skip(1);
    }
    m_streamReader->skip(nbytes);
    if (maxsize)
    {
        str[0] = 0;
    }
    return -1;
}
}   // namespace f4m_1417c9ca0

// @f4 0x1417c9d80
// hkIstream::read   hkistream.cpp:413
namespace f4m_1417c9d90 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
};


void hkIstream_read(Object* apArg1)
{
    apArg1->m10->vf5();
}
}   // namespace f4m_1417c9d90

// @f4 0x1417c9da0
// hkIstream::setStreamReader   hkistream.cpp:418
namespace f4m_1417c9db0 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline void operator=(T* e)
    {
        if (e)
        {
            e->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }

    T* m_pntr;
};

class hkStreamReader : public hkReferencedObject
{
};

class hkIstream : public hkReferencedObject
{
public:
    void setStreamReader(hkStreamReader* newReader);


    hkRefPtr<hkStreamReader> m_streamReader;
};

// src: PC_PDB_2019 0x1417c9db0
void hkIstream::setStreamReader(hkStreamReader* newReader)
{
    m_streamReader = newReader;
}
}   // namespace f4m_1417c9db0

// @f4 0x1417c9e30
// eatWhiteSpace   hkistream.cpp:71
namespace f4m_1417c9e40 {
// src: PC_PDB_2019 0x1417c9e40

class hkStreamReader
{
public:
    // The engine's virtual order is fixed ABI: skip is slot 6 (vtable + 0x30) and peek is
    // slot 7 (vtable + 0x38). The stream header is not part of the shared include set.
    virtual ~hkStreamReader();
    virtual void m_vtableSlot01();
    virtual void m_vtableSlot02();
    virtual void m_vtableSlot03();
    virtual bool isOk() const;
    virtual int read(void* buf, int nbytes);
    virtual int skip(int nbytes);
    virtual int peek(void* buf, int nbytes);
};

inline bool isWhiteSpace(char c)
{
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

void eatWhiteSpace(hkStreamReader& reader)
{
    char buf[0x40];
    int n;
    while ((n = reader.peek(buf, 0x40)) != 0)
    {
        int numSkipped = 0;
        int i = 0;
        while (i < n)
        {
            if (!isWhiteSpace(buf[i]))
            {
                reader.skip(numSkipped);
                return;
            }
            ++i;
            ++numSkipped;
        }
        reader.skip(n);
    }
}
}   // namespace f4m_1417c9e40

// @f4 0x1417c9ee0
// readInteger64   hkistream.cpp:93
namespace f4m_1417c9ef0 {
class hkBool;
class hkStreamReader : public hkReferencedObject
{
public:
    virtual hkBool isOk() const = 0;
    virtual int read(void* buffer, int size) = 0;
    virtual int skip(int size);
    virtual int peek(void* buffer, int size);
};

void eatWhiteSpace(hkStreamReader& reader);

// src: PC_PDB_2019 0x1417c9ef0
uint64_t readInteger64(hkStreamReader& reader, bool& negOut)
{
    eatWhiteSpace(reader);
    negOut = false;

    char storage[256]; // Lookahead buffer for the numeric token.
    uint64_t result = 0;
    int index = 0;
    int length = reader.peek(storage, sizeof(storage) - 1);
    if (length != 0) {
        if (storage[0] == '+') {
            index = 1;
        } else if (storage[0] == '-') {
            negOut = true;
            index = 1;
        }

        unsigned base;
        if (index + 3 < length && storage[index] == '0' &&
            (storage[index + 1] == 'X' || storage[index + 1] == 'x') &&
            ((storage[index + 2] >= '0' && storage[index + 2] <= '9') ||
             (storage[index + 2] >= 'A' && storage[index + 2] <= 'F') ||
             (storage[index + 2] >= 'a' && storage[index + 2] <= 'f'))) {
            base = 16;
            index += 2;
        } else if (index + 2 < length && storage[index] == '0' &&
                   storage[index + 1] >= '0' && storage[index + 1] <= '9') {
            base = 8;
            ++index;
        } else {
            base = 10;
        }

        for (; index < length; ++index) {
            char c = storage[index];
            unsigned digit = -1;
            if (c >= '0' && c <= '9')
                digit = c - '0';
            else if (c > 'A' && c <= 'F')
                digit = c - 'A' + 10;
            else if (c > 'a' && c <= 'f')
                digit = c - 'a' + 10;
            if (digit >= base)
                break;
            result = result * base + digit;
        }
        reader.skip(index);
        return result;
    }
    reader.skip(1);
    return 0;
}
}   // namespace f4m_1417c9ef0

// @f4 0x1417ca060
// readFloat   hkistream.cpp:181
namespace f4m_1417ca070 {
class hkStreamReader {
public:
    virtual ~hkStreamReader();
    virtual void vfunc08() = 0;
    virtual void vfunc10() = 0;
    virtual void vfunc18() = 0;
    virtual void vfunc20() = 0;
    virtual void vfunc28() = 0;
    virtual int skip(int nbytes) = 0;
    virtual int peek(void* buf, int nbytes) = 0;
};

// Note: vtable offsets:
// +0x00: dtor
// +0x08..+0x28: 5 virtuals
// +0x30: skip(int)
// +0x38: peek(void*, int)

namespace hkString {
    float atof(const char* s);
}

void eatWhiteSpace(hkStreamReader& reader);

extern float DAT_142c4b1f0;

// src: PC_PDB_2019 0x1417ca070
float readFloat(hkStreamReader& reader)
{
    eatWhiteSpace(reader);

    char storage[256];
    int len = 0;
    int nread = reader.peek(storage, 255);
    if (nread != 0 && ((storage[0] >= '0' && storage[0] <= '9') || storage[0] == '+' || storage[0] == '-' || storage[0] == '.' || storage[0] == ',')) {
        for (len = 1; len < nread; ++len) {
            char ch = storage[len];
            if ((ch >= '0' && ch <= '9') || ch == '+' || ch == '-' || ch == 'e' || ch == 'E' || ch == '.' || ch == ',') {
                if (ch == '.' || ch == ',') {
                    storage[len] = '.';
                }
            } else {
                break;
            }
        }
        reader.skip(len);
    } else {
        reader.skip(1);
    }

    storage[len] = '\0';

    if (len > 0) {
        return hkString::atof(storage);
    }
    return DAT_142c4b1f0;
}
}   // namespace f4m_1417ca070

// @f4 0x1417ca150
// readInteger<short>   hkistream.cpp:270
namespace f4m_1417ca160 {
uint16_t readInteger64_f(uint64_t address, bool* negative);

void readInteger_f(uint64_t address, uint16_t* out)
{
    bool negative;
    uint16_t value = readInteger64_f(address, &negative);
    if (negative)
        value = -value;
    *out = value;
}
}   // namespace f4m_1417ca160

// @f4 0x1417ca180
// readInteger<unsigned short>   hkistream.cpp:270
namespace f4m_1417ca190 {
uint16_t readInteger64_f(uint64_t address, bool* negative);

void readInteger_2(uint64_t address, uint16_t* out)
{
    bool negative;
    uint16_t value = readInteger64_f(address, &negative);
    if (negative)
        value = -value;
    *out = value;
}
}   // namespace f4m_1417ca190

// @f4 0x1417ca1b0
// readInteger<int>   hkistream.cpp:270
namespace f4m_1417ca1c0 {
struct ResultSlot_1417c9920;
int readInteger64_f(void*,ResultSlot_1417c9920*);

void readInteger_3(void* self, int* result)
{
    uint8_t flag;
    int value = readInteger64_f(self, (ResultSlot_1417c9920*)&flag);
    if (flag != 0)
        value = -value;
    *result = value;
}
}   // namespace f4m_1417ca1c0

// @f4 0x1417ca1e0
// readInteger<unsigned int>   hkistream.cpp:270
namespace f4m_1417ca1f0 {
struct ResultSlot_1417c9920;
int readInteger64_f(void*,ResultSlot_1417c9920*);

void readInteger_4(void* self, int* result)
{
    uint8_t flag;
    int value = readInteger64_f(self, (ResultSlot_1417c9920*)&flag);
    if (flag != 0)
        value = -value;
    *result = value;
}
}   // namespace f4m_1417ca1f0

// @f4 0x1417ca210
// readInteger<__int64>   hkistream.cpp:270
namespace f4m_1417ca220 {
struct Object;

int64_t readInteger64_f(Object* object, bool* flag);

void readInteger_5(Object* object, int64_t* result)
{
    bool flag;
    int64_t value = readInteger64_f(object, &flag);
    if (flag)
        value = -value;
    *result = value;
}
}   // namespace f4m_1417ca220

// @f4 0x1417ca240
// readInteger<unsigned __int64>   hkistream.cpp:270
namespace f4m_1417ca250 {
struct Object;

int64_t readInteger64_f(Object* object, bool* flag);

void readInteger_6(Object* object, int64_t* result)
{
    bool flag;
    int64_t value = readInteger64_f(object, &flag);
    if (flag)
        value = -value;
    *result = value;
}
}   // namespace f4m_1417ca250

// @f4 0x1417ca2d0
// hkRefPtr<hkStreamReader>::~hkRefPtr<hkStreamReader>   hkrefptr.inl:61
namespace f4m_1417ca2e0 {
class hkBaseObject
{
public:
    virtual ~hkBaseObject() throw() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = *(long*)&m_referenceCount;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange((long*)&m_referenceCount, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class hkStreamReader : public hkReferencedObject
{
};

template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr() throw();
    T* m_pntr;
};

// src: PC_PDB_2019 0x1417ca2e0
template <class T>
hkRefPtr<T>::~hkRefPtr() throw()
{
    if (m_pntr)
        m_pntr->removeReference();
    m_pntr = 0;
}

template class hkRefPtr<hkStreamReader>;
}   // namespace f4m_1417ca2e0

// @f4 0x1417ca330
// hkMemoryStreamReader::operator new   hkmemorystreamreader.h:17
namespace f4m_1417ca340 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkMemoryStreamReader_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1417ca340

// @f4 0x1417ca360
// hkMemoryTrackStreamReader::operator new   hkarraystreamwriter.h:141
namespace f4m_1417ca370 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkMemoryTrackStreamReader_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1417ca370

// @f4 0x1417ca390
// hkIstream::operator delete   hkistream.h:24
namespace f4m_1417ca3a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkIstream_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1417ca3a0

// @f4 0x1417ca3e0
// hkRefPtr<hkStreamReader>::operator=   hkrefptr.inl:109
namespace f4m_1417ca3f0 {
class hkBaseObject
{
public:
    virtual ~hkBaseObject() throw() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void addReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = *(long*)&m_referenceCount;
                updated = (((expected + 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange((long*)&m_referenceCount, updated, expected) != expected);
        }
    }

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = *(long*)&m_referenceCount;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange((long*)&m_referenceCount, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class hkStreamReader : public hkReferencedObject
{
};

template <class T>
class hkRefPtr
{
public:
    void operator=(T* e);
    T* m_pntr;
};

// src: PC_PDB_2019 0x1417ca3f0
template <class T>
void hkRefPtr<T>::operator=(T* e)
{
    if (e)
        e->addReference();
    if (m_pntr)
        m_pntr->removeReference();
    m_pntr = e;
}

template void hkRefPtr<hkStreamReader>::operator=(hkStreamReader* e);
}   // namespace f4m_1417ca3f0

// @f4 0x1417ca470
// hkRefPtr<hkStreamReader>::operator=   hkrefptr.inl:97
namespace f4m_1417ca480 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void pad1();
    virtual void pad2();
    virtual void deleteThisReferencedObject() const;

    union {
        struct {
            short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void removeReference() {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long newVal;
            do {
                oldVal = m_memSizeAndRefCount;
                newVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newVal, oldVal) != oldVal);
            if ((newVal & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }
};

class hkStreamReader : public hkReferencedObject {};

template <typename T>
class hkRefNew {
public:
    T* m_pntr;
};

template <typename T>
class hkRefPtr {
public:
    void operator=(hkRefNew<T> e);
    T* m_pntr;
};

// src: PC_PDB_2019 0x1417ca480
template <>
void hkRefPtr<hkStreamReader>::operator=(hkRefNew<hkStreamReader> e) {
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e.m_pntr;
}
}   // namespace f4m_1417ca480

// @f4 0x1417ca4e0
// hkIstream::`scalar deleting destructor'
namespace f4m_1417ca4f0 {
// src: PC_PDB_2019 0x1417ca4f0
// hkIstream's scalar deleting destructor: runs the destructor, then (when asked) returns the object to the thread's
// Havok heap using its recorded allocation size (or the class size when none was recorded).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class __declspec(novtable) hkIstream : public hkReferencedObject
{
public:
    virtual ~hkIstream();

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkIstream) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* hkIstream_scalar_deleting_destructor(unsigned int auiFlags);

    uint8_t unk10[0x18 - 0x10];
};

// The compiler-generated scalar deleting destructor, written out under the placeholder name.
void* hkIstream::hkIstream_scalar_deleting_destructor(unsigned int auiFlags)
{
    this->hkIstream::~hkIstream();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1417ca4f0

// @f4 0x1417ca540
// hkRefPtr<hkStreamReader>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_1417ca550 {
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void getClassType();
    virtual void calcContentStatistics();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            short m_referenceCount;
            unsigned short m_memSize;
        };
    };
};

class hkStreamReader : public hkReferencedObject
{
};

template <class T> class hkRefPtr;

template <> class hkRefPtr<hkStreamReader>
{
public:
    void setAndDontIncrementRefCount(hkStreamReader* e);

    hkStreamReader* m_pntr;
};

// src: PC_PDB_2019 0x1417ca550
void hkRefPtr<hkStreamReader>::setAndDontIncrementRefCount(hkStreamReader* e)
{
    hkStreamReader* old = m_pntr;
    if (old && old != e && old->m_memSize != 0)
        old->removeReference();
    m_pntr = e;
}
}   // namespace f4m_1417ca550

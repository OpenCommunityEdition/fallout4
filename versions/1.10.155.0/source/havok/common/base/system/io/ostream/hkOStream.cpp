#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <stdarg.h>
#include <windows.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x14174cb30
// hkOstream::hkOstream   hkostream.cpp:42
namespace f4m_14174cb40 {
struct hkOstream;

struct hkOstream
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};


extern unsigned char DAT_142dc3d28[];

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

void* hkOstream_ctor(hkOstream* apThis, void* sw)
{
    apThis->m8 = 0xffff0001;
    apThis->m0 = DAT_142dc3d28;
    if (sw != 0)
    {
        HkAddReference(sw);
    }
    apThis->m10 = sw;
    return apThis;
}
}   // namespace f4m_14174cb40

// @f4 0x14174cb90
// hkOstream::hkOstream   hkostream.cpp:46
namespace f4m_14174cba0 {
// src: PC_PDB_2019 0x14174cba0
class __declspec(novtable) hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class __declspec(novtable) hkReferencedObject : public hkBaseObject
{
public:
    hkReferencedObject() { m_countAndSize = (long)0xFFFF0001; }
    virtual void V1();
    virtual void V2();
    virtual void deleteThisReferencedObject() const; // slot 3
    void removeReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            long updated;
            for (;;)
            {
                long old = m_countAndSize;
                updated = ((old - 1) ^ old) & 0xFFFF ^ old;
                if (_InterlockedCompareExchange(&m_countAndSize, updated, old) == old)
                    break;
            }
            if ((unsigned short)updated == 0)
                deleteThisReferencedObject();
        }
    }
    union
    {
        mutable long m_countAndSize;
        struct
        {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

template <class T> class hkRefNew
{
public:
    explicit hkRefNew(T* t) : m_pntr(t) {}
    T* stealOwnership() { T* p = m_pntr; m_pntr = 0; return p; }
    T* m_pntr;
};

template <class T> class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}
    void operator=(hkRefNew<T> rp)
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.stealOwnership();
    }
    T* m_pntr;
};

class hkStreamWriter : public hkReferencedObject {};

class hkFileSystem
{
public:
    enum OpenFlags { OPEN_DEFAULT = 3 };
    virtual ~hkFileSystem();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual hkRefNew<hkStreamWriter> openWriter(const char* name, OpenFlags flags); // slot 5
};
extern hkFileSystem* hkSingleton_s_instance; // hkSingleton<hkFileSystem>::s_instance

class hkOstream : public hkReferencedObject
{
public:
    hkOstream(const char* filename);
    virtual ~hkOstream();
    hkRefPtr<hkStreamWriter> m_writer;
};

hkOstream::hkOstream(const char* filename)
{
    m_writer = hkSingleton_s_instance->openWriter(filename, hkFileSystem::OPEN_DEFAULT);
}
}   // namespace f4m_14174cba0

// @f4 0x14174cd10
// hkOstream::hkOstream   hkostream.cpp:56
namespace f4m_14174cd20 {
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
extern unsigned char DAT_142dc3d28[];
void* hkArrayStreamWriter_ctor(void*, void*, int);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int, void*);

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

Object* hkOstream_ctor_2(Object* apArg1, void* apArg2)
{
    apArg1->m8 = 0xffff0001;
    (&apArg1->m0)[0] = DAT_142dc3d28;
    apArg1->m10 = 0;
    Object2* result = (Object2*)(TlsGetValue(hkMemoryRouter_s_memoryRouter, apArg2));
    void* result2 = result->m58->vf1(0 + 0x28);
    void* value4 = 0;
    if (result2 != 0)
    {
        void* result3 = hkArrayStreamWriter_ctor(result2, apArg2, 0 + 1);
        value4 = result3;
    }
    if (apArg1->m10 != 0 && (void*)apArg1->m10 != (void*)value4)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = value4;
    return apArg1;
}
}   // namespace f4m_14174cd20

// @f4 0x14174cea0
// hkOstream::~hkOstream   hkostream.cpp:67
namespace f4m_14174ceb0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};


extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142dc3d28[];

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

void* hkOstream_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142dc3d28;
    if (apArg1->m10 != 0)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = 0;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_14174ceb0

// @f4 0x14174cf20
// hkOstream::isOk   hkostream.cpp:71
namespace f4m_14174cf30 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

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
    virtual Object3* vf4(void*);
};

struct Object3
{
    unsigned char m0; // +0x0
};

struct Object4
{
    unsigned char m0; // +0x0
};


void* hkOstream_isOk(Object* apArg1, Object4* apArg2)
{
    __int64 tmp;
    if (apArg1->m10 != 0)
    {
        if (apArg1->m10->vf4(&tmp)->m0 != 0)
        {
            apArg2->m0 = 1;
            return apArg2;
        }
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_14174cf30

// @f4 0x14174cf60
// hkOstream::operator<<   hkostream.cpp:76
namespace f4m_14174cf70 {
extern const char DAT_142dc3e3c[];

struct Context_14174cf70
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void hkString_snprintf(void* buffer, unsigned int size, const char* format, void* arg);
void writeString_f(void* owner, void* buffer);

Context_14174cf70* hkOstream_op_shift_left(Context_14174cf70* context, void* arg)
{
    char buffer[0x2750 - 0x28];

    hkString_snprintf(buffer, sizeof(buffer), DAT_142dc3e3c, arg);
    writeString_f(context->unk10, buffer);

    return context;
}
}   // namespace f4m_14174cf70

// @f4 0x14174cfb0
// hkOstream::operator<<   hkostream.cpp:84
namespace f4m_14174cfc0 {
// src: Havok 2014.1.0 SDK, Common/Base/System/Io/OStream/hkOStream.h, Common/Base/System/Io/Writer/hkStreamWriter.h,
// Common/Base/Object/hkBaseObject.h, Common/Base/Object/hkReferencedObject.h, Common/Base/Types/hkRefPtr.h and
// hkRefPtr.inl, Common/Base/Types/hkBaseTypes.h

typedef unsigned int hkUint32;

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }

    operator bool() const { return m_bool != 0; }

private:
    char m_bool;
};

template <class TYPE>
class hkRefPtr
{
public:
    TYPE* val() const { return m_pntr; }
    operator TYPE*() const { return val(); }

private:
    TYPE* m_pntr;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
private:
    hkUint32 m_memSizeAndRefCount;
};

class hkStreamWriter;

// writeString(hkStreamWriter*, const char*), file-static in hkOStream (src: PDB 1.10.155)
void writeString_f(hkStreamWriter* sb, const char* s);

class hkOstream : public hkReferencedObject
{
public:
    // src: PC_PDB_2019 0x14174cfc0
    hkOstream& operator<<(hkBool b);

protected:
    hkRefPtr<hkStreamWriter> m_writer;
};

// src: PC_PDB_2019 0x14174cfc0 (function name)
// src: PDB 1.10.155 (parameter names)
hkOstream& hkOstream::operator<<(hkBool b)
{
    writeString_f(m_writer, b ? "true" : "false");
    return *this;
}
}   // namespace f4m_14174cfc0

// @f4 0x14174cff0
// hkOstream::operator<<   hkostream.cpp:90
namespace f4m_14174d000 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);

int64_t hkOstream_op_shift_left_2(int64_t argument1,uint8_t argument2)
{

  ((Callback3V)(*(uint64_t *)(**(int64_t **)(argument1 + 0x10) + 0x28)))((uint64_t)(*(int64_t **)(argument1 + 0x10)), (uint64_t)(&argument2), (uint64_t)(1));
  return argument1;
}
}   // namespace f4m_14174d000

// @f4 0x14174d020
// hkOstream::operator<<   hkostream.cpp:96
namespace f4m_14174d030 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void writeString_f(void*);

void* hkOstream_op_shift_left_3(Object* apArg1)
{
    writeString_f(apArg1->m10);
    return apArg1;
}
}   // namespace f4m_14174d030

// @f4 0x14174d050
// hkOstream::operator<<   hkostream.cpp:102
namespace f4m_14174d060 {
extern uint8_t DAT_142c976ac;

struct WorkBuffer_14174d060 {
    uint8_t bytes[0x2730];
};

struct Owner_14174d060 {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void hkString_snprintf(void* buffer, uint32_t size, const uint8_t* data, int32_t value);
void writeString_f(void* target, const void* buffer);

Owner_14174d060* hkOstream_op_shift_left_4(Owner_14174d060* owner, int16_t value)
{
    WorkBuffer_14174d060 buffer;
    hkString_snprintf(&buffer, 0x2728, &DAT_142c976ac, value);
    writeString_f(owner->unk10, &buffer);
    return owner;
}
}   // namespace f4m_14174d060

// @f4 0x14174d0a0
// hkOstream::operator<<   hkostream.cpp:110
namespace f4m_14174d0b0 {
struct Self_14174d0b0 {
    uint64_t unk00;      
    uint64_t unk08;      
    void* unk10;         
};

extern uint8_t DAT_142c4bde0;

void hkString_snprintf(void* buffer, uint32_t size, const void* data, uint16_t value);
void writeString_f(void* target, const void* buffer);

Self_14174d0b0* hkOstream_op_shift_left_5(Self_14174d0b0* self, uint16_t value)
{
    uint8_t buffer[0x2728];
    hkString_snprintf(buffer, sizeof(buffer), &DAT_142c4bde0, value);
    writeString_f(self->unk10, buffer);
    return self;
}
}   // namespace f4m_14174d0b0

// @f4 0x14174d0f0
// hkOstream::operator<<   hkostream.cpp:118
namespace f4m_14174d100 {
struct ParserContext_14174d100
{
    uint64_t unk00;
    uint64_t unk08;
    void* destination;
};

extern char DAT_142c976ac[];
void hkString_snprintf(void*,unsigned int,const char*,void*);
void writeString_f(void*,void*);

ParserContext_14174d100* hkOstream_op_shift_left_6(ParserContext_14174d100* context, uint32_t value)
{
    char buffer[0x2728];
    hkString_snprintf((void*)buffer, sizeof(buffer), DAT_142c976ac, (void*)value);
    writeString_f(context->destination, (void*)buffer);
    return context;
}
}   // namespace f4m_14174d100

// @f4 0x14174d140
// hkOstream::operator<<   hkostream.cpp:126
namespace f4m_14174d150 {
struct ParserContext_14174d150
{
    uint64_t unk00;
    uint64_t unk08;
    void* destination;
};

extern char DAT_142c4bde0[];
void hkString_snprintf(void*,unsigned int,const char*,void*);
void writeString_f(void*,void*);

ParserContext_14174d150* hkOstream_op_shift_left_7(ParserContext_14174d150* context, uint32_t value)
{
    char buffer[0x2728];
    hkString_snprintf((void*)buffer, sizeof(buffer), DAT_142c4bde0, (void*)value);
    writeString_f(context->destination, (void*)buffer);
    return context;
}
}   // namespace f4m_14174d150

// @f4 0x14174d190
// hkOstream::operator<<   hkostream.cpp:151
namespace f4m_14174d1a0 {
extern const char DAT_142c4c190[];
int hkString_snprintf(char*,int,const char*,...); void writeString_f(void*,void*);
void* FUN(void* self, float val);
void* FUN(void* self, float val)
{
    char buf[0x2730]; double d=val; hkString_snprintf(buf,0x2728,DAT_142c4c190,d); writeString_f(*(void**)((char*)self+0x10),buf); return self;
}
}   // namespace f4m_14174d1a0

// @f4 0x14174d1f0
// hkOstream::operator<<   hkostream.cpp:134
namespace f4m_14174d200 {
extern char DAT_142c4c190[];
extern int hkString_snprintf(char* buffer, int count, const char* format, ...);
extern void writeString_f(void* writer, char* text);

class hkSimdFloat32 {
public:
    float value;
};

class hkReferencedObject {
public:
    uint64_t pad00[2];
};

class hkOstream : public hkReferencedObject {
public:
    void* m_writer;
    hkOstream& operator<<(hkSimdFloat32 const& f);
};

// src: PC_PDB_2019 0x14174d200
hkOstream& hkOstream::operator<<(hkSimdFloat32 const& f)
{
    char buf[0x2728];
    hkString_snprintf(buf, 0x2728, DAT_142c4c190, (double)f.value);
    writeString_f(m_writer, buf);
    return *this;
}
}   // namespace f4m_14174d200

// @f4 0x14174d250
// hkOstream::operator<<   hkostream.cpp:174
namespace f4m_14174d260 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern char DAT_142dc3e50[];

class hkOstream
{
public:
    void printf(char const *, ...);
};

struct hkVector4f
{
    float x;
    float y;
    float z;
    float w;
};

hkOstream& hkOstream_op_shift_left_8(hkOstream* object, const hkVector4f& vector)
{
    object->printf(DAT_142dc3e50, (double)vector.x, (double)vector.y, (double)vector.z, (double)vector.w);
    return *object;
}
}   // namespace f4m_14174d260

// @f4 0x14174d2b0
// hkOstream::operator<<   hkostream.cpp:188
namespace f4m_14174d2c0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern char DAT_142dc3e60[];

class hkOstream
{
public:
    void printf(char const *, ...);
};

struct hkVector4f
{
    float x;
    float y;
    float z;
    float w;
};

hkOstream& hkOstream_op_shift_left_9(hkOstream* object, const hkVector4f& vector)
{
    object->printf(DAT_142dc3e60, (double)vector.x, (double)vector.y, (double)vector.z, (double)vector.w);
    return *object;
}
}   // namespace f4m_14174d2c0

// @f4 0x14174d310
// hkOstream::operator<<   hkostream.cpp:200
namespace f4m_14174d320 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern char DAT_142dc3e70[];

class hkMatrix3f
{
public:
    float m[3][3];
};

class hkOstream
{
public:
    void printf(char const *,...);
};

hkOstream& hkOstream_op_shift_left_10(hkOstream* object, const hkMatrix3f& matrix)
{
    const float* element = &matrix.m[0][0] + 4;
    for (uint32_t row = 0; row < 3; ++row)
    {
        double a = element[0];
        double b = element[-4];
        double c = element[4];
        object->printf(DAT_142dc3e70, b, a, c);
        element = &element[1];
    }
    return *object;
}
}   // namespace f4m_14174d320

// @f4 0x14174d390
// hkOstream::operator<<   hkostream.cpp:218
namespace f4m_14174d3a0 {
// src: PC_PDB_2019 0x14174d3a0
// hkOstream::operator<<(hkTransformf const&)
// Writes the rotation and then the translation of the transform.

class hkVector4f
{
public:
	float m_x;
	float m_y;
	float m_z;
	float m_w;
};

class hkMatrix3f
{
public:
	hkVector4f m_rows[3];   // 0x0
};

struct hkTransformf
{
	hkMatrix3f m_rotation;     // 0x0
	hkVector4f m_translation;  // 0x30
};

class hkOstream
{
public:
	hkOstream& operator<<(hkTransformf const& t);
	hkOstream& operator<<(hkMatrix3f const& m);
	hkOstream& operator<<(hkVector4f const& v);
};

hkOstream& hkOstream::operator<<(hkTransformf const& t)
{
	return *this << t.m_rotation << t.m_translation;
}
}   // namespace f4m_14174d3a0

// @f4 0x14174d3c0
// hkOstream::operator<<   hkostream.cpp:142
namespace f4m_14174d3d0 {
struct hkSimdDouble64
{
    __m128d value;
};

struct hkRefPtr_hkStreamWriter
{
    uint64_t pad00[2];
};

class hkOstream
{
public:
    uint64_t pad00[2];
    hkRefPtr_hkStreamWriter m_writer;

    hkOstream& operator<<(hkSimdDouble64 const& f);
};

extern char DAT_142c4c190[];

extern "C" int __cdecl hkString_snprintf(char* buffer, int size, const char* format, ...);
extern void writeString_f(void* writer, const char* text);

// src: PC_PDB_2019 0x14174d3d0
hkOstream& hkOstream::operator<<(hkSimdDouble64 const& f)
{
    char buf[0x2728];
    __m128d v = f.value;
    hkString_snprintf(buf, 0x2728, DAT_142c4c190, _mm_cvtsd_f64(v));
    writeString_f(reinterpret_cast<void*>(m_writer.pad00[0]), buf);
    return *this;
}
}   // namespace f4m_14174d3d0

// @f4 0x14174d410
// hkOstream::operator<<   hkostream.cpp:180
namespace f4m_14174d420 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkVector4d
{
public:
    double x;
    double y;
    double z;
    double w;
};

class hkOstream
{
public:
    void printf(char const *, ...);
};

hkOstream& hkOstream_op_shift_left_11(hkOstream* object, hkVector4d const& vector)
{
    object->printf("[%g,%g,%g,%g]", vector.x, vector.y, vector.z, vector.w);
    return *object;
}
}   // namespace f4m_14174d420

// @f4 0x14174d460
// hkOstream::operator<<   hkostream.cpp:194
namespace f4m_14174d470 {
class hkQuaterniond {
public:
    double m_x, m_y, m_z, m_w;
};

class hkOstream {
public:
    hkOstream& operator<<(const hkQuaterniond& q);
    void printf(const char* format, ...);

    void* m_pad[2];
    void* m_writer;
};

// src: PC_PDB_2019 0x14174d470
hkOstream& hkOstream::operator<<(const hkQuaterniond& q)
{
    printf("[%f,%f,%f,(%f)]", q.m_x, q.m_y, q.m_z, q.m_w);
    return *this;
}
}   // namespace f4m_14174d470

// @f4 0x14174d540
// hkOstream::operator<<   hkostream.cpp:223
namespace f4m_14174d550 {
// src: PC_PDB_2019 0x14174d550
// hkOstream::operator<<(hkTransformd const&)
// Writes the rotation and then the translation of the transform.

class hkVector4d
{
public:
	double m_x;
	double m_y;
	double m_z;
	double m_w;
};

class hkMatrix3d
{
public:
	hkVector4d m_rows[3];   // 0x0
};

struct hkTransformd
{
	hkMatrix3d m_rotation;     // 0x0
	hkVector4d m_translation;  // 0x30
};

class hkOstream
{
public:
	hkOstream& operator<<(hkTransformd const& t);
	hkOstream& operator<<(hkMatrix3d const& m);
	hkOstream& operator<<(hkVector4d const& v);
};

hkOstream& hkOstream::operator<<(hkTransformd const& t)
{
	return *this << t.m_rotation << t.m_translation;
}
}   // namespace f4m_14174d550

// @f4 0x14174d570
// hkOstream::operator<<   hkostream.cpp:159
namespace f4m_14174d580 {
extern const char DAT_142dc3e40[];

struct Context_14174d580
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void hkString_snprintf(void* buffer, unsigned int size, const char* format, void* arg);
void writeString_f(void* owner, void* buffer);

Context_14174d580* hkOstream_op_shift_left_12(Context_14174d580* context, void* arg)
{
    char buffer[0x2750 - 0x28];

    hkString_snprintf(buffer, sizeof(buffer), DAT_142dc3e40, arg);
    writeString_f(context->unk10, buffer);

    return context;
}
}   // namespace f4m_14174d580

// @f4 0x14174d5c0
// hkOstream::operator<<   hkostream.cpp:166
namespace f4m_14174d5d0 {
extern const char DAT_142dc3e48[];

struct Context_14174d5d0
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void hkString_snprintf(void* buffer, unsigned int size, const char* format, void* arg);
void writeString_f(void* owner, void* buffer);

Context_14174d5d0* hkOstream_op_shift_left_13(Context_14174d5d0* context, void* arg)
{
    char buffer[0x2750 - 0x28];

    hkString_snprintf(buffer, sizeof(buffer), DAT_142dc3e48, arg);
    writeString_f(context->unk10, buffer);

    return context;
}
}   // namespace f4m_14174d5d0

// @f4 0x14174d690
// hkOstream::operator<<   hkostream.cpp:253
namespace f4m_14174d6a0 {
struct PrintTarget_14174d6a0
{
    uint64_t unk00;
    uint64_t unk08;
    void* printer;
};

struct Printer_14174d6a0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28(const char* text, uint32_t length);
};

struct PrintArgs_14174d6a0
{
    const char* text;
    uint32_t length;
};

struct Wrapper_14174d6a0
{
    uint64_t unk00;
    uint64_t unk08;
    PrintTarget_14174d6a0* target;
};

static inline void printNull_14174d6a0(Printer_14174d6a0* printer)
{
    printer->unk28("(null)", 6);
}

Wrapper_14174d6a0* hkOstream_op_shift_left_14(Wrapper_14174d6a0* wrapper, PrintArgs_14174d6a0* args)
{
    Printer_14174d6a0* printer = (Printer_14174d6a0*)*(void**)((char*)wrapper + 0x10);
    const char* text = args->text;

    if (text != 0)
    {
        printer->unk28(text, args->length - 1);
    }
    else
    {
        printNull_14174d6a0(printer);
    }

    return wrapper;
}
}   // namespace f4m_14174d6a0

// @f4 0x14174d6e0
// hkOstream::write   hkostream.cpp:272
namespace f4m_14174d6f0 {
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


void hkOstream_write(Object* apArg1)
{
    apArg1->m10->vf5();
}
}   // namespace f4m_14174d6f0

// @f4 0x14174d700
// hkOstream::printf   hkostream.cpp:230
namespace f4m_14174d710 {
namespace hkString
{
    int vsnprintf(char* buf, int len, const char* fmt, void* args);
}

class hkStreamWriter;
void writeString_f(hkStreamWriter* writer, const char* str);

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    uint32_t m_memSizeAndRefCount;      // 0x08
};

class hkOstream : public hkReferencedObject
{
public:
    // src: PC_PDB_2019 0x14174d710
    void printf(const char* fmt, ...);

    hkStreamWriter* m_writer;           // 0x10
};

void hkOstream::printf(const char* fmt, ...)
{
    char buf[10024];
    va_list args;
    va_start(args, fmt);
    hkString::vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);
    writeString_f(m_writer, buf);
}
}   // namespace f4m_14174d710

// @f4 0x14174d780
// hkOstream::setStreamWriter   hkostream.cpp:277
namespace f4m_14174d790 {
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

class hkStreamWriter : public hkReferencedObject
{
};

class hkOstream : public hkReferencedObject
{
public:
    void setStreamWriter(hkStreamWriter* newWriter);


    hkRefPtr<hkStreamWriter> m_writer;
};

// src: PC_PDB_2019 0x14174d790
void hkOstream::setStreamWriter(hkStreamWriter* newWriter)
{
    m_writer = newWriter;
}
}   // namespace f4m_14174d790

// @f4 0x14174d810
// hkOstream::getClassType   hkostream.cpp:283
namespace f4m_14174d820 {
extern unsigned char hkOstreamClass_f[];

void* hkOstream_getClassType()
{
    return hkOstreamClass_f;
}
}   // namespace f4m_14174d820

// @f4 0x14174d820
// writeString   hkostream.cpp:28
namespace f4m_14174d830 {
int hkString_strLen(const char* text);

struct hkOStream_14174d830
{
    uint8_t pad00[0x28];
    void (*write)(void* stream, const char* text, int length);
};

struct hkOStreamVtable_14174d830
{
    hkOStream_14174d830* vtable;
};

// src: PC_PDB_2019 0x14174d830
void writeString(hkOStreamVtable_14174d830* sb, const char* s)
{
    if (s != 0)
    {
        hkOStream_14174d830* stream = sb->vtable;
        int length = hkString_strLen(s);
        stream->write(sb, s, length);
    }
    else
    {
        sb->vtable->write(sb, "(null)", 6);
    }
}
}   // namespace f4m_14174d830

// @f4 0x14174d8f0
// hkArrayStreamWriter::hkArrayStreamWriter   hkarraystreamwriter.h:206
namespace f4m_14174d900 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

enum hkResult
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkArrayBaseChar
{
    char* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
};

template <class T, class A>
class hkArray : public hkArrayBaseChar
{
};

class hkStreamWriter
{
public:
    void** m_vtable;
    int m_flags;
    int m_pad0c;
};

class hkArrayStreamWriter : public hkStreamWriter
{
public:
    enum ArrayOwnership
    {
        ARRAY_OWNERSHIP_NONE,
        ARRAY_OWNERSHIP_OWNS
    };

    hkArrayStreamWriter(hkArray<char, hkContainerHeapAllocator>* arr, ArrayOwnership o);

    hkArrayBaseChar* m_arr;
    hkMemoryAllocator* m_allocator;
    int m_offset;
    ArrayOwnership m_ownerShip;
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern void* DAT_142dc3dc8[];
extern "C" void hkArrayUtil_reserve(hkResult* result, hkMemoryAllocator& alloc, void* array, int capacity, int elementSize);

// src: PC_PDB_2019 0x14174d900
hkArrayStreamWriter::hkArrayStreamWriter(hkArray<char, hkContainerHeapAllocator>* arr, ArrayOwnership o)
{
    m_flags = 0xffff0001;
    m_arr = arr;
    m_vtable = (void**)DAT_142dc3dc8;
    m_allocator = &hkContainerHeapAllocator_s_alloc;
    int size = arr->m_size;
    m_ownerShip = o;
    m_offset = size;
    int wanted = arr->m_size;
    int capacity = arr->m_capacityAndFlags;
    wanted++;
    capacity &= 0x3fffffff;
    if (capacity < wanted) {
        int doubled = capacity + capacity;
        if (wanted < doubled)
            wanted = doubled;
        hkResult result;
        hkArrayUtil_reserve(&result, hkContainerHeapAllocator_s_alloc, arr, wanted, 1);
    }
    hkArrayBaseChar* array = m_arr;
    array->m_data[array->m_size] = 0;
}
}   // namespace f4m_14174d900

// @f4 0x14174d990
// hkRefPtr<hkStreamWriter>::~hkRefPtr<hkStreamWriter>   hkrefptr.inl:61
namespace f4m_14174d9a0 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_14174d9a0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_14174d9a0();
};

hkRefPtr_14174d9a0::~hkRefPtr_14174d9a0() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_14174d9a0

// @f4 0x14174d9f0
// hkArrayStreamWriter::~hkArrayStreamWriter   hkarraystreamwriter.h:218
namespace f4m_14174da00 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0xc];
    int m24; // +0x24
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142dc3dc8[];
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* hkArrayStreamWriter_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142dc3dc8;
    if (apArg1->m24 == 0)
    {
        if (apArg1->m10 != 0)
        {
            void* value = apArg1->m10;
            TlsGetValue(hkMemoryRouter_s_memoryRouter)->m58->vf2(value, 0x10);
            apArg1->m0 = DAT_142c4a7c0;
            return DAT_142c4a7c0;
        }
        apArg1->m0 = DAT_142c4a7c0;
        return DAT_142c4a7c0;
    }
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_14174da00

// @f4 0x14174da70
// hkMemoryTrackStreamWriter::~hkMemoryTrackStreamWriter   hkarraystreamwriter.h:107
namespace f4m_14174da80 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    int m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142dc3d58[];
void hkMemoryTrack_dtor(void*);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* hkMemoryTrackStreamWriter_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142dc3d58;
    if (apArg1->m18 == 0)
    {
        if (apArg1->m10 != 0)
        {
            void* value = apArg1->m10;
            hkMemoryTrack_dtor(apArg1->m10);
            TlsGetValue(hkMemoryRouter_s_memoryRouter)->m58->vf2(value, 0x20);
            apArg1->m0 = DAT_142c4a7c0;
            return DAT_142c4a7c0;
        }
        apArg1->m0 = DAT_142c4a7c0;
        return DAT_142c4a7c0;
    }
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_14174da80

// @f4 0x14174db00
// hkArrayStreamWriter::operator new   hkarraystreamwriter.h:183
namespace f4m_14174db10 {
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

void hkArrayStreamWriter_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_14174db10

// @f4 0x14174db30
// hkMemoryTrackStreamWriter::operator new   hkarraystreamwriter.h:88
namespace f4m_14174db40 {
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

void hkMemoryTrackStreamWriter_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_14174db40

// @f4 0x14174db60
// hkArrayBase<char>::operator delete   hkarray.h:74
namespace f4m_14174db70 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkArrayBase_op_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_14174db70

// @f4 0x14174dba0
// hkArrayStreamWriter::operator delete   hkarraystreamwriter.h:183
namespace f4m_14174dbb0 {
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

void hkArrayStreamWriter_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_14174dbb0

// @f4 0x14174dbf0
// hkMemoryTrack::operator delete   hkarraystreamwriter.h:24
namespace f4m_14174dc00 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkMemoryTrack_op_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x20));
  }
  return;
}
}   // namespace f4m_14174dc00

// @f4 0x14174dc30
// hkMemoryTrackStreamWriter::operator delete   hkarraystreamwriter.h:88
namespace f4m_14174dc40 {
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

void hkMemoryTrackStreamWriter_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_14174dc40

// @f4 0x14174dc80
// hkOstream::operator delete   hkostream.h:41
namespace f4m_14174dc90 {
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

void hkOstream_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_14174dc90

// @f4 0x14174dcd0
// hkRefPtr<hkStreamWriter>::operator=   hkrefptr.inl:109
namespace f4m_14174dce0 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_14174dce0 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x14174dce0
template <>
void hkRefPtr<Obj_14174dce0>::operator=(Obj_14174dce0* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_14174dce0

// @f4 0x14174dd60
// hkRefPtr<hkStreamWriter>::operator=   hkrefptr.inl:97
namespace f4m_14174dd70 {
// src: reasoned 0x14174dd70
class hkRefObj {
public:
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void deleteThisInternal();
    long m_refDword;
    void removeReference()
    {
        if ((short)(m_refDword >> 16)) {
            long cur, nxt;
            do {
                cur = m_refDword;
                nxt = cur ^ (((cur - 1) ^ cur) & 0xffff);
            } while (_InterlockedCompareExchange(&m_refDword, nxt, cur) != cur);
            if ((short)nxt == 0)
                deleteThisInternal();
        }
    }
};
struct hkRefNew_x { hkRefObj* m_pntr; };
struct hkRefPtr_x { hkRefObj* m_pntr; };
void hkRefPtr_op_assign(hkRefPtr_x* self, hkRefNew_x e)
{
    hkRefObj* old = self->m_pntr;
    if (old) {
        old->removeReference();
    }
    self->m_pntr = e.m_pntr;
}
}   // namespace f4m_14174dd70

// @f4 0x14174de30
// hkArrayBase<char>::`scalar deleting destructor'
namespace f4m_14174de40 {
struct ThreadData_14174de40 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* allocator;
};

struct Object_14174de40 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* ptr, uint32_t flags);
};

extern uint32_t hkMemoryRouter_s_memoryRouter;

void* hkArrayBase_scalar_deleting_destructor(void* ptr, uint8_t flags)
{
    if ((flags & 1) != 0 && ptr != 0) {
        ThreadData_14174de40* threadData = (ThreadData_14174de40*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Object_14174de40* allocator = (Object_14174de40*)threadData->allocator;
        allocator->unk10(ptr, 0x10);
    }
    return ptr;
}
}   // namespace f4m_14174de40

// @f4 0x14174de70
// hkArrayStreamWriter::`scalar deleting destructor'
namespace f4m_14174de80 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkArrayStreamWriter_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_14174de80(hkObj* self, uint32_t flags) {
    hkArrayStreamWriter_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14174de80

// @f4 0x14174ded0
// hkMemoryTrack::`scalar deleting destructor'
namespace f4m_14174dee0 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hkMemoryTrack_dtor(void* object);

struct TlsContext_14174dee0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

struct TlsBlock_14174dee0
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    TlsContext_14174dee0* context;
};

void* hkMemoryTrack_scalar_deleting_destructor(void* object, uint32_t flags)
{
    hkMemoryTrack_dtor(object);

    if ((flags & 1) != 0 && object != 0)
    {
        TlsBlock_14174dee0* tls = (TlsBlock_14174dee0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        tls->context->unk10(object, 0x20);
    }

    return object;
}
}   // namespace f4m_14174dee0

// @f4 0x14174df20
// hkMemoryTrackStreamWriter::`scalar deleting destructor'
namespace f4m_14174df30 {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

extern void hkMemoryTrackStreamWriter_dtor(hkReferencedObject* self);

void* hkMemoryTrackStreamWriter_scalar_deleting_destructor(hkReferencedObject* self, unsigned int flags)
{
    hkMemoryTrackStreamWriter_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace f4m_14174df30

// @f4 0x14174df80
// hkOstream::`scalar deleting destructor'
namespace f4m_14174df90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkOstream_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_14174df90(hkObj* self, uint32_t flags) {
    hkOstream_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14174df90

// @f4 0x14174dfe0
// hkArrayStreamWriter::getClassType   hkarraystreamwriter.h:247
namespace f4m_14174dff0 {
extern unsigned char hkArrayStreamWriterClass[];

void* hkArrayStreamWriter_getClassType()
{
    return hkArrayStreamWriterClass;
}
}   // namespace f4m_14174dff0

// @f4 0x14174dff0
// hkMatrix3d::getColumn   hkmatrix3d.inl:16
namespace f4m_14174e000 {
uint8_t* hkMatrix3d_getColumn(uint8_t* base, int32_t index)
{
    return base + (int64_t)index * 32;
}
}   // namespace f4m_14174e000

// @f4 0x14174e000
// hkSingleton<hkFileSystem>::getInstance   hksingleton.h:28
namespace f4m_14174e010 {
extern void* hkSingleton_s_instance;

void* hkSingleton_getInstance()
{
    return hkSingleton_s_instance;
}
}   // namespace f4m_14174e010

// @f4 0x14174e010
// hkSimdDouble64::getReal   hkssesimdreal_d.inl:66
namespace f4m_14174e020 {
struct Obj_14174e020
{
    double f;
};

double hkSimdDouble64_getReal(Obj_14174e020* p)
{
    return p->f;
}
}   // namespace f4m_14174e020

// @f4 0x14174e020
// hkTransformd::getRotation   hktransformd.inl:42
namespace f4m_14174e030 {
// src: PC_PDB_2019 0x14174e030  hkRotationd const& hkTransformd::getRotation() const
struct hkTransformd_getRotation
{
    hkTransformd_getRotation();
};

hkTransformd_getRotation::hkTransformd_getRotation()
{
}
}   // namespace f4m_14174e030

// @f4 0x14174e030
// hkArrayBase<unsigned char *>::getSize   hkarray.inl:41
namespace f4m_14174e040 {
// src: PC_PDB_2019 0x14174e040  int hkArrayBase<unsigned char*>::hkArrayBase_getSize() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int hkArrayBase_getSize() const;
};

int hkArrayBase::hkArrayBase_getSize() const
{
    return size;
}
}   // namespace f4m_14174e040

// @f4 0x14174e040
// hkMemoryTrack::getSize   hkarraystreamwriter.h:45
namespace f4m_14174e050 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkArray
{
    uint8_t unknown000[8];
    int unknown008;
    int unknown00c;
};

struct hkMemoryTrack
{
    int m_numBytesPerSector;
    int m_numBytesLastSector;
    int m_numBytesRead;
    int m_numSectorsUnloaded;
    hkArray m_sectors;
};

int hkMemoryTrack_getSize(const hkMemoryTrack* object)
{
    return (object->m_numSectorsUnloaded - 1 + object->m_sectors.unknown008) * object->m_numBytesPerSector + object->m_numBytesLastSector;
}
}   // namespace f4m_14174e050

// @f4 0x14174e050
// hkTransformd::getTranslation   hktransformd.inl:136
namespace f4m_14174e060 {
// src: PC_PDB_2019 0x14174e060
class hkVector4d;
class hkTransformd {
public:
    class hkVector4d const & getTranslation() const;
};

class hkVector4d const & hkTransformd::getTranslation() const
{
    return *reinterpret_cast<class hkVector4d const*>(reinterpret_cast<const char*>(this) + 0x60);
}
}   // namespace f4m_14174e060

// @f4 0x14174e060
// hkArrayStreamWriter::isOk   hkarraystreamwriter.h:230
namespace f4m_14174e070 {
unsigned char* hkArrayStreamWriter_isOk(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace f4m_14174e070

// @f4 0x14174e070
// hkMemoryTrackStreamWriter::isOk   hkarraystreamwriter.h:119
namespace f4m_14174e080 {
unsigned char* hkMemoryTrackStreamWriter_isOk(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace f4m_14174e080

// @f4 0x14174e080
// hkArrayStreamWriter::nullTerminate   hkarraystreamwriter.h:191
namespace f4m_14174e090 {
struct HashSlot_141748b20;
struct HashTable_141748b20;

struct HashSlot_14174e090
{
    uint32_t value;                      
};

struct HashTable_14174e090
{
    uint8_t* data;                       
    int32_t size;                        
    uint32_t capacity;                   
};

struct Container_14174e090
{
    uint64_t unk00;                      
    uint64_t unk08;                      
    HashTable_14174e090* table;                    
    void* key;                           
};
void hkArrayUtil_reserve(HashSlot_141748b20*,void*,HashTable_141748b20*,int,int);

void hkArrayStreamWriter_nullTerminate(Container_14174e090* container)
{
    HashTable_14174e090* table = container->table;
    int needed = table->size + 1;
    const int capacity = table->capacity & 0x3FFFFFFF;

    if (capacity < needed)
    {
        HashSlot_14174e090 slot;
        const int doubled = capacity + capacity;
        if (needed < doubled)
            needed = doubled;
        hkArrayUtil_reserve((HashSlot_141748b20*)&slot, container->key, (HashTable_141748b20*)table, needed, 1);
    }

    container->table->data[container->table->size] = 0;
}
}   // namespace f4m_14174e090

// @f4 0x14174e0e0
// hkMemoryTrackStreamWriter::seek   hkarraystreamwriter.h:124
namespace f4m_14174e0f0 {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkMemoryTrackStreamWriter_seek(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_14174e0f0

// @f4 0x14174e0f0
// hkArrayStreamWriter::seekTellSupported   hkarraystreamwriter.h:235
namespace f4m_14174e100 {
unsigned char* hkArrayStreamWriter_seekTellSupported(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace f4m_14174e100

// @f4 0x14174e100
// hkMemoryTrackStreamWriter::seekTellSupported   hkarraystreamwriter.h:123
namespace f4m_14174e110 {
unsigned char* hkMemoryTrackStreamWriter_seekTellSupported(const void* context, unsigned char* value)
{
    *value = 0;
    return value;
}
}   // namespace f4m_14174e110

// @f4 0x14174e110
// hkRefNew<hkStreamWriter>::stealOwnership   hkrefptr.h:26
namespace f4m_14174e120 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


void* hkRefNew_stealOwnership(Object* apArg1)
{
    void* value = apArg1->m0;
    apArg1->m0 = 0;
    return value;
}
}   // namespace f4m_14174e120

// @f4 0x14174e120
// hkArrayStreamWriter::tell   hkarraystreamwriter.h:242
namespace f4m_14174e130 {
// src: PC_PDB_2019 0x14174e130  
struct hkArrayStreamWriter_tell
{
    uint8_t pad0[0x20];   // 0x00
    int value;                // 0x20
    int get() const;
};

int hkArrayStreamWriter_tell::get() const
{
    return value;
}
}   // namespace f4m_14174e130

// @f4 0x14174e130
// hkMemoryTrackStreamWriter::tell   hkarraystreamwriter.h:125
namespace f4m_14174e140 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct TrackData
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint8_t unknown008[0x4];
    uint32_t unknown00c;
    uint8_t unknown010[0x8];
    uint32_t unknown018;
};

struct hkMemoryTrackStreamWriter
{
    uint8_t unknown000[0x10];
    TrackData* data;
};

int hkMemoryTrackStreamWriter_tell(const hkMemoryTrackStreamWriter* object)
{
    TrackData* data = object->data;
    uint32_t value = data->unknown00c - 1;
    value += data->unknown018;
    value *= data->unknown000;
    value += data->unknown004;
    return value;
}
}   // namespace f4m_14174e140

// @f4 0x14174e150
// hkRefPtr<hkStreamWriter>::val   hkrefptr.inl:127
namespace f4m_14174e160 {
// src: PC_PDB_2019 0x14174e160  hkRefPtr<hkStreamWriter>::val
struct hkRefPtr
{
    void* ptr;                // 0x00
    void* val() const;
};

void* hkRefPtr::val() const
{
    return ptr;
}
}   // namespace f4m_14174e160

// @f4 0x142ae19b0
// `dynamic initializer for 'hkOstreamClass''   hkostream.cpp:24
namespace f4m_142ae19c0 {
extern unsigned char hkOstreamClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkOstreamClass()
{
    hkClass_ctor(hkOstreamClass_f, "hkOstream", 0, 24, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae19c0

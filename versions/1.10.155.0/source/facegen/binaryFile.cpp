#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <string>
#include <sstream>
#include <stdlib.h>
#include <stdio.h>
#include <vector>
#include <new>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x14292de30
// FutBinaryFileC::FutBinaryFileC   binaryfile.cpp:28
namespace f4m_14292de40 {
// src: PC_PDB_2019 0x14292de40
// FutBinaryFileC::FutBinaryFileC(std::basic_string<char,...> const& a_fileId)
// FaceGen/binaryFile.cpp

namespace std {

template<class C> struct char_traits {};
template<class T> class allocator {};

template<class C, class Traits, class Alloc>
class basic_string
{
    union Bx { C buf[16]; C* ptr; } _Bx;
    size_t _Mysize;
    size_t _Myres;
public:
    basic_string()
    {
        _Myres = 15;
        _Mysize = 0;
        _Bx.buf[0] = 0;
    }
    ~basic_string();
    basic_string& assign(const basic_string& s, size_t pos, size_t n) throw(...);
    basic_string& operator=(const basic_string& s)
    {
        if (this != &s)
            assign(s, 0, (size_t)-1);
        return *this;
    }
    size_t size() const { return _Mysize; }
    C& operator[](size_t i)
    {
        C* p = _Bx.buf;
        if (_Myres >= 16)
            p = _Bx.ptr;
        return p[i];
    }
};

}

extern "C" void fr2Assert(char const* file, int line);

class FutBinaryFileC
{
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > m_fname;
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > fileId;
    void* fptr;
public:
    FutBinaryFileC(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const& a_fileId);
    virtual void vf();
};

FutBinaryFileC::FutBinaryFileC(
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > const& a_fileId)
{
    fileId = a_fileId;
    if (fileId.size() != 8)
        fr2Assert("binaryFile.cpp", 31);
    fptr = 0;
    fileId[5] = '0';
}
}   // namespace f4m_14292de40

// @f4 0x14292dee0
// FutBinaryFileC::changeFileId   binaryfile.cpp:44
namespace f4m_14292def0 {
struct Str {
    union { void* p; char buf[0x10]; };
    uint64_t size;   // +0x10
    uint64_t cap;    // +0x18
};

struct Self {
    char pad[0x28];
    Str str;         // +0x28
    void* field48;   // +0x48
};

void fr2Assert(const char*, int);
void std_basic_string_assign(Str*, const Str*, uint64_t, uint64_t);

void FutBinaryFileC_changeFileId(Self* self, Str* other)
{
    if (other->size != 8)
        fr2Assert("binaryFile.cpp", 0x2d);
    if (self->field48 != 0)
        fr2Assert("binaryFile.cpp", 0x2e);
    Str* s = &self->str;
    if (s != other)
        std_basic_string_assign(s, other, 0, (uint64_t)-1);
    if (s->cap >= 0x10)
        ((char*)s->p)[5] = '0';
    else
        s->buf[5] = '0';
}
}   // namespace f4m_14292def0

// @f4 0x14292df70
// FutBinaryFileC::isCorrectFileId   binaryfile.cpp:66
namespace f4m_14292df80 {
enum FutErrorCodeE { FileReadError = 1, FileOpenError = 4 };
void futSetLastError(FutErrorCodeE, std::string);

class FutBinaryFileC {
    virtual ~FutBinaryFileC();
    std::string m_fname, fileId;
    FILE* fptr;
public:
    bool isCorrectFileId(const std::string& fname);
};

struct FutFileHandle {
    FILE* file;
    void close() { fclose(file); file = 0; }
    ~FutFileHandle() { if (file) fclose(file); }
};

extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(char* cbuffer, unsigned int* fence);
extern "C" void MemoryManager_Deallocate(char* cbuffer, void* ptr, bool aligned);

inline void operator delete(void* ptr) throw()
{
    if (ptr) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, ptr, false);
    }
}

// src: PC_PDB_2019 0x14292df80
bool FutBinaryFileC::isCorrectFileId(const std::string& fname) {
    FutFileHandle fp = { fopen(fname.c_str(), "rb") };
    if (!fp.file) {
        futSetLastError(FileOpenError, fname);
        return false;
    }
    std::vector<char> buff(fileId.size() + 1);
    if (fread(&buff[0], fileId.size(), 1, fp.file) != 1) {
        fp.close();
        futSetLastError(FileReadError, fname);
        return false;
    }
    buff[fileId.size()] = 0;
    fp.close();
    buff[5] = fileId[5];
    if (fileId == &buff[0]) return true;
    return false;
}
}   // namespace f4m_14292df80

// @f4 0x14292e140
// FutBinaryFileC::openForRead   binaryfile.cpp:106
namespace f4m_14292e150 {
#define _HAS_EXCEPTIONS 0


// src: PC_PDB_2019 0x141b0efd0
class MemoryManager
{
public:
    void* Allocate(size_t size, unsigned alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);
    static MemoryManager& Instance();

protected:
    static void UpdateInitState(char* buffer, unsigned* initFence);
};

extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

inline void* operator new(size_t size)
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

inline void operator delete(void* memory) throw()
{
    MemoryManager::Instance().Deallocate(memory, false);
}

// src: reasoned names for file ID and file access errors
enum FutErrorCodeE
{
    WrongFileId = 2,
    FileError = 4
};

// src: PC_PDB_2019 0x14292da50
void futSetLastError(FutErrorCodeE error, std::string fileName);

// src: PC_PDB_2019 0x14292e150
class FutBinaryFileC
{
public:
    virtual ~FutBinaryFileC();
    virtual bool openForRead(const std::string& a_fname);
    virtual bool openForOverwrite(const std::string& fileName);
    virtual bool openForUpdate(const std::string& fileName);
    virtual bool openForAppend(const std::string& fileName);
    virtual bool Write(const void* data, unsigned size, unsigned count);
    virtual bool readHeader(void* data, unsigned size, unsigned count);
    // src: reasoned names for file operations
    virtual bool Read(void* data, unsigned size, unsigned count);
    virtual bool writeHeader(const void* data, unsigned size, unsigned count);
    virtual bool flush();
    virtual void close();

private:
    std::string m_fname;
    std::string fileId;
    FILE* fptr;
};

// src: PC_PDB_2019 0x14292e150
bool FutBinaryFileC::openForRead(const std::string& a_fname)
{
    close();
    fptr = fopen(a_fname.c_str(), "rb");
    if (!fptr)
    {
        futSetLastError(FileError, a_fname);
        return false;
    }

    std::vector<char> buff(fileId.size() + 1);
    if (!readHeader(&buff[0], static_cast<unsigned>(fileId.size()), 1))
        return false;

    std::vector<char> buff2(buff);
    buff2[5] = fileId[5];
    if (fileId != &buff2[0])
    {
        futSetLastError(WrongFileId, a_fname);
        close();
        return false;
    }
    if (buff[5] > '0' && fileId[5] != buff[5])
    {
        futSetLastError(FileError, a_fname);
        close();
        return false;
    }

    fileId[5] = buff[5];
    m_fname = a_fname;
    return true;
}
}   // namespace f4m_14292e150

// @f4 0x14292ea40
// FutBinaryFileC::writeHeader   binaryfile.cpp:270
namespace f4m_14292ea50 {
// Stand-in for the VS2012 std::string layout; the copy constructor's assign is called by address.
struct GameString
{
	GameString(const GameString& a_rhs)
	{
		reserved = 15;
		size = 0;
		buffer[0] = 0;
		std_basic_string_assign(a_rhs, 0, static_cast<uint64_t>(-1));
	}

	GameString& std_basic_string_assign(const GameString& a_rhs, uint64_t a_pos, uint64_t a_count);  // assign

	char     buffer[16];  // 00
	uint64_t size;        // 10
	uint64_t reserved;    // 18
};

void futSetLastError_f(int32_t a_level, GameString a_fileName);  // report a file error

// src: RTTI owner (FutBinaryFileC, virtual function slot 5) - writes a_count items; on failure reports and closes.
class FutBinaryFileC
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual bool Write(const void* a_data, uint32_t a_size, uint32_t a_count);  // 28
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Close();  // 50

	GameString fileName;  // 08
	uint64_t   unk28;     // 28
	uint64_t   unk30;     // 30
	uint64_t   unk38;     // 38
	uint64_t   unk40;     // 40
	FILE*      file;      // 48
};

bool FutBinaryFileC::Write(const void* a_data, uint32_t a_size, uint32_t a_count)
{
	if (!file)
		return false;
	if (fwrite(a_data, a_size, a_count, file) != a_count) {
		futSetLastError_f(6, fileName);
		Close();
		return false;
	}
	return true;
}
}   // namespace f4m_14292ea50

// @f4 0x14292eae0
// FutBinaryFileC::readHeader   binaryfile.cpp:291
namespace f4m_14292eaf0 {
struct _iobuf;

extern void* imp_fread;

extern "C" size_t __cdecl fread(void*, size_t, size_t, _iobuf*);

extern "C" void std_basic_string_assign(void* result, const void* source, size_t pos, size_t count);
extern "C" void futSetLastError_f(unsigned int code, const void* message);

class FutBinaryFileC
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual bool readHeader(void* data, unsigned int size, unsigned int num);
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();

    uint8_t pad08[0x40];
    _iobuf* fptr;
};

// src: PC_PDB_2019 0x14292eaf0
bool FutBinaryFileC::readHeader(void* data, unsigned int size, unsigned int num)
{
    _iobuf* stream = fptr;
    if (stream == 0)
        return false;

    size_t count = num;
    if (((size_t (__cdecl *)(void*, size_t, size_t, _iobuf*))imp_fread)(data, size, count, stream) != count)
    {
        char message[0x20];
        *(size_t*)(message + 0x18) = 0xF;
        *(size_t*)(message + 0x10) = 0;
        message[0] = 0;
        std_basic_string_assign(message, (uint8_t*)this + 8, 0, (size_t)-1);
        futSetLastError_f(1, message);
        void** vtable = *(void***)this;
        ((void (__fastcall *)(FutBinaryFileC*))vtable[10])(this);
        return false;
    }
    return true;
}
}   // namespace f4m_14292eaf0

// @f4 0x14292eb80
// FutBinaryFileC::write   binaryfile.cpp:316
namespace f4m_14292eb90 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
};


void FutBinaryFileC_write(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s5();
    return;
}
}   // namespace f4m_14292eb90

// @f4 0x14292eb90
// FutBinaryFileC::read   binaryfile.cpp:332
namespace f4m_14292eba0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
};


void FutBinaryFileC_read(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s6();
    return;
}
}   // namespace f4m_14292eba0

// @f4 0x14292eba0
// FutBinaryFileC::seek   binaryfile.cpp:346
namespace f4m_14292ebb0 {
// The runtime library's narrow string (16-byte inline buffer, size, capacity).
struct FileName {
	union {
		char buffer[16];
		char* pointer;
	} text;
	size_t size;
	size_t capacity;

	FileName(const FileName& other)
	{
		capacity = 15;
		size = 0;
		text.buffer[0] = 0;
		std_basic_string_assign(other, 0, static_cast<size_t>(-1));
	}

	FileName& std_basic_string_assign(const FileName& other, size_t position, size_t count);
};

void futSetLastError_f(int code, FileName message);

class FutBinaryFileC
{
public:
	virtual ~FutBinaryFileC();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual bool FutBinaryFileC_seek(long offset);
	virtual void Close();

	FileName name;  // 0x08
	uint64_t unk28;
	uint64_t unk30;
	uint64_t unk38;
	uint64_t unk40;
	FILE* file;  // 0x48
};

// Moves to an absolute offset; on failure records error 7 with the file's name and closes the file.
bool FutBinaryFileC::FutBinaryFileC_seek(long offset)
{
	if (!file)
		return false;
	if (fseek(file, offset, SEEK_SET) != 0) {
		futSetLastError_f(7, name);
		Close();
		return false;
	}
	return true;
}
}   // namespace f4m_14292ebb0

// @f4 0x14292ec20
// FutBinaryFileC::close   binaryfile.cpp:365
namespace f4m_14292ec30 {
extern char DAT_142c4bb83[];
struct Object_14292ec30 {
    char pad00[8];
    char name[0x40];  // 08
    FILE* file;       // 48
};
void std_basic_string_assign_2(void* name, const char* text, uint32_t length);

// Closes the file (when open) and clears the name.
void FutBinaryFileC_close(Object_14292ec30* object)
{
    if (object->file) {
        fclose(object->file);
    }
    std_basic_string_assign_2(object->name, DAT_142c4bb83, 0);
    object->file = 0;
}
}   // namespace f4m_14292ec30

// @f4 0x14292ec70
// file_ptr::~file_ptr   file_ptr.hpp:81
namespace f4m_14292ec80 {
// A file handle owner.
struct FileHolder_14292ec80
{
	FILE* m_file;  // 00

	void file_ptr_dtor();
};

// Closes the file when one is open.
void FileHolder_14292ec80::file_ptr_dtor()
{
	if (m_file)
		fclose(m_file);
}
}   // namespace f4m_14292ec80

// @f4 0x14292ec90
// file_ptr::operator _iobuf *   file_ptr.hpp:45
namespace f4m_14292eca0 {
struct UnkObject {
    void* unk00;
};

void* file_ptr_op_convert(UnkObject* self) {
    return self->unk00;
}
}   // namespace f4m_14292eca0

// @f4 0x14292eca0
// file_ptr::close   file_ptr.hpp:107
namespace f4m_14292ecb0 {
// Closes the held file, if any, and clears the holder.
void file_ptr_close(FILE** holder)
{
    if (*holder) {
        fclose(*holder);
    }
    *holder = 0;
}
}   // namespace f4m_14292ecb0

// @f4 0x142b50b20
// `dynamic initializer for 'std::_Error_objects<int>::_Generic_object''   xmemory0:627
namespace f4m_142b50b30 {
void destroy_Generic_object();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Generic_object()
{
    atexit_f(destroy_Generic_object);
}
}   // namespace f4m_142b50b30

// @f4 0x142b50b30
// `dynamic initializer for 'std::_Error_objects<int>::_Iostream_object''   xmemory0:627
namespace f4m_142b50b40 {
void destroy_Iostream_object();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Iostream_object()
{
    atexit_f(destroy_Iostream_object);
}
}   // namespace f4m_142b50b40

// @f4 0x142b50b40
// `dynamic initializer for 'std::_Error_objects<int>::_System_object''   xmemory0:627
namespace f4m_142b50b50 {
void destroy_System_object();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_System_object()
{
    atexit_f(destroy_System_object);
}
}   // namespace f4m_142b50b50

// @f4 0x142b50b50
// `dynamic initializer for 'std::num_put<char,std::back_insert_iterator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >::id''   xmemory0:627
namespace f4m_142b50b60 {
extern void* std_num_put_id;

void init_id()
{
    std_num_put_id = 0;
}
}   // namespace f4m_142b50b60

// @f4 0x142b50b60
// `dynamic initializer for 'std::num_put<wchar_t,std::back_insert_iterator<std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> > > >::id''   xmemory0:627
namespace f4m_142b50b70 {
extern __int64 std_num_put_id_2;

void init_id_2()
{
	std_num_put_id_2 = 0;
}
}   // namespace f4m_142b50b70

// @f4 0x142b50b70
// `dynamic initializer for 'DEG_10''   bscoremath.h:46
namespace f4m_142b50b80 {
extern float DEG_1_f;
extern float DAT_142c52e94;
extern float DEG_10_f;

void init_DEG_10()
{
	DEG_10_f = DAT_142c52e94 * DEG_1_f;
}
}   // namespace f4m_142b50b80

// @f4 0x142b50b90
// `dynamic initializer for 'DEG_120''   bscoremath.h:53
namespace f4m_142b50ba0 {
extern float DEG_1_f;
extern float DAT_142c5617c;
extern float DEG_120_f;

void init_DEG_120()
{
	DEG_120_f = DAT_142c5617c * DEG_1_f;
}
}   // namespace f4m_142b50ba0

// @f4 0x142b50bb0
// `dynamic initializer for 'DEG_135''   bscoremath.h:54
namespace f4m_142b50bc0 {
extern float DEG_1_f;
extern float DAT_142d39f80;
extern float DEG_135_f;

void init_DEG_135()
{
	DEG_135_f = DAT_142d39f80 * DEG_1_f;
}
}   // namespace f4m_142b50bc0

// @f4 0x142b50bd0
// `dynamic initializer for 'DEG_150''   bscoremath.h:55
namespace f4m_142b50be0 {
extern float DEG_1_f;
extern float DAT_142d2bb88;
extern float DEG_150_f;

void init_DEG_150()
{
	DEG_150_f = DAT_142d2bb88 * DEG_1_f;
}
}   // namespace f4m_142b50be0

// @f4 0x142b50bf0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b50c00 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142b50c00

// @f4 0x142b50c10
// `dynamic initializer for 'DEG_180''   bscoremath.h:56
namespace f4m_142b50c20 {
extern float DEG_1_f;
extern float DAT_142c54434;
extern float DEG_180_f;

void init_DEG_180()
{
	DEG_180_f = DAT_142c54434 * DEG_1_f;
}
}   // namespace f4m_142b50c20

// @f4 0x142b50c30
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b50c40 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b50c40

// @f4 0x142b50c50
// `dynamic initializer for 'DEG_270''   bscoremath.h:57
namespace f4m_142b50c60 {
extern float DEG_1_f;
extern float DAT_142c97380;
extern float DEG_270_f;

void init_DEG_270()
{
	DEG_270_f = DAT_142c97380 * DEG_1_f;
}
}   // namespace f4m_142b50c60

// @f4 0x142b50c70
// `dynamic initializer for 'DEG_30''   bscoremath.h:48
namespace f4m_142b50c80 {
extern float DEG_1_f;
extern float DAT_142c6756c;
extern float DEG_30_f;

void init_DEG_30()
{
	DEG_30_f = DAT_142c6756c * DEG_1_f;
}
}   // namespace f4m_142b50c80

// @f4 0x142b50c90
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142b50ca0 {
extern float DEG_1_f;
extern float DAT_142c66a6c;
extern float DEG_360_f;

void init_DEG_360()
{
	DEG_360_f = DAT_142c66a6c * DEG_1_f;
}
}   // namespace f4m_142b50ca0

// @f4 0x142b50cb0
// `dynamic initializer for 'DEG_45''   bscoremath.h:49
namespace f4m_142b50cc0 {
extern float DEG_1_f;
extern float DEG_45_f;

void init_DEG_45()
{
    DEG_45_f = DEG_1_f * 45.0f;
}
}   // namespace f4m_142b50cc0

// @f4 0x142b50cd0
// `dynamic initializer for 'DEG_5''   bscoremath.h:45
namespace f4m_142b50ce0 {
extern float DEG_1_f;
extern float DAT_142c4b1b8;
extern float DEG_5_f;

void init_DEG_5()
{
	DEG_5_f = DAT_142c4b1b8 * DEG_1_f;
}
}   // namespace f4m_142b50ce0

// @f4 0x142b50cf0
// `dynamic initializer for 'DEG_60''   bscoremath.h:50
namespace f4m_142b50d00 {
extern float DEG_1_f;
extern float DAT_142c4b1c0;
extern float DEG_60_f;

void init_DEG_60()
{
	DEG_60_f = DAT_142c4b1c0 * DEG_1_f;
}
}   // namespace f4m_142b50d00

// @f4 0x142b50d10
// `dynamic initializer for 'DEG_75''   bscoremath.h:51
namespace f4m_142b50d20 {
extern float DEG_1_f;
extern float DAT_142d2bb84;
extern float DEG_75_f;

void init_DEG_75()
{
	DEG_75_f = DAT_142d2bb84 * DEG_1_f;
}
}   // namespace f4m_142b50d20

// @f4 0x142b50d30
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142b50d40 {
extern float DEG_1_f;
extern float DAT_142c4cd98;
extern float DEG_90_f;

void init_DEG_90()
{
	DEG_90_f = DAT_142c4cd98 * DEG_1_f;
}
}   // namespace f4m_142b50d40

// @f4 0x142c0be70
// `dynamic atexit destructor for 'std::_Error_objects<int>::_Generic_object''
namespace f4m_142c0be80 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_Generic_object;

void destroy_Generic_object()
{
    std_Error_objects_Generic_object = &DAT_142c67040;
}
}   // namespace f4m_142c0be80

// @f4 0x142c0be80
// `dynamic atexit destructor for 'std::_Error_objects<int>::_Iostream_object''
namespace f4m_142c0be90 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_Iostream_object;

void destroy_Iostream_object()
{
    std_Error_objects_Iostream_object = &DAT_142c67040;
}
}   // namespace f4m_142c0be90

// @f4 0x142c0be90
// `dynamic atexit destructor for 'std::_Error_objects<int>::_System_object''
namespace f4m_142c0bea0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_System_object;

void destroy_System_object()
{
    std_Error_objects_System_object = &DAT_142c67040;
}
}   // namespace f4m_142c0bea0

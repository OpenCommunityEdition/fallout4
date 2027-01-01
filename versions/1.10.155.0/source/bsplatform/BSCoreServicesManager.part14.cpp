#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <utility>
#include "MemoryManager.h"
#include <xmemory>
#include <stdint.h>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x1425dc300
// bnet::_impl::FixedString<50,1,1,bnet::_impl::StdAllocator<char> >::FixedString<50,1,1,bnet::_impl::StdAllocator<char> >   fixedstring.h:57
namespace f4m_1425dc310 {
// src: PC_PDB_2019 0x1425dc310

namespace std {
class __declspec(dllimport) _Container_base0
{
public:
    void _Orphan_all();
};
}  // namespace std

// The growing part of the string. Only this has a destructor, so only this is undone when a
// constructor fails.
struct TextBuffer : std::_Container_base0
{
    TextBuffer() : first(0), last(0), end(0) {}
    ~TextBuffer();

    void Clear() { _Orphan_all(); last = first; }

    char* first;
    char* last;
    char* end;
};

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};

template <int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString(const FixedString& other) : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.Clear();
        Append(other.c_str(), other.length());
    }
    size_t capacity() const { return m_data.end - m_data.first; }
    const char* c_str() const { return capacity() ? &m_data.first[0] : m_buffer; }
    uint64_t length() const { return m_length; }
    void Append(const char* text, uint64_t length);

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    char m_buffer[N];       // +0x20
};

template FixedString<50, 1, 1, StdAllocator<char>>::FixedString(const FixedString<50, 1, 1, StdAllocator<char>>&);
}  // namespace _impl
}  // namespace bnet

}   // namespace f4m_1425dc310

// @f4 0x1425dc370
// bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> >::FixedString<64,1,1,bnet::_impl::StdAllocator<char> >   fixedstring.h:57
namespace f4m_1425dc380 {

namespace std {
class __declspec(dllimport) _Container_base0
{
public:
    void _Orphan_all();
};
}  // namespace std

// The growing part of the string. Only this has a destructor, so only this is undone when a
// constructor fails.
struct TextBuffer : std::_Container_base0
{
    TextBuffer() : first(0), last(0), end(0) {}
    ~TextBuffer();

    void Clear() { _Orphan_all(); last = first; }

    char* first;
    char* last;
    char* end;
};

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};

template <int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString(const FixedString& other) : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.Clear();
        Append(other.c_str(), other.length());
    }
    size_t capacity() const { return m_data.end - m_data.first; }
    const char* c_str() const { return capacity() ? &m_data.first[0] : m_buffer; }
    uint64_t length() const { return m_length; }
    void Append(const char* text, uint64_t length);

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    char m_buffer[N];       // +0x20
};

template FixedString<64, 1, 1, StdAllocator<char>>::FixedString(const FixedString<64, 1, 1, StdAllocator<char>>&);
}  // namespace _impl
}  // namespace bnet

}   // namespace f4m_1425dc380

// @f4 0x1425dc3e0
// bnet::_impl::_detail::FixedString<char,50,1,1,bnet::_impl::StdAllocator<char> >::FixedString<char,50,1,1,bnet::_impl::StdAllocator<char> >   fixedstring.h:92
namespace f4m_1425dc3f0 {

namespace std {
class __declspec(dllimport) _Container_base0
{
public:
    void _Orphan_all();
};
}  // namespace std

// The growing part of the string. Only this has a destructor, so only this is undone when a
// constructor fails.
struct TextBuffer : std::_Container_base0
{
    TextBuffer() : first(0), last(0), end(0) {}
    ~TextBuffer();

    void Clear() { _Orphan_all(); last = first; }

    char* first;
    char* last;
    char* end;
};

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};

namespace _detail {
template <class C, int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString(const FixedString& other) : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.Clear();
        Append(other.c_str(), other.length());
    }
    size_t capacity() const { return m_data.end - m_data.first; }
    const char* c_str() const { return capacity() ? &m_data.first[0] : m_buffer; }
    uint64_t length() const { return m_length; }
    void Append(const char* text, uint64_t length);

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    char m_buffer[N];       // +0x20
};

template FixedString<char, 50, 1, 1, StdAllocator<char>>::FixedString(const FixedString<char, 50, 1, 1, StdAllocator<char>>&);
}  // namespace _detail
}  // namespace _impl
}  // namespace bnet

}   // namespace f4m_1425dc3f0

// @f4 0x1425dc450
// bnet::_impl::_detail::FixedString<char,64,1,1,bnet::_impl::StdAllocator<char> >::FixedString<char,64,1,1,bnet::_impl::StdAllocator<char> >   fixedstring.h:92
namespace f4m_1425dc460 {
// src: PC_PDB_2019 0x1425dc460

namespace std {
class __declspec(dllimport) _Container_base0
{
public:
    void _Orphan_all();
};
}  // namespace std

// The growing part of the string. Only this has a destructor, so only this is undone when a
// constructor fails.
struct TextBuffer : std::_Container_base0
{
    TextBuffer() : first(0), last(0), end(0) {}
    ~TextBuffer();

    void Clear() { _Orphan_all(); last = first; }

    char* first;
    char* last;
    char* end;
};

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};

namespace _detail {
template <class C, int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString(const FixedString& other) : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.Clear();
        Append(other.c_str(), other.length());
    }
    size_t capacity() const { return m_data.end - m_data.first; }
    const char* c_str() const { return capacity() ? &m_data.first[0] : m_buffer; }
    uint64_t length() const { return m_length; }
    void Append(const char* text, uint64_t length);

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    char m_buffer[N];       // +0x20
};

template FixedString<char, 64, 1, 1, StdAllocator<char>>::FixedString(const FixedString<char, 64, 1, 1, StdAllocator<char>>&);
}  // namespace _detail
}  // namespace _impl
}  // namespace bnet

}   // namespace f4m_1425dc460

// @f4 0x1425dc7a0
// bnet::Status::ExtServerStatusResult::StatusEntry::StatusEntry
namespace f4m_1425dc7b0 {
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _impl {

template <class T> class StdAllocator {};

template <int N, int A, int B, class Alloc> class FixedString;

namespace _detail {

template <class C, int N, int A, int B, class Alloc>
class FixedString
{
    friend class bnet::_impl::FixedString<N, A, B, Alloc>;

    struct Vec : public std::_Container_base0
    {
        Vec() : _Myfirst(0), _Mylast(0), _Myend(0) {}
        ~Vec();
        void clear() { _Orphan_all(); _Mylast = _Myfirst; }
        size_t capacity() const { return _Myend - _Myfirst; }
        const C& operator[](size_t pos) const { return _Myfirst[pos]; }
        C* _Myfirst;        // 0x00
        C* _Mylast;         // 0x08
        C* _Myend;          // 0x10
    };

    FixedString(const FixedString& that) : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.clear();
        Append(that.c_str(), that.length());
    }
    ~FixedString() throw();
    void Append(const C* ptr, size_t len);
    const C* c_str() const { return m_data.capacity() ? &m_data[0] : m_buffer; }
    size_t length() const { return m_length; }

    Vec m_data;             // 0x00
    uint64_t m_length;      // 0x18
    C m_buffer[N];          // 0x20
};

}

template <int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc>
{
public:
    FixedString(const FixedString& that) : _detail::FixedString<char, N, A, B, Alloc>(that)
    {
    }
    ~FixedString();
};

}

namespace Status {

class ExtServerStatusResult
{
public:
    class StatusEntry
    {
    public:
        StatusEntry(const StatusEntry& __that);

        _impl::FixedString<50, 1, 1, _impl::StdAllocator<char> > m_name;                // 0x00
        uint32_t m_value;                                                              // 0x58
        _impl::FixedString<64, 1, 1, _impl::StdAllocator<char> > m_valueRepresentation; // 0x60
    };
};

// src: PC_PDB_2019 0x1425dc7b0
ExtServerStatusResult::StatusEntry::StatusEntry(const StatusEntry& __that)
    : m_name(__that.m_name), m_value(__that.m_value), m_valueRepresentation(__that.m_valueRepresentation)
{
}

}
}
}   // namespace f4m_1425dc7b0

// @f4 0x1425dc870
// BSPlatform::BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalServerStatusInfo const &)> >::~BSAsyncRequest<std::function<void __cdecl(enum B
namespace f4m_1425dc880 {
// src: placeholder name BSPlatform_BSAsyncRequest_dtor (BSPlatform::BSAsyncRequest<std::function<...> >::~BSAsyncRequest; PC_PDB_2019 0x1425dc880)
// Destructor: reset the stored callback, destroy it as a member, then the base destructor: store the base
// vtable, destroy the name string and release the observer.
void impl_Observer_Release(void *observer);

class BSFixedString {
public:
    ~BSFixedString();
    void *data;
};

namespace bnet {
enum BNetError { BNetErrorNone };
namespace _impl {
class AsyncOperation;
template <class Operation, int Error> class Observable;
template <class Subject> class Observer {
public:
    ~Observer() { impl_Observer_Release(this); }
    char storage[0x28];
};
}
}

struct FunctionImpl {
    virtual void Copy();
    virtual void Move();
    virtual void Call();
    virtual void Type();
    virtual void DeleteThis(bool deallocate);
};

struct FunctionBox {
    char space[0x18];
    FunctionImpl *impl;
    void Reset()
    {
        if (impl) {
            impl->DeleteThis(impl != reinterpret_cast<FunctionImpl *>(this));
            impl = 0;
        }
    }
    ~FunctionBox() { Reset(); }
};

namespace BSPlatform {
class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase() {}
    bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, 0> > observer;
    BSFixedString name;
    void *pad;
};

class BSAsyncRequestDerived : public BSAsyncRequestBase {
public:
    FunctionBox callback;
};
}

void BSPlatform_BSAsyncRequest_dtor(BSPlatform::BSAsyncRequestDerived *self)
{
    self->callback.Reset();
    self->callback.~FunctionBox();
    self->BSPlatform::BSAsyncRequestBase::~BSAsyncRequestBase();
}
}   // namespace f4m_1425dc880

// @f4 0x1425dcbe0
// bnet::Status::ExtServerStatusResult::StatusEntry::~StatusEntry
namespace f4m_1425dcbf0 {
extern "C" void* DAT_142c176f8;
extern "C" void* DAT_1465a34c0;

struct Cls_1425dcbf0 {
    void* unk00;
    void* unk08;
    void* unk10;
    uint8_t unk18[0x48];
    void* unk60;
    void* unk68;
    void* unk70;
};

extern "C" void ExtServerStatusResult_StatusEntry_dtor(Cls_1425dcbf0* self)
{
    if (self->unk60 != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_142c176f8)(&self->unk60);
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self->unk60);
        self->unk60 = nullptr;
        self->unk68 = nullptr;
        self->unk70 = nullptr;
    }
    if (self->unk00 != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_142c176f8)(self);
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self->unk00);
        self->unk00 = nullptr;
        self->unk08 = nullptr;
        self->unk10 = nullptr;
    }
}
}   // namespace f4m_1425dcbf0

// @f4 0x1425dcd80
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalServerStatusInfo const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_   functional:516
namespace f4m_1425dcd90 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apA, void* apB);
};

void std_Func_class_op_call(char* apThis, int aiA, void* apB)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2(&aiA, &apB);
}
}   // namespace f4m_1425dcd90

// @f4 0x1425dcdc0
// BSPlatform::BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalServerStatusInfo const &)> >::`scalar deleting destructor'
namespace f4m_1425dcdd0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPlatform_BSAsyncRequest_dtor(void*, int);

void* BSPlatform_BSAsyncRequest_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSPlatform_BSAsyncRequest_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1425dcdd0

// @f4 0x1425dd060
// std::_Func_base<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalServerStatusInfo const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_1425dd070 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143049658[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_base_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_143049658;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425dd070

// @f4 0x1425dd0b0
// std::_Func_impl<std::_Callable_obj<<lambda_b868380e375d6a4b1a942c4a999c5d04>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,std::_Nil,std::_Nil,std::
namespace f4m_1425dd0c0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14303b8f8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_14303b8f8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425dd0c0

// @f4 0x1425dd100
// std::_Func_impl<std::_Callable_obj<<lambda_d63480f72a49d2082d1e27bc3155bb9a>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalServerStatusInfo
namespace f4m_1425dd110 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143049658[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    *self = DAT_143049658;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425dd110

// @f4 0x1425dd530
// bnet::Status::ExtServerStatusResult::GetStatuses   extserverstatusresult.h:55
namespace f4m_1425dd540 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint8_t unknown010[8];
    uint64_t unknown018;
    uint8_t unknown020;
};

struct Result
{
    uint64_t unknown000;
    uint64_t unknown008;
};

Result* Status_ExtServerStatusResult_GetStatuses(Object* object, Result* result)
{
    uint64_t first = object->unknown000;
    uint64_t third = object->unknown018;
    Result value = { first, third };
    if (first == object->unknown008)
        value.unknown000 = (uint64_t)&object->unknown020;
    *result = value;
    return result;
}
}   // namespace f4m_1425dd540

// @f4 0x1425dd770
// std::_Func_impl<std::_Callable_obj<<lambda_b868380e375d6a4b1a942c4a999c5d04>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,std::_Nil,std::_Nil,std::   functional:239
namespace f4m_1425dd780 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_143049698;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Copy(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Copy(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_143049698;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1425dd780

// @f4 0x1425dd7f0
// std::_Func_impl<std::_Callable_obj<<lambda_d63480f72a49d2082d1e27bc3155bb9a>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalServerStatusInfo   functional:239
namespace f4m_1425dd800 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_1430496d8;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Copy_2(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Copy_2(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_1430496d8;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1425dd800

// @f4 0x1425dd870
// std::_Func_impl<std::_Callable_obj<<lambda_b868380e375d6a4b1a942c4a999c5d04>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,std::_Nil,std::_Nil,std::   functional:239
namespace f4m_1425dd880 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_b868380e...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct Lambdab868380eFuncImpl
{
    virtual Lambdab868380eFuncImpl* _Copy(void* where) = 0;
    virtual Lambdab868380eFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdab868380eFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdab868380eFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425dd880

// @f4 0x1425dd8d0
// std::_Func_impl<std::_Callable_obj<<lambda_d63480f72a49d2082d1e27bc3155bb9a>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalServerStatusInfo   functional:239
namespace f4m_1425dd8e0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_d63480f7...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct Lambdad63480f7FuncImpl
{
    virtual Lambdad63480f7FuncImpl* _Copy(void* where) = 0;
    virtual Lambdad63480f7FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdad63480f7FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdad63480f7FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425dd8e0

// @f4 0x1425dd930
// std::_Func_impl<std::_Callable_obj<<lambda_b868380e375d6a4b1a942c4a999c5d04>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,std::_Nil,std::_Nil,std::   functional:239
namespace f4m_1425dd940 {
struct BSFixedString
{
	void BSStringT_Set(const char* a_text, void* a_unk);

	BSFixedString& operator=(const char* a_text)
	{
		BSStringT_Set(a_text, 0);
		return *this;
	}

	const char* data;  // 00
};

struct NameResult
{
	void std_Func_impl_Do_call(const uint32_t& a_id, void* a_unused, const char* const& a_name);

	uint64_t       unk00;   // 00
	uint32_t*      idOut;   // 08
	BSFixedString* nameOut; // 10
};

void NameResult::std_Func_impl_Do_call(const uint32_t& a_id, void*, const char* const& a_name)
{
	const char* name = a_name;
	uint32_t id = a_id;
	*idOut = id;
	if (id == 0 && name && name[0] != 0)
		*nameOut = name;
}
}   // namespace f4m_1425dd940

// @f4 0x1425dd960
// std::_Func_impl<std::_Callable_obj<<lambda_d63480f72a49d2082d1e27bc3155bb9a>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalServerStatusInfo   functional:239
namespace f4m_1425dd970 {
struct Captures_1425dd970 {
    void* vtable;
    int* result;
    void** value;
};

// Stores the result code; on success (0) also stores the value it is given.
void std_Func_impl_Do_call_2(Captures_1425dd970* captures, const int* code, void* unused, void* const* value)
{
    int result = *code;
    *captures->result = result;
    if (result == 0) {
        *captures->value = *value;
    }
}
}   // namespace f4m_1425dd970

// @f4 0x1425dd980
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalServerStatusInfo const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_   functional:516
namespace f4m_1425dd990 {
class NiRefObject {
public:
    bool std_Func_class_Empty();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::std_Func_class_Empty()
{
    return reference == 0;
}
}   // namespace f4m_1425dd990

// @f4 0x1425dd990
// std::_Callable_base<<lambda_b868380e375d6a4b1a942c4a999c5d04>,0>::_Get   xrefwrap:326
namespace f4m_1425dd9a0 {
void* std_Callable_base_Get(void* value)
{
    return value;
}
}   // namespace f4m_1425dd9a0

// @f4 0x1425dd9a0
// std::_Callable_base<<lambda_b868380e375d6a4b1a942c4a999c5d04>,0>::_Get   xrefwrap:321
namespace f4m_1425dd9b0 {
void* std_Callable_base_Get_2(void* value)
{
    return value;
}
}   // namespace f4m_1425dd9b0

// @f4 0x1425dd9b0
// std::_Callable_base<<lambda_d63480f72a49d2082d1e27bc3155bb9a>,0>::_Get   xrefwrap:326
namespace f4m_1425dd9c0 {
// Returns its argument unchanged.
void* std_Callable_base_Get_3(void* object)
{
    return object;
}
}   // namespace f4m_1425dd9c0

// @f4 0x1425dd9c0
// std::_Callable_base<<lambda_d63480f72a49d2082d1e27bc3155bb9a>,0>::_Get   xrefwrap:321
namespace f4m_1425dd9d0 {
void* std_Callable_base_Get_4(void* value)
{
    return value;
}
}   // namespace f4m_1425dd9d0

// @f4 0x1425dd9d0
// std::_Func_impl<std::_Callable_obj<<lambda_b868380e375d6a4b1a942c4a999c5d04>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,std::_Nil,std::_Nil,std::   functional:239
namespace f4m_1425dd9e0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425dd9e0

// @f4 0x1425dd9e0
// std::_Func_impl<std::_Callable_obj<<lambda_d63480f72a49d2082d1e27bc3155bb9a>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalServerStatusInfo   functional:239
namespace f4m_1425dd9f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425dd9f0

// @f4 0x1425dd9f0
// std::_Func_impl<std::_Callable_obj<<lambda_b868380e375d6a4b1a942c4a999c5d04>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,std::_Nil,std::_Nil,std::   functional:239
namespace f4m_1425dda00 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_143049698;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Move(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Move(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_143049698;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1425dda00

// @f4 0x1425dda70
// std::_Func_impl<std::_Callable_obj<<lambda_d63480f72a49d2082d1e27bc3155bb9a>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalServerStatusInfo   functional:239
namespace f4m_1425dda80 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_1430496d8;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Move_2(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Move_2(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_1430496d8;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1425dda80

// @f4 0x1425ddaf0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalServerStatusInfo const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_   functional:516
namespace f4m_1425ddb00 {
struct Obj_1412d4400;

typedef Obj_1412d4400* (*VFunc_8)(Obj_1412d4400*, Obj_1412d4400*);
typedef void (*VFunc_20)(Obj_1412d4400*, bool);

struct Obj_1412d4400 {
    void** vtable;
    uint64_t unk08;
    uint64_t unk10;
    Obj_1412d4400* unk18;
};

extern "C" void std_Func_class_Resetm(Obj_1412d4400* self, Obj_1412d4400* other)
{
    Obj_1412d4400* src = other->unk18;
    if (src == nullptr) {
        self->unk18 = src;
        return;
    }
    if (src == other) {
        Obj_1412d4400* result = reinterpret_cast<VFunc_8>(src->vtable[1])(src, self);
        self->unk18 = result;
        Obj_1412d4400* p = other->unk18;
        if (p != nullptr) {
            bool flag = (p != other);
            reinterpret_cast<VFunc_20>(p->vtable[4])(p, flag);
            other->unk18 = nullptr;
        }
        return;
    }
    self->unk18 = src;
    other->unk18 = nullptr;
}
}   // namespace f4m_1425ddb00

// @f4 0x1425ddb70
// std::_Func_impl<std::_Callable_obj<<lambda_b868380e375d6a4b1a942c4a999c5d04>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,std::_Nil,std::_Nil,std::   functional:239
namespace f4m_1425ddb80 {
// src: reasoned name

extern unsigned char DAT_1438b56e0[];

void* std_Func_impl_Target_type()
{
    return DAT_1438b56e0;
}
}   // namespace f4m_1425ddb80

// @f4 0x1425ddb80
// std::_Func_impl<std::_Callable_obj<<lambda_d63480f72a49d2082d1e27bc3155bb9a>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalServerStatusInfo   functional:239
namespace f4m_1425ddb90 {
// src: reasoned name

extern unsigned char DAT_1438b5720[];

void* std_Func_impl_Target_type_2()
{
    return DAT_1438b5720;
}
}   // namespace f4m_1425ddb90

// @f4 0x1425ddb90
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_b868380e375d6a4b1a942c4a999c5d04>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,std::_Nil,   xmemory0:590
namespace f4m_1425ddba0 {
extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(n * 32, 0, false);
}
void* std_allocator_allocate(void* self, size_t count) {
    void* ptr = 0;
    if (count) {
        if (count > 0x7ffffffffffffffULL || (ptr = Alloc32(count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace f4m_1425ddba0

// @f4 0x1425ddc00
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_d63480f72a49d2082d1e27bc3155bb9a>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalS   xmemory0:590
namespace f4m_1425ddc10 {
extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(n * 32, 0, false);
}
void* std_allocator_allocate_2(void* self, size_t count) {
    void* ptr = 0;
    if (count) {
        if (count > 0x7ffffffffffffffULL || (ptr = Alloc32(count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace f4m_1425ddc10

// @f4 0x1425ddcd0
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_b868380e375d6a4b1a942c4a999c5d04>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,std::_Nil,   xmemory0:585
namespace f4m_1425ddce0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1425ddce0

// @f4 0x1425ddd10
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_d63480f72a49d2082d1e27bc3155bb9a>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalS   xmemory0:585
namespace f4m_1425ddd20 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1425ddd20

// @f4 0x142984c40
// `bnet::CallbackFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>,bnet::HttpResponseInfo>,BSPlatform::BSCoreServicesManager>,bnet::CallbackBind<bnet
namespace f4m_142b462b0 {
extern void* DAT_1438bbd88;
void* impl_StringUtil_CodePointLength(const char*);

void Create_1_dtor_1()
{
    DAT_1438bbd88 = impl_StringUtil_CodePointLength(":");
}
}   // namespace f4m_142b462b0

// @f4 0x142984db0
// `bnet::_impl::_detail::FixedString<char,50,1,1,bnet::_impl::StdAllocator<char> >::FixedString<char,50,1,1,bnet::_impl::StdAllocator<char> >'::`1'::dtor$0
namespace f4m_142b46420 {
void destroy_Generic_object();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b46420()
{
    return atexit_f(destroy_Generic_object);
}
}   // namespace f4m_142b46420

// @f4 0x142984dc0
// `bnet::_impl::_detail::FixedString<char,64,1,1,bnet::_impl::StdAllocator<char> >::FixedString<char,64,1,1,bnet::_impl::StdAllocator<char> >'::`1'::dtor$0
namespace f4m_142b46430 {
void destroy_Iostream_object();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b46430()
{
    return atexit_f(destroy_Iostream_object);
}
}   // namespace f4m_142b46430

// @f4 0x142984dd0
// `std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalServerStatusInfo const &)>::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform
namespace f4m_142b46440 {
void destroy_System_object();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b46440()
{
    return atexit_f(destroy_System_object);
}
}   // namespace f4m_142b46440

// @f4 0x142984de0
// `bnet::Status::ExtServerStatusResult::StatusEntry::StatusEntry'::`1'::dtor$3
namespace f4m_142b46450 {
extern void* std_num_put_id;

void StatusEntry_1_dtor_3()
{
    std_num_put_id = 0;
}
}   // namespace f4m_142b46450

// @f4 0x142984dec
// `bnet::Status::ExtServerStatusResult::StatusEntry::StatusEntry'::`1'::dtor$0
namespace f4m_142b46460 {
extern void* std_num_put_id_2;

void StatusEntry_1_dtor_0()
{
    std_num_put_id_2 = 0;
}
}   // namespace f4m_142b46460

// @f4 0x142984df8
// `bnet::Status::ExtServerStatusResult::StatusEntry::StatusEntry'::`1'::dtor$5
namespace f4m_142b46470 {
void DAT_142c06800();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b46470()
{
    return atexit_f(DAT_142c06800);
}
}   // namespace f4m_142b46470

// @f4 0x142984e10
// `BSPlatform::BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalServerStatusInfo const &)> >::~BSAsyncRequest<std::function<void __cdecl(enum
namespace f4m_142b46480 {
void DAT_142c06810();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b46480()
{
    return atexit_f(DAT_142c06810);
}
}   // namespace f4m_142b46480

// @f4 0x142984e20
// `bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message,5,1,bnet::_impl::StdAllocator<bnet::CMS::Message> > >,bnet::HttpResponseInfo>::~Callback<bnet::UniquePtr<bnet::_impl::FixedV
namespace f4m_142b46490 {
void DAT_142c06820();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b46490()
{
    return atexit_f(DAT_142c06820);
}
}   // namespace f4m_142b46490

// @f4 0x142984e30
// `bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>,bnet::HttpResponseInfo>::~Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>,bnet::HttpResponseInfo>'::`1'::dtor$0
namespace f4m_142b464a0 {
extern void* std_num_put_id;

void Callback_1_dtor_0()
{
    std_num_put_id = 0;
}
}   // namespace f4m_142b464a0

// @f4 0x142984e40
// `bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message,5,1,bnet::_impl::StdAllocator<bnet::CMS::Message> > >,bnet::HttpResponseInfo>,BSPlatform::BSCoreServicesM
namespace f4m_142b464b0 {
extern __int64 std_num_put_id_2;

void CallbackBind_1_dtor_1()
{
	std_num_put_id_2 = 0;
}
}   // namespace f4m_142b464b0

// @f4 0x142984e50
// `bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>,bnet::HttpResponseInfo>,BSPlatform::BSCoreServicesManager>::~CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::S
namespace f4m_142b464c0 {
void DAT_142c06830();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b464c0()
{
    return atexit_f(DAT_142c06830);
}
}   // namespace f4m_142b464c0

// @f4 0x142984e60
// `bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message,5,1,bnet::_impl::StdAllocator<bnet::CMS::Message> > >,bnet::HttpResponseInfo>::`scalar deleting destructor''::`1'::dtor$0
namespace f4m_142b464d0 {
void DAT_142c06840();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b464d0()
{
    return atexit_f(DAT_142c06840);
}
}   // namespace f4m_142b464d0

// @f4 0x142984e70
// `bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>,bnet::HttpResponseInfo>::`scalar deleting destructor''::`1'::dtor$0
namespace f4m_142b464e0 {
void DAT_142c06850();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b464e0()
{
    return atexit_f(DAT_142c06850);
}
}   // namespace f4m_142b464e0

// @f4 0x142984e80
// `bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message,5,1,bnet::_impl::StdAllocator<bnet::CMS::Message> > >,bnet::HttpResponseInfo>,BSPlatform::BSCoreServicesM
namespace f4m_142b464f0 {
extern void* std_num_put_id;

void scalar_deleting_destructor_1_dtor_1()
{
    std_num_put_id = 0;
}
}   // namespace f4m_142b464f0

// @f4 0x142984e90
// `bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>,bnet::HttpResponseInfo>,BSPlatform::BSCoreServicesManager>::`scalar deleting destructor''::`1'::dtor$1
namespace f4m_142b46500 {
extern void* std_num_put_id_2;

void scalar_deleting_destructor_1_dtor_1_2()
{
    std_num_put_id_2 = 0;
}
}   // namespace f4m_142b46500

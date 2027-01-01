#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <utility>
#include "MemoryManager.h"
#include <xmemory>
#include <stdint.h>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x1425dc170
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message,5,1,bnet::_impl::StdAllocator<bnet::CMS::Message> > >,bnet::HttpResponseInfo>,BSPlatform::BSCoreServicesMa   callbackbind.h:41
namespace f4m_1425dc180 {
extern "C" extern const void* DAT_143049550[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void bnet_Callback_ctor(Obj* self, Obj* other);

Obj* bnet_CallbackBind_ctor(Obj* self, Obj* other) {
    bnet_Callback_ctor(self, other);
    self->vptr = DAT_143049550;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace f4m_1425dc180

// @f4 0x1425dc2b0
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>,bnet::HttpResponseInfo>,BSPlatform::BSCoreServicesManager>::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Sta   callbackbind.h:41
namespace f4m_1425dc2c0 {
extern "C" extern const void* DAT_1430495d8[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void bnet_Callback_ctor_2(Obj* self, Obj* other);

Obj* bnet_CallbackBind_ctor_2(Obj* self, Obj* other) {
    bnet_Callback_ctor_2(self, other);
    self->vptr = DAT_1430495d8;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace f4m_1425dc2c0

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

// @f4 0x1425dc520
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message,5,1,bnet::_impl::StdAllocator<bnet::CMS::Message> > >,bnet::HttpResponseInfo>,BSPlatform::   uniqueptrfactory.h:89
namespace f4m_1425dc530 {
extern "C" {
    extern const char DAT_1430384a0[];
    extern const char DAT_143038478[];
    extern const char DAT_143038420[];
    bool bnet_impl_OnAssertFail(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* bnet_UniquePtr_ctor(Pair* self, void* a, void* b) {
    self->a = a;
    self->b = b;
    if (a && !b && bnet_impl_OnAssertFail(DAT_1430384a0, DAT_143038478, DAT_143038420, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace f4m_1425dc530

// @f4 0x1425dc570
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>,bnet::HttpResponseInfo>,BSPlatform::BSCoreServicesManager> >::UniquePtr<bnet::CallbackBind<bnet::   uniqueptrfactory.h:89
namespace f4m_1425dc580 {
extern "C" {
    extern const char DAT_1430384a0[];
    extern const char DAT_143038478[];
    extern const char DAT_143038420[];
    bool bnet_impl_OnAssertFail(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* bnet_UniquePtr_ctor_2(Pair* self, void* a, void* b) {
    self->a = a;
    self->b = b;
    if (a && !b && bnet_impl_OnAssertFail(DAT_1430384a0, DAT_143038478, DAT_143038420, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace f4m_1425dc580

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

// @f4 0x1425dc8f0
// bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message,5,1,bnet::_impl::StdAllocator<bnet::CMS::Message> > >,bnet::HttpResponseInfo>::~Callback<bnet::UniquePtr<bnet::_impl::FixedVe   callback.h:107
namespace f4m_1425dc900 {
struct CallbackBase_1425dc900 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_1425dc900() {}
};

struct Callback_1425dc900 : public CallbackBase_1425dc900 {
    virtual ~Callback_1425dc900();
};

// src: PC_PDB_2019 0x1425dc900
Callback_1425dc900::~Callback_1425dc900() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_1425dc900

// @f4 0x1425dc940
// bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>,bnet::HttpResponseInfo>::~Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>,bnet::HttpResponseInfo>   callback.h:107
namespace f4m_1425dc950 {
struct CallbackBase_1425dc950 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_1425dc950() {}
};

struct Callback_1425dc950 : public CallbackBase_1425dc950 {
    virtual ~Callback_1425dc950();
};

// src: PC_PDB_2019 0x1425dc950
Callback_1425dc950::~Callback_1425dc950() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_1425dc950

// @f4 0x1425dc990
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message,5,1,bnet::_impl::StdAllocator<bnet::CMS::Message> > >,bnet::HttpResponseInfo>,BSPlatform::BSCoreServicesMa   callbackbind.h:52
namespace f4m_1425dc9a0 {
struct CallbackBase_1425dc9a0 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_1425dc9a0() {}
};

struct Callback_1425dc9a0 : public CallbackBase_1425dc9a0 {
    virtual ~Callback_1425dc9a0();
};

// src: PC_PDB_2019 0x1425dc9a0
Callback_1425dc9a0::~Callback_1425dc9a0() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_1425dc9a0

// @f4 0x1425dc9e0
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>,bnet::HttpResponseInfo>,BSPlatform::BSCoreServicesManager>::~CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::St   callbackbind.h:52
namespace f4m_1425dc9f0 {
struct CallbackBase_1425dc9f0 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_1425dc9f0() {}
};

struct Callback_1425dc9f0 : public CallbackBase_1425dc9f0 {
    virtual ~Callback_1425dc9f0();
};

// src: PC_PDB_2019 0x1425dc9f0
Callback_1425dc9f0::~Callback_1425dc9f0() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_1425dc9f0

// @f4 0x1425dca30
// bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message,5,1,bnet::_impl::StdAllocator<bnet::CMS::Message> > >,bnet::HttpResponseInfo> >::~UniquePtr<bnet::Callback<bn   uniqueptr.h:53
namespace f4m_1425dca40 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425dca40

// @f4 0x1425dca70
// bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>,bnet::HttpResponseInfo> >::~UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>,bnet::Http   uniqueptr.h:53
namespace f4m_1425dca80 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_2(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425dca80

// @f4 0x1425dcab0
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message,5,1,bnet::_impl::StdAllocator<bnet::CMS::Message> > >,bnet::HttpResponseInfo>,BSPlatform::   uniqueptr.h:53
namespace f4m_1425dcac0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_3(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425dcac0

// @f4 0x1425dcaf0
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>,bnet::HttpResponseInfo>,BSPlatform::BSCoreServicesManager> >::~UniquePtr<bnet::CallbackBind<bnet:   uniqueptr.h:53
namespace f4m_1425dcb00 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_4(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425dcb00

// @f4 0x1425dcb30
// bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message,5,1,bnet::_impl::StdAllocator<bnet::CMS::Message> > >::~UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message,5,1,bnet::_impl::StdAllocator<   uniqueptr.h:53
namespace f4m_1425dcb40 {
// Releases the held handle through its release callback, when one is set, and clears the handle.

struct CallbackHandle
{
	void bnet_UniquePtr_dtor_5();

	void* handle;                     // 00
	void (*release)(void* a_handle);  // 08
};

void CallbackHandle::bnet_UniquePtr_dtor_5()
{
	if (release)
		release(handle);
	handle = 0;
}
}   // namespace f4m_1425dcb40

// @f4 0x1425dcb70
// bnet::UniquePtr<bnet::Status::ExtServerStatusResult>::~UniquePtr<bnet::Status::ExtServerStatusResult>   uniqueptr.h:53
namespace f4m_1425dcb80 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_6(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425dcb80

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

// @f4 0x1425dcc50
// bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message,5,1,bnet::_impl::StdAllocator<bnet::CMS::Message> > >::operator=   uniqueptr.h:212
namespace f4m_1425dcc60 {
struct CallbackOwnedPointer1425dcc60 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer1425dcc60* MoveCallbackOwnedPointer_1425dcc60(CallbackOwnedPointer1425dcc60* destination, CallbackOwnedPointer1425dcc60* source)
{
    const CallbackOwnedPointer1425dcc60::Release sourceRelease = source->release;
    const CallbackOwnedPointer1425dcc60::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer1425dcc60::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_1425dcc60

// @f4 0x1425dccc0
// bnet::UniquePtr<bnet::Status::ExtServerStatusResult>::operator=   uniqueptr.h:212
namespace f4m_1425dccd0 {
struct CallbackOwnedPointer1425dccd0 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer1425dccd0* MoveCallbackOwnedPointer_1425dccd0(CallbackOwnedPointer1425dccd0* destination, CallbackOwnedPointer1425dccd0* source)
{
    const CallbackOwnedPointer1425dccd0::Release sourceRelease = source->release;
    const CallbackOwnedPointer1425dccd0::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer1425dccd0::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_1425dccd0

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

// @f4 0x1425dce20
// bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message,5,1,bnet::_impl::StdAllocator<bnet::CMS::Message> > >,bnet::HttpResponseInfo>::`scalar deleting destructor'
namespace f4m_1425dce30 {
extern "C" {
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void MemoryManager_UpdateInitState(void* mgr, int* state);
    void MemoryManager_Deallocate(void* mgr, void* p, int zero);
}

struct CallbackBase_1425dce30 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_1425dce30() {}
};

struct Callback_1425dce30 : public CallbackBase_1425dce30 {
    virtual ~Callback_1425dce30() {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425dce30
void* scalar_dtor_1425dce30(Callback_1425dce30* p, unsigned int flags) {
    p->Callback_1425dce30::~Callback_1425dce30();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_1425dce30

// @f4 0x1425dceb0
// bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>,bnet::HttpResponseInfo>::`scalar deleting destructor'
namespace f4m_1425dcec0 {
extern "C" {
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void MemoryManager_UpdateInitState(void* mgr, int* state);
    void MemoryManager_Deallocate(void* mgr, void* p, int zero);
}

struct CallbackBase_1425dcec0 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_1425dcec0() {}
};

struct Callback_1425dcec0 : public CallbackBase_1425dcec0 {
    virtual ~Callback_1425dcec0() {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425dcec0
void* scalar_dtor_1425dcec0(Callback_1425dcec0* p, unsigned int flags) {
    p->Callback_1425dcec0::~Callback_1425dcec0();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_1425dcec0

// @f4 0x1425dcf40
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message,5,1,bnet::_impl::StdAllocator<bnet::CMS::Message> > >,bnet::HttpResponseInfo>,BSPlatform::BSCoreServicesMa
namespace f4m_1425dcf50 {
extern "C" {
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void MemoryManager_UpdateInitState(void* mgr, int* state);
    void MemoryManager_Deallocate(void* mgr, void* p, int zero);
}

struct CallbackBase_1425dcf50 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_1425dcf50() {}
};

struct Callback_1425dcf50 : public CallbackBase_1425dcf50 {
    virtual ~Callback_1425dcf50() {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425dcf50
void* scalar_dtor_1425dcf50(Callback_1425dcf50* p, unsigned int flags) {
    p->Callback_1425dcf50::~Callback_1425dcf50();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_1425dcf50

// @f4 0x1425dcfd0
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>,bnet::HttpResponseInfo>,BSPlatform::BSCoreServicesManager>::`scalar deleting destructor'
namespace f4m_1425dcfe0 {
// bnet::CallbackBind binds a response callback to a listener object. This file holds the scalar
// deleting destructor the compiler writes for that class: it destroys the callback base and, when
// the delete flag is set, hands the storage back to the game's memory manager.

namespace bnet {

namespace Status {
class ExtServerStatusResult;
}

class HttpResponseInfo;

template <class T>
class UniquePtr {
public:
    T* m_pObject;
};

// The root of the callback hierarchy: the last destructor to run, so the vtable the object keeps.
class BaseCallback {
public:
    virtual ~BaseCallback() { }

    void* m_pOwner;   // +0x08
    void* m_pLink;    // +0x10
};

// A response callback: while it lives it owns a cleanup function (and the context it is called
// with), which the destructor releases once the request is over.
template <class T, class R>
class Callback : public BaseCallback {
public:
    typedef void (*CleanupFunction)(void*);

    virtual ~Callback() {
        if (m_pCleanup)
            m_pCleanup(m_pContext);
        m_pContext = 0;
    }

    void* m_pContext;             // +0x18
    CleanupFunction m_pCleanup;   // +0x20
};

}

namespace BSPlatform {
class BSCoreServicesManager;
}

namespace bnet {

// The callback above, bound to the manager object that receives the result.
template <class CallbackT, class ListenerT>
class CallbackBind : public CallbackT {
};

typedef CallbackBind<Callback<UniquePtr<Status::ExtServerStatusResult>, HttpResponseInfo>, BSPlatform::BSCoreServicesManager>
    ExtServerStatusCallbackBind;

}

// The game's memory manager and the operator delete that returns memory to it. The manager's
// init-state helper is protected: it is the allocation entry points, declared friends, that call it.
class MemoryManager {
public:
    void Deallocate(void* p, bool aligned);

    friend void* operator new(size_t size);
    friend void operator delete(void* p);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline void operator delete(void* p) {
    if (DAT_1438cce00 != 2)
        MemoryManager::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(p, false);
}

// src: PC_PDB_2019 0x1425dcfe0
// Destroys the bound callback, then returns the object to the memory manager when the caller asked
// for the storage to be freed (flag bit 0); the object's address is always returned.
void* bnet_CallbackBind_scalar_deleting_destructor(bnet::ExtServerStatusCallbackBind* self, unsigned int flags)
{
    self->bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>::~Callback();
    if (flags & 1)
        operator delete(self);
    return self;
}
}   // namespace f4m_1425dcfe0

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

// @f4 0x1425dd150
// bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message,5,1,bnet::_impl::StdAllocator<bnet::CMS::Message> > >,bnet::HttpResponseInfo>::BaseClone   callback.h:112
namespace f4m_1425dd160 {
// src: PC_PDB_2019 0x1425dd160

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback_1425dd160 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_1425dd160> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_1425dd160::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_1425dd160

// @f4 0x1425dd1c0
// bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>,bnet::HttpResponseInfo>::BaseClone   callback.h:112
namespace f4m_1425dd1d0 {
// src: PC_PDB_2019 0x1425dd1d0

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback_1425dd1d0 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_1425dd1d0> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_1425dd1d0::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_1425dd1d0

// @f4 0x1425dd230
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message,5,1,bnet::_impl::StdAllocator<bnet::CMS::Message> > >,bnet::HttpResponseInfo>,BSPlatform::BSCoreServicesMa   callbackbind.h:59
namespace f4m_1425dd240 {
extern "C" {
    extern const char DAT_143038710[];
    extern const char DAT_143038768[];
    extern const char DAT_143038780[];
    bool bnet_impl_OnAssertFail(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove_1425dd240 {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove_1425dd240() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove_1425dd240() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind_1425dd240 {
    void* vftable;
    long long m_id;
    unsigned char m_called;
    char unk11[7];
    void* m_ctx;
    void (*m_fn)(void*);
    void* m_arg28;
    char m_arg30[0x428];
    void* m_target;
    void (*m_invoke)(void* target, long long id, void* cb, void* arg28, void* arg30);

    void Call();
};

// src: PC_PDB_2019 0x1425dd240
void CallbackBind_1425dd240::Call() {
    bool valid = (m_id != -1);
    if (!valid && bnet_impl_OnAssertFail(DAT_143038780, DAT_143038768, DAT_143038710, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove_1425dd240 tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace f4m_1425dd240

// @f4 0x1425dd2f0
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>,bnet::HttpResponseInfo>,BSPlatform::BSCoreServicesManager>::Call   callbackbind.h:59
namespace f4m_1425dd300 {
extern "C" {
    extern const char DAT_143038710[];
    extern const char DAT_143038768[];
    extern const char DAT_143038780[];
    bool bnet_impl_OnAssertFail(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove_1425dd300 {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove_1425dd300() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove_1425dd300() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind_1425dd300 {
    void* vftable;
    long long m_id;
    unsigned char m_called;
    char unk11[7];
    void* m_ctx;
    void (*m_fn)(void*);
    void* m_arg28;
    char m_arg30[0x428];
    void* m_target;
    void (*m_invoke)(void* target, long long id, void* cb, void* arg28, void* arg30);

    void Call();
};

// src: PC_PDB_2019 0x1425dd300
void CallbackBind_1425dd300::Call() {
    bool valid = (m_id != -1);
    if (!valid && bnet_impl_OnAssertFail(DAT_143038780, DAT_143038768, DAT_143038710, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove_1425dd300 tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace f4m_1425dd300

// @f4 0x1425dd3b0
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message,5,1,bnet::_impl::StdAllocator<bnet::CMS::Message> > >,bnet::HttpResponseInfo>,BSPlatform::BSCoreServicesMa   callbackbind.h:68
namespace f4m_1425dd3c0 {
class CallbackBind_1425dd3c0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor
{
public:
    ~bnet_UniquePtr_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1425dd3c0Ptr
{
public:
    ~CallbackBind_1425dd3c0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1425dd3c0* m_ptr;
    void (*m_deleter)(CallbackBind_1425dd3c0*);
};

CallbackBind_1425dd3c0Ptr bnet_CallbackFactory_Create(const CallbackBind_1425dd3c0& source);
bnet_UniquePtr_dtor impl_UniquePtrFactory_StaticCast(CallbackBind_1425dd3c0Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1425dd3c0.
class CallbackBind_1425dd3c0
{
public:
    virtual bnet_UniquePtr_dtor Clone() const;
};

// src: PC_PDB_2019 0x1425dd3c0
bnet_UniquePtr_dtor CallbackBind_1425dd3c0::Clone() const
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create(*this));
}
}   // namespace f4m_1425dd3c0

// @f4 0x1425dd410
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>,bnet::HttpResponseInfo>,BSPlatform::BSCoreServicesManager>::Clone   callbackbind.h:68
namespace f4m_1425dd420 {
class CallbackBind_1425dd420;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_2
{
public:
    ~bnet_UniquePtr_dtor_2();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1425dd420Ptr
{
public:
    ~CallbackBind_1425dd420Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1425dd420* m_ptr;
    void (*m_deleter)(CallbackBind_1425dd420*);
};

CallbackBind_1425dd420Ptr bnet_CallbackFactory_Create_2(const CallbackBind_1425dd420& source);
bnet_UniquePtr_dtor_2 impl_UniquePtrFactory_StaticCast_2(CallbackBind_1425dd420Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1425dd420.
class CallbackBind_1425dd420
{
public:
    virtual bnet_UniquePtr_dtor_2 Clone() const;
};

// src: PC_PDB_2019 0x1425dd420
bnet_UniquePtr_dtor_2 CallbackBind_1425dd420::Clone() const
{
    return impl_UniquePtrFactory_StaticCast_2(bnet_CallbackFactory_Create_2(*this));
}
}   // namespace f4m_1425dd420

// @f4 0x1425dd490
// bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message,5,1,bnet::_impl::StdAllocator<bnet::CMS::Message> > >,bnet::HttpResponseInfo>::GetError   callback.h:136
namespace f4m_1425dd4a0 {
// The block whose pointer field at offset 0x28 this accessor reads.
struct OwnedBlockP {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

// Returns the pointer stored at offset 0x28 of the block.
void* bnet_Callback_GetError(OwnedBlockP* self)
{
    return self->unk28;
}
}   // namespace f4m_1425dd4a0

// @f4 0x1425dd4a0
// bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>,bnet::HttpResponseInfo>::GetError   callback.h:136
namespace f4m_1425dd4b0 {
struct ObjectWithPointer28 {
  void *unk00;
  void *unk08;
  void *unk10;
  void *unk18;
  void *unk20;
  void *pointer28;
};

void *bnet_Callback_GetError_2(ObjectWithPointer28 *object) { return object->pointer28; }
}   // namespace f4m_1425dd4b0

// @f4 0x1425dd4b0
// bnet::Status::ExtServerStatusResult::StatusEntry::GetName   extserverstatusresult.h:32
namespace f4m_1425dd4c0 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* ExtServerStatusResult_StatusEntry_GetName(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace f4m_1425dd4c0

// @f4 0x1425dd4c0
// bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message,5,1,bnet::_impl::StdAllocator<bnet::CMS::Message> > >,bnet::HttpResponseInfo>::GetOperationId   callback.h:187
namespace f4m_1425dd4d0 {
// Answers the block's secondary link.
void* bnet_Callback_GetOperationId(void** block)
{
    return block[1];
}
}   // namespace f4m_1425dd4d0

// @f4 0x1425dd4d0
// bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>,bnet::HttpResponseInfo>::GetOperationId   callback.h:187
namespace f4m_1425dd4e0 {
// Answers the block's secondary link.
void* bnet_Callback_GetOperationId_2(void** block)
{
    return block[1];
}
}   // namespace f4m_1425dd4e0

// @f4 0x1425dd4e0
// bnet::_impl::FixedVector<bnet::CMS::Message,5,1,bnet::_impl::StdAllocator<bnet::CMS::Message> >::GetRefDynamicBuffer   fixedvector.h:620
namespace f4m_1425dd4f0 {
void* impl_FixedVector_GetRefDynamicBuffer(void* value)
{
    return value;
}
}   // namespace f4m_1425dd4f0

// @f4 0x1425dd4f0
// bnet::_impl::FixedVector<bnet::CMS::Message,5,1,bnet::_impl::StdAllocator<bnet::CMS::Message> >::GetRefDynamicBuffer   fixedvector.h:621
namespace f4m_1425dd500 {
void* impl_FixedVector_GetRefDynamicBuffer_2(void* value)
{
    return value;
}
}   // namespace f4m_1425dd500

// @f4 0x1425dd500
// bnet::_impl::FixedVector<bnet::Status::ExtServerStatusResult::StatusEntry,4,1,bnet::_impl::StdAllocator<bnet::Status::ExtServerStatusResult::StatusEntry> >::GetRefDynamicBuffer   fixedvector.h:621
namespace f4m_1425dd510 {
// Returns its argument unchanged.
void* impl_FixedVector_GetRefDynamicBuffer_3(void* object)
{
    return object;
}
}   // namespace f4m_1425dd510

// @f4 0x1425dd510
// bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message,5,1,bnet::_impl::StdAllocator<bnet::CMS::Message> > >,bnet::HttpResponseInfo>::GetStatus   callback.h:182
namespace f4m_1425dd520 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* bnet_Callback_GetStatus(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_1425dd520

// @f4 0x1425dd520
// bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>,bnet::HttpResponseInfo>::GetStatus   callback.h:182
namespace f4m_1425dd530 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* bnet_Callback_GetStatus_2(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_1425dd530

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

// @f4 0x1425dd550
// bnet::Status::ExtServerStatusResult::StatusEntry::GetValue   extserverstatusresult.h:36
namespace f4m_1425dd560 {
struct Record_1425dd560
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
};
int ExtServerStatusResult_StatusEntry_GetValue(const Record_1425dd560* record)
{
    return record->unk58;
}
}   // namespace f4m_1425dd560

// @f4 0x1425dd560
// bnet::_impl::_detail::FixedString<char,500,1,1,bnet::_impl::StdAllocator<char> >::IsUsingDynamicBuffer   fixedstring.h:451
namespace f4m_1425dd570 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool detail_FixedString_IsUsingDynamicBuffer() const;
};

// True once the cursor has moved from where it started.
bool Cursor::detail_FixedString_IsUsingDynamicBuffer() const
{
    return current - start != 0;
}
}   // namespace f4m_1425dd570

// @f4 0x1425dd570
// bnet::_impl::FixedVector<bnet::CMS::Message,5,1,bnet::_impl::StdAllocator<bnet::CMS::Message> >::IsUsingDynamicBuffer   fixedvector.h:651
namespace f4m_1425dd580 {
class TESForm {
public:
    bool impl_FixedVector_IsUsingDynamicBuffer();

    void* vtable;
    void* unk08;
};

bool TESForm::impl_FixedVector_IsUsingDynamicBuffer()
{
    return vtable != unk08;
}
}   // namespace f4m_1425dd580

// @f4 0x1425dd580
// bnet::_impl::FixedVector<bnet::Status::ExtServerStatusResult::StatusEntry,4,1,bnet::_impl::StdAllocator<bnet::Status::ExtServerStatusResult::StatusEntry> >::IsUsingDynamicBuffer   fixedvector.h:651
namespace f4m_1425dd590 {
class TESForm {
public:
    bool impl_FixedVector_IsUsingDynamicBuffer_2();

    void* vtable;
    void* unk08;
};

bool TESForm::impl_FixedVector_IsUsingDynamicBuffer_2()
{
    return vtable != unk08;
}
}   // namespace f4m_1425dd590

// @f4 0x1425dd590
// bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message,5,1,bnet::_impl::StdAllocator<bnet::CMS::Message> > >,bnet::HttpResponseInfo>::MakePtr   callback.h:114
namespace f4m_1425dd5a0 {
// bnet_Callback_MakePtr: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_1425dd5a0 {
    Result_1425dd5a0();
    Result_1425dd5a0(const Result_1425dd5a0& a_other);

    uint64_t unk00;  // 00
};

class Object_1425dd5a0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_1425dd5a0 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_1425dd5a0 bnet_Callback_MakePtr(void* a_arg1, void* a_arg2);
};

Result_1425dd5a0 Object_1425dd5a0::bnet_Callback_MakePtr(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_1425dd5a0

// @f4 0x1425dd5b0
// bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>,bnet::HttpResponseInfo>::MakePtr   callback.h:114
namespace f4m_1425dd5c0 {
// bnet_Callback_MakePtr_2: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_1425dd5c0 {
    Result_1425dd5c0();
    Result_1425dd5c0(const Result_1425dd5c0& a_other);

    uint64_t unk00;  // 00
};

class Object_1425dd5c0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_1425dd5c0 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_1425dd5c0 bnet_Callback_MakePtr_2(void* a_arg1, void* a_arg2);
};

Result_1425dd5c0 Object_1425dd5c0::bnet_Callback_MakePtr_2(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_1425dd5c0

// @f4 0x1425dd5d0
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message,5,1,bnet::_impl::StdAllocator<bnet::CMS::Message> > >,bnet::HttpResponseInfo>,BSPlatform::BSCoreServicesMa   callbackbind.h:76
namespace f4m_1425dd5e0 {
class CallbackBind_1425dd5e0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor
{
public:
    ~bnet_UniquePtr_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1425dd5e0Ptr
{
public:
    ~CallbackBind_1425dd5e0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1425dd5e0* m_ptr;
    void (*m_deleter)(CallbackBind_1425dd5e0*);
};

CallbackBind_1425dd5e0Ptr bnet_CallbackFactory_Create_3(CallbackBind_1425dd5e0& source);
bnet_UniquePtr_dtor impl_UniquePtrFactory_StaticCast(CallbackBind_1425dd5e0Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1425dd5e0.
class CallbackBind_1425dd5e0
{
public:
    virtual bnet_UniquePtr_dtor MakePtr();
};

// src: PC_PDB_2019 0x1425dd5e0
bnet_UniquePtr_dtor CallbackBind_1425dd5e0::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create_3(*this));
}
}   // namespace f4m_1425dd5e0

// @f4 0x1425dd630
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>,bnet::HttpResponseInfo>,BSPlatform::BSCoreServicesManager>::MakePtr   callbackbind.h:76
namespace f4m_1425dd640 {
class CallbackBind_1425dd640;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_2
{
public:
    ~bnet_UniquePtr_dtor_2();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1425dd640Ptr
{
public:
    ~CallbackBind_1425dd640Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1425dd640* m_ptr;
    void (*m_deleter)(CallbackBind_1425dd640*);
};

CallbackBind_1425dd640Ptr bnet_CallbackFactory_Create_4(CallbackBind_1425dd640& source);
bnet_UniquePtr_dtor_2 impl_UniquePtrFactory_StaticCast_2(CallbackBind_1425dd640Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1425dd640.
class CallbackBind_1425dd640
{
public:
    virtual bnet_UniquePtr_dtor_2 MakePtr();
};

// src: PC_PDB_2019 0x1425dd640
bnet_UniquePtr_dtor_2 CallbackBind_1425dd640::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast_2(bnet_CallbackFactory_Create_4(*this));
}
}   // namespace f4m_1425dd640

// @f4 0x1425dd690
// bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message,5,1,bnet::_impl::StdAllocator<bnet::CMS::Message> > >,bnet::HttpResponseInfo>::MoveData   callback.h:121
namespace f4m_1425dd6a0 {
// src: PC_PDB_2019 0x1425dd6a0
// A Bethesda.net callback object's data accessor: when no data has been set it first clears the owning pointer
// (pointer and custom deleter moved into a local, released through the deleter, destructor runs it once more on
// null), then returns a reference to the owned pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x10];
	bool dataSet;
	char pad2[7];
	DeleterPtrStub owned;
};

DeleterPtrStub *bnet_Callback_MoveData(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace f4m_1425dd6a0

// @f4 0x1425dd6f0
// bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>,bnet::HttpResponseInfo>::MoveData   callback.h:121
namespace f4m_1425dd700 {
namespace bnet {
class HttpResponseInfo {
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
};
template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);
    UniquePtr() : m_ptr(0), m_deleter(0) {}
    __forceinline void Take(UniquePtr& o)
    {
        auto takenDeleter = o.m_deleter;
        o.m_deleter = 0;
        m_deleter = takenDeleter;
        auto takenPtr = o.m_ptr;
        o.m_ptr = 0;
        m_ptr = takenPtr;
    }
    ~UniquePtr() {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = 0;
    }
    T* m_ptr;          // 00
    Deleter m_deleter; // 08
};
class BaseCallback {
public:
    virtual ~BaseCallback() {}
    uint64_t m_operationId;   // 08
};
template <class T, class S>
class Callback : public BaseCallback {
public:
    virtual ~Callback() {}
    T&& MoveData();
    bool m_dataSet;     // 10
    T m_data;           // 18
    uint64_t m_error;   // 28
    S m_status;         // 30
};
}

namespace bnet { namespace Status { class ExtServerStatusResult; } }

typedef bnet::UniquePtr<bnet::Status::ExtServerStatusResult> StatusPtr;

// src: PC_PDB_2019 0x1425dd700
template <>
StatusPtr&& bnet::Callback<StatusPtr, bnet::HttpResponseInfo>::MoveData() {
    if (!m_dataSet) {
        StatusPtr kTemp;
        kTemp.Take(m_data);
        if (kTemp.m_deleter)
            kTemp.m_deleter(kTemp.m_ptr);
        kTemp.m_ptr = 0;
    }
    return std::move(m_data);
}
}   // namespace f4m_1425dd700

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

// @f4 0x1425dddb0
// bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message,5,1,bnet::_impl::StdAllocator<bnet::CMS::Message> > >,bnet::HttpResponseInfo> >::reset   uniqueptr.h:196
namespace f4m_1425dddc0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425dddc0

// @f4 0x1425dddf0
// bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>,bnet::HttpResponseInfo> >::reset   uniqueptr.h:196
namespace f4m_1425dde00 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_2(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425dde00

// @f4 0x1425dde30
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message,5,1,bnet::_impl::StdAllocator<bnet::CMS::Message> > >,bnet::HttpResponseInfo>,BSPlatform::   uniqueptr.h:196
namespace f4m_1425dde40 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_3(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425dde40

// @f4 0x1425dde70
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>,bnet::HttpResponseInfo>,BSPlatform::BSCoreServicesManager> >::reset   uniqueptr.h:196
namespace f4m_1425dde80 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_4(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425dde80

// @f4 0x1425ddeb0
// bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message,5,1,bnet::_impl::StdAllocator<bnet::CMS::Message> > >::reset   uniqueptr.h:196
namespace f4m_1425ddec0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_5(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425ddec0

// @f4 0x1425ddef0
// bnet::UniquePtr<bnet::Status::ExtServerStatusResult>::reset   uniqueptr.h:196
namespace f4m_1425ddf00 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_6(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425ddf00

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

// @f4 0x142b42f80
// `dynamic initializer for 'DEG_10''   bscoremath.h:46
namespace f4m_142b42f90 {
extern float DEG_1_f;
extern float DAT_142c52e94;
extern float DEG_10_f;

void init_DEG_10()
{
	DEG_10_f = DAT_142c52e94 * DEG_1_f;
}
}   // namespace f4m_142b42f90

// @f4 0x142b42fa0
// `dynamic initializer for 'DEG_120''   bscoremath.h:53
namespace f4m_142b42fb0 {
extern float DEG_1_f;
extern float DAT_142c5617c;
extern float DEG_120_f;

void init_DEG_120()
{
	DEG_120_f = DAT_142c5617c * DEG_1_f;
}
}   // namespace f4m_142b42fb0

// @f4 0x142b42fc0
// `dynamic initializer for 'DEG_135''   bscoremath.h:54
namespace f4m_142b42fd0 {
extern float DEG_1_f;
extern float DAT_142d39f80;
extern float DEG_135_f;

void init_DEG_135()
{
	DEG_135_f = DAT_142d39f80 * DEG_1_f;
}
}   // namespace f4m_142b42fd0

// @f4 0x142b42fe0
// `dynamic initializer for 'DEG_150''   bscoremath.h:55
namespace f4m_142b42ff0 {
extern float DEG_1_f;
extern float DAT_142d2bb88;
extern float DEG_150_f;

void init_DEG_150()
{
	DEG_150_f = DAT_142d2bb88 * DEG_1_f;
}
}   // namespace f4m_142b42ff0

// @f4 0x142b43000
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b43010 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142b43010

// @f4 0x142b43020
// `dynamic initializer for 'DEG_180''   bscoremath.h:56
namespace f4m_142b43030 {
extern float DEG_1_f;
extern float DAT_142c54434;
extern float DEG_180_f;

void init_DEG_180()
{
	DEG_180_f = DAT_142c54434 * DEG_1_f;
}
}   // namespace f4m_142b43030

// @f4 0x142b43040
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b43050 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b43050

// @f4 0x142b43060
// `dynamic initializer for 'DEG_270''   bscoremath.h:57
namespace f4m_142b43070 {
extern float DEG_1_f;
extern float DAT_142c97380;
extern float DEG_270_f;

void init_DEG_270()
{
	DEG_270_f = DAT_142c97380 * DEG_1_f;
}
}   // namespace f4m_142b43070

// @f4 0x142b43080
// `dynamic initializer for 'DEG_30''   bscoremath.h:48
namespace f4m_142b43090 {
extern float DEG_1_f;
extern float DAT_142c6756c;
extern float DEG_30_f;

void init_DEG_30()
{
	DEG_30_f = DAT_142c6756c * DEG_1_f;
}
}   // namespace f4m_142b43090

// @f4 0x142b430a0
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142b430b0 {
extern float DEG_1_f;
extern float DAT_142c66a6c;
extern float DEG_360_f;

void init_DEG_360()
{
	DEG_360_f = DAT_142c66a6c * DEG_1_f;
}
}   // namespace f4m_142b430b0

// @f4 0x142b430c0
// `dynamic initializer for 'DEG_45''   bscoremath.h:49
namespace f4m_142b430d0 {
extern float DEG_1_f;
extern float DAT_142c9737c;
extern float DEG_45_f;

void init_DEG_45()
{
	DEG_45_f = DAT_142c9737c * DEG_1_f;
}
}   // namespace f4m_142b430d0

// @f4 0x142b430e0
// `dynamic initializer for 'DEG_5''   bscoremath.h:45
namespace f4m_142b430f0 {
extern float DEG_1_f;
extern float DAT_142c4b1b8;
extern float DEG_5_f;

void init_DEG_5()
{
	DEG_5_f = DAT_142c4b1b8 * DEG_1_f;
}
}   // namespace f4m_142b430f0

// @f4 0x142b43100
// `dynamic initializer for 'DEG_60''   bscoremath.h:50
namespace f4m_142b43110 {
extern float DEG_1_f;
extern float DAT_142c4b1c0;
extern float DEG_60_f;

void init_DEG_60()
{
	DEG_60_f = DAT_142c4b1c0 * DEG_1_f;
}
}   // namespace f4m_142b43110

// @f4 0x142b43120
// `dynamic initializer for 'DEG_75''   bscoremath.h:51
namespace f4m_142b43130 {
extern float DEG_1_f;
extern float DAT_142d2bb84;
extern float DEG_75_f;

void init_DEG_75()
{
	DEG_75_f = DAT_142d2bb84 * DEG_1_f;
}
}   // namespace f4m_142b43130

// @f4 0x142b43140
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142b43150 {
extern float DEG_1_f;
extern float DAT_142c4cd98;
extern float DEG_90_f;

void init_DEG_90()
{
	DEG_90_f = DAT_142c4cd98 * DEG_1_f;
}
}   // namespace f4m_142b43150

#include "f4_common.h"
#include <cstdint>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>


// 1.10.163: 0x1426bf740
namespace f4m_1426bf740 {
extern "C" {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];
void FUN_142577820(int32_t level, const char* file, const char* msg);
void FUN_14259b0e0(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
        FUN_142577820(4, DAT_1430383c0, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 1799;
    }

    void FUN_1426bf740(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[1800];
};

void FixedString::FUN_1426bf740(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                FUN_14259b0e0(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(DAT_14303b180);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace f4m_1426bf740

// 1.10.163: 0x1426bfc80
namespace f4m_1426bfc80 {
// Does nothing (an empty override or callback).
void FUN_1426bfc80()
{
}
}   // namespace f4m_1426bfc80

// 1.10.163: 0x1426bfc90
namespace f4m_1426bfc90 {
// Stand-in for the object whose byte at +0x50 is set.
struct FlagTarget {
    void* unk00;    // +0x00
    void* unk08;    // +0x08
    void* unk10;    // +0x10
    void* unk18;    // +0x18
    void* unk20;    // +0x20
    void* unk28;    // +0x28
    void* unk30;    // +0x30
    void* unk38;    // +0x38
    void* unk40;    // +0x40
    void* unk48;    // +0x48
    uint8_t flag50; // +0x50
};

void FUN_1426bfc90(FlagTarget* self)
{
    self->flag50 = 1;
}
}   // namespace f4m_1426bfc90

// 1.10.163: 0x1426bfca0
namespace f4m_1426bfca0 {
class CallbackBind_1426bfca0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1426bed50
{
public:
    ~FUN_1426bed50();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1426bfca0Ptr
{
public:
    ~CallbackBind_1426bfca0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1426bfca0* m_ptr;
    void (*m_deleter)(CallbackBind_1426bfca0*);
};

CallbackBind_1426bfca0Ptr FUN_1426bca20(const CallbackBind_1426bfca0& source);
FUN_1426bed50 FUN_1426bdc00(CallbackBind_1426bfca0Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1426bfca0.
class CallbackBind_1426bfca0
{
public:
    virtual FUN_1426bed50 Clone() const;
};

// src: PDB 1.10.155 0x1426bfca0
FUN_1426bed50 CallbackBind_1426bfca0::Clone() const
{
    return FUN_1426bdc00(FUN_1426bca20(*this));
}
}   // namespace f4m_1426bfca0

// 1.10.163: 0x1426bfd00
namespace f4m_1426bfd00 {
class CallbackBind_1426bfd00;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425bdce0
{
public:
    ~FUN_1425bdce0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1426bfd00Ptr
{
public:
    ~CallbackBind_1426bfd00Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1426bfd00* m_ptr;
    void (*m_deleter)(CallbackBind_1426bfd00*);
};

CallbackBind_1426bfd00Ptr FUN_1426bcb30(const CallbackBind_1426bfd00& source);
FUN_1425bdce0 FUN_1426bdc60(CallbackBind_1426bfd00Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1426bfd00.
class CallbackBind_1426bfd00
{
public:
    virtual FUN_1425bdce0 Clone() const;
};

// src: PDB 1.10.155 0x1426bfd00
FUN_1425bdce0 CallbackBind_1426bfd00::Clone() const
{
    return FUN_1426bdc60(FUN_1426bcb30(*this));
}
}   // namespace f4m_1426bfd00

// 1.10.163: 0x1426bfd60
namespace f4m_1426bfd60 {
class CallbackBind_1426bfd60;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1426bed90
{
public:
    ~FUN_1426bed90();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1426bfd60Ptr
{
public:
    ~CallbackBind_1426bfd60Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1426bfd60* m_ptr;
    void (*m_deleter)(CallbackBind_1426bfd60*);
};

CallbackBind_1426bfd60Ptr FUN_1426bcbc0(const CallbackBind_1426bfd60& source);
FUN_1426bed90 FUN_1426bdcc0(CallbackBind_1426bfd60Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1426bfd60.
class CallbackBind_1426bfd60
{
public:
    virtual FUN_1426bed90 Clone() const;
};

// src: PDB 1.10.155 0x1426bfd60
FUN_1426bed90 CallbackBind_1426bfd60::Clone() const
{
    return FUN_1426bdcc0(FUN_1426bcbc0(*this));
}
}   // namespace f4m_1426bfd60

// 1.10.163: 0x1426bfdc0
namespace f4m_1426bfdc0 {
class CallbackWrapper_1426bfdc0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590ef0
{
public:
    ~FUN_142590ef0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_1426bfdc0Ptr
{
public:
    ~CallbackWrapper_1426bfdc0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_1426bfdc0* m_ptr;
    void (*m_deleter)(CallbackWrapper_1426bfdc0*);
};

CallbackWrapper_1426bfdc0Ptr FUN_1426bcc50(const CallbackWrapper_1426bfdc0& source);
FUN_142590ef0 FUN_1426bdba0(CallbackWrapper_1426bfdc0Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x1426bfdc0.
class CallbackWrapper_1426bfdc0
{
public:
    virtual FUN_142590ef0 Clone() const;
};

// src: PDB 1.10.155 0x1426bfdc0
FUN_142590ef0 CallbackWrapper_1426bfdc0::Clone() const
{
    return FUN_1426bdba0(FUN_1426bcc50(*this));
}
}   // namespace f4m_1426bfdc0

// 1.10.163: 0x1426bfe20
namespace f4m_1426bfe20 {
// src: reasoned 0x1426bfe20, bnet::AccountQuickCreateFlow tick (virtual function slot 2)
struct ChildObj_1426bfe20
{
	virtual void UnknownVirtual00();
	virtual void UnknownVirtual08();
	virtual void UnknownVirtual10();
	virtual void UnknownVirtual18();
	virtual void UnknownVirtual20();
	virtual long long GetValue();
};

struct SubObject_1426bfe20
{
	virtual void UnknownVirtual00();
	virtual void UnknownVirtual08();
	virtual void UnknownVirtual10();
	virtual ChildObj_1426bfe20* GetResult();
	uint64_t uiUnknown08;
	uint64_t uiUnknown10;
	uint64_t uiUnknown18;
	uint64_t uiUnknown20;
	uint64_t uiFlags;
};

struct ResultInner_1426bfe20
{
	virtual void UnknownVirtual00();
	virtual void Finish();
};

struct Handler_1426bfe20;

// Holds a result object and its release function; built by FUN_1426bdd20.
struct PendingCall_1426bfe20
{
	~PendingCall_1426bfe20() { if (pFunc) pFunc(pInner); }
	ResultInner_1426bfe20* pInner;
	void (*pFunc)(void*);
	void Dispatch(Handler_1426bfe20* apHandler);   // name is a guess
};

struct Handler_1426bfe20
{
	virtual void UnknownVirtual00();
	virtual void UnknownVirtual08();
	virtual void UnknownVirtual10();
	virtual void Handle(PendingCall_1426bfe20* apResult);
};

class Task_1426bfe20
{
public:
	virtual void UnknownVirtual00();
	virtual void UnknownVirtual08();
	virtual void UnknownVirtual10();
	virtual void UnknownVirtual18();
	virtual void UnknownVirtual20();
	virtual void UnknownVirtual28();
	virtual void UnknownVirtual30();
	virtual ChildObj_1426bfe20* GetChild();
	uint64_t uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28, uiUnknown30;
	long long iOffset;
	uint64_t uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58, uiUnknown60, uiUnknown68, uiUnknown70, uiUnknown78;
	uint64_t uiUnknown80, uiUnknown88, uiUnknown90, uiUnknown98, uiUnknownA0, uiUnknownA8, uiUnknownB0, uiUnknownB8;
	uint64_t uiUnknownC0, uiUnknownC8, uiUnknownD0, uiUnknownD8, uiUnknownE0, uiUnknownE8, uiUnknownF0, uiUnknownF8;
	uint64_t uiUnknown100, uiUnknown108, uiUnknown110, uiUnknown118, uiUnknown120, uiUnknown128, uiUnknown130, uiUnknown138;
	ChildObj_1426bfe20* pResult;
	SubObject_1426bfe20* pSub;
	uint64_t uiUnknown150, uiUnknown158;
	Handler_1426bfe20* pHandler;
	uint64_t uiUnknown168;
	uint8_t bFlag;
};

inline void PendingCall_1426bfe20::Dispatch(Handler_1426bfe20* apHandler)
{
	if (apHandler)
		apHandler->Handle(this);
	else
		pInner->Finish();
}

void FUN_1426427e0(Task_1426bfe20* apTask);
void FUN_1425fc720(Task_1426bfe20* apTask);
PendingCall_1426bfe20 FUN_1426bdd20(SubObject_1426bfe20** appSub);

void FUN_1426bfe20(Task_1426bfe20* apTask)
{
	if (apTask->bFlag)
		FUN_1426427e0(apTask);
	FUN_1425fc720(apTask);
	ChildObj_1426bfe20* pChild = apTask->GetChild();
	long long iOffset = apTask->iOffset;
	if (pChild->GetValue() + iOffset == 0) {
		if (apTask->bFlag)
			apTask->pSub->uiFlags = 0x3000000000008;
		apTask->pResult = apTask->pSub->GetResult();
		FUN_1426bdd20(&apTask->pSub).Dispatch(apTask->pHandler);
	}
}
}   // namespace f4m_1426bfe20

// 1.10.163: 0x1426bfef0
namespace f4m_1426bfef0 {
namespace bnet
{
// Shared state the flow reports its result into.
struct FlowState {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* result;
};

class AuthenticationFlow {
public:
    void FUN_142642860(void* result);
    void FUN_1426bfef0(void* result);

    // Atomic read of the completion value (an interlocked OR with zero).
    int64_t GetCompletion() { return _InterlockedOr64(&completion, 0); }

    FlowState* GetState() { return *reinterpret_cast<FlowState**>(reinterpret_cast<uint8_t*>(this) + 0x148); }

    const void* const* vtable;
    int64_t completion;
};
}

// Completes the flow with the given result unless it has already completed.
void bnet::AuthenticationFlow::FUN_1426bfef0(void* result)
{
    if (!GetCompletion()) {
        GetState()->result = result;
        FUN_142642860(result);
    }
}
}   // namespace f4m_1426bfef0

// 1.10.163: 0x1426bff30
namespace f4m_1426bff30 {
struct BufferView {
    BufferView(char* apStart, char* apEnd) : pStart(apStart), pEnd(apEnd) {}
    char* pStart;
    char* pEnd;
};

class Buffer1426bff30 {
public:
    BufferView FUN_1426bff30() const;

    char unknown[0x938];
    char* pHeapData;
    char unknown940[8];
    char* pHeapEnd;
    char* pCursor;
    char inlineData[8];
};

BufferView Buffer1426bff30::FUN_1426bff30() const
{
    char* pStart = pHeapData;
    char* pEnd = pCursor;
    if (pHeapEnd - pStart == 0)
        pStart = (char*)inlineData;
    return BufferView(pStart, pEnd);
}
}   // namespace f4m_1426bff30

// 1.10.163: 0x1426bff60
namespace f4m_1426bff60 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* FUN_1426bff60(UnkObject* self) {
    return &self->unk18;
}
}   // namespace f4m_1426bff60

// 1.10.163: 0x1426bff70
namespace f4m_1426bff70 {
struct UnkObject {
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
    void* unk60;
};

void* FUN_1426bff70(UnkObject* self) {
    return self->unk60;
}
}   // namespace f4m_1426bff70

// 1.10.163: 0x1426bff80
namespace f4m_1426bff80 {
struct CallbackView1426bff80
{
    void *field00;
    void *field08;
    void *field10;
    void *field18;
    void *field20;
    void *value;
};

void *FUN_1426bff80(const CallbackView1426bff80 *callback)
{
    return callback->value;
}
}   // namespace f4m_1426bff80

// 1.10.163: 0x1426bff90
namespace f4m_1426bff90 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* FUN_1426bff90(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_1426bff90

// 1.10.163: 0x1426bffa0
namespace f4m_1426bffa0 {
struct BufferView {
    BufferView(char* apStart, char* apEnd) : pStart(apStart), pEnd(apEnd) {}
    char* pStart;
    char* pEnd;
};

class Buffer1426bffa0 {
public:
    BufferView FUN_1426bffa0() const;

    char unknown[0x980];
    char* pHeapData;
    char unknown940[8];
    char* pHeapEnd;
    char* pCursor;
    char inlineData[8];
};

BufferView Buffer1426bffa0::FUN_1426bffa0() const
{
    char* pStart = pHeapData;
    char* pEnd = pCursor;
    if (pHeapEnd - pStart == 0)
        pStart = (char*)inlineData;
    return BufferView(pStart, pEnd);
}
}   // namespace f4m_1426bffa0

// 1.10.163: 0x1426bffd0
namespace f4m_1426bffd0 {
struct UnkObject {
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
    uint8_t unk58;
};

void* FUN_1426bffd0(UnkObject* self) {
    return &self->unk58;
}
}   // namespace f4m_1426bffd0

// 1.10.163: 0x1426bffe0
namespace f4m_1426bffe0 {
// Stand-in for the object whose field at +0x08 is handed back.
struct RefTarget {
    void* unk00;    // +0x00
    void* ptr08;    // +0x08
};

void* FUN_1426bffe0(RefTarget* self)
{
    return self->ptr08;
}
}   // namespace f4m_1426bffe0

// 1.10.163: 0x1426bfff0
namespace f4m_1426bfff0 {
// FUN_1426bfff0: 8-byte field getter at offset 0x8.
// src: reasoned â€” plain qword getter shape.
struct Self1426bfff0 {
    void* f00;
    long long value;
};

long long FUN_1426bfff0(Self1426bfff0* self) {
    return self->value;
}
}   // namespace f4m_1426bfff0

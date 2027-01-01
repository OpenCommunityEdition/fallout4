#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include <type_traits>
#include <intrin.h>
#include <emmintrin.h>
#include <stdlib.h>
#include "BSIntrusiveRefCounted.h"
#include "MemoryManager.h"

// @f4 0x140ab6bb0
// HUDRolloverModel::DoUpdateActivatePrompt   hudrollovermodel.cpp:198
namespace f4m_140ab6bc0 {
// Refreshes the activate prompt the HUD shows for the reference under the crosshair. Every input is a deferred value
// (computed on first use, then kept); most inputs only feed other deferred values.
class BSFixedString {
public:
    ~BSFixedString();
    BSFixedString& operator=(const char* text);
    const char* data;
};
extern "C" const char DAT_142c4bb83[];
struct BSString {
    char* data;
    uint16_t length;
    uint16_t capacity;
    const char* c_str() const { return data ? data : DAT_142c4bb83; }
};
// A value that may be absent.
template <class T>
struct Opt {
    typename std::aligned_storage<sizeof(T), std::alignment_of<T>::value>::type raw;
    bool has;
    Opt() : has(false) {}
    ~Opt() { Reset(); }
    T& ref() { return *reinterpret_cast<T*>(&raw); }
    void Reset() {
        if (has) {
            ref().~T();
            has = false;
        }
    }
    Opt& operator=(const T& x) {
        if (has) {
            ref() = x;
        } else {
            new (&raw) T(x);
            has = true;
        }
        return *this;
    }
};
void BSTOptional_DestructValue(Opt<BSString>* value);
template <> inline Opt<BSString>::~Opt() { if (has) BSTOptional_DestructValue(this); }
// The same pair without clean-up, for values that are used once.
template <class T>
struct Plain {
    T v;
    bool has;
    Plain() : has(false) {}
};
// The inputs of one deferred computation and the function that reads them, one template per input count.
template <class R, R (*Body)(const void*) = 0>
struct In0 {
    R operator()() const { return Body(this); }
};
template <class R, R (*Body)(const void*) = 0>
struct In1 {
    void* a;
    In1(void* a_)
        : a(a_) {}
    R operator()() const { return Body(this); }
};
template <class R, R (*Body)(const void*) = 0>
struct In2 {
    void* a;
    void* b;
    In2(void* a_, void* b_)
        : a(a_), b(b_) {}
    R operator()() const { return Body(this); }
};
template <class R, R (*Body)(const void*) = 0>
struct In3 {
    void* a;
    void* b;
    void* c;
    In3(void* a_, void* b_, void* c_)
        : a(a_), b(b_), c(c_) {}
    R operator()() const { return Body(this); }
};
template <class R, R (*Body)(const void*) = 0>
struct In4 {
    void* a;
    void* b;
    void* c;
    void* d;
    In4(void* a_, void* b_, void* c_, void* d_)
        : a(a_), b(b_), c(c_), d(d_) {}
    R operator()() const { return Body(this); }
};
template <class R, R (*Body)(const void*) = 0>
struct In5 {
    void* a;
    void* b;
    void* c;
    void* d;
    void* e;
    In5(void* a_, void* b_, void* c_, void* d_, void* e_)
        : a(a_), b(b_), c(c_), d(d_), e(e_) {}
    R operator()() const { return Body(this); }
};
template <class R, R (*Body)(const void*) = 0>
struct In6 {
    void* a;
    void* b;
    void* c;
    void* d;
    void* e;
    void* f;
    In6(void* a_, void* b_, void* c_, void* d_, void* e_, void* f_)
        : a(a_), b(b_), c(c_), d(d_), e(e_), f(f_) {}
    R operator()() const { return Body(this); }
};
template <class R, R (*Body)(const void*) = 0>
struct In7 {
    void* a;
    void* b;
    void* c;
    void* d;
    void* e;
    void* f;
    void* g;
    In7(void* a_, void* b_, void* c_, void* d_, void* e_, void* f_, void* g_)
        : a(a_), b(b_), c(c_), d(d_), e(e_), f(f_), g(g_) {}
    R operator()() const { return Body(this); }
};
template <class R, R (*Body)(const void*) = 0>
struct In8 {
    void* a;
    void* b;
    void* c;
    void* d;
    void* e;
    void* f;
    void* g;
    void* h;
    In8(void* a_, void* b_, void* c_, void* d_, void* e_, void* f_, void* g_, void* h_)
        : a(a_), b(b_), c(c_), d(d_), e(e_), f(f_), g(g_), h(h_) {}
    R operator()() const { return Body(this); }
};
template <class R, R (*Body)(const void*) = 0>
struct In9 {
    void* a;
    void* b;
    void* c;
    void* d;
    void* e;
    void* f;
    void* g;
    void* h;
    void* i;
    In9(void* a_, void* b_, void* c_, void* d_, void* e_, void* f_, void* g_, void* h_, void* i_)
        : a(a_), b(b_), c(c_), d(d_), e(e_), f(f_), g(g_), h(h_), i(i_) {}
    R operator()() const { return Body(this); }
};
template <class R, R (*Body)(const void*) = 0>
struct In10 {
    void* a;
    void* b;
    void* c;
    void* d;
    void* e;
    void* f;
    void* g;
    void* h;
    void* i;
    void* j;
    In10(void* a_, void* b_, void* c_, void* d_, void* e_, void* f_, void* g_, void* h_, void* i_, void* j_)
        : a(a_), b(b_), c(c_), d(d_), e(e_), f(f_), g(g_), h(h_), i(i_), j(j_) {}
    R operator()() const { return Body(this); }
};
template <class R, R (*Body)(const void*) = 0>
struct In11 {
    void* a;
    void* b;
    void* c;
    void* d;
    void* e;
    void* f;
    void* g;
    void* h;
    void* i;
    void* j;
    void* k;
    In11(void* a_, void* b_, void* c_, void* d_, void* e_, void* f_, void* g_, void* h_, void* i_, void* j_, void* k_)
        : a(a_), b(b_), c(c_), d(d_), e(e_), f(f_), g(g_), h(h_), i(i_), j(j_), k(k_) {}
    R operator()() const { return Body(this); }
};
// A computation that only forwards to another one.
template <class R, class Inner>
struct Via {
    Inner* inner;
    Via(Inner* i) : inner(i) {}
    R operator()() const { return (*inner)(); }
};
// A value computed on first use.
template <class T, class F>
struct Lazy {
    Opt<T> value;
    F fn;
    Lazy() {}
    Lazy(const F& f) : fn(f) {}
    T& Get() {
        if (!value.has) value = fn();
        return value.ref();
    }
};
// A value computed where it is used.
template <class T, class F>
struct Direct {
    Plain<T> value;
    F fn;
    Direct(const F& f) : fn(f) {}
    T& Force() {
        value.v = fn();
        value.has = true;
        return value.v;
    }
};
template <class T, class F>
struct Once {
    T v;
    bool has;
    F fn;
    Once(const F& f) : fn(f) {}
    T& Force() {
        v = fn();
        has = true;
        return v;
    }
};
void BSPointerHandleSmartPointer_scalar_deleting_destructor(void* ref, uint32_t flags);
void BGSObjectInstance_scalar_deleting_destructor(void* ref, uint32_t flags);
void BSTValueEventSink_BSTEventValueData_scalar_deleting_destructor(void* state, uint32_t flags);
void BSFixedStringCS_dtor(void* text);
void MultiActivateManager_ButtonInfo_dtor(void* list);
struct RefA { void* p; ~RefA() { BSPointerHandleSmartPointer_scalar_deleting_destructor(this, 0); } };
struct RefB { void* object; void* instanceData; ~RefB() { BGSObjectInstance_scalar_deleting_destructor(this, 0); } };
struct State { uint64_t d[9]; ~State() { BSTValueEventSink_BSTEventValueData_scalar_deleting_destructor(this, 0); } };
struct Record { uint64_t d[5]; };
struct WideText { void* p; ~WideText() { BSFixedStringCS_dtor(this); } };
struct ItemList { uint64_t d[4]; ~ItemList() { MultiActivateManager_ButtonInfo_dtor(this); } };
struct Flag3 { Opt<bool> state; bool other; };
struct Target { Opt<uint32_t> handle; uint32_t state; };
struct Handle { uint32_t id; Handle() : id(0) {} };
struct Entry { uint64_t d[4]; };
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
struct Snapshot;
void BSTArray_DestructItems(Snapshot* list, uint32_t first, uint32_t count);
void BSTSmallArrayHeapAllocatorCore_Deallocate(Snapshot* list);
struct Snapshot {
    struct Header {
        uint32_t capacity : 31;
        uint32_t local : 1;
        Header() : capacity(0) {}
    } header;
    union { Entry* heap; Entry inPlace[4]; };
    BSTArrayBase base;
    Snapshot() { header.local = 1; BSTArrayBase_ctor(&base); }
    ~Snapshot() {
        if (header.local || heap) {
            BSTArray_DestructItems(this, 0, base.size);
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};
extern __declspec(thread) int32_t etMemContextS;
struct ContextScope {
    int32_t saved;
    explicit ContextScope(int32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ContextScope() { etMemContextS = saved; }
};
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSFixedString_ctor(BSFixedString* text);
struct Info {
    BSFixedString name;
    BSFixedString action;
    BSFixedString extra;
    bool f0;
    bool f1;
    bool f2;
    bool f3;
    bool f4;
    uint32_t kind;
    Info() { BSFixedString_ctor(&name); BSFixedString_ctor(&action); BSFixedString_ctor(&extra); }
};
void BSTValueEventSource_BroadcastEvent(void* changed);
void BSTValueEventSource_ClearValueIfHasValue(void* changed);
bool BSTOptional_SetValueIfDifferent(void* shown, Info* info);

// The rollover state the HUD shows; its sinks are told when it changes.
struct RolloverStateSource {
    uint64_t sinks;
    uint8_t state[0x30];
    BSSpinLock lock;

    void SetValue(Info& info) {
        BSAutoLock<BSSpinLock> guard(lock);
        if (BSTOptional_SetValueIfDifferent(state, &info)) BSTValueEventSource_BroadcastEvent(this);
    }
};

class HUDRolloverModel {
public:
    uint64_t models[162];    // 0x000: the quick container model and the queued event sinks
    RolloverStateSource rolloverState;
    uint8_t kindSlot[0x18];
    uint8_t flagSlot[0x18];
    uint8_t handleSlot[0x18];
    Opt<BSFixedString> title;

private:
    void DoUpdateActivatePrompt();
};
static_assert(offsetof(HUDRolloverModel, rolloverState) == 0x510, "HUDRolloverModel");
bool lambda_34357358_op_call(const void* in);
bool lambda_f9cf8c49_op_call(const void* in);
bool lambda_ea3ec669_op_call(const void* in);
bool lambda_bda0d8e5_op_call(const void* in);
bool lambda_5a1c4b39_op_call(const void* in);
void* lambda_3ca64c34_op_call(const void* in);
uint32_t lambda_c5c594b1_op_call(const void* in);
uint32_t lambda_d183f9fc_op_call(const void* in);
bool lambda_bb72c6e1_op_call(const void* in);
bool lambda_ea7887a4_op_call(const void* in);
uint32_t lambda_8022aa1e_op_call(const void* in);
extern void* DAT_1458d0780;
bool BSInputEnableManager_UserEventEnabled(void* settings, uint32_t index);
struct ReadSetting {
    bool operator()() const { return BSInputEnableManager_UserEventEnabled(DAT_1458d0780, 12); }
};
struct Handle;
struct Chooser {
    void* a;
    void* b;
    void* c;
    void* d;
    void* e;
    void* f;
    Chooser(void* a_, void* b_, void* c_, void* d_, void* e_, void* f_)
        : a(a_), b(b_), c(c_), d(d_), e(e_), f(f_) {}
    Handle lambda_f68d4242_op_call() const;
    Handle operator()() const { return lambda_f68d4242_op_call(); }
};
extern void* DAT_145a65b00;
void MultiActivateManager_CopyOutButtonDataArray(void* source, Snapshot* out);
BSString* BSTCachedCalculation_op_call(void* lazy);
BSString* BSTCachedCalculation_op_call_2(void* lazy);
BSString* BSTCachedCalculation_op_call_3(void* lazy);
RefA* BSTCachedCalculation_op_call_4(void* lazy);
extern void* DAT_145a5fc90;
bool FavoritesManager_DoesItemProvideComponentForFavoritedItem(void* manager, void* form);
extern void* DAT_1459da210;
void ControlMap_PopInputContext(void* controls, uint32_t context);
void ControlMap_PushInputContext(void* controls, uint32_t context);
bool BSTOptional_SetValueIfDifferent(void* shown, Info* info);
void BSTValueEventSource_BroadcastEvent(void* changed);
void BSTValueEventSource_SetValueIfDifferent(void* slot, bool* value);
bool BSTValueEventSource_SetValueIfDifferent_2(void* slot, Handle* value);
void BSTValueEventSource_SetValueIfDifferent_3(void* slot, uint32_t* value);
void BSTValueEventSource_ClearValueIfHasValue(void* changed);
void BSTValueEventSource_ClearValueIfHasValue_2(void* slot);
void BSTValueEventSource_ClearValueIfHasValue_3(void* slot);
typedef In1<bool > B1;
typedef In2<bool > B2;
typedef In3<bool > B3;
typedef In4<bool > B4;
typedef In5<bool > B5;
typedef In8<bool > B8;
typedef In9<bool > B9;
typedef In11<bool > B11;
typedef Lazy<bool, In0<bool > > LB0;
typedef Lazy<bool, B1> LB1;
typedef Lazy<bool, B2> LB2;
typedef Lazy<bool, B3> LB3;
typedef Lazy<bool, B4> LB4;
typedef Lazy<bool, B5> LB5;
typedef In1<uint32_t > U1;
typedef Lazy<uint32_t, U1> LU1;
typedef In1<void* > P1;
typedef In2<void* > P2;
typedef Lazy<void*, In0<void* > > LP0;
typedef Lazy<void*, P1> LP1;
typedef In1<RefA > RA1;
typedef Lazy<RefA, RA1> LRA1;
typedef In1<BSString > S1;
typedef Lazy<BSString, S1> LS1;
typedef In1<Flag3 > F1;
typedef In1<ItemList > I1;
typedef In2<uint32_t, lambda_c5c594b1_op_call > KindPick;
typedef In6<uint32_t, lambda_8022aa1e_op_call > StatePick;
template <class TForm>
inline bool QTagged(void* ref, TForm& form) {
    if (ref != 0 && FavoritesManager_DoesItemProvideComponentForFavoritedItem(DAT_145a5fc90, form.Get()))
        return true;
    return false;
}
// src: PC_PDB_2019 0x140ab6bc0
void HUDRolloverModel::DoUpdateActivatePrompt() {
    HUDRolloverModel* const owner = this;
    ContextScope context(66);
    Lazy<State, In1<State > > q1((In1<State >(owner)));
    Lazy<Flag3, F1> q2((F1(owner)));
    LB1 q3((B1(&q2)));
    LB0 q4;
    Lazy<Record, In1<Record > > q5((In1<Record >(&q1)));
    LU1 q6((U1(&q5)));
    LU1 q7((U1(&q5)));
    LU1 q8((U1(&q5)));
    LB0 q9;
    Lazy<uint32_t, In0<uint32_t > > q10;
    LRA1 q11((RA1(&q6)));
    LRA1 q12((RA1(&q7)));
    LRA1 q13((RA1(&q8)));
    LRA1 q14((RA1(&q10)));
    LB2 q15((B2(&q1, &q11)));
    LB2 q16((B2(&q1, &q12)));
    LB2 q17((B2(&q1, &q13)));
    LB1 q18((B1(&q14)));
    Chooser pick(&q15, &q6, &q16, &q7, &q17, &q8);
    Lazy<Handle, Via<Handle, Chooser> > q19((Via<Handle, Chooser>(&pick)));
    LRA1 q20((RA1(&q19)));
    Lazy<RefB, In1<RefB > > q21((In1<RefB >(&q20)));
    LB0 q22;
    LB4 q23((B4(&q16, &q19, &q7, &q22)));
    LB3 q24((B3(&q17, &q19, &q8)));
    LB4 q25((B4(&q9, &q18, &q19, &q10)));
    LB2 q26((B2(&q23, &q24)));
    LP1 q27((P1(&q20)));
    LB1 q28((B1(&q27)));
    LB0 q29;
    LB2 q30((B2(&q28, &q27)));
    LB0 q31;
    LB0 q32;
    LB0 q33;
    LB1 q34((B1(&q20)));
    LB0 q35;
    LB1 q36((B1(&q27)));
    LB1 q37((B1(&q27)));
    LB1 q38((B1(&q27)));
    LB1 q39((B1(&q27)));
    LB1 q40((B1(&q27)));
    LB1 q41((B1(owner)));
    LB1 q42((B1(&q20)));
    LP0 q43;
    LB3 q44((B3(&q28, &q27, &q43)));
    LB2 q45((B2(&q28, &q27)));
    LB1 q46((B1(&q43)));
    LB1 q47((B1(&q43)));
    LB3 q48((B3(&q43, &q46, &q47)));
    LP1 q49((P1(&q43)));
    LB2 q50((B2(&q34, &q48)));
    LB1 q51((B1(&q1)));
    LB1 q52((B1(&q20)));
    LP0 q53;
    LB2 q54((B2(&q53, &q20)));
    LB2 q55((B2(&q20, &q54)));
    LB2 q56((B2(&q28, &q27)));
    LB2 q57((B2(&q28, &q27)));
    LB2 q58((B2(&q28, &q27)));
    LU1 q59((U1(&q21)));
    LB1 q60((B1(&q59)));
    LB0 q61;
    LS1 q62((S1(&q21)));
    LB2 q63((B2(&q61, &q62)));
    LS1 q64((S1(&q20)));
    LB1 q65((B1(&q64)));
    LB2 q66((B2(&q44, &q27)));
    LB5 q67((B5(&q45, &q51, &q58, &q66, &q48)));
    LU1 q68((U1(owner)));
    Lazy<void*, P2> q69((P2(&q68, &q20)));
    LB1 q70((B1(&q68)));
    B2 both(&q28, &q27);
    LB1 q71((B1(&both)));
    LB0 q72;
    LB3 q73((B3(&q70, &q71, &q72)));
    LB1 q74((B1(&q20)));
    LB3 q75((B3(&q48, &q44, &q74)));
    Lazy<Target, In1<Target > > q76((In1<Target >(owner)));
    typedef In3<bool, lambda_34357358_op_call > NeedList;
    Lazy<bool, NeedList> q77((NeedList(&q32, &q75, &q76)));
    Snapshot snapshot;
    if (q77.Get()) MultiActivateManager_CopyOutButtonDataArray(DAT_145a65b00, &snapshot);
    Lazy<ItemList, I1> q78((I1(&snapshot)));
    Lazy<ItemList, I1> q79((I1(&snapshot)));
    LU1 q80((U1(&q76)));
    Lazy<bool, ReadSetting> q81;
    typedef In4<bool, lambda_ea3ec669_op_call > Test1;
    Direct<bool, Test1> x1((Test1(&q81, &q77, &q80, &q79)));
    LB2 q82((B2(&q77, &q80)));
    Lazy<bool, B11> q83((B11(&q32, &q25, &q67, &q77, &q29, &q82, &q30, &q31, &q33, &q34, &q35)));
    Lazy<bool, B9> q84((B9(&q28, &q36, &q37, &q38, &q39, &q40, &q42, &q56, &q57)));
    Lazy<bool, B8> q85((B8(&q20, &q83, &q84, &q60, &q52, &q28, &q55, &q65)));
    B1 self(owner);
    Lazy<Opt<WideText>, In1<Opt<WideText> > > q86((In1<Opt<WideText> >(&self)));
    LB1 q87((B1(&q86)));
    Lazy<Flag3, F1> q88((F1(owner)));
    LB1 q89((B1(&q88)));
    typedef In10<bool, lambda_f9cf8c49_op_call > Shown;
    Lazy<bool, Shown> q90((Shown(&q4, &q3, &q41, &q89, &q24, &q77, &q67, &q73, &q85, &q87)));
    LS1 q91((S1(&q78)));
    LB1 q92((B1(&q91)));
    In7<bool > parts(&q50, &q26, &q20, &q63, &q62, &q65, &q64);
    B8 kindInputs(&q77, &q92, &q20, &q67, &q68, &q43, &q85, &q87);
    LU1 q93((U1(&kindInputs)));
    In6<bool > nameInputs(&q93, &q78, &q20, &q49, &parts, &q86);
    LS1 q94((S1(&nameInputs)));
    B11 actionInputs(&q77, &q92, &q78, &q91, &q67, &q20, &q44, &q68, &q69, &q85, &parts);
    LS1 q95((S1(&actionInputs)));
    B3 extraInputs(&q77, &q80, &q79);
    LS1 q96((S1(&extraInputs)));
    LP1 q97((P1(&q20)));
    LU1 q98((U1(&q97)));
    LB2 q99((B2(&q20, &q98)));
    typedef In2<bool, lambda_bda0d8e5_op_call > Test2;
    Direct<bool, Test2> x2((Test2(&q99, &q67)));
    LB1 q100((B1(&q20)));
    typedef In2<bool, lambda_5a1c4b39_op_call > Test3;
    Direct<bool, Test3> x3((Test3(&q100, &q93)));
    LB1 q101((B1(&q98)));
    LP1 q102((P1(&q97)));
    typedef In3<void*, lambda_3ca64c34_op_call > FormPick;
    Lazy<void*, FormPick> q103((FormPick(&q101, &q102, &q97)));
    LB2 q104((B2(&q20, &q95)));
    LB1 q105((B1(&q95)));
    KindPick kindPick(&q77, &q80);
    typedef In3<bool, lambda_ea7887a4_op_call > Test4;
    Direct<bool, Test4> x4((Test4(&q105, &q20, &q104)));
    Lazy<uint32_t, Via<uint32_t, KindPick> > q106((Via<uint32_t, KindPick>(&kindPick)));
    typedef In1<uint32_t, lambda_d183f9fc_op_call > OwnContext;
    Lazy<uint32_t, OwnContext> q107((OwnContext(owner)));
    if (q90.Get()) {
        Info info;
        info.name = BSTCachedCalculation_op_call(&q94)->c_str();
        info.action = BSTCachedCalculation_op_call_2(&q95)->c_str();
        info.extra = BSTCachedCalculation_op_call_3(&q96)->c_str();
        info.f0 = q81.Get();
        info.f1 = x1.fn();
        info.f2 = x2.fn();
        info.f3 = x3.fn();
        info.f4 = QTagged(BSTCachedCalculation_op_call_4(&q20)->p, q103);
        info.kind = q106.Get();
        typedef In2<bool, lambda_bb72c6e1_op_call > Test5;
        Direct<bool, Test5> x5((Test5(&q107, &q106)));
        bool swap = x5.fn();
        if (swap) {
            if (q107.Get() != 0x22) ControlMap_PopInputContext(DAT_1459da210, q107.Get());
            if (q106.Get() != 0x22) ControlMap_PushInputContext(DAT_1459da210, q106.Get());
        }
        owner->rolloverState.SetValue(info);
        BSTValueEventSource_SetValueIfDifferent(owner->flagSlot, &x4.Force());
        bool moved = BSTValueEventSource_SetValueIfDifferent_2(owner->handleSlot, &q19.Get());
        if (swap || moved) owner->title.Reset();
    } else {
        if (q107.Get() != 0x22) ControlMap_PopInputContext(DAT_1459da210, q107.Get());
        owner->title.Reset();
        BSTValueEventSource_ClearValueIfHasValue(&owner->rolloverState);
        BSTValueEventSource_ClearValueIfHasValue_2(owner->flagSlot);
        BSTValueEventSource_ClearValueIfHasValue_3(owner->handleSlot);
    }
    StatePick statePick(&q41, &q90, &q67, &q48, &q51, &q66);
    Once<uint32_t, Via<uint32_t, StatePick> > state((Via<uint32_t, StatePick>(&statePick)));
    BSTValueEventSource_SetValueIfDifferent_3(owner->kindSlot, &state.Force());
}
}   // namespace f4m_140ab6bc0

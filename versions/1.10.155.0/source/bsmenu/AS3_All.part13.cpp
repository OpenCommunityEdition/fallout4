// @f4 0x1420ea590
// Scaleform::GFx::AS3::TR::State::exec_opcode   as3_tracer.cpp:3457
#include "f4_common.h"

// TR_State_exec_opcode: per-opcode step of a bytecode pass (reasoned name kept as the address).
// One switch over the opcode; most cases read the operands and hand over to a per-opcode routine.

struct VM;
struct Tracer;
struct StrNode { char pad[0x18]; int RefCount; };
struct ClassInfo { char pad[0x28]; VM* vm; };
struct FileInfo { char pad[0x28]; ClassInfo* cls; };
struct CodeOwner {
    char pad0[0x20];
    FileInfo* file;
    char pad1[0x20];
    const unsigned char* code;
};

void GFx_ASStringNode_ReleaseNode(StrNode*);
struct Error {
    int id;
    StrNode* msg;
    ~Error() {
        StrNode* n = msg;
        if (--n->RefCount == 0)
            GFx_ASStringNode_ReleaseNode(n);
    }
};
Error VM_Error_ctor(int, VM*);
void AS3_VM_ThrowErrorInternal(VM*, const Error&, void*);
extern char AS3_fl_VerifyErrorTI;

struct ScopeTimer;
void Scaleform_StringBuffer_ctor(ScopeTimer*, void*);
void Scaleform_StringBuffer_dtor(ScopeTimer*);
extern void* Scaleform_Memory_pGlobalHeap;
struct ScopeTimer {
    char data[0x30];
    ScopeTimer(void* id) { Scaleform_StringBuffer_ctor(this, id); }
    ~ScopeTimer() { Scaleform_StringBuffer_dtor(this); }
};

struct PlaceTag {};
inline void* operator new(size_t, void* p, PlaceTag) { return p; }
inline void operator delete(void*, void*, PlaceTag) {}

struct Value {
    unsigned Flags;
    void* Bonus;
    union VU {
        struct {
            union { bool VBool; int VInt; double VNumber; void* VObj; } _1;
            union { void* VObj; double VNum; } _2;
        } VS;
    } value;
    Value(bool v) : Flags(1), Bonus(0) { value.VS._1.VBool = v; }
    Value(double v) : Flags(4), Bonus(0) { value.VS._1.VNumber = v; }
    Value(const Value& o) : Flags(o.Flags), Bonus(o.Bonus), value(o.value) {}
    unsigned GetKind() const { return Flags & 0x1f; }
};

struct ValueArray;
void Scaleform_ArrayDataBase_ResizeNoConstruct(ValueArray*, void*, size_t);
struct ValueArray {
    Value* Data;
    size_t Size;
    size_t Policy;
    void* pHeap;
    void PushBack(const Value& v) {
        Scaleform_ArrayDataBase_ResizeNoConstruct(this, pHeap, Size + 1);
        new (&Data[Size - 1], PlaceTag()) Value(v);
    }
    Value& Back() { return Data[Size - 1]; }
};

struct OpInfo {
    signed char operands : 4;
    unsigned char rest;
};
extern const OpInfo Abc_Code_opcode_info[];

int AS3_Abc_ReadU30(const unsigned char*, size_t*);
void AS3_Tracer_PushNewOpCode(CodeOwner*, int);
void AS3_Tracer_PushNewOpCode_2(CodeOwner*, int, size_t, size_t);
void AS3_Tracer_PushNewOpCode_3(CodeOwner*, int, size_t);
void AS3_Tracer_PushNewOpCodeArg0(CodeOwner*, size_t);
void AS3_Tracer_AddBlock(CodeOwner*, Tracer*, size_t, int, bool);
void TR_State_PopOp(Tracer*, int);
void TR_State_exec_pushbyte(Tracer*, unsigned);
void TR_State_exec_throw(Tracer*, size_t);
void* AS3_Value_GetNull();
void TR_State_PushOp(Tracer*, void*);
void TR_State_exec_hasnext2(Tracer*, int, int);
double GFx_NumberUtil_NaN();
void TR_State_SwapOp(Tracer*);
void TR_State_exec_1OpNumber(Tracer*);
void TR_State_exec_1OpSInt(Tracer*);
void TR_State_exec_1OpString(Tracer*);
void TR_State_exec_2OpBoolean(Tracer*);
void TR_State_exec_2OpNumber(Tracer*);
void TR_State_exec_2OpSInt(Tracer*);
void TR_State_exec_2OpUInt(Tracer*);
void TR_State_exec_add_d(Tracer*);
void TR_State_exec_add_i(Tracer*);
void TR_State_exec_applytype(Tracer*, int);
void TR_State_exec_astype(Tracer*, int);
void TR_State_exec_call(Tracer*, int);
void TR_State_exec_construct(Tracer*, int);
void TR_State_exec_constructsuper(Tracer*, int);
void TR_State_exec_convert_b(Tracer*);
void TR_State_exec_convert_d(Tracer*);
void TR_State_exec_convert_i(Tracer*);
void TR_State_exec_convert_u(Tracer*);
void TR_State_exec_declocal(Tracer*, int);
void TR_State_exec_declocal_i(Tracer*, int);
void TR_State_exec_decrement_i(Tracer*);
void TR_State_exec_deleteproperty(Tracer*, int);
void TR_State_exec_divide(Tracer*);
void TR_State_exec_dup(Tracer*);
void TR_State_exec_dxns(Tracer*, int);
void TR_State_exec_dxnslate(Tracer*);
void TR_State_exec_esc_xattr(Tracer*);
void TR_State_exec_esc_xelem(Tracer*);
void TR_State_exec_findproperty(Tracer*, int);
void TR_State_exec_findpropstrict(Tracer*, int);
void TR_State_exec_getdescendants(Tracer*, int);
void TR_State_exec_getglobalscope(Tracer*, int);
void TR_State_exec_getglobalslot(Tracer*, int);
void TR_State_exec_getlex(Tracer*, int);
void TR_State_exec_getlocal0(Tracer*);
void TR_State_exec_getlocal1(Tracer*);
void TR_State_exec_getlocal2(Tracer*);
void TR_State_exec_getlocal3(Tracer*);
void TR_State_exec_getlocal(Tracer*, int);
void TR_State_exec_getscopeobject(Tracer*, int);
void TR_State_exec_getslot(Tracer*, int, int);
void TR_State_exec_hasnext(Tracer*);
void TR_State_exec_if(Tracer*, size_t*, int);
void TR_State_exec_if_boolean(Tracer*, size_t*, int);
void TR_State_exec_inclocal(Tracer*, int);
void TR_State_exec_inclocal_i(Tracer*, int);
void TR_State_exec_increment_i(Tracer*);
void TR_State_exec_istype(Tracer*, int);
void TR_State_exec_jump(Tracer*, size_t*);
void TR_State_exec_lf32(Tracer*);
void TR_State_exec_lf64(Tracer*);
void TR_State_exec_li16(Tracer*);
void TR_State_exec_li32(Tracer*);
void TR_State_exec_li8(Tracer*);
void TR_State_exec_multiply(Tracer*);
void TR_State_exec_multiply_i(Tracer*);
void TR_State_exec_negate(Tracer*);
void TR_State_exec_negate_i(Tracer*);
void TR_State_exec_newactivation(Tracer*);
void TR_State_exec_newarray(Tracer*, int);
void TR_State_exec_newcatch(Tracer*, int);
void TR_State_exec_newclass(Tracer*, int);
void TR_State_exec_newfunction(Tracer*, int);
void TR_State_exec_newobject(Tracer*, int);
void TR_State_exec_nextname(Tracer*);
void TR_State_exec_nextvalue(Tracer*);
void TR_State_exec_not(Tracer*);
void TR_State_exec_pop(Tracer*);
void TR_State_exec_popscope(Tracer*);
void TR_State_exec_pushdouble(Tracer*, int);
void TR_State_exec_pushint(Tracer*, int);
void TR_State_exec_pushnamespace(Tracer*, int);
void TR_State_exec_pushscope(Tracer*);
void TR_State_exec_pushshort(Tracer*, int);
void TR_State_exec_pushstring(Tracer*, int);
void TR_State_exec_pushuint(Tracer*, int);
void TR_State_exec_pushundefined(Tracer*);
void TR_State_exec_pushwith(Tracer*);
void TR_State_exec_setglobalslot(Tracer*, int);
void TR_State_exec_setlocal0(Tracer*);
void TR_State_exec_setlocal1(Tracer*);
void TR_State_exec_setlocal2(Tracer*);
void TR_State_exec_setlocal3(Tracer*);
void TR_State_exec_setlocal(Tracer*, int);
void TR_State_exec_setslot(Tracer*, int, int);
void TR_State_exec_sf32(Tracer*);
void TR_State_exec_sf64(Tracer*);
void TR_State_exec_si16(Tracer*);
void TR_State_exec_si32(Tracer*);
void TR_State_exec_si8(Tracer*);
void TR_State_exec_subtract(Tracer*);
void TR_State_exec_subtract_i(Tracer*);
void TR_State_exec_switch(Tracer*, size_t*);
void TR_State_exec_sxi16(Tracer*);
void TR_State_exec_sxi1(Tracer*);
void TR_State_exec_sxi8(Tracer*);

struct Tracer {
    CodeOwner* owner;
    void* unk08;
    size_t curOffset;
    char pad18[0x20];
    ValueArray opStack;

    void TR_State_exec_opcode(int op, size_t* cp);
};

void Tracer::TR_State_exec_opcode(int op, size_t* cp)
{
    ScopeTimer timer(Scaleform_Memory_pGlobalHeap);
    CodeOwner* tr = owner;
    const unsigned char* code = tr->code;
    curOffset = *cp - 1;

    switch (op) {
    case 0x03:
        TR_State_exec_throw(this, *cp);
        break;
    case 0x06:
        TR_State_exec_dxns(this, AS3_Abc_ReadU30(code, cp));
        break;
    case 0x07:
        TR_State_exec_dxnslate(this);
        break;
    case 0x09:
        AS3_Tracer_AddBlock(tr, this, *cp - 1, 0, true);
        break;
    case 0x0c:
    case 0x0d:
    case 0x0e:
    case 0x0f:
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x19:
    case 0x1a:
        TR_State_exec_if(this, cp, op);
        break;
    case 0x11:
    case 0x12:
        TR_State_exec_if_boolean(this, cp, op);
        break;
    case 0x10:
        TR_State_exec_jump(this, cp);
        break;
    case 0x1b:
        TR_State_exec_switch(this, cp);
        break;
    case 0x1c:
        TR_State_exec_pushwith(this);
        break;
    case 0x1d:
        TR_State_exec_popscope(this);
        break;
    case 0x1e:
        TR_State_exec_nextname(this);
        break;
    case 0x1f:
        TR_State_exec_hasnext(this);
        break;
    case 0x20:
        AS3_Tracer_PushNewOpCode(tr, 0x20);
        TR_State_PushOp(this, AS3_Value_GetNull());
        break;
    case 0x21:
        TR_State_exec_pushundefined(this);
        break;
    case 0x23:
        TR_State_exec_nextvalue(this);
        break;
    case 0x24:
        TR_State_exec_pushbyte(this, code[(*cp)++]);
        break;
    case 0x25:
        TR_State_exec_pushshort(this, AS3_Abc_ReadU30(code, cp));
        break;
    case 0x26:
        AS3_Tracer_PushNewOpCode(tr, 0x26);
        opStack.PushBack(Value(true));
        break;
    case 0x27:
        AS3_Tracer_PushNewOpCode(tr, 0x27);
        opStack.PushBack(Value(false));
        break;
    case 0x28:
        AS3_Tracer_PushNewOpCode(tr, 0x28);
        opStack.PushBack(Value(GFx_NumberUtil_NaN()));
        break;
    case 0x29:
        TR_State_exec_pop(this);
        break;
    case 0x2a:
        TR_State_exec_dup(this);
        break;
    case 0x2b:
        AS3_Tracer_PushNewOpCode(tr, 0x2b);
        TR_State_SwapOp(this);
        break;
    case 0x2c:
        TR_State_exec_pushstring(this, AS3_Abc_ReadU30(code, cp));
        break;
    case 0x2d:
        TR_State_exec_pushint(this, AS3_Abc_ReadU30(code, cp));
        break;
    case 0x2e:
        TR_State_exec_pushuint(this, AS3_Abc_ReadU30(code, cp));
        break;
    case 0x2f:
        TR_State_exec_pushdouble(this, AS3_Abc_ReadU30(code, cp));
        break;
    case 0x30:
        TR_State_exec_pushscope(this);
        break;
    case 0x31:
        TR_State_exec_pushnamespace(this, AS3_Abc_ReadU30(code, cp));
        break;
    case 0x32:
        {
            int a = AS3_Abc_ReadU30(code, cp);
            int b = AS3_Abc_ReadU30(code, cp);
            TR_State_exec_hasnext2(this, a, b);
        }
        break;
    case 0x35:
        TR_State_exec_li8(this);
        break;
    case 0x36:
        TR_State_exec_li16(this);
        break;
    case 0x37:
        TR_State_exec_li32(this);
        break;
    case 0x38:
        TR_State_exec_lf32(this);
        break;
    case 0x39:
        TR_State_exec_lf64(this);
        break;
    case 0x3a:
        TR_State_exec_si8(this);
        break;
    case 0x3b:
        TR_State_exec_si16(this);
        break;
    case 0x3c:
        TR_State_exec_si32(this);
        break;
    case 0x3d:
        TR_State_exec_sf32(this);
        break;
    case 0x3e:
        TR_State_exec_sf64(this);
        break;
    case 0x40:
        TR_State_exec_newfunction(this, AS3_Abc_ReadU30(code, cp));
        break;
    case 0x41:
        TR_State_exec_call(this, AS3_Abc_ReadU30(code, cp));
        break;
    case 0x42:
        TR_State_exec_construct(this, AS3_Abc_ReadU30(code, cp));
        break;
    case 0x43:
    case 0x44:
        {
            VM* vm = tr->file->cls->vm;
            AS3_VM_ThrowErrorInternal(vm, VM_Error_ctor(1001, vm), &AS3_fl_VerifyErrorTI);
        }
        break;
    case 0x48:
        AS3_Tracer_PushNewOpCode(tr, 0x48);
        TR_State_PopOp(this, 1);
        AS3_Tracer_AddBlock(tr, this, *cp, 1, true);
        break;
    case 0x47:
        AS3_Tracer_PushNewOpCode(tr, 0x47);
        AS3_Tracer_AddBlock(tr, this, *cp, 1, true);
        break;
    case 0x49:
        TR_State_exec_constructsuper(this, AS3_Abc_ReadU30(code, cp));
        break;
    case 0x50:
        TR_State_exec_sxi1(this);
        break;
    case 0x51:
        TR_State_exec_sxi8(this);
        break;
    case 0x52:
        TR_State_exec_sxi16(this);
        break;
    case 0x53:
        TR_State_exec_applytype(this, AS3_Abc_ReadU30(code, cp));
        break;
    case 0x55:
        TR_State_exec_newobject(this, AS3_Abc_ReadU30(code, cp));
        break;
    case 0x56:
        TR_State_exec_newarray(this, AS3_Abc_ReadU30(code, cp));
        break;
    case 0x57:
        TR_State_exec_newactivation(this);
        break;
    case 0x58:
        TR_State_exec_newclass(this, AS3_Abc_ReadU30(code, cp));
        break;
    case 0x59:
        TR_State_exec_getdescendants(this, AS3_Abc_ReadU30(code, cp));
        break;
    case 0x5a:
        TR_State_exec_newcatch(this, AS3_Abc_ReadU30(code, cp));
        break;
    case 0x5d:
        TR_State_exec_findpropstrict(this, AS3_Abc_ReadU30(code, cp));
        break;
    case 0x5e:
        TR_State_exec_findproperty(this, AS3_Abc_ReadU30(code, cp));
        break;
    case 0x60:
        TR_State_exec_getlex(this, AS3_Abc_ReadU30(code, cp));
        break;
    case 0x63:
        TR_State_exec_setlocal(this, AS3_Abc_ReadU30(code, cp));
        break;
    case 0x64:
        TR_State_exec_getglobalscope(this, 0);
        break;
    case 0x65:
        TR_State_exec_getscopeobject(this, AS3_Abc_ReadU30(code, cp));
        break;
    case 0x6a:
        TR_State_exec_deleteproperty(this, AS3_Abc_ReadU30(code, cp));
        break;
    case 0x6c:
        TR_State_exec_getslot(this, AS3_Abc_ReadU30(code, cp), 0);
        break;
    case 0x6d:
        TR_State_exec_setslot(this, AS3_Abc_ReadU30(code, cp), 0);
        break;
    case 0x6e:
        TR_State_exec_getglobalslot(this, AS3_Abc_ReadU30(code, cp));
        break;
    case 0x6f:
        TR_State_exec_setglobalslot(this, AS3_Abc_ReadU30(code, cp));
        break;
    case 0x70:
        AS3_Tracer_PushNewOpCode(tr, 0x70);
        TR_State_exec_1OpString(this);
        break;
    case 0x71:
        TR_State_exec_esc_xelem(this);
        break;
    case 0x72:
        TR_State_exec_esc_xattr(this);
        break;
    case 0x73:
        TR_State_exec_convert_i(this);
        break;
    case 0x74:
        TR_State_exec_convert_u(this);
        break;
    case 0x75:
        TR_State_exec_convert_d(this);
        break;
    case 0x76:
        TR_State_exec_convert_b(this);
        break;
    case 0x77:
        AS3_Tracer_PushNewOpCode(tr, 0x77);
        break;
    case 0x78:
        AS3_Tracer_PushNewOpCode(tr, 0x78);
        break;
    case 0x85:
        AS3_Tracer_PushNewOpCode(tr, 0x85);
        if (opStack.Back().GetKind() != 10)
            TR_State_exec_1OpString(this);
        break;
    case 0x86:
        TR_State_exec_astype(this, AS3_Abc_ReadU30(code, cp));
        break;
    case 0x90:
        TR_State_exec_negate(this);
        break;
    case 0x91:
        AS3_Tracer_PushNewOpCode(tr, 0x91);
        TR_State_exec_1OpNumber(this);
        break;
    case 0x92:
        TR_State_exec_inclocal(this, AS3_Abc_ReadU30(code, cp));
        break;
    case 0x93:
        AS3_Tracer_PushNewOpCode(tr, 0x93);
        TR_State_exec_1OpNumber(this);
        break;
    case 0x94:
        TR_State_exec_declocal(this, AS3_Abc_ReadU30(code, cp));
        break;
    case 0x95:
        AS3_Tracer_PushNewOpCode(tr, 0x95);
        TR_State_exec_1OpString(this);
        break;
    case 0x96:
        TR_State_exec_not(this);
        break;
    case 0x97:
        AS3_Tracer_PushNewOpCode(tr, 0x97);
        TR_State_exec_1OpSInt(this);
        break;
    case 0x9b:
        TR_State_exec_add_d(this);
        break;
    case 0xa1:
        TR_State_exec_subtract(this);
        break;
    case 0xa2:
        TR_State_exec_multiply(this);
        break;
    case 0xa3:
        TR_State_exec_divide(this);
        break;
    case 0xa4:
        AS3_Tracer_PushNewOpCode(tr, 0xa4);
        TR_State_exec_2OpNumber(this);
        break;
    case 0xa5:
        AS3_Tracer_PushNewOpCode(tr, 0xa5);
        TR_State_exec_2OpSInt(this);
        break;
    case 0xa6:
        AS3_Tracer_PushNewOpCode(tr, 0xa6);
        TR_State_exec_2OpSInt(this);
        break;
    case 0xa7:
        AS3_Tracer_PushNewOpCode(tr, 0xa7);
        TR_State_exec_2OpUInt(this);
        break;
    case 0xa8:
        AS3_Tracer_PushNewOpCode(tr, 0xa8);
        TR_State_exec_2OpSInt(this);
        break;
    case 0xa9:
        AS3_Tracer_PushNewOpCode(tr, 0xa9);
        TR_State_exec_2OpSInt(this);
        break;
    case 0xaa:
        AS3_Tracer_PushNewOpCode(tr, 0xaa);
        TR_State_exec_2OpSInt(this);
        break;
    case 0xab:
        AS3_Tracer_PushNewOpCode(tr, 0xab);
        TR_State_exec_2OpBoolean(this);
        break;
    case 0xac:
        AS3_Tracer_PushNewOpCode(tr, 0xac);
        TR_State_exec_2OpBoolean(this);
        break;
    case 0xad:
        AS3_Tracer_PushNewOpCode(tr, 0xad);
        TR_State_exec_2OpBoolean(this);
        break;
    case 0xae:
        AS3_Tracer_PushNewOpCode(tr, 0xae);
        TR_State_exec_2OpBoolean(this);
        break;
    case 0xaf:
        AS3_Tracer_PushNewOpCode(tr, 0xaf);
        TR_State_exec_2OpBoolean(this);
        break;
    case 0xb0:
        AS3_Tracer_PushNewOpCode(tr, 0xb0);
        TR_State_exec_2OpBoolean(this);
        break;
    case 0xb3:
        AS3_Tracer_PushNewOpCode(tr, 0xb3);
        TR_State_exec_2OpBoolean(this);
        break;
    case 0xb1:
        AS3_Tracer_PushNewOpCode(tr, 0xb1);
        TR_State_exec_2OpBoolean(this);
        break;
    case 0xb2:
        TR_State_exec_istype(this, AS3_Abc_ReadU30(code, cp));
        break;
    case 0xb4:
        AS3_Tracer_PushNewOpCode(tr, 0xb4);
        TR_State_exec_2OpBoolean(this);
        break;
    case 0xc0:
        TR_State_exec_increment_i(this);
        break;
    case 0xc1:
        TR_State_exec_decrement_i(this);
        break;
    case 0xc4:
        TR_State_exec_negate_i(this);
        break;
    case 0xc5:
        TR_State_exec_add_i(this);
        break;
    case 0xc6:
        TR_State_exec_subtract_i(this);
        break;
    case 0xc7:
        TR_State_exec_multiply_i(this);
        break;
    case 0xc2:
        TR_State_exec_inclocal_i(this, AS3_Abc_ReadU30(code, cp));
        break;
    case 0xc3:
        TR_State_exec_declocal_i(this, AS3_Abc_ReadU30(code, cp));
        break;
    case 0x62:
        TR_State_exec_getlocal(this, AS3_Abc_ReadU30(code, cp));
        break;
    case 0xd0:
        TR_State_exec_getlocal0(this);
        break;
    case 0xd1:
        TR_State_exec_getlocal1(this);
        break;
    case 0xd2:
        TR_State_exec_getlocal2(this);
        break;
    case 0xd3:
        TR_State_exec_getlocal3(this);
        break;
    case 0xd4:
        TR_State_exec_setlocal0(this);
        break;
    case 0xd5:
        TR_State_exec_setlocal1(this);
        break;
    case 0xd6:
        TR_State_exec_setlocal2(this);
        break;
    case 0xd7:
        TR_State_exec_setlocal3(this);
        break;
    case 0xef:
        AS3_Tracer_PushNewOpCode(tr, 0xef);
        AS3_Tracer_PushNewOpCodeArg0(tr, code[(*cp)++]);
        AS3_Tracer_PushNewOpCodeArg0(tr, AS3_Abc_ReadU30(code, cp));
        AS3_Tracer_PushNewOpCodeArg0(tr, code[(*cp)++]);
        AS3_Tracer_PushNewOpCodeArg0(tr, AS3_Abc_ReadU30(code, cp));
        break;
    case 0xf0:
        AS3_Tracer_PushNewOpCode(tr, 0xf0);
        AS3_Tracer_PushNewOpCodeArg0(tr, AS3_Abc_ReadU30(code, cp));
        break;
    case 0xf1:
        AS3_Tracer_PushNewOpCode(tr, 0xf1);
        AS3_Tracer_PushNewOpCodeArg0(tr, AS3_Abc_ReadU30(code, cp));
        break;
    case 0xf2:
        AS3_Abc_ReadU30(code, cp);
        break;
    case 0x04:
    case 0x05:
    case 0x08:
    case 0x45:
    case 0x46:
    case 0x4a:
    case 0x4c:
    case 0x4e:
    case 0x4f:
    case 0x61:
    case 0x66:
    case 0x68:
    case 0x80:
    case 0x82:
    case 0x87:
    case 0xa0:
        
        break;

    default:
        switch (Abc_Code_opcode_info[op].operands) {
        case 0:
            AS3_Tracer_PushNewOpCode(tr, op);
            break;
        case 1:
            AS3_Tracer_PushNewOpCode_3(tr, op, AS3_Abc_ReadU30(code, cp));
            break;
        case 2: {
            int a = AS3_Abc_ReadU30(code, cp);
            int b = AS3_Abc_ReadU30(code, cp);
            AS3_Tracer_PushNewOpCode_2(tr, op, a, b);
            break;
        }
        default: {
            VM* vm = tr->file->cls->vm;
            AS3_VM_ThrowErrorInternal(vm, VM_Error_ctor(1001, vm), &AS3_fl_VerifyErrorTI);
            break;
        }
        }
        break;
    }
}

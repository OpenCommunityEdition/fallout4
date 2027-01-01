#pragma once
#include <string.h>
#include <xmmintrin.h>
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/as3_value.h"

// What the sources of the combined object for ActionScript 3 define of Value, and what the compiler puts inline there.

namespace Scaleform {

namespace GFx {

namespace AS3 {

inline void Value::AddRefInternal() const {
    switch (GetKind()) {
    case kString:
        AddRefString();
        break;
    case kNamespace:
    case kObject:
    case kClass:
    case kFunction:
    case kThunkFunction:
        if (value.VS._1.VObj)
            value.VS._1.VObj->AddRef();
        break;
    case kThunkClosure:
    case kVTableIndClosure:
        if (value.VS._2.VObj)
            value.VS._2.VObj->AddRef();
        break;
    default:
        break;
    }
}

inline void Value::AddRefWeakRef() const { Bonus.pWeakProxy->AddRef(); }

inline void Value::ReleaseWeakRef() {
    Bonus.pWeakProxy->Release();
    Bonus.pWeakProxy = NULL;
    value.VS._1.VStr = NULL;
    value.VS._2.VObj = NULL;
    Flags &= ~(kindMask | weakRefMask);
}

// The bytes are copied as they are, the references with them.
inline void Value::AssignUnsafe(const Value &v) {
    if (this != &v) {
        _mm_prefetch(reinterpret_cast<const char *>(&v), _MM_HINT_T1);
        memcpy(this, &v, sizeof(Value));
        AddRef();
    }
}

inline CheckResult Value::ToNumberValue() {
    CheckResult result(true);
    double r;
    if (Convert2NumberInline(r))
        SetNumber(r);
    else
        result = false;
    return result;
}

inline CheckResult Value::ToInt32Value() {
    SInt32 r;
    if (!Convert2Int32(r))
        return false;
    SetSInt32(r);
    return true;
}

inline CheckResult Value::ToUInt32Value() {
    UInt32 r;
    if (!Convert2UInt32(r))
        return false;
    SetUInt32(r);
    return true;
}

inline void Value::AssignUnsafe(const ASString &v) {
    if (v.IsNull())
        SetNullUnsafe();
    else {
        SetKind(kString);
        value = v.GetNode();
        AddRefString();
    }
}

inline void Value::AssignUnsafe(ASStringNode *v) {
    value = v;
    if (!v || v->IsNull())
        SetNullUnsafe();
    else {
        SetKind(kString);
        v->AddRef();
    }
}

inline void Value::AssignUnsafe(Object *v) {
    SetKind(kObject);
    value = v;
    if (v)
        v->AddRef();
}

inline void Value::PickUnsafe(Object *v) {
    SetKind(kObject);
    value = v;
}

inline void Value::AssignUnsafe(Class *v) {
    SetKind(kClass);
    value = v;
    if (v)
        v->AddRef();
}

inline void Value::PickUnsafe(Class *v) {
    SetKind(kClass);
    value = v;
}

inline void Value::Assign(const ASString &v) {
    Release();
    AssignUnsafe(v);
}

inline void Value::Assign(ASStringNode *v) {
    Release();
    AssignUnsafe(v);
}

inline void Value::Assign(Object *v) {
    Release();
    AssignUnsafe(v);
}

inline void Value::Assign(Class *v) {
    Release();
    AssignUnsafe(v);
}

inline void Value::PickUnsafe(Value &v) {
    _mm_prefetch(reinterpret_cast<const char *>(&v), _MM_HINT_T1);
    memcpy(this, &v, sizeof(Value));
    v.SetFlags(kUndefined);
}

inline void Value::Pick(Value &v) {
    Release();
    PickUnsafe(v);
}

inline void Value::Pick(Object *v) {
    Release();
    PickUnsafe(v);
}

inline void Value::Pick(Class *v) {
    Release();
    PickUnsafe(v);
}

inline void Value::Swap(Value &other) {
    const unsigned long flags = other.Flags;
    const Extra bonus = other.Bonus;
    const VU v = other.value;
    other.Flags = Flags;
    other.Bonus = Bonus;
    other.value = value;
    Flags = flags;
    Bonus = bonus;
    value = v;
}

inline void STPtr::AddRef() const {
    if (pObject)
        GetRawAddr()->AddRef();
}

// A pointer that the collector has marked with bit 0 loses only the mark.
inline void STPtr::Release() const {
    if (pObject) {
        GASRefCountBase *ptr = GetAddrNoTag();
        if (UPInt(ptr) & 1)
            pObject = reinterpret_cast<GASRefCountBase *>(UPInt(ptr) - 1 + GetObjectTag(UPInt(pObject)));
        else
            ptr->Release();
    }
}

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform

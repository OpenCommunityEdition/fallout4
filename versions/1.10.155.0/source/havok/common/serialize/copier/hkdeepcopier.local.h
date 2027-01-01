#pragma once

class hkClass;
class hkTypeInfo;

namespace `anonymous-namespace' {

struct Copy {
    Copy();
    Copy(int, void *, const hkClass *);
    int copyOffset;  // 0x0
    void * original;  // 0x8
    const hkClass * klass;  // 0x10
};

struct TypeInfoStore {
    const hkTypeInfo * m_typeInfo;  // 0x0
    void * m_pointer;  // 0x8
};

}  // namespace `anonymous-namespace'

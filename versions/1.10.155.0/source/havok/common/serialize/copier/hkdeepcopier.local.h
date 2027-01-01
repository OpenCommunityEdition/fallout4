#pragma once

class hkClass;
class hkTypeInfo;

namespace  {

struct Copy {
    Copy();
    Copy(int, void *, const hkClass *);
    int copyOffset;
    void *original;
    const hkClass *klass;
};

struct TypeInfoStore {
    const hkTypeInfo *m_typeInfo;
    void *m_pointer;
};

}  // namespace

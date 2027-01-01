#pragma once
#include "havok/script/vm/virtualmachine/visitors/heapvisitor.h"

namespace hkbInternal { struct HksFile; struct lua_State; }
namespace hkbInternal { namespace hks { struct HashTable; struct HksClosure; struct Method; struct UserData; struct cclosure; }}

namespace hkbInternal {

namespace hks {

class HeapVisualizer : public hkbInternal::hks::Visitor {
public:
    HeapVisualizer(hkbInternal::lua_State *, const char *);
    virtual ~HeapVisualizer();
protected:
    virtual void pre(hkbInternal::hks::Method *);
    virtual void pre(hkbInternal::hks::HksClosure *);
    virtual void pre(hkbInternal::hks::cclosure *);
    virtual void pre(hkbInternal::hks::UserData *);
    virtual void pre(hkbInternal::hks::HashTable *);
    virtual void pre(hkbInternal::lua_State *);
private:
    void write(const char *, ...);
    void print_object_start(void *, const char *);
    void print_field_link(int, void *, bool);
    void print_link(void *, const char *);
    void print_label(const char *);
    hkbInternal::HksFile * m_file;  // 0x18
    hkbInternal::lua_State * m_root;  // 0x20
};

}  // namespace hks

}  // namespace hkbInternal

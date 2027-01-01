#pragma once

namespace hkbInternal { struct HksFile; struct lua_State; }

namespace hkbInternal {

namespace LuaPlus {

class LuaStateOutFile {
public:
    virtual ~LuaStateOutFile();
    virtual bool Open(hkbInternal::lua_State *, const char *);
    virtual void Close();
    virtual void Print(const char *, ...);
    LuaStateOutFile(hkbInternal::lua_State *, const char *);
    LuaStateOutFile();
    bool Assign(hkbInternal::HksFile *);
    void Indent(unsigned int);
protected:
    hkbInternal::HksFile * m_file;  // 0x8
    bool m_fileOwner;  // 0x10
};

}  // namespace LuaPlus

}  // namespace hkbInternal

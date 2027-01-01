#pragma once

namespace BSResource { class NameContext; }

namespace BSResource {

class NameContext {
    NameContext();
    NameContext(const BSResource::NameContext &);
public:
    NameContext(const char * apNameText, const char * apPrefix);
    const char * QName() const;
protected:
    ~NameContext();
private:
    BSResource::NameContext & operator=(const BSResource::NameContext &);
    char cBuff[260];  // 0x0
    const char * pName;  // 0x108
};

}  // namespace BSResource

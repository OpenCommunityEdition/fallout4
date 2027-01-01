#pragma once

namespace bnet { class Gateway; }

namespace bnet {

class Gateway {
public:
    enum Environment : unsigned char {
        Dev,
        Testing,
        Integration,
        Staging,
        CertB,
        Live,
        LoadTest,
        LoadTest2,
        Count,
    };
    Gateway(const char *);
    Gateway(bnet::Gateway::Environment);
    const char * Url() const;
    const char * Name() const;
    static const char * GetName(bnet::Gateway::Environment);
    const char * NotificationUrl() const;
    bnet::Gateway::Environment GetEnvironment() const;
private:
    bnet::Gateway & operator=(const bnet::Gateway &);
    bnet::Gateway::Environment m_target;  // 0x0
};

}  // namespace bnet

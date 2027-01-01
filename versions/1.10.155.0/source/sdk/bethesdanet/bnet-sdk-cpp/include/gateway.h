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
    Gateway(Gateway::Environment);
    const char *Url() const;
    const char *Name() const;
    static const char *GetName(Gateway::Environment);
    const char *NotificationUrl() const;
    Gateway::Environment GetEnvironment() const;
private:
    Gateway &operator=(const Gateway &);
    Gateway::Environment m_target;
};

}  // namespace bnet

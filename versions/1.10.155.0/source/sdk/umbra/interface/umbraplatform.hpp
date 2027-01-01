#pragma once

namespace Umbra { class Allocator; class LicenseKey; class Logger; }

namespace Umbra {

class Allocator {
public:
    virtual ~Allocator();
    virtual void * allocate(unsigned __int64, const char *) = 0;
    virtual void deallocate(void *) = 0;
};

class Logger {
public:
    enum Level {
        LEVEL_DEBUG,
        LEVEL_INFO,
        LEVEL_WARNING,
        LEVEL_ERROR,
    };
    virtual ~Logger();
    virtual void log(Umbra::Logger::Level, const char *) = 0;
};

class LicenseKey {
public:
    virtual ~LicenseKey();
    virtual void readKey(char *) = 0;
};

class InputStream {
public:
    virtual ~InputStream();
    virtual unsigned int read(void *, unsigned int) = 0;
};

class OutputStream {
public:
    virtual ~OutputStream();
    virtual unsigned int write(const void *, unsigned int) = 0;
};

struct PlatformServices {
    PlatformServices(Umbra::Allocator *, Umbra::Logger *, Umbra::LicenseKey *);
    Umbra::Allocator * allocator;  // 0x0
    Umbra::Logger * logger;  // 0x8
    Umbra::LicenseKey * licenseKey;  // 0x10
};

}  // namespace Umbra

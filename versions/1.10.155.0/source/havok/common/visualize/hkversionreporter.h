#pragma once

class hkDisplaySerializeIStream;
class hkStreamReader;
class hkStreamWriter;
class hkStringPtr;
struct hkResult;

class hkVersionReporter {
public:
    static hkResult sendVersionInformation(hkStreamWriter *);
    static hkResult sendStructureLayout(hkStreamWriter *);
    static hkResult receiveVersionInformation(hkDisplaySerializeIStream &, int &, int &, hkStringPtr &, hkStringPtr &);
    static hkResult receiveVersionInformation(hkStreamReader *, int &, int &, hkStringPtr &, hkStringPtr &);
    static int m_protocolVersion;
    static int m_protocolMinimumCompatible;
};

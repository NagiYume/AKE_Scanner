#include "PassportResult.hpp"
#include <iostream>

int main()
{
    using enum ScanRet;
    const struct Case
    {
        long status;
        std::string_view body;
        ScanRet scan;
        ScanRet confirm;
    } cases[] = {
        { 200, R"({"retcode":0,"data":{"app_name":"test"}})", SUCCESS, SUCCESS },
        { 200, R"({"retcode":0,"data":null})", SUCCESS, SUCCESS },
        { 200, R"({"retcode":-100})", LOGIN_EXPIRED, LOGIN_EXPIRED },
        { 200, R"({"retcode":-464})", CLIENT_UPDATE_REQUIRED, CLIENT_UPDATE_REQUIRED },
        { 200, R"({"retcode":-999})", FAILURE_1, FAILURE_2 },
        { 0, "", LOGIN_NETWORK_ERROR, LOGIN_NETWORK_ERROR },
        { 503, R"({"retcode":0})", LOGIN_RESPONSE_ERROR, LOGIN_RESPONSE_ERROR },
        { 200, "<html>", LOGIN_RESPONSE_ERROR, LOGIN_RESPONSE_ERROR },
        { 200, "{}", LOGIN_RESPONSE_ERROR, LOGIN_RESPONSE_ERROR },
        { 200, R"({"retcode":"0"})", LOGIN_RESPONSE_ERROR, LOGIN_RESPONSE_ERROR },
        { 200, R"({"retcode":false})", LOGIN_RESPONSE_ERROR, LOGIN_RESPONSE_ERROR }
    };
    for (const auto& c : cases)
    {
        if (PassportResult(c.status, c.body, false) != c.scan ||
            PassportResult(c.status, c.body, true) != c.confirm)
        {
            std::cerr << "Unexpected result for HTTP " << c.status << " " << c.body << '\n';
            return 1;
        }
    }
    return 0;
}

#pragma once

#include <nlohmann/json.hpp>
#include "ApiDefs.hpp"

// Only the login service can determine whether the stored session is still valid.
inline ScanRet PassportResult(long httpStatus, std::string_view body, bool confirm)
{
    if (httpStatus == 0)
        return ScanRet::LOGIN_NETWORK_ERROR;
    if (httpStatus < 200 || httpStatus >= 300)
        return ScanRet::LOGIN_RESPONSE_ERROR;

    const auto json = nlohmann::json::parse(body, nullptr, false);
    const auto code = json.find("retcode");
    if (code == json.end() || !code->is_number_integer())
        return ScanRet::LOGIN_RESPONSE_ERROR;
    if (*code == 0)
        return ScanRet::SUCCESS;
    if (*code == -100)
        return ScanRet::LOGIN_EXPIRED;
    if (*code == -464)
        return ScanRet::CLIENT_UPDATE_REQUIRED;
    return confirm ? ScanRet::FAILURE_2 : ScanRet::FAILURE_1;
}

#include "NIMClient.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <sstream>
#include <string>
#include <iostream>

#ifdef _WIN32
#  ifndef WIN32_LEAN_AND_MEAN
#    define WIN32_LEAN_AND_MEAN
#  endif
#  include <windows.h>
#  include <winhttp.h>
#  pragma comment(lib, "winhttp.lib")
#else
#  include <sys/socket.h>
#  include <netdb.h>
#  include <unistd.h>
#  include <netinet/in.h>
#  include <arpa/inet.h>
#endif

namespace nim {

// ---------------------------------------------------------------------------
// tiny JSON helpers (escape/unescape only what we need)
// ---------------------------------------------------------------------------

static std::string jsonEscape(const std::string& s) {
    std::string out;
    out.reserve(s.size() + 8);
    for (char c : s) {
        switch (c) {
            case '"':  out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\b': out += "\\b"; break;
            case '\f': out += "\\f"; break;
            case '\n': out += "\\n"; break;
            case '\r': out += "\\r"; break;
            case '\t': out += "\\t"; break;
            default:
                if (static_cast<unsigned char>(c) < 0x20) {
                    char buf[8];
                    std::snprintf(buf, sizeof(buf), "\\u%04x", c);
                    out += buf;
                } else {
                    out += c;
                }
                break;
        }
    }
    return out;
}

static std::string jsonNumber(double v) {
    std::ostringstream os;
    os.precision(6);
    os << std::fixed << v;
    std::string s = os.str();
    // trim trailing zeros
    if (s.find('.') != std::string::npos) {
        s.erase(s.find_last_not_of('0') + 1, std::string::npos);
        if (s.back() == '.') s.pop_back();
    }
    return s;
}

// ---------------------------------------------------------------------------
// HttpClient implementation
// ---------------------------------------------------------------------------

#ifdef _WIN32

HttpClient::HttpClient(const ClientConfig& cfg) : m_cfg(cfg) {}

HttpClient::Response HttpClient::postJson(const std::string& path,
                                          const std::string& jsonBody,
                                          const std::multimap<std::string, std::string>& extraHeaders) {
    Response resp;

    // Parse the target URL.
    std::string url = m_cfg.baseUrl;
    if (!url.empty() && url.back() == '/') url.pop_back();
    url += path;

    // Very small URL splitter: scheme://host:port/path
    std::string scheme = "https";
    std::string host;
    std::string port;
    std::string urlPath = "/";

    size_t schemePos = url.find("://");
    if (schemePos != std::string::npos) {
        scheme = url.substr(0, schemePos);
        size_t restStart = schemePos + 3;
        size_t slashPos = url.find('/', restStart);
        if (slashPos != std::string::npos) {
            host = url.substr(restStart, slashPos - restStart);
            urlPath = url.substr(slashPos);
        } else {
            host = url.substr(restStart);
        }
    } else {
        host = url;
    }

    size_t colonPos = host.find(':');
    if (colonPos != std::string::npos) {
        port = host.substr(colonPos + 1);
        host = host.substr(0, colonPos);
    } else {
        port = (scheme == "https") ? "443" : "80";
    }

    DWORD schemeFlag = (scheme == "https") ? WINHTTP_FLAG_SECURE : 0;

    HINTERNET hSession = WinHttpOpen(L"nim-level-builder/1.0",
                                     WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
                                     WINHTTP_NO_PROXY_NAME,
                                     WINHTTP_NO_PROXY_BYPASS, 0);
    if (!hSession) {
        resp.error = "WinHttpOpen failed";
        return resp;
    }

    DWORD connectTimeout = m_cfg.timeoutMs;
    DWORD sendTimeout = m_cfg.timeoutMs;
    DWORD receiveTimeout = m_cfg.timeoutMs;
    WinHttpSetTimeouts(hSession, connectTimeout, connectTimeout, sendTimeout, receiveTimeout);

    // Convert host and path to wide strings.
    auto toWide = [](const std::string& s) -> std::wstring {
        int len = MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), nullptr, 0);
        std::wstring w(len, L'\0');
        MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), &w[0], len);
        return w;
    };

    HINTERNET hConnect = WinHttpConnect(hSession, toWide(host).c_str(),
                                        std::stoi(port), 0);
    if (!hConnect) {
        resp.error = "WinHttpConnect failed";
        WinHttpCloseHandle(hSession);
        return resp;
    }

    DWORD openFlags = schemeFlag | WINHTTP_FLAG_REFRESH;
    HINTERNET hRequest = WinHttpOpenRequest(hConnect, L"POST", toWide(urlPath).c_str(),
                                            nullptr, WINHTTP_NO_REFERER,
                                            WINHTTP_DEFAULT_ACCEPT_TYPES, openFlags);
    if (!hRequest) {
        resp.error = "WinHttpOpenRequest failed";
        WinHttpCloseHandle(hConnect);
        WinHttpCloseHandle(hSession);
        return resp;
    }

    // Build headers.
    std::wstring headers = L"Content-Type: application/json\r\n";
    if (!m_cfg.apiKey.empty()) {
        headers += L"Authorization: Bearer " + toWide(m_cfg.apiKey) + L"\r\n";
    }
    for (const auto& [k, v] : extraHeaders) {
        headers += toWide(k) + L": " + toWide(v) + L"\r\n";
    }

    if (!WinHttpSendRequest(hRequest, headers.c_str(), (DWORD)headers.size(),
                            (LPVOID)jsonBody.data(), (DWORD)jsonBody.size(),
                            (DWORD)jsonBody.size(), 0)) {
        resp.error = "WinHttpSendRequest failed";
        WinHttpCloseHandle(hRequest);
        WinHttpCloseHandle(hConnect);
        WinHttpCloseHandle(hSession);
        return resp;
    }

    if (!WinHttpReceiveResponse(hRequest, nullptr)) {
        resp.error = "WinHttpReceiveResponse failed";
        WinHttpCloseHandle(hRequest);
        WinHttpCloseHandle(hConnect);
        WinHttpCloseHandle(hSession);
        return resp;
    }

    // Status code.
    DWORD statusCode = 0;
    DWORD statusSize = sizeof(statusCode);
    WinHttpQueryHeaders(hRequest, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                        WINHTTP_HEADER_NAME_BY_INDEX, &statusCode, &statusSize, nullptr);
    resp.statusCode = (long)statusCode;

    // Read body.
    char buffer[4096];
    DWORD read = 0;
    while (WinHttpReadData(hRequest, buffer, sizeof(buffer), &read) && read > 0) {
        resp.body.append(buffer, read);
    }

    WinHttpCloseHandle(hRequest);
    WinHttpCloseHandle(hConnect);
    WinHttpCloseHandle(hSession);
    return resp;
}

#else

HttpClient::HttpClient(const ClientConfig& cfg) : m_cfg(cfg) {}

HttpClient::Response HttpClient::postJson(const std::string& path,
                                          const std::string& jsonBody,
                                          const std::multimap<std::string, std::string>& extraHeaders) {
    Response resp;
    resp.error = "HTTP client not implemented on this platform (use Windows/WinHTTP)";
    return resp;
}

#endif

// ---------------------------------------------------------------------------
// NIMClient implementation
// ---------------------------------------------------------------------------

NIMClient::NIMClient(const ClientConfig& cfg) : m_cfg(cfg), m_http(cfg) {
    m_cfg.selfHosted = m_cfg.baseUrl.find("api.nvidia.com") == std::string::npos;
    if (m_cfg.endpoint.empty()) {
        m_cfg.endpoint = m_cfg.selfHosted ? "/v1/infer" : "/v1/chat/completions";
    }
}

void NIMClient::setApiKey(std::string key) { m_cfg.apiKey = std::move(key); }
void NIMClient::setBaseUrl(std::string url) { m_cfg.baseUrl = std::move(url); }
void NIMClient::setModel(std::string model) { m_cfg.model = std::move(model); }

CompletionResult NIMClient::chat(const std::vector<ChatMessage>& messages,
                                 int maxTokens,
                                 double temperature) {
    CompletionResult result;

    std::ostringstream body;
    body << "{";
    body << "\"model\":\"" << jsonEscape(m_cfg.model) << "\",";
    body << "\"messages\":[";
    for (size_t i = 0; i < messages.size(); ++i) {
        if (i) body << ",";
        body << "{\"role\":\"" << jsonEscape(messages[i].role) << "\",";
        body << "\"content\":\"" << jsonEscape(messages[i].content) << "\"}";
    }
    body << "],";
    body << "\"max_tokens\":" << maxTokens << ",";
    body << "\"temperature\":" << jsonNumber(temperature) << ",";
    body << "\"stream\":false";
    body << "}";

    auto resp = m_http.postJson(m_cfg.endpoint, body.str());

    if (resp.statusCode == 0 && !resp.error.empty()) {
        result.error = resp.error;
        result.ok = false;
        return result;
    }

    return parseCompletion(resp.body);
}

CompletionResult NIMClient::generateLevelDesign(const std::string& prompt,
                                                int maxTokens,
                                                double temperature) {
    std::vector<ChatMessage> messages;
    messages.push_back({
        "system",
        "You are an expert Geometry Dash level designer. "
        "The user will describe a level they want. "
        "Return a concise level design as a JSON object with these keys:\n"
        "  - name: level name (string)\n"
        "  - description: short description (string)\n"
        "  - objects: array of objects, each with:\n"
        "      id: GD object id (int), x: x position (int), y: y position (int),\n"
        "      rotation: rotation (int), scale: scale (int, default 1),\n"
        "      color1: primary color id (int), color2: secondary color id (int)\n"
        "  - triggers: optional array of triggers with id, x, y, and targetGroup (int)\n"
        "Use common Geometry Dash object ids (e.g. 1 = full block, 1471 = spike, "
        "1634 = jump pad, 1086 = gravity portal, etc.). Keep positions within "
        "a reasonable build area (x: -200..2000, y: -200..600). "
        "Output ONLY the JSON object, no markdown fences, no extra text."
    });
    messages.push_back({"user", prompt});

    return chat(messages, maxTokens, temperature);
}

// Very small JSON parser for the completion response. We only need:
//   choices[0].message.content   (OpenAI-compatible)
//   or   choices[0].text         (completions)
//   or   text / generated_text   (some NIM endpoints)
// and an optional error field.
CompletionResult NIMClient::parseCompletion(const std::string& body) {
    CompletionResult result;

    // Find "choices" array.
    size_t choicesPos = body.find("\"choices\"");
    if (choicesPos != std::string::npos) {
        size_t arrStart = body.find('[', choicesPos);
        size_t arrEnd = body.find(']', arrStart);
        if (arrStart != std::string::npos && arrEnd != std::string::npos) {
            std::string arr = body.substr(arrStart, arrEnd - arrStart + 1);
            // Look for "content":"..." inside the first choice.
            size_t contentKey = arr.find("\"content\"");
            if (contentKey != std::string::npos) {
                size_t colon = arr.find(':', contentKey);
                size_t qStart = arr.find('"', colon + 1);
                if (qStart != std::string::npos) {
                    size_t qEnd = arr.find('"', qStart + 1);
                    if (qEnd != std::string::npos) {
                        result.text = arr.substr(qStart + 1, qEnd - qStart - 1);
                    }
                }
            }
            // Fallback: "text":"..."
            if (result.text.empty()) {
                size_t textKey = arr.find("\"text\"");
                if (textKey != std::string::npos) {
                    size_t colon = arr.find(':', textKey);
                    size_t qStart = arr.find('"', colon + 1);
                    if (qStart != std::string::npos) {
                        size_t qEnd = arr.find('"', qStart + 1);
                        if (qEnd != std::string::npos) {
                            result.text = arr.substr(qStart + 1, qEnd - qStart - 1);
                        }
                    }
                }
            }
        }
    }

    // If still empty, try top-level "text" or "generated_text".
    if (result.text.empty()) {
        for (const char* key : {"\"text\"", "\"generated_text\"", "\"output\""}) {
            size_t k = body.find(key);
            if (k != std::string::npos) {
                size_t colon = body.find(':', k);
                size_t qStart = body.find('"', colon + 1);
                if (qStart != std::string::npos) {
                    size_t qEnd = body.find('"', qStart + 1);
                    if (qEnd != std::string::npos) {
                        result.text = body.substr(qStart + 1, qEnd - qStart - 1);
                        break;
                    }
                }
            }
        }
    }

    // Error detection.
    size_t errKey = body.find("\"error\"");
    if (errKey != std::string::npos) {
        size_t colon = body.find(':', errKey);
        size_t qStart = body.find('"', colon + 1);
        if (qStart != std::string::npos) {
            size_t qEnd = body.find('"', qStart + 1);
            if (qEnd != std::string::npos) {
                result.error = body.substr(qStart + 1, qEnd - qStart - 1);
                result.ok = false;
                result.finishReason = 2;
                return result;
            }
        }
    }

    if (result.text.empty()) {
        result.error = "No text found in NIM response";
        result.ok = false;
        result.finishReason = 2;
        return result;
    }

    result.model = m_cfg.model;
    result.ok = true;
    result.finishReason = 0;
    return result;
}

} // namespace nim

#include "NIMClient.h"
#include <Geode/Geode.hpp>

using namespace geode;

namespace nim {

NIMClient::NIMClient(const ClientConfig& cfg) : m_cfg(cfg), m_http(cfg) {
    m_cfg.selfHosted = m_cfg.baseUrl.find("api.nvidia.com") == std::string::npos;
    if (m_cfg.endpoint.empty()) {
        m_cfg.endpoint = m_cfg.selfHosted ? "/v1/infer" : "/v1/chat/completions";
    }
}

void NIMClient::setApiKey(std::string key) { m_cfg.apiKey = std::move(key); }
void NIMClient::setBaseUrl(std::string url) { m_cfg.baseUrl = std::move(url); }
void NIMClient::setModel(std::string model) { m_cfg.model = std::move(model); }

CompletionResult NIMClient::generateLevelDesign(const std::string& prompt, int maxTokens, double temperature) {
    CompletionResult result;

    // Build JSON payload
    std::string body = "{\"model\":\"" + jsonEscape(m_cfg.model) + "\",";
    body += "\"messages\":[{\"role\":\"user\",\"content\":\"" + jsonEscape(prompt) + "\"}],";
    body += "\"max_tokens\":" + std::to_string(maxTokens) + ",";
    body += "\"temperature\":1.0,\"stream\":false}";

    // Send HTTP request
    auto resp = m_http.postJson(m_cfg.endpoint, body.str());

    if (resp.statusCode == 0 && !resp.error.empty()) {
        result.error = resp.error;
        result.ok = false;
        return result;
    }

    return parseCompletion(resp.body);
}

CompletionResult NIMClient::parseCompletion(const std::string& body) {
    CompletionResult result;

    // Very simple JSON parser - find "content":"..." in choices[0]
    size_t pos = body.find("\"content\"");
    if (pos != std::string::npos) {
        size_t colon = body.find(':', pos);
        size_t qStart = body.find('"', colon + 1);
        if (qStart != std::string::npos) {
            size_t qEnd = body.find('"', qStart + 1);
            if (qEnd != std::string::npos) {
                result.text = body.substr(qStart + 1, qEnd - qStart - 1);
            }
        }
    }

    if (result.text.empty()) {
        result.error = "No text found in NIM response";
        result.ok = false;
        return result;
    }

    result.model = m_cfg.model;
    result.ok = true;
    result.finishReason = 0;
    return result;
}

std::string nim::NIMClient::jsonEscape(const std::string& s) {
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

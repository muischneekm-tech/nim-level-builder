#include "LevelBuilder.h"

#include <cctype>
#include <cstdlib>
#include <sstream>

// ---------------------------------------------------------------------------
// Minimal JSON parser (subset sufficient for NIM's level design output)
// ---------------------------------------------------------------------------

namespace {

enum class JsonType { Null, Bool, Number, String, Array, Object };

struct JsonValue {
    JsonType type = JsonType::Null;
    bool boolean = false;
    double number = 0;
    std::string str;
    std::vector<JsonValue> array;
    std::vector<std::pair<std::string, JsonValue>> object;
};

class JsonParser {
public:
    explicit JsonParser(std::string const& text) : m_text(text), m_pos(0) {}

    JsonValue parse() {
        skipWs();
        JsonValue v = parseValue();
        skipWs();
        return v;
    }

private:
    std::string const& m_text;
    size_t m_pos;

    void skipWs() {
        while (m_pos < m_text.size() &&
               (m_text[m_pos] == ' ' || m_text[m_pos] == '\t' ||
                m_text[m_pos] == '\n' || m_text[m_pos] == '\r')) {
            ++m_pos;
        }
    }

    char peek() {
        return (m_pos < m_text.size()) ? m_text[m_pos] : '\0';
    }

    char next() {
        return (m_pos < m_text.size()) ? m_text[m_pos++] : '\0';
    }

    bool expect(char c) {
        skipWs();
        if (peek() == c) { next(); return true; }
        return false;
    }

    JsonValue parseValue() {
        skipWs();
        char c = peek();
        if (c == '{') return parseObject();
        if (c == '[') return parseArray();
        if (c == '"') { JsonValue v; v.type = JsonType::String; v.str = parseString(); return v; }
        if (c == 't' || c == 'f') { JsonValue v; v.type = JsonType::Bool; v.boolean = parseBool(); return v; }
        if (c == 'n') { parseLiteral("null"); JsonValue v; v.type = JsonType::Null; return v; }
        if (c == '-' || (c >= '0' && c <= '9')) { JsonValue v; v.type = JsonType::Number; v.number = parseNumber(); return v; }
        JsonValue v;
        return v;
    }

    JsonValue parseObject() {
        JsonValue v; v.type = JsonType::Object;
        next(); // {
        skipWs();
        if (peek() == '}') { next(); return v; }
        while (true) {
            skipWs();
            if (peek() != '"') break;
            std::string key = parseString();
            skipWs();
            expect(':');
            JsonValue val = parseValue();
            v.object.emplace_back(key, val);
            skipWs();
            if (peek() == ',') { next(); continue; }
            if (peek() == '}') { next(); break; }
            break;
        }
        return v;
    }

    JsonValue parseArray() {
        JsonValue v; v.type = JsonType::Array;
        next(); // [
        skipWs();
        if (peek() == ']') { next(); return v; }
        while (true) {
            v.array.push_back(parseValue());
            skipWs();
            if (peek() == ',') { next(); continue; }
            if (peek() == ']') { next(); break; }
            break;
        }
        return v;
    }

    std::string parseString() {
        std::string out;
        next(); // opening "
        while (m_pos < m_text.size()) {
            char c = next();
            if (c == '"') break;
            if (c == '\\') {
                char e = next();
                switch (e) {
                    case '"': out += '"'; break;
                    case '\\': out += '\\'; break;
                    case '/': out += '/'; break;
                    case 'b': out += '\b'; break;
                    case 'f': out += '\f'; break;
                    case 'n': out += '\n'; break;
                    case 'r': out += '\r'; break;
                    case 't': out += '\t'; break;
                    case 'u': {
                        unsigned int cp = 0;
                        for (int i = 0; i < 4; ++i) {
                            char h = next();
                            cp *= 16;
                            if (h >= '0' && h <= '9') cp += h - '0';
                            else if (h >= 'a' && h <= 'f') cp += h - 'a' + 10;
                            else if (h >= 'A' && h <= 'F') cp += h - 'A' + 10;
                        }
                        if (cp < 0x80) out += (char)cp;
                        else if (cp < 0x800) { out += (char)(0xC0 | (cp >> 6)); out += (char)(0x80 | (cp & 0x3F)); }
                        else { out += (char)(0xE0 | (cp >> 12)); out += (char)(0x80 | ((cp >> 6) & 0x3F)); out += (char)(0x80 | (cp & 0x3F)); }
                        break;
                    }
                    default: out += e; break;
                }
            } else {
                out += c;
            }
        }
        return out;
    }

    bool parseBool() {
        if (m_text.compare(m_pos, 4, "true") == 0) { m_pos += 4; return true; }
        if (m_text.compare(m_pos, 5, "false") == 0) { m_pos += 5; return false; }
        return false;
    }

    void parseLiteral(std::string const& lit) {
        m_text.compare(m_pos, lit.size(), lit); // no-op check; caller trusts
        m_pos += lit.size();
    }

    double parseNumber() {
        size_t start = m_pos;
        if (peek() == '-') next();
        while (m_pos < m_text.size() &&
               ((m_text[m_pos] >= '0' && m_text[m_pos] <= '9') ||
                m_text[m_pos] == '.' || m_text[m_pos] == 'e' ||
                m_text[m_pos] == 'E' || m_text[m_pos] == '+' || m_text[m_pos] == '-')) {
            next();
        }
        std::string numStr = m_text.substr(start, m_pos - start);
        return std::strtod(numStr.c_str(), nullptr);
    }
};

std::optional<double> getNumber(JsonValue const& v, std::string const& key, double def = 0) {
    for (auto const& [k, val] : v.object) {
        if (k == key && val.type == JsonType::Number) return val.number;
    }
    return def;
}

std::optional<int> getInt(JsonValue const& v, std::string const& key, int def = 0) {
    auto d = getNumber(v, key, (double)def);
    return d ? (int)*d : def;
}

std::optional<std::string> getString(JsonValue const& v, std::string const& key) {
    for (auto const& [k, val] : v.object) {
        if (k == key && val.type == JsonType::String) return val.str;
    }
    return std::nullopt;
}

std::optional<JsonValue const*> getArray(JsonValue const& v, std::string const& key) {
    for (auto const& [k, val] : v.object) {
        if (k == key && val.type == JsonType::Array) return &val;
    }
    return std::nullopt;
}

} // namespace

// ---------------------------------------------------------------------------
// parseLevelDesign
// ---------------------------------------------------------------------------

std::optional<nim::LevelDesign> nim::parseLevelDesign(const std::string& jsonText) {
    // Strip markdown fences if present.
    std::string text = jsonText;
    auto fence = text.find("```");
    if (fence != std::string::npos) {
        size_t start = text.find('{', fence);
        size_t end = text.rfind('}');
        if (start != std::string::npos && end != std::string::npos && end > start) {
            text = text.substr(start, end - start + 1);
        }
    }

    JsonParser parser(text);
    JsonValue root = parser.parse();
    if (root.type != JsonType::Object) return std::nullopt;

    LevelDesign design;
    if (auto n = getString(root, "name")) design.name = *n;
    if (auto d = getString(root, "description")) design.description = *d;

    if (auto arr = getArray(root, "objects")) {
        for (auto const& obj : arr->array) {
            LevelObject o;
            if (auto i = getInt(obj, "id", 1)) o.id = *i;
            if (auto x = getInt(obj, "x", 0)) o.x = *x;
            if (auto y = getInt(obj, "y", 0)) o.y = *y;
            if (auto r = getInt(obj, "rotation", 0)) o.rotation = *r;
            if (auto s = getInt(obj, "scale", 1)) o.scale = *s;
            if (auto c1 = getInt(obj, "color1", 0)) o.color1 = *c1;
            if (auto c2 = getInt(obj, "color2", 0)) o.color2 = *c2;
            for (auto const& [k, val] : obj.object) {
                if (k == "flipped" && val.type == JsonType::Bool) o.flipped = val.boolean;
            }
            design.objects.push_back(o);
        }
    }

    if (auto arr = getArray(root, "triggers")) {
        for (auto const& tr : arr->array) {
            LevelTrigger t;
            if (auto i = getInt(tr, "id", 1001)) t.id = *i;
            if (auto x = getInt(tr, "x", 0)) t.x = *x;
            if (auto y = getInt(tr, "y", 0)) t.y = *y;
            if (auto g = getInt(tr, "targetGroup", 1)) t.targetGroup = *g;
            design.triggers.push_back(t);
        }
    }

    return design;
}

// ---------------------------------------------------------------------------
// applyToEditor
// ---------------------------------------------------------------------------

bool nim::applyToEditor(LevelDesign const& design) {
    using namespace geode;

    // Geometry Dash's live editor is exposed through EditorUI.
    auto* editor = EditorUI::get();
    if (!editor) {
        log::warn("nim-level-builder: no editor open");
        return false;
    }

    auto* level = editor->m_level;
    if (!level) {
        log::warn("nim-level-builder: no level loaded in editor");
        return false;
    }

    // Rename the level if NIM provided a name.
    if (!design.name.empty()) {
        level->m_levelName = design.name;
        if (!design.description.empty()) {
            level->m_description = design.description;
        }
    }

    bool anyAdded = false;

    // Helper to add a single game object to the editor.
    auto addObject = [&](LevelObject const& o) {
        auto* obj = GameObject::create(o.id);
        if (!obj) return;
        obj->setPosition({(float)o.x, (float)o.y});
        obj->setRotation((float)o.rotation);
        obj->setScale((float)o.scale);
        if (o.color1) obj->setColor1(o.color1);
        if (o.color2) obj->setColor2(o.color2);
        if (o.flipped) obj->flipX(true);

        // Add to the editor's object layer so it appears in the editor.
        editor->addObject(obj);
        anyAdded = true;
    };

    for (auto const& o : design.objects) addObject(o);

    // Triggers: in GD these are special objects (id 1001 etc.) with a target group.
    for (auto const& t : design.triggers) {
        auto* obj = GameObject::create(t.id);
        if (!obj) continue;
        obj->setPosition({(float)t.x, (float)t.y});
        obj->setTargetGroupID(t.targetGroup);
        editor->addObject(obj);
        anyAdded = true;
    }

    if (anyAdded) {
        editor->updateObjs();
        editor->refreshObjects();
    }

    return anyAdded;
}

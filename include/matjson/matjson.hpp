#pragma once

#include <string>
#include <map>
#include <vector>
#include <variant>
#include <memory>

namespace matjson {

enum class Type {
    Null,
    Bool,
    Int,
    Float,
    String,
    Array,
    Object
};

class Value {
public:
    Value() : m_type(Type::Null) {}
    Value(bool v) : m_type(Type::Bool), m_bool(v) {}
    Value(int v) : m_type(Type::Int), m_int(v) {}
    Value(double v) : m_type(Type::Float), m_float(v) {}
    Value(const char* v) : m_type(Type::String), m_string(v) {}
    Value(const std::string& v) : m_type(Type::String), m_string(v) {}

    Type type() const { return m_type; }
    bool isNull() const { return m_type == Type::Null; }
    bool isBool() const { return m_type == Type::Bool; }
    bool isInt() const { return m_type == Type::Int; }
    bool isFloat() const { return m_type == Type::Float; }
    bool isString() const { return m_type == Type::String; }
    bool isArray() const { return m_type == Type::Array; }
    bool isObject() const { return m_type == Type::Object; }

    bool asBool() const { return m_bool; }
    int asInt() const { return m_int; }
    double asFloat() const { return m_float; }
    const std::string& asString() const { return m_string; }
    const std::vector<Value>& asArray() const { return m_array; }
    const std::map<std::string, Value>& asObject() const { return m_object; }

    Value& operator[](const char* key) {
        m_type = Type::Object;
        return m_object[key];
    }
    Value& operator[](const std::string& key) {
        m_type = Type::Object;
        return m_object[key];
    }
    Value& operator[](int index) {
        m_type = Type::Array;
        if ((int)m_array.size() <= index)
            m_array.resize(index + 1);
        return m_array[index];
    }

    void push_back(const Value& v) {
        m_type = Type::Array;
        m_array.push_back(v);
    }

private:
    Type m_type;
    bool m_bool = false;
    int m_int = 0;
    double m_float = 0.0;
    std::string m_string;
    std::vector<Value> m_array;
    std::map<std::string, Value> m_object;
};

} // namespace matjson
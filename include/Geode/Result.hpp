#pragma once

namespace geode {

enum class ResultType {
    Ok,
    Err,
};

template<typename T>
class Result {
public:
    Result() : m_type(ResultType::Ok) {}
    Result(T value) : m_type(ResultType::Ok), m_value(value) {}
    Result(ResultType type) : m_type(type) {}

    bool isOk() const { return m_type == ResultType::Ok; }
    bool isErr() const { return m_type == ResultType::Err; }
    T& unwrap() { return m_value; }
    const T& unwrap() const { return m_value; }

private:
    ResultType m_type;
    T m_value;
};

template<>
class Result<void> {
public:
    Result() : m_type(ResultType::Ok) {}
    Result(ResultType type) : m_type(type) {}
    bool isOk() const { return m_type == ResultType::Ok; }
    bool isErr() const { return m_type == ResultType::Err; }

private:
    ResultType m_type;
};

} // namespace geode
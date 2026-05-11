#pragma once

#include <cmath>
#include <exception>
#include <functional>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace Catch {

struct TestCase {
    std::string name;
    std::function<void()> function;
};

inline std::vector<TestCase>& registry() {
    static std::vector<TestCase> tests;
    return tests;
}

struct Registrar {
    Registrar(const char* name, std::function<void()> function) {
        registry().push_back({name, std::move(function)});
    }
};

class Approx {
public:
    explicit Approx(double value) : m_value(value) {}

    Approx& margin(double margin) {
        m_margin = margin;
        return *this;
    }

    friend bool operator==(double lhs, const Approx& rhs) {
        return std::fabs(lhs - rhs.m_value) <= rhs.m_margin;
    }

    friend bool operator==(const Approx& lhs, double rhs) {
        return rhs == lhs;
    }

private:
    double m_value = 0.0;
    double m_margin = 0.000001;
};

inline int runTests() {
    int failed = 0;
    for (const TestCase& test : registry()) {
        try {
            test.function();
            std::cout << "[ OK ] " << test.name << '\n';
        } catch (const std::exception& exception) {
            ++failed;
            std::cerr << "[FAIL] " << test.name << ": " << exception.what() << '\n';
        } catch (...) {
            ++failed;
            std::cerr << "[FAIL] " << test.name << ": unknown exception\n";
        }
    }

    std::cout << registry().size() - failed << " passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}

} // namespace Catch

#define CATCH_CONCAT_INNER(a, b) a##b
#define CATCH_CONCAT(a, b) CATCH_CONCAT_INNER(a, b)

#define TEST_CASE(name) \
    static void CATCH_CONCAT(catch_test_, __LINE__)(); \
    static Catch::Registrar CATCH_CONCAT(catch_registrar_, __LINE__)(name, CATCH_CONCAT(catch_test_, __LINE__)); \
    static void CATCH_CONCAT(catch_test_, __LINE__)()

#define REQUIRE(expr) \
    do { \
        if (!(expr)) { \
            std::ostringstream catch_message; \
            catch_message << __FILE__ << ':' << __LINE__ << ": REQUIRE(" #expr ") failed"; \
            throw std::runtime_error(catch_message.str()); \
        } \
    } while (false)

#define REQUIRE_FALSE(expr) REQUIRE(!(expr))

#define REQUIRE_THROWS_AS(expr, exception_type) \
    do { \
        bool catch_thrown = false; \
        try { \
            (void)(expr); \
        } catch (const exception_type&) { \
            catch_thrown = true; \
        } \
        if (!catch_thrown) { \
            std::ostringstream catch_message; \
            catch_message << __FILE__ << ':' << __LINE__ << ": REQUIRE_THROWS_AS(" #expr ", " #exception_type ") failed"; \
            throw std::runtime_error(catch_message.str()); \
        } \
    } while (false)

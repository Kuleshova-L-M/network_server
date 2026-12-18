#include <UnitTest++/UnitTest++.h>
#include <UnitTest++/TestReporter.h>
#include <UnitTest++/UnitTest++.h>
#include <UnitTest++/TestReporter.h>
#include <algorithm>
#include <cstdio>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

#include "ConfigHandler.h"
#include "Logger.h"
#include "UserBase.h"
#include "Authenticator.h"
#include "DataProcessor.h"
#include "ServerException.h"

#define CHECK_EQUAL_STR(WS, RS) do { \
    std::string w = (WS); \
    std::string r = (RS); \
    CHECK(w.size() == r.size()); \
    CHECK_EQUAL(w, r); \
} while (0)

#define USERS_FILE        "unit_test_users.conf"
#define AUTH_USERS_FILE   "unit_test_auth_users.conf"
#define LOG_FILE_INFO     "unit_test_logger_info.log"
#define MISSING_FILE      "unit_test_no_such_file.conf"

class MinimalReporter : public UnitTest::TestReporter {
private:
    bool currentFailed = false;
    std::string failMsg;

    std::string formatName(const std::string& name) {
        if (name.find("Test_") == 0) {
            size_t p1 = name.find('_', 5);
            if (p1 != std::string::npos) {
                size_t p2 = name.find('_', p1 + 1);
                if (p2 != std::string::npos) {
                    size_t p3 = name.find('_', p2 + 1);
                    std::string n1 = name.substr(5, p1 - 5);
                    std::string n2 = name.substr(p1 + 1, p2 - p1 - 1);
                    std::string n3 = (p3 != std::string::npos)
                        ? name.substr(p2 + 1, p3 - p2 - 1)
                        : name.substr(p2 + 1);
                    return n1 + "." + n2 + "." + n3;
                }
                return name.substr(5, p1 - 5) + "." + name.substr(p1 + 1);
            }
        }
        return name;
    }

public:
    void ReportTestStart(UnitTest::TestDetails const&) override {
        currentFailed = false;
        failMsg.clear();
        std::cerr.flush();
        std::cout.flush();
    }

    void ReportFailure(UnitTest::TestDetails const&, char const* failure) override {
        currentFailed = true;
        failMsg = failure;
    }

    void ReportTestFinish(UnitTest::TestDetails const& test, float) override {
        std::string num = formatName(test.testName);
        std::cout << "Тест " << num << ": ";
        if (currentFailed) {
            std::cout << "НЕУДАЧА (" << failMsg << ")" << std::endl;
        } else {
            std::cout << "УСПЕХ" << std::endl;
        }
    }

    void ReportSummary(int totalTestCount, int failedTestCount, int, float) override {
        std::cout << "\n--------------------------------------------------\n";
        if (failedTestCount == 0) {
            std::cout << "ИТОГ: Все " << totalTestCount << " тестов пройдены!" << std::endl;
        } else {
            std::cout << "ИТОГ: " << failedTestCount << " из " << totalTestCount << " тестов провалены." << std::endl;
        }
    }
};

namespace {
    std::string readAll(const std::string& path) {
        std::ifstream f(path);
        std::ostringstream ss;
        ss << f.rdbuf();
        return ss.str();
    }

    bool parseArgs(ConfigHandler& c, const std::vector<std::string>& args) {
        std::vector<char*> argv;
        argv.reserve(args.size() + 1);
        for (const auto& s : args) {
            argv.push_back(const_cast<char*>(s.c_str()));
        }
        argv.push_back(nullptr);
        return c.parse(static_cast<int>(args.size()), argv.data());
    }
}

struct CfgDefault {
    ConfigHandler c;
    CfgDefault() { parseArgs(c, {"test"}); }
};

struct CfgShort {
    ConfigHandler c;
    bool ok;
    CfgShort() { ok = parseArgs(c, {"test", "-c", "users.txt", "-l", "my.log", "-p", "44444"}); }
};

struct CfgLong {
    ConfigHandler c;
    bool ok;
    CfgLong() { ok = parseArgs(c, {"test", "--config", "users2.txt", "--log", "my2.log", "--port", "55555"}); }
};

struct CfgHelpShort {
    ConfigHandler c;
    bool ok;
    CfgHelpShort() { ok = parseArgs(c, {"test", "-h"}); }
};

struct CfgHelpLong {
    ConfigHandler c;
    bool ok;
    CfgHelpLong() { ok = parseArgs(c, {"test", "--help"}); }
};

struct CfgUnknown {
    ConfigHandler c;
    bool ok;
    CfgUnknown() { ok = parseArgs(c, {"test", "--unknown-option"}); }
};

struct CfgBadPort {
    ConfigHandler c;
    bool ok;
    CfgBadPort() { ok = parseArgs(c, {"test", "-p", "70000"}); }
};

SUITE(ConfigHandlerTests) {
    TEST_FIXTURE(CfgDefault,   Test_1_1_1_DefaultsConfig)        { CHECK_EQUAL_STR("./vcalc.conf", c.getConfigFile()); }
    TEST_FIXTURE(CfgDefault,   Test_1_1_2_DefaultsLog)           { CHECK_EQUAL_STR("./vcalc.log",  c.getLogFile());    }
    TEST_FIXTURE(CfgDefault,   Test_1_1_3_DefaultsPort)          { CHECK_EQUAL(33333,              c.getPort());       }

    TEST_FIXTURE(CfgShort,     Test_1_2_1_ShortConfig)           { CHECK(ok); CHECK_EQUAL_STR("users.txt", c.getConfigFile()); }
    TEST_FIXTURE(CfgShort,     Test_1_2_2_ShortLog)              { CHECK(ok); CHECK_EQUAL_STR("my.log",    c.getLogFile());    }
    TEST_FIXTURE(CfgShort,     Test_1_2_3_ShortPort)             { CHECK(ok); CHECK_EQUAL(44444,           c.getPort());       }

    TEST_FIXTURE(CfgLong,      Test_1_3_1_LongConfig)            { CHECK(ok); CHECK_EQUAL_STR("users2.txt", c.getConfigFile()); }
    TEST_FIXTURE(CfgLong,      Test_1_3_2_LongLog)               { CHECK(ok); CHECK_EQUAL_STR("my2.log",    c.getLogFile());    }
    TEST_FIXTURE(CfgLong,      Test_1_3_3_LongPort)              { CHECK(ok); CHECK_EQUAL(55555,            c.getPort());       }

    TEST_FIXTURE(CfgHelpShort, Test_1_4_1_HelpShortReturnsFalse) { CHECK(!ok); }
    TEST_FIXTURE(CfgHelpLong,  Test_1_4_2_HelpLongReturnsFalse)  { CHECK(!ok); }

    TEST_FIXTURE(CfgUnknown,   Test_1_5_1_UnknownOptionFalse)    { CHECK(!ok); }
    TEST_FIXTURE(CfgBadPort,   Test_1_6_1_PortOutOfRangeFalse)   { CHECK(!ok); }
}

struct LoggerInfo {
    Logger log;
    LoggerInfo() : log(LOG_FILE_INFO) { std::remove(LOG_FILE_INFO); }
    ~LoggerInfo() { std::remove(LOG_FILE_INFO); }
};

struct LoggerAppend {
    LoggerInfo f;
    LoggerAppend() {
        f.log.write("one", false);
        f.log.write("two", true);
    }
};

SUITE(LoggerTests) {
    TEST_FIXTURE(LoggerInfo, Test_2_1_1_WritesInfo) {
        log.write("hello", false);
        std::string text = readAll(LOG_FILE_INFO);
        CHECK(text.find("[INFO] hello") != std::string::npos);
        CHECK(!text.empty() && text[0] == '[');
    }

    TEST_FIXTURE(LoggerInfo, Test_2_2_1_WritesCritical) {
        log.write("bad", true);
        std::string text = readAll(LOG_FILE_INFO);
        CHECK(text.find("[CRITICAL] bad") != std::string::npos);
    }

    TEST_FIXTURE(LoggerAppend, Test_2_3_1_AppendsTwoLines) {
        std::string text = readAll(LOG_FILE_INFO);
        CHECK_EQUAL(2, static_cast<int>(std::count(text.begin(), text.end(), '\n')));
        CHECK(text.find("[INFO] one") != std::string::npos);
        CHECK(text.find("[CRITICAL] two") != std::string::npos);
    }
}

struct UsersLoaded {
    UserBase users;
    UsersLoaded() {
        std::ofstream f(USERS_FILE);
        f << "alice:secret\nbob:pass\r\n\ninvalid_line_without_colon\n";
        f.close();
        users.load(USERS_FILE);
    }
    ~UsersLoaded() { std::remove(USERS_FILE); }
};

SUITE(UserBaseTests) {
    TEST_FIXTURE(UsersLoaded, Test_3_1_1_LoadAndCheck) {
        CHECK(users.checkUser("alice"));
        CHECK(users.checkUser("bob"));
    }

    TEST_FIXTURE(UsersLoaded, Test_3_2_1_GetPassword) {
        CHECK_EQUAL_STR("secret", users.getPass("alice"));
        CHECK_EQUAL_STR("pass",   users.getPass("bob"));
    }

    TEST_FIXTURE(UsersLoaded, Test_3_3_1_UnknownUser) {
        CHECK(!users.checkUser("charlie"));
        CHECK_EQUAL_STR("", users.getPass("charlie"));
    }

    TEST_FIXTURE(UsersLoaded, Test_3_3_2_MalformedLineIgnored) {
        CHECK(!users.checkUser("invalid_line_without_colon"));
    }

    TEST(Test_3_4_1_MissingFileThrows) {
        UserBase u;
        CHECK_THROW(u.load(MISSING_FILE), ServerException);
    }
}

struct AuthUsersFixture {
    UserBase      users;
    Authenticator auth;
    std::string   salt;
    AuthUsersFixture() : salt("0123456789ABCDEF") {
        std::ofstream f(AUTH_USERS_FILE);
        f << "vasya:secret\n";
        f.close();
        users.load(AUTH_USERS_FILE);
    }
    ~AuthUsersFixture() { std::remove(AUTH_USERS_FILE); }
};

SUITE(AuthenticatorTests) {
    TEST(Test_4_1_1_SaltLength16) {
        Authenticator auth;
        CHECK_EQUAL(16, static_cast<int>(auth.genSalt().size()));
    }

    TEST(Test_4_2_1_SaltDiffers) {
        Authenticator auth;
        CHECK(auth.genSalt() != auth.genSalt());
    }

    TEST(Test_4_3_1_HashDeterminismAndFormat) {
        Authenticator auth;
        const std::string salt16 = "0123456789ABCDEF";
        const std::string h1 = auth.calcHash(salt16, "SupErP@$$w0rd");
        const std::string h2 = auth.calcHash(salt16, "SupErP@$$w0rd");
        CHECK_EQUAL(64, static_cast<int>(h1.size()));
        CHECK_EQUAL_STR(h1, h2);
    }

    TEST_FIXTURE(AuthUsersFixture, Test_4_4_1_AuthSuccess) {
        std::string h = auth.calcHash(salt, "secret");
        CHECK(auth.checkAuth("vasya", h, salt, users));
    }

    TEST_FIXTURE(AuthUsersFixture, Test_4_5_1_AuthWrongPassword) {
        std::string h(64, '0');
        CHECK(!auth.checkAuth("vasya", h, salt, users));
    }

    TEST_FIXTURE(AuthUsersFixture, Test_4_5_2_AuthWrongSalt) {
        std::string h = auth.calcHash(salt, "secret");
        CHECK(!auth.checkAuth("vasya", h, "FEDCBA9876543210", users));
    }

    TEST_FIXTURE(AuthUsersFixture, Test_4_5_3_AuthUnknownUser) {
        std::string h = auth.calcHash(salt, "secret");
        CHECK(!auth.checkAuth("nobody", h, salt, users));
    }
}

SUITE(DataProcessorTests) {
    TEST(Test_5_1_1_EmptyZero)      { CHECK_EQUAL(0,          DataProcessor::calcProduct({})); }
    TEST(Test_5_2_1_Simple)         { CHECK_EQUAL(24,         DataProcessor::calcProduct({1, 2, 3, 4})); }
    TEST(Test_5_2_2_Single)         { CHECK_EQUAL(5,          DataProcessor::calcProduct({5})); }
    TEST(Test_5_3_1_ZeroElement)    { CHECK_EQUAL(0,          DataProcessor::calcProduct({5, 0, 7})); }
    TEST(Test_5_4_1_MaxBoundary)    { CHECK_EQUAL(2147483647, DataProcessor::calcProduct({2147483647})); }
    TEST(Test_5_4_2_MaxTimes1)      { CHECK_EQUAL(2147483647, DataProcessor::calcProduct({2147483647, 1})); }
    TEST(Test_5_5_1_OverflowHigh)   { CHECK_EQUAL(2147483647, DataProcessor::calcProduct({2147483647, 2})); }
    TEST(Test_5_5_2_OverflowHuge)   {
        CHECK_EQUAL(2147483647, DataProcessor::calcProduct({
            std::numeric_limits<uint32_t>::max(),
            std::numeric_limits<uint32_t>::max()
        }));
    }
}

SUITE(ServerExceptionTests) {
    TEST(Test_6_1_1_MessageAndCritical) {
        ServerException e("msg", true);
        CHECK_EQUAL_STR("msg", e.what());
        CHECK(e.isCritical());
    }

    TEST(Test_6_2_1_NonCritical) {
        ServerException e("x", false);
        CHECK(!e.isCritical());
    }
}

int main() {
    MinimalReporter reporter;
    UnitTest::TestRunner runner(reporter);
    return runner.RunTestsIf(UnitTest::Test::GetTestList(), nullptr, UnitTest::True(), 0);
}
